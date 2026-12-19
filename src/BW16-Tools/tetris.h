/*
 * tetris.h - 本地实体按键版俄罗斯方块
 *
 * 按键映射：
 *   UP   : 旋转
 *   DOWN : 加速下落（按住）
 *   OK   : 左移（可按住连发）
 *   BACK : 右移（单击）；长按退出游戏
 */

#ifndef TETRIS_H
#define TETRIS_H

#include <string.h>

// 场地 10x20，单格绘制 3x3 像素（实际填 2x2 留出网格间隙）
static const int TETRIS_COLS = 10;
static const int TETRIS_ROWS = 20;
static const int TETRIS_CELL = 3;
static const int TETRIS_FIELD_X = 4;
static const int TETRIS_FIELD_Y = 2;

// 7 种方块基准形状（4x4 位图，bit = row*4+col）
static const uint16_t kTetrisShapes[7] = {
  0x00F0, // I
  0x0660, // O
  0x0072, // T
  0x0036, // S
  0x0063, // Z
  0x0071, // J
  0x0074  // L
};

struct TetrisGame {
  uint8_t board[TETRIS_ROWS][TETRIS_COLS];
  uint8_t type;
  uint16_t mask;
  int px, py;
  uint8_t nextType;
  int score;
  int lines;
  int level;
  bool over;

  static uint8_t nextTetromino() {
    static uint8_t bag[7];
    static uint8_t idx = 7;
    if (idx >= 7) {
      for (uint8_t i = 0; i < 7; i++) bag[i] = i;
      for (int i = 6; i > 0; i--) {
        int j = random(0, i + 1);
        uint8_t t = bag[i];
        bag[i] = bag[j];
        bag[j] = t;
      }
      idx = 0;
    }
    return bag[idx++];
  }

  static uint16_t rotateCW(uint16_t m) {
    uint16_t out = 0;
    for (int r = 0; r < 4; r++) {
      for (int c = 0; c < 4; c++) {
        if (m & (1U << (r * 4 + c))) {
          int nr = c;
          int nc = 3 - r;
          out |= (uint16_t)(1U << (nr * 4 + nc));
        }
      }
    }
    return out;
  }

  bool fits(uint16_t m, int x, int y) const {
    for (int r = 0; r < 4; r++) {
      for (int c = 0; c < 4; c++) {
        if (!(m & (1U << (r * 4 + c)))) continue;
        int gx = x + c;
        int gy = y + r;
        if (gx < 0 || gx >= TETRIS_COLS || gy >= TETRIS_ROWS || gy < 0) return false;
        if (board[gy][gx]) return false;
      }
    }
    return true;
  }

  void reset() {
    memset(board, 0, sizeof(board));
    score = 0;
    lines = 0;
    level = 1;
    over = false;
    nextType = nextTetromino();
    spawn();
  }

  void spawn() {
    type = nextType;
    nextType = nextTetromino();
    mask = kTetrisShapes[type];
    px = 3;
    py = 0;
    if (!fits(mask, px, py)) {
      over = true;
    }
  }

  void moveHorizontal(int dx) {
    if (over) return;
    if (fits(mask, px + dx, py)) px += dx;
  }

  void rotate() {
    if (over) return;
    uint16_t nm = rotateCW(mask);
    static const int8_t kicks[6][2] = {
      {0, 0}, {-1, 0}, {1, 0}, {-2, 0}, {2, 0}, {0, -1}
    };
    for (int i = 0; i < 6; i++) {
      if (fits(nm, px + kicks[i][0], py + kicks[i][1])) {
        mask = nm;
        px += kicks[i][0];
        py += kicks[i][1];
        return;
      }
    }
  }

