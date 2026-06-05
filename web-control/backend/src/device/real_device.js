const DeviceBase = require('./device_base');

class RealDevice extends DeviceBase {
    constructor(config = {}) {
        super();
        this._arduinoUrl = config.arduinoUrl || 'http://192.168.4.1';
        this._state = {
            mode: 'AUTO',
            led: false,
            lightDark: false,
            humanDetected: false,
            temperature: 0,
            humidity: 0,
        };
        this._pollInterval = null;
        this._connected = false;
    }

    start() {
        this._addLog('info', '等待 Arduino 设备连接...');
        this._pollDevice();
        this._pollInterval = setInterval(() => this._pollDevice(), 2000);
        return this;
    }

    stop() {
        if (this._pollInterval) {
            clearInterval(this._pollInterval);
            this._pollInterval = null;
        }
        this._addLog('info', '设备连接已断开');
    }

    async _pollDevice() {
        try {
            const response = await fetch(`${this._arduinoUrl}/status`, {
                signal: AbortSignal.timeout(3000),
            });
            const data = await response.json();

            if (!this._connected) {
                this._connected = true;
                this._addLog('info', 'Arduino 设备已连接');
            }

            const prev = { ...this._state };
            this._state = {
                mode: data.mode || 'AUTO',
                led: data.led || false,
                lightDark: data.lightDark || false,
                humanDetected: data.humanDetected || false,
                temperature: data.temperature || 0,
                humidity: data.humidity || 0,
            };

            if (prev.lightDark !== this._state.lightDark) {
                this._addLog('info', `光线变化: ${this._state.lightDark ? '→ 黑夜' : '→ 白天'}`);
            }
            if (prev.humanDetected !== this._state.humanDetected) {
                this._addLog('warn', `人体感应: ${this._state.humanDetected ? '检测到人员' : '人员离开'}`);
            }
            if (prev.led !== this._state.led) {
                this._addLog('command', `灯光: ${this._state.led ? '开灯' : '关灯'}`);
            }

            this.emit('update', { ...this._state });
        } catch (err) {
            if (this._connected) {
                this._connected = false;
                this._addLog('warn', 'Arduino 连接断开，等待重连...');
            }
        }
    }

    getStatus() {
        return { ...this._state };
    }

    async executeCommand(cmd) {
        try {
            const response = await fetch(`${this._arduinoUrl}/control`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ command: cmd }),
                signal: AbortSignal.timeout(3000),
            });

            if (response.ok) {
                const data = await response.json();
                this._state = {
                    mode: data.mode || this._state.mode,
                    led: data.led !== undefined ? data.led : this._state.led,
                    lightDark: data.lightDark !== undefined ? data.lightDark : this._state.lightDark,
                    humanDetected: data.humanDetected !== undefined ? data.humanDetected : this._state.humanDetected,
                    temperature: data.temperature !== undefined ? data.temperature : this._state.temperature,
                    humidity: data.humidity !== undefined ? data.humidity : this._state.humidity,
                };
                this._addLog('command', `指令: ${cmd}`);
                this.emit('update', { ...this._state });
                return true;
            }
            return false;
        } catch (err) {
            this._addLog('error', `指令失败: ${cmd} - ${err.message}`);
            return false;
        }
    }
}

module.exports = RealDevice;
