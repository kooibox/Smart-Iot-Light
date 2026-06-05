/*
 * @file    oled_display.cpp
 * @brief   OLED 显示屏驱动实现 (SSD1306 128×64, I2C)
 */

#include "hal/oled_display.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config/pin_config.h"

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

static char line_mode[16]    = "MODE:N/A";
static char line_light[16]   = "LIGHT:N/A";
static char line_human[16]   = "HUMAN:N/A";
static char line_led[16]     = "LED:N/A";
static char line_temp[16]    = "TEMP:--C";
static char line_humi[16]    = "HUMI:--%";

void OledDisplay::begin() {
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        _ready = false;
        return;
    }
    _ready = true;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.display();
}

void OledDisplay::clear() {
    if (!_ready) return;
    display.clearDisplay();
}

void OledDisplay::showMode(const char* mode) {
    snprintf(line_mode, sizeof(line_mode), "MODE:%s", mode);
}

void OledDisplay::showLightStatus(const char* status) {
    snprintf(line_light, sizeof(line_light), "LIGHT:%s", status);
}

void OledDisplay::showHumanDetected(bool detected) {
    snprintf(line_human, sizeof(line_human), "HUMAN:%s", detected ? "YES" : "NO");
}

void OledDisplay::showLedStatus(bool on, uint8_t r, uint8_t g, uint8_t b) {
    if (on) {
        snprintf(line_led, sizeof(line_led), "LED:ON %d,%d,%d", r, g, b);
    } else {
        snprintf(line_led, sizeof(line_led), "LED:OFF");
    }
}

void OledDisplay::showTemperature(float temp, float humi) {
    snprintf(line_temp, sizeof(line_temp), "TEMP:%dC", (int)temp);
    snprintf(line_humi, sizeof(line_humi), "HUMI:%d%%", (int)humi);
}

void OledDisplay::refresh() {
    if (!_ready) return;

    unsigned long now = millis();
    if (now - _last_refresh_ms < OLED_INTERVAL_MS) return;
    _last_refresh_ms = now;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println(line_mode);

    display.setCursor(0, 12);
    display.println(line_light);

    display.setCursor(0, 24);
    display.println(line_human);

    display.setCursor(0, 36);
    display.println(line_led);

    display.setCursor(0, 48);
    display.println(line_temp);

    display.setCursor(64, 48);
    display.println(line_humi);

    display.display();
}
