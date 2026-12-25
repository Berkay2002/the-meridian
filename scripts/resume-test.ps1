$ErrorActionPreference = 'Stop'
. "$PSScriptRoot\env.ps1"
$testName = 'resume-' + (Get-Date -Format 'yyyyMMdd-HHmmss')
$dir = Join-Path 'build' $testName
& .\build\meridian.exe $dir 640 1330 1332 1 4
if ($LASTEXITCODE) {throw 'Initial frame test failed'}
$stamp = (Get-Item "$dir\01330.exr").LastWriteTimeUtc
$proof = (Get-FileHash "$dir\01331.exr").Hash
Move-Item -LiteralPath "$dir\01331.exr" -Destination "$dir\reference.exr"
'deliberately incomplete' | Set-Content "$dir\01331.exr.part"
& .\build\meridian.exe $dir 640 1330 1333 1 4
if ($LASTEXITCODE) {throw 'Resume failed'}
if ($stamp -ne (Get-Item "$dir\01330.exr").LastWriteTimeUtc) {throw 'Rewrote a completed frame'}
if ($proof -ne (Get-FileHash "$dir\01331.exr").Hash) {throw 'Rerender mismatch'}
if (-not (Test-Path "$dir\01333.exr")) {throw 'Failed to advance'}
Copy-Item -LiteralPath "$dir\01332.exr" -Destination "$dir\01334.exr"
$damaged = [System.IO.File]::OpenWrite("$PWD\$dir\01334.exr")
try { $damaged.SetLength([long]($damaged.Length / 2)) } finally { $damaged.Dispose() }
& .\build\meridian.exe $dir 640 1334 1334 1 4
if ($LASTEXITCODE) {throw 'Failed to recover truncated frame'}
if (-not (Test-Path "$dir\01334.exr.damaged-*")) {throw 'Missing quarantined frame'}
& ffmpeg -v error -xerror -i "$dir\01334.exr" -f null -
if ($LASTEXITCODE) {throw 'Rebuilt frame does not decode'}
$slot = Join-Path $dir 'scratch'
& .\build\meridian.exe $slot 640 1330 1331 1 4 --scratch
if ($LASTEXITCODE) {throw 'Scratch allocation failed'}
$old = Get-FileHash -LiteralPath "$slot\01330.exr"
$size = (Get-Item -LiteralPath "$slot\01330.exr").Length
Move-Item -LiteralPath "$slot\01330.exr" -Destination "$slot\01332.exr.part"
Move-Item -LiteralPath "$slot\01331.exr" -Destination "$slot\01330.exr.part"
& .\build\meridian.exe $slot 640 1330 1332 1 4 --scratch --frames 1330 1332
if ($LASTEXITCODE) {throw 'Scratch reuse failed'}
if ($old.Hash -ne (Get-FileHash -LiteralPath "$slot\01330.exr").Hash) {throw 'Stale pixels after reuse'}
if ($size -ne (Get-Item -LiteralPath "$slot\01332.exr").Length) {throw 'Scratch size changed'}
foreach ($frame in '01330','01332') {
    $expected = ffmpeg -v error -xerror -i "$dir\$frame.exr" -f hash -hash sha256 -
    if ($LASTEXITCODE) {throw 'Reference decode failed'}
    $actual = ffmpeg -v error -xerror -i "$slot\$frame.exr" -f hash -hash sha256 -
    if ($LASTEXITCODE -or !$actual -or $actual -ne $expected) {throw 'EXR pixel mismatch'}
}
python scripts/test_recovery.py
if ($LASTEXITCODE) {throw 'Section recovery tests failed'}
Write-Output 'Resume passed. Completed frame preserved, interrupted frame reproduced, sequence advanced.'
