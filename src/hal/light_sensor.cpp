/*
 * @file    light_sensor.cpp
 * @brief   光敏电阻模块驱动实现
 */

#include "hal/light_sensor.h"

/* 初始化 -------------------------------------------------------------------*/
void LightSensor::begin() {
    pinMode(PIN_LIGHT_SENSOR_D, INPUT);
}

/* 判断是否黑暗 -------------------------------------------------------------*/
bool LightSensor::isDark() {
    return digitalRead(PIN_LIGHT_SENSOR_D) == HIGH;
}

/* 读取模拟量值 (0~1023) -----------------------------------------------------*/
int LightSensor::readAnalog() {
    return analogRead(PIN_LIGHT_SENSOR_A);
}
