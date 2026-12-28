// What a page says, without what stands around it: menus, footers, buttons and hidden parts. Runs beside the page's own scripts.
// Headings are marked with #, lists with -, and tables come as rows, so that a reader sees how it hangs together.
const NOT = 'script,style,noscript,template,svg,canvas,iframe,object,embed,nav,footer,button,input,textarea,select,dialog:not([open]),[role=navigation],[role=contentinfo],[role=search],[role=menu],[role=menubar],[role=toolbar],[hidden],[aria-hidden=true],[role=doc-endnotes],.references,.reflist,.navbox,.mw-editsection', BLOCK = new Set('P DIV SECTION ARTICLE MAIN HEADER ASIDE UL OL DL DT DD FIGURE FIGCAPTION BLOCKQUOTE TABLE TR FORM FIELDSET DETAILS SUMMARY ADDRESS HR'.split(' '));
const size = e => e.textContent.length, linked = e => { let n = 0; for (const a of e.querySelectorAll('a')) n += a.textContent.length; return n / Math.max(1, size(e)); };
function words(root, whole) {
  const out = []; let line = '', stop = performance.now() + 900; const end = () => { const l = line.replace(/[ \t\u00a0]+/g, ' ').trim(); line = ''; if (l && l !== '-' && !/^#+$/.test(l) && l !== out[out.length - 1]) out.push(l); };
  const walk = n => { if (performance.now() > stop) return; if (n.nodeType === 3) { line += n.data.replace(/\s+/g, ' '); return; } if (n.nodeType !== 1) return; const t = n.nodeName; if (t === 'BR') return end(); if (n.matches(NOT)) return; if (n.checkVisibility && !n.checkVisibility() && t !== 'DETAILS' && getComputedStyle(n).display !== 'contents') return;
    // What stands at the side and is mostly links leads elsewhere. So does the head of the whole page.
    if (!whole && (t === 'ASIDE' && linked(n) > .5 || t === 'HEADER' && !n.closest('article,main'))) return; if (t === 'SUP' && /^\s*\[[^\]]{1,12}\]\s*$/.test(n.textContent)) return;
    if (/^H[1-6]$/.test(t)) { end(); line = '#'.repeat(+t[1]) + ' ' + n.textContent.replace(/\s+/g, ' ').trim(); return end(); } if (t === 'PRE') { end(); out.push(n.innerText.slice(0, 20000)); return; }
    if (t === 'TR' && !n.querySelector('table')) { end(); line = [...n.children].map(c => c.innerText?.replace(/\s+/g, ' ').trim() ?? '').join(' | ').replace(/^[ |]+$/, ''); return end(); } if (t === 'LI') { end(); line = '- '; } const block = BLOCK.has(t); if (block && t !== 'LI' && line !== '- ') end(); for (const c of (n.shadowRoot ?? n).childNodes) walk(c); if (t === 'SLOT') for (const c of n.assignedNodes()) walk(c); if (block || t === 'LI') end(); else if (t === 'TD' || t === 'A') line += ' '; };
  walk(root); end(); return out.join('\n');
}
const body = document.body, all = body?.innerText ?? '', mains = [...document.querySelectorAll('main,[role=main],article')].filter(e => !e.parentElement?.closest('main,[role=main],article')), main = mains.sort((a, b) => size(b) - size(a))[0];
let text = body ? words(body) : ''; if (main) { const m = words(main); if (m.length > 1500 || m.length > text.length * .4) text = m; }
// Pages that are all menu, or built in some odd way, are told as they look.
if (text.length < 200 || text.length < all.length * .08) text = all;
return JSON.stringify({ picked: String(getSelection()).slice(0, 6000), title: document.title.slice(0, 300), text: text.slice(0, 600000), seen: all.length });
