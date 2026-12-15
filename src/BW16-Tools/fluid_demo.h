/*
 * fluid_demo.h - 网格化 FLIP/PIC 流体演示（SSD1306 128x64 单色）
 *
 * 参考 sandyFluid：先粒子到网格（P2G），再压力投影，最后网格到粒子（G2P）。
 * 网格 32x32，每格 2x2 像素，在屏幕中央显示为 64x64 正方形。
 * 默认 600 粒子，OK 切换 400/600/800；每帧 2 个子步，压力迭代 6 次。
 * 初始水域约 384 格，超过 1024 格网格的 1/3。
 *
 * 本 PCB 无姿态陀螺仪，UP/DOWN 分别模拟逆时针/顺时针旋转 90 度，
 * 只平滑改变重力方向并施加少量切向速度，不重新初始化粒子。BACK 退出。
 */

#ifndef FLUID_DEMO_H
#define FLUID_DEMO_H

#define FLUID_GX        32
#define FLUID_GY        32
#define FLUID_CELLS     (FLUID_GX * FLUID_GY)
#define FLUID_CELL_PX   2
#define FLUID_XOFF      32
#define FLUID_YOFF      0
#define FLUID_MAX_PART  800
#define FLUID_SUBSTEPS  2
#define FLUID_ITER      6
#define FLUID_GRAVITY   0.18f
#define FLUID_MIN_DIST  0.80f   // 粒子最小间距（格），用于保持液体体积

// 网格场与粒子全部从堆分配，避免占用静态 RAM（BD_RAM_NS）
static float *fl_u = nullptr;
static float *fl_v = nullptr;
static float *fl_p = nullptr;
static float *fl_div = nullptr;
static float *fl_w = nullptr;

static float *fl_px = nullptr;
static float *fl_py = nullptr;
static float *fl_pvx = nullptr;
static float *fl_pvy = nullptr;
static int    fl_particles = 600;

// 粒子邻接表：用于间距约束，避免颗粒塌缩成一条线
static int16_t *fl_cellHead = nullptr;
static int16_t *fl_next = nullptr;

static void flFree() {
  free(fl_u); free(fl_v); free(fl_p); free(fl_div); free(fl_w);
  free(fl_px); free(fl_py); free(fl_pvx); free(fl_pvy);
  free(fl_cellHead); free(fl_next);
  fl_u = fl_v = fl_p = fl_div = fl_w = nullptr;
  fl_px = fl_py = fl_pvx = fl_pvy = nullptr;
  fl_cellHead = nullptr;
  fl_next = nullptr;
}

static bool flAlloc() {
  fl_u   = (float*)malloc(sizeof(float) * FLUID_CELLS);
  fl_v   = (float*)malloc(sizeof(float) * FLUID_CELLS);
  fl_p   = (float*)malloc(sizeof(float) * FLUID_CELLS);
  fl_div = (float*)malloc(sizeof(float) * FLUID_CELLS);
  fl_w   = (float*)malloc(sizeof(float) * FLUID_CELLS);
  fl_px  = (float*)malloc(sizeof(float) * FLUID_MAX_PART);
  fl_py  = (float*)malloc(sizeof(float) * FLUID_MAX_PART);
  fl_pvx = (float*)malloc(sizeof(float) * FLUID_MAX_PART);
  fl_pvy = (float*)malloc(sizeof(float) * FLUID_MAX_PART);
  fl_cellHead = (int16_t*)malloc(sizeof(int16_t) * FLUID_CELLS);
  fl_next = (int16_t*)malloc(sizeof(int16_t) * FLUID_MAX_PART);
  if (!fl_u || !fl_v || !fl_p || !fl_div || !fl_w ||
      !fl_px || !fl_py || !fl_pvx || !fl_pvy ||
      !fl_cellHead || !fl_next) {
    flFree();
    return false;
  }
  return true;
}

// 模拟设备旋转：当前重力角与目标重力角
static float fl_angle = 0.0f;
static float fl_targetAngle = 0.0f;

static inline int flIndex(int x, int y) { return y * FLUID_GX + x; }

static inline bool flSolid(int x, int y) {
  return (x == 0 || x == FLUID_GX - 1 || y == 0 || y == FLUID_GY - 1);
}

