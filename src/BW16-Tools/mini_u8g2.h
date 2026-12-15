/*
 * mini_u8g2.h - 中文字库子集绘制层，接口与 U8G2_FOR_ADAFRUIT_GFX 兼容
 *
 * 目的：全量 u8g2_font_wqy12_t_gb2312 约 204KB，超出 OTA 单分区预算。
 * 这里只保留源码实际用到的字符（mini_font_data.h，由 tools/fontgen.ps1 生成），
 * 中文/ASCII 走定制点阵；setFont 传入其他 u8g2 字体（如 ncenB14）时仍委托原生 u8g2，
 * 因此现有 print/getUTF8Width/setCursor 等调用点无需改动。
 *
 * 中文模式用 MINI_FONT_WQY12 作为字体标识（哨兵指针，不引用真实大字体数组）。
 */

#ifndef MINI_U8G2_H
#define MINI_U8G2_H

#include <Adafruit_GFX.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "mini_font_data.h"

#define MINI_FONT_WQY12 ((const uint8_t *)1)

class MiniU8G2 : public Print {
public:
  void begin(Adafruit_GFX &gfx) {
    _gfx = &gfx;
    _u8g2.begin(gfx);
  }

  void setFont(const uint8_t *font) {
    if (font == MINI_FONT_WQY12) {
      _mini = true;
      return;
    }
    _mini = false;
    _u8g2.setFont(font);
  }

  void setFontMode(uint8_t mode) { _u8g2.setFontMode(mode); }

  void setForegroundColor(uint16_t color) {
    _color = color;
    _u8g2.setForegroundColor(color);
  }

  void setCursor(int16_t x, int16_t y) {
    _x = x;
    _y = y;
    _u8g2.setCursor(x, y);
  }

  uint16_t getUTF8Width(const char *s) {
    if (!_mini) return _u8g2.getUTF8Width(s);
    uint16_t width = 0;
    while (*s) {
      uint32_t cp;
      s += utf8Decode((const uint8_t *)s, &cp);
      const MiniGlyph *g = findGlyph(cp);
      if (!g && cp < 128) g = findGlyph('?');
      width += g ? g->adv : 12;
    }
    return width;
  }

  using Print::write;

  size_t write(uint8_t c) override {
    if (!_mini) return _u8g2.write(c);

    if (_need == 0) {
      if (c < 0x80) {
        drawCodepoint(c);
      } else if ((c & 0xE0) == 0xC0) {
        _cp = c & 0x1F;
        _need = 1;
      } else if ((c & 0xF0) == 0xE0) {
        _cp = c & 0x0F;
        _need = 2;
      } else if ((c & 0xF8) == 0xF0) {
        _cp = c & 0x07;
        _need = 3;
      }
    } else {
      _cp = (_cp << 6) | (c & 0x3F);
      if (--_need == 0) drawCodepoint(_cp);
    }
    return 1;
  }

private:
  U8G2_FOR_ADAFRUIT_GFX _u8g2;
  Adafruit_GFX *_gfx = nullptr;
  bool _mini = true;
  uint16_t _color = 1;
  int16_t _x = 0, _y = 0;
  uint32_t _cp = 0;
  uint8_t _need = 0;

  static uint8_t utf8Decode(const uint8_t *s, uint32_t *cp) {
    if (s[0] < 0x80) {
      *cp = s[0];
      return 1;
    }
    if ((s[0] & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
      *cp = ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
      return 2;
    }
    if ((s[0] & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
      *cp = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
      return 3;
    }
    *cp = s[0];
    return 1;
  }

  static const MiniGlyph *findGlyph(uint32_t cp) {
    int lo = 0, hi = MINI_FONT_COUNT - 1;
    while (lo <= hi) {
      int mid = (lo + hi) / 2;
      uint32_t code = mini_font_glyphs[mid].code;
      if (code < cp) lo = mid + 1;
      else if (code > cp) hi = mid - 1;
      else return &mini_font_glyphs[mid];
    }
    return nullptr;
  }

  void drawCodepoint(uint32_t cp) {
    if (cp == '\r' || cp == '\n') return;
    const MiniGlyph *g = findGlyph(cp);
    if (!g && cp < 128) g = findGlyph('?');  // 非法 ASCII 控制字符回退为 ?
    if (!g) {
      // 子集之外的字符（如未收录的中文 SSID）：画空心方框标识缺字，
      // 占位宽度与全角字一致，不影响后续字符位置
      if (_gfx) {
        int16_t top = _y - MINI_FONT_ASCENT;
        _gfx->drawRect(_x + 1, top + 2, 10, 10, _color);
      }
      _x += 12;
      return;
    }
    if (_gfx) {
      const uint8_t *data = mini_font_bitmap + g->offset;
      int16_t top = _y - MINI_FONT_ASCENT;
      _gfx->startWrite();
      for (uint8_t yy = 0; yy < MINI_FONT_H; yy++) {
        uint16_t row = ((uint16_t)data[2 * yy] << 8) | data[2 * yy + 1];
        if (!row) continue;
        for (uint8_t xx = 0; xx < g->w; xx++) {
          if (row & (0x8000 >> xx)) _gfx->writePixel(_x + xx, top + yy, _color);
        }
      }
      _gfx->endWrite();
    }
    _x += g->adv;
  }
};

#endif
