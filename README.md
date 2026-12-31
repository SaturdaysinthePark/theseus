<img src="docs/icon.png" width="96" alt="The Theseus icon: a white spiral on a painting of fire by Turner">

# Theseus

A tiny Mac browser that you change by asking. Tell the chat what you want, such as "put my tabs across the top" or "give me a home screen with a clock", and it builds that into the browser while you use it.

**[Download Theseus for Mac](https://github.com/SaturdaysinthePark/theseus/releases/latest/download/Theseus.dmg)** (Apple silicon, macOS 15 or later)

![Theseus showing a Wikipedia page, with the chat answering a question about it](docs/theseus.jpg)

## What it does

- **Builds features when you ask.** Each one is tested out of sight first, asks your permission for what it needs, and can be switched off or removed in Settings.
- **Keeps small apps apart.** A widget, timer or list that it builds gets a room of its own: it can't see your tabs, chats or other features, and reaches only the sites you allow.
- **Answers right where you click.** Right-click a picture, marked words, a link or any part of a page to ask about it, search for it or hide it.
- **Answers about the page you're on**, however long it is, compares your open tabs in a table, and can find things in pages you read before. Press ⌘T, type, and ⌘Return asks the chat.
- **Uses pages for you.** It can click, type and work through long lists, even in the background. It checks with you before anything that looks like sending, buying or deleting.
- **Remembers what you read.** ⌘T and the history find pages by the words in them. All of that stays on your Mac, encrypted, and leaves out private tabs, sign-in pages and banks it recognises.
- **Has commands.** Type `/` in the chat to see them all, and make your own.
- **Has setups.** Keep different looks and features apart, and switch between them. Original is always there: Theseus as it came.
- **Shows pages together.** Drag a tab over the page, and the others move aside while you do. Up to eight can stand side by side, and the chat can read all of them.
- **Runs browser extensions** from the Chrome Web Store and Firefox Add-ons, on macOS 15.4 or later. Not every extension works.
- **Has spaces.** Each has its own tabs, groups and pins, with an icon at the foot of the sidebar and ⌃1 to ⌃9. Arc's spaces come over as spaces.
- **Has several windows.** Drag tabs, whole groups or pages from one to the other, or out onto the desktop. Private windows say so in a place that no theme can change.
- **Puts widgets where you want them:** in the sidebar, at a corner of the page, in a tab, the panel or a window of their own.
- **Can say why a page doesn't work.** Ask, and it looks at the page's network, console and elements. Tokens and addresses are cut out before a model sees anything.
- **Comes with what a browser needs:** tabs down the side, split view, reading mode, ad and tracker blocking with a view of who was stopped, saved passwords in your Mac's Keychain with a check for reused ones, tabs that sleep or sort themselves by topic, floating video, developer tools, and import from Arc, Chrome, Dia, Brave, Edge, Firefox, Zen, Vivaldi and Opera, and from the file that Safari exports. You can change these by asking too.
- **Stays small.** It takes about 2.5 MB (the ad-block lists it fetches need more), because pages are shown by WebKit, which is already part of macOS. The app itself is written in [Blood](https://github.com/anomalyco/blood), with a little Objective-C to reach WebKit.

## Installing it

Unzip the download, move **Theseus** to your Applications folder and open it. It's signed with an Apple Developer ID and was checked by Apple.

From 0.2.2 on it can update itself: **Theseus → Check for Updates…**, or once a day by itself, which you can switch off in Settings. It always asks before it installs anything. If you have an older version, download this one once by hand.

## The chat needs a model

The first start helps you to connect one, and **Settings → Models** has them all:

- [Claude Code](https://claude.com/claude-code), if it's installed and signed in on your Mac
- your ChatGPT plan, through OpenAI's sign-in for open source apps (new, and little tested so far)
- GitHub Copilot, which also has a free plan with a monthly limit. Theseus gets GitHub's own program for it, about 175 MB, when you choose it. It suits small and middling features; how well they turn out varies more than with Claude
- an API key for Claude, OpenAI, Gemini or OpenRouter
- free models through OpenRouter, with one click and no card. There's a daily limit, some may learn from what you send, and how well they build is little tested
- a model on your own Mac, through Ollama or LM Studio

You can use one model for chatting and another for building.

Without one, Theseus still works as a normal browser. What you ask, the page it's about if needed, and the site names of your open tabs (never private ones) go to the model you chose. **Settings → Privacy → Keep it on this Mac** allows only models that run on your own Mac.

## Please know

This is a beta (0.4.0), and nobody outside the project has reviewed its security. **Don't use it for banking or other sensitive accounts yet.** Only add features that you asked for yourself. Small apps are kept apart, but features that change the browser itself share one space, and can see things like the names of your open tabs. It has no passkeys.

## Building it yourself

You need a Mac with Apple silicon, Xcode's command line tools, and Blood 0.0.28 (`blood toolchain install 0.0.28`).

```bash
tiny/build.sh
tiny/app.sh Theseus io.github.saturdaysinthepark.theseus
```

The tests drive the real app without showing it, and need Node 22 or later:

```bash
tiny/all.sh
```

`node tiny/evals.mjs` checks how well the chat understands people, with a real model. It uses a little of your plan.

## Licence

MIT. Some small parts are adapted from [Search](https://github.com/driceroland/Search); see [CREDITS](tiny/CREDITS.md).
