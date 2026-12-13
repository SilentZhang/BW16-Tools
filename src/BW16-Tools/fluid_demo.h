/*
 * fluid_demo.h - FLIP 风格流体演示（SSD1306 128x64 单色）
 *
 * 网格 64x32（每格 2x2 像素），粒子数可在 300/600/1000 间切换。
 * 流程：粒子→网格(P2G) → 重力 → 散度 → 压力松弛 → 网格→粒子(G2P) → 平流 → 边界。
 *
 * 内存全部在运行时从堆分配（静态分配会导致 BD_RAM 溢出），
 * 分配失败时自动降低粒子数。
 *
 * 操作：UP 切换粒子数，BACK 退出。
 */

#ifndef FLUID_DEMO_H
#define FLUID_DEMO_H

#define FLUID_GX        64      // 网格宽（格）
#define FLUID_GY        32      // 网格高（格）
#define FLUID_CELL_PX   2       // 每格像素
#define FLUID_MAX_PART  1000
#define FLUID_ITER      16      // 压力迭代次数
#define FLUID_GRAVITY   0.12f

#define FLUID_CELLS (FLUID_GX * FLUID_GY)

// 全部使用堆内存：静态数组会让 BD_RAM 溢出
static float   *fl_vx  = nullptr;
static float   *fl_vy  = nullptr;
static float   *fl_p   = nullptr;
static float   *fl_div = nullptr;
static uint8_t *fl_cnt = nullptr;

static float *fl_px  = nullptr;
static float *fl_py  = nullptr;
static float *fl_pvx = nullptr;
static float *fl_pvy = nullptr;

static int fl_particles = 600;
static int fl_capacity = 0;   // 已分配的粒子数组容量

static inline int flIndex(int x, int y) { return y * FLUID_GX + x; }

static void flFree() {
  free(fl_vx);  free(fl_vy);  free(fl_p);   free(fl_div); free(fl_cnt);
  free(fl_px);  free(fl_py);  free(fl_pvx); free(fl_pvy);
  fl_vx = fl_vy = fl_p = fl_div = nullptr;
  fl_px = fl_py = fl_pvx = fl_pvy = nullptr;
  if (fl_cnt) { free(fl_cnt); fl_cnt = nullptr; }
  fl_capacity = 0;
}

static bool flEnsureFields() {
  if (!fl_vx) {
    fl_vx  = (float*)malloc(sizeof(float) * FLUID_CELLS);
    fl_vy  = (float*)malloc(sizeof(float) * FLUID_CELLS);
    fl_p   = (float*)malloc(sizeof(float) * FLUID_CELLS);
    fl_div = (float*)malloc(sizeof(float) * FLUID_CELLS);
    fl_cnt = (uint8_t*)malloc(sizeof(uint8_t) * FLUID_CELLS);
  }
  return fl_vx && fl_vy && fl_p && fl_div && fl_cnt;
}

static bool flEnsureParticles(int count) {
  if (fl_px && fl_capacity >= count) return true;
  free(fl_px); free(fl_py); free(fl_pvx); free(fl_pvy);
  fl_px = fl_py = fl_pvx = fl_pvy = nullptr;
  fl_capacity = 0;

  fl_px  = (float*)malloc(sizeof(float) * count);
  fl_py  = (float*)malloc(sizeof(float) * count);
  fl_pvx = (float*)malloc(sizeof(float) * count);
  fl_pvy = (float*)malloc(sizeof(float) * count);
  if (!fl_px || !fl_py || !fl_pvx || !fl_pvy) {
    free(fl_px); free(fl_py); free(fl_pvx); free(fl_pvy);
    fl_px = fl_py = fl_pvx = fl_pvy = nullptr;
    return false;
  }
  fl_capacity = count;
  return true;
}

// 重新注入到左侧射流入口
static void flRespawn(int i) {
  fl_px[i]  = 1.0f + (float)random(0, 100) * 0.03f;
  fl_py[i]  = 1.0f + (float)random(0, FLUID_GY - 2);
  fl_pvx[i] = 1.2f + (float)random(0, 50) * 0.01f;
  fl_pvy[i] = ((float)random(0, 100) - 50.0f) * 0.006f;
}

