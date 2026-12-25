Set-Location -LiteralPath (Split-Path $PSScriptRoot)
New-Item -ItemType Directory -Force build,cache,output | Out-Null
$env:TMP=$env:TEMP=$env:CUDA_CACHE_PATH=$env:OPTIX_CACHE_PATH=$env:PIP_CACHE_DIR=$env:VCPKG_DEFAULT_BINARY_CACHE="$PWD\cache"
$env:PYTHONPATH="$PWD\build\python"
& {
  foreach ($line in python scripts/toolchain.py) {
    $name, $value = $line -split '=', 2
    Set-Item -LiteralPath "env:$name" -Value $value
  }
  $bins = "$PWD\build\deps\x64-windows\bin;"
  if ($env:CUDA_PATH) { $bins += "$env:CUDA_PATH\bin\x64;$env:CUDA_PATH\bin;" }
  if (-not $env:PATH.StartsWith($bins)) { $env:PATH = $bins + $env:PATH }
}
