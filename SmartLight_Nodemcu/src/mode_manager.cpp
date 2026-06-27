/*
 * @file    mode_manager.cpp
 * @brief   系统模式管理器实现
 */

#include "mode_manager.h"

/* 构造函数：注入传感器和 LED 依赖 -----------------------------------------*/
ModeManager::ModeManager(PirSensor& pir, LightSensor& light, LedController& led)
    : _pir(pir)
    , _light(light)
    , _led(led)
    , _mode(SystemMode::AUTO)
    , _manual_led_on(false)
    , _last_update_ms(0)
{
}

/* 初始化 -------------------------------------------------------------------*/
void ModeManager::begin() {
    _mode = SystemMode::AUTO;
    _manual_led_on = false;
    _led.turnOff();
}

/* 设定工作模式 -------------------------------------------------------------*/
void ModeManager::setMode(SystemMode mode) {
    _mode = mode;
    if (mode == SystemMode::AUTO) {
        _manual_led_on = false;
    }
}

/* 获取当前模式 -------------------------------------------------------------*/
SystemMode ModeManager::currentMode() const {
    return _mode;
}

/* 切换 AUTO ↔ MANUAL ------------------------------------------------------*/
void ModeManager::toggleMode() {
    if (_mode == SystemMode::AUTO) {
        setMode(SystemMode::MANUAL);
    } else {
        setMode(SystemMode::AUTO);
    }
}

/* 主更新函数 (按 LOOP_INTERVAL_MS 周期执行) --------------------------------*/
void ModeManager::update() {
    unsigned long now = millis();
    if (now - _last_update_ms < LOOP_INTERVAL_MS) {
        return;
    }
    _last_update_ms = now;

    if (_mode == SystemMode::AUTO) {
        _autoControl();
    }
}

void ModeManager::_autoControl() {
    bool is_dark = _light.isDark();
    bool human_present = _pir.isHumanDetected();

    if (is_dark && human_present) {
        _led.setColor(255, 200, 150);
    } else {
        _led.turnOff();
    }
}

/* 手动开灯 (仅在手动模式下生效) -------------------------------------------*/
void ModeManager::manualLedOn() {
    if (_mode == SystemMode::MANUAL) {
        _manual_led_on = true;
        _led.setColor(255, 200, 150);
    }
}

/* 手动调色 (自动切到手动模式) --------------------------------------------*/
void ModeManager::manualSetColor(uint8_t r, uint8_t g, uint8_t b) {
    setMode(SystemMode::MANUAL);
    _manual_led_on = (r > 0 || g > 0 || b > 0);
    _led.setColor(r, g, b);
}

/* 手动关灯 (仅在手动模式下生效) -------------------------------------------*/
void ModeManager::manualLedOff() {
    if (_mode == SystemMode::MANUAL) {
        _manual_led_on = false;
        _led.turnOff();
    }
}

/* 获取手动模式 LED 状态 ----------------------------------------------------*/
bool ModeManager::isManualLedOn() const {
    return _manual_led_on;
}