static bool flInit(int count) {
  if (count > FLUID_MAX_PART) count = FLUID_MAX_PART;

  if (!flEnsureFields()) {
    Serial.println("[FLUID] 网格内存分配失败");
    flFree();
    return false;
  }

  // 粒子内存不足时逐级减半
  while (count >= 100 && !flEnsureParticles(count)) count /= 2;
  if (count < 100) {
    Serial.println("[FLUID] 粒子内存分配失败");
    flFree();
    return false;
  }

  fl_particles = count;
  memset(fl_vx, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_vy, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_p, 0, sizeof(float) * FLUID_CELLS);
  for (int i = 0; i < fl_particles; i++) flRespawn(i);
  return true;
}

// 粒子速度按双线性权重累加到网格
static void flP2G() {
  memset(fl_vx, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_vy, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_cnt, 0, sizeof(uint8_t) * FLUID_CELLS);

  for (int i = 0; i < fl_particles; i++) {
    float gx = fl_px[i] - 0.5f;
    float gy = fl_py[i] - 0.5f;
    int x0 = (int)floorf(gx);
    int y0 = (int)floorf(gy);
    float tx = gx - (float)x0;
    float ty = gy - (float)y0;

    for (int dy = 0; dy < 2; dy++) {
      int y = y0 + dy;
      if (y < 0 || y >= FLUID_GY) continue;
      for (int dx = 0; dx < 2; dx++) {
        int x = x0 + dx;
        if (x < 0 || x >= FLUID_GX) continue;
        float w = (dx ? tx : (1.0f - tx)) * (dy ? ty : (1.0f - ty));
        int k = flIndex(x, y);
        fl_vx[k] += fl_pvx[i] * w;
        fl_vy[k] += fl_pvy[i] * w;
        if (fl_cnt[k] < 255) fl_cnt[k]++;
      }
    }
  }

  for (int k = 0; k < FLUID_CELLS; k++) {
    if (fl_cnt[k]) {
      float inv = 1.0f / (float)fl_cnt[k];
      fl_vx[k] *= inv;
      fl_vy[k] *= inv;
    }
    fl_vy[k] -= FLUID_GRAVITY;
  }
}

// 计算散度
static void flDivergence() {
  for (int y = 0; y < FLUID_GY; y++) {
    for (int x = 0; x < FLUID_GX; x++) {
      int k = flIndex(x, y);
      float vl = fl_vx[(x > 0) ? k - 1 : k];
      float vr = fl_vx[(x < FLUID_GX - 1) ? k + 1 : k];
      float vb = fl_vy[(y > 0) ? k - FLUID_GX : k];
      float vt = fl_vy[(y < FLUID_GY - 1) ? k + FLUID_GX : k];
      fl_div[k] = 0.5f * (vr - vl) + 0.5f * (vt - vb);
    }
  }
}

// 压力松弛（Gauss-Seidel）
static void flSolvePressure() {
  for (int it = 0; it < FLUID_ITER; it++) {
    for (int y = 0; y < FLUID_GY; y++) {
      for (int x = 0; x < FLUID_GX; x++) {
        int k = flIndex(x, y);
        float pl = fl_p[(x > 0) ? k - 1 : k];
        float pr = fl_p[(x < FLUID_GX - 1) ? k + 1 : k];
        float pb = fl_p[(y > 0) ? k - FLUID_GX : k];
        float pt = fl_p[(y < FLUID_GY - 1) ? k + FLUID_GX : k];
        fl_p[k] = (fl_div[k] + pl + pr + pb + pt) * 0.25f;
      }
    }
  }
}

