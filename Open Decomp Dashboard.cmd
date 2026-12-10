@echo off
set "APP=%~dp0glass\src-tauri\target\release\sor-decomp-glass.exe"
if not exist "%APP%" (
    echo The Rust glass console is not built yet.
    echo Run: cargo build --release in decomp\glass\src-tauri
    echo See decomp\glass\README.md
    pause
    exit /b 1
)
start "" "%APP%"
