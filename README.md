<img src="docs/icon.png" width="96" alt="The Theseus icon: a half-built rocket on blueprint paper">

# Theseus

A tiny Mac browser that you change by asking. Tell the chat what you want, such as "put my tabs across the top" or "give me a home screen with a clock", and it builds that into the browser while you use it.

**[Download Theseus for Mac](https://github.com/SaturdaysinthePark/theseus/releases/latest/download/Theseus.zip)** (Apple silicon, macOS 15 or later)

![Theseus showing a Wikipedia page, with the chat answering a question about it](docs/theseus.jpg)

## What it does

- **Builds features when you ask.** Each one is tested out of sight first, asks your permission for what it needs, and can be switched off or removed in Settings.
- **Keeps small apps apart.** A widget, timer or list that it builds gets a room of its own: it can't see your tabs, chats or other features, and reaches only the sites you allow.
- **Answers about the page you're on**, however long it is, compares your open tabs in a table, and can find things in pages you read before. Press ⌘T, type, and ⌘Return asks the chat.
- **Uses pages for you.** It can click, type and work through long lists, even in the background. It checks with you before anything that looks like sending, buying or deleting.
- **Remembers what you read.** ⌘T and the history find pages by the words in them. All of that stays on your Mac, encrypted, and leaves out private tabs, sign-in pages and banks it recognises.
- **Comes with what a browser needs:** tabs down the side, split view, reading mode, ad and tracker blocking with a view of who was stopped, saved passwords in your Mac's Keychain with a check for reused ones, tabs that sleep or sort themselves by topic, floating video, developer tools, and import from Arc, Chrome, Dia, Brave and Edge. You can change these by asking too.
- **Stays small.** It takes about 3.4 MB (the ad-block lists it fetches need more), because pages are shown by WebKit, which is already part of macOS. The app itself is written in [Blood](https://github.com/anomalyco/blood), with a little Objective-C to reach WebKit.

## Opening it the first time

This early version isn't signed with an Apple developer account, so macOS stops it the first time.

1. Unzip the download and move **Theseus** to your Applications folder.
2. Open it. macOS says it can't check the app. Choose **Done**.
3. Go to **System Settings → Privacy & Security**, scroll down, and choose **Open Anyway** next to Theseus.

Only do this if you downloaded it from this page. Each release lists a checksum that you can compare.

## The chat needs a model

The first start helps you to connect one, and **Settings → Models** has them all:

- [Claude Code](https://claude.com/claude-code), if it's installed and signed in on your Mac
- your ChatGPT plan, through OpenAI's sign-in for open source apps (new, and little tested so far)
- an API key for Claude, OpenAI, Gemini or OpenRouter
- a model on your own Mac, through Ollama or LM Studio

You can use one model for chatting and another for building.

Without one, Theseus still works as a normal browser. What you ask, the page it's about if needed, and the site names of your open tabs (never private ones) go to the model you chose. **Settings → Privacy → Keep it on this Mac** allows only models that run on your own Mac.

## Please know

This is an early version (0.1.3), and nobody outside the project has reviewed its security. **Don't use it for banking or other sensitive accounts yet.** Only add features that you asked for yourself. Small apps are kept apart, but features that change the browser itself share one space, and can see things like the names of your open tabs. It has no automatic updates, Chrome extensions or passkeys.

## Building it yourself

You need a Mac with Apple silicon, Xcode's command line tools, and Blood 0.0.21.

```bash
mkdir -p out && blood build tiny.main --opt z --lto full -o out/tiny
tiny/app.sh Theseus io.github.saturdaysinthepark.theseus
```

The tests drive the real app, and need Node 22 or later:

```bash
for t in test features basics more web attack room rooms kept reading many reach plan hello three; do node tiny/$t.mjs; done
```

`node tiny/evals.mjs` checks how well the chat understands people, with a real model. It uses a little of your plan.

## Licence

MIT. Some small parts are adapted from [Search](https://github.com/driceroland/Search); see [CREDITS](tiny/CREDITS.md).
