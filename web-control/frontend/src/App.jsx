import { useDevice } from './hooks/useDevice';
import { Dashboard } from './components/Dashboard';

export default function App() {
    const { status, connected, sendCommand } = useDevice();

    return (
        <div
            style={{
                minHeight: '100vh',
                background: `
                    radial-gradient(ellipse 80% 60% at 50% 0%, oklch(25% 0.03 250 / 0.4), transparent),
                    radial-gradient(ellipse 60% 50% at 80% 100%, oklch(25% 0.05 75 / 0.2), transparent),
                    var(--bg-base)
                `,
                position: 'relative',
            }}
        >
            {/* 网格纹理叠加 */}
            <div
                style={{
                    position: 'fixed',
                    inset: 0,
                    backgroundImage: `
                        linear-gradient(oklch(50% 0 0 / 0.03) 1px, transparent 1px),
                        linear-gradient(90deg, oklch(50% 0 0 / 0.03) 1px, transparent 1px)
                    `,
                    backgroundSize: '48px 48px',
                    pointerEvents: 'none',
                    zIndex: 0,
                }}
            />

            <div style={{ position: 'relative', zIndex: 1 }}>
                <Dashboard
                    status={status}
                    connected={connected}
                    onCommand={sendCommand}
                />
            </div>
        </div>
    );
}
