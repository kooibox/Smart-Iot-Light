#include "application/mode_manager.h"

ModeManager::ModeManager(PirSensor& pir, LightSensor& light, LedController& led)
    : _pir(pir)
    , _light(light)
    , _led(led)
    , _mode(SystemMode::AUTO)
    , _manual_led_on(false)
    , _last_update_ms(0)
{
}

void ModeManager::begin() {
    _mode = SystemMode::AUTO;
    _manual_led_on = false;
    _led.turnOff();
}

void ModeManager::setMode(SystemMode mode) {
    _mode = mode;
    if (mode == SystemMode::AUTO) {
        _manual_led_on = false;
    }
}

SystemMode ModeManager::currentMode() const {
    return _mode;
}

void ModeManager::toggleMode() {
    if (_mode == SystemMode::AUTO) {
        setMode(SystemMode::MANUAL);
    } else {
        setMode(SystemMode::AUTO);
    }
}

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
        _led.turnOn();
    } else {
        _led.turnOff();
    }
}

void ModeManager::manualLedOn() {
    if (_mode == SystemMode::MANUAL) {
        _manual_led_on = true;
        _led.turnOn();
    }
}

void ModeManager::manualLedOff() {
    if (_mode == SystemMode::MANUAL) {
        _manual_led_on = false;
        _led.turnOff();
    }
}

bool ModeManager::isManualLedOn() const {
    return _manual_led_on;
}
