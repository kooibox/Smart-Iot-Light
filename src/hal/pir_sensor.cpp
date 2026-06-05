#include "hal/pir_sensor.h"

void PirSensor::begin() {
    pinMode(PIN_PIR_SENSOR, INPUT);
}

bool PirSensor::isHumanDetected() {
    bool current = digitalRead(PIN_PIR_SENSOR) == HIGH;
    unsigned long now = millis();

    if (current && !_last_state) {
        _last_trigger_ms = now;
    }

    if (current && (now - _last_trigger_ms < PIR_COOLDOWN_MS)) {
        _last_state = current;
        return true;
    }

    _last_state = current;
    return current;
}

unsigned long PirSensor::lastTriggerTime() const {
    return _last_trigger_ms;
}
