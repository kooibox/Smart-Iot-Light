#ifndef APP_MODE_MANAGER_H
#define APP_MODE_MANAGER_H

#include <Arduino.h>
#include "config/system_config.h"
#include "hal/pir_sensor.h"
#include "hal/light_sensor.h"
#include "hal/led_controller.h"

class ModeManager {
public:
    ModeManager(PirSensor& pir, LightSensor& light, LedController& led);

    void begin();
    void setMode(SystemMode mode);
    SystemMode currentMode() const;
    void toggleMode();
    void update();

    void manualLedOn();
    void manualLedOff();
    bool isManualLedOn() const;

private:
    void _autoControl();

    PirSensor&      _pir;
    LightSensor&    _light;
    LedController&  _led;
    SystemMode      _mode;
    bool            _manual_led_on;
    unsigned long   _last_update_ms;
};

#endif
