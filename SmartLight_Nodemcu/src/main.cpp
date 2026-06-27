/*
 * ArduinoIDE_SmartLight.ino → main.cpp
 * 物联网智能照明系统 — NodeMCU (ESP8266) 版本
 *
 * 功能：
 *   1. HC-SR501 人体红外传感器
 *   2. 光敏电阻模块
 *   3. RGB LED 灯控制 (VRBG 共阳极)
 *   4. 独立按键
 *   5. DHT11 温湿度传感器
 *   6. OLED 显示屏
 *   7. WiFi 连接服务器上报数据 + 接收远程命令
 */

#include <Arduino.h>
#include <Wire.h>
#include <ESP8266WiFi.h>

#include "pin_config.h"
#include "system_config.h"
#include "pir_sensor.h"
#include "light_sensor.h"
#include "led_controller.h"
#include "button.h"
#include "dht11_sensor.h"
#include "oled_display.h"
#include "mode_manager.h"
#include "wifi_manager.h"
#include "server_client.h"

const char* WIFI_SSID     = "GanJJ";
const char* WIFI_PASS     = "a1234567890";
const char* SERVER_HOST   = "8.134.155.69";
const int   SERVER_PORT   = 9119;

PirSensor       g_pir;
LightSensor     g_light;
LedController   g_led;
Button          g_button;
Dht11Sensor     g_dht;
OledDisplay     g_oled;
ModeManager     g_modeMgr(g_pir, g_light, g_led);
WifiManager     g_wifi;
ServerClient    g_server;

unsigned long g_lastSendMs = 0;
const unsigned long SEND_INTERVAL_MS = 5000;

unsigned long g_lastPollMs = 0;
const unsigned long POLL_INTERVAL_MS = 2000;   /* 命令轮询间隔 */

void printSensorStatus() {
    DBG_PRINTLN(F("=== Sensor Status ==="));
    DBG_PRINT(F("PIR: "));
    DBG_PRINTLN(g_pir.isHumanDetected() ? F("DETECTED") : F("NONE"));
    DBG_PRINT(F("Light: "));
    DBG_PRINT(g_light.isDark() ? F("DARK") : F("BRIGHT"));
    DBG_PRINT(F(" (analog="));
    DBG_PRINT(g_light.readAnalog());
    DBG_PRINTLN(F(")"));
    if (g_dht.read()) {
        DBG_PRINT(F("DHT11: T="));
        DBG_PRINT(g_dht.temperature());
        DBG_PRINT(F("C H="));
        DBG_PRINT(g_dht.humidity());
        DBG_PRINTLN(F("%"));
    } else {
        DBG_PRINTLN(F("DHT11: READ FAILED"));
    }
    DBG_PRINTLN(F("====================="));
}

void updateOled() {
    g_oled.showMode(g_modeMgr.currentMode() == SystemMode::AUTO ? "AUTO" : "MANUAL");
    g_oled.showLightStatus(g_light.isDark() ? "DARK" : "BRIGHT");
    g_oled.showHumanDetected(g_pir.isHumanDetected());
    RgbColor rgb = g_led.currentColor();
    g_oled.showLedStatus(g_led.isOn(), rgb.r, rgb.g, rgb.b);
    if (g_dht.read()) {
        g_oled.showTemperature(g_dht.temperature(), g_dht.humidity());
    }
    g_oled.refresh();
}

void handleServerCmd(const String& cmd) {
    DBG_PRINTLN(F("┌─── Execute Command ─────────────────────"));
    DBG_PRINT(F("│ Received: \""));
    DBG_PRINT(cmd);
    DBG_PRINTLN(F("\""));

    if (cmd == "ON") {
        // ON/OFF 自动切到手动模式（避免队列里 MANUAL 被 ON 覆盖）
        if (g_modeMgr.currentMode() != SystemMode::MANUAL) {
            g_modeMgr.setMode(SystemMode::MANUAL);
            DBG_PRINTLN(F("│ → Auto switch to MANUAL"));
        }
        g_modeMgr.manualLedOn();
        DBG_PRINTLN(F("│ → LED ON"));
    } else if (cmd == "OFF") {
        if (g_modeMgr.currentMode() != SystemMode::MANUAL) {
            g_modeMgr.setMode(SystemMode::MANUAL);
            DBG_PRINTLN(F("│ → Auto switch to MANUAL"));
        }
        g_modeMgr.manualLedOff();
        DBG_PRINTLN(F("│ → LED OFF"));
    } else if (cmd == "AUTO") {
        g_modeMgr.setMode(SystemMode::AUTO);
        DBG_PRINTLN(F("│ → Mode: AUTO"));
    } else if (cmd == "MANUAL") {
        g_modeMgr.setMode(SystemMode::MANUAL);
        DBG_PRINTLN(F("│ → Mode: MANUAL"));
    } else if (cmd == "COLOR") {
        int r = g_server.lastColorR();
        int g = g_server.lastColorG();
        int b = g_server.lastColorB();
        g_modeMgr.manualSetColor(r, g, b);
        DBG_PRINT(F("│ → Color: RGB("));
        DBG_PRINT(r); DBG_PRINT(F(","));
        DBG_PRINT(g); DBG_PRINT(F(","));
        DBG_PRINT(b); DBG_PRINTLN(F(")"));
    } else {
        DBG_PRINT(F("│ ✗ Unknown command: \""));
        DBG_PRINT(cmd);
        DBG_PRINTLN(F("\""));
    }

    // 输出当前系统状态
    DBG_PRINT(F("│ State: mode="));
    DBG_PRINT(g_modeMgr.currentMode() == SystemMode::AUTO ? "AUTO" : "MANUAL");
    DBG_PRINT(F(", led="));
    DBG_PRINT(g_led.isOn() ? "ON" : "OFF");
    if (g_led.isOn()) {
        RgbColor c = g_led.currentColor();
        DBG_PRINT(F(" RGB("));
        DBG_PRINT(c.r);
        DBG_PRINT(F(","));
        DBG_PRINT(c.g);
        DBG_PRINT(F(","));
        DBG_PRINT(c.b);
        DBG_PRINT(F(")"));
    }
    DBG_PRINTLN();
    DBG_PRINTLN(F("└──────────────────────────────────────────"));

    g_oled.showCommand(cmd.c_str());
}

