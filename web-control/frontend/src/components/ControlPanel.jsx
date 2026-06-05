const btnBase = {
    padding: 'clamp(0.5rem, 1.5vw, 0.75rem) clamp(1rem, 2vw, 1.5rem)',
    borderRadius: 'var(--radius-sm)',
    border: 'none',
    fontFamily: 'var(--font-display)',
    fontWeight: 600,
    fontSize: 'clamp(0.875rem, 1.5vw, 1rem)',
    cursor: 'pointer',
    transition: 'all 0.2s cubic-bezier(0.16, 1, 0.3, 1)',
    letterSpacing: '0.02em',
};

const iconBtn = {
    ...btnBase,
    display: 'inline-flex',
    alignItems: 'center',
    gap: 8,
};

export function ControlPanel({ mode, ledOn, onCommand }) {
    const isAuto = mode === 'AUTO';

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: '1px solid var(--border)',
                borderRadius: 'var(--radius-lg)',
                padding: 'clamp(1rem, 2vw, 1.5rem)',
            }}
        >
            {/* 标题 */}
            <div
                style={{
                    fontFamily: 'var(--font-display)',
                    fontWeight: 700,
                    fontSize: 'clamp(1rem, 2vw, 1.25rem)',
                    marginBottom: 'clamp(0.75rem, 1.5vw, 1rem)',
                    color: 'var(--fg-primary)',
                }}
            >
                远程控制
            </div>

            {/* 模式状态 */}
            <div
                style={{
                    display: 'flex',
                    alignItems: 'center',
                    gap: 8,
                    marginBottom: 'clamp(0.75rem, 1.5vw, 1rem)',
                    padding: '0.5rem 0.75rem',
                    borderRadius: 'var(--radius-sm)',
                    background: isAuto
                        ? 'var(--status-info)15'
                        : 'var(--status-warn)15',
                    border: `1px solid ${isAuto ? 'var(--status-info)' : 'var(--status-warn)'}30`,
                }}
            >
                <span style={{ fontSize: '1rem' }}>
                    {isAuto ? '🔄' : '🎮'}
                </span>
                <span
                    style={{
                        fontSize: '0.875rem',
                        fontWeight: 500,
                        color: isAuto ? 'var(--status-info)' : 'var(--status-warn)',
                    }}
                >
                    当前模式：{isAuto ? '自动控制' : '手动控制'}
                </span>
            </div>

            {/* 控制按钮组 */}
            <div
                style={{
                    display: 'grid',
                    gridTemplateColumns: '1fr 1fr',
                    gap: 8,
                    marginBottom: 8,
                }}
            >
                {/* 开灯 */}
                <button
                    style={{
                        ...iconBtn,
                        background: ledOn
                            ? 'var(--status-on)'
                            : 'var(--bg-elevated)',
                        color: ledOn ? '#000' : 'var(--fg-secondary)',
                        opacity: isAuto ? 0.4 : 1,
                        cursor: isAuto ? 'not-allowed' : 'pointer',
                        border: ledOn
                            ? '1px solid var(--status-on)'
                            : '1px solid var(--border)',
                    }}
                    disabled={isAuto}
                    onClick={() => onCommand('ON')}
                >
                    💡 开灯
                </button>

                {/* 关灯 */}
                <button
                    style={{
                        ...iconBtn,
                        background: !ledOn
                            ? 'var(--status-danger)'
                            : 'var(--bg-elevated)',
                        color: !ledOn ? '#fff' : 'var(--fg-secondary)',
                        opacity: isAuto ? 0.4 : 1,
                        cursor: isAuto ? 'not-allowed' : 'pointer',
                        border: !ledOn
                            ? '1px solid var(--status-danger)'
                            : '1px solid var(--border)',
                    }}
                    disabled={isAuto}
                    onClick={() => onCommand('OFF')}
                >
                    🔌 关灯
                </button>
            </div>

            {/* 模式切换按钮 */}
            <button
                style={{
                    ...btnBase,
                    width: '100%',
                    background: isAuto
                        ? 'var(--accent)'
                        : 'var(--bg-elevated)',
                    color: isAuto ? '#000' : 'var(--fg-secondary)',
                    border: isAuto
                        ? '1px solid var(--accent)'
                        : '1px solid var(--border)',
                    marginTop: 4,
                }}
                onClick={() => onCommand(isAuto ? 'MANUAL' : 'AUTO')}
            >
                {isAuto ? '🔁 切换到手动模式' : '🔄 切换到自动模式'}
            </button>
        </div>
    );
}
