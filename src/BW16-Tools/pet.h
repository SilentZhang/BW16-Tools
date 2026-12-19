/*
 * pet.h - 表情宠物（复用 face 表情引擎，实体按键互动）
 *
 * 操作：
 *   UP   : 喂食
 *   DOWN : 玩耍
 *   OK   : 睡觉 / 唤醒
 *   BACK : 清洁（单击）
 *   长按 BACK : 退出宠物返回菜单
 */

#ifndef PET_H
#define PET_H

#include <string.h>
#include <math.h>

// 天气模块提供的 STA 连接函数（实现在 weather.h），复用它可靠的重连逻辑
static bool weatherConnectSta(unsigned long connectTimeoutMs, unsigned long dhcpTimeoutMs);

struct PetState {
  bool initialized = false;
  int food = 80;
  int mood = 80;
  int energy = 80;
  int clean = 85;
  bool sleeping = false;

  unsigned long lastSimMs = 0;
  uint8_t foodAcc = 0;
  uint8_t moodAcc = 0;
  uint8_t energyAcc = 0;
  uint8_t cleanAcc = 0;

  unsigned long reactionUntil = 0;
  int lastEmotion = -1;

  char message[24] = "";
  unsigned long messageUntil = 0;
};

static PetState s_pet;

static inline bool petAnyButtonPressed() {
  return digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW ||
         digitalRead(BTN_OK) == LOW || digitalRead(BTN_BACK) == LOW;
}

