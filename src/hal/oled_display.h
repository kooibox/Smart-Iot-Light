#ifndef HAL_OLED_DISPLAY_H
#define HAL_OLED_DISPLAY_H

#include <Arduino.h>
#include "config/system_config.h"

class OledDisplay {
public:
    void begin();
    void clear();
    void showMode(const char* mode);
    void showLightStatus(const char* status);
    void showHumanDetected(bool detected);
    void showLedStatus(bool on, uint8_t brightness);
    void showTemperature(float temp, float humi);
    void refresh();

private:
    bool _ready = false;
    unsigned long _last_refresh_ms = 0;
};

#endif
