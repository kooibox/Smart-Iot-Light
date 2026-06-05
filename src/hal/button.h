/*
 * @file    button.h
 * @brief   独立按键驱动 — 支持短按/长按检测 (内部上拉，按下为 LOW)
 */

#ifndef HAL_BUTTON_H
#define HAL_BUTTON_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* 按键事件类型 --------------------------------------------------------------*/
enum class ButtonEvent : uint8_t {
    NONE        = 0,
    SHORT_PRESS = 1,    /* 短按 (按下后松开，持续 < 1秒)                       */
    LONG_PRESS  = 2     /* 长按 (持续按住 >= 1秒)                               */
};

/* 按键类 (内部上拉，按下为 LOW) --------------------------------------------*/
class Button {
public:
    void begin();
    ButtonEvent scan();     /* 扫描按键，返回事件类型 (每次事件只触发一次)       */

private:
    int             _last_state = HIGH;
    unsigned long   _last_change_ms = 0;
    unsigned long   _press_start_ms = 0;
    bool            _long_fired = false;
};

#endif /* HAL_BUTTON_H */
