param(
    [Parameter(Mandatory)][ValidatePattern('^[a-zA-Z0-9-]+$')][string]$Name,
    [int]$RenderProcessId,
    [string]$PythonPackages
)
$ErrorActionPreference = 'Stop'
if ($PythonPackages) { $PythonPackages = (Resolve-Path -LiteralPath $PythonPackages).Path }
. "$PSScriptRoot\env.ps1"
if ($PythonPackages) { $env:PYTHONPATH = $PythonPackages }
if ($RenderProcessId -and (Get-Process -Id $RenderProcessId -ErrorAction SilentlyContinue)) {
    Wait-Process -Id $RenderProcessId -Timeout 14400
}
$file = "output/$Name.mp4"
if (-not (Test-Path -LiteralPath $file)) {throw "Missing $file. Check the render logs."}
python scripts/delivery.py --audit $file
if ($LASTEXITCODE) {throw 'Movie audit failed'}
python -c "import sys; sys.path.insert(0,'scripts'); import delivery as d; from film import record; p=d.OUT/sys.argv[1]; result=d.audit_audio(p); print(result); record(p/'stems-audit.json',result)" $Name
if ($LASTEXITCODE) {throw 'Stem audit failed'}
ffmpeg -v error -xerror -y -i $file -vf 'fps=1/6,scale=352:198,tile=4x7' -frames:v 1 "build/$Name-screen.jpg"
if ($LASTEXITCODE) {throw 'Contact sheet failed'}
Write-Output "Verified $file and stems"
