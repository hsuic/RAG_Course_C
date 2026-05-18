$ErrorActionPreference = "Stop"
$python = "C:\Users\pytho\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe"
if (-not (Test-Path $python)) {
    $python = "python"
}
Set-Location $PSScriptRoot
& $python .\app.py
