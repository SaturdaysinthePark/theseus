// The list itself is shown by the browser, where features can't read it.
const list = () => { const l = el('div'); l.id = 'list'; theseus.lift(l); document.dispatchEvent(new Event('theseus:history')); };
theseus.keys('cmd+y', () => over === 'feature' ? theseus.lift() : list()); theseus.command('show history', 'opens the pages they were on', list);
