/*
 * @file    dht11_sensor.h
 * @brief   DHT11 温湿度传感器驱动 (加分项)
 */

#ifndef HAL_DHT11_SENSOR_H
#define HAL_DHT11_SENSOR_H

#include <Arduino.h>
#include <DHT.h>
#include "pin_config.h"
#include "system_config.h"

/* DHT11 温湿度传感器类 -----------------------------------------------------*/
class Dht11Sensor {
public:
    Dht11Sensor();
    void begin();
    bool read();                 /* 读取传感器数据，成功返回 true              */
    float temperature() const;   /* 获取温度 (°C)                              */
    float humidity() const;      /* 获取湿度 (%RH)                             */
    bool isValid() const;        /* 数据是否有效                               */

private:
    DHT _dht;                    /* DHT 库对象                                 */
    float _temperature = 0.0f;   /* 温度值                                     */
    float _humidity = 0.0f;      /* 湿度值                                     */
    bool  _valid = false;        /* 数据有效标志                               */
    unsigned long _last_read_ms = 0; /* 上次读取时间戳                         */
};

#endif /* HAL_DHT11_SENSOR_H */
