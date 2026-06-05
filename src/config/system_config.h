/**
 * @file system_config.h
 * @brief System parameters and tuning constants
 */

#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <Arduino.h>

// ============================================================================
// Operating Modes
// ============================================================================

/** System operating modes */
enum class SystemMode : uint8_t {
    AUTO   = 0,  /**< Automatic: sensor-driven light control */
    MANUAL = 1   /**< Manual: web/button remote control */
};

// ============================================================================
// Timing Constants (milliseconds)
// ============================================================================

/** Main loop interval */
const unsigned long LOOP_INTERVAL_MS    = 50;

/** Sensor sampling interval */
const unsigned long SENSOR_INTERVAL_MS  = 200;

/** Web server refresh interval */
const unsigned long WEB_INTERVAL_MS     = 200;

/** OLED display refresh interval */
const unsigned long OLED_INTERVAL_MS    = 500;

/** DHT11 read interval (minimum 1000ms per datasheet) */
const unsigned long DHT_INTERVAL_MS     = 2000;

/** Button debounce delay */
const unsigned long DEBOUNCE_DELAY_MS   = 50;

/** PIR sensor cooldown after trigger */
const unsigned long PIR_COOLDOWN_MS     = 3000;

// ============================================================================
// Light Control Parameters
// ============================================================================

/** PWM maximum value (8-bit) */
const uint8_t PWM_MAX = 255;

/** PWM minimum value for visible light */
const uint8_t PWM_MIN = 10;

/** Analog reading threshold for darkness detection (0-1023) */
const int LIGHT_THRESHOLD_DARK = 512;

/** PWM brightness for full-on in auto mode */
const uint8_t AUTO_BRIGHTNESS_FULL = 255;

// ============================================================================
// WiFi / Web Server
// ============================================================================

/** WiFi SSID length limit */
const uint8_t WIFI_SSID_MAX_LEN = 32;

/** WiFi password length limit */
const uint8_t WIFI_PASS_MAX_LEN = 64;

/** HTTP buffer size */
const uint16_t HTTP_BUF_SIZE = 512;

/** Serial baud rate for debugging */
const unsigned long SERIAL_BAUD = 115200;

/** ESP-01 AT command baud rate */
const unsigned long ESP01_BAUD = 115200;

// ============================================================================
// OLED Display (SSD1306 128x64)
// ============================================================================

const uint8_t OLED_WIDTH  = 128;
const uint8_t OLED_HEIGHT = 64;
const uint8_t OLED_ADDR   = 0x3C;

#endif /* SYSTEM_CONFIG_H */
