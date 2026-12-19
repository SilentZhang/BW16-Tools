/*
 * weather.h - 天气预报（基于高德 IP 定位坐标 + Open-Meteo 天气接口）
 *
 * 主界面显示当前天气：
 *   OK   : 切换到逐小时预报（默认第 1 小时后），上下键切换小时
 *   OK   : 再切换到未来三天预报（默认明天），上下键切换天数
 *   OK   : 回到当前天气
 *   BACK : 直接退出返回主菜单
 */

#ifndef WEATHER_H
#define WEATHER_H

#include <stdlib.h>

// 高德定位函数在 .ino 中实现，这里仅前向声明
static String amapGetKey();
static bool amapFetchLocation(const String& key, String& errOut);

struct WeatherHour {
  int temp;
  uint8_t code;
  char label[6]; // "HH:MM"
};

struct WeatherDay {
  int tmax;
  int tmin;
  uint8_t code;
  char label[6]; // "MM-DD"
};

struct WeatherInfo {
  bool valid = false;
  int curTemp = 0;
  int curHumidity = 0;
  float curWind = 0.0f;
  uint8_t curCode = 0;
  char curLabel[6] = "--:--";
  WeatherHour hours[24];
  int hourCount = 0;
  WeatherDay days[3];
  int dayCount = 0;
};

static WeatherInfo s_weather;

static int weatherRound(float v) {
  return (int)(v >= 0 ? v + 0.5f : v - 0.5f);
}

// WMO 天气代码转中文描述
static const char* weatherCodeText(int code) {
  switch (code) {
    case 0: return "晴";
    case 1: return "晴间多云";
    case 2: return "多云";
    case 3: return "阴";
    case 45:
    case 48: return "雾";
    case 51:
    case 53:
    case 55: return "毛毛雨";
    case 56:
    case 57: return "冻雨";
    case 61: return "小雨";
    case 63: return "中雨";
    case 65: return "大雨";
    case 66:
    case 67: return "冻雨";
    case 71: return "小雪";
    case 73: return "中雪";
    case 75: return "大雪";
    case 77: return "小雪";
    case 80: return "阵雨";
    case 81:
    case 82: return "阵雨";
    case 85:
    case 86: return "阵雪";
    case 95:
    case 96:
    case 99: return "雷阵雨";
    default: return "未知";
  }
}

static int weatherFindKey(const String& s, int from, int to, const char* key) {
  int len = (int)s.length();
  if (from < 0) from = 0;
  if (to < 0 || to > len) to = len;
  if (from >= to) return -1;
  String pat = String("\"") + key + "\"";
  int p = s.indexOf(pat, from);
  if (p < 0 || p >= to) return -1;
  return p;
}

static bool weatherJsonNumber(const String& s, int from, int to, const char* key, float& out) {
  int p = weatherFindKey(s, from, to, key);
  if (p < 0) return false;
  int colon = s.indexOf(':', p);
  if (colon < 0 || colon >= to) return false;
  int i = colon + 1;
  while (i < to && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) i++;
  if (i >= to) return false;
  const char* start = s.c_str() + i;
  char* endp = nullptr;
  double v = strtod(start, &endp);
  if (endp == start) return false;
  if ((endp - s.c_str()) > to) return false;
  out = (float)v;
  return true;
}

static bool weatherJsonString(const String& s, int from, int to, const char* key, String& out) {
  int p = weatherFindKey(s, from, to, key);
  if (p < 0) return false;
  int colon = s.indexOf(':', p);
  if (colon < 0 || colon >= to) return false;
  int i = colon + 1;
  while (i < to && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) i++;
  if (i >= to || s[i] != '"') return false;
  int q1 = i + 1;
  int q2 = s.indexOf('"', q1);
  if (q2 < 0 || q2 > to) return false;
  out = s.substring(q1, q2);
  return true;
}

