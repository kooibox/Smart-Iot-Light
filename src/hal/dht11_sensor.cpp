/*
 * @file    dht11_sensor.cpp
 * @brief   DHT11 温湿度传感器驱动实现 (骨架代码，接入具体库后完善)
 */

#include "hal/dht11_sensor.h"

/* 初始化 -------------------------------------------------------------------*/
void Dht11Sensor::begin() {
    pinMode(PIN_DHT11, INPUT_PULLUP);
}

/* 读取数据 (按最小间隔 2s 采样) --------------------------------------------*/
bool Dht11Sensor::read() {
    unsigned long now = millis();
    if (now - _last_read_ms < DHT_INTERVAL_MS) {
        return _valid;  /* 未到采样间隔，返回上次结果                         */
    }
    _last_read_ms = now;
    /* TODO: 接入 DHT11 库后在此实现单总线读取协议                            */
    return _valid;
}

/* 获取温度 -----------------------------------------------------------------*/
float Dht11Sensor::temperature() const {
    return _temperature;
}

/* 获取湿度 -----------------------------------------------------------------*/
float Dht11Sensor::humidity() const {
    return _humidity;
}

/* 数据是否有效 -------------------------------------------------------------*/
bool Dht11Sensor::isValid() const {
    return _valid;
}
