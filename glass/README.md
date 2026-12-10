# SOR Decomp glass console

A Rust + Tauri 2 desktop front end for the Shadow of Rome decompilation. It
replaces the Tkinter dashboard as the primary view; the Python dashboard is kept
as a legacy reference.

The window is a borderless glass surface: animated ambient blobs, translucent
panels, a coverage ring, size-band progress, per-unit rankings, treemaps, a
function drawer, and a live worker console. It never edits the manifests.

## Run

Double-click `decomp/Open Decomp Dashboard.cmd`, or run the release binary:

```powershell
decomp\glass\src-tauri\target\release\sor-decomp-glass.exe
```

The release binary embeds `decomp/glass/ui`, so it runs without Node or a dev
server.

## Build

The Tauri build needs the MSVC environment for `cl`, `link` and `cargo`:

```powershell
cd decomp\glass\src-tauri
cmd /c '"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" && cargo build --release'
```

Rust 1.77+ is required (tested with 1.100.1). Output:

```
decomp\glass\src-tauri\target\release\sor-decomp-glass.exe
```

## Browser preview

The front end also runs as a static page when `window.__TAURI__` is absent. It
loads `decomp/glass/mock.json`, generated from the current build data:

```powershell
python decomp\glass\make_mock.py
python -m http.server 8765 --directory decomp\glass
```

Open <http://127.0.0.1:8765/ui/>. The mock file is deliberately outside `ui/`,
so it is not embedded in the desktop binary.

Regenerate the mock after registering functions to refresh the preview.

## Views

- **Overview** — exact functions/bytes ring, live worker state, verified/build/
  uncovered/combined cards, byte-size bands, closest files, and the largest exact
  and non-exact functions.
- **Files** — every translation unit sorted by closeness, with exact/build/
  uncovered counts, a near-build count, bytes left, search and filters. Click a
  row to open its function drawer; click a function to open the recovered source.
- **Map** — a byte-weighted treemap of all units, coloured by exact ratio; click a
  unit for a function treemap (green exact, blue build, grey assembly, red
  uncovered). The active worker function pulses, and the map fills any window
  size without distorting text.
- **Worker** — current symbol, phase, pass, attempt and queue, start/stop
  controls, and a live activity log.

The UI polls a cheap stamp; the full snapshot is rebuilt only when the verified
manifest, assembly manifest, build coverage, worker state or STOP file changes.
Worker liveness checks the actual process image, so a stale `worker.pid` is shown
as stopped rather than live.

## Data sources

| Source | Used for |
| --- | --- |
| `decomp/build/retail-functions.json` | 5,456 debug-derived ranges and sizes |
| `decomp/config/retail-functions.json` | byte-exact C functions |
| `decomp/config/asm-functions.json` | verified assembly ranges |
| `decomp/build/build-coverage.json` | compiling non-exact builds (`triage`, `draft`, `model`) |
| `decomp/build/local-decomp-sweep/current.json` | live worker address/symbol/phase/queue |
| `decomp/build/local-decomp-sweep/worker.pid` + `STOP` | worker process and stop request |

Absolute source paths left over from the old `E:\New folder` layout are remapped
to the current project root.

## Worker control

The console starts the worker through the headless controller; it does not open
Tkinter:

```powershell
python -B decomp\tools\worker_control.py start --passes 3 --attempts 2 --target 90 --type-repair --retry-scope built
python -B decomp\tools\worker_control.py stop
```

`worker_control.py` owns the shared model/startup constants. It starts Ollama if
needed, unloads other models, seeds from `local-decomp-14b` and the current run,
and writes `worker.pid`. Stop writes `STOP`; the worker exits after the current
attempt. Registration of exact matches stays in the Python finisher and
`register_function.py`, not the UI.

## Files

```
decomp/glass/
  ui/                 index.html, styles.css, app.js
  src-tauri/          Cargo.toml, tauri.conf.json, build.rs, icons/
  src-tauri/src/      main.rs (snapshot, stamp, worker, window commands)
  make_mock.py        live JSON -> mock.json for browser preview
  make_icons.py       generated icon set
  mock.json           preview data (not shipped)
```