// 解析字符串数组，从每个 ISO 时间串中截取固定片段（11,5 -> HH:MM；5,5 -> MM-DD）
static int weatherParseStringArray(const String& s, int from, int to, const char* key,
                                   char dest[][6], int maxCount, int offset, int copyLen) {
  int p = weatherFindKey(s, from, to, key);
  if (p < 0) return 0;
  int arr = s.indexOf('[', p);
  if (arr < 0 || arr >= to) return 0;
  int i = arr + 1;
  int count = 0;
  while (i < to && count < maxCount) {
    while (i < to && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n' || s[i] == ',')) i++;
    if (i >= to || s[i] == ']') break;
    int q1 = s.indexOf('"', i);
    if (q1 < 0 || q1 >= to) break;
    int q2 = s.indexOf('"', q1 + 1);
    if (q2 < 0 || q2 >= to) break;
    int slen = q2 - q1 - 1;
    if (slen >= offset + copyLen) {
      String sub = s.substring(q1 + 1 + offset, q1 + 1 + offset + copyLen);
      strncpy(dest[count], sub.c_str(), 5);
      dest[count][5] = '\0';
      count++;
    }
    i = q2 + 1;
  }
  return count;
}

static int weatherParseNumberArray(const String& s, int from, int to, const char* key,
                                   float* out, int maxCount) {
  int p = weatherFindKey(s, from, to, key);
  if (p < 0) return 0;
  int arr = s.indexOf('[', p);
  if (arr < 0 || arr >= to) return 0;
  int i = arr + 1;
  int count = 0;
  while (i < to && count < maxCount) {
    while (i < to && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n' || s[i] == ',')) i++;
    if (i >= to || s[i] == ']') break;
    const char* start = s.c_str() + i;
    char* endp = nullptr;
    double v = strtod(start, &endp);
    if (endp == start) break;
    int next = (int)(endp - s.c_str());
    if (next > to) break;
    out[count++] = (float)v;
    i = next;
    while (i < to && s[i] != ',' && s[i] != ']') i++;
    if (i < to && s[i] == ']') break;
    i++;
  }
  return count;
}

// 通过 Open-Meteo HTTP 接口获取当前、未来 24 小时逐小时及未来三天天气预报
static bool weatherFetch(float lat, float lng, String& errOut) {
  errOut = "";
  if (WiFi.status() != WL_CONNECTED) {
    errOut = "not_connected";
    return false;
  }
  WiFiClient client;
  client.setRecvTimeout(6000);
  if (!client.connect("api.open-meteo.com", 80)) {
    errOut = "connect_failed";
    return false;
  }
  char path[320];
  snprintf(path, sizeof(path),
           "/v1/forecast?latitude=%.4f&longitude=%.4f"
           "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m"
           "&hourly=temperature_2m,weather_code"
           "&daily=weather_code,temperature_2m_max,temperature_2m_min"
           "&timezone=auto&forecast_days=4&forecast_hours=25",
           lat, lng);
  // 使用 HTTP/1.0 避免服务端返回 Transfer-Encoding: chunked，便于直接解析 JSON
  client.print("GET ");
  client.print(path);
  client.println(" HTTP/1.0");
  client.println("Host: api.open-meteo.com");
  client.println("User-Agent: BW16-Tools");
  client.println("Connection: close");
  client.println();

  String resp;
  resp.reserve(2048);
  unsigned long start = millis();
  while ((millis() - start) < 8000UL) {
    while (client.available()) {
      int c = client.read();
      if (c >= 0 && resp.length() < 4096) resp += (char)c;
    }
    if (!client.connected() && !client.available()) break;
    delay(5);
  }
  client.stop();

  int headerEnd = resp.indexOf("\r\n\r\n");
  if (headerEnd < 0) {
    errOut = "bad_response";
    return false;
  }
  String body = resp.substring(headerEnd + 4);
  if (body.indexOf("\"error\":true") >= 0 || body.indexOf("\"current\":{") < 0) {
    errOut = "bad_response";
    return false;
  }

  // 当前天气
  int curStart = body.indexOf("\"current\":{");
  int curEnd = body.indexOf('}', curStart);
  float curT = 0, curH = 0, curC = 0, curW = 0;
  String curTime;
  if (curStart < 0 || curEnd < 0 ||
      !weatherJsonNumber(body, curStart, curEnd, "temperature_2m", curT) ||
      !weatherJsonNumber(body, curStart, curEnd, "relative_humidity_2m", curH) ||
      !weatherJsonNumber(body, curStart, curEnd, "weather_code", curC) ||
      !weatherJsonNumber(body, curStart, curEnd, "wind_speed_10m", curW)) {
    errOut = "parse_failed";
    return false;
  }
  weatherJsonString(body, curStart, curEnd, "time", curTime);

  // 逐小时天气（25 项：第 0 项为当前小时，从第 1 项开始得到未来 24 小时）
  int hStart = body.indexOf("\"hourly\":{");
  int hEnd = (hStart >= 0) ? body.indexOf('}', hStart) : -1;
  if (hStart < 0 || hEnd < 0) {
    errOut = "parse_failed";
    return false;
  }
  static char hLabels[25][6];
  static float hTemps[25];
  static float hCodes[25];
  int hLabelCount = weatherParseStringArray(body, hStart, hEnd, "time", hLabels, 25, 11, 5);
  int hTempCount = weatherParseNumberArray(body, hStart, hEnd, "temperature_2m", hTemps, 25);
  int hCodeCount = weatherParseNumberArray(body, hStart, hEnd, "weather_code", hCodes, 25);
  int hRaw = hLabelCount;
  if (hTempCount < hRaw) hRaw = hTempCount;
  if (hCodeCount < hRaw) hRaw = hCodeCount;
  if (hRaw < 2) {
    errOut = "parse_failed";
    return false;
  }

  // 每日天气预报（第 0 天为今天，取第 1~3 天作为未来三天）
  int dStart = body.indexOf("\"daily\":{");
  int dEnd = (dStart >= 0) ? body.indexOf('}', dStart) : -1;
  if (dStart < 0 || dEnd < 0) {
    errOut = "parse_failed";
    return false;
  }
  static char dLabels[4][6];
  static float dMax[4];
  static float dMin[4];
  static float dCodes[4];
  int dLabelCount = weatherParseStringArray(body, dStart, dEnd, "time", dLabels, 4, 5, 5);
  int dMaxCount = weatherParseNumberArray(body, dStart, dEnd, "temperature_2m_max", dMax, 4);
  int dMinCount = weatherParseNumberArray(body, dStart, dEnd, "temperature_2m_min", dMin, 4);
  int dCodeCount = weatherParseNumberArray(body, dStart, dEnd, "weather_code", dCodes, 4);
  int dRaw = dLabelCount;
  if (dMaxCount < dRaw) dRaw = dMaxCount;
  if (dMinCount < dRaw) dRaw = dMinCount;
  if (dCodeCount < dRaw) dRaw = dCodeCount;
  if (dRaw < 2) {
    errOut = "parse_failed";
    return false;
  }

  // 写入全局天气结果
  s_weather.valid = true;
  s_weather.curTemp = weatherRound(curT);
  s_weather.curHumidity = weatherRound(curH);
  s_weather.curCode = (uint8_t)((int)(curC + 0.5f));
  s_weather.curWind = curW;
  if (curTime.length() >= 16) {
    strncpy(s_weather.curLabel, curTime.substring(11, 16).c_str(), 5);
  } else {
    strncpy(s_weather.curLabel, "--:--", 5);
  }
  s_weather.curLabel[5] = '\0';

  s_weather.hourCount = 0;
  for (int i = 1; i < hRaw && s_weather.hourCount < 24; i++) {
    WeatherHour& h = s_weather.hours[s_weather.hourCount++];
    h.temp = weatherRound(hTemps[i]);
    h.code = (uint8_t)((int)(hCodes[i] + 0.5f));
    strncpy(h.label, hLabels[i], 5);
    h.label[5] = '\0';
  }
  s_weather.dayCount = 0;
  for (int i = 1; i < dRaw && s_weather.dayCount < 3; i++) {
    WeatherDay& d = s_weather.days[s_weather.dayCount++];
    d.tmax = weatherRound(dMax[i]);
    d.tmin = weatherRound(dMin[i]);
    d.code = (uint8_t)((int)(dCodes[i] + 0.5f));
    strncpy(d.label, dLabels[i], 5);
    d.label[5] = '\0';
  }
  return true;
}

// 天气/宠物功能独立运行时确保已连接默认 WiFi（STA）
static bool weatherConnectSta(unsigned long connectTimeoutMs, unsigned long dhcpTimeoutMs) {
  if (WiFi.status() == WL_CONNECTED) {
    IPAddress ip = WiFi.localIP();
    if (ip[0] != 0 && ip[0] != 255) return true;
  }
  const char* s = CLOCK_WIFI_SSID;
  if (s == NULL || s[0] == '\0' || strcmp(s, "YOUR_WIFI_SSID") == 0 || strcmp(s, "你的WiFi名称") == 0) {
    return false;
  }
  const char* p = CLOCK_WIFI_PASS;
  Serial.print("[Weather] 连接默认 WiFi: ");
  Serial.println(s);
  // 先关闭当前射频，再手动以纯 STA 模式重新拉起。
  // 开机时钟校时可能已初始化过 WiFiDrv（init_wlan=true），此时仅 wifi_off() 后再
  // WiFi.begin() 不会重新执行 wifi_on(STA)，会导致 netif DOWN、连接报错。
  wifi_off();
  delay(300);
  arduino_wifi_mode_check = 0x00; // 仅 STA，避免被判成 AP 或 STA+AP
  wifi_on(RTW_MODE_STA);
  delay(300);
  if (p != NULL && p[0] != '\0') {
    WiFi.begin((char*)s, p);
  } else {
    WiFi.begin((char*)s);
  }
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < connectTimeoutMs) delay(100);
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.disconnect();
    return false;
  }
  t0 = millis();
  IPAddress ip(0, 0, 0, 0);
  while ((millis() - t0) < dhcpTimeoutMs) {
    ip = WiFi.localIP();
    if (ip[0] != 0 && ip[0] != 255) break;
    delay(100);
  }
  if (ip[0] == 0 || ip[0] == 255) {
    WiFi.disconnect();
    return false;
  }
  g_webUiWifiDriverInited = true;
  Serial.print("[Weather] WiFi 已连接，IP: ");
  Serial.println(ip);
  delay(300);
  return true;
}

