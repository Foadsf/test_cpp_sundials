@echo off
setlocal enabledelayedexpansion

REM === Sundials Minimal Build Script ===

set "ENV_NAME=sundials-test"
set "BUILD_DIR=build"

REM 1. Initialize Conda
set "CONDA_ROOT=%USERPROFILE%\AppData\Local\miniconda3"
if not exist "%CONDA_ROOT%" set "CONDA_ROOT=%USERPROFILE%\miniconda3"

if not exist "%CONDA_ROOT%\Scripts\activate.bat" (
    echo ERROR: Conda not found at %CONDA_ROOT%
    exit /b 1
)

call "%CONDA_ROOT%\Scripts\activate.bat" "%CONDA_ROOT%"

REM 2. Check/Create Environment
REM We explicitly install 'ninja' here to ensure it's available in the path
conda info --envs | findstr /C:"%ENV_NAME%" >nul 2>&1
if errorlevel 1 (
    echo.
    echo === Creating Conda environment ===
    call conda create -n %ENV_NAME% -c conda-forge sundials cmake pkg-config ninja -y
    if errorlevel 1 exit /b 1
)

REM 3. Activate Environment
if not "%CONDA_DEFAULT_ENV%"=="%ENV_NAME%" (
    echo.
    echo === Activating environment ===
    call conda activate %ENV_NAME%
    if errorlevel 1 exit /b 1
)

REM 4. Setup Visual Studio Compiler
where cl >nul 2>&1
if errorlevel 1 (
    echo.
    echo === Setting up Visual Studio environment ===
    if exist "%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" (
        call "%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
    ) else if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" (
        call "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
    ) else (
        echo ERROR: Could not find vcvars64.bat.
        exit /b 1
    )
)

REM 5. Configure CMake
echo.
echo === Configuring with CMake ===

REM CLEANUP: Remove old build dir to prevent Ninja/VS generator conflicts
if exist "%BUILD_DIR%" (
    echo Cleaning previous build configuration...
    rmdir /s /q "%BUILD_DIR%"
)
mkdir "%BUILD_DIR%"

REM Try configuring with Ninja
cmake -B "%BUILD_DIR%" -S . -G "Ninja"
if errorlevel 1 (
    echo Ninja configuration failed. Retrying with default VS generator...
    REM Clean up failed Ninja attempt
    rmdir /s /q "%BUILD_DIR%"
    mkdir "%BUILD_DIR%"
    cmake -B "%BUILD_DIR%" -S .
    if errorlevel 1 (
        echo CMake configuration failed completely.
        exit /b 1
    )
)

REM 6. Build
echo.
echo === Building ===
cmake --build "%BUILD_DIR%" --config Release
if errorlevel 1 exit /b 1

REM 7. Run
echo.
echo === Running Example ===
REM Check release folder (VS Generator) or root folder (Ninja Generator)
if exist "%BUILD_DIR%\Release\test_sundials.exe" (
    "%BUILD_DIR%\Release\test_sundials.exe"
) else if exist "%BUILD_DIR%\test_sundials.exe" (
    "%BUILD_DIR%\test_sundials.exe"
) else (
    echo ERROR: Executable not found. Build may have failed.
    exit /b 1
)

endlocal