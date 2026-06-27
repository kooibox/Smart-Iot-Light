/*
 * @file    dht11_sensor.cpp
 * @brief   DHT11 温湿度传感器驱动实现
 */

#include "dht11_sensor.h"

Dht11Sensor::Dht11Sensor() : _dht(PIN_DHT11, DHT11) {
}

void Dht11Sensor::begin() {
    _dht.begin();
}

bool Dht11Sensor::read() {
    unsigned long now = millis();
    if (now - _last_read_ms < DHT_INTERVAL_MS) {
        return _valid;
    }
    _last_read_ms = now;

    float h = _dht.readHumidity();
    float t = _dht.readTemperature();

    if (isnan(h) || isnan(t)) {
        _valid = false;
        return false;
    }

    _humidity = h;
    _temperature = t;
    _valid = true;
    return true;
}

float Dht11Sensor::temperature() const {
    return _temperature;
}

float Dht11Sensor::humidity() const {
    return _humidity;
}

bool Dht11Sensor::isValid() const {
    return _valid;
}