// ===== 天气界面绘制 =====
static void weatherPrepareText() {
  display.setTextColor(SSD1306_WHITE);
  u8g2_for_adafruit_gfx.setFont(MINI_FONT_WQY12);
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
}

static void weatherTextCentered(int y, const String& text) {
  int w = u8g2_for_adafruit_gfx.getUTF8Width(text.c_str());
  int x = (display.width() - w) / 2;
  if (x < 0) x = 0;
  u8g2_for_adafruit_gfx.setCursor(x, y);
  u8g2_for_adafruit_gfx.print(text.c_str());
}

static void weatherDrawCurrent() {
  char line[48];
  display.clearDisplay();
  weatherPrepareText();
  String title = String("当前天气 ") + String(s_weather.curLabel);
  weatherTextCentered(12, title);
  weatherTextCentered(27, String(weatherCodeText(s_weather.curCode)));
  snprintf(line, sizeof(line), "温度:%dC 湿度:%d%%", s_weather.curTemp, s_weather.curHumidity);
  weatherTextCentered(42, String(line));
  int windTenth = weatherRound(s_weather.curWind * 10.0f);
  snprintf(line, sizeof(line), "风:%d.%dkm/h OK:小时", windTenth / 10, windTenth % 10);
  weatherTextCentered(57, String(line));
  display.display();
}

