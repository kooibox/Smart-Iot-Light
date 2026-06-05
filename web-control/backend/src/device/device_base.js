const EventEmitter = require('events');

class DeviceBase extends EventEmitter {
    constructor() {
        super();
        this._logs = [];
        this._logId = 0;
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

    start() {
        throw new Error('start() must be implemented by subclass');
    }

    stop() {
        throw new Error('stop() must be implemented by subclass');
    }

    getStatus() {
        throw new Error('getStatus() must be implemented by subclass');
    }

    getLogs(count = 50) {
        return this._logs.slice(-count);
    }

    executeCommand(cmd) {
        throw new Error('executeCommand() must be implemented by subclass');
    }
}

module.exports = DeviceBase;
