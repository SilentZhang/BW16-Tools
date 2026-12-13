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

// ===== NTP =====
#ifndef CLOCK_NTP_HOST
#define CLOCK_NTP_HOST "ntp.aliyun.com"
#endif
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

static bool clockTrySync(const char* syncStatus) {
  if (!clockWifiConfigured()) {
    Serial.println("[CLOCK] 未配置预留 WiFi，跳过 NTP");
    return false;
  }
  clockRender(syncStatus);
  Serial.print("[CLOCK] 连接 WiFi: ");
  Serial.println(CLOCK_WIFI_SSID);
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
  Serial.println("[CLOCK] WiFi 已连接，请求 NTP");

  bool ok = false;
  WiFiUDP udp;
  uint8_t pkt[48];
  memset(pkt, 0, sizeof(pkt));
  pkt[0] = 0x1B;  // LI=0, VN=3, Mode=3 (client)

  if (udp.begin(2390)) {
    udp.setRecvTimeout(2000);
    if (udp.beginPacket(CLOCK_NTP_HOST, 123)) {
      udp.write(pkt, sizeof(pkt));
      udp.endPacket();

      unsigned long t1 = millis();
      while (millis() - t1 < 4000) {
        int sz = udp.parsePacket();
        if (sz >= 48) {
          uint8_t resp[48];
          int n = udp.read(resp, sizeof(resp));
          if (n >= 44) {
            uint32_t sec1900 = ((uint32_t)resp[40] << 24) | ((uint32_t)resp[41] << 16)
                             | ((uint32_t)resp[42] << 8) | (uint32_t)resp[43];
            if (sec1900 > 2208988800UL) {
              g_clockUtc = sec1900 - 2208988800UL;
              g_clockBaseMs = millis();
              ok = true;
            }
          }
          break;
        }
        delay(50);
      }
    } else {
      Serial.println("[CLOCK] NTP 域名解析/发包失败");
    }
    udp.stop();
  } else {
    Serial.println("[CLOCK] UDP 端口占用");
  }

  WiFi.disconnect();
  Serial.println(ok ? "[CLOCK] NTP 同步成功" : "[CLOCK] NTP 同步失败");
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