  void clearLines() {
    int cleared = 0;
    for (int y = TETRIS_ROWS - 1; y >= 0; y--) {
      bool full = true;
      for (int x = 0; x < TETRIS_COLS; x++) {
        if (!board[y][x]) {
          full = false;
          break;
        }
      }
      if (!full) continue;
      for (int yy = y; yy > 0; yy--) {
        memcpy(board[yy], board[yy - 1], TETRIS_COLS);
      }
      memset(board[0], 0, TETRIS_COLS);
      cleared++;
      y++; // 重新检查当前行
    }
    if (cleared > 0) {
      static const int kScore[5] = {0, 100, 300, 500, 800};
      score += kScore[cleared] * level;
      lines += cleared;
      level = lines / 10 + 1;
    }
  }

  void lockPiece() {
    for (int r = 0; r < 4; r++) {
      for (int c = 0; c < 4; c++) {
        if (!(mask & (1U << (r * 4 + c)))) continue;
        int gx = px + c;
        int gy = py + r;
        if (gx >= 0 && gx < TETRIS_COLS && gy >= 0 && gy < TETRIS_ROWS) {
          board[gy][gx] = 1;
        }
      }
    }
    clearLines();
    spawn();
  }

  void stepDown() {
    if (over) return;
    if (fits(mask, px, py + 1)) {
      py++;
    } else {
      lockPiece();
    }
  }
};

static inline bool tetrisAnyButtonPressed() {
  return digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW ||
         digitalRead(BTN_OK) == LOW || digitalRead(BTN_BACK) == LOW;
}

static void tetrisDrawBlock(int gx, int gy) {
  display.fillRect(TETRIS_FIELD_X + gx * TETRIS_CELL,
                   TETRIS_FIELD_Y + gy * TETRIS_CELL,
                   2, 2, SSD1306_WHITE);
}

static void tetrisDrawGame(const TetrisGame &g) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // 场地边框
  display.drawRect(3, 1, TETRIS_COLS * TETRIS_CELL + 2,
                   TETRIS_ROWS * TETRIS_CELL + 2, SSD1306_WHITE);

  // 已固定方块
  for (int y = 0; y < TETRIS_ROWS; y++) {
    for (int x = 0; x < TETRIS_COLS; x++) {
      if (g.board[y][x]) tetrisDrawBlock(x, y);
    }
  }

  // 当前下落方块
  if (!g.over) {
    for (int r = 0; r < 4; r++) {
      for (int c = 0; c < 4; c++) {
        if (!(g.mask & (1U << (r * 4 + c)))) continue;
        int gx = g.px + c;
        int gy = g.py + r;
        if (gx >= 0 && gx < TETRIS_COLS && gy >= 0 && gy < TETRIS_ROWS) {
          tetrisDrawBlock(gx, gy);
        }
      }
    }
  }

  // 右侧分数/行数/等级/下一个
  display.setTextSize(1);
  display.setCursor(40, 2);
  display.print(F("SCORE"));
  display.setTextSize(2);
  display.setCursor(40, 11);
  display.print(g.score);

  display.setTextSize(1);
  display.setCursor(40, 28);
  display.print(F("LINES"));
  display.setCursor(40, 37);
  display.print(g.lines);
  display.setCursor(40, 47);
  display.print(F("LEVEL"));
  display.setCursor(40, 56);
  display.print(g.level);

  display.setCursor(101, 2);
  display.print(F("NEXT"));
  display.drawRect(98, 12, 22, 20, SSD1306_WHITE);
  uint16_t nm = kTetrisShapes[g.nextType];
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (!(nm & (1U << (r * 4 + c)))) continue;
      display.fillRect(103 + c * 3, 14 + r * 3, 2, 2, SSD1306_WHITE);
    }
  }

  display.display();
}

static void tetrisDrawIntro() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(43, 2);
  display.print(F("TETRIS"));
  display.setCursor(8, 16);
  display.print(F("UP:Rotate"));
  display.setCursor(8, 26);
  display.print(F("DOWN:SoftDrop"));
  display.setCursor(8, 36);
  display.print(F("OK:Left BACK:Right"));
  display.setCursor(8, 46);
  display.print(F("Hold BACK:Exit"));
  display.setCursor(20, 56);
  display.print(F("Press OK:Start"));
  display.display();
}

