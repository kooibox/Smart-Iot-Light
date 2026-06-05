/*
 * @file    button.cpp
 * @brief   独立按键驱动实现 — 内部上拉 + 软件消抖 + 长按检测
 */

#include "hal/button.h"

void Button::begin() {
    pinMode(PIN_BUTTON, INPUT_PULLUP);
}

ButtonEvent Button::scan() {
    int reading = digitalRead(PIN_BUTTON);
    unsigned long now = millis();

    if (reading != _last_state) {
        _last_change_ms = now;
    }

    if ((now - _last_change_ms) < DEBOUNCE_DELAY_MS) {
        _last_state = reading;
        return ButtonEvent::NONE;
    }

    _last_state = reading;

    if (reading == LOW) {
        if (_press_start_ms == 0) {
            _press_start_ms = now;
            _long_fired = false;
        }

        if (!_long_fired && (now - _press_start_ms) >= LONG_PRESS_THRESHOLD_MS) {
            _long_fired = true;
            return ButtonEvent::LONG_PRESS;
        }
    } else {
        _press_start_ms = 0;
    }

    return ButtonEvent::NONE;
}