static int petClamp(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

// 每秒钟推进一次状态衰减/恢复（进入时可补算离开期间的时间，最多补 1 小时）
static void petAdvanceTime(unsigned long now) {
  if (!s_pet.initialized) {
    s_pet.initialized = true;
    s_pet.lastSimMs = now;
    return;
  }
  unsigned long elapsed = now - s_pet.lastSimMs;
  unsigned long seconds = elapsed / 1000UL;
  if (seconds == 0) return;
  s_pet.lastSimMs += seconds * 1000UL;
  if (seconds > 3600UL) seconds = 3600UL;

  for (unsigned long i = 0; i < seconds; i++) {
    if (s_pet.sleeping) {
      // 睡觉：恢复精力，饥饿缓慢下降
      if (++s_pet.energyAcc >= 2) {
        s_pet.energyAcc = 0;
        s_pet.energy = petClamp(s_pet.energy + 2, 0, 100);
      }
      if (++s_pet.foodAcc >= 20) {
        s_pet.foodAcc = 0;
        s_pet.food = petClamp(s_pet.food - 1, 0, 100);
      }
    } else {
      if (++s_pet.foodAcc >= 8) {
        s_pet.foodAcc = 0;
        s_pet.food = petClamp(s_pet.food - 1, 0, 100);
      }
      if (++s_pet.moodAcc >= 10) {
        s_pet.moodAcc = 0;
        s_pet.mood = petClamp(s_pet.mood - 1, 0, 100);
      }
      if (++s_pet.energyAcc >= 12) {
        s_pet.energyAcc = 0;
        s_pet.energy = petClamp(s_pet.energy - 1, 0, 100);
      }
      if (++s_pet.cleanAcc >= 15) {
        s_pet.cleanAcc = 0;
        s_pet.clean = petClamp(s_pet.clean - 1, 0, 100);
      }
    }
  }
}

static void petSetMessage(const char* msg, unsigned long now, unsigned long ms = 2200UL) {
  snprintf(s_pet.message, sizeof(s_pet.message), "%s", msg);
  s_pet.messageUntil = now + ms;
}

static void petReact(eEmotions emotion, const char* msg, unsigned long now) {
  if (g_face) {
    g_face->Behavior.GoToEmotion(emotion);
  }
  s_pet.lastEmotion = (int)emotion;
  s_pet.reactionUntil = now + 1800UL;
  petSetMessage(msg, now);
}

static eEmotions petBaselineEmotion() {
  if (s_pet.sleeping) return Sleepy;
  if (s_pet.food <= 20 || s_pet.mood <= 20) return Sad;
  if (s_pet.energy <= 18) return Sleepy;
  if (s_pet.clean <= 20) return Annoyed;
  if (s_pet.food <= 40 || s_pet.mood <= 40 || s_pet.clean <= 40) return Worried;
  if (s_pet.energy <= 35) return Unimpressed;
  if (s_pet.food > 65 && s_pet.mood > 65 && s_pet.energy > 45 && s_pet.clean > 55) return Happy;
  return Normal;
}

static void petActionFeed(unsigned long now) {
  if (s_pet.sleeping) {
    petSetMessage("Zzz... wake me first", now);
    return;
  }
  if (s_pet.food >= 95) {
    petSetMessage("Too full!", now);
    return;
  }
  s_pet.food = petClamp(s_pet.food + 20, 0, 100);
  s_pet.mood = petClamp(s_pet.mood + 3, 0, 100);
  petReact(Glee, "Yummy!", now);
}

static void petActionPlay(unsigned long now) {
  if (s_pet.sleeping) {
    petSetMessage("Zzz... wake me first", now);
    return;
  }
  if (s_pet.energy <= 15) {
    petSetMessage("Too tired to play", now);
    return;
  }
  if (s_pet.mood >= 95) {
    petSetMessage("Already happy!", now);
    return;
  }
  s_pet.mood = petClamp(s_pet.mood + 20, 0, 100);
  s_pet.energy = petClamp(s_pet.energy - 10, 0, 100);
  s_pet.food = petClamp(s_pet.food - 5, 0, 100);
  s_pet.clean = petClamp(s_pet.clean - 5, 0, 100);
  petReact(Glee, "Play time!", now);
}

static void petActionSleep(unsigned long now) {
  s_pet.sleeping = !s_pet.sleeping;
  if (s_pet.sleeping) {
    petReact(Sleepy, "Zzz... good night", now);
    s_pet.reactionUntil = now + 1200UL;
  } else {
    petReact(Normal, "Good morning!", now);
  }
}

static void petActionClean(unsigned long now) {
  if (s_pet.sleeping) {
    petSetMessage("Zzz... wake me first", now);
    return;
  }
  if (s_pet.clean >= 95) {
    petSetMessage("Already clean!", now);
    return;
  }
  s_pet.clean = 100;
  s_pet.mood = petClamp(s_pet.mood + 4, 0, 100);
  petReact(Awe, "Squeaky clean!", now);
}

static void petDrawHud(const PetState& p, unsigned long now) {
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // 顶部四个状态条：F=食物 M=心情 E=精力 C=清洁
  const char labels[4] = {'F', 'M', 'E', 'C'};
  int vals[4] = {p.food, p.mood, p.energy, p.clean};
  display.fillRect(0, 0, 128, 9, SSD1306_BLACK);
  for (int i = 0; i < 4; i++) {
    int x = i * 32 + 2;
    display.drawChar(x, 1, labels[i], SSD1306_WHITE, SSD1306_BLACK, 1);
    display.drawRect(x + 7, 2, 21, 5, SSD1306_WHITE);
    int w = (petClamp(vals[i], 0, 100) * 19) / 100;
    if (w > 0) display.fillRect(x + 8, 3, w, 3, SSD1306_WHITE);
  }

  // 底部提示行
  display.fillRect(0, 55, 128, 9, SSD1306_BLACK);
  display.setCursor(2, 56);
  if (p.message[0] != '\0' && (long)(p.messageUntil - now) > 0) {
    display.print(p.message);
  } else if (p.sleeping) {
    display.print(F("Sleeping... OK:Wake"));
  } else {
    // 交替提示操作
    unsigned long phase = (now / 3000UL) % 2UL;
    if (phase == 0) display.print(F("UP:Feed DN:Play"));
    else display.print(F("OK:Sleep BK:Clean"));
  }
}

// ===== 人体靠近感应（基于 WiFi STA 链路 RSSI 变化）=====
#define PET_PRESENCE_SAMPLE_MS   150UL
#define PET_PRESENCE_CALIB_MS    2500UL
#define PET_PRESENCE_DROP_DB     2.0f   // 快速均值相对基线变化达到该值判定有人靠近
#define PET_PRESENCE_STRONG_DB   4.5f   // 明显变化，立即确认
#define PET_PRESENCE_JITTER_DB   2.0f   // 波动明显增大（最小触发阈值）
#define PET_PRESENCE_DELTA_DB    5.0f   // 相邻两次采样突变达到该值立即确认
#define PET_PRESENCE_HOLD_MS     3500UL // 无动作持续多久判定人离开
#define PET_PRESENCE_REACT_MS    4000UL // 持续有人时的表情切换间隔
#define PET_PRESENCE_COMBO_MS    1150UL // 靠近连招每一步间隔
#define PET_PRESENCE_LEAVE_MS    1400UL // 离开回应表情保持时间

struct PetPresenceReaction {
  eEmotions emotion;
  const char* message;
};

// 停留期间轮换的丰富表情
static const PetPresenceReaction PET_PRESENCE_STAY_REACTIONS[] = {
  {Suspicious, "Watching you..."},
  {Focused,    "Can I help you?"},
  {Happy,      "Nice to see you!"},
  {Awe,        "So close!"},
  {Glee,       "Hehe!"},
  {Squint,     "I see you..."},
  {Skeptic,    "Are you real?"},
  {Surprised,  "Still there?"},
};

struct PetPresenceState {
  bool active = false;       // STA 已连接，感应可用
  bool hasSample = false;
  bool calibrated = false;
  unsigned long calibStartMs = 0;
  unsigned long lastSampleMs = 0;
  unsigned long lastLogMs = 0;
  unsigned long lastMotionMs = 0;
  unsigned long lastReactMs = 0;
  float base = 0.0f;         // 慢速基线
  float fast = 0.0f;         // 快速平均
  float jitter = 0.0f;       // 短时波动均值
  float jitterBase = 0.0f;   // 校准阶段的正常波动水平
  float jitterSum = 0.0f;
  int jitterCount = 0;
  int lastRssi = 0;
  int calibCount = 0;
  int hitCount = 0;
  int state = 0;             // 0=空闲 1=有人靠近/活动
  int stayIndex = 0;         // 停留表情轮换下标
  bool sleepReacted = false; // 睡眠时本次靠近是否已提醒过
  PetPresenceReaction combo[4];
  int comboLen = 0;
  int comboStep = 0;
  bool comboActive = false;
};

static PetPresenceState s_presence;

static void petPresenceDrawStatus(const char* text) {
  if (!g_displayReady) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  int w = (int)strlen(text) * 6;
  int x = (display.width() - w) / 2;
  if (x < 0) x = 0;
  display.setCursor(x, 28);
  display.print(text);
  display.display();
}

// 进入宠物时尝试连接默认 WiFi；失败则直接退回普通宠物模式
static bool petPresenceBegin() {
  s_presence = PetPresenceState();
  petPresenceDrawStatus("WiFi sensing...");
  bool ok = weatherConnectSta(5000UL, 4000UL);
  if (ok) {
    s_presence.active = true;
    Serial.println("[Pet] WiFi 已连接，开始人体感应校准");
  } else {
    Serial.println("[Pet] WiFi 未连接，仅使用普通宠物模式");
  }
  return ok;
}

// 感应专用的表情触发：可自定义保持时间，用于连招短间隔切换
static void petPresenceReact(eEmotions emotion, const char* msg, unsigned long now, unsigned long holdMs) {
  if (g_face) {
    g_face->Behavior.GoToEmotion(emotion);
  }
  s_pet.lastEmotion = (int)emotion;
  s_pet.reactionUntil = now + holdMs;
  petSetMessage(msg, now, holdMs > 1500UL ? holdMs : 1500UL);
}

static void petPresenceAddCombo(int idx, eEmotions emotion, const char* message) {
  if (idx < 0 || idx >= 4) return;
  s_presence.combo[idx].emotion = emotion;
  s_presence.combo[idx].message = message;
}

// 根据靠近程度和宠物当前状态生成靠近连招
static void petPresenceBuildCombo(int level) {
  int n = 0;
  bool hungry = (s_pet.food <= 40 || s_pet.mood <= 40);
  bool tired = (s_pet.energy <= 35);
  bool dirty = (s_pet.clean <= 20);
  const char* surpriseMsg = (level >= 3) ? "Whoa!" : "Who's there?";

  if (level == 1) {
    petPresenceAddCombo(n++, Squint, "Peeking...");
    if (hungry) {
      petPresenceAddCombo(n++, Glee, "Is that food?!");
      petPresenceAddCombo(n++, Happy, "Please feed me!");
    } else if (tired) {
      petPresenceAddCombo(n++, Unimpressed, "Too tired...");
      petPresenceAddCombo(n++, Worried, "So sleepy...");
    } else if (dirty) {
      petPresenceAddCombo(n++, Annoyed, "Need a bath!");
    } else {
      petPresenceAddCombo(n++, Focused, "Someone there?");
      petPresenceAddCombo(n++, Skeptic, "Hmm...?");
    }
  } else {
    petPresenceAddCombo(n++, Surprised, surpriseMsg);
    if (hungry) {
      petPresenceAddCombo(n++, Glee, "Is that food?!");
      petPresenceAddCombo(n++, Happy, "Please feed me!");
    } else if (tired) {
      petPresenceAddCombo(n++, Unimpressed, "Too tired...");
      petPresenceAddCombo(n++, Worried, "So sleepy...");
    } else if (dirty) {
      petPresenceAddCombo(n++, Annoyed, "Need a bath!");
    } else if (level >= 3) {
      petPresenceAddCombo(n++, Scared, "Too close!");
      petPresenceAddCombo(n++, Suspicious, "Watching you...");
    } else {
      petPresenceAddCombo(n++, Awe, "Oh, hello!");
      petPresenceAddCombo(n++, Happy, "Nice to see you!");
    }
  }
  s_presence.comboLen = n;
  s_presence.comboStep = 0;
  s_presence.comboActive = (n > 0);
}

// 用户按键互动时中断当前连招，让反应节奏重新开始
static void petPresenceOnUserAction(unsigned long now) {
  if (!s_presence.active) return;
  s_presence.comboActive = false;
  s_presence.comboStep = s_presence.comboLen;
  s_presence.lastReactMs = now;
  if (s_pet.sleeping) s_presence.sleepReacted = true;
}

static void petPresenceUpdate(unsigned long now) {
  if (!s_presence.active) return;
  if (WiFi.status() != WL_CONNECTED) {
    s_presence.active = false;
    s_presence.state = 0;
    Serial.println("[Pet] WiFi 断开，关闭人体感应");
    return;
  }
  if (now - s_presence.lastSampleMs < PET_PRESENCE_SAMPLE_MS) return;
  s_presence.lastSampleMs = now;

  int rawRssi = (int)WiFi.RSSI();
  if (rawRssi >= 0 || rawRssi <= -127) return; // 无效读数
  float rssi = (float)rawRssi;

  if (!s_presence.hasSample) {
    s_presence.hasSample = true;
    s_presence.base = rssi;
    s_presence.fast = rssi;
    s_presence.lastRssi = rawRssi;
    s_presence.jitter = 0.0f;
    s_presence.jitterBase = 0.0f;
    s_presence.jitterSum = 0.0f;
    s_presence.jitterCount = 0;
    s_presence.calibCount = 0;
    s_presence.calibStartMs = now;
    return;
  }

  float delta = fabsf(rssi - (float)s_presence.lastRssi);
  s_presence.lastRssi = rawRssi;
  s_presence.fast += 0.35f * (rssi - s_presence.fast);
  s_presence.jitter += 0.25f * (delta - s_presence.jitter);
  s_presence.jitterSum += delta;
  s_presence.jitterCount++;

  // 校准阶段：收敛基线，并按平时波动水平设定触发阈值
  if (!s_presence.calibrated) {
    s_presence.base += 0.20f * (rssi - s_presence.base);
    s_presence.calibCount++;
    if ((now - s_presence.calibStartMs) >= PET_PRESENCE_CALIB_MS && s_presence.calibCount >= 8) {
      float avgJitter = (s_presence.jitterCount > 0)
                          ? (s_presence.jitterSum / (float)s_presence.jitterCount) : 0.5f;
      s_presence.jitterBase = (avgJitter < 0.5f) ? 0.5f : avgJitter;
      s_presence.calibrated = true;
      s_presence.jitterSum = 0.0f;
      s_presence.jitterCount = 0;
      Serial.print("[Pet] 感应校准完成 RSSI=");
      Serial.print(s_presence.base, 1);
      Serial.print(" jitter=");
      Serial.println(s_presence.jitterBase, 2);
    }
    return;
  }

  float dev = s_presence.fast - s_presence.base;
  float absDev = fabsf(dev);
  float jitterLimit = s_presence.jitterBase * 1.8f + 0.8f;
  if (jitterLimit < PET_PRESENCE_JITTER_DB) jitterLimit = PET_PRESENCE_JITTER_DB;
  bool devHit = (absDev >= PET_PRESENCE_DROP_DB);
  bool jitterHit = (s_presence.jitter >= jitterLimit);
  bool deltaHit = (delta >= PET_PRESENCE_DELTA_DB);
  if (devHit || jitterHit || deltaHit) {
    if (s_presence.hitCount < 10) s_presence.hitCount++;
  } else {
    s_presence.hitCount = 0;
  }
  bool confirmed = (s_presence.hitCount >= 2) || (absDev >= PET_PRESENCE_STRONG_DB) || deltaHit;

  if (confirmed) {
    s_presence.lastMotionMs = now;
    if (s_presence.state == 0) {
      int level = 1;
      if (deltaHit || absDev >= PET_PRESENCE_STRONG_DB) level = 3;
      else if (absDev >= 3.0f || s_presence.jitter >= jitterLimit + 0.8f) level = 2;
      s_presence.state = 1;
      s_presence.lastReactMs = 0;
      s_presence.stayIndex = 0;
      s_presence.sleepReacted = false;
      petPresenceBuildCombo(level);
      Serial.print("[Pet] 检测到有人靠近 L");
      Serial.print(level);
      Serial.print(" RSSI=");
      Serial.print(rssi, 1);
      Serial.print(" base=");
      Serial.print(s_presence.base, 1);
      Serial.print(" dev=");
      Serial.println(dev, 1);
    }
  }

  if (s_presence.state == 1) {
    if (!confirmed && (now - s_presence.lastMotionMs) >= PET_PRESENCE_HOLD_MS) {
      s_presence.state = 0;
      s_presence.comboLen = 0;
      s_presence.comboStep = 0;
      s_presence.comboActive = false;
      s_presence.stayIndex = 0;
      s_presence.sleepReacted = false;
      s_presence.lastReactMs = 0;
      s_presence.hitCount = 0;
      Serial.println("[Pet] 人已离开");
      if (!s_pet.sleeping && (long)(now - s_pet.reactionUntil) >= 0) {
        petPresenceReact(Worried, "Don't go!", now, PET_PRESENCE_LEAVE_MS);
      }
    }
  } else {
    // 空闲时基线缓慢跟随环境变化
    s_presence.base += 0.003f * (rssi - s_presence.base);
  }

  // 睡眠时：有人靠近只轻微被吵到一次，不打断睡觉
  if (s_presence.state == 1 && s_pet.sleeping) {
    if (!s_presence.sleepReacted && (long)(now - s_pet.reactionUntil) >= 0) {
      petPresenceReact(Annoyed, "Mmm...?", now, 1200UL);
      s_presence.sleepReacted = true;
      s_presence.lastReactMs = now;
    }
  } else if (s_presence.state == 1 && (long)(now - s_pet.reactionUntil) >= 0) {
    // 清醒时：先播放分级连招，之后进入停留表情轮换；用户按键反应优先
    if (s_presence.comboActive && s_presence.comboStep < s_presence.comboLen) {
      if (s_presence.comboStep == 0 || (now - s_presence.lastReactMs) >= PET_PRESENCE_COMBO_MS) {
        const PetPresenceReaction& r = s_presence.combo[s_presence.comboStep];
        petPresenceReact(r.emotion, r.message, now, PET_PRESENCE_COMBO_MS);
        s_presence.comboStep++;
        s_presence.lastReactMs = now;
        if (s_presence.comboStep >= s_presence.comboLen) {
          s_presence.comboActive = false;
        }
      }
    } else if (s_presence.lastReactMs == 0 || (now - s_presence.lastReactMs) >= PET_PRESENCE_REACT_MS) {
      int count = (int)(sizeof(PET_PRESENCE_STAY_REACTIONS) / sizeof(PET_PRESENCE_STAY_REACTIONS[0]));
      int idx = s_presence.stayIndex % count;
      const PetPresenceReaction& r = PET_PRESENCE_STAY_REACTIONS[idx];
      petPresenceReact(r.emotion, r.message, now, 1700UL);
      s_presence.stayIndex++;
      s_presence.lastReactMs = now;
    }
  }

  // 每秒输出一次调试信息，便于按实际环境调整阈值
  if (now - s_presence.lastLogMs >= 1000UL) {
    s_presence.lastLogMs = now;
    Serial.print("[Pet] RSSI=");
    Serial.print(rssi, 1);
    Serial.print(" base=");
    Serial.print(s_presence.base, 1);
    Serial.print(" fast=");
    Serial.print(s_presence.fast, 1);
    Serial.print(" dev=");
    Serial.print(dev, 1);
    Serial.print(" jit=");
    Serial.print(s_presence.jitter, 1);
    Serial.print(" state=");
    Serial.println(s_presence.state);
  }
}

void homeActionPet() {
  if (!g_displayReady) return;

  // 等待进入菜单时的按键释放
  while (petAnyButtonPressed()) delay(10);

  // 尝试连接默认 WiFi 以启用 RSSI 人体靠近感应
  petPresenceBegin();

  if (!g_face) {
    g_face = new Face(128, 64, 40);
    g_face->Expression.GoTo_Normal();
    g_face->RandomLook = true;
    g_face->RandomBlink = true;
    g_face->Blink.Timer.SetIntervalMillis(3500);
  }
  g_face->RandomBehavior = false;
  g_face->RandomLook = true;
  g_face->RandomBlink = true;

  unsigned long now = millis();
  petAdvanceTime(now);
  g_face->Behavior.GoToEmotion(petBaselineEmotion());
  s_pet.lastEmotion = (int)petBaselineEmotion();

  // 操作说明页（暂缓脸谱自身刷新，与说明层合并为一次 OLED 提交）
  u8g2.deferSend = true;
  g_face->Update();
  display.setTextSize(1);
  display.fillRect(6, 9, 116, 44, SSD1306_BLACK);
  display.drawRect(6, 9, 116, 44, SSD1306_WHITE);
  display.setCursor(30, 12);
  display.print(F("VIRTUAL PET"));
  display.setCursor(11, 23);
  display.print(F("UP:Feed  DN:Play"));
  display.setCursor(11, 33);
  display.print(F("OK:Sleep BK:Clean"));
  display.setCursor(11, 43);
  display.print(F("Hold BACK:Exit"));
  display.display();
  u8g2.deferSend = false;
  unsigned long introStart = millis();
  while (millis() - introStart < 2600UL) {
    if (petAnyButtonPressed()) {
      while (petAnyButtonPressed()) delay(10);
      break;
    }
    delay(10);
  }

  bool prevUp = false, prevDown = false, prevOk = false, prevBack = false;
  unsigned long backDownAt = 0;
  unsigned long lastFaceUpdate = 0;

  while (true) {
    now = millis();
    petAdvanceTime(now);

    bool upDown = (digitalRead(BTN_UP) == LOW);
    bool downDown = (digitalRead(BTN_DOWN) == LOW);
    bool okDown = (digitalRead(BTN_OK) == LOW);
    bool backDown = (digitalRead(BTN_BACK) == LOW);

    bool userActed = false;
    if (upDown && !prevUp) { petActionFeed(now); userActed = true; }
    if (downDown && !prevDown) { petActionPlay(now); userActed = true; }
    if (okDown && !prevOk) { petActionSleep(now); userActed = true; }

    if (backDown) {
      if (!prevBack) backDownAt = now;
      if (now - backDownAt >= 800UL) {
        while (digitalRead(BTN_BACK) == LOW) delay(10);
        break; // 退出宠物
      }
    } else if (prevBack) {
      // 短按 BACK 松开时执行清洁
      petActionClean(now);
      userActed = true;
    }

    prevUp = upDown;
    prevDown = downDown;
    prevOk = okDown;
    prevBack = backDown;

    if (userActed) petPresenceOnUserAction(now);

    // WiFi RSSI 人体靠近感应（内部按 150ms 节流）
    petPresenceUpdate(now);

    // 更新表情：反应表情优先，随后回到当前状态对应表情
    if ((long)(now - s_pet.reactionUntil) >= 0) {
      eEmotions base = petBaselineEmotion();
      if ((int)base != s_pet.lastEmotion) {
        g_face->Behavior.GoToEmotion(base);
        s_pet.lastEmotion = (int)base;
      }
    }

    // 限制刷新率并合并脸谱+HUD 为单次提交，避免 SSD1306 全屏反复刷新造成闪烁
    if (now - lastFaceUpdate >= 60UL) {
      lastFaceUpdate = now;
      u8g2.deferSend = true;
      g_face->Update();
      petDrawHud(s_pet, now);
      display.display();
      u8g2.deferSend = false;
    }
    delay(10);
  }

  // 退出后关闭感应并恢复表情状态，避免影响待机表情模式
  s_presence.active = false;
  u8g2.deferSend = false;
  g_face->RandomBehavior = true;
  g_face->Behavior.GoToEmotion(Normal);
  g_face->Expression.GoTo_Normal();
}

#endif
