/*
 * @file    button.h
 * @brief   独立按键驱动 (带软件消抖)
 */

#ifndef HAL_BUTTON_H
#define HAL_BUTTON_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* 按键类 (内部上拉，按下为 LOW) --------------------------------------------*/
class Button {
public:
    void begin();
    bool isPressed();   /* 检测到按下返回 true (消抖后)                        */

private:
    int _last_state = HIGH;          /* 上一次引脚电平                         */
    unsigned long _last_debounce_ms = 0; /* 上次电平变化时间戳                 */
};

#endif /* HAL_BUTTON_H */
