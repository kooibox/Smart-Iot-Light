import { StatusCard } from './StatusCard';
import { ControlPanel } from './ControlPanel';
import { SensorPanel } from './SensorPanel';
import { ConsolePanel } from './ConsolePanel';

const ICONS = {
    led: '<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 18h6"/><path d="M10 22h4"/><path d="M15.09 14c.18-.98.65-1.74 1.41-2.5A4.65 4.65 0 0 0 18 8 6 6 0 0 0 6 8c0 1 .23 2.23 1.5 3.5A4.61 4.61 0 0 1 8.91 14"/></svg>',
    sun: '<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="4"/><path d="M12 2v2"/><path d="M12 20v2"/><path d="m4.93 4.93 1.41 1.41"/><path d="m17.66 17.66 1.41 1.41"/><path d="M2 12h2"/><path d="M20 12h2"/><path d="m6.34 17.66-1.41 1.41"/><path d="m19.07 4.93-1.41 1.41"/></svg>',
    human: '<svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2"/><circle cx="12" cy="7" r="4"/></svg>',
};

export function Dashboard({ status, logs, connected, onCommand, onClearLogs }) {
    const ledVariant = status.led ? 'on' : 'off';
    const lightVariant = status.lightDark ? 'info' : 'warn';
    const humanVariant = status.humanDetected ? 'danger' : 'off';

    return (
        <div
            style={{
                maxWidth: 1200,
                margin: '0 auto',
                padding: 'clamp(1rem, 2vw, 2rem)',
                height: '100vh',
                display: 'flex',
                flexDirection: 'column',
                gap: 'clamp(0.75rem, 1.5vw, 1.25rem)',
                boxSizing: 'border-box',
                overflow: 'hidden',
            }}
        >
            {/* Header */}
            <header
                className="card-enter"
                style={{
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'space-between',
                }}
            >
                <div>
                    <h1
                        style={{
                            fontFamily: 'var(--font-display)',
                            fontWeight: 800,
                            fontSize: 'clamp(1.35rem, 3vw, 1.85rem)',
                            margin: 0,
                            color: 'var(--fg-primary)',
                            letterSpacing: '-0.03em',
                            lineHeight: 1.2,
                        }}
                    >
                        Smart Lighting
                    </h1>
                    <p
                        style={{
                            fontFamily: 'var(--font-mono)',
                            fontSize: '0.7rem',
                            color: 'var(--fg-muted)',
                            margin: '1px 0 0',
                            letterSpacing: '0.04em',
                        }}
                    >
                        IoT Control Panel
                    </p>
                </div>

                <div
                    style={{
                        display: 'flex',
                        alignItems: 'center',
                        gap: 6,
                        padding: '0.3rem 0.7rem',
                        borderRadius: 20,
                        background: connected
                            ? 'var(--status-on)10'
                            : 'var(--status-danger)10',
                        border: `1px solid ${connected ? 'var(--status-on)' : 'var(--status-danger)'}25`,
                    }}
                >
                    <span
                        style={{
                            width: 6,
                            height: 6,
                            borderRadius: '50%',
                            background: connected ? 'var(--status-on)' : 'var(--status-danger)',
                            display: 'inline-block',
                            animation: connected ? 'blink 1.5s ease-in-out infinite' : 'none',
                        }}
                    />
                    <span
                        style={{
                            fontSize: '0.65rem',
                            fontFamily: 'var(--font-mono)',
                            color: connected ? 'var(--status-on)' : 'var(--status-danger)',
                            fontWeight: 600,
                            letterSpacing: '0.03em',
                        }}
                    >
                        {connected ? '已连接' : '断开'}
                    </span>
                </div>
            </header>

            {/* Main: left-right split */}
            <div
                className="main-split"
                style={{
                    display: 'grid',
                    gridTemplateColumns: '1fr 360px',
                    gridTemplateRows: 'minmax(0, 1fr)',
                    gap: 'clamp(0.75rem, 1.5vw, 1.25rem)',
                    flex: 1,
                    minHeight: 0,
                }}
            >
                {/* Left: controls */}
                <div
                    style={{
                        display: 'flex',
                        flexDirection: 'column',
                        height: '100%',
                        minHeight: 0,
                        gap: 'clamp(0.75rem, 1.5vw, 1rem)',
                    }}
                >
                    <div
                        className="stagger-enter"
                        style={{
                            display: 'grid',
                            gridTemplateColumns: 'repeat(3, 1fr)',
                            gap: 'clamp(0.5rem, 1vw, 0.75rem)',
                        }}
                    >
                        <StatusCard
                            icon={ICONS.led}
                            label="灯光状态"
                            value={status.led ? '已开启' : '已关闭'}
                            variant={ledVariant}
                            pulse={status.led}
                        />
                        <StatusCard
                            icon={ICONS.sun}
                            label="环境光线"
                            value={status.lightDark ? '黑夜' : '白天'}
                            variant={lightVariant}
                        />
                        <StatusCard
                            icon={ICONS.human}
                            label="人体感应"
                            value={status.humanDetected ? '有人' : '无人'}
                            variant={humanVariant}
                            pulse={status.humanDetected}
                        />
                    </div>

                    <ControlPanel
                        mode={status.mode}
                        ledOn={status.led}
                        onCommand={onCommand}
                    />

                    <SensorPanel
                        temperature={status.temperature}
                        humidity={status.humidity}
                    />
                </div>

                {/* Right: console log */}
                <ConsolePanel
                    logs={logs}
                    onClear={onClearLogs}
                />
            </div>
        </div>
    );
}
