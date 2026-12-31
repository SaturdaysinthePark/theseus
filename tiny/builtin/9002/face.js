const STEPS = [.5, .67, .75, .8, .9, 1, 1.1, 1.25, 1.5, 1.75, 2, 2.5, 3], sites = theseus.memory.get('sites', {}), done = {}, badge = el('button');
badge.id = 'zoombadge'; badge.title = 'Back to actual size'; $('ask').before(badge); badge.onclick = () => set(1);
const front = () => theseus.state.tabs.find(t => t.id === theseus.state.active), of = t => sites[host(t.url)] ?? 1;
function apply(t) { const z = of(t), k = host(t.url) + z; if (done[t.id] !== k) { done[t.id] = k; theseus.tell({ do: 'zoom', id: t.id, v: z }); } }
function set(z) { const t = front(); if (!t) return; if (z === 1) delete sites[host(t.url)]; else sites[host(t.url)] = z; theseus.memory.set('sites', sites); theseus.state.tabs.forEach(apply); paint(); }
function step(by) { const t = front(); if (!t) return; const z = of(t), next = by > 0 ? STEPS.find(s => s > z + .01) : STEPS.findLast(s => s < z - .01); if (next) set(next); }
function paint() { const t = front(), z = t ? of(t) : 1; badge.textContent = Math.round(z * 100) + '%'; badge.style.display = z === 1 ? 'none' : ''; }
theseus.watch(s => { s.tabs.forEach(apply); paint(); }); theseus.memory.on(() => { for (const k in sites) delete sites[k]; Object.assign(sites, theseus.memory.get('sites', {})); show(theseus.state); });
for (const k of ['cmd+=', 'cmd++', 'cmd+shift+=', 'cmd+shift++']) theseus.keys(k, () => step(1)); theseus.keys('cmd+-', () => step(-1)); theseus.keys('cmd+0', () => set(1));
siteLines.push(at(31, t => { const r = el('div', 'row'), n = el('b', '', Math.round(of(t) * 100) + '%'), less = el('button'), more = el('button'), by = d => () => { step(d); n.textContent = Math.round(of(front() ?? t) * 100) + '%'; }; less.append(glyph('minus', 13)); more.append(glyph('plus', 13)); less.setAttribute('aria-label', 'Zoom out'); more.setAttribute('aria-label', 'Zoom in'); less.onclick = by(-1); more.onclick = by(1); r.append(glyph('find'), el('span', '', 'Zoom'), less, n, more); return r; }));
steps.zoom = v => v === 'in' ? step(1) : v === 'out' ? step(-1) : set(Math.max(.5, Math.min(3, (parseFloat(v) || 100) / 100)));
// For the page of a website in the settings: asked with a host it says the zoom there, with a number too it sets it.
globalThis.zoomFor = (h, z) => { const k = Object.keys(sites).find(x => x.replace(/:\d+$/, '') === h) ?? h; if (z === undefined) return sites[k] ?? 1; if (z === 1) delete sites[k]; else sites[k] = z; theseus.memory.set('sites', sites); theseus.state.tabs.forEach(apply); paint(); };
