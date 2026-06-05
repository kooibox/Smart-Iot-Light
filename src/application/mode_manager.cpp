/*
 * @file    mode_manager.cpp
 * @brief   系统模式管理器实现
 */

#include "application/mode_manager.h"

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

/* 自动控制逻辑 -------------------------------------------------------------
 *  黑夜 + 有人 → LED 亮
 *  白天 / 无人  → LED 灭
 * ---------------------------------------------------------------------------*/
void ModeManager::_autoControl() {
    bool is_dark = _light.isDark();
    bool human_present = _pir.isHumanDetected();

    if (is_dark && human_present) {
        _led.turnOn();
    } else {
        _led.turnOff();
    }

    /* TODO: 加分项 — PWM 自适应调光
     *   int light_val = analogRead(PIN_LIGHT_SENSOR_A);
     *   uint8_t brightness = map(light_val, 0, 1023, 255, 0);
     *   brightness = constrain(brightness, PWM_MIN, PWM_MAX);
     *   _led.turnOn(brightness);
     */
}

/* 手动开灯 (仅在手动模式下生效) -------------------------------------------*/
void ModeManager::manualLedOn() {
    if (_mode == SystemMode::MANUAL) {
        _manual_led_on = true;
        _led.turnOn();
    }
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
