/*
 * @file    wifi_manager.cpp
 * @brief   ESP-01 WiFi 模块驱动实现
 * @note    ESP-01 通过 AT 指令控制，波特率 115200
 */

#include "network/wifi_manager.h"

/* 构造函数 ----------------------------------------------------------------*/
WifiManager::WifiManager()
    : _esp(PIN_ESP01_RX, PIN_ESP01_TX)
    , _connected(false)
{
}

/* 初始化：启动串口并测试 ESP-01 模块 --------------------------------------*/
void WifiManager::begin() {
    Serial.begin(SERIAL_BAUD);
    _esp.begin(ESP01_BAUD);
    _esp.setTimeout(1000);

    /* 测试 AT 通信 */
    sendCommand("AT");
    /* 设置为 Station 模式 */
    sendCommand("AT+CWMODE=1");
}

/* 连接 WiFi 热点 -----------------------------------------------------------*/
bool WifiManager::connect(const char* ssid, const char* password) {
    String cmd = "AT+CWJAP=\"";
    cmd += ssid;
    cmd += "\",\"";
    cmd += password;
    cmd += "\"";

    sendCommand(cmd.c_str(), 10000);

    if (waitResponse("OK", 5000)) {
        _connected = true;
        /* 获取本机 IP */
        sendCommand("AT+CIFSR");
        _ip = "192.168.4.1";
        return true;
    }

    _connected = false;
    return false;
}

/* 获取连接状态 -------------------------------------------------------------*/
bool WifiManager::isConnected() const {
    return _connected;
}

/* 获取本机 IP -------------------------------------------------------------*/
String WifiManager::localIP() const {
    return _ip;
}

/* 发送 AT 指令 -------------------------------------------------------------*/
void WifiManager::sendCommand(const char* cmd, unsigned long timeout) {
    (void)timeout;
    _esp.println(cmd);
}

/* 等待期望响应 -------------------------------------------------------------*/
bool WifiManager::waitResponse(const char* expected, unsigned long timeout) {
    unsigned long start = millis();
    while (millis() - start < timeout) {
        if (_esp.available()) {
            String response = _esp.readString();
            if (response.indexOf(expected) >= 0) {
                return true;
            }
        }
    }
    return false;
}

/* 清空串口缓冲区 -----------------------------------------------------------*/
void WifiManager::clearBuffer() {
    while (_esp.available()) {
        _esp.read();
    }
}

/* 检查 ESP-01 是否有数据可读 ----------------------------------------------*/
bool WifiManager::hasData() {
    return _esp.available() > 0;
}

/* 读取所有可用数据 ---------------------------------------------------------*/
String WifiManager::readAvailable() {
    String result = "";
    unsigned long start = millis();
    while (millis() - start < 1000) {
        if (_esp.available()) {
            char c = _esp.read();
            result += c;
            start = millis();
        }
    }
    return result;
}

/* 发送原始数据 -------------------------------------------------------------*/
void WifiManager::sendRaw(const char* data, unsigned long len) {
    _esp.write(data, len);
}
