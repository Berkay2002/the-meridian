@echo off
cd /d "%~dp0.." || exit /b 1
if not exist build mkdir build
if not exist cache mkdir cache
set "TEMP=cache"
set "TMP=cache"
set "TOOLCHAIN="
for /f "delims=" %%v in ('python scripts\toolchain.py VS_ROOT %*') do set "%%v" & set "TOOLCHAIN=ready"
if not defined TOOLCHAIN exit /b 1
call "%VS_ROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
