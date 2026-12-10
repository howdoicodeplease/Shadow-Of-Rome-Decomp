"""Inline miner: a phrasebook of C statements learnt from every matched function.

Every matched function is a free lesson: its source is known, its code equals
retail, and a `-g` compile of the source gives the line that emitted each
instruction.  This tool cuts every matched function into *phrases* (runs of
instructions emitted by one source line, inlined helpers included, since MWCC
attributes inlined code to the calling line) and indexes them.  It then looks
for the same phrases inside the retail code of every unmatched function and
says, for each hit, which C line produced those exact instructions elsewhere.

Two keys per phrase:
  exact  opcode + immediates (struct offsets, constants, callee address);
         registers and branch offsets masked.  A hit means "the same field
         access / the same call / the same constant", usually the same line.
  shape  opcode only.  Weaker: the same idiom (an inline helper, a loop head).

    python -B tools/inline_miner.py index [--jobs 8] [--refresh]
        compile every matched source with -g -> build/inline_miner/phrases.json
    python -B tools/inline_miner.py scan [--min-len 4]
        hits in every unmatched function -> build/inline_miner/REPORT.md,
        build/inline_miner/hints/<addr>.md, and hints.md next to each
        auto-draft (build/autodraft/<addr>/hints.md)
    python -B tools/inline_miner.py show 0xADDR
        print the hints for one function
    python -B tools/inline_miner.py inlines
        which inline helpers (vu0.h, catalogue) are used where, and the
        unmatched functions that contain their exact code

Hints are suggestions: variable names come from the function the phrase was
learnt in.  Use them with blame.py: when a draft line is wrong over a range
that has an exact hit, rewrite the line in the hint's form.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import subprocess
import sys
import tempfile
import threading
import time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
DECOMP = TOOLS.parent
BUILD = DECOMP / 'build'
OUT = BUILD / 'inline_miner'
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(BUILD))

import workbench as wb  # noqa: E402
from dwarf1 import line_rows  # noqa: E402
from match import Elf  # noqa: E402

PHRASES = OUT / 'phrases.json'
BRANCH_OPS = {0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17}
REGIMM = 0x01


# ---------------------------------------------------------------------------
# instruction keys


def shape_key(word):
    op = word >> 26
    if op == 0:
        return 's%x' % (word & 0x3f)
    if op == REGIMM:
        return 'r%x' % ((word >> 16) & 0x1f)
    if op in (0x10, 0x11, 0x12):
        return 'c%x.%x.%x' % (op, (word >> 21) & 0x1f, word & 0x3f)
    if op == 0x1c:
        return 'm%x' % (word & 0x7ff)
    return 'o%x' % op


def exact_key(word):
    op = word >> 26
    base = shape_key(word)
    if op == 0:
        funct = word & 0x3f
        if funct in (0x00, 0x02, 0x03, 0x38, 0x3a, 0x3b, 0x3c, 0x3e, 0x3f):  # shifts
            return base + ':%x' % ((word >> 6) & 0x1f)
        return base
    if op == REGIMM or op in BRANCH_OPS:
        return base
    if op in (0x02, 0x03):  # j / jal: keep the callee
        return base + ':%x' % (word & 0x3ffffff)
    if op in (0x10, 0x11, 0x12):
        return base
    if op == 0x1c:
        return base
    return base + ':%x' % (word & 0xffff)


def words_of(blob):
    return [int.from_bytes(blob[i:i + 4], 'little') for i in range(0, len(blob) - 3, 4)]


# ---------------------------------------------------------------------------
# index


def seeds():
    """Matched C functions: address, size, symbol, source, compile command."""
    inventory = wb.inventory_index()
    result = []
    for address, entry in wb.manifest_by_address().items():
        variant = (entry.get('variants') or [{}])[0]
        source = variant.get('source') or ''
        if not source.endswith(('.cpp', '.c')):
            continue
        item = inventory.get(address)
        if not item:
            continue
        result.append({'address': address, 'size': int(entry.get('size') or item['size']),
                       'symbol': entry.get('symbol'), 'source': source,
                       'command': variant.get('command') or []})
    return result


def compile_command(seed, obj):
    command = seed['command']
    compiler = None
    opt = '-O3'
    flags = []
    for index, part in enumerate(command):
        if part.endswith('mwccps2.exe') and compiler is None:
            compiler = (BUILD / part).resolve() if not Path(part).is_absolute() else Path(part)
        elif part.startswith('--opt='):
            opt = part.split('=', 1)[1]
        elif part.startswith('--flag='):
            flags.append(part.split('=', 1)[1])
        elif part == '--flag' and index + 1 < len(command):
            flags.append(command[index + 1])
    if compiler is None:
        compiler = BUILD / 'toolchains' / '3.0b38-030307' / 'mwccps2.exe'
    source = (BUILD / seed['source']).resolve()
    return source, [str(compiler), '-c', opt, '-cwd', 'include', '-I%s' % source.parent,
                    '-I%s' % source.parent.parent, '-I%s' % (DECOMP / 'src'), *flags, '-g',
                    '-o', str(obj), str(source)]


def line_table(obj_path, symbol, address):
    elf = Elf(str(obj_path))
    try:
        start, size = elf.function(symbol)
    except Exception:  # noqa: BLE001
        names = elf.functions_at(0)
        if not names:
            raise
        start, size = elf.function(names[0])
    data = elf.section_data(elf.sections[elf.names.index('.line')])
    rows = []
    offset = 0
    while offset + 8 <= len(data):
        length = struct.unpack_from('<I', data, offset)[0]
        if length < 8:
            break
        try:
            rows += line_rows(data, offset)
        except ValueError:
            pass
        offset += length
    rows = sorted((pc - start, line) for pc, line, _ in rows if start <= pc < start + size)
    lines = []
    current, index = None, 0
    for position in range(0, size, 4):
        while index < len(rows) and rows[index][0] <= position:
            current = rows[index][1]
            index += 1
        lines.append(current)
    return lines, size


def statement_text(source_lines, line):
    """The source line, joined with following lines until the statement ends."""
    if not line or line > len(source_lines):
        return None
    text = source_lines[line - 1].strip()
    follow = line
    while (text.count('(') > text.count(')') and follow < len(source_lines)
           and follow < line + 6):
        text += ' ' + source_lines[follow].strip()
        follow += 1
    text = re.sub(r'\s+', ' ', text)
    return text[:240]


def index_one(seed):
    with tempfile.TemporaryDirectory(prefix='inline-miner-') as folder:
        obj = Path(folder) / 'f.o'
        source, command = compile_command(seed, obj)
        try:
            subprocess.run(command, check=True, timeout=180, stdout=subprocess.PIPE,
                           stderr=subprocess.PIPE, cwd=str(BUILD))
            lines, size = line_table(obj, seed['symbol'], seed['address'])
        except Exception as exc:  # noqa: BLE001
            return {'address': seed['address'], 'error': str(exc)[:160]}
    if size != seed['size']:
        return {'address': seed['address'], 'error': 'size %d != %d' % (size, seed['size'])}
    code = words_of(wb.retail_code(seed['address'], seed['size']))
    text = source.read_text(encoding='utf-8', errors='replace').splitlines()
    runs = []
    start = 0
    for position in range(1, len(code) + 1):
        if position == len(code) or lines[position] != lines[start]:
            if lines[start]:
                runs.append((start, position, lines[start]))
            start = position
    # MWCC interleaves neighbouring statements, so single-line runs are short:
    # also keep windows of consecutive runs (up to 4 lines / 24 instructions)
    # with the lines' text in source order.
    phrases = []
    for first in range(len(runs)):
        for last in range(first, len(runs)):
            begin, end = runs[first][0], runs[last][1]
            if end - begin > 24:
                break
            numbers = sorted({line for _, _, line in runs[first:last + 1]})
            if len(numbers) > 4:
                break
            if last > first and end - begin < 4:
                continue
            texts = [statement_text(text, line) for line in numbers]
            texts = [t for t in texts if t and t not in ('{', '}')]
            if not texts:
                continue
            phrases.append({'offset': begin * 4, 'length': end - begin,
                            'lines': len(numbers), 'text': ' / '.join(texts),
                            'exact': ' '.join(exact_key(w) for w in code[begin:end]),
                            'shape': ' '.join(shape_key(w) for w in code[begin:end])})
    return {'address': seed['address'], 'source': seed['source'], 'phrases': phrases}


def cmd_index(args):
    OUT.mkdir(parents=True, exist_ok=True)
    done = {}
    if PHRASES.exists() and not args.refresh:
        done = {int(k): v for k, v in json.loads(PHRASES.read_text(encoding='utf-8'))
                ['functions'].items()}
    todo = [seed for seed in seeds() if seed['address'] not in done
            or 'error' in done[seed['address']] and args.retry]
    print('%d matched C functions indexed, %d to compile' % (len(done), len(todo)), flush=True)
    started = time.time()
    with ThreadPoolExecutor(args.jobs) as pool:
        for count, result in enumerate(pool.map(index_one, todo), 1):
            done[result['address']] = result
            if count % 200 == 0 or count == len(todo):
                print('  %d/%d (%.0fs)' % (count, len(todo), time.time() - started), flush=True)
                save_index(done)
    save_index(done)
    errors = sum(1 for row in done.values() if 'error' in row)
    phrases = sum(len(row.get('phrases', ())) for row in done.values())
    print('indexed %d functions (%d errors), %d phrases' % (len(done), errors, phrases))


def save_index(done):
    PHRASES.write_text(json.dumps({'functions': {str(k): v for k, v in sorted(done.items())}}),
                       encoding='utf-8')


# ---------------------------------------------------------------------------
# scan


def load_book(min_len):
    data = json.loads(PHRASES.read_text(encoding='utf-8'))['functions']
    book = {'exact': defaultdict(list), 'shape': defaultdict(list)}
    for address, row in data.items():
        for phrase in row.get('phrases', ()):
            if phrase['length'] < min_len:
                continue
            entry = (int(address), phrase['text'], phrase['offset'])
            book['exact'][phrase['exact']].append(entry)
            book['shape'][phrase['shape']].append(entry)
    return book


def unmatched():
    matched = set(wb.manifest_by_address())
    result = []
    for item in wb.inventory()['functions']:
        address = int(item['address'], 16)
        if address in matched or int(item['size']) < 16:
            continue
        name = item['names'][0] if item.get('names') else 'FUN_%x' % address
        result.append((address, int(item['size']), name))
    return result


def build_lookup(book, kind):
    """first-3-token prefix -> [(key tokens, entries)]"""
    lookup = defaultdict(list)
    for key, entries in book[kind].items():
        tokens = key.split(' ')
        lookup[tuple(tokens[:3])].append((tokens, entries))
    for value in lookup.values():
        value.sort(key=lambda item: -len(item[0]))
    return lookup


def find_hits(tokens, lookup, min_len):
    hits = []
    for start in range(len(tokens) - min_len + 1):
        for key, entries in lookup.get(tuple(tokens[start:start + 3]), ()):
            if tokens[start:start + len(key)] == key:
                hits.append((start, len(key), entries))
                break
    return hits


def cover(hits, length):
    """Greedy longest-first cover, no overlaps."""
    taken = [False] * length
    chosen = []
    for start, size, entries in sorted(hits, key=lambda h: -h[1]):
        if any(taken[start:start + size]):
            continue
        for k in range(start, start + size):
            taken[k] = True
        chosen.append((start, size, entries))
    return sorted(chosen), sum(taken)


def describe(entries, limit=3):
    texts = Counter(text for _, text, _ in entries)
    seen = defaultdict(list)
    for address, text, _ in entries:
        if len(seen[text]) < 2:
            seen[text].append('0x%x' % address)
    return [(text, count, seen[text]) for text, count in texts.most_common(limit)]


def cmd_scan(args):
    book = load_book(args.min_len)
    lookups = {kind: build_lookup(book, kind) for kind in ('exact', 'shape')}
    image = wb.elf()
    hints_dir = OUT / 'hints'
    hints_dir.mkdir(parents=True, exist_ok=True)
    rows = []
    for address, size, name in unmatched():
        code = words_of(image.code(address, size))
        exact_tokens = [exact_key(w) for w in code]
        shape_tokens = [shape_key(w) for w in code]
        exact, exact_cov = cover(find_hits(exact_tokens, lookups['exact'], args.min_len),
                                 len(code))
        shape, shape_cov = cover(find_hits(shape_tokens, lookups['shape'], args.min_len),
                                 len(code))
        if not exact and not shape:
            continue
        donors = Counter()
        for start, size_words, entries in exact:
            for donor in {entry[0] for entry in entries}:
                donors[donor] += size_words
        rows.append({'address': address, 'name': name, 'words': len(code),
                     'exact_words': exact_cov, 'shape_words': shape_cov,
                     'exact_hits': len(exact),
                     'donors': [[hex(d), n] for d, n in donors.most_common(3)]})
        lines = ['# 0x%x %s: inline-miner hints' % (address, name), '',
                 '%d words; %d covered by exact phrases, %d by shape phrases.' % (
                     len(code), exact_cov, shape_cov),
                 'Offsets are byte offsets into the retail function. Names in the '
                 'hints come from the function the phrase was learnt in.', '',
                 '## Exact (same opcodes, offsets, constants and callees)', '']
        for start, size_words, entries in exact:
            lines.append('- `+0x%03x..+0x%03x` (%d insns)' % (start * 4, (start + size_words) * 4,
                                                             size_words))
            for text, count, where in describe(entries):
                lines.append('    - `%s`  x%d (%s)' % (text, count, ', '.join(where)))
        lines += ['', '## Shape only (same opcodes)', '']
        exact_spans = {(s, n) for s, n, _ in exact}
        for start, size_words, entries in shape:
            if (start, size_words) in exact_spans or size_words < args.min_len + 1:
                continue
            lines.append('- `+0x%03x..+0x%03x` (%d insns)' % (start * 4, (start + size_words) * 4,
                                                             size_words))
            for text, count, where in describe(entries, 2):
                lines.append('    - `%s`  x%d (%s)' % (text, count, ', '.join(where)))
        body = '\n'.join(lines) + '\n'
        (hints_dir / ('%x.md' % address)).write_text(body, encoding='utf-8')
        (hints_dir / ('%x.json' % address)).write_text(json.dumps(
            [{'start': start, 'end': start + n, 'kind': 'exact',
              'texts': describe(entries)} for start, n, entries in exact] +
            [{'start': start, 'end': start + n, 'kind': 'shape',
              'texts': describe(entries, 2)} for start, n, entries in shape
             if (start, n) not in exact_spans]), encoding='utf-8')
        draft = BUILD / 'autodraft' / ('%x' % address)
        if draft.is_dir():
            (draft / 'hints.md').write_text(body, encoding='utf-8')
    rows.sort(key=lambda r: -r['exact_words'] / max(r['words'], 1))
    (OUT / 'scan.json').write_text(json.dumps(rows, indent=1) + '\n', encoding='utf-8')
    total = sum(r['words'] for r in rows)
    exact_total = sum(r['exact_words'] for r in rows)
    shape_total = sum(r['shape_words'] for r in rows)
    report = ['# Inline miner report', '',
              '%d unmatched functions have hits; %d of their %d words are covered by exact '
              'phrases (%.1f%%), %d by shape phrases (%.1f%%).' % (
                  len(rows), exact_total, total, 100.0 * exact_total / max(total, 1),
                  shape_total, 100.0 * shape_total / max(total, 1)), '',
              '| address | name | words | exact | shape |', '|---|---|---|---|---|']
    for row in rows[:300]:
        report.append('| 0x%x | %s | %d | %d (%.0f%%) | %d |' % (
            row['address'], row['name'], row['words'], row['exact_words'],
            100.0 * row['exact_words'] / max(row['words'], 1), row['shape_words']))
    (OUT / 'REPORT.md').write_text('\n'.join(report) + '\n', encoding='utf-8')
    print('\n'.join(report[:3]))
    print('hints in %s' % hints_dir)


def hints_for(address, start, end, kinds=('exact',)):
    """Miner hints overlapping retail instruction indexes [start, end)."""
    path = OUT / 'hints' / ('%x.json' % address)
    if not path.exists():
        return []
    return [hit for hit in json.loads(path.read_text(encoding='utf-8'))
            if hit['kind'] in kinds and hit['start'] < end and start < hit['end']]


def cmd_show(args):
    address = int(wb.resolve(args.address, quiet=True)['address'])
    path = OUT / 'hints' / ('%x.md' % address)
    print(path.read_text(encoding='utf-8') if path.exists() else 'no hints for 0x%x' % address)


# ---------------------------------------------------------------------------
# inline helpers


def inline_names():
    names = set()
    for header in (DECOMP / 'src' / 'include').glob('*.h'):
        for match in re.finditer(r'^\s*(?:static\s+)?inline\s+[\w\s\*&:]+?\b(\w+)\s*\(',
                                 header.read_text(encoding='utf-8', errors='replace'), re.M):
            names.add(match.group(1))
    catalog = BUILD / 'shared_types' / 'catalog.json'
    if catalog.exists():
        names |= set(json.loads(catalog.read_text(encoding='utf-8')).get('inlines', {}))
    return names


def cmd_inlines(args):
    names = inline_names()
    data = json.loads(PHRASES.read_text(encoding='utf-8'))['functions']
    pattern = re.compile(r'\b(%s)\s*\(' % '|'.join(sorted(map(re.escape, names), key=len,
                                                             reverse=True)))
    forms = defaultdict(Counter)  # name -> exact key -> uses
    for row in data.values():
        for phrase in row.get('phrases', ()):
            found = pattern.findall(phrase['text'])
            if len(found) == 1 and phrase['length'] >= args.min_len:
                forms[found[0]][phrase['exact']] += 1
    lookup = defaultdict(list)
    for name, keys in forms.items():
        for key in keys:
            tokens = key.split(' ')
            lookup[tuple(tokens[:3])].append((tokens, [(0, name, 0)]))
    image = wb.elf()
    found = defaultdict(list)
    for address, size, fname in unmatched():
        tokens = [exact_key(w) for w in words_of(image.code(address, size))]
        for start, length, entries in find_hits(tokens, lookup, args.min_len):
            found[entries[0][1]].append('0x%x+0x%x' % (address, start * 4))
    lines = ['# Inline helpers: learnt forms and unmatched functions containing them', '']
    for name in sorted(forms, key=lambda n: -len(found.get(n, ()))):
        lines.append('- `%s`: %d forms, %d uses in matched code; in unmatched code at %d '
                     'places: %s' % (name, len(forms[name]), sum(forms[name].values()),
                                     len(found.get(name, ())),
                                     ', '.join(found.get(name, [])[:12])))
    (OUT / 'INLINES.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('\n'.join(lines[:40]))


def deletion_units(text):
    """Line spans (start, end) a prune may delete: one-line statements, and
    brace blocks (if/else/for/case bodies) with their header line."""
    lines = text.split('\n')
    body_start = None
    for number, line in enumerate(lines):
        if re.match(r'^[\w:<>\*&\s]+\([^;]*\)\s*\{?\s*$', line) and not line.startswith(' '):
            body_start = number
    if body_start is None:
        return [], lines
    units = []
    depth_stack = []
    for number in range(body_start + 1, len(lines)):
        stripped = lines[number].strip()
        if not stripped or stripped.startswith('//'):
            continue
        opens, closes = stripped.count('{'), stripped.count('}')
        if opens > closes and not stripped.startswith('}'):
            depth_stack.append(number)
        elif closes > opens and depth_stack:
            start = depth_stack.pop()
            units.append((start, number + 1))
        elif stripped.endswith(';') and opens == closes and not stripped.startswith('return'):
            units.append((number, number + 1))
        elif re.match(r'^(case\s+[^:]+|default)\s*:\s*$', stripped):
            units.append((number, number + 1))
    return units, lines


def prune(build_py, minutes=4.0, jobs=6, quiet=True):
    """Greedy statement deletion (aligned score) on a clone of a bigger donor."""
    import shuffle
    source, config, address = shuffle.load_build_py(build_py)
    target = shuffle.Target(source, config, address)
    out = OUT / 'prune' / ('%x' % target.address)
    out.mkdir(parents=True, exist_ok=True)

    def score(text, slot):
        if slot is None:  # one work dir per thread
            slot = threading.get_ident()
        work = out / ('w%s' % slot)
        work.mkdir(exist_ok=True)
        path = work / target.source.name
        for attempt in range(5):
            try:
                path.write_text(text, encoding='utf-8')
                break
            except PermissionError:
                time.sleep(0.5 * (attempt + 1))
        else:
            return None
        try:
            result = wb.build_score(path, target.function, target.config, work=work)
        except Exception:  # noqa: BLE001
            return None
        if result.get('error'):
            return None
        return shuffle.aligned_score(result, target.function)

    text = target.source.read_text(encoding='utf-8')
    best = score(text, 0)
    start_score = best
    if best is None:
        return {'address': hex(target.address), 'error': 'base does not build'}
    started = time.time()
    while best and time.time() - started < minutes * 60:
        units, lines = deletion_units(text)
        variants = []
        for begin, end in units:
            variants.append('\n'.join(lines[:begin] + lines[end:]))
        if not variants:
            break
        with ThreadPoolExecutor(jobs) as pool:
            scores = list(pool.map(lambda item: score(item, None), variants))
        ranked = sorted((s, k) for k, s in enumerate(scores) if s is not None)
        if not ranked or ranked[0][0] >= best:
            break
        best, pick = ranked[0]
        text = variants[pick]
        if not quiet:
            print('  prune %x: %d' % (target.address, best), flush=True)
    (out / target.source.name).write_text(text, encoding='utf-8')
    if best < start_score:
        target.source.write_text(text, encoding='utf-8')
    return {'address': hex(target.address), 'before': start_score, 'after': best,
            'source': str(target.source)}


def donor_one(job):
    address, donors = job
    import siblings
    global _INDEX
    if _INDEX is None:
        _INDEX = siblings.Index(False)
    tries = []
    for donor in donors:
        # one clone per donor, then delete what the target does not have
        siblings.OUT = OUT / 'donor' / donor[2:]
        try:
            summary = siblings.emit(_INDEX, address, seeds=[donor], quiet=True)
        except Exception as exc:  # noqa: BLE001
            tries.append({'donor': donor, 'error': str(exc)[:160]})
            continue
        if not summary or summary.get('error') or summary.get('diff') is None:
            tries.append({'donor': donor, 'error': (summary or {}).get('error') or 'no clone'})
            continue
        build_py = Path(summary['dir']) / 'build.py'
        depth = len(Path(summary['dir']).resolve().relative_to(DECOMP).parts) - 1
        build_py.write_text(build_py.read_text(encoding='utf-8').replace(
            'DECOMP = HERE.parents[2]', 'DECOMP = HERE.parents[%d]' % depth), encoding='utf-8')
        row = {'donor': donor, 'dir': summary['dir'], 'diff': summary['diff'],
               'data_ok': summary.get('data_ok')}
        if summary['diff']:
            pruned = prune(Path(summary['dir']) / 'build.py', minutes=_PRUNE_MINUTES, jobs=2)
            row['aligned_before'] = pruned.get('before')
            row['aligned'] = pruned.get('after')
        else:
            row['aligned'] = 0
        tries.append(row)
    good = [t for t in tries if t.get('aligned') is not None]
    best = min(good, key=lambda t: t['aligned']) if good else None
    return {'target': hex(address), 'name': wb.resolve(hex(address), quiet=True)['name'],
            'best': best, 'tries': tries}


_PRUNE_MINUTES = 3.0


_INDEX = None


def cmd_donors(args):
    """Clone each unmatched function from the matched functions its phrases came from."""
    from concurrent.futures import ProcessPoolExecutor
    rows = json.loads((OUT / 'scan.json').read_text(encoding='utf-8'))
    jobs = []
    for row in rows:
        if not row.get('donors'):
            continue
        best = row['donors'][0][1]
        if best < args.min_share * row['words']:
            continue
        jobs.append((row['address'], [d for d, n in row['donors'] if n >= best / 2]))
    if args.limit:
        jobs = jobs[:args.limit]
    print('%d functions with a donor explaining >= %d%% of their code' % (
        len(jobs), args.min_share * 100), flush=True)
    results = []
    with ProcessPoolExecutor(args.jobs) as pool:
        for count, summary in enumerate(pool.map(donor_one, jobs), 1):
            results.append(summary)
            best = summary.get('best')
            if best:
                print('  %s %-30s donor %s aligned %s%s' % (
                    summary['target'], (summary.get('name') or '')[:30], best['donor'],
                    best['aligned'], '  EXACT' if best['aligned'] == 0 else ''), flush=True)
            if count % 20 == 0:
                (OUT / 'donors.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    (OUT / 'donors.json').write_text(json.dumps(results, indent=1), encoding='utf-8')
    built = [r['best'] for r in results if r.get('best')]
    print('%d cloned, %d exact (check with the draft build.py), %d within 10 aligned words; '
          'drafts in build/inline_miner/donor/<donor>/<addr>/' % (
              len(built), sum(b['aligned'] == 0 for b in built),
              sum(b['aligned'] <= 10 for b in built)))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('index')
    p.add_argument('--jobs', type=int, default=8)
    p.add_argument('--refresh', action='store_true')
    p.add_argument('--retry', action='store_true')
    p = sub.add_parser('scan')
    p.add_argument('--min-len', type=int, default=4)
    p = sub.add_parser('show')
    p.add_argument('address')
    p = sub.add_parser('inlines')
    p.add_argument('--min-len', type=int, default=5)
    p = sub.add_parser('donors')
    p.add_argument('--min-share', type=float, default=0.4)
    p.add_argument('--jobs', type=int, default=6)
    p.add_argument('--limit', type=int, default=0)
    args = parser.parse_args(argv)
    {'index': cmd_index, 'scan': cmd_scan, 'show': cmd_show,
     'inlines': cmd_inlines, 'donors': cmd_donors}[args.command](args)


if __name__ == '__main__':
    main()
