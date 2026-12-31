// What the person visited and read, shown where features can't look. This runs beside the interface in a world of its own: it shares
// the page, but none of its scripts, and what it shows lies in a closed part of the page. Only real keys and clicks are heard.
const host = u => { try { return new URL(u).host.replace(/^www\./, ''); } catch { return ''; } }, bare = u => u.replace(/^https?:\/\/(www\.)?/, ''), $ = id => document.getElementById(id), send = m => webkit.messageHandlers.private.postMessage(JSON.stringify(m)), real = e => e.isTrusted || !STRICT;
const STYLE = `:host{display:block;padding:0 7px}*{box-sizing:border-box;-webkit-user-select:none;user-select:none}button{all:unset;box-sizing:border-box;display:flex;gap:10px;width:100%;height:36px;align-items:center;padding:0 11px;border-radius:9px;cursor:default}button.long{height:46px}button.at{margin:0 7px;width:calc(100% - 14px);flex:none}button.on{background:var(--accent);color:var(--on)}.on small,.on em{color:inherit!important;opacity:.8}i{width:18px;height:18px;flex:none;border-radius:4px;display:grid;place-items:center;background:var(--soft) center/cover;font:600 10px/18px system-ui;color:var(--ink)}i.pic{background-color:transparent}span{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}em{font-style:normal;color:var(--dim);margin-left:9px}em.bit{display:block;margin:0;font-size:11.5px;overflow:hidden;text-overflow:ellipsis}small{color:var(--dim);flex:none}input{all:unset;box-sizing:border-box;width:100%;height:34px;padding:0 11px;margin-bottom:10px;border-radius:9px;background:var(--soft);-webkit-user-select:text;user-select:text;caret-color:var(--accent)}h4{font-size:12px;font-weight:600;color:var(--dim);margin:14px 11px 5px}p{color:var(--dim);margin:14px 11px}.list button:hover{background:var(--soft)}.list em.bit{white-space:normal}.x{all:unset;flex:none;width:20px;height:20px;border-radius:6px;display:none;place-items:center;font:15px/20px system-ui;text-align:center;color:var(--dim)}.list button:hover .x,.list button:focus-visible .x{display:grid}.x:hover{background:var(--soft);color:var(--ink)}.list button.long{height:auto;padding-top:7px;padding-bottom:7px}`;
const el = (t, c, s) => { const e = document.createElement(t); if (c) e.className = c; if (s !== undefined) e.textContent = s; return e; };
let turn = 0, waits = new Map, view = null; const places = new WeakMap;
const ask = (what, v, most) => new Promise(ok => { const tag = String(++turn); for (const [k, f] of waits) if (k.startsWith(what)) { waits.delete(k); f(null); } waits.set(what + tag, ok); send({ do: what, v, most, tag: what + tag }); });
function told(tag, v, icons) { const f = waits.get(tag); waits.delete(tag); if (icons) for (const r of v) try { r.icon = icons[new URL(r.url).host] ?? ''; } catch {} f?.(v); }
const whenRead = at => { const d = Math.floor((new Date().setHours(0, 0, 0, 0) - new Date(at).setHours(0, 0, 0, 0)) / 864e5); return d <= 0 ? 'Read today' : d === 1 ? 'Read yesterday' : d < 7 ? 'Read ' + d + ' days ago' : 'Read ' + new Date(at).toLocaleDateString(undefined, { month: 'short', day: 'numeric' }); };
const close = () => document.dispatchEvent(new Event('theseus:close'));
function row(r, use) { const b = el('button', r.bit ? 'long' : ''), i = el('i', r.icon ? 'pic' : '', r.icon ? undefined : (host(r.url)[0] || '·').toUpperCase()), n = el('span', '', r.title || r.url); if (r.icon) i.style.backgroundImage = `url(${r.icon})`; n.append(el('em', r.bit ? 'bit' : '', r.bit || host(r.url))); b.append(i, n, el('small', '', r.at && r.bit ? whenRead(r.at) : '')); b.addEventListener('click', e => { if (real(e)) use(r, e.metaKey); }); places.set(b, r); return b; }
function closed(before, where) { const h = el('div'), root = h.attachShadow({ mode: 'closed' }), s = el('style', '', STYLE); root.append(s); before ? where.before(h) : where.after(h); return { h, root }; }

