@echo off
setlocal
call "%~dp0..\scripts\toolchain.cmd" CUDA_PATH OPTIX_ROOT || exit /b 1
cl /nologo /std:c++17 /EHsc /O2 /W3 /DNOMINMAX /I"%CUDA_PATH%\include" /I"%OPTIX_ROOT%\include" /Fo:build\ /Fe:build\camera_validate.exe camera\validate.cpp || exit /b 1
build\camera_validate.exe
