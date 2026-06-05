#include "hal/dht11_sensor.h"

void Dht11Sensor::begin() {
    pinMode(PIN_DHT11, INPUT_PULLUP);
}

bool Dht11Sensor::read() {
    unsigned long now = millis();
    if (now - _last_read_ms < DHT_INTERVAL_MS) {
        return _valid;
    }
    _last_read_ms = now;
    return _valid;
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
