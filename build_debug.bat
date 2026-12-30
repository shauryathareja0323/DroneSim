
@echo off

call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64

if errorlevel 1 exit /b 1

cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE="C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/vcpkg/scripts/buildsystems/vcpkg.cmake"

if errorlevel 1 exit /b 1

cmake --build build

if errorlevel 1 exit /b 1

exit /b 0
