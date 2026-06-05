/**
 * @file pin_config.h
 * @brief Arduino UNO R3 pin definitions for IoT Smart Lighting System
 *
 * Pin mapping (Arduino UNO R3):
 *   D0~D13: Digital I/O
 *   A0~A5:  Analog Input
 *
 * ESP-01 uses SoftwareSerial on D2(RX) and D3(TX).
 * ESP-01 is 3.3V ONLY - do NOT connect to 5V!
 */

#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

#include <Arduino.h>

// ============================================================================
// Sensor Pin Definitions
// ============================================================================

/** HC-SR501 PIR motion sensor digital output pin */
#define PIN_PIR_SENSOR      4

/** Photoresistor module (LM393) digital output pin */
#define PIN_LIGHT_SENSOR_D  5
/** Photoresistor module (LM393) analog output pin (for PWM dimming bonus) */
#define PIN_LIGHT_SENSOR_A  A0

// ============================================================================
// Actuator Pin Definitions
// ============================================================================

/** LED anode (with 220Ω series resistor) */
#define PIN_LED             6

/** Optional: OLED I2C pins (SSD1306) */
#define PIN_OLED_SDA        A4
#define PIN_OLED_SCL        A5

/** Optional: DHT11 data pin */
#define PIN_DHT11           7

/** Optional:独立按键 (with external pull-up or internal pull-up) */
#define PIN_BUTTON          8

/** Optional: Voice recognition module pin */
#define PIN_VOICE           9

// ============================================================================
// ESP-01 WiFi Module (SoftwareSerial)
// ============================================================================

/**
 * ESP-01 uses 3.3V logic level ONLY.
 * TX of ESP-01 -> RX of Arduino (pin 2 via SoftwareSerial)
 * RX of ESP-01 -> TX of Arduino (pin 3 via SoftwareSerial) via voltage divider!
 *
 * Voltage divider (3.3V -> 5V tolerant):
 *   ESP-01 TX --[1kΩ]--+--[2.2kΩ]-- GND
 *                       +-- Arduino RX (D2)
 *
 * Or use a logic level converter module for safety.
 */
#define PIN_ESP01_RX        2   /* Arduino RX (connect to ESP-01 TX) */
#define PIN_ESP01_TX        3   /* Arduino TX (connect to ESP-01 RX via divider) */

// ============================================================================
// Validation (compile-time checks)
// ============================================================================

#if PIN_ESP01_RX == PIN_ESP01_TX
#error "ESP-01 RX and TX pins must be different"
#endif

#if PIN_LED == PIN_PIR_SENSOR || PIN_LED == PIN_LIGHT_SENSOR_D
#error "LED pin conflicts with sensor pin"
#endif

#endif /* PIN_CONFIG_H */
