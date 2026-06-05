/*
 * @file    pin_config.h
 * @brief   引脚定义 — Arduino UNO R3 物联网智能照明系统
 *
 * 引脚分配说明：
 *   D0~D13：数字 I/O
 *   A0~A5 ：模拟输入
 *
 * ESP-01 使用 SoftwareSerial 连接 D2(RX) 和 D3(TX)。
 * 注意：ESP-01 仅支持 3.3V 供电，严禁接 5V！
 */

#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

#include <Arduino.h>

/* Includes ------------------------------------------------------------------*/

/* Sensor 引脚定义 -----------------------------------------------------------*/
#define PIN_PIR_SENSOR      4   /* HC-SR501 人体红外传感器 数字输出           */
#define PIN_LIGHT_SENSOR_D  5   /* 光敏模块(LM393) 数字输出                   */
#define PIN_LIGHT_SENSOR_A  A0  /* 光敏模块 模拟输出(用于PWM调光加分项)       */

/* Actuator 引脚定义 ---------------------------------------------------------*/
#define PIN_LED_R           9   /* RGB LED 红色通道 (PWM)                      */
#define PIN_LED_G           10  /* RGB LED 绿色通道 (PWM)                      */
#define PIN_LED_B           11  /* RGB LED 蓝色通道 (PWM)                      */
#define PIN_OLED_SDA        A4  /* OLED SSD1306 I2C 数据线 (加分项)           */
#define PIN_OLED_SCL        A5  /* OLED SSD1306 I2C 时钟线 (加分项)           */
#define PIN_DHT11           7   /* DHT11 温湿度传感器数据线 (加分项)           */
#define PIN_BUTTON          8   /* 独立按键输入 (内部上拉) (加分项)            */
#define PIN_VOICE           9   /* 语音识别模块 (加分项)                       */

/* ESP-01 WiFi 模块 (SoftwareSerial) -----------------------------------------
 *
 * 接线注意事项：
 *   ESP-01 TX → Arduino D2 (RX) 直连 (3.3V 电平 Arduino 可识别)
 *   ESP-01 RX → Arduino D3 (TX) 需通过分压电路 (3.3V → 5V 电平转换)
 *
 * 推荐分压电路：
 *   ESP-01 TX --[1kΩ]--+--[2.2kΩ]-- GND
 *                       +-- Arduino D2 (RX)
 *
 * 也可直接使用逻辑电平转换模块，更安全可靠。
 * ---------------------------------------------------------------------------*/
#define PIN_ESP01_RX        2   /* Arduino D2 (RX) ← ESP-01 TX               */
#define PIN_ESP01_TX        3   /* Arduino D3 (TX) → ESP-01 RX (经分压)      */

/* 编译时校验 ----------------------------------------------------------------*/
#if PIN_ESP01_RX == PIN_ESP01_TX
#error "ESP-01 的 RX 和 TX 引脚不能相同"
#endif

#if PIN_LED_R == PIN_PIR_SENSOR || PIN_LED_G == PIN_LIGHT_SENSOR_D
#error "RGB LED 引脚与传感器引脚冲突"
#endif

#endif /* PIN_CONFIG_H */
