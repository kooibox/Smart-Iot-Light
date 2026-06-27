#ifndef HAL_OLED_DISPLAY_H
#define HAL_OLED_DISPLAY_H

#include <Arduino.h>
#include "system_config.h"

class OledDisplay {
public:
    void begin();
    void clear();
    void showMode(const char* mode);
    void showLightStatus(const char* status);
    void showHumanDetected(bool detected);
    void showLedStatus(bool on, uint8_t r, uint8_t g, uint8_t b);
    void showTemperature(float temp, float humi);
    void showIp(const char* ip);
    void showCommand(const char* cmd);
    void refresh();

private:
    bool _ready = false;
    unsigned long _last_refresh_ms = 0;
    unsigned long _cmd_expire_ms = 0;

    char _line_mode[12]  = "M:---";
    char _line_light[12] = "L:---";
    char _line_human[12] = "P:---";
    char _line_led[14]   = "LED:OFF";
    char _line_temp[12]  = "T:--.-C";
    char _line_humi[12]  = "H:--.-%";
    char _line_ip[16]    = "";
    char _line_cmd[24]   = "";
};

#endif