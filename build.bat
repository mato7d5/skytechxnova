@echo off
rem Builds SkytechX Nova with MSVC, CMake and Ninja.
rem
rem   build.bat                  build with the current configuration (Release if there is none)
rem   build.bat debug|release    switch the configuration, then build
rem   build.bat deploy           build, then copy the Qt DLLs next to the executable
rem   build.bat clean            rebuild everything
rem   The arguments can be combined: build.bat release deploy
rem
rem Paths can be overridden with the environment variables VCVARS and QT_DIR.
setlocal

rem Saved before the argument loop: shift also moves %0
set "ROOT=%~dp0"

if not defined VCVARS set "VCVARS=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
if not defined QT_DIR set "QT_DIR=D:/dev/Qt/6.12.0/msvc2022_64"

set "CONFIG="
set "DEPLOY="
set "CLEAN="

:args
if "%~1"=="" goto args_done
if /i "%~1"=="debug"   set "CONFIG=Debug"& shift & goto args
if /i "%~1"=="release" set "CONFIG=Release"& shift & goto args
if /i "%~1"=="deploy"  set "DEPLOY=1"& shift & goto args
if /i "%~1"=="clean"   set "CLEAN=--clean-first"& shift & goto args
echo Unknown argument: %~1
echo Usage: build.bat [debug^|release] [deploy] [clean]
exit /b 2
:args_done

cd /d "%ROOT%"

if not exist "%VCVARS%" goto no_vcvars
if not exist "%QT_DIR%" goto no_qt
call "%VCVARS%" >nul 2>nul
where cl >nul 2>nul || goto no_cl

if not exist "build\build.ninja" if not defined CONFIG set "CONFIG=Release"
if not defined CONFIG goto compile

echo === Configuring: %CONFIG% ===
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=%CONFIG% "-DCMAKE_PREFIX_PATH=%QT_DIR%" || goto failed

:compile
echo === Building ===
cmake --build build %CLEAN% || goto failed

if not defined DEPLOY goto done
echo === Copying Qt DLLs ===
cmake --build build --target deploy || goto failed

:done
echo.
echo === BUILD OK: %ROOT%build\skytechx_nova.exe ===
exit /b 0

:no_vcvars
echo vcvars64.bat not found: "%VCVARS%"
echo Set the VCVARS environment variable to its full path.
exit /b 1

:no_qt
echo Qt not found: "%QT_DIR%"
echo Set the QT_DIR environment variable to the msvc2022_64 folder of your Qt.
exit /b 1

:no_cl
echo The MSVC compiler (cl.exe) is not available after running vcvars64.bat.
exit /b 1

:failed
echo.
echo === BUILD FAILED ===
exit /b 1
