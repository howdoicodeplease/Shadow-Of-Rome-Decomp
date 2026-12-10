"""Generate C++ candidates with a local Ollama model and verify their retail bytes.

    python -B decomp/tools/local_decomp.py --limit 5
    python -B decomp/tools/local_decomp.py --hours 48 --attempts 2

Use the same output directory to resume. Review results in review.json.
Create a file named STOP in the output directory to pause between attempts.
"""

import argparse
from collections import Counter
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from time import monotonic, sleep, time
from urllib.error import HTTPError, URLError
from urllib.request import build_opener, HTTPRedirectHandler, ProxyHandler, Request

from live_diff import PREFIX
import match_lab as lab
from match_triage import add_debug, compare
from r5900 import disassemble
from source_sweep import inventory, search


def current_artifact(raw):
    """Rebase an artifact path recorded before the project moved."""
    if not raw:
        return Path("")
    path = Path(str(raw))
    if path.exists():
        return path
    text = str(raw).replace("\\", "/")
    marker = text.lower().find("/decomp/")
    if marker >= 0:
        candidate = lab.DECOMP.parent / text[marker + 1:]
        if candidate.exists():
            return candidate
    return path


class NoRedirect(HTTPRedirectHandler):
    def redirect_request(self, req, fp, code, msg, headers, newurl):
        return None


def clean_source(text):
    text = text.strip()
    if text.startswith('```'):
        lines = text.splitlines()
        if lines and lines[0].startswith('```'):
            lines = lines[1:]
        if lines and lines[-1].strip().startswith('```'):
            lines = lines[:-1]
        text = '\n'.join(lines)
    if text.startswith('cpp\n'):
        text = text[4:]
    # Models sometimes emit a raw newline inside a character literal.
    text = re.sub(
        r"'([^'\n\r]{0,12})(\r\n|\n|\r)([^'\n\r]{0,12})'",
        lambda m: "'" + m.group(1).replace('\r', r'\r').replace('\n', r'\n') +
                  r'\r\n' + m.group(3) + "'",
        text)
    # Or a raw NUL where they meant the two-character escape '\0'.
    text = text.replace("'\x00'", r"'\0'")
    return text.rstrip() + '\n'


def ask(model, prompt, timeout, temperature=0.35):
    schema = {'type': 'object', 'required': ['source'], 'properties': {
        'source': {'type': 'string'}}}
    system = ('You are an expert reverse engineer and CodeWarrior for PlayStation 2 '
              '(MWCC, MIPS R5900) decompiler. You are given a retail function disassembly, '
              'a C++ translation unit that compiles, and the exact instructions that differ. '
              'Rewrite the target function so the MWCC 3.0b38 build is byte-identical to '
              'retail. Preserve the function name, parameter types, class definitions and '
              'every extern declaration. Make the smallest change that fixes one mismatching '
              'instruction at a time. Prefer C, but a small fixed-register inline-asm block '
              'is allowed and often necessary for scheduling, delay slots and 16-byte copies; '
              'never convert the whole function to assembly. Reply with a JSON object whose '
              'only field is `source`: the complete C++ file. Never explain, never quote the '
              'instructions, and never return the file unchanged.')
    body = dict(model=model, messages=[{'role': 'system', 'content': system},
                                       {'role': 'user', 'content': prompt}],
                stream=False, format=schema, keep_alive='15m',
                options=dict(num_ctx=10240, num_predict=3500, temperature=temperature))
    request = Request('http://127.0.0.1:11434/api/chat',
                      json.dumps(body).encode(), {'Content-Type': 'application/json'})
    with build_opener(ProxyHandler({}), NoRedirect()).open(request, timeout=timeout) as response:
        answer = json.load(response)
    if answer.get('done_reason') == 'length':
        raise ValueError('model response reached its output limit')
    stats = {key: answer.get(key) for key in
             ('total_duration', 'load_duration', 'prompt_eval_count',
              'prompt_eval_duration', 'eval_count', 'eval_duration')}
    return clean_source(json.loads(answer['message']['content'])['source']), stats


