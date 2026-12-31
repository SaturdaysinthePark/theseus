// Opens the small Theseus with data of its own, and talks to it through its test channel.
import { spawn } from 'node:child_process'; import { existsSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs'; import { tmpdir } from 'node:os'; import { join, resolve } from 'node:path';
export const root = resolve(import.meta.dirname, '..'), sleep = ms => new Promise(r => setTimeout(r, ms));
export function open(args = [], { data, env = {}, hello = false } = {}) {
  const own = !data; data ??= mkdtempSync(join(tmpdir(), 'tiny-')); if (!hello && !existsSync(join(data, 'settings.json'))) writeFileSync(join(data, 'settings.json'), '{"hello":"done"}'); const app = spawn(process.env.TINY_PACKED ?? join(root, 'out/tiny'), args, { env: { ...process.env, TINY_TEST: '1', TINY_DATA: data, ...!process.env.TINY_PACKED && { TINY_FACE: join(root, 'tiny/face.html') }, TINY_STILL: '1', ...env }, stdio: ['pipe', 'pipe', 'inherit'] }); let out = '', all = '', gone = false; app.stdout.on('data', d => { out += d; if (/answer/.test(d)) all = (all + d).slice(-20000); }); app.on('exit', () => { gone = true; });
  let turn = Promise.resolve(); const line = l => app.stdin.write((typeof l === 'string' ? l : JSON.stringify(l)) + '\n'), read = async (re, ms = 6000) => { for (const end = Date.now() + ms; Date.now() < end && !gone;) { const m = out.match(re); if (m) return m[1]; await sleep(15); } return ''; };
  const w = { app, data, line, // Empty for a moment while the interface starts anew, so it is asked again.
    state: async () => { for (let i = 0; i < 60 && !gone; i++) { out = ''; line('state'); const s = await read(/^state (.*)\n/m); if (s) return JSON.parse(s); await sleep(50); } return {}; }, // One question at a time, as answers don't say which question they belong to.
    js: (id, v) => turn = turn.then(() => w.js_(id, v)), js_: async (id, v) => { out = ''; line({ do: 'js', id, tag: 'debug', v }); return read(/^answer ([^\n]*)$/m, 20000); },
    // The part of the window that features can't enter.
    alone: v => turn = turn.then(async () => { out = ''; line({ do: 'private?', v }); return read(/^answer ([^\n]*)$/m, 20000); }),
    // All answers so far.
    heard: () => all,
    // Which view has the keyboard: 1 is the interface.
    holds: () => turn = turn.then(async () => { out = ''; line({ do: 'holds' }); return read(/^answer ([^\n]*)$/m); }),
    // The whole window as it looks: the colours at some points, and a picture of it when a file is named.
    whole: (at = [], v = '') => turn = turn.then(async () => { out = ''; line({ do: 'whole', at, v }); return read(/^answer ([^\n]*)$/m, 15000); }),
    // How solid the window is at a point, 0 to 255.
    solid: async (x, y) => { out = ''; line({ do: 'solid', x, y }); return read(/^answer ([^\n]*)$/m); },
    until: async (f, ms = 15000) => { for (const end = Date.now() + ms; Date.now() < end && !gone;) { const s = await w.state(); if (f(s)) return s; await sleep(80); } return null; }, say: text => line({ do: 'js', id: 1, v: `send(${JSON.stringify(text)})` }),
    gone: () => gone, close: async (keep = false) => { if (!gone) app.stdin.end(); for (let i = 0; i < 40 && !gone; i++) await sleep(50); if (!gone) app.kill(); if (own && !keep) rmSync(data, { recursive: true, force: true }); } };
  return w;
}
