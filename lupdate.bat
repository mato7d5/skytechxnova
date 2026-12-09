@echo off
rem Updates translation sources (language\english.ts, language\cesky.ts, language\slovensky.ts)
rem and compiles them into the .qm files in language\. Uses the CMake targets so that only sources that are part
rem of the build are scanned. Obsolete translations are kept in the .ts files.
rem
rem   lupdate.bat [build-dir]      (default: build)
rem
rem Run from a shell where cmake (and the compiler, if the build dir is not yet
rem configured) is on PATH; set QTDIR to your Qt 6 kit for a fresh configure.
setlocal
pushd "%~dp0"
set BUILD=%~1
if "%BUILD%"=="" set BUILD=build
if "%QTDIR%"=="" set QTDIR=D:\dev\Qt\6.12.0\msvc2022_64
if not exist "%BUILD%\CMakeCache.txt" cmake -S . -B "%BUILD%" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="%QTDIR%" || goto :end
cmake --build "%BUILD%" --target update_translations || goto :end
cmake --build "%BUILD%" --target release_translations_in_tree
:end
popd
endlocal
