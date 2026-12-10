"""Minimal Win32 debugger for a 32-bit process (mwccps2.exe), from 64-bit Python.

Used by regtrace.py. It starts a process under the debug API, plants int3
breakpoints at fixed addresses, and calls a Python callback with the thread
context and a memory reader each time one is hit. It has no other features.
"""

import ctypes
import ctypes.wintypes as wt
import struct
import subprocess

k32 = ctypes.WinDLL('kernel32', use_last_error=True)

DEBUG_ONLY_THIS_PROCESS = 0x2
CREATE_NO_WINDOW = 0x08000000
DBG_CONTINUE = 0x00010002
DBG_EXCEPTION_NOT_HANDLED = 0x80010001
INFINITE = 0xFFFFFFFF

EXCEPTION_DEBUG_EVENT = 1
CREATE_THREAD_DEBUG_EVENT = 2
CREATE_PROCESS_DEBUG_EVENT = 3
EXIT_THREAD_DEBUG_EVENT = 4
EXIT_PROCESS_DEBUG_EVENT = 5
LOAD_DLL_DEBUG_EVENT = 6

BREAKPOINTS = (0x80000003, 0x4000001F)   # native and WOW64 int3
SINGLE_STEPS = (0x80000004, 0x4000001E)

WOW64_CONTEXT_FULL = 0x10000 | 0x1 | 0x2 | 0x4
THREAD_ALL_ACCESS = 0x1FFFFF


