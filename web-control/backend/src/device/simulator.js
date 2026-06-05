const EventEmitter = require('events');

class DeviceSimulator extends EventEmitter {
    constructor() {
        super();
        this.state = {
            mode: 'AUTO',
            led: false,
            lightDark: false,
            humanDetected: false,
            temperature: 26.5,
            humidity: 62.0,
        };
        this._logs = [];
        this._logId = 0;
        this._interval = null;
    }

    _addLog(type, message) {
        this._logId++;
        const entry = {
            id: this._logId,
            timestamp: Date.now(),
            type,
            message,
        };
        this._logs.push(entry);
        if (this._logs.length > 200) this._logs.shift();
        this.emit('log', entry);
    }

    _sensorLog() {
        const { lightDark, humanDetected, temperature, humidity } = this.state;
        this._addLog('info', `环境: ${lightDark ? '黑夜' : '白天'}, 人体: ${humanDetected ? '检测到' : '无'}, 温度: ${temperature.toFixed(1)}°C, 湿度: ${humidity.toFixed(1)}%`);
    }

    start() {
        this._addLog('info', '系统启动 — 设备模拟器已初始化');
        this._addLog('info', '当前模式: 自动控制');

        this._interval = setInterval(() => {
            const prevLight = this.state.lightDark;
            const prevHuman = this.state.humanDetected;

            this.state.lightDark = Math.random() > 0.6;
            this.state.humanDetected = Math.random() > 0.7;

            if (this.state.lightDark !== prevLight) {
                this._addLog('info', `光线变化: ${this.state.lightDark ? '→ 入夜' : '→ 天亮'}`);
            }
            if (this.state.humanDetected !== prevHuman) {
                this._addLog('warn', `人体感应: ${this.state.humanDetected ? '⚠ 检测到人员活动' : '✓ 人员已离开'}`);
            }

            this.state.temperature += (Math.random() - 0.5) * 0.4;
            this.state.temperature = Math.round(this.state.temperature * 10) / 10;
            this.state.temperature = Math.max(15, Math.min(40, this.state.temperature));

            this.state.humidity += (Math.random() - 0.5) * 1.0;
            this.state.humidity = Math.round(this.state.humidity * 10) / 10;
            this.state.humidity = Math.max(30, Math.min(90, this.state.humidity));

            if (this.state.mode === 'AUTO') {
                const prevLed = this.state.led;
                this.state.led = this.state.lightDark && this.state.humanDetected;
                if (this.state.led !== prevLed) {
                    this._addLog('command', `自动控制: ${this.state.led ? '💡 开灯' : '🔌 关灯'}`);
                }
            }

            this.emit('update', { ...this.state });
        }, 2000);

        return this;
    }

    stop() {
        if (this._interval) {
            clearInterval(this._interval);
            this._interval = null;
        }
        this._addLog('warn', '系统停止');
    }

    getStatus() {
        return { ...this.state };
    }

    getLogs(count = 50) {
        return this._logs.slice(-count);
    }

    executeCommand(cmd) {
        switch (cmd) {
            case 'ON':
                if (this.state.mode === 'MANUAL') {
                    this.state.led = true;
                    this._addLog('command', '手动指令: 💡 开灯');
                } else {
                    this._addLog('warn', '拒绝: 自动模式下无法手动开灯');
                    return false;
                }
                break;
            case 'OFF':
                if (this.state.mode === 'MANUAL') {
                    this.state.led = false;
                    this._addLog('command', '手动指令: 🔌 关灯');
                } else {
                    this._addLog('warn', '拒绝: 自动模式下无法手动关灯');
                    return false;
                }
                break;
            case 'AUTO':
                this.state.mode = 'AUTO';
                this.state.led = this.state.lightDark && this.state.humanDetected;
                this._addLog('command', '模式切换: 🔄 自动控制');
                this._addLog('info', `自动控制: ${this.state.led ? '💡 开灯' : '🔌 关灯'} (${this.state.lightDark ? '黑夜' : '白天'}, ${this.state.humanDetected ? '有人' : '无人'})`);
                break;
            case 'MANUAL':
                this.state.mode = 'MANUAL';
                this.state.led = false;
                this._addLog('command', '模式切换: 🎮 手动控制');
                break;
            default:
                return false;
        }
        this.emit('update', { ...this.state });
        return true;
    }
}

module.exports = DeviceSimulator;
