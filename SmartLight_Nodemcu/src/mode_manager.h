/*
 * @file    mode_manager.h
 * @brief   系统模式管理器 — 自动/手动模式切换与控制逻辑
 */

#ifndef APP_MODE_MANAGER_H
#define APP_MODE_MANAGER_H

#include <Arduino.h>
#include "system_config.h"
#include "pir_sensor.h"
#include "light_sensor.h"
#include "led_controller.h"

/* 模式管理器类 -------------------------------------------------------------*/
class ModeManager {
public:
    ModeManager(PirSensor& pir, LightSensor& light, LedController& led);

    void begin();
    void setMode(SystemMode mode);   /* 设定工作模式                          */
    SystemMode currentMode() const;  /* 获取当前模式                          */
    void toggleMode();               /* 切换 AUTO ↔ MANUAL                   */
    void update();                   /* 自动模式下的控制逻辑                  */

    void manualLedOn();              /* 手动开灯                              */
    void manualLedOff();             /* 手动关灯                              */
    void manualSetColor(uint8_t r, uint8_t g, uint8_t b);  /* 手动调色       */
    bool isManualLedOn() const;      /* 手动模式下灯是否亮                    */

    PirSensor& pirSensor() { return _pir; }
    LightSensor& lightSensor() { return _light; }
    LedController& ledController() { return _led; }

private:
    void _autoControl();  /* 自动控制：黑夜+有人→开灯，否则关灯              */

    PirSensor&      _pir;           /* 人体红外传感器引用                      */
    LightSensor&    _light;         /* 光敏传感器引用                          */
    LedController&  _led;           /* LED 控制器引用                          */
    SystemMode      _mode;          /* 当前工作模式                            */
    bool            _manual_led_on; /* 手动模式下的 LED 状态                   */
    unsigned long   _last_update_ms;/* 上次更新时间戳                          */
};

#endif /* APP_MODE_MANAGER_H */
