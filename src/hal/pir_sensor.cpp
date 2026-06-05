/*
 * @file    pir_sensor.cpp
 * @brief   HC-SR501 人体红外传感器驱动实现
 */

#include "hal/pir_sensor.h"

/* 初始化 -------------------------------------------------------------------*/
void PirSensor::begin() {
    pinMode(PIN_PIR_SENSOR, INPUT);
}

/* 检测人体 -----------------------------------------------------------------*/
bool PirSensor::isHumanDetected() {
    bool current = digitalRead(PIN_PIR_SENSOR) == HIGH;
    unsigned long now = millis();

    /* 记录上升沿触发时刻                                                      */
    if (current && !_last_state) {
        _last_trigger_ms = now;
    }

    /* 触发后保持冷却时间内为有效状态                                          */
    if (current && (now - _last_trigger_ms < PIR_COOLDOWN_MS)) {
        _last_state = current;
        return true;
    }

    _last_state = current;
    return current;
}

/* 获取上次触发时间戳 -------------------------------------------------------*/
unsigned long PirSensor::lastTriggerTime() const {
    return _last_trigger_ms;
}
