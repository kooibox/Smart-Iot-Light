import { StatusCard } from './StatusCard';
import { ControlPanel } from './ControlPanel';
import { SensorPanel } from './SensorPanel';

const ICONS = {
    led: '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 18h6"/><path d="M10 22h4"/><path d="M15.09 14c.18-.98.65-1.74 1.41-2.5A4.65 4.65 0 0 0 18 8 6 6 0 0 0 6 8c0 1 .23 2.23 1.5 3.5A4.61 4.61 0 0 1 8.91 14"/></svg>',
    sun: '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="4"/><path d="M12 2v2"/><path d="M12 20v2"/><path d="m4.93 4.93 1.41 1.41"/><path d="m17.66 17.66 1.41 1.41"/><path d="M2 12h2"/><path d="M20 12h2"/><path d="m6.34 17.66-1.41 1.41"/><path d="m19.07 4.93-1.41 1.41"/></svg>',
    human: '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2"/><circle cx="12" cy="7" r="4"/></svg>',
};

export function Dashboard({ status, connected, onCommand }) {
    const ledVariant = status.led ? 'on' : 'off';
    const lightVariant = status.lightDark ? 'info' : 'warn';
    const humanVariant = status.humanDetected ? 'danger' : 'off';

    return (
        <div
            style={{
                maxWidth: 560,
                margin: '0 auto',
                padding: 'clamp(1rem, 3vw, 2rem)',
                display: 'flex',
                flexDirection: 'column',
                gap: 'clamp(0.75rem, 1.5vw, 1rem)',
            }}
        >
            {/* 头部 */}
            <header
                className="card-enter"
                style={{
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'space-between',
                    marginBottom: 'clamp(0.25rem, 0.5vw, 0.5rem)',
                }}
            >
                <div>
                    <h1
                        style={{
                            fontFamily: 'var(--font-display)',
                            fontWeight: 800,
                            fontSize: 'clamp(1.25rem, 3vw, 1.75rem)',
                            margin: 0,
                            color: 'var(--fg-primary)',
                            letterSpacing: '-0.02em',
                        }}
                    >
                        Smart Lighting
                    </h1>
                    <p
                        style={{
                            fontFamily: 'var(--font-mono)',
                            fontSize: '0.75rem',
                            color: 'var(--fg-muted)',
                            margin: '2px 0 0',
                            letterSpacing: '0.05em',
                        }}
                    >
                        IoT Control Panel
                    </p>
                </div>

                {/* 连接状态 */}
                <div
                    style={{
                        display: 'flex',
                        alignItems: 'center',
                        gap: 6,
                        padding: '0.35rem 0.75rem',
                        borderRadius: 20,
                        background: connected
                            ? 'var(--status-on)15'
                            : 'var(--status-danger)15',
                        border: `1px solid ${connected ? 'var(--status-on)' : 'var(--status-danger)'}30`,
                    }}
                >
                    <span
                        style={{
                            width: 7,
                            height: 7,
                            borderRadius: '50%',
                            background: connected ? 'var(--status-on)' : 'var(--status-danger)',
                            display: 'inline-block',
                        }}
                    />
                    <span
                        style={{
                            fontSize: '0.7rem',
                            fontFamily: 'var(--font-mono)',
                            color: connected ? 'var(--status-on)' : 'var(--status-danger)',
                            fontWeight: 500,
                        }}
                    >
                        {connected ? 'LIVE' : 'OFFLINE'}
                    </span>
                </div>
            </header>

            {/* 状态卡片网格 */}
            <div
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

            {/* 控制面板 */}
            <ControlPanel
                mode={status.mode}
                ledOn={status.led}
                onCommand={onCommand}
            />

            {/* 环境数据 */}
            <SensorPanel
                temperature={status.temperature}
                humidity={status.humidity}
            />
        </div>
    );
}
