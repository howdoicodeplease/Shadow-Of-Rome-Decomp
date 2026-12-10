@echo off
rem Build and verify the decomp from your own Shadow of Rome (Europe) disc image.
rem Double-click to pick the ISO, or drag the ISO onto this file.
setlocal
cd /d "%~dp0.."
set "PY="
where py >nul 2>nul && py -3.12 -c "" >nul 2>nul && set "PY=py -3.12"
if not defined PY where python >nul 2>nul && set "PY=python"
if not defined PY (
  echo Python 3.12 or newer is needed: https://www.python.org/downloads/
  echo Tick "Add python.exe to PATH" during the install, then run this again.
  pause
  exit /b 2
)
%PY% -B "%~dp0tools\iso_setup.py" %*
set "RC=%ERRORLEVEL%"
echo.
pause
exit /b %RC%