// 网格速度回传粒子，并用压力梯度修正
static void flG2P() {
  for (int i = 0; i < fl_particles; i++) {
    float gx = fl_px[i] - 0.5f;
    float gy = fl_py[i] - 0.5f;
    int x0 = (int)floorf(gx);
    int y0 = (int)floorf(gy);
    float tx = gx - (float)x0;
    float ty = gy - (float)y0;

    float svx = 0.0f, svy = 0.0f, gpx = 0.0f, gpy = 0.0f;
    for (int dy = 0; dy < 2; dy++) {
      int y = y0 + dy;
      if (y < 0 || y >= FLUID_GY) continue;
      for (int dx = 0; dx < 2; dx++) {
        int x = x0 + dx;
        if (x < 0 || x >= FLUID_GX) continue;
        float w = (dx ? tx : (1.0f - tx)) * (dy ? ty : (1.0f - ty));
        int k = flIndex(x, y);
        svx += fl_vx[k] * w;
        svy += fl_vy[k] * w;
        gpx += fl_p[(x < FLUID_GX - 1) ? k + 1 : k] * w;
        gpy += fl_p[(y < FLUID_GY - 1) ? k + FLUID_GX : k] * w;
      }
    }

    // 以网格速度为主，保留少量惯性，避免完全耗散
    fl_pvx[i] = fl_pvx[i] * 0.15f + svx * 0.85f - gpx * 0.5f;
    fl_pvy[i] = fl_pvy[i] * 0.15f + svy * 0.85f - gpy * 0.5f;
  }
}

// 位置推进与边界处理
static void flAdvect() {
  for (int i = 0; i < fl_particles; i++) {
    fl_px[i] += fl_pvx[i];
    fl_py[i] += fl_pvy[i];

    // 撞到右墙后回收到射流入口，维持持续流动
    if (fl_px[i] >= (float)FLUID_GX - 0.5f) {
      flRespawn(i);
      continue;
    }
    if (fl_px[i] < 0.5f) {
      fl_px[i] = 0.5f;
      if (fl_pvx[i] < 0.0f) fl_pvx[i] = -fl_pvx[i] * 0.4f;
    }
    if (fl_py[i] < 0.5f) {
      fl_py[i] = 0.5f;
      if (fl_pvy[i] < 0.0f) fl_pvy[i] = -fl_pvy[i] * 0.3f;
    }
    if (fl_py[i] > (float)FLUID_GY - 0.5f) {
      fl_py[i] = (float)FLUID_GY - 0.5f;
      if (fl_pvy[i] > 0.0f) fl_pvy[i] = -fl_pvy[i] * 0.3f;
    }
  }
}

static void flStep() {
  flP2G();
  memset(fl_p, 0, sizeof(float) * FLUID_CELLS);
  flDivergence();
  flSolvePressure();
  flG2P();
  flAdvect();
}

// 按键：按下并释放返回 true（低电平有效）
static bool flButtonPressed(uint8_t pin) {
  if (digitalRead(pin) != LOW) return false;
  delay(25);
  if (digitalRead(pin) != LOW) return false;
  unsigned long t0 = millis();
  while (digitalRead(pin) == LOW && millis() - t0 < 600) delay(5);
  return true;
}

static void flRender(int fps) {
  display.clearDisplay();

  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);

  for (int i = 0; i < fl_particles; i++) {
    int px = (int)(fl_px[i] * (float)FLUID_CELL_PX);
    int py = SCREEN_HEIGHT - 1 - (int)(fl_py[i] * (float)FLUID_CELL_PX);
    if (px > 0 && px < SCREEN_WIDTH - 1 && py > 0 && py < SCREEN_HEIGHT - 1) {
      display.drawPixel(px, py, SSD1306_WHITE);
    }
  }

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 4);
  display.print(fl_particles);
  display.print("P ");
  display.print(fps);
  display.print("fps");
  display.display();
}

void runFluidDemo() {
  Wire.setClock(400000);  // 100kHz 下整帧约 92ms，必须提速
  if (!flInit(fl_particles)) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 20);
    display.print("内存不足");
    display.display();
    delay(1500);
    Wire.setClock(100000);
    return;
  }
  stabilizeButtonState();

  int frames = 0;
  int fps = 0;
  unsigned long fpsMs = millis();

  while (true) {
    flStep();
    frames++;
    if (millis() - fpsMs >= 1000) {
      fps = frames;
      frames = 0;
      fpsMs = millis();
    }
    flRender(fps);

    if (flButtonPressed(BTN_BACK)) break;
    if (flButtonPressed(BTN_UP)) {
      int next = (fl_particles <= 300) ? 600 : (fl_particles <= 600 ? 1000 : 300);
      flInit(next);
    }
  }

  display.clearDisplay();
  display.display();
  flFree();
  Wire.setClock(100000);
}

#endif  // FLUID_DEMO_H