// ---- The address box. The rows of the window and those from the history are one list: here is decided which of them show, in which order, and which
// one is picked. They are only laid out in that order. So what was visited stays in its closed part, and no feature can read it.
const box = { at: null, rows: [], words: null, list: [], mouse: null };
const own = () => [...$('hits')?.children ?? []].filter(b => b.nodeName === 'BUTTON'), last = () => [...$('seekrow')?.children ?? [], ...$('askrow')?.children ?? []], all = () => box.list, chosen = () => all().findIndex(b => b.classList.contains('on')), choose = n => { for (const b of [...own(), ...box.rows, ...last()]) b.classList.remove('on'); const b = all()[n]; b?.classList.add('on'); box.sel = b ? nameOf(b) : ''; };
// A row is known by what it leads to, as the rows are made anew when more of them come.
const nameOf = b => { const r = places.get(b); return r ? 'past ' + r.url : last().includes(b) ? b.parentElement.id : (b.dataset.kind ?? '') + ' ' + (b.dataset.url ?? b.textContent); };
const go = (r, behind) => { const here = $('q')?.dataset.here === 'true'; close(); send({ do: here && !behind ? 'go' : 'open', v: r.url, behind }); };
// What they typed, without what was filled in for them.
const typed = q => (q.selectionEnd > q.selectionStart && q.selectionEnd === q.value.length && q.selectionStart > 0 ? q.value.slice(0, q.selectionStart) : q.value).trim();
// One place has many addresses: with and without www, a slash at the end, or a place on the page.
const place = u => bare(u ?? '').toLowerCase().replace(/#.*$/, '').replace(/\/$/, '');
// How well a row fits: 3 its site or name begins with it, 2 a word does, 1 it is inside, 0 not at all. The same as fits() in past.blood.
function fitIn(s, w) { let best = 0; for (let k = s.indexOf(w); k >= 0; k = s.indexOf(w, k + 1)) { if (!k) return 3; if (!/[\p{L}\p{N}]/u.test(s[k - 1]) || w.charCodeAt(0) >= 0x2E80) return 2; best = 1; } return best; }
function fits(url, title, v) { const u = bare(url ?? '').toLowerCase(), site = u.split('/')[0], t = (title ?? '').toLowerCase(), l = v.toLowerCase().split(/\s+/).filter(Boolean), short = l.join('').length < 3; return Math.min(3, ...l.map(w => { let n = Math.max(fitIn(site, w), fitIn(t, w)); if (n < 3 && w.includes('/') && u.startsWith(bare(w))) n = 3; if (!n && u.includes(w)) n = 1; return n === 1 && short ? 0 : n; })); }
function arrange() {
  const q = $('q'); if (!q || $('site') || !q.closest('#box') || q.classList.contains('inlist')) { box.list = []; return; }
  if (q.value && q.value === q.dataset.was) { for (const b of [...own(), ...box.rows, ...last()]) b.style.display = 'none'; box.list = []; return; }
  const w = typed(q), low = w.toLowerCase(), again = q.dataset.again === 'true' || q.dataset.here === 'true', seek = $('seekrow')?.firstElementChild, tell_ = $('askrow')?.firstElementChild;
  const items = [...own().map(b => ({ b, url: b.dataset.url, title: b.dataset.title ?? '', kind: b.dataset.kind ?? '', icon: true })), ...(box.at?.h.isConnected ? box.rows : []).map(b => { const r = places.get(b); return { b, url: r.url, title: r.title ?? '', kind: r.bit ? 'read' : 'past' }; })];
  let first = null, rest;
  if (!w) rest = [...items.filter(x => x.kind === 'past'), ...items.filter(x => x.kind !== 'past')];
  else {
    for (const x of items) x.fit = x.kind === 'open' || x.kind === 'sum' ? 9 : x.kind === 'do' ? 2 : x.kind === 'read' && box.words?.toLowerCase() === low ? .5 : fits(x.url, x.title, low);
    // What was found for fewer letters stays only as far as it still fits, until the new answer is there.
    const open = items.find(x => x.kind === 'open'), front = x => { try { const u = new URL(x.url); return u.pathname === '/' && !u.search; } catch { return false; } };
    rest = items.filter(x => x.fit > 0 && x !== open).map((x, n) => ({ ...x, n })).sort((a, b) => b.fit - a.fit || (b.kind === 'tab') - (a.kind === 'tab') || a.n - b.n);
    // One row for the same address, and for the same name on the same site: the open tab, else the front page, else the one that is visited most.
    const best_ = new Map, weigh = x => (x.kind === 'tab' ? 4 : 0) + (front(x) ? 2 : 0), key = x => x.url && !x.off ? [place(x.url), x.title ? host(x.url) + '\n' + x.title.trim().toLowerCase() : ''] : [];
    for (const x of rest) { if (x.b.dataset.private) x.off = true; const l = key(x), y = l.map(k => k && best_.get(k)).find(Boolean); const win = y && weigh(y) >= weigh(x) ? y : x; const less = y && (win === x ? y : x); if (less) { less.gone = true; if (win.kind === 'tab' && less.kind !== 'tab') win.twin ??= less; else win.twin ??= less.twin; } for (const k of new Set([...l, ...y ? key(y) : []])) if (k) best_.set(k, win); }
    rest = rest.filter(x => !x.gone);
    // The first row is what Return does.
    const may = x => !(x.kind === 'tab' && (again || x.off)) && x.url;
    const could = again ? rest.map(x => x.twin ?? x) : rest;
    if (open) { const to = place(open.url); first = could.find(x => may(x) && x.kind !== 'read' && place(x.url) === to) ?? open; }
    else first = rest.find(x => x.kind === 'sum') ?? (box.grew && low.length > 1 ? could.find(x => may(x) && x.kind !== 'read' && front(x) && (x.title.toLowerCase().startsWith(low) || host(x.url).split('.').some(p => p.startsWith(low)))) : null) ?? null;
    rest = rest.filter(x => x !== first).slice(0, 9);
  }
  const tail = w ? [seek, tell_].filter(Boolean) : [], list = [...first ? [first.b] : [], ...tail, ...rest.map(x => x.b)], shown = new Set(list); if (!w && tell_) list.push(tell_);
  for (const b of [...own(), ...box.rows, ...last()]) { const n = list.indexOf(b); b.style.order = n + 1; b.style.display = n < 0 ? 'none' : ''; b.style.marginTop = w && n > 0 && b === rest[0]?.b ? '7px' : ''; }
  box.list = list; box.for = w; const keep = box.moved ? list.findIndex(b => nameOf(b) === box.sel) : -1; choose(keep >= 0 ? keep : w ? 0 : box.rows.length ? 0 : -1); if (!shown.size && !list.length) box.list = [];
}
document.addEventListener('theseus:rows', arrange);
async function fill(q, grew) {
  box.grew = grew; box.moved = false; if ($('site')) { box.at?.h.remove(); box.at = null; box.rows = []; box.words = null; box.list = []; return; } arrange(); if (q.value && q.value === q.dataset.was) return;
  const w = typed(q), mine = box.turn = {}, still = () => box.turn === mine && q.isConnected && typed(q) === w, got = await ask('past', w, w ? 12 : 6); if (!got || !still()) return;
  const known = new Set(own().map(b => b.dataset.url)), rows = got.filter(r => w || !known.has(r.url)).slice(0, w ? 12 : 5); const draw = () => { if (!box.at?.h.isConnected) { box.at = closed(false, $('hits')); box.at.h.style.display = 'contents'; } box.words = w; box.rows = rows.map(r => { const b = row(r, go); b.classList.add('at'); b.addEventListener('mousemove', e => over(b, e)); return b; }); box.at.root.replaceChildren(box.at.root.firstChild, ...box.rows); arrange(); }; draw();
  if (!w) return;
  // The rest of an address that was visited is filled in, marked, so that going on typing replaces it.
  if (grew && !/\s/.test(w) && q.selectionStart === q.value.length) { const lead = w.replace(/^https?:\/\/(www\.)?|^www\./, '').toLowerCase(), urls = got.map(r => bare(r.url)), hit = lead && (lead.includes('/') ? urls.find(u => u.toLowerCase().startsWith(lead)) : urls.map(u => u.split('/')[0]).find(u => u.toLowerCase().startsWith(lead))); if (hit && hit.length > lead.length) { const n = q.value.length; q.value += hit.slice(lead.length); q.setSelectionRange(n, q.value.length); document.dispatchEvent(new Event('theseus:filled')); } }
  // Then what pages said, below, a moment after the last key, so that nothing moves under the hand.
  if (w.length < 3 || /^\S+\.\S+$/.test(w)) return; await new Promise(r => setTimeout(r, 140)); if (!still()) return; const read = await ask('recall', w); if (!read || !still()) return; const seen = new Set([...known, ...rows.map(r => r.url)]), more = read.filter(r => !seen.has(r.url)).slice(0, 4); if (more.length) { rows.push(...more); draw(); }
}
// The row under the mouse is picked, but only when the mouse moved: rows that come up under one that rests leave the choice alone.
function over(b, e) { const was = box.mouse; box.mouse = [e.screenX, e.screenY]; if (!was || was[0] === e.screenX && was[1] === e.screenY) return; const n = all().indexOf(b); if (n >= 0 && !b.classList.contains('on')) { box.moved = true; choose(n); } }
document.addEventListener('mousemove', e => { const b = e.target.closest?.('#hits button,#seekrow button,#askrow button'); if (b && box.list.length) over(b, e); }, true);
document.addEventListener('input', e => { if (e.target?.id === 'q' && e.target.closest('#box') && !e.target.classList.contains('inlist') && real(e)) fill(e.target, /^insert/.test(e.inputType ?? 'insert')); }, true);
document.addEventListener('theseus:box', () => { const q = $('q'); if (q) { box.at = null; box.rows = []; box.words = null; box.mouse = null; box.list = []; fill(q, false); } });
document.addEventListener('keydown', e => { const q = $('q'); if (!q || e.target !== q || q.classList.contains('inlist') || !real(e) || !box.list.length || $('site')) return; if (e.key === 'Enter' && e.metaKey) return; const l = all(), at = chosen(); if (e.key === 'ArrowDown' || e.key === 'ArrowUp') { e.preventDefault(); e.stopImmediatePropagation(); box.moved = true; choose(Math.max(0, Math.min(l.length - 1, at + (e.key === 'ArrowDown' ? 1 : -1)))); l[chosen()]?.scrollIntoView({ block: 'nearest' }); } else if (e.key === 'Enter' && l[at] && box.for === typed(q)) { e.preventDefault(); e.stopImmediatePropagation(); const r = places.get(l[at]); r ? go(r) : l[at].click(); } }, true);

// ---- The history, in a list of its own.
document.addEventListener('theseus:history', () => {
  const l = $('list'); if (!l) return; const { h, root } = closed(false, l.lastElementChild ?? l.appendChild(el('span'))); l.firstElementChild.nodeName === 'SPAN' && l.firstElementChild.remove(); view = h; const q = el('input'), rows = el('div', 'list'); h.style.cssText = 'display:block;padding:0;border:0'; q.placeholder = 'Search your history and what you read'; q.spellcheck = false; q.setAttribute('aria-label', q.placeholder); root.append(q, rows); let nr = 0; const use = (r, behind) => { if (!behind) close(); send({ do: 'open', v: r.url, behind }); };
  // One page can go by its ×, with all its visits.
  const listed = r => { const b = row(r, use), x = el('span', 'x', '×'); x.title = 'Remove from history'; x.setAttribute('aria-label', x.title); x.addEventListener('click', e => { e.stopPropagation(); if (!real(e)) return; send({ do: 'forgetone', v: r.url }); for (const o of [...rows.querySelectorAll('button')]) if (places.get(o)?.url === r.url) o.remove(); }); b.append(x); return b; };
  const draw = async () => { const w = q.value.trim(), mine = ++nr, got = await ask('visits', w, 200); if (!got || mine !== nr) return; let day = ''; rows.replaceChildren(...got.flatMap(r => { const d = new Date(r.at).toLocaleDateString(undefined, { weekday: 'long', month: 'long', day: 'numeric' }), b = listed(r); if (d === day) return [b]; day = d; return [el('h4', '', d), b]; })); if (w.length > 2) { const read = await ask('recall', w); if (!read || mine !== nr) return; const known = new Set(got.map(r => r.url)), more = read.filter(r => !known.has(r.url)); if (more.length) rows.append(el('h4', '', 'In what you read'), ...more.map(listed)); } if (!rows.childElementCount) rows.append(el('p', '', 'Nothing found.')); };
  q.addEventListener('input', draw); q.addEventListener('keydown', e => e.stopPropagation()); q.focus(); draw(); view.look = () => root.textContent; view.root = root;
});
