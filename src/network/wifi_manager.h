/*
 * @file    wifi_manager.h
 * @brief   ESP-01 WiFi 模块驱动 (SoftwareSerial + AT 指令)
 */

#ifndef NET_WIFI_MANAGER_H
#define NET_WIFI_MANAGER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "config/pin_config.h"
#include "config/system_config.h"

/* WiFi 管理类 --------------------------------------------------------------*/
class WifiManager {
public:
    WifiManager();
    void begin();
    bool connect(const char* ssid, const char* password); /* 连接 WiFi        */
    bool isConnected() const;          /* 是否已连接                          */
    String localIP() const;            /* 获取本机 IP                        */
    bool hasData();                    /* ESP-01 有数据可读                   */
    String readAvailable();            /* 读取所有可用数据                     */
    void sendCommand(const char* cmd, unsigned long timeout = 3000);
    void sendRaw(const char* data, unsigned long len);
    bool waitResponse(const char* expected, unsigned long timeout = 3000);
    void clearBuffer();

private:
    SoftwareSerial _esp;   /* SoftwareSerial 对象 (D2=RX, D3=TX)             */
    bool _connected;        /* 连接状态                                      */
    String _ip;             /* 本机 IP 地址                                 */
};

#endif /* NET_WIFI_MANAGER_H */
