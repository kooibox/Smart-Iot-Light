/*
 * @file    system_config.h
 * @brief   系统参数配置 — 定时、阈值、缓冲区等常量定义
 */

#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <Arduino.h>

/* Includes ------------------------------------------------------------------*/

/* 系统工作模式 --------------------------------------------------------------*/
enum class SystemMode : uint8_t {
    AUTO   = 0,  /* 自动模式：传感器驱动灯光控制                               */
    MANUAL = 1   /* 手动模式：网页/按键远程控制                                 */
};

/* 定时参数 (单位：毫秒) -----------------------------------------------------*/
const unsigned long LOOP_INTERVAL_MS    = 50;    /* 主循环周期                  */
const unsigned long SENSOR_INTERVAL_MS  = 200;   /* 传感器采样间隔              */
const unsigned long WEB_INTERVAL_MS     = 200;   /* 网页刷新间隔                */
const unsigned long OLED_INTERVAL_MS    = 500;   /* OLED 刷新间隔               */
const unsigned long DHT_INTERVAL_MS     = 2000;  /* DHT11 读取间隔(≥1s 数据手册)*/
const unsigned long DEBOUNCE_DELAY_MS   = 50;    /* 按键消抖延时                */
const unsigned long LONG_PRESS_THRESHOLD_MS = 1000; /* 长按判定阈值 (1秒)       */
const unsigned long PIR_COOLDOWN_MS     = 3000;  /* PIR 触发冷却时间            */

/* 灯光控制参数 --------------------------------------------------------------*/
const uint8_t PWM_MAX                = 255;   /* PWM 最大值 (8位)               */
const uint8_t PWM_MIN                = 10;    /* PWM 可见光最低值               */
const int     LIGHT_THRESHOLD_DARK   = 512;   /* 光照模拟值暗阈值 (0~1023)     */
const uint8_t AUTO_BRIGHTNESS_FULL  = 255;   /* 自动模式全亮亮度               */

/* WiFi / 网页服务器参数 -----------------------------------------------------*/
const unsigned long SERIAL_BAUD    = 115200;

/* OLED 显示屏参数 (SSD1306 128×64) ------------------------------------------*/
const uint8_t OLED_WIDTH  = 128;   /* 屏幕宽度像素                           */
const uint8_t OLED_HEIGHT = 64;    /* 屏幕高度像素                           */
const uint8_t OLED_ADDR   = 0x3C;  /* I2C 设备地址                           */

/* 调试开关 ------------------------------------------------------------------*/
#define DEBUG_ENABLED  1              /* 1=启用串口调试, 0=关闭                */
#define DEBUG_INTERVAL_MS  1000       /* 调试信息输出间隔 (毫秒)               */

#if DEBUG_ENABLED
    #define DBG_PRINT(...)    Serial.print(__VA_ARGS__)
    #define DBG_PRINTLN(...)  Serial.println(__VA_ARGS__)
    #define DBG_PRINTF(fmt, ...)  do { \
        char _buf[64]; \
        snprintf(_buf, sizeof(_buf), fmt, __VA_ARGS__); \
        Serial.print(_buf); \
    } while(0)
#else
    #define DBG_PRINT(...)
    #define DBG_PRINTLN(...)
    #define DBG_PRINTF(fmt, ...)
#endif

#endif /* SYSTEM_CONFIG_H */
