"""Windows dashboard for the local PS2 decompilation worker.

Progress view: overall bars, a donut of verified/assembly/worker states, a
per-unit stacked bar chart, and a decomp.dev-style square grid of every
function. The Files tab lists each translation unit with exact/build/no-source
counts and drills into its functions; double-click opens the recovered source.
The Sweep tab keeps the closest-build table. The Worker tab keeps the ranking
table and activity log.
"""

from collections import Counter, defaultdict
import ctypes
from ctypes import wintypes
import json
import math
import os
from pathlib import Path
import re
import subprocess
import sys
from time import sleep, time
import tkinter as tk
from tkinter import messagebox, ttk
from threading import Thread
from urllib.error import URLError
from urllib.request import ProxyHandler, Request, build_opener


from worker_control import (
    API, BUILD, ERROR_LOG, HIDDEN, LOG, MODEL, PID_PATH, PROJECT, RUN,
    RUNTIME, STATE, STOP_PATH, ollama, spawn, start_worker, worker_pid)

REGISTRY = PROJECT / 'decomp' / 'config' / 'retail-functions.json'
ASM_REGISTRY = PROJECT / 'decomp' / 'config' / 'asm-functions.json'
UNITS = BUILD / 'translation-units.json'
COVERAGE = BUILD / 'build-coverage.json'
ATTEMPTS = 2

BG = '#f6f8fa'
CARD = '#ffffff'
BORDER = '#d0d7de'
INK = '#1f2328'
MUTED = '#57606a'
GREEN = '#2da44e'
BLUE = '#0969da'
AMBER = '#bf8700'
PURPLE = '#8250df'
GREY = '#d8dee4'
RED = '#cf222e'


def read_json(path, default=None):
    try:
        return json.loads(Path(path).read_text(encoding='utf-8'))
    except (OSError, ValueError):
        return default


def tail(path, limit=24000):
    try:
        with path.open('rb') as stream:
            stream.seek(max(0, path.stat().st_size - limit))
            return stream.read().decode('utf-8', errors='replace')
    except OSError:
        return ''


def newest_log(pattern, default):
    paths = [path for path in RUN.glob(pattern) if path.is_file()]
    return max(paths, key=lambda path: path.stat().st_mtime) if paths else default


def match_percent(row):
    best = row['best']
    return 100 * best['matching_bytes'] / max(row['size'], best['actual_size'])


def load_universe():
    data = read_json(UNITS, {}) or {}
    functions = []
    for unit, rows in (data.get('map') or {}).items():
        for row in rows:
            functions.append(dict(address=int(row['address'], 16),
                                  size=int(row.get('size', 0)),
                                  name=row.get('name', ''), unit=unit))
    functions.sort(key=lambda row: row['address'])
    return functions


def load_manifest(path):
    data = read_json(path, {}) or {}
    out = {}
    for row in data.get('functions', []):
        raw = row.get('address')
        try:
            address = int(raw, 16) if isinstance(raw, str) else int(raw)
        except (TypeError, ValueError):
            continue
        source = ''
        variants = row.get('variants') or []
        if variants:
            source = variants[0].get('source', '')
        if not source:
            source = row.get('source', '')
        unit = ''
        match = re.search(r'src[/\\]([^/\\]+)[/\\]', source)
        if match:
            unit = match.group(1)
        out[address] = dict(address=address, size=int(row.get('size', 0)),
                            symbol=row.get('symbol', ''), source=source, unit=unit)
    return out


def current_activity(pid):
    state = read_json(STATE)
    if (state and state.get('address') and pid
            and time() - float(state.get('updated', 0) or 0) < 900):
        return state
    newest = None
    patterns = (('0x*/draft-*.cpp', 'compiling'),
                ('0x*/proposal-*.json', 'proposing'),
                ('0x*/trial-*.json', 'scoring'),
                ('0x*/build-*', 'building'))
    for pattern, phase in patterns:
        for path in RUN.glob(pattern):
            try:
                mtime = path.stat().st_mtime
            except OSError:
                continue
            if newest is None or mtime > newest[0]:
                newest = (mtime, path, phase)
    if newest is None:
        return None
    mtime, path, phase = newest
    attempt = re.search(r'-(\d+)', path.name)
    return dict(address=path.parent.name, phase=phase,
                attempt=int(attempt.group(1)) + 1 if attempt else None,
                updated=mtime, inferred=True)


class Tooltip:
    def __init__(self, root):
        self.top = tk.Toplevel(root)
        self.top.withdraw()
        self.top.overrideredirect(True)
        try:
            self.top.attributes('-topmost', True)
        except tk.TclError:
            pass
        self.label = tk.Label(self.top, justify='left', background='#24292f',
                              foreground='white', padx=9, pady=6,
                              font=('Segoe UI', 9))
        self.label.pack()

    def show(self, x, y, text):
        self.label.configure(text=text)
        self.top.geometry(f'+{x + 16}+{y + 16}')
        self.top.deiconify()

    def hide(self):
        self.top.withdraw()


def blend(first, second, factor):
    factor = max(0.0, min(1.0, factor))
    a = tuple(int(first[i:i + 2], 16) for i in (1, 3, 5))
    b = tuple(int(second[i:i + 2], 16) for i in (1, 3, 5))
    return '#%02x%02x%02x' % tuple(round(x + (y - x) * factor) for x, y in zip(a, b))


def coverage_color(ratio):
    if ratio <= 0.5:
        return blend('#d73a49', '#d4a72c', ratio / 0.5)
    return blend('#d4a72c', '#2da44e', (ratio - 0.5) / 0.5)


def treemap(items, x, y, width, height):
    """Binary-split treemap: rectangles proportional to value, no slivers."""
    items = [(key, max(float(value), 1.0)) for key, value in items]
    if not items or width <= 0 or height <= 0:
        return []
    if len(items) == 1:
        return [(items[0][0], x, y, width, height)]
    total = sum(value for _, value in items)
    running = 0.0
    split = 1
    for index, (_key, value) in enumerate(items):
        running += value
        if running >= total / 2:
            split = max(1, index + 1)
            break
    split = min(max(split, 1), len(items) - 1)
    left, right = items[:split], items[split:]
    left_value = sum(value for _, value in left)
    if width >= height:
        left_width = width * left_value / total
        return (treemap(left, x, y, left_width, height)
                + treemap(right, x + left_width, y, width - left_width, height))
    left_height = height * left_value / total
    return (treemap(left, x, y, width, left_height)
            + treemap(right, x, y + left_height, width, height - left_height))