def propose(model, prompt, deadline, stop, temperature=0.35):
    for attempt in range(2):
        try:
            return ask(model, prompt, min(300, max(1, deadline - monotonic())), temperature)
        except HTTPError as exc:
            if attempt or exc.code < 500 or deadline - monotonic() <= 2 or stop.exists():
                raise
            sleep(2)


def function_name(symbol):
    return (symbol or '').split('__', 1)[0]


DEFINITION = re.compile(
    r'^[A-Za-z_][\w:<>,\*&\s]*\b%s\s*\([^;]*?\)\s*(?:const\s*)?\{' % re.escape('%s'),
    re.M)


def function_span(text, name):
    """Byte range of the definition of name, or None."""
    if not name:
        return None
    pattern = re.compile(DEFINITION.pattern % re.escape(name), DEFINITION.flags)
    matches = list(pattern.finditer(text))
    if not matches:
        return None
    start = matches[-1].start()
    depth = 0
    for index in range(matches[-1].end() - 1, len(text)):
        char = text[index]
        if char == '{':
            depth += 1
        elif char == '}':
            depth -= 1
            if depth == 0:
                return start, index + 1
    return None


def splice_function(original, draft, name):
    """Keep the original preamble and take the model's version of one function."""
    ours = function_span(original, name)
    theirs = function_span(draft, name)
    if not ours or not theirs:
        return draft
    head, tail = original[:ours[0]], original[ours[1]:]
    body = draft[theirs[0]:theirs[1]]
    return head + body + tail


def accept_draft(draft, source, original, symbol):
    if not isinstance(draft, str) or not draft.strip():
        raise ValueError('model returned an empty source')
    if '\x00' in draft:
        raise ValueError('model source contains a raw NUL byte')
    if len(draft) > 200_000:
        raise ValueError('model source is too large')
    name = function_name(symbol)
    directives = re.compile(r'^\s*#.*$', re.M)
    assembly = re.compile(r'\b(?:asm|__asm|__asm__)\b[^;]*;', re.S)
    if not function_span(draft, name):
        raise ValueError(f'draft does not define {name} as a top-level function')
    spliced = splice_function(original, draft, name)
    if not function_span(spliced, name):
        raise ValueError(f'could not splice {name} back into the original file')
    if directives.findall(spliced) != directives.findall(original):
        raise ValueError('draft changed preprocessor directives')
    if Counter(assembly.findall(spliced)) - Counter(assembly.findall(original)):
        raise ValueError('draft changed inline assembly')
    if spliced.strip() == original.strip():
        raise ValueError('draft is unchanged')
    return spliced, spliced != draft


_EXAMPLE_CACHE = {}


