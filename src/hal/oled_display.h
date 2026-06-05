/*
 * @file    oled_display.h
 * @brief   OLED 显示屏驱动 (SSD1306, I2C) — 加分项
 */

#ifndef HAL_OLED_DISPLAY_H
#define HAL_OLED_DISPLAY_H

#include <Arduino.h>
#include "config/system_config.h"

/* OLED 显示类 --------------------------------------------------------------*/
class OledDisplay {
public:
    void begin();
    void clear();
    void showMode(const char* mode);         /* 显示工作模式                    */
    void showLightStatus(const char* status); /* 显示光线状态                    */
    void showHumanDetected(bool detected);    /* 显示人体检测状态                */
    void showLedStatus(bool on, uint8_t brightness); /* 显示LED状态和亮度       */
    void showTemperature(float temp, float humi);    /* 显示温湿度              */
    void refresh();                           /* 刷新显示                        */

private:
    bool _ready = false;               /* 显示屏就绪标志                        */
    unsigned long _last_refresh_ms = 0;/* 上次刷新时间戳                       */
};

#endif /* HAL_OLED_DISPLAY_H */