class Dashboard:
    def __init__(self, root):
        self.root = root
        self.trials = {}
        self.starting = False
        self.error = ''
        self.latest_log = None
        self.latest_ranking = None
        self.total = None
        self.universe = load_universe()
        self.universe_by_addr = {row['address']: row for row in self.universe}
        self.c_reg = {}
        self.asm_reg = {}
        self.c_stamp = None
        self.asm_stamp = None
        self.ready = set()
        self.tried = set()
        self.current_addr = None
        self.grid_cells = []
        self.grid_cell = 8
        self.grid_cols = 1
        self.grid_rows = 1
        self.last_sig = None
        self.best = {}
        self.near_sig = None
        self.review_rows = None
        self.review_stamp = None
        self.near_index = {}
        self.coverage = {}
        self.coverage_stamp = None
        self.file_stats = {}
        self.file_rows = {}
        self.file_index = {}
        self.file_sort = ('missing', True)
        self.file_stamp = None
        self.show_finished = tk.BooleanVar(value=False)
        self.files_info = tk.StringVar(value='')
        self.files_detail = tk.StringVar(value='Select a unit to list its functions.')
        self.map_mode = 'units'
        self.map_unit = None
        self.map_rects = []
        self.map_anim = 0
        self.map_pulse = 0
        self.map_pulse_item = None
        self.map_info = tk.StringVar(value='')

        self.progress = tk.DoubleVar()
        self.status = tk.StringVar()
        self.stats = tk.StringVar()
        self.highlight = tk.StringVar()
        self.hint = tk.StringVar()
        self.cur_symbol = tk.StringVar(value='Worker idle')
        self.cur_meta = tk.StringVar(value='')
        self.cur_phase = tk.StringVar(value='')
        self.funnel = tk.StringVar(value='No attempts yet.')
        self.near_info = tk.StringVar(value='')
        self.near = {}
        self.grid_info = tk.StringVar(value='Hover a square for details; click a verified function to open it.')
        self.legend = tk.StringVar()
        self.bar_c_func = tk.DoubleVar()
        self.bar_c_byte = tk.DoubleVar()
        self.bar_comb = tk.DoubleVar()
        self.bar_worker = tk.DoubleVar()
        self.val_c_func = tk.StringVar()
        self.val_c_byte = tk.StringVar()
        self.val_comb = tk.StringVar()
        self.val_worker = tk.StringVar()
        self.passes = tk.StringVar(value='3')
        self.attempts = tk.StringVar(value='2')
        self.target = tk.StringVar(value='90')
        self.type_repair = tk.BooleanVar(value=True)
        self.retry_scope = tk.StringVar(value='built')

        root.title('PS2 Decompilation Worker')
        root.geometry('1280x880')
        root.minsize(1080, 720)
        root.configure(background=BG)
        self.style = ttk.Style(root)
        try:
            self.style.theme_use('clam')
        except tk.TclError:
            pass
        self._configure_style()
        self._build()
        self.update()

    def _configure_style(self):
        style = self.style
        style.configure('.', background=BG, foreground=INK, font=('Segoe UI', 9))
        style.configure('TFrame', background=BG)
        style.configure('Card.TFrame', background=CARD, relief='solid', borderwidth=1)
        style.configure('TLabel', background=BG, foreground=INK)
        style.configure('Card.TLabel', background=CARD, foreground=INK)
        style.configure('Muted.TLabel', background=BG, foreground=MUTED)
        style.configure('CardMuted.TLabel', background=CARD, foreground=MUTED)
        style.configure('Title.TLabel', background=BG, foreground=INK,
                        font=('Segoe UI Semibold', 21))
        style.configure('Sub.TLabel', background=BG, foreground=MUTED, font=('Segoe UI', 9))
        style.configure('Cur.TLabel', background=CARD, foreground=INK,
                        font=('Consolas', 11, 'bold'))
        style.configure('Cap.TLabel', background=CARD, foreground=MUTED,
                        font=('Segoe UI Semibold', 8))
        style.configure('TNotebook', background=BG, borderwidth=0)
        style.configure('TNotebook.Tab', padding=(14, 6), font=('Segoe UI', 9, 'bold'))
        style.configure('Treeview', rowheight=24, font=('Segoe UI', 9))
        style.configure('Treeview.Heading', font=('Segoe UI', 9, 'bold'))
        style.configure('Green.Horizontal.TProgressbar', background=GREEN,
                        troughcolor=GREY, bordercolor=GREY, lightcolor=GREEN,
                        darkcolor=GREEN, thickness=14)
        style.configure('Blue.Horizontal.TProgressbar', background=BLUE,
                        troughcolor=GREY, bordercolor=GREY, lightcolor=BLUE,
                        darkcolor=BLUE, thickness=14)
        style.configure('Amber.Horizontal.TProgressbar', background=AMBER,
                        troughcolor=GREY, bordercolor=GREY, lightcolor=AMBER,
                        darkcolor=AMBER, thickness=14)

    def _build(self):
        outer = ttk.Frame(self.root, padding=14)
        outer.pack(fill='both', expand=True)

        header = ttk.Frame(outer)
        header.pack(fill='x')
        ttk.Label(header, text='PS2 Decompilation Worker', style='Title.TLabel').pack(side='left')
        self.status_pill = tk.Label(header, text='Stopped', background='#eaeef2',
                                    foreground=MUTED, padx=12, pady=3,
                                    font=('Segoe UI', 9, 'bold'))
        self.status_pill.pack(side='right', pady=(6, 0))
        ttk.Label(outer, text=f'{MODEL}  ·  local Ollama  ·  Shadow of Rome (SLES_529.50)',
                  style='Sub.TLabel').pack(anchor='w', pady=(2, 8))

        controls = ttk.Frame(outer)
        controls.pack(fill='x', pady=(0, 8))
        self.start = ttk.Button(controls, text='Start / Resume', command=self.start_run)
        self.start.pack(side='left')
        self.stop = ttk.Button(controls, text='Stop after attempt', command=self.stop_run)
        self.stop.pack(side='left', padx=8)
        ttk.Button(controls, text='Open run folder',
                   command=lambda: os.startfile(RUN)).pack(side='right')
        self.handoff = ttk.Button(controls, text='Open handoff',
                                  command=lambda: os.startfile(RUN / 'handoff.json'))
        self.handoff.pack(side='right', padx=8)
        for label, variable, maximum in (
                ('Passes', self.passes, 20), ('Attempts', self.attempts, 20),
                ('Handoff %', self.target, 100)):
            ttk.Label(controls, text=label).pack(side='left', padx=(16 if label == 'Passes' else 6, 0))
            ttk.Spinbox(controls, from_=1, to=maximum, textvariable=variable,
                        width=4).pack(side='left', padx=(3, 0))
        ttk.Checkbutton(controls, text='Type repair',
                        variable=self.type_repair).pack(side='left', padx=(14, 0))
        ttk.Label(controls, text='Later passes').pack(side='left', padx=(12, 0))
        ttk.Combobox(controls, textvariable=self.retry_scope, width=9, state='readonly',
                     values=('built', 'near', 'all')).pack(side='left', padx=(3, 0))

        summary = ttk.Frame(outer)
        summary.pack(fill='x', pady=(0, 8))
        left = ttk.Frame(summary, style='Card.TFrame', padding=12)
        left.pack(side='left', fill='both', expand=True)
        right = ttk.Frame(summary, style='Card.TFrame', padding=12, width=380)
        right.pack(side='right', fill='y', padx=(8, 0))

        for label, bar, value, style_name in (
                ('C functions', self.bar_c_func, self.val_c_func, 'Green.Horizontal.TProgressbar'),
                ('C bytes', self.bar_c_byte, self.val_c_byte, 'Green.Horizontal.TProgressbar'),
                ('C + assembly', self.bar_comb, self.val_comb, 'Blue.Horizontal.TProgressbar'),
                ('Worker queue', self.bar_worker, self.val_worker, 'Amber.Horizontal.TProgressbar')):
            row = ttk.Frame(left)
            row.pack(fill='x', pady=3)
            ttk.Label(row, text=label, width=13, style='Card.TLabel').pack(side='left')
            ttk.Progressbar(row, maximum=100, variable=bar,
                            style=style_name).pack(side='left', fill='x', expand=True, padx=8)
            ttk.Label(row, textvariable=value, width=27, anchor='e',
                      style='CardMuted.TLabel').pack(side='right')

        ttk.Label(right, text='WORKING ON', style='Cap.TLabel').pack(anchor='w')
        ttk.Label(right, textvariable=self.cur_symbol, style='Cur.TLabel',
                  wraplength=350).pack(anchor='w', pady=(3, 1))
        ttk.Label(right, textvariable=self.cur_meta, style='CardMuted.TLabel',
                  wraplength=350).pack(anchor='w')
        ttk.Label(right, textvariable=self.cur_phase, style='CardMuted.TLabel',
                  wraplength=350).pack(anchor='w', pady=(2, 0))

        self.notebook = ttk.Notebook(outer)
        self.notebook.pack(fill='both', expand=True, pady=(2, 0))
        progress_tab = ttk.Frame(self.notebook)
        worker_tab = ttk.Frame(self.notebook, padding=6)
        sweep_tab = ttk.Frame(self.notebook, padding=6)
        files_tab = ttk.Frame(self.notebook, padding=6)
        map_tab = ttk.Frame(self.notebook, padding=6)
        self.notebook.add(progress_tab, text='Progress')
        self.notebook.add(map_tab, text='Map')
        self.notebook.add(files_tab, text='Files')
        self.notebook.add(sweep_tab, text='Sweep')
        self.notebook.add(worker_tab, text='Worker')
        self.notebook.bind('<<NotebookTabChanged>>', self._map_tab_changed)

        charts = ttk.Frame(progress_tab)
        charts.pack(fill='x', pady=(6, 0))
        pie_card = ttk.Frame(charts, style='Card.TFrame', padding=8)
        pie_card.pack(side='left')
        self.pie = tk.Canvas(pie_card, width=360, height=218, background=CARD,
                             highlightthickness=0)
        self.pie.pack()
        bar_card = ttk.Frame(charts, style='Card.TFrame', padding=8)
        bar_card.pack(side='left', fill='both', expand=True, padx=(8, 0))
        ttk.Label(bar_card, text='FUNCTIONS BY UNIT  ·  green verified, blue assembly, grey remaining',
                  style='Cap.TLabel').pack(anchor='w')
        self.bars = tk.Canvas(bar_card, height=196, background=CARD,
                              highlightthickness=0)
        self.bars.pack(fill='both', expand=True)
        self.bars.bind('<Configure>', lambda _event: self._draw_bars())

        grid_card = ttk.Frame(progress_tab, style='Card.TFrame', padding=8)
        grid_card.pack(fill='both', expand=True, pady=(8, 0))
        top = ttk.Frame(grid_card)
        top.pack(fill='x')
        ttk.Label(top, text='FUNCTION MAP', style='Cap.TLabel').pack(side='left')
        ttk.Label(top, textvariable=self.legend, style='CardMuted.TLabel').pack(side='left', padx=(14, 0))
        self.grid_canvas = tk.Canvas(grid_card, background=CARD, highlightthickness=0)
        self.grid_canvas.pack(fill='both', expand=True, pady=(4, 3))
        self.tooltip = Tooltip(self.root)
        self.grid_canvas.bind('<Configure>', lambda _event: self._draw_grid())
        self.grid_canvas.bind('<Motion>', self._grid_hover)
        self.grid_canvas.bind('<Leave>', lambda _event: self.tooltip.hide())
        self.grid_canvas.bind('<Button-1>', self._grid_click)
        ttk.Label(grid_card, textvariable=self.grid_info,
                  style='CardMuted.TLabel').pack(anchor='w')

        files_top = ttk.Frame(files_tab)
        files_top.pack(fill='x', pady=(0, 6))
        ttk.Label(files_top, textvariable=self.files_info,
                  font=('Segoe UI Semibold', 11)).pack(anchor='w')
        ttk.Checkbutton(files_top, text='Show completed units',
                        variable=self.show_finished,
                        command=lambda: self._refresh_files(force=True)).pack(anchor='w', pady=(3, 0))

        files_split = ttk.Frame(files_tab)
        files_split.pack(fill='both', expand=True)
        files_left = ttk.Frame(files_split)
        files_left.pack(side='left', fill='both', expand=True)
        files_right = ttk.Frame(files_split)
        files_right.pack(side='left', fill='both', expand=True, padx=(8, 0))

        self.unit_table = ttk.Treeview(
            files_left, columns=('unit', 'total', 'c', 'build', 'near', 'asm', 'missing', 'exact', 'bytes'),
            show='headings', selectmode='browse')
        for col, title, width, anchor in (
                ('unit', 'Translation unit', 224, 'w'), ('total', 'Functions', 74, 'e'),
                ('c', 'C exact', 62, 'e'), ('build', 'Builds', 58, 'e'),
                ('near', 'Near', 50, 'e'), ('asm', 'Assembly', 66, 'e'), ('missing', 'No source', 68, 'e'),
                ('exact', 'Exact', 56, 'e'), ('bytes', 'Bytes left', 74, 'e')):
            self.unit_table.heading(col, text=title,
                                    command=lambda name=col: self._sort_files(name))
            self.unit_table.column(col, width=width, stretch=col == 'unit', anchor=anchor)
        self.unit_table.pack(fill='both', expand=True)
        self.unit_table.bind('<<TreeviewSelect>>', self._select_unit)

        ttk.Label(files_right, textvariable=self.files_detail,
                  style='Muted.TLabel').pack(anchor='w')
        self.file_table = ttk.Treeview(
            files_right, columns=('address', 'size', 'status', 'words', 'name'),
            show='headings', selectmode='browse')
        for col, title, width, anchor in (
                ('address', 'Address', 82, 'w'), ('size', 'Bytes', 56, 'e'),
                ('status', 'Source', 92, 'w'), ('words', 'Words off', 70, 'e'),
                ('name', 'Function', 250, 'w')):
            self.file_table.heading(col, text=title)
            self.file_table.column(col, width=width, stretch=col == 'name', anchor=anchor)
        self.file_table.pack(fill='both', expand=True, pady=(4, 0))
        self.file_table.bind('<Double-1>', self.open_file_row)
        for tag, colour in (('exact', GREEN), ('build', BLUE), ('asm', MUTED),
                            ('missing', RED)):
            self.file_table.tag_configure(tag, foreground=colour)

        map_top = ttk.Frame(map_tab)
        map_top.pack(fill='x', pady=(0, 6))
        ttk.Label(map_top, textvariable=self.map_info,
                  font=('Segoe UI Semibold', 11)).pack(side='left')
        self.map_back = ttk.Button(map_top, text='All units', command=self._map_units,
                                   state='disabled')
        self.map_back.pack(side='right')
        self.map_canvas = tk.Canvas(map_tab, background=CARD, highlightthickness=0)
        self.map_canvas.pack(fill='both', expand=True)
        self.map_tooltip = Tooltip(self.root)
        self.map_canvas.bind('<Configure>', lambda _event: self._map_redraw())
        self.map_canvas.bind('<Button-1>', self._map_click)
        self.map_canvas.bind('<Double-1>', self._map_double)
        self.map_canvas.bind('<Motion>', self._map_hover)
        self.map_canvas.bind('<Leave>', lambda _event: self.map_tooltip.hide())

        ttk.Label(worker_tab, textvariable=self.stats).pack(anchor='w', pady=(2, 6))
        ttk.Label(worker_tab, textvariable=self.highlight,
                  font=('Segoe UI', 10, 'bold')).pack(anchor='w', pady=(0, 6))
        self.table = ttk.Treeview(worker_tab,
                                  columns=('function', 'match', 'words', 'change'),
                                  show='headings', height=9, selectmode='browse')
        for col, title, width in (
                ('function', 'Function', 640), ('match', 'Match', 90),
                ('words', 'Words off', 90), ('change', 'Words saved', 100)):
            self.table.heading(col, text=title)
            self.table.column(col, width=width, stretch=col == 'function',
                              anchor='w' if col == 'function' else 'e')
        self.table.pack(fill='x')
        self.table.bind('<Double-1>', self.open_draft)
        ttk.Label(worker_tab, text='Recent activity').pack(anchor='w', pady=(10, 3))
        self.log = tk.Text(worker_tab, height=9, wrap='none', font=('Consolas', 9),
                           state='disabled', background='#0d1117', foreground='#c9d1d9',
                           insertbackground='#c9d1d9', relief='flat')
        self.log.pack(fill='both', expand=True)
        ttk.Label(worker_tab, textvariable=self.hint,
                  style='Muted.TLabel', wraplength=1100).pack(anchor='w', pady=(4, 0))

        sweep_top = ttk.Frame(sweep_tab)
        sweep_top.pack(fill='x', pady=(0, 6))
        ttk.Label(sweep_top, textvariable=self.funnel,
                  font=('Segoe UI Semibold', 11)).pack(anchor='w')
        ttk.Label(sweep_top, textvariable=self.near_info,
                  style='Muted.TLabel').pack(anchor='w', pady=(2, 0))
        sweep_charts = ttk.Frame(sweep_tab)
        sweep_charts.pack(fill='x')
        hist_card = ttk.Frame(sweep_charts, style='Card.TFrame', padding=8)
        hist_card.pack(side='left')
        ttk.Label(hist_card, text='BUILD QUALITY  ·  words from exact',
                  style='Cap.TLabel').pack(anchor='w')
        self.histogram = tk.Canvas(hist_card, width=420, height=150, background=CARD,
                                   highlightthickness=0)
        self.histogram.pack()
        helps = ttk.Frame(sweep_charts, style='Card.TFrame', padding=8)
        helps.pack(side='left', fill='both', expand=True, padx=(8, 0))
        ttk.Label(helps, text='HOW TO USE THE HANDOFF', style='Cap.TLabel').pack(anchor='w')
        ttk.Label(helps, style='CardMuted.TLabel', justify='left', wraplength=620,
                  text=('Double-click any row below to open the exact C++ that produced it. '
                        'handoff.md lists the best builds with their source paths; '
                        'handoff.json carries the full rows for an automated pass. '
                        'Pass 2+ only revisits functions with a compiling build, so the '
                        'queue gets cheaper every sweep.')).pack(anchor='w', pady=(4, 0))
        buttons = ttk.Frame(helps)
        buttons.pack(anchor='w', pady=(10, 0))
        ttk.Button(buttons, text='Open handoff.md',
                   command=lambda: os.startfile(RUN / 'handoff.md')).pack(side='left')
        ttk.Button(buttons, text='Open review.json',
                   command=lambda: os.startfile(RUN / 'review.json')).pack(side='left', padx=8)

        self.near_table = ttk.Treeview(sweep_tab,
                                       columns=('function', 'words', 'bytes', 'status', 'match'),
                                       show='headings', height=14, selectmode='browse')
        for col, title, width in (
                ('function', 'Closest builds', 700), ('words', 'Words off', 80),
                ('bytes', 'Bytes', 70), ('status', 'Build', 110), ('match', 'Match', 80)):
            self.near_table.heading(col, text=title)
            self.near_table.column(col, width=width, stretch=col == 'function',
                                   anchor='w' if col == 'function' else 'e')
        self.near_table.pack(fill='both', expand=True, pady=(8, 0))
        self.near_table.bind('<Double-1>', self.open_near)
        ttk.Label(sweep_tab, text='Statuses come from every trial on disk; rows update after each attempt.',
                  style='Muted.TLabel').pack(anchor='w', pady=(4, 0))

    # ------------------------------------------------------------------ data
    def _reload_registries(self):
        try:
            stamp = REGISTRY.stat().st_mtime
        except OSError:
            stamp = None
        if stamp != self.c_stamp:
            self.c_reg = load_manifest(REGISTRY)
            self.c_stamp = stamp
        try:
            stamp = ASM_REGISTRY.stat().st_mtime
        except OSError:
            stamp = None
        if stamp != self.asm_stamp:
            self.asm_reg = load_manifest(ASM_REGISTRY)
            self.asm_stamp = stamp

    def _unit_stats(self):
        stats = defaultdict(lambda: dict(total=0, c=0, asm=0, ready=0, tried=0))
        for row in self.universe:
            stats[row['unit']]['total'] += 1
        for address in self.c_reg:
            row = self.universe_by_addr.get(address)
            stats[row['unit'] if row else '(unknown)']['c'] += 1
        for address in self.asm_reg:
            row = self.universe_by_addr.get(address)
            stats[row['unit'] if row else '(unknown)']['asm'] += 1
        for address in self.ready:
            row = self.universe_by_addr.get(address)
            if row:
                stats[row['unit']]['ready'] += 1
        for address in self.tried:
            row = self.universe_by_addr.get(address)
            if row:
                stats[row['unit']]['tried'] += 1
        return stats

    # ------------------------------------------------------------- files tab
    def _reload_coverage(self):
        try:
            stamp = COVERAGE.stat().st_mtime
        except OSError:
            stamp = None
        if stamp == self.coverage_stamp:
            return
        data = read_json(COVERAGE, {}) or {}
        functions = data.get('functions', {}) if isinstance(data, dict) else {}
        coverage = {}
        for raw, entry in functions.items():
            try:
                coverage[int(raw, 16)] = entry
            except (TypeError, ValueError):
                continue
        self.coverage = coverage
        self.coverage_stamp = stamp

    def _file_status(self, address):
        row = self.c_reg.get(address)
        if row:
            return dict(kind='exact', words=None, source=row.get('source', ''))
        entry = self.coverage.get(address)
        if entry and entry.get('kind') in ('triage', 'draft', 'model'):
            return dict(kind='build', words=entry.get('words'),
                        source=entry.get('source', ''))
        row = self.asm_reg.get(address)
        if row:
            return dict(kind='asm', words=None, source=row.get('source', ''))
        return dict(kind='missing', words=None, source='')

    def _build_file_stats(self):
        stats = {}
        for row in self.universe:
            unit = row['unit'] or '(unknown)'
            data = stats.setdefault(unit, dict(total=0, exact=0, build=0, near=0, asm=0, missing=0,
                                               bytes_left=0, bytes_total=0, functions=[]))
            data['total'] += 1
            data['bytes_total'] += row['size']
            status = self._file_status(row['address'])
            data[status['kind']] += 1
            if status['kind'] == 'build' and status.get('words') is not None \
                    and status['words'] <= 20:
                data['near'] += 1
            if status['kind'] == 'missing':
                data['bytes_left'] += row['size']
            data['functions'].append((row, status))
        self.file_stats = stats
        return stats

    def _refresh_files(self, force=False):
        stamp = (self.c_stamp, self.asm_stamp, self.coverage_stamp)
        if not force and stamp == self.file_stamp and self.unit_table.get_children():
            return
        self.file_stamp = stamp
        stats = self._build_file_stats()
        selected = self.unit_table.selection()
        selected_unit = selected[0] if selected else None
        rows = [(unit, data) for unit, data in stats.items()
                if self.show_finished.get() or data['missing'] > 0]
        column, ascending = self.file_sort

        def key(item):
            unit, data = item
            if column == 'unit':
                primary = unit.lower()
            elif column == 'total':
                primary = data['total']
            elif column == 'c':
                primary = data['exact']
            elif column == 'build':
                primary = data['build']
            elif column == 'near':
                primary = data['near']
            elif column == 'asm':
                primary = data['asm']
            elif column == 'missing':
                primary = data['missing']
            elif column == 'exact':
                primary = data['exact'] / max(data['total'], 1)
            else:
                primary = data['bytes_left']
            return (primary, data['missing'], data['bytes_left'], unit.lower())

        rows.sort(key=key, reverse=not ascending)
        self.unit_table.delete(*self.unit_table.get_children())
        for unit, data in rows:
            exact = 100 * data['exact'] / max(data['total'], 1)
            self.unit_table.insert('', 'end', iid=unit, values=(
                unit, data['total'], data['exact'], data['build'], data['near'], data['asm'],
                data['missing'], f'{exact:.0f}%', data['bytes_left']))
        exact_units = sum(1 for data in stats.values() if data['exact'] == data['total'])
        close = sum(1 for data in stats.values() if 0 < data['missing'] <= 2)
        no_source = sum(data['missing'] for data in stats.values())
        self.files_info.set(
            f'{len(stats)} translation units  ·  {exact_units} fully exact  ·  '
            f'{close} within two functions of a build  ·  {no_source} functions with no source')
        if selected_unit and self.unit_table.exists(selected_unit):
            self.unit_table.selection_set(selected_unit)
            self._show_unit_functions(selected_unit)
        elif rows:
            first = rows[0][0]
            self.unit_table.selection_set(first)
            self._show_unit_functions(first)
        else:
            self.file_table.delete(*self.file_table.get_children())
            self.files_detail.set('Every unit is complete.')
        self._map_redraw()

    def _sort_files(self, column):
        if self.file_sort[0] == column:
            self.file_sort = (column, not self.file_sort[1])
        else:
            self.file_sort = (column, True)
        self._refresh_files(force=True)

    def _select_unit(self, _event=None):
        selection = self.unit_table.selection()
        if selection:
            self._show_unit_functions(selection[0])

    def _show_unit_functions(self, unit):
        data = self.file_stats.get(unit)
        if not data:
            return
        self.file_table.delete(*self.file_table.get_children())
        self.file_index = {}
        rows = sorted(data['functions'], key=lambda item: item[0]['address'])
        labels = dict(exact='C exact', build='build', asm='assembly', missing='missing')
        for row, status in rows:
            words = '' if status.get('words') is None else str(status['words'])
            iid = self.file_table.insert('', 'end', values=(
                f'0x{row["address"]:x}', row['size'], labels[status['kind']],
                words, row.get('name', '')), tags=(status['kind'],))
            self.file_index[iid] = (row, status)
        self.files_detail.set(
            f'{unit}  ·  {len(rows)} functions  ·  {data["missing"]} with no source  ·  '
            f'{data["bytes_left"]} bytes uncovered  ·  double-click to open source')

    def open_file_row(self, _event=None):
        selection = self.file_table.selection()
        if not selection:
            return
        row, status = self.file_index.get(selection[0], ({}, {}))
        source = status.get('source') or ''
        if not source:
            messagebox.showinfo('No source', 'This function has no recovered source yet.',
                                parent=self.root)
            return
        path = Path(source)
        if not path.is_absolute():
            for base in (BUILD, PROJECT / 'decomp', PROJECT):
                candidate = base / path
                if candidate.exists():
                    path = candidate
                    break
        try:
            os.startfile(path)
        except OSError as exc:
            messagebox.showerror('Could not open source', f'{path}\n{exc}', parent=self.root)

    # ---------------------------------------------------------------- map tab
    def _map_tab_changed(self, _event=None):
        try:
            current = self.notebook.tab(self.notebook.select(), 'text')
        except tk.TclError:
            return
        if current == 'Map':
            self._map_redraw()

    def _map_units(self):
        self.map_mode = 'units'
        self.map_unit = None
        self.map_back.state(['disabled'])
        self._map_redraw()

    def _map_redraw(self):
        if not hasattr(self, 'map_canvas'):
            return
        if self.map_mode == 'unit' and self.map_unit in self.file_stats:
            self._map_draw_functions(self.map_unit)
        else:
            self._map_draw_units()

    def _map_size(self):
        return (max(320, self.map_canvas.winfo_width()),
                max(220, self.map_canvas.winfo_height()))

    def _map_draw_units(self):
        canvas = self.map_canvas
        canvas.delete('all')
        self.map_rects = []
        self.map_anim += 1
        stats = self.file_stats
        items = sorted(((unit, data['bytes_total'] or data['total'])
                        for unit, data in stats.items() if data['total']),
                       key=lambda item: item[1], reverse=True)
        if not items:
            return
        width, height = self._map_size()
        rects = treemap(items, 4, 4, width - 8, height - 8)
        entries = []
        for unit, x, y, w, h in rects:
            data = stats[unit]
            colour = coverage_color(data['exact'] / max(data['total'], 1))
            item = canvas.create_rectangle(x + 1, y + 1, x + w - 1, y + h - 1,
                                           fill=BG, outline=colour, width=1)
            entries.append((item, BG, colour))
            self.map_rects.append((x, y, w, h, 'unit', unit))
            if w > 62 and h > 20:
                name = unit if len(unit) <= 18 else unit[:17] + '…'
                canvas.create_text(x + 5, y + 4, anchor='nw', text=name,
                                   fill=INK, font=('Segoe UI', 8, 'bold'))
                canvas.create_text(x + 5, y + 17, anchor='nw',
                                   text='%d/%d exact' % (data['exact'], data['total']),
                                   fill=MUTED, font=('Segoe UI', 7))
        complete = sum(1 for data in stats.values() if data['exact'] == data['total'])
        self.map_info.set('%d units · %d fully exact · click a file to open its function map'
                          % (len(stats), complete))
        self._map_fade(entries)
        self._map_stop_pulse()

    def _map_draw_functions(self, unit):
        canvas = self.map_canvas
        canvas.delete('all')
        self.map_rects = []
        self.map_anim += 1
        data = self.file_stats.get(unit)
        if not data:
            self._map_units()
            return
        items = sorted(((row['address'], row['size']) for row, _status in data['functions']),
                       key=lambda item: item[1], reverse=True)
        width, height = self._map_size()
        rects = treemap(items, 4, 4, width - 8, height - 8)
        status_by = {row['address']: status for row, status in data['functions']}
        name_by = {row['address']: row.get('name', '') for row, _status in data['functions']}
        colours = {'exact': GREEN, 'build': BLUE, 'asm': '#8c959f', 'missing': RED}
        entries = []
        for address, x, y, w, h in rects:
            status = status_by.get(address, {})
            colour = colours.get(status.get('kind', 'missing'), GREY)
            item = canvas.create_rectangle(x + 1, y + 1, x + w - 1, y + h - 1,
                                           fill=BG, outline=colour, width=1)
            entries.append((item, BG, colour))
            self.map_rects.append((x, y, w, h, 'func', address))
            if w > 58 and h > 18:
                canvas.create_text(x + 4, y + 3, anchor='nw', text='0x%x' % address,
                                   fill=INK, font=('Consolas', 8, 'bold'))
            if w > 70 and h > 34:
                label = name_by.get(address) or status.get('kind', '')
                if status.get('words') is not None:
                    label += ' · %dw' % status['words']
                canvas.create_text(x + 4, y + 17, anchor='nw', text=label[:22],
                                   fill=MUTED, font=('Segoe UI', 7))
        self.map_info.set('%s · %d functions · %d exact · %d builds · %d missing'
                          % (unit, data['total'], data['exact'], data['build'],
                             data['missing']))
        self.map_back.state(['!disabled'])
        self._map_fade(entries)
        self._map_pulse_current(unit)

    def _map_fade(self, entries):
        canvas = self.map_canvas
        token = self.map_anim
        def step(index):
            if token != self.map_anim:
                return
            factor = index / 8
            for item, start, target in entries:
                try:
                    canvas.itemconfig(item, fill=blend(start, target, factor))
                except tk.TclError:
                    return
            if index < 8:
                canvas.after(22, lambda: step(index + 1))
        step(0)

    def _map_pulse_current(self, unit):
        self._map_stop_pulse()
        address = self.current_addr
        if address is None:
            return
        for x, y, w, h, kind, key in self.map_rects:
            if kind == 'func' and key == address:
                self.map_pulse_item = self.map_canvas.create_rectangle(
                    x + 1, y + 1, x + w - 1, y + h - 1, outline=AMBER, width=3)
                self.map_pulse = 0
                self._map_pulse_tick()
                return

    def _map_stop_pulse(self):
        if self.map_pulse_item is not None:
            try:
                self.map_canvas.delete(self.map_pulse_item)
            except tk.TclError:
                pass
            self.map_pulse_item = None

    def _map_pulse_tick(self):
        if self.map_pulse_item is None:
            return
        colours = (AMBER, '#f2cc60', AMBER, CARD)
        try:
            self.map_canvas.itemconfig(self.map_pulse_item,
                                       outline=colours[self.map_pulse % len(colours)],
                                       width=2 + (self.map_pulse % 2))
        except tk.TclError:
            self.map_pulse_item = None
            return
        self.map_pulse += 1
        self.map_canvas.after(140, self._map_pulse_tick)

    def _map_hit(self, x, y):
        for rx, ry, rw, rh, kind, key in self.map_rects:
            if rx <= x <= rx + rw and ry <= y <= ry + rh:
                return kind, key
        return None, None

    def _map_click(self, event):
        kind, key = self._map_hit(event.x, event.y)
        if kind == 'unit':
            self.map_mode = 'unit'
            self.map_unit = key
            self._map_draw_functions(key)
        elif kind == 'func':
            self.map_info.set('%s · 0x%x' % (self.map_unit or '', key))

    def _map_double(self, event):
        kind, key = self._map_hit(event.x, event.y)
        if kind == 'func':
            self._open_address(key)

    def _map_hover(self, event):
        kind, key = self._map_hit(event.x, event.y)
        if kind == 'unit':
            data = self.file_stats.get(key)
            if data:
                self.map_tooltip.show(event.x_root, event.y_root,
                                      '%s\n%d/%d exact · %d builds · %d missing'
                                      % (key, data['exact'], data['total'],
                                         data['build'], data['missing']))
        elif kind == 'func':
            data = self.file_stats.get(self.map_unit)
            status, name = {}, ''
            if data:
                for row, item in data['functions']:
                    if row['address'] == key:
                        status, name = item, row.get('name', '')
                        break
            self.map_tooltip.show(event.x_root, event.y_root,
                                  '%s\n0x%x · %s%s'
                                  % (name or '?', key, status.get('kind', 'missing'),
                                     '' if status.get('words') is None
                                     else ' · %d words' % status['words']))
        else:
            self.map_tooltip.hide()

    def _open_address(self, address):
        status = self._file_status(address)
        source = status.get('source') or ''
        if not source:
            messagebox.showinfo('No source', 'This function has no recovered source yet.',
                                parent=self.root)
            return
        path = Path(source)
        if not path.is_absolute():
            for base in (BUILD, PROJECT / 'decomp', PROJECT):
                candidate = base / path
                if candidate.exists():
                    path = candidate
                    break
        try:
            os.startfile(path)
        except OSError as exc:
            messagebox.showerror('Could not open source', f'{path}\n{exc}',
                                 parent=self.root)

    # ------------------------------------------------------------------ loop
    def start_run(self):
        if self.starting or worker_pid():
            return
        try:
            passes, attempts = int(self.passes.get()), int(self.attempts.get())
            target = float(self.target.get())
            if not (1 <= passes <= 20 and 1 <= attempts <= 20 and 0 < target <= 100):
                raise ValueError()
        except ValueError:
            messagebox.showerror('Invalid run settings',
                                 'Use 1-20 passes and attempts, and a handoff percentage above 0 and at most 100.',
                                 parent=self.root)
            return
        type_repair = self.type_repair.get()
        retry_scope = self.retry_scope.get()
        self.starting = True
        self.error = ''

        def launch():
            try:
                start_worker(passes, attempts, target, type_repair, retry_scope)
            except (OSError, RuntimeError, ValueError) as exc:
                self.error = str(exc)
            finally:
                self.starting = False

        Thread(target=launch, daemon=True).start()

    def stop_run(self):
        if not worker_pid():
            return
        try:
            STOP_PATH.touch(exist_ok=True)
        except OSError as exc:
            messagebox.showerror('Could not stop worker', str(exc), parent=self.root)

    def open_draft(self, _event):
        selection = self.table.selection()
        if selection and selection[0] in self.best:
            path = self.best[selection[0]]['best']['source']
            try:
                os.startfile(path)
            except OSError as exc:
                messagebox.showerror('Could not open draft', str(exc), parent=self.root)

    def open_near(self, _event):
        selection = self.near_table.selection()
        if not selection:
            return
        row = self.near_index.get(selection[0]) or self.best.get(selection[0])
        if row and row.get('best'):
            try:
                os.startfile(row['best']['source'])
            except OSError as exc:
                messagebox.showerror('Could not open draft', str(exc), parent=self.root)

    def update(self):
        try:
            self.refresh()
        except (OSError, ValueError, KeyError) as exc:
            self.hint.set(f'Could not read current results. {exc}')
        self.root.after(2000, self.update)

    # ---------------------------------------------------------------- refresh
    def refresh(self):
        pid = worker_pid()
        stopping = STOP_PATH.exists()
        log = tail(newest_log('worker*.out.log', LOG))
        errors = tail(newest_log('worker*.err.log', ERROR_LOG))
        state = ('Starting' if self.starting else 'Stopping' if pid and stopping else
                 'Running' if pid else 'Paused' if stopping else 'Stopped')
        pill_bg = (AMBER if stopping else GREEN) if pid else GREY
        self.status_pill.configure(text=f'{state}  ·  PID {pid}' if pid else state,
                                   background=pill_bg,
                                   foreground='white' if pid else MUTED)
        self.hint.set(self.error or ('Finishing the current attempt before stopping.'
                                    if pid and stopping else errors.splitlines()[-1]
                                    if not pid and errors.splitlines()
                                    else 'Double-click a result to open its source.'))
        self.start.state(['disabled'] if pid or self.starting else ['!disabled'])
        self.stop.state(['!disabled'] if pid and not stopping else ['disabled'])

        self._reload_registries()
        self._reload_coverage()
        self._refresh_files()
        for path in RUN.glob('0x*/trial-*.json'):
            if path not in self.trials:
                try:
                    self.trials[path] = json.loads(path.read_text(encoding='utf-8'))
                except (OSError, ValueError):
                    continue
        def number(value):
            return int(value, 16) if isinstance(value, str) else int(value)

        counts = Counter(number(row['address']) for row in self.trials.values())
        exact = {number(row['address']) for row in self.trials.values()
                 if row['status'] == 'exact'}
        settings = read_json(RUN / 'settings.json', {}) or {}
        handoff = read_json(RUN / 'handoff.json', {}) or {}
        handoff_rows = handoff.get('candidates', [])
        eligible = {number(a) for a in settings.get('eligible', [])}
        ready = {number(row['address']) for row in handoff_rows}
        if settings:
            ready.update(number(row['address'])
                         for row in self.trials.values()
                         if row.get('best') and match_percent(row) >= settings.get('target', 90))
        attempted = set(counts)
        self.ready = ready
        self.tried = attempted
        complete = len((ready | exact | {addr for addr, count in counts.items()
                                         if count >= settings.get('attempts', ATTEMPTS)})
                       & eligible) if settings else sum(count >= ATTEMPTS or addr in exact
                                                        for addr, count in counts.items())

        self.handoff.state(['!disabled'] if (RUN / 'handoff.json').is_file() else ['disabled'])
        self.total = len(self.universe)

        total_count = len(self.universe)
        total_bytes = sum(row['size'] for row in self.universe) or 1
        c_count, c_bytes = len(self.c_reg), sum(row['size'] for row in self.c_reg.values())
        asm_count, asm_bytes = len(self.asm_reg), sum(row['size'] for row in self.asm_reg.values())
        combined = set(self.c_reg) | set(self.asm_reg)
        combined_bytes = sum((self.universe_by_addr.get(a) or self.c_reg.get(a)
                              or self.asm_reg.get(a) or {}).get('size', 0)
                             for a in combined)
        self.bar_c_func.set(100 * c_count / total_count)
        self.bar_c_byte.set(100 * c_bytes / total_bytes)
        self.bar_comb.set(100 * len(combined) / total_count)
        self.val_c_func.set(f'{c_count:,} / {total_count:,}  ({100 * c_count / total_count:.2f}%)')
        self.val_c_byte.set(f'{c_bytes:,} / {total_bytes:,}  ({100 * c_bytes / total_bytes:.2f}%)')
        self.val_comb.set(f'{len(combined):,} / {total_count:,}  ({100 * len(combined) / total_count:.2f}%)  ·  {asm_count:,} asm')

        self._update_current(pid)
        self._draw_pie(c_count, asm_count, ready, attempted)
        self._draw_bars()
        self._draw_grid()

        self.best = {}
        for row in [*handoff_rows, *self.trials.values()]:
            if not row.get('best'):
                continue
            addr = row['address']
            prior = self.best.get(addr)
            if prior is None or (match_percent(row), -row['best']['words']) > (
                    match_percent(prior), -prior['best']['words']):
                self.best[addr] = row
        ranked = sorted(self.best.values(),
                        key=lambda row: (-match_percent(row), row['best']['words']))
        self._update_sweep(ranked)
        if ranked:
            top = ranked[0]
            self.highlight.set(f'Highest byte match: {match_percent(top):.2f}%  ·  '
                               f'{top["symbol"]}  ·  {top["best"]["words"]} words off')
        else:
            self.highlight.set('Waiting for a compiled candidate.')
        ranking = [(row['address'], row['symbol'], f'{match_percent(row):.2f}%',
                    row['best']['words'], row['original_words'] - row['best']['words'])
                   for row in ranked[:9]]
        if ranking != self.latest_ranking:
            selection = self.table.selection()
            self.table.delete(*self.table.get_children())
            for address, *values in ranking:
                self.table.insert('', 'end', iid=address, values=values)
            if selection and self.table.exists(selection[0]):
                self.table.selection_set(selection[0])
            self.latest_ranking = ranking
        size = len(eligible) if settings else self.total
        total = f' / {size:,}' if size else ''
        swept = len(attempted & eligible) if settings else len(attempted)
        self.bar_worker.set(100 * swept / size if size else 0)
        self.val_worker.set(f'{swept:,}{total}' +
                            (f'  ({100 * swept / size:.2f}%)' if size else ''))
        self.stats.set(f'{swept:,}{total} functions swept  ·  '
                       f'{len(self.trials):,} attempts  ·  {len(self.ready):,} ready  ·  '
                       f'{len(exact):,} exact  ·  {len(self.best):,} with a build')
        if log != self.latest_log:
            self.latest_log = log
            self.log.configure(state='normal')
            self.log.delete('1.0', 'end')
            self.log.insert('end', '\n'.join(log.splitlines()[-40:]) or 'No activity yet.')
            self.log.see('end')
            self.log.configure(state='disabled')

    # --------------------------------------------------------------- widgets
    def _update_current(self, pid):
        activity = current_activity(pid)
        if not activity:
            self.current_addr = None
            self.cur_symbol.set('Worker idle' if not pid else 'Waiting for the first attempt')
            self.cur_meta.set('Start the worker to begin recovering functions.')
            self.cur_phase.set('')
            return
        raw = activity.get('address', '')
        try:
            address = int(raw, 16) if isinstance(raw, str) else int(raw)
        except (TypeError, ValueError):
            address = None
        self.current_addr = address
        row = self.universe_by_addr.get(address) or {}
        symbol = row.get('name') or row.get('symbol') or activity.get('symbol') or (
            f'func_{address:x}' if address is not None else 'unknown')
        unit = row.get('unit') or activity.get('unit') or ''
        phase = activity.get('phase', 'working')
        attempt = activity.get('attempt')
        updated = activity.get('updated') or 0
        elapsed = max(0, time() - updated)
        self.cur_symbol.set(symbol)
        self.cur_meta.set((f'0x{address:06x}' if address is not None else '?') +
                          (f'   ·   {unit}' if unit else '') +
                          (f'   ·   {row["size"]:,} B' if row.get('size') else ''))
        bits = [phase]
        if attempt:
            bits.append(f'attempt {attempt}')
        queue = activity.get('queue') or {}
        if queue.get('position') and queue.get('total'):
            bits.append(f'queue {queue["position"]:,}/{queue["total"]:,}')
        if queue.get('pass_number'):
            bits.append(f'pass {queue["pass_number"]}')
        if activity.get('words') is not None:
            bits.append(f'{activity["words"]} words off')
        bits.append(f'{elapsed:.0f}s ago' if elapsed < 600 else 'stale')
        if not pid:
            bits.append('worker stopped')
        elif activity.get('inferred'):
            bits.append('inferred from files')
        self.cur_phase.set('   ·   '.join(bits))

    def _draw_histogram(self, words):
        canvas = self.histogram
        canvas.delete('all')
        bins = ((0, 2, '1-2'), (3, 5, '3-5'), (6, 10, '6-10'), (11, 20, '11-20'),
                (21, 50, '21-50'), (51, 100, '51-100'), (101, 10 ** 9, '100+'))
        counts = [sum(1 for w in words if low <= w <= high) for low, high, _ in bins]
        peak = max(counts) or 1
        width, height = 420, 150
        left, bottom, top = 30, height - 24, 12
        span = (bottom - top) / peak
        step = (width - left - 8) / len(bins)
        for index, ((_, _, label), count) in enumerate(zip(bins, counts)):
            x = left + index * step + 3
            bar = count * span
            canvas.create_rectangle(x, bottom - bar, x + step - 6, bottom,
                                    fill=GREEN if index < 3 else AMBER if index == 3 else GREY,
                                    outline='')
            canvas.create_text(x + (step - 6) / 2, bottom - bar - 7, text=f'{count:,}',
                               fill=MUTED, font=('Segoe UI', 7))
            canvas.create_text(x + (step - 6) / 2, bottom + 8, text=label,
                               fill=MUTED, font=('Segoe UI', 7))
        canvas.create_line(left - 4, bottom, width - 4, bottom, fill=BORDER)

    def _update_sweep(self, ranked):
        try:
            stamp = (RUN / 'review.json').stat().st_mtime
        except OSError:
            stamp = None
        if stamp != self.review_stamp:
            report = read_json(RUN / 'review.json', {}) or {}
            self.review_rows = report.get('best_per_function')
            self.review_stamp = stamp
            self.near_index = {row['address']: row for row in (self.review_rows or [])
                               if row.get('best')}
        rows = [row for row in (self.review_rows or ranked)
                if row.get('best') and row.get('size')]
        builds = rows
        words = [row['best']['words'] for row in builds]
        near = sum(1 for w in words if w <= 20)
        close = sum(1 for w in words if w <= 5)
        attempts = len(self.trials)
        invalid = sum(1 for row in self.trials.values() if row['status'] == 'invalid_draft')
        errors = Counter((row.get('error') or '')[:44] for row in self.trials.values()
                         if row['status'] == 'invalid_draft')
        top = '; '.join(f'{text} ({count})' for text, count in errors.most_common(2))
        models = sum(1 for row in builds if row.get('status') != 'retained_build')
        self.funnel.set(f'{len(builds):,} closest builds   ·   {models:,} from the model   ·   '
                        f'{near:,} within 20 words   ·   {close:,} within 5 words')
        self.near_info.set(f'{invalid:,} drafts rejected before compiling'
                           + (f'  ·  top: {top}' if top else '')
                           + '  ·  * = wrong code size'
                           + '  ·  double-click a row to open its source')
        self._draw_histogram(words)
        ordered = sorted(builds, key=lambda row: (row['best']['actual_size'] != row['size'],
                                                  row['best']['words']))
        signature = tuple((row['address'], row['best']['words']) for row in ordered[:80])
        if signature == self.near_sig:
            return
        self.near_sig = signature
        selection = self.near_table.selection()
        self.near_table.delete(*self.near_table.get_children())
        for row in ordered[:80]:
            if row['status'] == 'retained_build':
                kind = 'seed'
            else:
                kind = 'model' if row['best']['actual_size'] == row['size'] else 'model*'
            self.near_table.insert('', 'end', iid=row['address'], values=(
                row['symbol'], row['best']['words'], f'{row["size"]:,}',
                kind, f'{match_percent(row):.2f}%'))
        if selection and self.near_table.exists(selection[0]):
            self.near_table.selection_set(selection[0])

    def _status(self, address):
        if address in self.c_reg:
            return 'Verified C', GREEN
        if address in self.asm_reg:
            return 'Assembly', BLUE
        if address in self.ready:
            return 'Ready for review', AMBER
        if address in self.tried:
            return 'Tried', PURPLE
        return 'Not started', GREY

    def _grid_layout(self, width, height):
        count = len(self.universe)
        for cell in range(11, 2, -1):
            cols = max(1, (width - 4) // cell)
            rows = math.ceil(count / cols)
            if rows * cell <= height:
                return cell, cols, rows
        cell = max(2, int(math.sqrt(max(1, width * height / max(1, count)))))
        cols = max(1, (width - 4) // cell)
        return cell, cols, math.ceil(count / cols)

    def _draw_grid(self):
        canvas = self.grid_canvas
        width = max(240, canvas.winfo_width())
        height = max(140, canvas.winfo_height())
        if not self.universe:
            return
        cell, cols, rows = self._grid_layout(width, height)
        signature = (width, height, len(self.universe), len(self.c_reg),
                     len(self.asm_reg), hash(frozenset(self.ready)),
                     hash(frozenset(self.tried)), self.current_addr)
        if signature == self.last_sig and canvas.find_all():
            return
        self.last_sig = signature
        self.grid_cell, self.grid_cols, self.grid_rows = cell, cols, rows
        canvas.delete('all')
        self.grid_cells = []
        inset = 1 if cell >= 4 else 0
        size = max(1, cell - inset)
        for index, row in enumerate(self.universe):
            address = row['address']
            color = self._status(address)[1]
            x = 2 + (index % cols) * cell
            y = 2 + (index // cols) * cell
            canvas.create_rectangle(x, y, x + size, y + size,
                                    fill=color, outline='', width=0)
            self.grid_cells.append(address)
        if self.current_addr is not None:
            address = self.current_addr
            try:
                index = next(i for i, row in enumerate(self.universe)
                             if row['address'] == address)
                x = 2 + (index % cols) * cell
                y = 2 + (index // cols) * cell
                canvas.create_rectangle(x - 2, y - 2, x + cell + 1, y + cell + 1,
                                        outline=RED, width=2)
            except StopIteration:
                pass
        self.legend.set(f'■ verified C {len(self.c_reg):,}   ■ assembly {len(self.asm_reg):,}   '
                        f'■ ready {len(self.ready & set(self.universe_by_addr)):,}   '
                        f'■ tried {len(self.tried & set(self.universe_by_addr)):,}   '
                        f'■ remaining')

    def _grid_address(self, event):
        if not self.grid_cells:
            return None
        if event.x < 2 or event.y < 2:
            return None
        col = (event.x - 2) // self.grid_cell
        row = (event.y - 2) // self.grid_cell
        if col >= self.grid_cols or row >= self.grid_rows:
            return None
        index = row * self.grid_cols + col
        return self.grid_cells[index] if index < len(self.grid_cells) else None

    def _grid_hover(self, event):
        address = self._grid_address(event)
        if address is None:
            self.tooltip.hide()
            return
        row = self.universe_by_addr.get(address) or {}
        status, _ = self._status(address)
        text = (f'0x{address:06x}  {row.get("name") or f"func_{address:x}"}\n'
                f'{row.get("unit") or "(unknown unit)"}   ·   {row.get("size", 0):,} bytes\n'
                f'{status}')
        self.tooltip.show(event.x_root, event.y_root, text)
        self.grid_info.set(f'0x{address:06x}   {row.get("name") or ""}   ·   '
                           f'{row.get("unit") or "unknown"}   ·   {row.get("size", 0):,} B   ·   {status}')

    def _grid_click(self, event):
        address = self._grid_address(event)
        if address is None:
            return
        row = self.universe_by_addr.get(address) or {}
        source = (self.c_reg.get(address) or self.asm_reg.get(address) or {}).get('source')
        if not source:
            candidate = self.best.get(f'0x{address:x}') or self.best.get(f'0x{address:06x}')
            if candidate:
                source = candidate['best']['source']
        if source:
            path = Path(source)
            if not path.is_absolute():
                path = (PROJECT / 'decomp' / 'config' / path).resolve()
            if path.is_file():
                try:
                    os.startfile(path)
                except OSError as exc:
                    self.grid_info.set(f'Could not open {path}: {exc}')
                return
        status, _ = self._status(address)
        self.grid_info.set(f'0x{address:06x}   {row.get("name") or ""}   ·   {status}   ·   '
                           f'{row.get("size", 0):,} bytes   ·   no recovered source to open')

    def _draw_pie(self, c_count, asm_count, ready, attempted):
        canvas = self.pie
        canvas.delete('all')
        width, height = 360, 218
        universe = set(self.universe_by_addr)
        c_set = set(self.c_reg) & universe
        asm_set = (set(self.asm_reg) & universe) - c_set
        excluded = c_set | asm_set
        c_only = len(c_set)
        asm_only = len(asm_set)
        ready_only = len((ready & universe) - excluded)
        tried_only = len((attempted & universe) - excluded - ready)
        remaining = max(0, len(universe) - c_only - asm_only - ready_only - tried_only)
        segments = (('Verified C', c_only, GREEN), ('Assembly', asm_only, BLUE),
                    ('Ready', ready_only, AMBER), ('Tried', tried_only, PURPLE),
                    ('Remaining', remaining, GREY))
        total = sum(value for _, value, _ in segments) or 1
        radius = 78
        cx, cy = 92, height / 2
        start = 90.0
        for _label, value, color in segments:
            if value <= 0:
                continue
            extent = -360.0 * value / total
            canvas.create_arc(cx - radius, cy - radius, cx + radius, cy + radius,
                              start=start, extent=extent, fill=color, outline=CARD, width=2)
            start += extent
        canvas.create_oval(cx - 48, cy - 48, cx + 48, cy + 48, fill=CARD, outline=CARD)
        canvas.create_text(cx, cy - 8, text=f'{100 * c_only / total:.1f}%',
                           fill=INK, font=('Segoe UI Semibold', 17))
        canvas.create_text(cx, cy + 13, text='C only', fill=MUTED, font=('Segoe UI', 8))
        legend_x = 196
        for index, (label, value, color) in enumerate(segments):
            y = 24 + index * 35
            canvas.create_rectangle(legend_x, y, legend_x + 11, y + 11, fill=color, outline='')
            canvas.create_text(legend_x + 18, y + 5, text=label, anchor='w',
                               fill=INK, font=('Segoe UI', 9))
            canvas.create_text(legend_x + 18, y + 17,
                               text=f'{value:,}  ({100 * value / total:.1f}%)', anchor='w',
                               fill=MUTED, font=('Segoe UI', 8))

    def _draw_bars(self):
        canvas = self.bars
        width = max(300, canvas.winfo_width())
        height = max(140, canvas.winfo_height())
        stats = self._unit_stats()
        canvas.delete('all')
        ranked = sorted(stats.items(),
                        key=lambda item: (-(item[1]['total'] - item[1]['c'] - item[1]['asm']),
                                          -item[1]['total'], item[0]))[:10]
        if not ranked:
            return
        label_width = 124
        bar_width = max(40, width - label_width - 74)
        scale = bar_width / max(1, max(data['total'] for _, data in ranked))
        y = 6
        step = max(15, min(20, (height - 8) // max(1, len(ranked))))
        for unit, data in ranked:
            name = unit if len(unit) <= 19 else unit[:18] + '…'
            canvas.create_text(4, y + 6, text=name, anchor='w', fill=INK,
                               font=('Segoe UI', 8))
            x = label_width
            for count, color in ((data['c'], GREEN), (data['asm'], BLUE)):
                span = count * scale
                if span:
                    canvas.create_rectangle(x, y, x + span, y + step - 5,
                                            fill=color, outline='')
                    x += span
            remaining = max(0, data['total'] - data['c'] - data['asm'])
            span = remaining * scale
            if span:
                canvas.create_rectangle(x, y, x + span, y + step - 5,
                                        fill=GREY, outline='')
            canvas.create_text(width - 4, y + 6,
                               text=f'{data["c"] + data["asm"]}/{data["total"]}',
                               anchor='e', fill=MUTED, font=('Segoe UI', 8))
            y += step


def main():
    RUN.mkdir(parents=True, exist_ok=True)
    root = tk.Tk()
    Dashboard(root)
    root.mainloop()


if __name__ == '__main__':
    main()
