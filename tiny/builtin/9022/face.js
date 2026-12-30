// A bright site made dark: all of it turned round, and pictures turned back, so that they look as they are. Kept for each site.
const DARK = '@media screen{html{background:#fff!important;filter:invert(.91) hue-rotate(180deg)!important;color-scheme:light!important}img,picture:not(:has(img)),video,canvas,iframe,embed,object,svg image,[style*="background-image:"]:not(html):not(body),[style*="background: url"]:not(html):not(body){filter:invert(1) hue-rotate(180deg)!important}[style*="background-image:"] :is(img,video,canvas){filter:none!important}}';
const plain_ = h => (h ?? '').split(':')[0].replace(/^www\./, ''), dark = () => theseus.memory.get('sites', []), isDark = h => dark().includes(plain_(h));
function turn(h, on) { h = plain_(h); if (!h.includes('.')) return; const l = dark().filter(x => x !== h); if (on) l.push(h); theseus.memory.set('sites', l); theseus.siteStyle(h, on ? DARK : ''); show(theseus.state); }
for (const h of dark()) theseus.siteStyle(h, DARK);
const web = () => { const t = theseus.state.tabs.find(t => t.id === theseus.state.active); return t && /^https?:/.test(t.url) ? t : null; }, flip = () => { const t = web(); if (t) turn(host(t.url), !isDark(host(t.url))); };
theseus.command('dark page', 'turns the website in front dark, and keeps it so there; again, and it is as it was', flip); (menuLines.site ??= []).push(t => /^https?:/.test(t?.url ?? '') ? { id: 'dark', label: 'Dark Page', sf: 'moon', on: isDark(host(t.url)), run: flip } : []);
globalThis.darkFor = (h, on) => on === undefined ? isDark(h) : turn(h, on);
