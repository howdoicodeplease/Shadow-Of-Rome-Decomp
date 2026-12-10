"""Headless control for the local decompilation worker.

The Rust glass console calls this script to start or stop `local_decomp.py`.
It deliberately imports no Tkinter: the desktop front end is Tauri, and the
worker is a normal background process. Keep the spawn flags and model handling
in sync with `local_decomp_dashboard.start_worker`.
"""

import argparse
import ctypes
from ctypes import wintypes
import json
import os
from pathlib import Path
import subprocess
import sys
from time import sleep
from urllib.error import URLError
from urllib.request import ProxyHandler, Request, build_opener


PROJECT = Path(__file__).resolve().parents[2]
BUILD = PROJECT / 'decomp' / 'build'
RUN = Path(os.environ.get('LOCAL_DECOMP_RUN', BUILD / 'local-decomp-sweep'))
RUNTIME = BUILD / 'local-runtime'
MODEL = 'qwen3-coder:30b'
API = 'http://127.0.0.1:11434/api/'
PID_PATH = RUN / 'worker.pid'
STATE = RUN / 'current.json'
STOP_PATH = RUN / 'STOP'
LOG = RUN / 'worker.out.log'
ERROR_LOG = RUN / 'worker.err.log'
HIDDEN = getattr(subprocess, 'CREATE_NO_WINDOW', 0)


def worker_pid():
    """Return the pid only when it is a live python process."""
    try:
        pid = int(PID_PATH.read_text(encoding='utf-8').strip().lstrip('\ufeff'))
        if pid <= 0:
            return None
    except (OSError, ValueError):
        return None
    kernel = ctypes.WinDLL('kernel32', use_last_error=True)
    kernel.OpenProcess.argtypes = (wintypes.DWORD, wintypes.BOOL, wintypes.DWORD)
    kernel.OpenProcess.restype = wintypes.HANDLE
    kernel.QueryFullProcessImageNameW.argtypes = (
        wintypes.HANDLE, wintypes.DWORD, wintypes.LPWSTR, ctypes.POINTER(wintypes.DWORD))
    kernel.GetExitCodeProcess.argtypes = (wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD))
    kernel.CloseHandle.argtypes = (wintypes.HANDLE,)
    handle = kernel.OpenProcess(0x1000, False, pid)
    if not handle:
        return None
    try:
        code = wintypes.DWORD()
        name = ctypes.create_unicode_buffer(32768)
        length = wintypes.DWORD(len(name))
        if (kernel.GetExitCodeProcess(handle, ctypes.byref(code)) and code.value == 259
                and kernel.QueryFullProcessImageNameW(handle, 0, name, ctypes.byref(length))
                and Path(name.value).name.lower() in ('python.exe', 'pythonw.exe')):
            return pid
        return None
    finally:
        kernel.CloseHandle(handle)


def ollama(route, body=None):
    request = Request(API + route, None if body is None else json.dumps(body).encode(),
                      {'Content-Type': 'application/json'})
    with build_opener(ProxyHandler({})).open(request, timeout=4) as response:
        return json.load(response)


def spawn(command, stdout, stderr, env=None, append=False):
    mode = 'a' if append else 'w'
    with stdout.open(mode, encoding='utf-8') as out, stderr.open(mode, encoding='utf-8') as err:
        return subprocess.Popen(command, cwd=PROJECT, env=env, stdin=subprocess.DEVNULL,
                                stdout=out, stderr=err, creationflags=HIDDEN)


def start_worker(passes, attempts, threshold, type_repair, retry_scope='built'):
    running = worker_pid()
    if running:
        return running
    RUN.mkdir(parents=True, exist_ok=True)
    try:
        tags = ollama('tags')
    except (URLError, TimeoutError):
        executable = RUNTIME / 'ollama.exe'
        if not executable.is_file():
            raise RuntimeError(f'Ollama executable missing at {executable}')
        env = dict(os.environ, OLLAMA_HOST='127.0.0.1:11434',
                   OLLAMA_MODELS=str(RUNTIME / 'models'), OLLAMA_NO_CLOUD='1',
                   OLLAMA_NUM_PARALLEL='1', OLLAMA_MAX_LOADED_MODELS='1')
        server = spawn([str(executable), 'serve'], RUNTIME / 'server.out.log',
                       RUNTIME / 'server.err.log', env, append=True)
        for _ in range(20):
            try:
                tags = ollama('tags')
                break
            except (URLError, TimeoutError):
                if server.poll() is not None:
                    raise RuntimeError('Ollama stopped during startup. See server.err.log.')
                sleep(0.5)
        else:
            raise RuntimeError('Ollama did not become ready.')
    if MODEL not in {item['name'] for item in tags.get('models', [])}:
        raise RuntimeError(f'{MODEL} is missing from the Ollama server.')
    # Ollama can wedge when a larger model is loaded while the previous one is
    # still resident. Unload everything else before the worker starts.
    try:
        for item in ollama('ps').get('models', []):
            if item.get('name') != MODEL:
                ollama('generate', {'model': item['name'], 'keep_alive': 0})
    except (URLError, TimeoutError):
        pass
    STOP_PATH.unlink(missing_ok=True)
    python = Path(sys.executable).with_name('python.exe')
    command = [str(python), '-u', '-B', str(PROJECT / 'decomp/tools/local_decomp.py'),
               '--model', MODEL, '--output', str(RUN), '--hours', '48',
               '--passes', str(passes), '--attempts', str(attempts), '--target', str(threshold),
               '--retry-scope', retry_scope]
    for seed in ('local-decomp-14b', 'local-decomp-sweep'):
        path = BUILD / seed
        if path.is_dir() and path != RUN:
            command += ['--seed-from', str(path)]
    if type_repair:
        command.append('--type-repair')
    worker = spawn(command, LOG, ERROR_LOG, append=True)
    PID_PATH.write_text(f'{worker.pid}\n', encoding='utf-8')
    return worker.pid


def stop_worker():
    RUN.mkdir(parents=True, exist_ok=True)
    STOP_PATH.write_text('stop\n', encoding='utf-8')
    return worker_pid()


def main():
    parser = argparse.ArgumentParser(description='Start or stop the SOR decompilation worker.')
    sub = parser.add_subparsers(dest='command', required=True)
    start = sub.add_parser('start')
    start.add_argument('--passes', type=int, default=3)
    start.add_argument('--attempts', type=int, default=2)
    start.add_argument('--target', type=float, default=90)
    start.add_argument('--type-repair', action='store_true')
    start.add_argument('--retry-scope', default='built', choices=('built', 'near', 'all'))
    sub.add_parser('stop')
    args = parser.parse_args()
    try:
        if args.command == 'stop':
            pid = stop_worker()
            print(json.dumps({'ok': True, 'action': 'stop', 'pid': pid}))
        else:
            pid = start_worker(args.passes, args.attempts, args.target,
                               args.type_repair, args.retry_scope)
            print(json.dumps({'ok': True, 'action': 'start', 'pid': pid}))
    except Exception as error:
        print(json.dumps({'ok': False, 'error': str(error)}), file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
