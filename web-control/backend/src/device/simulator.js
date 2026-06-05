/*
 *  Arduino 设备模拟器
 *  在无硬件环境下模拟传感器数据和设备响应
 */

const EventEmitter = require('events');

class DeviceSimulator extends EventEmitter {
    constructor() {
        super();
        this.state = {
            mode: 'AUTO',          // AUTO | MANUAL
            led: false,            // true=开, false=关
            lightDark: false,      // true=黑夜, false=白天
            humanDetected: false,  // true=有人
            temperature: 26.5,
            humidity: 62.0,
        };
        this._interval = null;
    }

    /* 启动模拟，每 2 秒随机变化传感器数据 */
    start() {
        this._interval = setInterval(() => {
            /* 随机模拟光线变化 */
            this.state.lightDark = Math.random() > 0.6;

            /* 随机模拟人体感应 */
            this.state.humanDetected = Math.random() > 0.7;

            /* 温湿度小幅波动 */
            this.state.temperature += (Math.random() - 0.5) * 0.4;
            this.state.temperature = Math.round(this.state.temperature * 10) / 10;
            this.state.temperature = Math.max(15, Math.min(40, this.state.temperature));

            this.state.humidity += (Math.random() - 0.5) * 1.0;
            this.state.humidity = Math.round(this.state.humidity * 10) / 10;
            this.state.humidity = Math.max(30, Math.min(90, this.state.humidity));

            /* 自动模式下模拟控制逻辑 */
            if (this.state.mode === 'AUTO') {
                this.state.led = this.state.lightDark && this.state.humanDetected;
            }

            this.emit('update', { ...this.state });
        }, 2000);

        return this;
    }

    /* 停止模拟 */
    stop() {
        if (this._interval) {
            clearInterval(this._interval);
            this._interval = null;
        }
    }

    /* 获取当前状态 */
    getStatus() {
        return { ...this.state };
    }

    /* 执行控制指令 */
    executeCommand(cmd) {
        switch (cmd) {
            case 'ON':
                if (this.state.mode === 'MANUAL') {
                    this.state.led = true;
                }
                break;
            case 'OFF':
                if (this.state.mode === 'MANUAL') {
                    this.state.led = false;
                }
                break;
            case 'AUTO':
                this.state.mode = 'AUTO';
                this.state.led = this.state.lightDark && this.state.humanDetected;
                break;
            case 'MANUAL':
                this.state.mode = 'MANUAL';
                this.state.led = false;
                break;
            default:
                return false;
        }
        this.emit('update', { ...this.state });
        return true;
    }
}

module.exports = DeviceSimulator;
