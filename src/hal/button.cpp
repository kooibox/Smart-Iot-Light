#include "hal/button.h"

void Button::begin() {
    pinMode(PIN_BUTTON, INPUT_PULLUP);
}

bool Button::isPressed() {
    int reading = digitalRead(PIN_BUTTON);
    unsigned long now = millis();

    if (reading != _last_state) {
        _last_debounce_ms = now;
    }

    if ((now - _last_debounce_ms) > DEBOUNCE_DELAY_MS) {
        if (reading == LOW) {
            _last_state = reading;
            return true;
        }
    }

    _last_state = reading;
    return false;
}
