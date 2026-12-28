#!/bin/bash
# Draws Theseus.icns from icon.svg, and the icons that people can choose, with Chrome, which only works here on these files.
set -eu; cd "$(dirname "$0")"; t=$(mktemp -d); mkdir "$t/i.iconset"
draw() { "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --headless=new --user-data-dir="$t/c" --default-background-color=00000000 --window-size=1024,1024 --hide-scrollbars --screenshot="$2" "file://$PWD/$1" 2>/dev/null; }
draw icon.svg "$t/a.png"; for f in choices/*.svg; do draw "$f" "$t/b.png"; sips -z 512 512 "$t/b.png" --out "${f%.svg}.png" >/dev/null; done
for s in 16 32 128 256 512; do sips -z $s $s "$t/a.png" --out "$t/i.iconset/icon_${s}x$s.png" >/dev/null; d=$((s*2)); sips -z $d $d "$t/a.png" --out "$t/i.iconset/icon_${s}x$s@2x.png" >/dev/null; done
iconutil -c icns "$t/i.iconset" -o Theseus.icns; [ $# -gt 0 ] && cp "$t/a.png" "$1"; rm -rf "$t"
