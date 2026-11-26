@echo off
setlocal

if not exist "build\CTestTestfile.cmake" (
    echo [ERROR] Build directory not found. Run scripts\build.bat first.
    exit /b 1
)

ctest --test-dir build --output-on-failure
if errorlevel 1 (
    echo [ERROR] One or more correctness tests failed.
    exit /b 1
)

echo [OK] All correctness tests passed.
endlocal

