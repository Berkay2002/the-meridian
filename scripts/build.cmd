@echo off
setlocal
call "%~dp0toolchain.cmd" CUDA_PATH OPTIX_ROOT || exit /b 1
set "DEPS=%CD%\build\deps\x64-windows"
if "%~1"=="host" goto host
"%CUDA_PATH%\bin\nvcc" -std=c++17 -arch=compute_86 -ptx --keep-device-functions --use_fast_math -I"%OPTIX_ROOT%\include" src\light.cu -o build\light.ptx || exit /b 1
if "%~1"=="gpu" exit /b 0
:host
python scripts\atmosphere.py || exit /b 1
cl /nologo /std:c++17 /EHsc /O2 /MD /DNOMINMAX /DIMATH_DLL /DIMATH_HALF_NO_LOOKUP_TABLE /I"%CUDA_PATH%\include" /I"%OPTIX_ROOT%\include" /I"%DEPS%\include" /I"%DEPS%\include\Imath" /Fo:build\ /Fe:build\meridian.exe src\main.cpp build\air.obj /link /LIBPATH:"%CUDA_PATH%\lib\x64" /LIBPATH:"%DEPS%\lib" cudart.lib cuda.lib advapi32.lib OpenEXR-3_4.lib Imath-3_2.lib Iex-3_4.lib

if errorlevel 1 exit /b 1
"%CUDA_PATH%\bin\nvcc" -std=c++17 -arch=sm_86 -O3 --use_fast_math -Xcompiler=/MD -I"%OPTIX_ROOT%\include" -c src\finish.cu -o build\finish.obj || exit /b 1
cl /nologo /std:c++17 /EHsc /O2 /MD /DNOMINMAX /DIMATH_DLL /DIMATH_HALF_NO_LOOKUP_TABLE /I"%CUDA_PATH%\include" /I"%OPTIX_ROOT%\include" /I"%DEPS%\include" /I"%DEPS%\include\Imath" /Fo:build\ /Fe:build\grade.exe src\grade.cpp build\finish.obj /link /LIBPATH:"%CUDA_PATH%\lib\x64" /LIBPATH:"%DEPS%\lib" cudart.lib OpenEXR-3_4.lib Imath-3_2.lib Iex-3_4.lib
