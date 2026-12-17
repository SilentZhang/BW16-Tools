/*
 * mini_u8g2.h - 无屏模式（WebUI 控制）下的空显示层
 *
 * 屏幕相关代码仍保留以兼容旧菜单逻辑，但无屏模式下不会点亮 OLED：
 * 所有文字绘制与宽度计算均为空操作，不再依赖 U8g2_for_Adafruit_GFX 及中文字库。
 */

#ifndef MINI_U8G2_H
#define MINI_U8G2_H

#include <Adafruit_GFX.h>
#include <stdint.h>

// 原中文字库 / 英文点阵字体的占位符号（绘制为空操作）
#define MINI_FONT_WQY12 ((const uint8_t *)0)
static const uint8_t u8g2_font_ncenB10_tr[1] = {0};
static const uint8_t u8g2_font_ncenB14_tr[1] = {0};

class MiniU8G2 : public Print {
public:
  void begin(Adafruit_GFX &) {}
  void setFont(const uint8_t *) {}
  void setFontMode(uint8_t) {}
  void setForegroundColor(uint16_t) {}
  void setCursor(int16_t, int16_t) {}
  uint16_t getUTF8Width(const char *) { return 0; }
  size_t write(uint8_t) override { return 1; }
};

#endif
