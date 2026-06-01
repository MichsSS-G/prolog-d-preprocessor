@echo off
chcp 65001 > nul

cd /d "%~dp0.."

echo Prolog-D Preprocessor
echo.

set /p INPUT_FILE=Enter input .pld file path: 
set /p OUTPUT_FILE=Enter output .pl file path: 

echo.
echo Configuring CMake...
cmake -S . -B build

if errorlevel 1 (
    echo CMake configuration failed.
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build build --config Debug

if errorlevel 1 (
    echo Build failed.
    pause
    exit /b 1
)

echo.
echo Running preprocessor...

if exist "build\Debug\prolog_d_preprocessor.exe" (
    "build\Debug\prolog_d_preprocessor.exe" "%INPUT_FILE%" "%OUTPUT_FILE%"
) else if exist "build\prolog_d_preprocessor.exe" (
    "build\prolog_d_preprocessor.exe" "%INPUT_FILE%" "%OUTPUT_FILE%"
) else (
    echo Executable file was not found.
    pause
    exit /b 1
)

if errorlevel 1 (
    echo Preprocessor failed.
    pause
    exit /b 1
)

echo.
echo Done. Output file: %OUTPUT_FILE%
pause