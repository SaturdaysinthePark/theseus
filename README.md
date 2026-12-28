<img src="docs/icon.png" width="96" alt="The Theseus icon: a half-built rocket on blueprint paper">

# Theseus

A tiny Mac browser that you change by asking. Tell the chat what you want, such as "put my tabs across the top" or "give me a home screen with a clock", and it builds that into the browser while you use it.

**[Download Theseus for Mac](https://github.com/SaturdaysinthePark/theseus/releases/latest/download/Theseus.zip)** (Apple silicon, macOS 15 or later)

![Theseus showing a Wikipedia page, with the chat answering a question about it](docs/theseus.jpg)

## What it does

- **Builds features when you ask.** Each one is tested out of sight first, asks your permission for what it needs, and can be switched off or removed in Settings.
- **Answers about the page you're on**, and can click and type for you. It checks with you before anything that looks like sending, buying or deleting.
- **Comes with what a browser needs:** tabs down the side, split view, reading mode, ad blocking, saved passwords in your Mac's Keychain, sleeping tabs, floating video, developer tools, and import from Arc, Chrome, Dia, Brave and Edge. You can change these by asking too.
- **Stays small.** It takes about 4 MB, because pages are shown by WebKit, which is already part of macOS. The app itself is written in [Blood](https://github.com/anomalyco/blood), with a little Objective-C to reach WebKit.

## Opening it the first time

This early version isn't signed with an Apple developer account, so macOS stops it the first time.

1. Unzip the download and move **Theseus** to your Applications folder.
2. Open it. macOS says it can't check the app. Choose **Done**.
3. Go to **System Settings → Privacy & Security**, scroll down, and choose **Open Anyway** next to Theseus.

Only do this if you downloaded it from this page. Each release lists a checksum that you can compare.

## The chat needs a model

Choose one in **Settings → Models**:

- [Claude Code](https://claude.com/claude-code), if it's installed and signed in on your Mac
- an API key for Claude, OpenAI, Gemini or OpenRouter
- a model on your own Mac, through Ollama or LM Studio

You can use one model for chatting and another for building.

Without one, Theseus still works as a normal browser. What you ask, and the page it's about if needed, goes to the model you chose.

## Please know

This is an early version (0.1.1), and nobody outside the project has reviewed its security. **Don't use it for banking or other sensitive accounts yet.** Only add features that you asked for yourself. It has no automatic updates, Chrome extensions or passkeys.

## Building it yourself

You need a Mac with Apple silicon, Xcode's command line tools, and Blood 0.0.21.

```bash
mkdir -p out && blood build tiny.main -o out/tiny
tiny/app.sh Theseus io.github.saturdaysinthepark.theseus
```

The tests drive the real app, and need Node 22 or later:

```bash
for t in test features basics more web attack; do node tiny/$t.mjs; done
```

## Licence

MIT. Some small parts are adapted from [Search](https://github.com/driceroland/Search); see [CREDITS](tiny/CREDITS.md).
