#include "hal/led_controller.h"

void LedController::begin() {
    pinMode(PIN_LED, OUTPUT);
    turnOff();
}

void LedController::turnOn() {
    turnOn(AUTO_BRIGHTNESS_FULL);
}

void LedController::turnOn(uint8_t brightness) {
    _brightness = brightness;
    _on = true;
    analogWrite(PIN_LED, _brightness);
}

void LedController::turnOff() {
    _brightness = 0;
    _on = false;
    analogWrite(PIN_LED, 0);
}

bool LedController::isOn() const {
    return _on;
}

uint8_t LedController::currentBrightness() const {
    return _brightness;
}
