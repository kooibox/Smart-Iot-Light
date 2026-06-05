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
    void turnOn();                       /* 全亮                              */
    void turnOn(uint8_t brightness);     /* 按指定亮度点亮                     */
    void turnOff();                      /* 关闭                               */
    bool isOn() const;                   /* 当前是否点亮                       */
    uint8_t currentBrightness() const;   /* 当前亮度值                         */

private:
    bool _on = false;             /* 开关状态                                  */
    uint8_t _brightness = 0;      /* 当前PWM亮度值(0~255)                      */
};

#endif /* HAL_LED_CONTROLLER_H */
