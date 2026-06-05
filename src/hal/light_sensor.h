/*
 * @file    light_sensor.h
 * @brief   光敏电阻模块驱动 (LM393 比较器输出)
 */

#ifndef HAL_LIGHT_SENSOR_H
#define HAL_LIGHT_SENSOR_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* 光敏传感器类 -------------------------------------------------------------*/
class LightSensor {
public:
    void begin();
    bool isDark();           /* 是否为黑暗环境(数字量)                          */
    int readAnalog();        /* 读取模拟值(用于PWM调光加分项)                  */
};

#endif /* HAL_LIGHT_SENSOR_H */
