#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

#include <Arduino.h>

/* NodeMCU 引脚分配 — 每个引脚一个用途，无冲突 */
/* D0(GPIO16) D1(GPIO5) D2(GPIO4) D3(GPIO0) D4(GPIO2) D5(GPIO14) D6(GPIO12) D7(GPIO13) D8(GPIO15) A0 */

/* 传感器 */
#define PIN_PIR_SENSOR      14  /* D5  — HC-SR501 人体红外 */
#define PIN_LIGHT_SENSOR_D  16  /* D0  — 光敏模块(LM393) 数字输出 (原 D4 与 DHT11 冲突) */
#define PIN_LIGHT_SENSOR_A  A0  /* A0  — 光敏模块 模拟输出 */

/* 执行器 */
#define PIN_LED_R           15  /* D8  — RGB LED 红色 (PWM) */
#define PIN_LED_G           13  /* D7  — RGB LED 绿色 (PWM) */
#define PIN_LED_B           12  /* D6  — RGB LED 蓝色 (PWM) */

/* OLED I2C */
#define PIN_OLED_SDA        4   /* D2  — OLED SDA */
#define PIN_OLED_SCL        5   /* D1  — OLED SCL */

/* DHT11 */
#define PIN_DHT11           2   /* D4  — DHT11 温湿度传感器 */

/* 按键 (GPIO0 有内部上拉，D3 正常启动需 HIGH — 按键拉 LOW 不影响启动) */
#define PIN_BUTTON          0   /* D3  — 按键 (内部上拉) */

#endif /* PIN_CONFIG_H */
