import { useRef, useEffect } from 'react';

const LOG_COLORS = {
    info: { bg: 'var(--accent-bg)', text: 'var(--accent)', dot: 'var(--accent)' },
    warn: { bg: 'var(--accent-warm-bg)', text: 'var(--accent-warm)', dot: 'var(--accent-warm)' },
    error: { bg: 'var(--status-danger)12', text: 'var(--status-danger)', dot: 'var(--status-danger)' },
    command: { bg: 'var(--status-on)12', text: 'var(--status-on)', dot: 'var(--status-on)' },
};

function formatTime(ts) {
    const d = new Date(ts);
    return `${String(d.getHours()).padStart(2, '0')}:${String(d.getMinutes()).padStart(2, '0')}:${String(d.getSeconds()).padStart(2, '0')}`;
}

export function ConsolePanel({ logs, onClear }) {
    const bottomRef = useRef(null);

    useEffect(() => {
        bottomRef.current?.scrollIntoView({ behavior: 'smooth' });
    }, [logs.length]);

    return (
        <div
            className="card-enter"
            style={{
                background: 'var(--bg-card)',
                border: '1px solid var(--border)',
                borderRadius: 'var(--radius-lg)',
                display: 'flex',
                flexDirection: 'column',
                height: '100%',
                minHeight: 0,
                boxShadow: 'var(--shadow-sm)',
                overflow: 'hidden',
            }}
        >
            {/* Header */}
            <div
                style={{
                    display: 'flex',
                    alignItems: 'center',
                    justifyContent: 'space-between',
                    padding: 'clamp(0.75rem, 1.5vw, 1rem) clamp(0.75rem, 1.5vw, 1rem)',
                    borderBottom: '1px solid var(--border)',
                    flexShrink: 0,
                }}
            >
                <div style={{ display: 'flex', alignItems: 'center', gap: 8 }}>
                    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="var(--accent)" strokeWidth="2" strokeLinecap="round" strokeLinejoin="round">
                        <polyline points="4 17 10 11 4 5" />
                        <line x1="12" y1="19" x2="20" y2="19" />
                    </svg>
                    <span style={{
                        fontFamily: 'var(--font-display)',
                        fontWeight: 700,
                        fontSize: 'clamp(0.9rem, 1.5vw, 1rem)',
                        color: 'var(--fg-primary)',
                    }}>
                        控制台日志
                    </span>
                    <span style={{
                        fontSize: '0.65rem',
                        fontFamily: 'var(--font-mono)',
                        color: 'var(--fg-muted)',
                        background: 'var(--bg-elevated)',
                        padding: '0.1rem 0.4rem',
                        borderRadius: 6,
                    }}>
                        {logs.length}
                    </span>
                </div>
                <button
                    onClick={onClear}
                    style={{
                        background: 'none',
                        border: '1px solid var(--border)',
                        borderRadius: 'var(--radius-sm)',
                        padding: '0.25rem 0.6rem',
                        fontSize: '0.7rem',
                        fontFamily: 'var(--font-mono)',
                        color: 'var(--fg-muted)',
                        cursor: 'pointer',
                        transition: 'all 0.2s',
                    }}
                    onMouseEnter={(e) => { e.currentTarget.style.borderColor = 'var(--status-danger)'; e.currentTarget.style.color = 'var(--status-danger)'; }}
                    onMouseLeave={(e) => { e.currentTarget.style.borderColor = 'var(--border)'; e.currentTarget.style.color = 'var(--fg-muted)'; }}
                >
                    清空
                </button>
            </div>

            {/* Log entries */}
            <div
                style={{
                    flex: 1,
                    overflowY: 'auto',
                    padding: '0.5rem',
                    fontFamily: 'var(--font-mono)',
                    fontSize: '0.72rem',
                    lineHeight: 1.6,
                    display: 'flex',
                    flexDirection: 'column',
                    gap: 2,
                }}
            >
                {logs.length === 0 && (
                    <div style={{
                        display: 'flex',
                        alignItems: 'center',
                        justifyContent: 'center',
                        height: '100%',
                        color: 'var(--fg-muted)',
                        fontSize: '0.75rem',
                        fontFamily: 'var(--font-body)',
                    }}>
                        暂无日志
                    </div>
                )}
                {logs.map((log) => {
                    const colors = LOG_COLORS[log.type] || LOG_COLORS.info;
                    return (
                        <div
                            key={log.id}
                            style={{
                                display: 'flex',
                                alignItems: 'flex-start',
                                gap: 6,
                                padding: '0.2rem 0.4rem',
                                borderRadius: 4,
                                background: colors.bg,
                                opacity: 0.95,
                                transition: 'opacity 0.2s',
                            }}
                            onMouseEnter={(e) => { e.currentTarget.style.opacity = '1'; }}
                            onMouseLeave={(e) => { e.currentTarget.style.opacity = '0.95'; }}
                        >
                            <span style={{
                                color: 'var(--fg-muted)',
                                fontSize: '0.65rem',
                                flexShrink: 0,
                                width: '4.2em',
                            }}>
                                {formatTime(log.timestamp)}
                            </span>
                            <span style={{
                                flexShrink: 0,
                                color: colors.dot,
                            }}>
                                ▸
                            </span>
                            <span style={{
                                color: colors.text,
                                wordBreak: 'break-word',
                            }}>
                                {log.message}
                            </span>
                        </div>
                    );
                })}
                <div ref={bottomRef} />
            </div>
        </div>
    );
}