static inline float flClamp(float v, float lo, float hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static void flInitParticles() {
  for (int i = 0; i < fl_particles; i++) {
    // 初始水域约 24x16=384 格，超过 32x32 网格的 1/3
    fl_px[i] = 4.0f + (float)random(0, 240) * 0.1f;
    fl_py[i] = 8.0f + (float)random(0, 160) * 0.1f;
    fl_pvx[i] = 0.0f;
    fl_pvy[i] = 0.0f;
  }
}

// 粒子到网格：双线性权重累加速度与密度
static void flP2G() {
  memset(fl_u, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_v, 0, sizeof(float) * FLUID_CELLS);
  memset(fl_w, 0, sizeof(float) * FLUID_CELLS);

  for (int i = 0; i < fl_particles; i++) {
    float gx = flClamp(fl_px[i] - 0.5f, 0.0f, FLUID_GX - 1.001f);
    float gy = flClamp(fl_py[i] - 0.5f, 0.0f, FLUID_GY - 1.001f);
    int x0 = (int)gx;
    int y0 = (int)gy;
    float tx = gx - x0;
    float ty = gy - y0;

    for (int dy = 0; dy <= 1; dy++) {
      int y = y0 + dy;
      for (int dx = 0; dx <= 1; dx++) {
        int x = x0 + dx;
        float w = (dx ? tx : 1.0f - tx) * (dy ? ty : 1.0f - ty);
        int k = flIndex(x, y);
        fl_u[k] += fl_pvx[i] * w;
        fl_v[k] += fl_pvy[i] * w;
        fl_w[k] += w;
      }
    }
  }

  for (int k = 0; k < FLUID_CELLS; k++) {
    if (fl_w[k] > 0.0001f) {
      fl_u[k] /= fl_w[k];
      fl_v[k] /= fl_w[k];
    } else {
      fl_u[k] = fl_v[k] = 0.0f;
    }
  }
}

static void flApplyForces(float dt) {
  // 屏幕坐标 y 向下，angle=0 时重力向下
  float gx = FLUID_GRAVITY * sinf(fl_angle);
  float gy = FLUID_GRAVITY * cosf(fl_angle);

  for (int y = 0; y < FLUID_GY; y++) {
    for (int x = 0; x < FLUID_GX; x++) {
      int k = flIndex(x, y);
      if (flSolid(x, y)) {
        fl_u[k] = fl_v[k] = 0.0f;
        continue;
      }
      if (fl_w[k] > 0.0001f) {
        fl_u[k] += gx * dt;
        fl_v[k] += gy * dt;
      }
    }
  }
}

static void flDivergence() {
  for (int y = 0; y < FLUID_GY; y++) {
    for (int x = 0; x < FLUID_GX; x++) {
      int k = flIndex(x, y);
      if (flSolid(x, y) || fl_w[k] <= 0.0001f) {
        fl_div[k] = 0.0f;
        continue;
      }
      float ul = fl_u[flIndex(x - 1, y)];
      float ur = fl_u[flIndex(x + 1, y)];
      float vb = fl_v[flIndex(x, y - 1)];
      float vt = fl_v[flIndex(x, y + 1)];
      fl_div[k] = 0.5f * (ur - ul) + 0.5f * (vt - vb);
    }
  }
}

static void flSolvePressure() {
  memset(fl_p, 0, sizeof(float) * FLUID_CELLS);

  for (int it = 0; it < FLUID_ITER; it++) {
    for (int y = 0; y < FLUID_GY; y++) {
      for (int x = 0; x < FLUID_GX; x++) {
        int k = flIndex(x, y);
        if (flSolid(x, y) || fl_w[k] <= 0.0001f) continue;

        float pl = flSolid(x - 1, y) ? fl_p[k] : fl_p[flIndex(x - 1, y)];
        float pr = flSolid(x + 1, y) ? fl_p[k] : fl_p[flIndex(x + 1, y)];
        float pb = flSolid(x, y - 1) ? fl_p[k] : fl_p[flIndex(x, y - 1)];
        float pt = flSolid(x, y + 1) ? fl_p[k] : fl_p[flIndex(x, y + 1)];
        fl_p[k] = (pl + pr + pb + pt - fl_div[k]) * 0.25f;
      }
    }
  }
}

static void flProject() {
  for (int y = 0; y < FLUID_GY; y++) {
    for (int x = 0; x < FLUID_GX; x++) {
      int k = flIndex(x, y);
      if (flSolid(x, y)) {
        fl_u[k] = fl_v[k] = 0.0f;
        continue;
      }
      if (fl_w[k] <= 0.0001f) continue;

      float pl = fl_p[flIndex(x - 1, y)];
      float pr = fl_p[flIndex(x + 1, y)];
      float pb = fl_p[flIndex(x, y - 1)];
      float pt = fl_p[flIndex(x, y + 1)];
      fl_u[k] -= 0.5f * (pr - pl);
      fl_v[k] -= 0.5f * (pt - pb);
    }
  }
}

// 网格到粒子：双线性采样速度
static void flG2P() {
  for (int i = 0; i < fl_particles; i++) {
    float gx = flClamp(fl_px[i] - 0.5f, 0.0f, FLUID_GX - 1.001f);
    float gy = flClamp(fl_py[i] - 0.5f, 0.0f, FLUID_GY - 1.001f);
    int x0 = (int)gx;
    int y0 = (int)gy;
    float tx = gx - x0;
    float ty = gy - y0;

    float u = 0.0f, v = 0.0f;
    for (int dy = 0; dy <= 1; dy++) {
      int y = y0 + dy;
      for (int dx = 0; dx <= 1; dx++) {
        int x = x0 + dx;
        float w = (dx ? tx : 1.0f - tx) * (dy ? ty : 1.0f - ty);
        int k = flIndex(x, y);
        u += fl_u[k] * w;
        v += fl_v[k] * w;
      }
    }

    // PIC：直接取网格速度，画面更稳定
    fl_pvx[i] = flClamp(u, -3.0f, 3.0f);
    fl_pvy[i] = flClamp(v, -3.0f, 3.0f);
  }
}

static void flAdvect(float dt) {
  for (int i = 0; i < fl_particles; i++) {
    fl_px[i] += fl_pvx[i] * dt;
    fl_py[i] += fl_pvy[i] * dt;

    if (fl_px[i] < 1.1f) {
      fl_px[i] = 1.1f;
      fl_pvx[i] = 0.0f;
    }
    if (fl_px[i] > FLUID_GX - 1.1f) {
      fl_px[i] = FLUID_GX - 1.1f;
      fl_pvx[i] = 0.0f;
    }
    if (fl_py[i] < 1.1f) {
      fl_py[i] = 1.1f;
      fl_pvy[i] = 0.0f;
    }
    if (fl_py[i] > FLUID_GY - 1.1f) {
      fl_py[i] = FLUID_GY - 1.1f;
      fl_pvy[i] = 0.0f;
    }
  }
}

// 粒子间距约束：PIC 只约束速度散度，不能防止粒子在边界处压成一条线。
// 用空间哈希邻接表把过近粒子推开，模拟粒子体积和液体厚度。
static void flSeparate() {
  const float minDist2 = FLUID_MIN_DIST * FLUID_MIN_DIST;

  for (int iter = 0; iter < 3; iter++) {
    for (int k = 0; k < FLUID_CELLS; k++) fl_cellHead[k] = -1;

    for (int i = 0; i < fl_particles; i++) {
      int cx = (int)flClamp(fl_px[i], 0.0f, FLUID_GX - 1.0f);
      int cy = (int)flClamp(fl_py[i], 0.0f, FLUID_GY - 1.0f);
      int k = flIndex(cx, cy);
      fl_next[i] = fl_cellHead[k];
      fl_cellHead[k] = i;
    }

    for (int i = 0; i < fl_particles; i++) {
      int cx = (int)flClamp(fl_px[i], 0.0f, FLUID_GX - 1.0f);
      int cy = (int)flClamp(fl_py[i], 0.0f, FLUID_GY - 1.0f);

      for (int y = (cy > 0 ? cy - 1 : 0); y <= (cy < FLUID_GY - 1 ? cy + 1 : cy); y++) {
        for (int x = (cx > 0 ? cx - 1 : 0); x <= (cx < FLUID_GX - 1 ? cx + 1 : cx); x++) {
          for (int j = fl_cellHead[flIndex(x, y)]; j >= 0; j = fl_next[j]) {
            if (j <= i) continue;
            float dx = fl_px[j] - fl_px[i];
            float dy = fl_py[j] - fl_py[i];
            float d2 = dx * dx + dy * dy;
            if (d2 >= minDist2) continue;

            float d = sqrtf(d2);
            float nx, ny;
            if (d < 0.001f) {
              // 完全重合时按索引给一个确定性的分离方向
              nx = ((i + j) & 1) ? 1.0f : -1.0f;
              ny = ((i + j) & 2) ? 1.0f : -1.0f;
              d = 0.001f;
            } else {
              nx = dx / d;
              ny = dy / d;
            }

            float push = (FLUID_MIN_DIST - d) * 0.35f;
            fl_px[i] -= nx * push;
            fl_py[i] -= ny * push;
            fl_px[j] += nx * push;
            fl_py[j] += ny * push;

            // 少量分离速度，避免下一帧又立即压回去
            fl_pvx[i] -= nx * push * 0.20f;
            fl_pvy[i] -= ny * push * 0.20f;
            fl_pvx[j] += nx * push * 0.20f;
            fl_pvy[j] += ny * push * 0.20f;
          }
        }
      }
    }

    for (int i = 0; i < fl_particles; i++) {
      fl_px[i] = flClamp(fl_px[i], 1.1f, FLUID_GX - 1.1f);
      fl_py[i] = flClamp(fl_py[i], 1.1f, FLUID_GY - 1.1f);
    }
  }
}

static void flStep() {
  float dt = 1.0f / (float)FLUID_SUBSTEPS;
  for (int s = 0; s < FLUID_SUBSTEPS; s++) {
    flP2G();
    flApplyForces(dt);
    flDivergence();
    flSolvePressure();
    flProject();
    flG2P();
    flAdvect(dt);
  }

  flSeparate();

  // 平滑趋近目标角度，模拟设备旋转过程中的重力方向变化
  float diff = fl_targetAngle - fl_angle;
  fl_angle += diff * 0.10f;
  if (fabsf(diff) < 0.001f) fl_angle = fl_targetAngle;
}

// 非阻塞按键边沿检测：按下立即响应，不等待释放
struct FlButtonState {
  uint8_t pin;
  uint8_t last;
  unsigned long ms;
};

static FlButtonState fl_btnUp   = {BTN_UP, HIGH, 0};
static FlButtonState fl_btnDown = {BTN_DOWN, HIGH, 0};
static FlButtonState fl_btnOk   = {BTN_OK, HIGH, 0};
static FlButtonState fl_btnBack = {BTN_BACK, HIGH, 0};

static bool flButtonEdge(FlButtonState &b) {
  uint8_t now = digitalRead(b.pin);
  unsigned long t = millis();
  bool edge = false;
  if (b.last == HIGH && now == LOW && t - b.ms > 120) {
    edge = true;
    b.ms = t;
  }
  b.last = now;
  return edge;
}

// 只改变重力方向，并施加少量旋转切向速度，不重置粒子
static void flRotate(float dir) {
  fl_targetAngle += dir * 1.5707963f;
  float cx = FLUID_GX * 0.5f;
  float cy = FLUID_GY * 0.5f;
  for (int i = 0; i < fl_particles; i++) {
    float dx = fl_px[i] - cx;
    float dy = fl_py[i] - cy;
    fl_pvx[i] += -dir * dy * 0.025f;
    fl_pvy[i] +=  dir * dx * 0.025f;
  }
}

static void flRender(int fps) {
  display.clearDisplay();

  // 按密度填充 2x2 格子，形成连续液体观感
  for (int y = 0; y < FLUID_GY; y++) {
    for (int x = 0; x < FLUID_GX; x++) {
      int k = flIndex(x, y);
      if (fl_w[k] > 0.18f) {
        display.fillRect(FLUID_XOFF + x * FLUID_CELL_PX,
                         FLUID_YOFF + y * FLUID_CELL_PX,
                         FLUID_CELL_PX, FLUID_CELL_PX, SSD1306_WHITE);
      }
    }
  }

  display.drawRect(FLUID_XOFF - 1, FLUID_YOFF,
                   FLUID_GX * FLUID_CELL_PX + 2,
                   FLUID_GY * FLUID_CELL_PX, SSD1306_WHITE);

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(fl_particles);
  display.print("P ");
  display.print(fps);
  display.print("fps");
  display.display();
}

void runFluidDemo() {
  Wire.setClock(400000);  // 100kHz 下整帧约 92ms，必须提速
  if (!flAlloc()) {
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
  flInitParticles();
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

    if (flButtonEdge(fl_btnBack)) break;
    if (flButtonEdge(fl_btnUp)) {
      flRotate(1.0f);    // 逆时针 90°，不重置粒子
    }
    if (flButtonEdge(fl_btnDown)) {
      flRotate(-1.0f);   // 顺时针 90°，不重置粒子
    }
    if (flButtonEdge(fl_btnOk)) {
      fl_particles = (fl_particles == 400) ? 600 : (fl_particles == 600 ? 800 : 400);
      flInitParticles();
    }
  }

  display.clearDisplay();
  display.display();
  flFree();
  Wire.setClock(100000);
}

#endif  // FLUID_DEMO_H
