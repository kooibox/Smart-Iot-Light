/*
 * @file    pir_sensor.cpp
 * @brief   HC-SR501 人体红外传感器驱动实现
 */

#include "pir_sensor.h"

/* 初始化 -------------------------------------------------------------------*/
void PirSensor::begin() {
    pinMode(PIN_PIR_SENSOR, INPUT);
}

/* 检测人体：检测到人后保持 PIR_COOLDOWN_MS 内返回 true -------------------*/
bool PirSensor::isHumanDetected() {
    bool current = digitalRead(PIN_PIR_SENSOR) == HIGH;
    unsigned long now = millis();

    // 上升沿触发，记录时间
    if (current && !_last_state) {
        _last_trigger_ms = now;
    }

    _last_state = current;

    // 触发后的冷却期内保持有效
    if (now - _last_trigger_ms < PIR_COOLDOWN_MS) {
        return true;
    }

    return false;
}

/* 获取上次触发时间戳 -------------------------------------------------------*/
unsigned long PirSensor::lastTriggerTime() const {
    return _last_trigger_ms;
}
