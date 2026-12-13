/*
  时钟 / 农历显示
  ---------------------------------------------------------------
  开机初始化完成后先显示时间与农历；双击 UP 键可跳过并直接进入主菜单。
  未跳过时尝试连接预留 WiFi，通过 NTP（ntp.aliyun.com）校时；
  失败则继续使用默认时间。显示界面按 BACK 键返回主菜单。

  依赖（均在主 .ino 中先于本文件引入）：
    display / u8g2_for_adafruit_gfx / BTN_UP / BTN_BACK / WiFi / WiFiUDP
*/

#ifndef CLOCK_FEATURE_H
#define CLOCK_FEATURE_H

// ===== 预留 WiFi =====
// 真实凭据放在 wifi_config.h（已在 .gitignore 中忽略）。
// 该文件不存在时使用下面的占位符，固件照常编译，只是跳过 NTP 校时。
#if defined(__has_include)
#  if __has_include("wifi_config.h")
#    include "wifi_config.h"
#  endif
#endif
#ifndef CLOCK_WIFI_SSID
#define CLOCK_WIFI_SSID "YOUR_WIFI_SSID"
#endif
#ifndef CLOCK_WIFI_PASS
#define CLOCK_WIFI_PASS "YOUR_WIFI_PASSWORD"
#endif

// ===== NTP 服务器列表（依次尝试） =====
static const char* const CLOCK_NTP_SERVERS[] = {
    "ntp.aliyun.com",
    "time1.aliyun.com",
    "time2.aliyun.com",
    "ntp.ntsc.ac.cn",            // 国家授时中心
    "cn.pool.ntp.org",
    "time1.cloud.tencent.com",
};
static const int CLOCK_NTP_SERVER_COUNT =
    (int)(sizeof(CLOCK_NTP_SERVERS) / sizeof(CLOCK_NTP_SERVERS[0]));

#define CLOCK_NTP_ROUNDS   2      // 列表轮询遍数
#define CLOCK_NTP_WAIT_MS  4000   // 每次等待回包的时间
#ifndef CLOCK_TZ_OFFSET
#define CLOCK_TZ_OFFSET (8 * 3600L)   // UTC+8
#endif

// 默认时间（未联网时的显示）：2026-12-31 12:00:00
#define CLOCK_DEFAULT_YEAR  2026
#define CLOCK_DEFAULT_MONTH 12
#define CLOCK_DEFAULT_DAY   31
#define CLOCK_DEFAULT_HOUR  12

// 双击 UP 的判定窗口与按键间隔
#define CLOCK_SKIP_WINDOW_MS  5000
#define CLOCK_DOUBLE_PRESS_MS 900

// ---------------- 时间基准 ----------------
static uint32_t g_clockUtc = 0;      // UTC 秒
static uint32_t g_clockBaseMs = 0;   // 记录基准时的 millis()

// ---------------- 公历换算（Howard Hinnant 算法）----------------
static int32_t clockDaysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  const int32_t era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int32_t)doe - 719468;
}

