#ifndef HAL_PIR_SENSOR_H
#define HAL_PIR_SENSOR_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class PirSensor {
public:
    void begin();
    bool isHumanDetected();
    unsigned long lastTriggerTime() const;

private:
    bool _last_state = false;
    unsigned long _last_trigger_ms = 0;
};

#endif /* HAL_PIR_SENSOR_H */
