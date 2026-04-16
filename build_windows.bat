@echo off
REM ============================================================
REM OpenMC Gamma-Only Windows Build Script
REM Requires: Visual Studio 2022, vcpkg, CMake
REM ============================================================

setlocal

REM ---- Configuration ----
set VCPKG_ROOT=%~1
if "%VCPKG_ROOT%"=="" (
    echo Usage: build_windows.bat [vcpkg_root_path]
    echo Example: build_windows.bat C:\vcpkg
    exit /b 1
)

set BUILD_DIR=build_windows
set INSTALL_DIR=install_windows

echo ============================================================
echo  OpenMC Gamma-Only - Windows Build
echo ============================================================
echo  VCPKG_ROOT: %VCPKG_ROOT%
echo  Build Dir:  %BUILD_DIR%
echo  Install Dir: %INSTALL_DIR%
echo ============================================================

REM ---- Configure ----
echo.
echo [1/3] Configuring with CMake...
cmake -B %BUILD_DIR% -G "Visual Studio 17 2022" -A x64 ^
  -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake ^
  -DOPENMC_GAMMA_ONLY=ON ^
  -DOPENMC_USE_OPENMP=ON ^
  -DOPENMC_BUILD_TESTS=OFF ^
  -DOPENMC_USE_DAGMC=OFF ^
  -DOPENMC_USE_MPI=OFF ^
  -DOPENMC_USE_LIBMESH=OFF ^
  -DOPENMC_USE_UWUW=OFF ^
  -DOPENMC_FORCE_VENDORED_LIBS=ON ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_INSTALL_PREFIX=%INSTALL_DIR%

if %ERRORLEVEL% neq 0 (
    echo CMake configuration FAILED!
    exit /b 1
)

REM ---- Build ----
echo.
echo [2/3] Building...
cmake --build %BUILD_DIR% --config Release -j

if %ERRORLEVEL% neq 0 (
    echo Build FAILED!
    exit /b 1
)

REM ---- Install ----
echo.
echo [3/3] Installing...
cmake --install %BUILD_DIR% --config Release

if %ERRORLEVEL% neq 0 (
    echo Install FAILED!
    exit /b 1
)

echo.
echo ============================================================
echo  Build SUCCESS!
echo  Executable: %BUILD_DIR%\bin\Release\openmc.exe
echo  Installed to: %INSTALL_DIR%
echo ============================================================
echo.
echo  Next steps:
echo  1. Ensure HDF5 DLLs are in your PATH
echo  2. Set OPENMC_CROSS_SECTIONS to your cross_sections.xml
echo  3. Run: openmc.exe

endlocal
