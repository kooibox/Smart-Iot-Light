/*
 * @file    main.cpp
 * @brief   物联网智能照明系统 — 主程序入口
 *
 * 硬件平台：Arduino UNO R3 + ESP-01
 * 功能概要：
 *   - HC-SR501 人体感应
 *   - 光敏电阻昼夜判断
 *   - LED 自动/手动控制
 *   - ESP-01 WiFi 远程控制
 *   - OLED 显示 / DHT11 温湿度 (加分项)
 */

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"
#include "hal/pir_sensor.h"
#include "hal/light_sensor.h"
#include "hal/led_controller.h"
#include "hal/button.h"
#include "hal/dht11_sensor.h"
#include "hal/oled_display.h"
#include "network/wifi_manager.h"
#include "network/web_server.h"
#include "application/mode_manager.h"

/* 全局对象 -----------------------------------------------------------------*/
PirSensor       g_pir;          /* 人体红外传感器                             */
LightSensor     g_light;        /* 光敏传感器                                 */
LedController   g_led;          /* LED 控制器                                 */
Button          g_button;       /* 独立按键 (加分项)                          */
Dht11Sensor     g_dht;          /* DHT11 温湿度传感器 (加分项)                */
OledDisplay     g_oled;         /* OLED 显示屏 (加分项)                       */
WifiManager     g_wifi;         /* ESP-01 WiFi 管理器                         */
ModeManager     g_modeMgr(g_pir, g_light, g_led); /* 模式管理器               */
WebServer       g_web(g_wifi, g_modeMgr);         /* 网页服务器               */

/* WiFi 连接参数 (请根据实际网络修改) --------------------------------------*/
const char* WIFI_SSID     = "YOUR_SSID";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";

/* setup ———————————————————————————————————————————————————————————————————*/
void setup() {
    Serial.begin(SERIAL_BAUD);
    while (!Serial) { ; }

    Serial.println(F("=== IoT Smart Lighting System ==="));

    /* 初始化所有硬件模块 */
    g_pir.begin();
    g_light.begin();
    g_led.begin();
    g_button.begin();
    g_dht.begin();
    g_modeMgr.begin();
    g_oled.begin();

    /* 连接 WiFi */
    Serial.println(F("Connecting to WiFi..."));
    if (g_wifi.connect(WIFI_SSID, WIFI_PASSWORD)) {
        Serial.print(F("WiFi connected. IP: "));
        Serial.println(g_wifi.localIP());
    } else {
        Serial.println(F("WiFi connection failed"));
    }

    /* 启动网页服务器 */
    g_web.begin();

    Serial.println(F("System ready."));
}

/* loop ————————————————————————————————————————————————————————————————————*/
void loop() {
    /* 按键扫描：短按切换模式，长按强制回 AUTO */
    ButtonEvent btn_event = g_button.scan();
    if (btn_event == ButtonEvent::SHORT_PRESS) {
        g_modeMgr.toggleMode();
        Serial.print(F("[BTN] Mode → "));
        Serial.println(g_modeMgr.currentMode() == SystemMode::AUTO ? F("AUTO") : F("MANUAL"));
        g_led.blink(2, g_modeMgr.currentMode() == SystemMode::AUTO ? Colors::GREEN : Colors::BLUE);
    } else if (btn_event == ButtonEvent::LONG_PRESS) {
        g_modeMgr.setMode(SystemMode::AUTO);
        Serial.println(F("[BTN] Long press → AUTO"));
        g_led.blink(5, Colors::GREEN);
    }

    /* 自动模式控制逻辑 */
    g_modeMgr.update();

    /* 处理网页远程控制请求 */
    g_web.handleClient();

    /* 更新 OLED 显示信息 */
    g_oled.showMode(g_modeMgr.currentMode() == SystemMode::AUTO ? "AUTO" : "MANUAL");
    g_oled.showLightStatus(g_light.isDark() ? "DARK" : "BRIGHT");
    g_oled.showHumanDetected(g_pir.isHumanDetected());
    RgbColor rgb = g_led.currentColor();
    g_oled.showLedStatus(g_led.isOn(), rgb.r, rgb.g, rgb.b);

    /* DHT11 温湿度采集 (加分项) */
    if (g_dht.read()) {
        g_oled.showTemperature(g_dht.temperature(), g_dht.humidity());
        g_web.setTemperature(g_dht.temperature());
        g_web.setHumidity(g_dht.humidity());
    }

    g_oled.refresh();
}
