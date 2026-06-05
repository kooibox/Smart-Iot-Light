/*
 * @file    led_controller.cpp
 * @brief   RGB LED 灯控制驱动实现 (共阴极, 3路 PWM)
 */

#include "hal/led_controller.h"

void LedController::begin() {
    pinMode(PIN_LED_R, OUTPUT);
    pinMode(PIN_LED_G, OUTPUT);
    pinMode(PIN_LED_B, OUTPUT);
    turnOff();
}

void LedController::setColor(uint8_t r, uint8_t g, uint8_t b) {
    _color = {r, g, b};
    _on = (r > 0 || g > 0 || b > 0);
    analogWrite(PIN_LED_R, r);
    analogWrite(PIN_LED_G, g);
    analogWrite(PIN_LED_B, b);
}

void LedController::setColor(const RgbColor& color) {
    setColor(color.r, color.g, color.b);
}

void LedController::turnOff() {
    _color = {0, 0, 0};
    _on = false;
    analogWrite(PIN_LED_R, 0);
    analogWrite(PIN_LED_G, 0);
    analogWrite(PIN_LED_B, 0);
}

bool LedController::isOn() const {
    return _on;
}

RgbColor LedController::currentColor() const {
    return _color;
}

void LedController::blink(uint8_t times) {
    blink(times, Colors::WHITE);
}

void LedController::blink(uint8_t times, const RgbColor& color) {
    RgbColor saved = _color;
    bool was_on = _on;

    for (uint8_t i = 0; i < times; i++) {
        setColor(color);
        delay(80);
        turnOff();
        delay(80);
    }

    if (was_on) {
        setColor(saved);
    } else {
        turnOff();
    }
}