static void tetrisDrawGameOver(int score) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.drawRect(10, 10, 108, 44, SSD1306_WHITE);
  display.setCursor(37, 16);
  display.print(F("GAME OVER"));
  display.setCursor(25, 26);
  String s = String("SCORE: ") + score;
  display.print(s);
  display.setCursor(34, 36);
  display.print(F("OK:Retry"));
  display.setCursor(32, 45);
  display.print(F("BACK:Exit"));
  display.display();
}

void homeActionTetris() {
  if (!g_displayReady) return; // 屏幕不可用时不进入游戏

  // 等待从菜单按下的按键释放
  while (tetrisAnyButtonPressed()) delay(10);

  // 开始说明页：OK 开始，BACK 返回菜单
  tetrisDrawIntro();
  while (true) {
    if (digitalRead(BTN_OK) == LOW) {
      delay(40);
      while (digitalRead(BTN_OK) == LOW) delay(10);
      break;
    }
    if (digitalRead(BTN_BACK) == LOW) {
      delay(40);
      while (digitalRead(BTN_BACK) == LOW) delay(10);
      return;
    }
    delay(10);
  }

  randomSeed((unsigned long)micros());
  static TetrisGame game;
  game.reset();

  unsigned long lastDrop = millis();
  unsigned long lastRender = 0;
  unsigned long okRepeatAt = 0;
  unsigned long backDownAt = 0;
  bool prevUp = false;
  bool prevOk = false;
  bool prevBack = false;

  while (true) {
    unsigned long now = millis();

    // 按键检测
    bool upDown = (digitalRead(BTN_UP) == LOW);
    bool downDown = (digitalRead(BTN_DOWN) == LOW);
    bool okDown = (digitalRead(BTN_OK) == LOW);
    bool backDown = (digitalRead(BTN_BACK) == LOW);

    if (upDown && !prevUp) {
      game.rotate();
    }

    // OK：左移，按住连发
    if (okDown) {
      if (!prevOk) {
        game.moveHorizontal(-1);
        okRepeatAt = now + 250;
      } else if ((long)(now - okRepeatAt) >= 0) {
        game.moveHorizontal(-1);
        okRepeatAt = now + 120;
      }
    }

    // BACK：单击右移；长按 800ms 退出游戏
    if (backDown) {
      if (!prevBack) {
        game.moveHorizontal(1);
        backDownAt = now;
      }
      if (now - backDownAt >= 800) {
        while (digitalRead(BTN_BACK) == LOW) delay(10);
        return;
      }
    }

    prevUp = upDown;
    prevOk = okDown;
    prevBack = backDown;

    // 下落节奏：按住 DOWN 时加速
    unsigned long normalInterval = (unsigned long)(700 - (game.level - 1) * 60);
    if (normalInterval < 100UL) normalInterval = 100UL;
    unsigned long interval = downDown ? 45UL : normalInterval;
    if (now - lastDrop >= interval) {
      lastDrop = now;
      game.stepDown();
    }

    if (now - lastRender >= 30) {
      lastRender = now;
      tetrisDrawGame(game);
    }

    if (game.over) {
      tetrisDrawGameOver(game.score);
      // 等待超调后的按键释放
      delay(50);
      while (true) {
        if (digitalRead(BTN_OK) == LOW) {
          while (digitalRead(BTN_OK) == LOW) delay(10);
          game.reset();
          lastDrop = millis();
          prevUp = prevOk = prevBack = false;
          break;
        }
        if (digitalRead(BTN_BACK) == LOW) {
          while (digitalRead(BTN_BACK) == LOW) delay(10);
          return;
        }
        delay(10);
      }
    }

    delay(10);
  }
}

#endif
