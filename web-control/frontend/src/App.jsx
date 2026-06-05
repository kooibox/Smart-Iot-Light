import { useDevice } from './hooks/useDevice';
import { Dashboard } from './components/Dashboard';

export default function App() {
    const { status, logs, connected, sendCommand, clearLogs } = useDevice();

    return (
        <div
            style={{
                minHeight: '100vh',
                position: 'relative',
                background: `
                    radial-gradient(ellipse 70% 55% at 20% 0%, oklch(55% 0.08 220 / 0.06), transparent),
                    radial-gradient(ellipse 60% 50% at 80% 100%, oklch(70% 0.08 75 / 0.05), transparent),
                    var(--bg-base)
                `,
            }}
        >
            {/* Subtle top edge accent */}
            <div
                style={{
                    position: 'fixed',
                    top: 0,
                    left: 0,
                    right: 0,
                    height: 3,
                    background: `linear-gradient(90deg, var(--accent), var(--accent-warm), var(--accent))`,
                    zIndex: 100,
                }}
            />

            <div style={{ position: 'relative', zIndex: 1 }}>
                <Dashboard
                    status={status}
                    logs={logs}
                    connected={connected}
                    onCommand={sendCommand}
                    onClearLogs={clearLogs}
                />
            </div>
        </div>
    );
}
