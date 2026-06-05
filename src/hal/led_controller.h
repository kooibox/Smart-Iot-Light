/*
 * @file    led_controller.h
 * @brief   LED 灯控制驱动 (含 PWM 调光)
 */

#ifndef HAL_LED_CONTROLLER_H
#define HAL_LED_CONTROLLER_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* LED 控制类 ---------------------------------------------------------------*/
class LedController {
public:
    void begin();
    void turnOn();
    void turnOn(uint8_t brightness);
    void turnOff();
    bool isOn() const;
    uint8_t currentBrightness() const;
    void blink(uint8_t times);

private:
    bool _on = false;
    uint8_t _brightness = 0;
};

#endif /* HAL_LED_CONTROLLER_H */
