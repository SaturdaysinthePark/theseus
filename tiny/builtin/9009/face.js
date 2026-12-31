const seen = new Map; let front; theseus.watch(s => { if (front !== s.active) { seen.set(front, Date.now()); front = s.active; } for (const t of [...s.tabs, ...s.away ?? []]) if (t.id === s.active || !seen.has(t.id)) seen.set(t.id, Date.now()); });
// Those of other spaces, which are live out of sight, rest as well.
const live_ = () => [...theseus.state.tabs, ...theseus.state.away ?? []];
const wait = () => { const v = theseus.state.settings?.sleep; return v === 'never' ? Infinity : (+v || 10) * 60000; }, rest = after => { for (const t of live_()) if (t.id !== theseus.state.active && !t.asleep && !t.loading && Date.now() - (seen.get(t.id) ?? 0) >= after) theseus.tell({ do: 'sleep', id: t.id }); };
globalThis.restDue = () => rest(wait()); theseus.command('put other tabs to sleep', 'all tabs but the one in front give their memory back now', () => rest(0)); globalThis.restNow = rest;
// Memory runs short: those that waited longest go first, half of them, or all when it is very short. Who chose never, means never.
globalThis.tight = much => { if (wait() === Infinity) return; const l = live_().filter(t => t.id !== theseus.state.active && !t.asleep && !t.loading).sort((a, b) => (seen.get(a.id) ?? 0) - (seen.get(b.id) ?? 0)); for (const t of l.slice(0, much ? l.length : Math.ceil(l.length / 2))) theseus.tell({ do: 'sleep', id: t.id }); };
