/*
  WiFi 凭据模板
  ---------------------------------------------------------------
  用法：把本文件复制一份并改名为 wifi_config.h，填入真实热点信息。
  wifi_config.h 已在 .gitignore 中被忽略，不会提交到仓库。
  没有 wifi_config.h 时固件仍可编译，只是跳过 NTP 校时。
*/
#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

#define CLOCK_WIFI_SSID "你的WiFi名称"
#define CLOCK_WIFI_PASS "你的WiFi密码"

#endif  // WIFI_CONFIG_H
