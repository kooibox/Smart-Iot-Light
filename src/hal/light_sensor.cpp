#include "hal/light_sensor.h"

void LightSensor::begin() {
    pinMode(PIN_LIGHT_SENSOR_D, INPUT);
}

bool LightSensor::isDark() {
    _last_digital = digitalRead(PIN_LIGHT_SENSOR_D) == HIGH;
    return _last_digital;
}

int LightSensor::readAnalog() {
    return analogRead(PIN_LIGHT_SENSOR_A);
}