void sendDataToServer() {
    String json = "{";
    json += "\"mode\":\"";
    json += (g_modeMgr.currentMode() == SystemMode::AUTO) ? "AUTO" : "MANUAL";
    json += "\",";
    json += "\"led\":";
    json += g_led.isOn() ? "true" : "false";
    json += ",";
    json += "\"lightDark\":";
    json += g_light.isDark() ? "true" : "false";
    json += ",";
    json += "\"humanDetected\":";
    json += g_pir.isHumanDetected() ? "true" : "false";
    json += ",";
    json += "\"temperature\":";
    json += String(g_dht.temperature(), 1);
    json += ",";
    json += "\"humidity\":";
    json += String(g_dht.humidity(), 1);
    json += ",";
    json += "\"espIp\":\"";
    json += WiFi.localIP().toString();
    json += "\",";
    json += "\"rssi\":";
    json += WiFi.RSSI();
    json += ",";
    json += "\"uptime\":";
    json += millis() / 1000;
    json += "}";

    g_server.sendData("/api/sensor", json);
}

/* 轮询服务器指令 */
void pollServerCommand() {
    DBG_PRINTLN(F(""));
    DBG_PRINTLN(F(">>> Polling for commands..."));
    String cmd = g_server.pollCommand();
    if (cmd.length() > 0) {
        handleServerCmd(cmd);
        // 确认指令已执行
        int cmdId = g_server.lastCommandId();
        if (cmdId > 0) {
            g_server.ackCommand(cmdId);
        }
    }
    DBG_PRINTLN(F(""));
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(1000);

    DBG_PRINTLN(F("========================================"));
    DBG_PRINTLN(F("  Smart Lighting (NodeMCU)"));
    DBG_PRINTLN(F("========================================"));

    g_pir.begin();
    g_light.begin();
    g_led.begin();
    g_button.begin();
    g_dht.begin();

    delay(200);                     // OLED 上电稳定时间
    g_oled.begin();

    g_modeMgr.begin();

    DBG_PRINTLN(F("Modules OK. Connecting WiFi..."));

    g_wifi.begin();
    if (g_wifi.connect(WIFI_SSID, WIFI_PASS)) {
        DBG_PRINT(F("WiFi OK, IP: "));
        DBG_PRINTLN(g_wifi.localIP());
        g_oled.showIp(g_wifi.localIP().c_str());

        g_server.begin();
        g_server.setHost(SERVER_HOST, SERVER_PORT);

        DBG_PRINTLN(F("Server configured OK!"));
        g_led.blink(3, Colors::GREEN);
    } else {
        DBG_PRINTLN(F("WiFi FAIL"));
        g_led.blink(5, Colors::RED);
    }

    DBG_PRINTLN(F("Running..."));
}

void loop() {
    ButtonEvent btn_event = g_button.scan();
    if (btn_event == ButtonEvent::SHORT_PRESS) {
        g_modeMgr.toggleMode();
        DBG_PRINT(F("[BTN] Mode -> "));
        DBG_PRINTLN(g_modeMgr.currentMode() == SystemMode::AUTO ? F("AUTO") : F("MANUAL"));
        g_led.blink(2, g_modeMgr.currentMode() == SystemMode::AUTO ? Colors::GREEN : Colors::BLUE);
    } else if (btn_event == ButtonEvent::LONG_PRESS) {
        g_modeMgr.setMode(SystemMode::AUTO);
        DBG_PRINTLN(F("[BTN] Long -> AUTO"));
        g_led.blink(5, Colors::GREEN);
    }

    g_modeMgr.update();

    if (millis() - g_lastSendMs >= SEND_INTERVAL_MS) {
        g_lastSendMs = millis();
        printSensorStatus();
        if (g_server.isConnected()) {
            sendDataToServer();
        }
    }

    /* 独立轮询命令（每 2 秒） */
    if (g_server.isConnected() && millis() - g_lastPollMs >= POLL_INTERVAL_MS) {
        g_lastPollMs = millis();
        pollServerCommand();
    }

    updateOled();
}
