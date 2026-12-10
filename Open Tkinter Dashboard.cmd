@echo off
where pythonw.exe >nul 2>nul
if errorlevel 1 (
    echo Python with Tkinter is required to open the legacy dashboard.
    pause
    exit /b 1
)
start "" pythonw.exe -B "%~dp0tools\local_decomp_dashboard.py"