def unit_examples(row, limit=1, max_chars=2600):
    """One verified source from the same translation unit, as layout reference."""
    unit = row.get('unit') or ''
    folder = Path(unit).stem if unit else ''
    if not folder:
        source = row.get('source') or ''
        folder = Path(source).parent.name
    if not folder:
        return ''
    key = (folder, row.get('retail_size') or 0)
    if key in _EXAMPLE_CACHE:
        return _EXAMPLE_CACHE[key]
    try:
        manifest = json.loads(lab.MANIFEST.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        _EXAMPLE_CACHE[key] = ''
        return ''
    target = int(row['address'], 16)
    candidates = []
    for entry in manifest.get('functions', []):
        if int(entry['address'], 16) == target:
            continue
        for variant in entry.get('variants') or []:
            raw = variant.get('source', '')
            if Path(raw).parent.name != folder:
                continue
            path = (lab.DECOMP / 'config' / raw).resolve()
            if path.is_file():
                candidates.append((abs(int(entry['size']) - (row.get('retail_size') or 0)),
                                   int(entry['size']), entry['symbol'], path))
            break
    candidates.sort()
    parts = []
    for _, size, symbol, path in candidates[:limit]:
        try:
            text = path.read_text(encoding='utf-8')
        except OSError:
            continue
        if len(text) > max_chars:
            text = text[:max_chars] + '\n// ... truncated ...'
        parts.append('--- %s (%d bytes) ---\n%s' % (symbol, size, text))
    out = ''
    if parts:
        out = ('Verified same-unit examples. Reuse their struct offsets, globals and calling '
               'conventions; do not copy them unless the shape matches:\n'
               + '\n'.join(parts) + '\n')
    _EXAMPLE_CACHE[key] = out
    return out


PLAYBOOK = (
    'MWCC R5900 playbook, most valuable first:\n'
    '- `li $r,N` assembles to `addi`; retail usually has `addiu $r,zero,N`. Write addiu in asm.\n'
    '- A store that belongs in the `jr` delay slot: make it the final asm statement and do not '
    'write jr; the compiler return takes it as the delay slot.\n'
    '- 16-byte copies: C folds the bases into lq/sq displacements. Use fixed registers: '
    '`addiu $v1,$v0,off; lq $a0,0(src); sq $a0,0($v1)`, passing the source pointer as an asm '
    'input ("r"(p)).\n'
    '- Saved registers: pass pointers that must survive a call as asm inputs so they land in '
    's0/s1; keep a pool base and a derived record pointer in separate locals.\n'
    '- Byte/short constants: an int local makes retail li/addiu; an unsigned char local can '
    'produce 64-bit daddiu.\n'
    '- Float tests: `if (!(x <= c))` gives c.le.s + bc1t; the positive spelling gives c.lt.s + '
    'bc1f.\n'
    '- Data addresses 0x420000-0x570000: use `&DAT_00ADDR` plus --defsym. Addresses outside that '
    'window stay numeric literals (lui/ori), not symbols.\n'
    '- If only scheduling differs, keep every memory width and type identical and move '
    'statements, not types.\n'
)


def make_prompt(row, source, listing, feedback):
    name = function_name(row.get('symbol'))
    metadata = {key: row.get(key) for key in
                ('address', 'symbol', 'retail_size', 'type_edits', 'applied_types',
                 'parameters', 'locals')}
    constants = {}
    for item in row.get('defsyms', []):
        key, _, value = item.partition('=')
        if key.startswith(('g_addr_', 'DAT_')) and value:
            constants[key] = value
    focus = ''
    if feedback.get('differing_pcs'):
        focus = (f'This build is only {feedback.get("words", "?")} instruction words from exact, '
                 f'differing at {len(feedback["differing_pcs"])} addresses. '
                 'Change the smallest statement that produces them, one hypothesis at a time.\n')
    size = ''
    if row.get('retail_size'):
        size = (f'The retail function is exactly {row["retail_size"]} bytes. '
                'Your build must compile to that exact size; do not drop, merge or add '
                'statements to change the length.\n')
    addresses = ''
    if constants:
        addresses = (f'Absolute data addresses: {json.dumps(constants)}\n'
                     'Retail materializes these as integer literals (lui/ori); the '
                     'g_addr_/DAT_ linker symbols can force lui/addiu and cost words.\n')
    base = (f'Rewrite the C++ function `{name}` so CodeWarrior 3.0b38 reproduces the '
            'retail PS2 R5900 bytes exactly. The current file is NOT correct: it differs '
            'from the retail bytes at the addresses listed below, so never return it '
            'unchanged. Return the COMPLETE file: keep every preprocessor directive, '
            'extern declaration and class definition verbatim, and change only the body '
            'of the target function. Prefer C; a small fixed-register inline-asm block is '
            'acceptable when C cannot express the schedule (delay slots, lq/sq copies), but '
            'do not convert the whole function to assembly. '
            'Keep the same function name, parameter types and calling convention. '
            'Byte offsets are hexadecimal and stay on char pointers. '
            'R5900 lq/sq move 16 bytes. If only scheduling differs, keep the memory '
            'access widths and types identical and move statements instead.\n'
            f'{PLAYBOOK}'
            f'{focus}'
            f'{size}'
            f'{addresses}'
            f'Retail information: {json.dumps(metadata)}\n'
            f'Previous build feedback: {json.dumps(feedback)}\n'
            f'Retail disassembly:\n{listing}\nCurrent file:\n{source}')
    examples = unit_examples(row)
    if examples and len(base) < 26000:
        base += '\n' + examples
    return base


def save_json(path, data):
    text = json.dumps(data, indent=2) + '\n'
    temporary = path.with_suffix('.tmp')
    temporary.write_text(text, encoding='utf-8')
    for _ in range(20):
        try:
            temporary.replace(path)
            return
        except PermissionError:
            # The dashboard may be reading current.json; Windows blocks the
            # replace while the destination is open.
            sleep(0.05)
    path.write_text(text, encoding='utf-8')
    try:
        temporary.unlink()
    except OSError:
        pass


def write_current(root, row, number, phase, **extra):
    """Publish the function currently under work for the dashboard."""
    data = dict(address=row['address'], symbol=row.get('symbol'),
                unit=row.get('unit'), attempt=number + 1, phase=phase,
                updated=time(), pid=os.getpid())
    data.update(extra)
    save_json(root / 'current.json', data)


def match_percent(row):
    best = row['best']
    return 100 * best['matching_bytes'] / max(row['size'], best['actual_size'])


def score(row):
    return row['status'] == 'exact', match_percent(row), -row['best']['words']


def ready(row, threshold):
    return bool(row and row.get('best') and (
        row['status'] == 'exact' or match_percent(row) >= threshold))


def review(root, seeds, eligible, threshold):
    results = [json.loads(path.read_text(encoding='utf-8'))
               for path in root.glob('0x*/trial-*.json')]
    best = dict(seeds)
    for row in results:
        build = row.get('best')
        if build is None or row['address'] not in eligible:
            continue
        key = row['address']
        old = best.get(key)
        if old is None or score(row) > score(old):
            best[key] = row
    ranked = sorted(best.values(), key=lambda row: (
        row['status'] != 'exact',
        row['best']['actual_size'] != row['size'],
        row['best']['words'] - row['original_words'],
        row['best']['words']))
    selected = [row for row in ranked if row['status'] == 'exact'
                or row['best']['words'] < row['original_words']]
    save_json(root / 'review.json', dict(attempts=len(results),
              exact_bytes=sum(row['size'] for row in selected if row['status'] == 'exact'),
              improved_or_exact=selected, best_per_function=ranked,
              failed_attempts=[row for row in results if row.get('best') is None]))
    handoff = [dict(row, match_percent=match_percent(row),
                    size_ok=row['best']['actual_size'] == row['size'],
                    seed=seeds.get(row['address'], {}).get('best', {}).get('source'),
                    best_source=row['best']['source'],
                    diff_pcs=row['best'].get('differing_addresses', []))
               for row in best.values() if ready(row, threshold)]
    handoff.sort(key=score, reverse=True)
    save_json(root / 'handoff.json', dict(threshold=threshold, candidates=handoff))
    write_summary(root, results, handoff)


def write_summary(root, results, handoff):
    """Markdown ledger that is cheap for the next agent pass to read."""
    builds = [row['best']['words'] for row in results if row.get('best')]
    statuses = Counter(row['status'] for row in results)
    lines = ['# Local worker sweep', '',
             f'- attempts: {len(results):,}',
             f'- statuses: ' + ', '.join(f'{k} {v:,}' for k, v in statuses.most_common()),
             f'- compiling builds: {len(builds):,}',
             f'- handoff candidates: {len(handoff):,}', '']
    if builds:
        for limit in (3, 5, 10, 20, 50):
            lines.append(f'- within {limit} words: {sum(1 for w in builds if w <= limit):,}')
        lines.append('')
    lines += ['| address | symbol | unit | bytes | words | match | diff pcs | best source |',
              '|---|---|---|---:|---:|---:|---|---|']
    ordered = sorted(handoff, key=lambda r: (not r.get('size_ok', True),
                                              r['best']['words']))
    for row in ordered[:40]:
        pcs = ' '.join(pc[2:] for pc in row['diff_pcs'][:4])
        size = f'{row["size"]:,}'
        if not row.get('size_ok', True):
            size = f'{row["best"]["actual_size"]:,}/{size}'
        lines.append(f'| {row["address"]} | {row["symbol"]} | {row.get("unit") or ""} | '
                     f'{size} | {row["best"]["words"]} | {match_percent(row):.2f}% | '
                     f'{pcs} | `{row["best_source"]}` |')
    (root / 'handoff.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


def run_row(row, entry, retail, folder, args, deadline, budget, seed,
            position=0, total=0, pass_number=1):
    folder.mkdir(parents=True, exist_ok=True)
    queue = dict(position=position, total=total, pass_number=pass_number)
    existing = [json.loads(path.read_text(encoding='utf-8'))
                for path in sorted(folder.glob('trial-*.json'))]
    if len(existing) >= budget or any(ready(result, args.target) for result in [seed, *existing]):
        return
    original = Path(row['source']).read_text(encoding='utf-8-sig')
    address = int(row['address'], 16)
    binary = retail.loaded_bytes(address, row['retail_size'])
    objdump = PREFIX.with_name(PREFIX.name + 'objdump.exe')
    listing = '\n'.join(disassemble(objdump, folder, binary, address))
    for number in range(len(existing), budget):
        remaining = deadline - monotonic()
        if remaining <= 0 or (folder.parent / 'STOP').exists():
            break
        previous = max((r for r in existing if r.get('best')), default=None, key=score)
        source = original
        feedback = dict(words=row['words'], differing_pcs=row['differing_pcs'])
        prior_elf, prior_size = row.get('elf'), row['build_size']
        if previous and (not seed or score(previous) > score(seed)):
            source = Path(previous['best']['source']).read_text(encoding='utf-8')
            best = previous['best']
            feedback = dict(words=best['words'], differing_pcs=best['differing_addresses'])
            prior_elf, prior_size = best['elf'], best['actual_size']
        if existing:
            latest = existing[-1]
            feedback['previous_attempt'] = dict(status=latest['status'], error=latest.get('error'),
                                                words=latest.get('best', {}).get('words'))
            proposal = folder / f'proposal-{number - 1:03}.json'
            if proposal.is_file():
                feedback['previous_proposal'] = proposal.read_text(encoding='utf-8')[:1000]
            log = existing[-1].get('log')
            if log and Path(log).is_file():
                feedback['compiler_output'] = Path(log).read_text(encoding='utf-8', errors='replace')[-2000:]
        if prior_elf and Path(prior_elf).is_file():
            actual = lab.Elf(prior_elf).loaded_bytes(address, prior_size)
            differing = {int(pc, 16) for pc in feedback['differing_pcs']}
            feedback['build_size'] = prior_size
            feedback['build_instructions_at_differing_pcs'] = [
                line for line in disassemble(objdump, folder, actual, address)
                if int(line.split(':', 1)[0], 16) in differing][:16]
        attempt_started = monotonic()
        stop_retries = False
        write_current(folder.parent, row, number, 'proposing', queue=queue)
        metadata = dict(entry, model=args.model, original_words=row['words'],
                        type_edits=row['type_edits'], parameters=row.get('parameters'),
                        locals=row.get('locals'))
        try:
            prompt = make_prompt(row, source, listing, feedback)
            if args.save_prompts:
                (folder / f'prompt-{number:03}.txt').write_text(prompt, encoding='utf-8')
            temperature = 0.5 if number % 2 else 0.3
            proposal, model_stats = propose(args.model, prompt,
                                            deadline, folder.parent / 'STOP', temperature)
            save_json(folder / f'proposal-{number:03}.json',
                      dict(source=proposal, model=model_stats))
            draft, reparsed = accept_draft(proposal, source, original, row['symbol'])
            if any(prior.read_text(encoding='utf-8') == draft for prior in folder.glob('draft-*.cpp')):
                raise ValueError('proposal repeats a previously compiled draft')
            path = folder / f'draft-{number:03}.cpp'
            path.write_text(draft, encoding='utf-8')
            path.with_suffix('.defsyms').write_text('\n'.join(row['defsyms']) + '\n', encoding='utf-8')
            build_dir = folder / f'build-{number:03}'
            build_dir.mkdir(exist_ok=True)
            write_current(folder.parent, row, number, 'compiling', queue=queue)
            result = {**metadata, 'reparsed': reparsed, 'model_stats': model_stats,
                      **search(dict(entry, drafts=[str(path)]), retail, build_dir, 3)}
        except HTTPError as exc:
            if exc.code < 500:
                raise
            detail = exc.read(768).decode('utf-8', errors='replace')
            result = dict(metadata, status='model_error', error=detail or str(exc))
        except (ValueError, KeyError, TypeError) as exc:
            message = str(exc)
            result = dict(metadata, status='invalid_draft', error=message)
            # Repeating the same prompt at the same temperature produces the
            # same draft. Stop the function instead of burning the remaining
            # attempts on an identical answer; the next function is cheaper.
            if any(marker in message for marker in (
                    'repeats a previously compiled draft',
                    'draft is unchanged',
                    'draft changed inline assembly')):
                stop_retries = True
        result['elapsed_seconds'] = round(monotonic() - attempt_started, 2)
        save_json(folder / f'trial-{number:03}.json', result)
        write_current(folder.parent, row, number, 'scored', queue=queue,
                      status=result['status'],
                      words=result.get('best', {}).get('words'))
        existing.append(result)
        print(f'{row["address"]} attempt {number + 1}: {result["status"]} '
              f'{result.get("best", {}).get("words", "")}', flush=True)
        if ready(result, args.target):
            write_current(folder.parent, row, number, 'done', queue=queue,
                          status=result['status'],
                          words=result.get('best', {}).get('words'))
            break
        if stop_retries:
            break


def apply_batch_results(rows, report_path, retail):
    if not report_path.is_file():
        return rows
    report = json.loads(report_path.read_text(encoding='utf-8'))
    if report.get('retail_sha256') != retail.sha256:
        return rows
    repairs = {item['address']: item for item in report['functions'] if item.get('best')}
    updated = []
    for row in rows:
        repair = repairs.get(row['address'])
        if not repair or repair['best']['words'] >= row['words']:
            updated.append(row)
            continue
        best = repair['best']
        if not Path(best['source']).is_file() or not Path(best['elf']).is_file():
            updated.append(row)
            continue
        address = int(row['address'], 16)
        expected = retail.loaded_bytes(address, row['retail_size'])
        actual = lab.Elf(best['elf']).loaded_bytes(address, best['actual_size'])
        words, pcs, edits = compare(expected, actual, address)
        updated.append(dict(row, words=words, differing_pcs=pcs, type_edits=edits,
                            applied_types=repair['changes'], source=best['source'],
                            defsyms=best['defsyms'], elf=best['elf'], build_size=best['actual_size'],
                            compiler=best['compiler'], opt=best['opt']))
    return updated


def retry_ok(row, history, seed, scope):
    """Which functions a second or later pass should revisit."""
    if scope == 'all':
        return True
    builds = [item['best']['words'] for item in history if item.get('best')]
    if seed and seed.get('best'):
        builds.append(seed['best']['words'])
    if scope == 'built':
        return bool(builds)
    return bool(builds) and min(builds) <= 50


def baseline(row, retail):
    address = int(row['address'], 16)
    size = row['retail_size']
    expected = retail.loaded_bytes(address, size)
    actual = lab.Elf(row['elf']).loaded_bytes(address, row['build_size'])
    return dict(address=row['address'], symbol=row['symbol'], size=size, status='retained_build',
                original_words=row['words'],
                type_edits=row['type_edits'], applied_types=row.get('applied_types', []),
                best=dict(words=row['words'], matching_bytes=sum(a == b for a, b in zip(expected, actual)),
                          actual_size=len(actual), source=row['source'], elf=row['elf'],
                          defsyms=row['defsyms'], differing_addresses=row['differing_pcs'],
                          compiler=row.get('compiler'), opt=row.get('opt')))


def seed_priority(row):
    """Clean decompiler drafts before seeds that already contain inline asm."""
    try:
        text = Path(row['source']).read_text(encoding='utf-8', errors='replace')
    except OSError:
        return (2, row['words'], row['retail_size'])
    return (1 if re.search(r'\basm\b', text) else 0, row['words'], row['retail_size'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--queue', type=Path, default=lab.DECOMP / 'build' / 'match-triage.json')
    parser.add_argument('--repairs', type=Path, action='append')
    parser.add_argument('--output', type=Path, default=lab.DECOMP / 'build' / 'local-decomp')
    parser.add_argument('--model', default='qwen3-coder:30b')
    parser.add_argument('--hours', type=float, default=48)
    parser.add_argument('--limit', type=int, default=0, help='maximum functions per invocation, 0 for all')
    parser.add_argument('--attempts', type=int, default=2, help='generations per function per pass')
    parser.add_argument('--passes', type=int, default=1)
    parser.add_argument('--target', type=float, default=90, help='byte agreement for handoff')
    parser.add_argument('--retry-scope', choices=('all', 'built', 'near'), default='built',
                        help='functions revisited by pass 2+: all, ones with a compiling build, '
                             'or builds within 50 words (default: built)')
    parser.add_argument('--type-repair', action='store_true', help='run triage and batch type repair before inference')
    parser.add_argument('--max-words', type=int, default=200, help='maximum retail function size in words')
    parser.add_argument('--seed-from', type=Path, action='append', default=[],
                        help='import the best compiling build per function from an earlier run')
    parser.add_argument('--save-prompts', action='store_true',
                        help='keep the exact prompt beside each draft for tuning')
    args = parser.parse_args()
    if (args.hours <= 0 or args.limit < 0 or args.attempts < 1 or args.max_words < 1
            or args.passes < 1 or not 0 < args.target <= 100):
        parser.error('use positive hours, passes, attempts and max-words, a nonnegative limit, '
                     'and a target above 0 and at most 100')
    deadline = monotonic() + args.hours * 3600
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=True)
    if args.type_repair and not (out / 'STOP').exists():
        print('Preparing drafts with match triage and batch type repair', flush=True)
        tools = Path(__file__).resolve().parent
        queue = out / 'triage.json'
        repairs = out / 'type-repair'
        subprocess.run([sys.executable, '-B', str(tools / 'match_triage.py'),
                        '--limit', '0', '--output', str(queue)], check=True)
        if (out / 'STOP').exists() or monotonic() >= deadline:
            return
        subprocess.run([sys.executable, '-B', str(tools / 'type_repair_batch.py'),
                        '--queue', str(queue), '--output', str(repairs)], check=True)
        args.queue = queue
        args.repairs = [*(args.repairs or []), repairs / 'report.json']
    retail = lab.Elf(lab.ELF_PATH)
    backlog = {r['address']: r for r in inventory(retail, [])}
    rows = json.loads(args.queue.read_text(encoding='utf-8'))['candidates']
    for row in rows:
        row['source'] = str(current_artifact(row.get('source')))
        row['elf'] = str(current_artifact(row.get('elf')))
    done = set()
    for name in ('retail-functions.json', 'asm-functions.json'):
        try:
            data = json.loads((lab.DECOMP / 'config' / name).read_text(encoding='utf-8'))
        except OSError:
            continue
        done.update(int(row['address'], 16) for row in data.get('functions', []))
    rows = [r for r in rows if int(r['address'], 16) not in done]
    rows = [r for r in rows if r['address'] in backlog
            and r['retail_size'] <= args.max_words * 4 and Path(r['source']).is_file()]
    for seed_dir in args.seed_from:
        seed_dir = seed_dir.resolve()
        for row in rows:
            folder = seed_dir / row['address']
            if not folder.is_dir():
                continue
            best = None
            for path in folder.glob('trial-*.json'):
                try:
                    trial = json.loads(path.read_text(encoding='utf-8'))
                except (OSError, ValueError):
                    continue
                build = trial.get('best')
                source = current_artifact(build.get('source')) if build else Path('')
                if (build and source.is_file()
                        and (best is None or build['words'] < best['words'])):
                    best = dict(build, source=str(source),
                                elf=str(current_artifact(build.get('elf'))))
            if best and best['words'] < row['words']:
                row.update(source=best['source'], elf=best['elf'],
                           build_size=best['actual_size'], words=best['words'],
                           defsyms=best.get('defsyms') or row['defsyms'])
    reports = args.repairs or [lab.DECOMP / 'build' / folder / 'report.json'
                               for folder in ('type-repair-batch', 'type-repair-verified')]
    for report in reports:
        rows = apply_batch_results(rows, report, retail)
    rows.sort(key=seed_priority)
    seeds = {}
    histories = {}
    for row in rows:
        address = row['address']
        if Path(row.get('elf') or '').is_file():
            seeds[address] = baseline(row, retail)
        histories[address] = [json.loads(path.read_text(encoding='utf-8'))
                              for path in (out / address).glob('trial-*.json')]
    total_budget = args.attempts * args.passes
    pending = [row for row in rows if len(histories[row['address']]) < total_budget
               and not any(ready(item, args.target)
                           for item in [seeds.get(row['address']), *histories[row['address']]])]
    selected = pending[:args.limit] if args.limit else pending
    save_json(out / 'settings.json', dict(attempts=total_budget, per_pass=args.attempts,
              passes=args.passes, retry_scope=args.retry_scope, target=args.target,
              eligible=[row['address'] for row in rows]))
    review(out, seeds, histories, args.target)
    add_debug([row for row in selected if 'parameters' not in row], retail)
    print(f'{len(selected)} functions queued for {args.model}', flush=True)
    try:
        for pass_number in range(1, args.passes + 1):
            current = []
            for row in selected:
                address = row['address']
                folder = out / address
                history = ([json.loads(path.read_text(encoding='utf-8'))
                            for path in sorted(folder.glob('trial-*.json'))]
                           if folder.is_dir() else [])
                histories[address] = history
                if len(history) >= pass_number * args.attempts:
                    continue
                if any(ready(item, args.target)
                       for item in [seeds.get(address), *history]):
                    continue
                if pass_number > 1 and not retry_ok(row, history, seeds.get(address),
                                                    args.retry_scope):
                    continue
                current.append(row)
            print(f'Pass {pass_number}/{args.passes}: {len(current)} functions', flush=True)
            for index, row in enumerate(current, 1):
                if monotonic() >= deadline or (out / 'STOP').exists():
                    return
                address = row['address']
                run_row(row, backlog[address], retail, out / address, args, deadline,
                        pass_number * args.attempts, seeds.get(address),
                        position=index, total=len(current), pass_number=pass_number)
                if index % 10 == 0:
                    review(out, seeds, histories, args.target)
    except (OSError, URLError) as exc:
        parser.exit(1, f'Run paused at {row["address"]}: {exc}\n')
    finally:
        review(out, seeds, histories, args.target)
        state = out / 'current.json'
        if state.is_file():
            data = json.loads(state.read_text(encoding='utf-8'))
            data.update(phase='idle', updated=time())
            save_json(state, data)


if __name__ == '__main__':
    main()
