/*
 * @file    led_controller.cpp
 * @brief   LED 灯控制驱动实现
 */

#include "hal/led_controller.h"

/* 初始化 -------------------------------------------------------------------*/
void LedController::begin() {
    pinMode(PIN_LED, OUTPUT);
    turnOff();
}

/* 全亮 ---------------------------------------------------------------------*/
void LedController::turnOn() {
    turnOn(AUTO_BRIGHTNESS_FULL);
}

/* 按指定亮度点亮 -----------------------------------------------------------*/
void LedController::turnOn(uint8_t brightness) {
    _brightness = brightness;
    _on = true;
    analogWrite(PIN_LED, _brightness);
}

/* 关闭 ---------------------------------------------------------------------*/
void LedController::turnOff() {
    _brightness = 0;
    _on = false;
    analogWrite(PIN_LED, 0);
}

/* 获取开关状态 -------------------------------------------------------------*/
bool LedController::isOn() const {
    return _on;
}

/* 获取当前亮度 -------------------------------------------------------------*/
uint8_t LedController::currentBrightness() const {
    return _brightness;
}
