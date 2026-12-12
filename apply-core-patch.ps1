param(
    [string]$CoreDir = "$env:LOCALAPPDATA\Arduino15\packages\realtek\hardware\AmebaD\3.1.7\cores\ambd"
)

# 给 AmebaD 核心打补丁：非阻塞监听 socket 无连接时不再误报
# "Accept connection failed"，避免 Web UI 串口刷屏并拖慢主循环
$ErrorActionPreference = "Continue"

$patch = Join-Path $PSScriptRoot "patches\amebad-3.1.7-ard-socket-accept-log.patch"
$target = Join-Path $CoreDir "ard_socket.c"

if (-not (Test-Path $patch)) { throw "未找到补丁文件: $patch" }
if (-not (Test-Path $target)) { throw "未找到核心文件: $target（请确认 AmebaD 3.1.7 已安装）" }

# 反向检查成功说明补丁已应用，直接退出
& git apply -p1 --directory="$CoreDir" --unsafe-paths --reverse --check "$patch" 2>&1 | Out-Null
if ($LASTEXITCODE -eq 0) {
    Write-Host "补丁已应用，无需重复操作。"
    exit 0
}

& git apply -p1 --directory="$CoreDir" --unsafe-paths "$patch" 2>&1 | Out-Null
if ($LASTEXITCODE -ne 0) { throw "补丁应用失败，核心文件可能已被修改" }

Write-Host "补丁已应用: $target"
