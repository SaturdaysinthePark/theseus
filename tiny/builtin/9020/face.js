// The right-click menu of pages, from top to bottom. '-' is a line. A name such as 'CopyLink' is what the Mac itself offers there, and is left out where
// it has no use. {label, on, icon, run} is one of our own: on says what has to be under the mouse (link, cleanlink, image, selection, plain for none of
// these), and run gets {link, cleanlink, image, video, selection, url}. 'features' is where lines of other features go, 'rest' whatever else the Mac has.
const front = () => theseus.state.tabs.find(t => t.id === theseus.state.active), ENGINES = { google: 'Google', bing: 'Bing', kagi: 'Kagi', duckduckgo: 'DuckDuckGo' }, fresh = (v, more = {}) => theseus.tell({ do: 'open', v, behind: true, private: !!front()?.private, by: theseus.state.active, ...more });
// Google looks for a picture by its address. One that has none of its own, or is behind a sign-in, can still be asked about in the chat.
const lens = u => fresh('https://lens.google.com/uploadbyurl?url=' + encodeURIComponent(u.image), { behind: false });
const hide = async u => { const p = await pointAt(u); if (p?.sel && globalThis.hideThis) hideThis(p.url, p.sel, p.label); };
const menu = () => theseus.contextMenu([
  { label: 'Open Link in New Tab', on: 'link', icon: 'plus.square.on.square', run: u => fresh(u.link) },
  { label: 'Open Link in Split View', on: 'link', icon: 'rectangle.split.2x1', run: u => globalThis.openBeside ? openBeside(u.link) : fresh(u.link) },
  { label: 'Open Link in Private Tab', on: 'link', icon: 'hand.raised', run: u => theseus.tell({ do: 'open', v: u.link, private: true }) },
  '-', 'DownloadLinkedFile', 'CopyLink', { label: 'Copy Clean Link', on: 'cleanlink', icon: 'link', run: u => theseus.copy(u.cleanlink) }, { label: 'Summarise Link', on: 'weblink', icon: 'text.alignleft', run: u => askNow({ kind: 'link', url: u.link }, 'Sum this page up', 'ask') },
  '-', { label: 'Open Image in New Tab', on: 'image', icon: 'photo', run: u => fresh(u.image) }, 'DownloadImage', 'CopyImage', { label: 'Copy Text From Image', on: 'image', icon: 'text.viewfinder', run: u => pointAt(u, { copy: true }) },
  { label: 'Search Google for This Image', on: 'webimage', icon: 'magnifyingglass', run: lens }, { label: 'Ask About This Image…', on: 'image', icon: 'text.bubble', run: u => askHere(u) },
  '-', 'Copy', { label: 'Ask About “{selection}”', on: 'selection', icon: 'text.bubble', run: u => askHere(u) }, { label: 'Explain', on: 'selection', icon: 'lightbulb', run: u => askNow({ kind: 'text', text: u.selection, url: u.url }, 'Explain this in plain words', 'ask') }, { label: `Search ${ENGINES[setting('search')] ?? 'the Web'} for “{selection}”`, on: 'selection', icon: 'magnifyingglass', run: u => fresh(u.selection.trim().replace(/\s+/g, ' ').slice(0, 300) + ' ', { behind: false }) },
  '-', 'GoBack', 'GoForward', 'Reload', '-', { label: 'Ask About This…', on: 'bare', icon: 'text.bubble', run: u => askHere(u) }, { label: 'Hide This', on: 'part', icon: 'eye.slash', run: hide }, '-', 'features', '-', 'ShareMenu', '-', 'rest', '-', 'InspectElement',
  { hide: ['OpenLink', 'OpenLinkInNewWindow', 'OpenImageInNewWindow', 'OpenFrameInNewWindow', 'OpenMediaInNewWindow', 'SearchWeb'] }]);
let engine = null; theseus.watch(() => { if (engine !== setting('search')) { engine = setting('search'); menu(); } });
