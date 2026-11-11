import ctypes
import json
import os
import subprocess
import sys
import time
from ctypes import wintypes
from pathlib import Path


class StartupInfo(ctypes.Structure):
    _fields_ = [
        ("cb", wintypes.DWORD), ("lpReserved", wintypes.LPWSTR), ("lpDesktop", wintypes.LPWSTR),
        ("lpTitle", wintypes.LPWSTR), ("dwX", wintypes.DWORD), ("dwY", wintypes.DWORD),
        ("dwXSize", wintypes.DWORD), ("dwYSize", wintypes.DWORD),
        ("dwXCountChars", wintypes.DWORD), ("dwYCountChars", wintypes.DWORD),
        ("dwFillAttribute", wintypes.DWORD), ("dwFlags", wintypes.DWORD),
        ("wShowWindow", wintypes.WORD), ("cbReserved2", wintypes.WORD),
        ("lpReserved2", ctypes.POINTER(ctypes.c_byte)),
        ("hStdInput", wintypes.HANDLE), ("hStdOutput", wintypes.HANDLE), ("hStdError", wintypes.HANDLE),
    ]


class ProcessInfo(ctypes.Structure):
    _fields_ = [("hProcess", wintypes.HANDLE), ("hThread", wintypes.HANDLE),
                ("dwProcessId", wintypes.DWORD), ("dwThreadId", wintypes.DWORD)]


user32 = ctypes.WinDLL("user32", use_last_error=True)
kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
user32.CreateDesktopW.argtypes = [wintypes.LPCWSTR, wintypes.LPCWSTR, ctypes.c_void_p,
                                  wintypes.DWORD, wintypes.DWORD, ctypes.c_void_p]
user32.CreateDesktopW.restype = wintypes.HANDLE
user32.GetForegroundWindow.restype = wintypes.HWND
user32.CloseDesktop.argtypes = [wintypes.HANDLE]
kernel32.CreateProcessW.argtypes = [wintypes.LPCWSTR, wintypes.LPWSTR, ctypes.c_void_p, ctypes.c_void_p,
                                   wintypes.BOOL, wintypes.DWORD, ctypes.c_void_p, wintypes.LPCWSTR,
                                   ctypes.POINTER(StartupInfo), ctypes.POINTER(ProcessInfo)]
kernel32.WaitForSingleObject.argtypes = [wintypes.HANDLE, wintypes.DWORD]
kernel32.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
kernel32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
kernel32.CloseHandle.argtypes = [wintypes.HANDLE]


runner = Path(sys.argv[1]).resolve()
args = sys.argv[2:]
foreground = user32.GetForegroundWindow()
name = "EUITextArea" + str(os.getpid())
desktop = user32.CreateDesktopW(name, None, None, 0, 0x01FF, None)
if not desktop:
    raise ctypes.WinError(ctypes.get_last_error())
process = ProcessInfo()
try:
    os.environ.update(QT_QPA_PLATFORM="windows", EUI_ISOLATED_DESKTOP="1",
                      QT_QPA_FONTDIR=str(Path(os.environ["WINDIR"]) / "Fonts"))
    startup = StartupInfo()
    startup.cb = ctypes.sizeof(startup)
    startup.dwFlags = 1
    startup.wShowWindow = 4
    startup.lpDesktop = "WinSta0\\" + name
    command = subprocess.list2cmdline([str(runner), *args])
    if not kernel32.CreateProcessW(None, ctypes.create_unicode_buffer(command), None, None, False,
                                   0, None, str(Path.cwd()), ctypes.byref(startup), ctypes.byref(process)):
        raise ctypes.WinError(ctypes.get_last_error())
    deadline = time.monotonic() + 30
    while kernel32.WaitForSingleObject(process.hProcess, 100) != 0 and time.monotonic() < deadline:
        pass
    if kernel32.WaitForSingleObject(process.hProcess, 0) != 0:
        raise TimeoutError("Native focus probe timed out")
    code = wintypes.DWORD()
    kernel32.GetExitCodeProcess(process.hProcess, ctypes.byref(code))
    outcome = {"exitCode": code.value, "foregroundUnchanged": foreground == user32.GetForegroundWindow(),
               "desktopSwitched": False, "desktop": name}
    Path(args[0] + ".launcher.json").write_text(json.dumps(outcome, indent=2), encoding="utf-8")
    print(outcome, flush=True)
    sys.exit(code.value)
finally:
    if process.hProcess and kernel32.WaitForSingleObject(process.hProcess, 0) != 0:
        kernel32.TerminateProcess(process.hProcess, 1)
        kernel32.WaitForSingleObject(process.hProcess, 5000)
    if process.hThread:
        kernel32.CloseHandle(process.hThread)
    if process.hProcess:
        kernel32.CloseHandle(process.hProcess)
    user32.CloseDesktop(desktop)
