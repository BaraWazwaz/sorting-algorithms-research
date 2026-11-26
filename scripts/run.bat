@echo off
setlocal

set "EXE=build\sorting_benchmark.exe"
if not exist "%EXE%" (
    echo [ERROR] Benchmark executable not found at %EXE%. Run scripts\build.bat first.
    exit /b 1
)

if "%~1"=="" (
    echo Usage: scripts\run.bat ^<pilot^|full^> [extra options, e.g. --force]
    exit /b 1
)

set "MODE=%~1"
shift

if /I "%MODE%"=="pilot" (
    "%EXE%" --pilot %1 %2 %3 %4
    exit /b %errorlevel%
)

if /I "%MODE%"=="full" (
    "%EXE%" --full %1 %2 %3 %4
    exit /b %errorlevel%
)

echo [ERROR] Unknown mode "%MODE%". Use "pilot" or "full".
exit /b 1

