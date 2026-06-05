/*
 * @file    button.cpp
 * @brief   独立按键驱动实现 (内部上拉 + 软件消抖)
 */

#include "hal/button.h"

/* 初始化 (启用内部上拉) -----------------------------------------------------*/
void Button::begin() {
    pinMode(PIN_BUTTON, INPUT_PULLUP);
}

/* 检测按键按下 (消抖后返回 true) -------------------------------------------*/
bool Button::isPressed() {
    int reading = digitalRead(PIN_BUTTON);
    unsigned long now = millis();

    /* 检测到电平变化，记录时间                                                */
    if (reading != _last_state) {
        _last_debounce_ms = now;
    }

    /* 电平稳定超过消抖时间，且为按下状态(LOW)                                */
    if ((now - _last_debounce_ms) > DEBOUNCE_DELAY_MS) {
        if (reading == LOW) {
            _last_state = reading;
            return true;
        }
    }

    _last_state = reading;
    return false;
}
