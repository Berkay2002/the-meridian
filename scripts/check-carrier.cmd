@echo off
setlocal
call "%~dp0toolchain.cmd" CUDA_PATH OPTIX_ROOT || exit /b 1
cl /nologo /std:c++17 /EHsc /O2 /MD /DNOMINMAX /I"%CUDA_PATH%\include" /I"%OPTIX_ROOT%\include" /Fo:build\ /Fe:build\check-carrier.exe scripts\check-carrier.cpp || exit /b 1
build\check-carrier.exe
