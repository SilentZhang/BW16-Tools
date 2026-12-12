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

# 将烧录固件复制到仓库的 firmware 目录，方便查找与发布
$firmwareDir = Join-Path $PSScriptRoot "firmware"
New-Item -ItemType Directory -Force -Path $firmwareDir | Out-Null
$firmwareFile = Join-Path $buildPath "km0_km4_image2.bin"
if (Test-Path $firmwareFile) {
    Copy-Item $firmwareFile (Join-Path $firmwareDir "km0_km4_image2.bin") -Force
    Write-Host "Firmware copied to: $(Join-Path $firmwareDir 'km0_km4_image2.bin')"
} else {
    Write-Warning "Firmware not found at: $firmwareFile"
}
