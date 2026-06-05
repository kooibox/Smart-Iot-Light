/*
 * @file    oled_display.cpp
 * @brief   OLED 显示屏驱动实现 (骨架代码，接入 Adafruit SSD1306 库后完善)
 */

#include "hal/oled_display.h"

/* 初始化 -------------------------------------------------------------------*/
void OledDisplay::begin() {
    /* TODO: 初始化 SSD1306，调用 Adafruit_SSD1306 库                          */
    _ready = false;
}

/* 清屏 ---------------------------------------------------------------------*/
void OledDisplay::clear() {
    /* TODO: display.clearDisplay()                                            */
}

/* 显示工作模式 (AUTO / MANUAL) ---------------------------------------------*/
void OledDisplay::showMode(const char* mode) {
    (void)mode;
    /* TODO: setCursor + print                                                */
}

/* 显示光线状态 (DARK / BRIGHT) ---------------------------------------------*/
void OledDisplay::showLightStatus(const char* status) {
    (void)status;
}

/* 显示人体检测 -------------------------------------------------------------*/
void OledDisplay::showHumanDetected(bool detected) {
    (void)detected;
}

/* 显示 LED 状态和亮度 ------------------------------------------------------*/
void OledDisplay::showLedStatus(bool on, uint8_t brightness) {
    (void)on;
    (void)brightness;
}

/* 显示温湿度 ---------------------------------------------------------------*/
void OledDisplay::showTemperature(float temp, float humi) {
    (void)temp;
    (void)humi;
}

/* 刷新显示 (按 OLED_INTERVAL_MS 间隔刷新) ----------------------------------*/
void OledDisplay::refresh() {
    unsigned long now = millis();
    if (now - _last_refresh_ms < OLED_INTERVAL_MS) {
        return;
    }
    _last_refresh_ms = now;
    /* TODO: display.display()                                                */
}