static void clockCivilFromDays(int32_t z, int& y, unsigned& m, unsigned& d) {
  z += 719468;
  const int32_t era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = (unsigned)(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  y = (int)(yoe + era * 400);
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  d = doy - (153 * mp + 2) / 5 + 1;
  m = mp + (mp < 10 ? 3 : -9);
  y += (m <= 2);
}

// 本地时间 -> UTC 秒
static uint32_t clockEpochFromLocal(int y, int mo, int d, int h, int mi, int s) {
  int32_t days = clockDaysFromCivil(y, (unsigned)mo, (unsigned)d);
  int64_t v = (int64_t)days * 86400 + h * 3600 + mi * 60 + s - CLOCK_TZ_OFFSET;
  return (uint32_t)v;
}

// ---------------- 农历（1900-2100）----------------
static const uint32_t CLOCK_LUNAR_INFO[201] = {
  0x04bd8,0x04ae0,0x0a570,0x054d5,0x0d260,0x0d950,0x16554,0x056a0,0x09ad0,0x055d2,
  0x04ae0,0x0a5b6,0x0a4d0,0x0d250,0x1d255,0x0b540,0x0d6a0,0x0ada2,0x095b0,0x14977,
  0x04970,0x0a4b0,0x0b4b5,0x06a50,0x06d40,0x1ab54,0x02b60,0x09570,0x052f2,0x04970,
  0x06566,0x0d4a0,0x0ea50,0x06e95,0x05ad0,0x02b60,0x186e3,0x092e0,0x1c8d7,0x0c950,
  0x0d4a0,0x1d8a6,0x0b550,0x056a0,0x1a5b4,0x025d0,0x092d0,0x0d2b2,0x0a950,0x0b557,
  0x06ca0,0x0b550,0x15355,0x04da0,0x0a5b0,0x14573,0x052b0,0x0a9a8,0x0e950,0x06aa0,
  0x0aea6,0x0ab50,0x04b60,0x0aae4,0x0a570,0x05260,0x0f263,0x0d950,0x05b57,0x056a0,
  0x096d0,0x04dd5,0x04ad0,0x0a4d0,0x0d4d4,0x0d250,0x0d558,0x0b540,0x0b5a0,0x195a6,
  0x095b0,0x049b0,0x0a974,0x0a4b0,0x0b27a,0x06a50,0x06d40,0x0af46,0x0ab60,0x09570,
  0x04af5,0x04970,0x064b0,0x074a3,0x0ea50,0x06b58,0x055c0,0x0ab60,0x096d5,0x092e0,
  0x0c960,0x0d954,0x0d4a0,0x0da50,0x07552,0x056a0,0x0abb7,0x025d0,0x092d0,0x0cab5,
  0x0a950,0x0b4a0,0x0baa4,0x0ad50,0x055d9,0x04ba0,0x0a5b0,0x15176,0x052b0,0x0a930,
  0x07954,0x06aa0,0x0ad50,0x05b52,0x04b60,0x0a6e6,0x0a4e0,0x0d260,0x0ea65,0x0d530,
  0x05aa0,0x076a3,0x096d0,0x04afb,0x04ad0,0x0a4d0,0x1d0b6,0x0d250,0x0d520,0x0dd45,
  0x0b5a0,0x056d0,0x055b2,0x049b0,0x0a577,0x0a4b0,0x0aa50,0x1b255,0x06d20,0x0ada0,
  0x14b63,0x09370,0x049f8,0x04970,0x064b0,0x168a6,0x0ea50,0x06b20,0x1a6c4,0x0aae0,
  0x0a2e0,0x0d2e3,0x0c960,0x0d557,0x0d4a0,0x0da50,0x05d55,0x056a0,0x0a6d0,0x055d4,
  0x052d0,0x0a9b8,0x0a950,0x0b4a0,0x0b6a6,0x0ad50,0x055a0,0x0aba4,0x0a5b0,0x052b0,
  0x0b273,0x06930,0x07337,0x06aa0,0x0ad50,0x14b55,0x04b60,0x0a570,0x054e4,0x0d160,
  0x0e968,0x0d520,0x0daa0,0x16aa6,0x056d0,0x04ae0,0x0a9d4,0x0a2d0,0x0d150,0x0f252,
  0x0d520
};

static int clockLeapMonth(int y) { return (int)(CLOCK_LUNAR_INFO[y - 1900] & 0xf); }
static int clockLeapDays(int y) {
  if (clockLeapMonth(y)) return (CLOCK_LUNAR_INFO[y - 1900] & 0x10000) ? 30 : 29;
  return 0;
}
static int clockMonthDays(int y, int m) {
  return (CLOCK_LUNAR_INFO[y - 1900] & (0x10000 >> m)) ? 30 : 29;
}
static int clockYearDays(int y) {
  int sum = 348;
  for (uint32_t i = 0x8000; i > 0x8; i >>= 1) {
    if (CLOCK_LUNAR_INFO[y - 1900] & i) sum++;
  }
  return sum + clockLeapDays(y);
}

// 公历 -> 农历；返回农历年，month/day/isLeap 为输出
static int clockSolarToLunar(int sy, int sm, int sd, int& month, int& day, bool& isLeap) {
  int32_t offset = clockDaysFromCivil(sy, (unsigned)sm, (unsigned)sd)
                 - clockDaysFromCivil(1900, 1, 31);
  int i = 1900, temp = 0;
  while (i < 2101 && offset > 0) { temp = clockYearDays(i); offset -= temp; i++; }
  if (offset < 0) { offset += temp; i--; }
  int ly = i;
  int leap = clockLeapMonth(ly);
  isLeap = false;
  i = 1;
  while (i < 13 && offset > 0) {
    if (leap > 0 && i == leap + 1 && !isLeap) {
      i--; isLeap = true; temp = clockLeapDays(ly);
    } else {
      temp = clockMonthDays(ly, i);
    }
    if (isLeap && i == leap + 1) isLeap = false;
    offset -= temp;
    i++;
  }
  if (offset == 0 && leap > 0 && i == leap + 1) {
    if (isLeap) { isLeap = false; }
    else { isLeap = true; i--; }
  }
  if (offset < 0) { offset += temp; i--; }
  month = i;
  day = offset + 1;
  return ly;
}

static const char* clockTianGan(int idx) {
  static const char* t[10] = {"甲","乙","丙","丁","戊","己","庚","辛","壬","癸"};
  return t[idx % 10];
}
static const char* clockDiZhi(int idx) {
  static const char* d[12] = {"子","丑","寅","卯","辰","巳","午","未","申","酉","戌","亥"};
  return d[idx % 12];
}
static const char* clockShengXiao(int idx) {
  static const char* s[12] = {"鼠","牛","虎","兔","龙","蛇","马","羊","猴","鸡","狗","猪"};
  return s[idx % 12];
}
static const char* clockLunarMonthName(int m) {
  static const char* n[13] = {"", "正","二","三","四","五","六","七","八","九","十","冬","腊"};
  if (m < 1 || m > 12) return "";
  return n[m];
}
static const char* clockLunarDayName(int d) {
  static char buf[16];
  static const char* n[11] = {"", "一","二","三","四","五","六","七","八","九","十"};
  if (d == 10) return "初十";
  if (d == 20) return "二十";
  if (d == 30) return "三十";
  if (d < 10) { snprintf(buf, sizeof(buf), "初%s", n[d]); }
  else if (d < 20) { snprintf(buf, sizeof(buf), "十%s", n[d - 10]); }
  else if (d < 30) { snprintf(buf, sizeof(buf), "二十%s", n[d - 20]); }
  return buf;
}

// ---------------- 绘制 ----------------
static void clockDrawLine(const char* text, int baselineY, const uint8_t* font) {
  u8g2_for_adafruit_gfx.setFont(font);
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  int w = u8g2_for_adafruit_gfx.getUTF8Width(text);
  int x = (display.width() - w) / 2;
  if (x < 0) x = 0;
  u8g2_for_adafruit_gfx.setCursor(x, baselineY);
  u8g2_for_adafruit_gfx.print(text);
}

static void clockRender(const char* statusLine) {
  uint32_t utc = g_clockUtc + (millis() - g_clockBaseMs) / 1000UL;
  uint32_t local = utc + CLOCK_TZ_OFFSET;
  int32_t days = (int32_t)(local / 86400UL);
  uint32_t secs = local % 86400UL;
  int y; unsigned mo, dd;
  clockCivilFromDays(days, y, mo, dd);
  int hh = (int)(secs / 3600), mm = (int)((secs % 3600) / 60), ss = (int)(secs % 60);

  static const char* WK[7] = {"日","一","二","三","四","五","六"};
  int wd = (int)((days + 4) % 7);

  int ly, lm, ld;
  bool leap;
  ly = clockSolarToLunar(y, (int)mo, (int)dd, lm, ld, leap);
  int gz = ly - 4;

  char line1[40], line2[16], line3[48], line4[32];
  snprintf(line1, sizeof(line1), "%04d-%02d-%02d 周%s", y, (int)mo, (int)dd, WK[wd]);
  snprintf(line2, sizeof(line2), "%02d:%02d:%02d", hh, mm, ss);
  snprintf(line3, sizeof(line3), "%s%s%s年 %s%s月%s",
           clockTianGan(gz), clockDiZhi(gz), clockShengXiao(gz),
           leap ? "闰" : "", clockLunarMonthName(lm), clockLunarDayName(ld));
  snprintf(line4, sizeof(line4), "%s", statusLine ? statusLine : "");

  display.clearDisplay();
  clockDrawLine(line1, 11, u8g2_font_wqy12_t_gb2312);
  clockDrawLine(line2, 34, u8g2_font_ncenB14_tr);
  clockDrawLine(line3, 49, u8g2_font_wqy12_t_gb2312);
  clockDrawLine(line4, 61, u8g2_font_wqy12_t_gb2312);
  display.display();
}

// ---------------- NTP 校时 ----------------
// 判断是否填入了真实热点（占位符或空值都视为未配置）
static bool clockWifiConfigured() {
  const char* s = CLOCK_WIFI_SSID;
  if (s[0] == '\0') return false;
  if (strcmp(s, "YOUR_WIFI_SSID") == 0) return false;
  if (strcmp(s, "你的WiFi名称") == 0) return false;
  return true;
}

// 解析域名并打印结果；返回 false 表示解析失败或得到无效地址
static bool clockResolve(const char* host, IPAddress& ip) {
  ip = IPAddress(0, 0, 0, 0);
  if (!WiFi.hostByName(host, ip)) {
    Serial.print("[CLOCK] 域名解析失败: ");
    Serial.println(host);
    return false;
  }
  Serial.print("[CLOCK] ");
  Serial.print(host);
  Serial.print(" -> ");
  Serial.print(ip);
  if (ip[0] == 0 && ip[1] == 0 && ip[2] == 0 && ip[3] == 0) {
    Serial.println("  (无效地址)");
    return false;
  }
  Serial.println();
  return true;
}

// 单次 NTP 查询（SNTP，UDP 123）。直接使用解析好的 IP，避免二次解析。
// 注意：不要调用 endPacket()，该 SDK 里它在 _sock != 0 时会误关 socket 0。
static bool clockNtpOnce(IPAddress serverIp) {
  uint8_t pkt[48];
  memset(pkt, 0, sizeof(pkt));
  pkt[0] = 0x1B;  // LI=0, VN=3, Mode=3 (client)

  WiFiUDP udp;
  if (!udp.begin(2390)) {
    Serial.println("[CLOCK] UDP 端口占用");
    return false;
  }
  udp.setRecvTimeout(1500);

  bool ok = false;
  if (!udp.beginPacket(serverIp, 123)) {
    Serial.println("[CLOCK] NTP 发包失败");
    udp.stop();
    return false;
  }
  udp.write(pkt, sizeof(pkt));

  unsigned long t0 = millis();
  while (millis() - t0 < CLOCK_NTP_WAIT_MS) {
    int sz = udp.parsePacket();
    if (sz > 0) {
      uint8_t resp[64];
      int n = udp.read(resp, sizeof(resp));
      Serial.print("[CLOCK] 收到 UDP 回包, 长度 ");
      Serial.print(sz);
      Serial.print(", 实读 ");
      Serial.println(n);
      if (n >= 44) {
        uint32_t sec1900 = ((uint32_t)resp[40] << 24) | ((uint32_t)resp[41] << 16)
                         | ((uint32_t)resp[42] << 8) | (uint32_t)resp[43];
        // 只接受 2024-01-01 ~ 2100-01-01 之间的时间，防止解析到无效数据
        if (sec1900 > 2208988800UL) {
          uint32_t utc = sec1900 - 2208988800UL;
          if (utc > 1704067200UL && utc < 4102444800UL) {
            g_clockUtc = utc;
            g_clockBaseMs = millis();
            ok = true;
          } else {
            Serial.println("[CLOCK] 回包时间戳超出合理范围");
          }
        }
      }
      break;
    }
    delay(50);
  }
  if (!ok) Serial.println("[CLOCK] NTP 无响应");
  udp.stop();
  return ok;
}

// lwIP 默认出口修正。
// 该 SDK 同时存在 STA(xnetif[0]) 与 AP(xnetif[1]) 两个接口，
// 默认出口若不指向 STA，主动外连（TCP/UDP）会发往 AP 接口而全部失败，
// 表现为「能拿到 IP 和网关，但外网不通」。
extern "C" {
struct netif;
extern struct netif xnetif[];
void netif_set_default(struct netif *netif);
}

static void clockUseStaAsDefaultNetif() {
  netif_set_default(&xnetif[0]);
  Serial.println("[CLOCK] 已将 STA 设为默认出口");
}

// TCP 连通性探测（直接用 IP，不走 DNS）
static bool clockTcpProbe(IPAddress ip, uint16_t port) {
  WiFiClient c;
  bool ok = c.connect(ip, port);
  Serial.print("[CLOCK] TCP ");
  Serial.print(ip);
  Serial.print(":");
  Serial.print(port);
  Serial.println(ok ? " 可连通" : " 不可达");
  if (ok) c.stop();
  return ok;
}

// UDP 连通性探测：向公共 DNS 发一个 A 查询，看能否收到回包。
// 用于区分「UDP 通道不通」和「NTP 的 123 端口被网络阻断」。
static bool clockUdpProbe(IPAddress dnsIp) {
  static const uint8_t q[] = {
    0x12, 0x34, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    3, 'w', 'w', 'w', 5, 'b', 'a', 'i', 'd', 'u', 3, 'c', 'o', 'm', 0x00,
    0x00, 0x01, 0x00, 0x01
  };
  WiFiUDP u;
  if (!u.begin(2391)) {
    Serial.println("[CLOCK] UDP 探测端口占用");
    return false;
  }
  if (!u.beginPacket(dnsIp, 53)) {
    u.stop();
    Serial.println("[CLOCK] UDP DNS 探测: 发包失败");
    return false;
  }
  u.write(q, sizeof(q));

  bool ok = false;
  unsigned long t0 = millis();
  while (millis() - t0 < 3000) {
    if (u.parsePacket() > 0) {
      ok = true;
      break;
    }
    delay(50);
  }
  u.stop();
  Serial.print("[CLOCK] UDP DNS 探测: ");
  Serial.println(ok ? "有回包" : "无回包");
  return ok;
}

static bool clockTrySync(const char* syncStatus) {
  if (!clockWifiConfigured()) {
    Serial.println("[CLOCK] 未配置预留 WiFi，跳过校时");
    return false;
  }
  clockRender(syncStatus);
  Serial.print("[CLOCK] 连接 WiFi: ");
  Serial.println(CLOCK_WIFI_SSID);

  // 先彻底关闭 WiFi，再让 WiFi.begin() 自己按 STA 模式初始化。
  // 若在这里先 wifi_on(RTW_MODE_STA)，驱动会以并发模式初始化两个接口，
  // 默认路由不指向 STA，导致所有外网连接失败。
  // 官方 NTPClient 示例正是直接 WiFi.begin() 的做法。
  wifi_off();
  delay(500);

  WiFi.begin((char*)CLOCK_WIFI_SSID, (char*)CLOCK_WIFI_PASS);

  unsigned long t0 = millis();
  while (millis() - t0 < 12000) {
    if (WiFi.status() == WL_CONNECTED) break;
    delay(200);
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[CLOCK] WiFi 连接失败");
    WiFi.disconnect();
    return false;
  }
  Serial.print("[CLOCK] WiFi 已连接，本机IP: ");
  Serial.print(WiFi.localIP());
  Serial.print(" 网关: ");
  Serial.println(WiFi.gatewayIP());
  delay(500);  // 等 ARP/路由就绪
  clockUseStaAsDefaultNetif();

  // 出站连通性探测（均使用 IP，排除 DNS 干扰）
  clockTcpProbe(IPAddress(223, 5, 5, 5), 53);
  clockUdpProbe(IPAddress(223, 5, 5, 5));

  bool ok = false;
  for (int round = 0; round < CLOCK_NTP_ROUNDS && !ok; round++) {
    for (int i = 0; i < CLOCK_NTP_SERVER_COUNT && !ok; i++) {
      IPAddress ntpIp;
      if (!clockResolve(CLOCK_NTP_SERVERS[i], ntpIp)) continue;
      Serial.print("[CLOCK] 请求 ");
      Serial.print(CLOCK_NTP_SERVERS[i]);
      Serial.print(" (第 ");
      Serial.print(round + 1);
      Serial.println(" 轮)");
      ok = clockNtpOnce(ntpIp);
      if (!ok) delay(300);
    }
  }

  WiFi.disconnect();
  Serial.println(ok ? "[CLOCK] 时间同步成功" : "[CLOCK] 时间同步失败");
  return ok;
}

// 同步结束后把 WiFi 恢复到开机时的 AP 模式，避免影响后续功能
static void clockRestoreWifiMode() {
  wifi_off();
  delay(300);
  wifi_on(RTW_MODE_AP);
  delay(300);
}

// ---------------- 入口 ----------------
void runClockScreen() {
  g_clockUtc = clockEpochFromLocal(CLOCK_DEFAULT_YEAR, CLOCK_DEFAULT_MONTH,
                                  CLOCK_DEFAULT_DAY, CLOCK_DEFAULT_HOUR, 0, 0);
  g_clockBaseMs = millis();

  Serial.println("[CLOCK] 显示默认时间，双击 UP 可跳过");

  // 窗口内检测双击 UP
  bool doubleUp = false;
  int pressCount = 0;
  unsigned long firstPressMs = 0;
  unsigned long start = millis();
  bool lastState = digitalRead(BTN_UP);

  clockRender("双击UP进入菜单");
  while (millis() - start < CLOCK_SKIP_WINDOW_MS) {
    bool cur = digitalRead(BTN_UP);
    if (lastState == HIGH && cur == LOW) {
      unsigned long nowMs = millis();
      if (pressCount == 1 && nowMs - firstPressMs <= CLOCK_DOUBLE_PRESS_MS) {
        pressCount = 2;
      } else {
        pressCount = 1;
        firstPressMs = nowMs;
      }
    }
    lastState = cur;
    if (pressCount >= 2) { doubleUp = true; break; }
    delay(10);
  }

  if (doubleUp) {
    Serial.println("[CLOCK] 双击 UP，进入主菜单");
    return;
  }

  // 未跳过：尝试联网校时
  clockRender("连接WiFi...");
  bool ok = clockTrySync("同步中...");
  clockRestoreWifiMode();

  // 显示并等待 BACK 返回菜单
  unsigned long lastDraw = 0;
  while (true) {
    if (millis() - lastDraw >= 200) {
      clockRender(ok ? "已同步" : "同步失败");
      lastDraw = millis();
    }
    if (digitalRead(BTN_BACK) == LOW) {
      delay(250);
      Serial.println("[CLOCK] BACK，进入主菜单");
      return;
    }
    delay(20);
  }
}

#endif  // CLOCK_FEATURE_H
