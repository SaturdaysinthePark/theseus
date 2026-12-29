#!/bin/bash
# Packs Theseus.icns from clay/, and draws the other icon people can choose with Chrome, which only works here on that file.
# The pictures go in as they are: iconutil would unpack their colours and make the file four times as big. It only makes the smallest size, which has its own format.
set -eu; cd "$(dirname "$0")"; t=$(mktemp -d); mkdir "$t/i.iconset"; cp clay/16.png "$t/i.iconset/icon_16x16.png"; iconutil -c icns "$t/i.iconset" -o "$t/16.icns"
node -e '
const fs = require("fs"), b = fs.readFileSync(process.argv[1]), part = (t, d) => { const h = Buffer.alloc(8); h.write(t, "latin1"); h.writeUInt32BE(d.length + 8, 4); return Buffer.concat([h, d]); };
let small; for (let o = 8; o < b.length; o += b.readUInt32BE(o + 4)) if (b.toString("latin1", o, o + 4) === "ic04") small = b.subarray(o + 8, o + b.readUInt32BE(o + 4));
const all = [part("ic04", small), ...[["ic11", 32], ["ic12", 64], ["ic07", 128], ["ic13", 256], ["ic14", 512]].map(([t, s]) => part(t, fs.readFileSync(`clay/${s}.png`)))];
fs.writeFileSync("Theseus.icns", part("icns", Buffer.concat(all)));' "$t/16.icns"
cp clay/256.png choices/clay.png
for f in choices/*.svg; do "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --headless=new --user-data-dir="$t/c" --default-background-color=00000000 --window-size=1024,1024 --hide-scrollbars --screenshot="$t/b.png" "file://$PWD/$f" 2>/dev/null; sips -z 512 512 "$t/b.png" --out "${f%.svg}.png" >/dev/null; done
rm -rf "$t"
