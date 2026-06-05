#ifndef HAL_DHT11_SENSOR_H
#define HAL_DHT11_SENSOR_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class Dht11Sensor {
public:
    void begin();
    bool read();
    float temperature() const;
    float humidity() const;
    bool isValid() const;

private:
    float _temperature = 0.0f;
    float _humidity = 0.0f;
    bool _valid = false;
    unsigned long _last_read_ms = 0;
};

#endif
