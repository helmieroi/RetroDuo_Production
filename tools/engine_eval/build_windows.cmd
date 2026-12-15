@echo off
rem Build the P00 headless harnesses on Windows with MSVC + Ninja.
rem Usage: tools\engine_eval\build_windows.cmd [build_dir] [ON|OFF for ASan]
rem Requires: Visual Studio 2022 C++ tools, Android SDK CMake 3.22.1 (ninja).
setlocal
set "ROOT=%~dp0..\.."
set "BUILD=%~1"
if "%BUILD%"=="" set "BUILD=%ROOT%\build\engine_eval\windows-x64"
set "ASAN=%~2"
if "%ASAN%"=="" set "ASAN=OFF"
if "%ANDROID_HOME%"=="" set "ANDROID_HOME=%LOCALAPPDATA%\Android\Sdk"
set "CMAKE_BIN=%ANDROID_HOME%\cmake\3.22.1\bin"
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%i"
if not exist "%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat" (
  echo MSVC x64 tools not found & exit /b 1
)
call "%VSINSTALL%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
"%CMAKE_BIN%\cmake.exe" -S "%~dp0." -B "%BUILD%" -G Ninja ^
  -DCMAKE_MAKE_PROGRAM="%CMAKE_BIN%\ninja.exe" -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DEVAL_ASAN=%ASAN% || exit /b 1
"%CMAKE_BIN%\cmake.exe" --build "%BUILD%" || exit /b 1
echo BUILD OK: %BUILD%
