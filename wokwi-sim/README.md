# IoT Smart Lighting - Wokwi Simulation

## 快速开始

### 方法1：直接在 Wokwi 打开

1. 访问 https://wokwi.com/projects/new/arduino-uno
2. 点击右上角 "Import GitHub Project"
3. 粘贴项目 URL 或上传文件

### 方法2：手动创建项目

1. 访问 https://wokwi.com/projects/new/arduino-uno
2. 点击 "Code" 标签，粘贴 `firmware.ino` 内容
3. 点击 "Diagram" 标签，粘贴 `diagram.json` 内容
4. 点击播放按钮运行

## 项目文件

```
wokwi-sim/
├── wokwi.toml      # Wokwi 项目配置
├── diagram.json    # 电路连接图
├── firmware.ino    # Arduino 程序 (单文件)
└── README.md       # 本文件
```

## 模拟器功能

| 组件 | 状态 | 说明 |
|------|------|------|
| Arduino UNO | ✅ | 主控板 |
| RGB LED | ✅ | 共阴极，3路 PWM |
| PIR 传感器 | ✅ | 点击模块可切换状态 |
| 光敏传感器 | ✅ | 点击模块可切换亮/暗 |
| OLED 显示 | ✅ | I2C 128x64 |
| 按键 | ✅ | 点击模拟按下 |
| DHT11 | ✅ | 模拟温湿度数据 |
| ESP-01 | ⚠️ | Wokwi 不支持，用串口模拟 |

## 操作说明

1. **PIR 传感器**: 点击模块，状态在 "有人/无人" 间切换
2. **光敏传感器**: 点击模块，状态在 "白天/黑夜" 间切换
3. **按键**: 点击按钮
   - 短按 (<1秒): 切换 AUTO/MANUAL 模式
   - 长按 (≥1秒): 强制回 AUTO 模式
4. **RGB LED**: 根据模式和传感器状态自动变色
   - 绿色闪烁: 切换到 AUTO 模式
   - 蓝色闪烁: 切换到 MANUAL 模式
   - 暖白色 (255,200,150): 黑夜+有人时亮灯

## 串口输出

打开 Serial Monitor (115200 baud) 查看:
```
=== IoT Smart Lighting System ===
System ready.
[BTN] Mode -> MANUAL
[BTN] Mode -> AUTO
[BTN] Long press -> AUTO
```

## OLED 显示内容

```
MODE:AUTO
LIGHT:DARK
HUMAN:YES
LED:ON 255,200,150
TEMP:26C    HUMI:62%
```

## 自动控制逻辑

```
IF (黑夜 AND 有人) THEN
    LED = 暖白色 (255,200,150)
ELSE
    LED = 关闭
END IF
```