static void weatherDrawHourly(int index) {
  if (s_weather.hourCount <= 0) return;
  if (index < 0) index = 0;
  if (index >= s_weather.hourCount) index = s_weather.hourCount - 1;
  char line[48];
  const WeatherHour& h = s_weather.hours[index];
  display.clearDisplay();
  weatherPrepareText();
  snprintf(line, sizeof(line), "%d小时后 %s", index + 1, h.label);
  weatherTextCentered(12, String(line));
  weatherTextCentered(27, String(weatherCodeText(h.code)));
  snprintf(line, sizeof(line), "温度:%dC", h.temp);
  weatherTextCentered(42, String(line));
  weatherTextCentered(57, String("OK:三天预报 BK:退出"));
  display.display();
}

static void weatherDrawDaily(int index) {
  if (s_weather.dayCount <= 0) return;
  if (index < 0) index = 0;
  if (index >= s_weather.dayCount) index = s_weather.dayCount - 1;
  char line[48];
  const WeatherDay& d = s_weather.days[index];
  const char* dayName = (index == 0) ? "明天" : ((index == 1) ? "后天" : "大后天");
  display.clearDisplay();
  weatherPrepareText();
  snprintf(line, sizeof(line), "%s %s", dayName, d.label);
  weatherTextCentered(12, String(line));
  weatherTextCentered(27, String(weatherCodeText(d.code)));
  snprintf(line, sizeof(line), "最高:%dC 最低:%dC", d.tmax, d.tmin);
  weatherTextCentered(42, String(line));
  weatherTextCentered(57, String("OK:当前 BK:退出"));
  display.display();
}

