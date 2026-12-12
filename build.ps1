param(
    [string]$Fqbn = "realtek:AmebaD:Ai-Thinker_BW16"
)

$ErrorActionPreference = "Stop"
$arduinoCli = (Get-Command arduino-cli -ErrorAction Stop).Source
$buildPath = Join-Path $env:TEMP "BW16-Tools\build"
$compileArgs = @(
    "compile"
    "--fqbn"
    $Fqbn
    "--libraries"
    (Join-Path $PSScriptRoot "libraries")
    "--build-path"
    $buildPath
    (Join-Path $PSScriptRoot "src\BW16-Tools")
)

& $arduinoCli @compileArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
