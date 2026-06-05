#ifndef HAL_BUTTON_H
#define HAL_BUTTON_H

#include <Arduino.h>
#include "config/pin_config.h"
#include "config/system_config.h"

class Button {
public:
    void begin();
    bool isPressed();

private:
    int _last_state = HIGH;
    unsigned long _last_debounce_ms = 0;
};

#endif /* HAL_BUTTON_H */
