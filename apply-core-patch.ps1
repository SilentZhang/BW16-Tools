param(
    [string]$AmebaDRoot = "$env:LOCALAPPDATA\Arduino15\packages\realtek\hardware\AmebaD\3.1.7"
)

# 给 AmebaD 核心打补丁（重装核心后重新运行本脚本即可）：
#  1. ard_socket.c : 非阻塞监听 socket 无连接时不再误报 Accept connection failed
#  2. BLEDevice.cpp: BT 协议栈未就绪时不会永久阻塞，避免整机假死
$ErrorActionPreference = "Continue"

$jobs = @(
    @{
        Patch = "patches\amebad-3.1.7-ard-socket-accept-log.patch"
        Dir   = Join-Path $AmebaDRoot "cores\ambd"
    },
    @{
        Patch = "patches\amebad-3.1.7-ble-gap-timeout.patch"
        Dir   = Join-Path $AmebaDRoot "libraries\BLE\src"
    },
    @{
        Patch = "patches\amebad-3.1.7-ard-socket-reuseaddr.patch"
        Dir   = Join-Path $AmebaDRoot "cores\ambd"
    }
)

function Invoke-GitApply {
    param(
        [string]$Patch,
        [string]$Dir,
        [switch]$Check,
        [switch]$Reverse
    )
    $argList = @("apply", "-p1", "--unsafe-paths", "--ignore-whitespace", "--directory=$Dir")
    if ($Check) { $argList += "--check" }
    if ($Reverse) { $argList += "--reverse" }
    $argList += $Patch
    $out = Join-Path $env:TEMP "gitapply_out.txt"
    $err = Join-Path $env:TEMP "gitapply_err.txt"
    $proc = Start-Process -FilePath "git" -ArgumentList $argList -NoNewWindow -Wait -PassThru `
        -RedirectStandardOutput $out -RedirectStandardError $err
    return $proc.ExitCode
}

foreach ($job in $jobs) {
    $patch = Join-Path $PSScriptRoot $job.Patch
    $name = Split-Path $job.Patch -Leaf
    if (-not (Test-Path $patch)) { throw "未找到补丁文件: $patch" }
    if (-not (Test-Path $job.Dir)) { throw "未找到目标目录: $($job.Dir)" }

    # 反向检查成功说明已应用，跳过
    if ((Invoke-GitApply -Patch $patch -Dir $job.Dir -Check -Reverse) -eq 0) {
        Write-Host "已应用，跳过: $name"
        continue
    }

    if ((Invoke-GitApply -Patch $patch -Dir $job.Dir) -ne 0) {
        Write-Host "补丁应用失败: $name"
        Get-Content (Join-Path $env:TEMP "gitapply_err.txt") | Select-Object -First 5
        throw "补丁应用失败: $name"
    }
    Write-Host "已应用: $name  ->  $($job.Dir)"
}
