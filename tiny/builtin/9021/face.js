// Extensions have a place of their own once there is one. When a feature of the person's shows them already, this one steps aside.
const b = el('button'); b.id = 'extbtn'; b.hidden = true; b.title = 'Extensions'; b.setAttribute('aria-label', 'Extensions'); b.append(glyph('puzzle')); $('mine').after(b);
const other = () => [...document.querySelectorAll('#side button,#bar button')].some(x => x !== b && /^extensions?\b/i.test(x.getAttribute('aria-label') || x.title || ''));
const look = () => { b.hidden = !exts.length || other(); };
b.onclick = async () => {
  const t = now.tabs.find(t => t.id === now.active), r = b.getBoundingClientRect(), can = x => x.on && x.action && t && !t.private;
  const said = x => x.name + (x.trouble ? ' (doesn’t work)' : !x.on ? ' (off)' : x.badge ? ' (' + x.badge + ')' : ''), all = exts.map(x => ({ x, label: said(x), off: !can(x) }));
  const got = await theseus.popup([...all.map(({ label, off }) => ({ label, off })), {}, { label: 'Manage extensions…' }], r.x, r.bottom), one = all.find(a => a.label === got);
  if (got === 'Manage extensions…') openChanges('exts');
  else if (one) theseus.tell({ do: 'ext', what: 'press', v: one.x.id, x: Math.min(r.x, $('hole').getBoundingClientRect().x), y: r.y, w: r.width, h: r.height });
};
// The list of extensions comes by itself, not with the state. And a feature may bring a button of its own.
theseus.watch(look); document.addEventListener('extensions', look); { const o = new MutationObserver(look); for (const n of ['side', 'bar']) if ($(n)) o.observe($(n), { childList: true, subtree: true, attributes: true, attributeFilter: ['aria-label', 'title'] }); }
