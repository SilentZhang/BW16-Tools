param(
    [string]$Fqbn = "realtek:AmebaD:Ai-Thinker_BW16",
    [switch]$Clean
)

$ErrorActionPreference = "Stop"

# Ensure required AmebaD core patches are applied (socket reuseaddr, BLE timeout, etc.)
$patchScript = Join-Path $PSScriptRoot "apply-core-patch.ps1"
if (Test-Path $patchScript) {
    $LASTEXITCODE = 0
    & $patchScript
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

$arduinoCli = (Get-Command arduino-cli -ErrorAction Stop).Source
$tempRoot = Join-Path $env:TEMP "BW16-Tools"
$buildPath = Join-Path $tempRoot "build"
$sketchName = "BW16-Tools"
$sourceSketch = Join-Path $PSScriptRoot "src\$sketchName"
$sketchCopy = Join-Path $tempRoot "sketch\$sketchName"

# 1. Copy source to temp dir; repo keeps readable web page headers.
if (Test-Path $sketchCopy) {
    Remove-Item -Recurse -Force $sketchCopy
}
New-Item -ItemType Directory -Force -Path $sketchCopy | Out-Null
Copy-Item -Path (Join-Path $sourceSketch "*") -Destination $sketchCopy -Recurse -Force

# 2. Minify web page headers in the temp copy before compiling.
$minifyScript = Join-Path $PSScriptRoot "tools\minify_webpages.js"
$webDir = Join-Path $sketchCopy "WebPages"
if (Test-Path $minifyScript) {
    $node = Get-Command node -ErrorAction SilentlyContinue
    if ($node) {
        & $node.Source $minifyScript $webDir
        if ($LASTEXITCODE -ne 0) {
            exit $LASTEXITCODE
        }
    } else {
        Write-Warning "node not found, skip WebPages minify"
    }
}

$compileArgs = @(
    "compile"
    "--fqbn"
    $Fqbn
    "--libraries"
    (Join-Path $PSScriptRoot "libraries")
    "--build-path"
    $buildPath
)
if ($Clean) {
    $compileArgs += "--clean"
}
$compileArgs += $sketchCopy

& $arduinoCli @compileArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

# Copy firmware to repo firmware dir.
$firmwareDir = Join-Path $PSScriptRoot "firmware"
New-Item -ItemType Directory -Force -Path $firmwareDir | Out-Null
$firmwareFile = Join-Path $buildPath "km0_km4_image2.bin"
if (Test-Path $firmwareFile) {
    Copy-Item $firmwareFile (Join-Path $firmwareDir "km0_km4_image2.bin") -Force
    Write-Host "Firmware copied to: $(Join-Path $firmwareDir 'km0_km4_image2.bin')"
} else {
    Write-Warning "Firmware not found at: $firmwareFile"
}
