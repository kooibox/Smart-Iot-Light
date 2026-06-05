/*
 * @file    pir_sensor.h
 * @brief   HC-SR501 人体红外传感器驱动
 */

#ifndef HAL_PIR_SENSOR_H
#define HAL_PIR_SENSOR_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* 人体红外传感器类 ---------------------------------------------------------*/
class PirSensor {
public:
    void begin();
    bool isHumanDetected();         /* 是否检测到人体                           */
    unsigned long lastTriggerTime() const; /* 上次触发时间戳                     */

private:
    bool _last_state = false;        /* 上一次采样值                            */
    unsigned long _last_trigger_ms = 0; /* 上次触发时间(ms)                     */
};

#endif /* HAL_PIR_SENSOR_H */
