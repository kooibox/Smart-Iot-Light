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

/* LED 闪烁反馈 (阻塞式，用于按键确认) -------------------------------------*/
void LedController::blink(uint8_t times) {
    bool was_on = _on;
    uint8_t was_brightness = _brightness;

    for (uint8_t i = 0; i < times; i++) {
        analogWrite(PIN_LED, PWM_MAX);
        delay(80);
        analogWrite(PIN_LED, 0);
        delay(80);
    }

    if (was_on) {
        turnOn(was_brightness);
    } else {
        turnOff();
    }
}
