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

void homeActionPet() {
  if (!g_displayReady) return;

  // 等待进入菜单时的按键释放
  while (petAnyButtonPressed()) delay(10);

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

    if (upDown && !prevUp) petActionFeed(now);
    if (downDown && !prevDown) petActionPlay(now);
    if (okDown && !prevOk) petActionSleep(now);

    if (backDown) {
      if (!prevBack) backDownAt = now;
      if (now - backDownAt >= 800UL) {
        while (digitalRead(BTN_BACK) == LOW) delay(10);
        break; // 退出宠物
      }
    } else if (prevBack) {
      // 短按 BACK 松开时执行清洁
      petActionClean(now);
    }

    prevUp = upDown;
    prevDown = downDown;
    prevOk = okDown;
    prevBack = backDown;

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

  // 退出后恢复表情状态，避免影响待机表情模式
  u8g2.deferSend = false;
  g_face->RandomBehavior = true;
  g_face->Behavior.GoToEmotion(Normal);
  g_face->Expression.GoTo_Normal();
}

#endif
