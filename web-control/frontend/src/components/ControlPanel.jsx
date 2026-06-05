const btnBase = {
    padding: 'clamp(0.5rem, 1.5vw, 0.75rem) clamp(1rem, 2vw, 1.5rem)',
    borderRadius: 'var(--radius-sm)',
    border: '1px solid transparent',
    fontFamily: 'var(--font-display)',
    fontWeight: 600,
    fontSize: 'clamp(0.875rem, 1.5vw, 1rem)',
    cursor: 'pointer',
    transition: 'all 0.2s cubic-bezier(0.16, 1, 0.3, 1)',
    letterSpacing: '0.02em',
    outline: 'none',
};

export function ControlPanel({ mode, ledOn, onCommand }) {
    const isAuto = mode === 'AUTO';

    const handleMouseEnter = (e) => {
        if (e.currentTarget.disabled) return;
        e.currentTarget.style.transform = 'translateY(-1px)';
    };
    const handleMouseLeave = (e) => {
        e.currentTarget.style.transform = '';
    };

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: '1px solid var(--border)',
                borderRadius: 'var(--radius-lg)',
                padding: 'clamp(1rem, 2vw, 1.5rem)',
                boxShadow: 'var(--shadow-sm)',
            }}
        >
            {/* Header */}
            <div
                style={{
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'space-between',
                    marginBottom: 'clamp(0.75rem, 1.5vw, 1rem)',
                }}
            >
                <span
                    style={{
                        fontFamily: 'var(--font-display)',
                        fontWeight: 700,
                        fontSize: 'clamp(1rem, 2vw, 1.2rem)',
                        color: 'var(--fg-primary)',
                    }}
                >
                    远程控制
                </span>
                <span
                    style={{
                        display: 'inline-flex',
                        alignItems: 'center',
                        gap: 5,
                        padding: '0.25rem 0.65rem',
                        borderRadius: 20,
                        fontSize: '0.7rem',
                        fontFamily: 'var(--font-mono)',
                        fontWeight: 600,
                        background: isAuto ? 'var(--accent-bg)' : 'var(--accent-warm-bg)',
                        color: isAuto ? 'var(--accent)' : 'var(--accent-warm)',
                        letterSpacing: '0.03em',
                    }}
                >
                    <span style={{
                        width: 5, height: 5, borderRadius: '50%',
                        background: isAuto ? 'var(--accent)' : 'var(--accent-warm)',
                        display: 'inline-block',
                    }} />
                    {isAuto ? '自动模式' : '手动模式'}
                </span>
            </div>

            {/* Control buttons */}
            <div
                style={{
                    display: 'grid',
                    gridTemplateColumns: '1fr 1fr',
                    gap: 8,
                    marginBottom: 10,
                }}
            >
                <button
                    style={{
                        ...btnBase,
                        background: ledOn ? 'var(--status-on)' : 'var(--bg-elevated)',
                        color: ledOn ? '#fff' : 'var(--fg-secondary)',
                        borderColor: ledOn ? 'var(--status-on)' : 'var(--border)',
                        opacity: isAuto ? 0.5 : 1,
                        cursor: isAuto ? 'not-allowed' : 'pointer',
                    }}
                    disabled={isAuto}
                    onClick={() => onCommand('ON')}
                    onMouseEnter={handleMouseEnter}
                    onMouseLeave={handleMouseLeave}
                >
                    💡 开灯
                </button>

                <button
                    style={{
                        ...btnBase,
                        background: !ledOn ? 'var(--status-danger)' : 'var(--bg-elevated)',
                        color: !ledOn ? '#fff' : 'var(--fg-secondary)',
                        borderColor: !ledOn ? 'var(--status-danger)' : 'var(--border)',
                        opacity: isAuto ? 0.5 : 1,
                        cursor: isAuto ? 'not-allowed' : 'pointer',
                    }}
                    disabled={isAuto}
                    onClick={() => onCommand('OFF')}
                    onMouseEnter={handleMouseEnter}
                    onMouseLeave={handleMouseLeave}
                >
                    🔌 关灯
                </button>
            </div>

            {/* Mode toggle */}
            <button
                style={{
                    ...btnBase,
                    width: '100%',
                    background: isAuto ? 'var(--bg-elevated)' : 'var(--accent-bg)',
                    color: isAuto ? 'var(--fg-primary)' : 'var(--accent)',
                    borderColor: isAuto ? 'var(--border)' : 'var(--border-accent)',
                    fontWeight: 600,
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'center',
                    gap: 6,
                }}
                onClick={() => onCommand(isAuto ? 'MANUAL' : 'AUTO')}
                onMouseEnter={handleMouseEnter}
                onMouseLeave={handleMouseLeave}
            >
                <span style={{ fontSize: '0.9rem' }}>
                    {isAuto ? '🎮' : '🔄'}
                </span>
                {isAuto ? '切换到手动模式' : '切换到自动模式'}
            </button>
        </div>
    );
}