static void weatherShowMessage(const String& line1, const String& line2, const String& line3) {
  display.clearDisplay();
  weatherPrepareText();
  weatherTextCentered(16, line1);
  weatherTextCentered(34, line2);
  weatherTextCentered(52, line3);
  display.display();
}

static bool weatherAnyKeyPressed() {
  return digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW ||
         digitalRead(BTN_OK) == LOW || digitalRead(BTN_BACK) == LOW;
}

void homeActionWeather() {
  if (!g_displayReady) return;
  while (weatherAnyKeyPressed()) delay(10);

  weatherShowMessage(String("正在获取天气..."), String("请稍候"), String(""));

  // 1. 确保联网（默认 WiFi）
  if (!weatherConnectSta(10000UL, 8000UL)) {
    weatherShowMessage(String("天气获取失败"), String("请检查默认WiFi"), String("按BACK返回"));
    while (digitalRead(BTN_BACK) != LOW) delay(10);
    while (digitalRead(BTN_BACK) == LOW) delay(10);
    return;
  }

  // 2. 确保已有定位经纬度（高德 IP 定位）
  if (!g_amapOk || (g_amapLng == 0.0f && g_amapLat == 0.0f)) {
    String key = amapGetKey();
    if (key.length() == 0) {
      weatherShowMessage(String("天气获取失败"), String("请配置高德Key"), String("按BACK返回"));
      while (digitalRead(BTN_BACK) != LOW) delay(10);
      while (digitalRead(BTN_BACK) == LOW) delay(10);
      return;
    }
    String amapErr;
    if (!amapFetchLocation(key, amapErr)) {
      weatherShowMessage(String("天气获取失败"), String("定位失败"), String("按BACK返回"));
      while (digitalRead(BTN_BACK) != LOW) delay(10);
      while (digitalRead(BTN_BACK) == LOW) delay(10);
      return;
    }
  }

  // 3. 获取天气数据
  String err;
  if (!weatherFetch(g_amapLat, g_amapLng, err) || !s_weather.valid || s_weather.hourCount <= 0 || s_weather.dayCount <= 0) {
    String reason = String("天气数据解析失败");
    if (err == "not_connected") reason = String("请检查默认WiFi");
    else if (err == "connect_failed") reason = String("天气服务连接失败");
    weatherShowMessage(String("天气获取失败"), reason, String("按BACK返回"));
    while (digitalRead(BTN_BACK) != LOW) delay(10);
    while (digitalRead(BTN_BACK) == LOW) delay(10);
    return;
  }

  // 4. 交互界面：当前天气 -> 逐小时 -> 未来三天 -> 当前天气，BACK 直接返回主菜单
  int view = 0; // 0=当前, 1=小时, 2=天数
  int index = 0;
  bool prevUp = false, prevDown = false, prevOk = false, prevBack = false;
  weatherDrawCurrent();

  while (true) {
    bool upDown = (digitalRead(BTN_UP) == LOW);
    bool downDown = (digitalRead(BTN_DOWN) == LOW);
    bool okDown = (digitalRead(BTN_OK) == LOW);
    bool backDown = (digitalRead(BTN_BACK) == LOW);

    if (backDown && !prevBack) {
      while (digitalRead(BTN_BACK) == LOW) delay(10);
      break; // 直接退回主界面
    }
    if (okDown && !prevOk) {
      view = (view + 1) % 3;
      index = 0;
      if (view == 0) weatherDrawCurrent();
      else if (view == 1) weatherDrawHourly(index);
      else weatherDrawDaily(index);
    }
    if (view == 1) {
      if (upDown && !prevUp) {
        index = (index <= 0) ? (s_weather.hourCount - 1) : (index - 1);
        weatherDrawHourly(index);
      }
      if (downDown && !prevDown) {
        index = (index + 1) % s_weather.hourCount;
        weatherDrawHourly(index);
      }
    } else if (view == 2) {
      if (upDown && !prevUp) {
        index = (index <= 0) ? (s_weather.dayCount - 1) : (index - 1);
        weatherDrawDaily(index);
      }
      if (downDown && !prevDown) {
        index = (index + 1) % s_weather.dayCount;
        weatherDrawDaily(index);
      }
    }

    prevUp = upDown;
    prevDown = downDown;
    prevOk = okDown;
    prevBack = backDown;
    delay(10);
  }
}

#endif
