#ifndef HAL_LIGHT_SENSOR_H
#define HAL_LIGHT_SENSOR_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class LightSensor {
public:
    void begin();
    bool isDark();
    int readAnalog();

private:
    bool _last_digital = false;
};

#endif /* HAL_LIGHT_SENSOR_H */
