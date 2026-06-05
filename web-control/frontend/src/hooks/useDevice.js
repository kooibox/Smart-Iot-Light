import { useState, useEffect, useCallback, useRef } from 'react';

const API_BASE = '/api';
const WS_URL = `${location.protocol === 'https:' ? 'wss:' : 'ws:'}//${location.host}/ws`;

export function useDevice() {
    const [status, setStatus] = useState({
        mode: 'AUTO',
        led: false,
        lightDark: false,
        humanDetected: false,
        temperature: 0,
        humidity: 0,
    });
    const [logs, setLogs] = useState([]);
    const [connected, setConnected] = useState(false);
    const wsRef = useRef(null);
    const reconnectRef = useRef(null);

    const connectWs = useCallback(() => {
        if (wsRef.current?.readyState === WebSocket.OPEN) return;

        try {
            const ws = new WebSocket(WS_URL);

            ws.onopen = () => {
                setConnected(true);
                if (reconnectRef.current) {
                    clearTimeout(reconnectRef.current);
                    reconnectRef.current = null;
                }
            };

            ws.onmessage = (event) => {
                try {
                    const msg = JSON.parse(event.data);

                    if (msg.type === 'status' && msg.data) {
                        setStatus(msg.data);
                    } else if (msg.type === 'logs-init' && msg.data) {
                        setLogs(msg.data);
                    } else if (msg.type === 'log' && msg.data) {
                        setLogs(prev => {
                            const next = [...prev, msg.data];
                            if (next.length > 200) next.splice(0, next.length - 200);
                            return next;
                        });
                    }
                } catch { /* ignore */ }
            };

            ws.onclose = () => {
                setConnected(false);
                wsRef.current = null;
                reconnectRef.current = setTimeout(connectWs, 3000);
            };

            ws.onerror = () => {
                ws.close();
            };

            wsRef.current = ws;
        } catch { /* ignore */ }
    }, []);

    useEffect(() => {
        connectWs();
        return () => {
            if (reconnectRef.current) clearTimeout(reconnectRef.current);
            if (wsRef.current) wsRef.current.close();
        };
    }, [connectWs]);

    const fetchStatus = useCallback(async () => {
        try {
            const res = await fetch(`${API_BASE}/status`);
            const json = await res.json();
            if (json.success) setStatus(json.data);
        } catch { /* ignore */ }
    }, []);

    const sendCommand = useCallback(async (command) => {
        try {
            const res = await fetch(`${API_BASE}/control`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ command }),
            });
            const json = await res.json();
            if (json.success) setStatus(json.data);
            return json.success;
        } catch {
            return false;
        }
    }, []);

    const clearLogs = useCallback(() => {
        setLogs([]);
    }, []);

    return { status, logs, connected, sendCommand, fetchStatus, clearLogs };
}
