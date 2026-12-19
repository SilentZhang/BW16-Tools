#ifndef WEB_CONFIG_H
#define WEB_CONFIG_H

// Web UI配置
#define WEB_UI_SSID "BW16-WebUI"        // AP的SSID名称
#define WEB_UI_PASSWORD "1234567890"     // AP的密码（至少8位）
#define WEB_UI_CHANNEL 1                 // AP的信道
#define WEB_UI_MAX_CONNECTIONS 4         // 最大连接数
#define WEB_SERVER_PORT 80               // Web服务器端口

// Web Test 配置（开放式SSID，无密码）
#define WEB_TEST_SSID "BW16-WebTest"    // 测试AP的SSID名称（无密码）
#define WEB_TEST_CHANNEL 1               // 测试AP的信道

// 无屏模式：1 = 开机跳过时钟与按键菜单，直接启动 WebUI 控制台
// 屏幕损坏或需要纯网页控制时设为 1；屏幕恢复后改回 0 即可恢复原有菜单流程
#define WEBUI_HEADLESS_BOOT 0

// WebUI 联网方式：
// 1 = 开机连接 wifi_config.h 中的默认 WiFi（STA 模式，与时钟校时使用同一组 CLOCK_WIFI_SSID/PASS），
//     并通过 BLE 设备名广播本机 IP（形如 BW16-192.168.x.x），同一局域网设备可访问 http://IP 控制设备；
//     连接失败时自动回退到自建 AP 模式（WEB_UI_SSID）。
// 0 = 始终使用自建 AP 模式
#define WEBUI_STA_MODE 1

// STA 连接等待超时（毫秒），含 DHCP 获取 IP 的时间
#define WEBUI_STA_CONNECT_TIMEOUT_MS 15000

// BLE 设备名广播本机 IP：1 = 开启（默认），0 = 关闭
#define WEBUI_BLE_IP_ADV 1

// 高德 Web 服务 API Key 放在 amap_config.h 中（与 WiFi 凭据分开，不提交仓库）
#if defined(__has_include)
#  if __has_include("amap_config.h")
#    include "amap_config.h"
#  endif
#endif
#ifndef WEBUI_AMAP_KEY
#define WEBUI_AMAP_KEY ""
#endif

// 复用 wifi_config.h 中为时钟校时预留的默认 WiFi 凭据
#if defined(__has_include)
#  if __has_include("wifi_config.h")
#    include "wifi_config.h"
#  endif
#endif
#ifndef CLOCK_WIFI_SSID
#define CLOCK_WIFI_SSID ""
#endif
#ifndef CLOCK_WIFI_PASS
#define CLOCK_WIFI_PASS ""
#endif

// 配置说明：
// 1. SSID名称：显示在WiFi列表中的网络名称
// 2. 密码：连接AP时需要的密码
// 3. 信道：AP工作的WiFi信道（1-13为2.4GHz，36+为5GHz）
// 4. 最大连接数：同时连接到AP的最大设备数量
// 5. Web服务器端口：HTTP服务的端口号

// 修改这些值来自定义你的Web UI设置
// 注意：密码必须至少8位，否则AP无法启动

#endif
