/*
 * @file    led_controller.h
 * @brief   RGB LED 灯控制驱动 (共阴极, 3路 PWM)
 */

#ifndef HAL_LED_CONTROLLER_H
#define HAL_LED_CONTROLLER_H

#include <Arduino.h>
#include "pin_config.h"
#include "system_config.h"

/* 预定义颜色 ----------------------------------------------------------------*/
struct RgbColor {
    uint8_t r, g, b;
};

namespace Colors {
    const RgbColor OFF       = {0, 0, 0};
    const RgbColor RED       = {255, 0, 0};
    const RgbColor GREEN     = {0, 255, 0};
    const RgbColor BLUE      = {0, 0, 255};
    const RgbColor YELLOW    = {255, 180, 0};
    const RgbColor CYAN      = {0, 200, 255};
    const RgbColor PURPLE    = {180, 0, 255};
    const RgbColor RGB_WHITE = {255, 255, 255};
}

/* RGB LED 控制类 -----------------------------------------------------------*/
class LedController {
public:
    void begin();
    void setColor(uint8_t r, uint8_t g, uint8_t b);
    void setColor(const RgbColor& color);
    void turnOff();
    void blink(uint8_t times);
    void blink(uint8_t times, const RgbColor& color);

    bool isOn() const;
    RgbColor currentColor() const;

private:
    bool _on = false;
    RgbColor _color = {0, 0, 0};
};

#endif /* HAL_LED_CONTROLLER_H */
