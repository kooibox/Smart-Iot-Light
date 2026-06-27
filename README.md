# 智能物联网照明系统

基于 ESP8266 的智能照明系统，支持传感器数据采集、远程控制和自动模式。

## 项目简介

本项目是一个物联网智能家居照明系统，通过 ESP8266 WiFi 模块连接云服务器，实现：

- 传感器数据实时上报（温湿度、光照、人体感应）
- 远程网页控制（开灯/关灯/模式切换）
- 本地自动控制（光照+人体感应联动）
- OLED 显示屏本地状态显示

## 硬件清单

| 模块 | 型号 | 用途 |
|------|------|------|
| 主控板 | NodeMCU (ESP8266) | WiFi 连接 + 传感器控制 |
| 人体感应 | HC-SR501 | 检测人体靠近 |
| 光敏模块 | LM393 | 检测环境光照 |
| 温湿度 | DHT11 | 采集温度和湿度 |
| RGB LED | 共阳极 (VRBG) | 灯光控制 |
| OLED 显示屏 | SSD1306 128×64 I2C | 本地状态显示 |
| 按键 | 独立按键 | 模式切换 |

## 引脚接线（NodeMCU）

```
传感器：
  HC-SR501(人体感应)  → D5 (GPIO14)
  LM393(光敏数字)     → D0 (GPIO16)
  LM393(光敏模拟)     → A0
  DHT11(温湿度)       → D4 (GPIO2)

执行器：
  RGB LED 红色         → D8 (GPIO15) PWM
  RGB LED 绿色         → D7 (GPIO13) PWM
  RGB LED 蓝色         → D6 (GPIO12) PWM

显示：
  OLED SDA             → D2 (GPIO4)
  OLED SCL             → D1 (GPIO5)

控制：
  按键                 → D3 (GPIO0) 内部上拉
```

## 功能说明

### 工作模式

| 模式 | 说明 |
|------|------|
| **AUTO** | 自动模式：根据光照和人体感应自动控制灯光 |
| **MANUAL** | 手动模式：通过网页或按键远程控制 |

### 自动模式逻辑

```
如果 (黑夜 AND 检测到人体)
    开灯
否则
    关灯
```

### 按键操作

- **短按**（< 1秒）：切换 AUTO / MANUAL 模式
- **长按**（≥ 1秒）：强制切回 AUTO 模式

### 远程命令

服务器可下发以下命令：

| 命令 | 说明 |
|------|------|
| `ON` | 开灯 |
| `OFF` | 关灯 |
| `AUTO` | 切换到自动模式 |
| `MANUAL` | 切换到手动模式 |
| `COLOR` | 设置 RGB 颜色 |

## 项目结构

```
Adruino/
├── SmartLight_Nodemcu/          # NodeMCU 版本（主项目）
│   ├── platformio.ini           # PlatformIO 配置
│   └── src/
│       ├── main.cpp             # 主程序
│       ├── pin_config.h         # 引脚定义
│       ├── system_config.h      # 系统配置
│       ├── pir_sensor.*         # 人体感应驱动
│       ├── light_sensor.*       # 光敏传感器驱动
│       ├── led_controller.*     # RGB LED 控制
│       ├── dht11_sensor.*       # DHT11 温湿度驱动
│       ├── oled_display.*       # OLED 显示驱动
│       ├── button.*             # 按键控制
│       ├── mode_manager.*       # 模式管理
│       ├── wifi_manager.*       # WiFi 连接管理
│       └── server_client.*      # 服务器通信
├── ArduinoIDE_SmartLight/       # Arduino IDE 版本（ESP-01 方案）
├── firmware/                    # ESP8266 AT 固件
└── web-control/                 # 网页控制端
```

## 开发环境

### 所需工具

- [PlatformIO](https://platformio.org/)（推荐）
- 或 [Arduino IDE](https://www.arduino.cc/en/software)

### 所需库

| 库名 | 版本 | 用途 |
|------|------|------|
| DHT sensor library | 1.4.7 | DHT11 传感器 |
| Adafruit Unified Sensor | 1.1.15 | 传感器统一接口 |
| SSD1306Ascii | 1.3.5 | OLED 显示驱动 |

### 编译烧录

```bash
# 进入项目目录
cd SmartLight_Nodemcu

# 编译
pio run

# 烧录
pio run --target upload

# 串口监控
pio device monitor
```

## 服务器配置

### 服务器地址

```cpp
const char* SERVER_HOST = "8.134.155.69";  // 服务器 IP
const int   SERVER_PORT = 9119;             // 服务器端口
```

### API 接口

| 接口 | 方法 | 说明 |
|------|------|------|
| `/api/sensor` | POST | 上报传感器数据 |
| `/api/command` | GET | 轮询待执行命令 |
| `/api/command/ack` | POST | 确认命令已执行 |

### 数据上报格式

```json
{
  "mode": "AUTO",
  "led": false,
  "lightDark": false,
  "humanDetected": true,
  "temperature": 26.5,
  "humidity": 55.0,
  "espIp": "192.168.1.100",
  "rssi": -45,
  "uptime": 120
}
```

### 命令响应格式

```json
{
  "success": true,
  "data": {
    "id": 1,
    "command": "ON",
    "timestamp": 1234567890
  }
}
```

## 分支说明

| 分支 | 说明 |
|------|------|
| `master` | 主分支 |
| `feature/nodemcu` | NodeMCU 版本开发 |
| `feature/standalone-validation` | 独立模块验证 |

## 资料

- [PlatformIO ESP8266 文档](https://docs.platformio.org/en/latest/boards/espressif8266/nodemcuv2.html)
- [ESP8266 Arduino Core](https://arduino-esp8266.readthedocs.io/)
- [DHT11 数据手册](https://cdn-shop.adafruit.com/datasheets/DHT11.pdf)

## 许可证

本项目仅供学习参考使用。