class STARTUPINFO(ctypes.Structure):
    _fields_ = [('cb', wt.DWORD), ('lpReserved', wt.LPWSTR),
                ('lpDesktop', wt.LPWSTR), ('lpTitle', wt.LPWSTR),
                ('dwX', wt.DWORD), ('dwY', wt.DWORD), ('dwXSize', wt.DWORD),
                ('dwYSize', wt.DWORD), ('dwXCountChars', wt.DWORD),
                ('dwYCountChars', wt.DWORD), ('dwFillAttribute', wt.DWORD),
                ('dwFlags', wt.DWORD), ('wShowWindow', wt.WORD),
                ('cbReserved2', wt.WORD), ('lpReserved2', ctypes.c_void_p),
                ('hStdInput', wt.HANDLE), ('hStdOutput', wt.HANDLE),
                ('hStdError', wt.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [('hProcess', wt.HANDLE), ('hThread', wt.HANDLE),
                ('dwProcessId', wt.DWORD), ('dwThreadId', wt.DWORD)]


class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [('code', wt.DWORD), ('pid', wt.DWORD), ('tid', wt.DWORD),
                ('_pad', wt.DWORD), ('u', ctypes.c_ubyte * 176)]


class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [('ContextFlags', wt.DWORD)] + \
        [(n, wt.DWORD) for n in ('Dr0', 'Dr1', 'Dr2', 'Dr3', 'Dr6', 'Dr7')] + \
        [('FloatSave', ctypes.c_ubyte * 112)] + \
        [(n, wt.DWORD) for n in ('SegGs', 'SegFs', 'SegEs', 'SegDs', 'Edi',
                                 'Esi', 'Ebx', 'Edx', 'Ecx', 'Eax', 'Ebp',
                                 'Eip', 'SegCs', 'EFlags', 'Esp', 'SegSs')] + \
        [('ExtendedRegisters', ctypes.c_ubyte * 512)]


k32.WaitForDebugEvent.argtypes = [ctypes.POINTER(DEBUG_EVENT), wt.DWORD]
k32.ContinueDebugEvent.argtypes = [wt.DWORD, wt.DWORD, wt.DWORD]
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p,
                                  ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.WriteProcessMemory.argtypes = k32.ReadProcessMemory.argtypes
k32.FlushInstructionCache.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_size_t]
k32.OpenThread.restype = wt.HANDLE
k32.OpenThread.argtypes = [wt.DWORD, wt.BOOL, wt.DWORD]
k32.Wow64GetThreadContext.argtypes = [wt.HANDLE, ctypes.POINTER(WOW64_CONTEXT)]
k32.Wow64SetThreadContext.argtypes = [wt.HANDLE, ctypes.POINTER(WOW64_CONTEXT)]
k32.CloseHandle.argtypes = [wt.HANDLE]
k32.GetExitCodeProcess.argtypes = [wt.HANDLE, ctypes.POINTER(wt.DWORD)]


class Process:
    def __init__(self, handle):
        self.handle = handle

    def read(self, address, size):
        buf = ctypes.create_string_buffer(size)
        got = ctypes.c_size_t()
        if not k32.ReadProcessMemory(self.handle, address, buf, size, ctypes.byref(got)):
            raise OSError('read %#x+%d failed (%d)' % (address, size, ctypes.get_last_error()))
        return buf.raw[:got.value]

    def write(self, address, data):
        got = ctypes.c_size_t()
        if not k32.WriteProcessMemory(self.handle, address, data, len(data), ctypes.byref(got)):
            raise OSError('write %#x failed (%d)' % (address, ctypes.get_last_error()))
        k32.FlushInstructionCache(self.handle, address, len(data))

    def u8(self, a): return self.read(a, 1)[0]
    def s8(self, a): return struct.unpack('<b', self.read(a, 1))[0]
    def u16(self, a): return struct.unpack('<H', self.read(a, 2))[0]
    def s16(self, a): return struct.unpack('<h', self.read(a, 2))[0]
    def u32(self, a): return struct.unpack('<I', self.read(a, 4))[0]
    def s32(self, a): return struct.unpack('<i', self.read(a, 4))[0]

    def cstr(self, a, limit=256):
        data = self.read(a, limit)
        return data.split(b'\0', 1)[0].decode('latin-1')


def run(argv, breakpoints, cwd=None, timeout_events=50_000_000):
    """Run argv under the debugger.

    breakpoints maps an address to callback(proc, ctx). Returns
    (exit_code, stdout_text). stdout and stderr are captured together.
    """
    si = STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    cmd = subprocess.list2cmdline([str(a) for a in argv])
    # Capture output through a pipe the child inherits.
    import msvcrt
    import os
    import threading
    rfd, wfd = os.pipe()
    whandle = msvcrt.get_osfhandle(wfd)
    os.set_handle_inheritable(whandle, True)
    si.dwFlags = 0x100  # STARTF_USESTDHANDLES
    si.hStdOutput = whandle
    si.hStdError = whandle
    si.hStdInput = None
    ok = k32.CreateProcessW(None, ctypes.create_unicode_buffer(cmd), None, None,
                            True, DEBUG_ONLY_THIS_PROCESS | CREATE_NO_WINDOW,
                            None, cwd, ctypes.byref(si), ctypes.byref(pi))
    os.close(wfd)
    if not ok:
        os.close(rfd)
        raise OSError('CreateProcess failed (%d)' % ctypes.get_last_error())
    chunks = []
    reader = threading.Thread(target=lambda: chunks.append(os.read(rfd, 1 << 20) or b'') or
                              _drain(rfd, chunks), daemon=True)
    reader.start()

    proc = Process(pi.hProcess)
    original = {}
    threads = {pi.dwThreadId: pi.hThread}
    rearm = {}          # tid -> address to rearm after a single step
    planted = False
    exit_code = None
    event = DEBUG_EVENT()
    while True:
        if not k32.WaitForDebugEvent(ctypes.byref(event), INFINITE):
            raise OSError('WaitForDebugEvent failed (%d)' % ctypes.get_last_error())
        status = DBG_CONTINUE
        code = event.code
        raw = bytes(event.u)
        if code == CREATE_PROCESS_DEBUG_EVENT:
            hfile = struct.unpack_from('<Q', raw, 0)[0]
            if hfile:
                k32.CloseHandle(hfile)
            if not planted:
                for address in breakpoints:
                    original[address] = proc.read(address, 1)
                    proc.write(address, b'\xcc')
                planted = True
        elif code == CREATE_THREAD_DEBUG_EVENT:
            threads[event.tid] = struct.unpack_from('<Q', raw, 0)[0]
        elif code == LOAD_DLL_DEBUG_EVENT:
            hfile = struct.unpack_from('<Q', raw, 0)[0]
            if hfile:
                k32.CloseHandle(hfile)
        elif code == EXIT_PROCESS_DEBUG_EVENT:
            exit_code = struct.unpack_from('<I', raw, 0)[0]
            k32.ContinueDebugEvent(event.pid, event.tid, DBG_CONTINUE)
            break
        elif code == EXCEPTION_DEBUG_EVENT:
            exc = struct.unpack_from('<I', raw, 0)[0]
            addr = struct.unpack_from('<Q', raw, 16)[0]
            th = threads.get(event.tid) or k32.OpenThread(THREAD_ALL_ACCESS, False, event.tid)
            threads[event.tid] = th
            if exc in BREAKPOINTS and addr in original:
                ctx = WOW64_CONTEXT()
                ctx.ContextFlags = WOW64_CONTEXT_FULL
                k32.Wow64GetThreadContext(th, ctypes.byref(ctx))
                ctx.Eip = addr
                breakpoints[addr](proc, ctx)
                proc.write(addr, original[addr])
                ctx.EFlags |= 0x100
                k32.Wow64SetThreadContext(th, ctypes.byref(ctx))
                rearm[event.tid] = addr
            elif exc in BREAKPOINTS:
                pass   # loader breakpoints
            elif exc in SINGLE_STEPS and event.tid in rearm:
                proc.write(rearm.pop(event.tid), b'\xcc')
            else:
                status = DBG_EXCEPTION_NOT_HANDLED
        k32.ContinueDebugEvent(event.pid, event.tid, status)
    reader.join(5)
    k32.CloseHandle(pi.hThread)
    k32.CloseHandle(pi.hProcess)
    return exit_code, b''.join(chunks).decode('latin-1', 'replace')


def _drain(fd, chunks):
    import os
    while True:
        data = os.read(fd, 1 << 20)
        if not data:
            break
        chunks.append(data)
    os.close(fd)
