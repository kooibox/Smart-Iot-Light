/*
 * @file    button.cpp
 * @brief   独立按键驱动实现 — 内部上拉 + 软件消抖 + 长/短按检测
 */

#include "button.h"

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
        // 刚按下
        if (_press_start_ms == 0) {
            _press_start_ms = now;
            _long_fired = false;
        }

        // 长按判定
        if (!_long_fired && (now - _press_start_ms) >= LONG_PRESS_THRESHOLD_MS) {
            _long_fired = true;
            return ButtonEvent::LONG_PRESS;
        }
    } else {
        // 松开时判定短按（按住时间 < 长按阈值且未触发过长按）
        if (_press_start_ms > 0 && !_long_fired) {
            _press_start_ms = 0;
            return ButtonEvent::SHORT_PRESS;
        }
        _press_start_ms = 0;
    }

    return ButtonEvent::NONE;
}
