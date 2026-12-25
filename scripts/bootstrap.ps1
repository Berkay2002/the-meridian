$ErrorActionPreference = 'Stop'
. "$PSScriptRoot\env.ps1"
if ("$PWD" -match '[^ -~]|[()&]') {throw "Move the project to a folder with plain letters, digits and spaces. $PWD"}
python scripts/toolchain.py VS_ROOT CUDA_PATH OPTIX_ROOT VCPKG_ROOT | Out-Null
if ($LASTEXITCODE) {throw 'Install the tools listed above, see docs/building.md'}
Get-Command git, ffmpeg, ffprobe | Out-Null
$vcpkgRevision = '243a487ff81cac06ae01d490bfeab12cc0593e0d'
if ((git -C $env:VCPKG_ROOT rev-parse HEAD) -ne $vcpkgRevision) {
  Write-Warning "vcpkg is not at the tested revision $vcpkgRevision. build.cmd links OpenEXR 3.4 and Imath 3.2 by name."
}
& "$env:VCPKG_ROOT\vcpkg.exe" install openexr:x64-windows --x-install-root="$PWD\build\deps" --x-buildtrees-root="$PWD\build\trees" --x-packages-root="$PWD\build\packages"
if ($LASTEXITCODE) {throw 'vcpkg failed'}
python -m pip install --target build/python --upgrade 'numpy==2.5.3' 'scipy==1.18.1' 'pillow==13.0.0'
if ($LASTEXITCODE) {throw 'Python dependencies failed'}
& .\scripts\build.cmd
if ($LASTEXITCODE) {throw 'C++ build failed'}
