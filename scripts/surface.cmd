@echo off
setlocal
call "%~dp0toolchain.cmd" CUDA_PATH OPTIX_ROOT || exit /b 1
"%CUDA_PATH%\bin\nvcc" -std=c++17 -arch=compute_86 -ptx --keep-device-functions --use_fast_math -I"%OPTIX_ROOT%\include" scripts\surface.cu -o build\surface.ptx || exit /b 1
python scripts\atmosphere.py || exit /b 1
cl /nologo /std:c++17 /EHsc /O2 /MD /DNOMINMAX /I"%CUDA_PATH%\include" /I"%OPTIX_ROOT%\include" /Fo:build\ /Fe:build\surface.exe scripts\surface.cpp build\air.obj /link /LIBPATH:"%CUDA_PATH%\lib\x64" cudart.lib cuda.lib advapi32.lib || exit /b 1
if "%~1"=="" exit /b 0
python scripts\surface.py %*
