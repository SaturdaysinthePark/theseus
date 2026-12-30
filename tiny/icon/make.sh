#!/bin/bash
# Packs Theseus.icns from painting/. With "draw" the pictures are drawn anew first, from icon.html with Chrome, which only works here on that file.
# The two large ones are JPEG 2000: as PNG the painting would make the icon four times as big, and nobody could tell the difference.
set -eu; cd "$(dirname "$0")"; t=$(mktemp -d); p=painting
if [ "${1:-}" = draw ]; then
  "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --headless=new --user-data-dir="$t/c" --allow-file-access-from-files --default-background-color=00000000 --window-size=1024,1024 --hide-scrollbars --virtual-time-budget=3000 --screenshot="$t/b.png" "file://$PWD/$p/icon.html" 2>/dev/null
  for z in 16 32 64 128; do sips -z $z $z "$t/b.png" --out $p/$z.png >/dev/null; done
  for z in 256 512; do sips -z $z $z "$t/b.png" --out "$t/$z.png" >/dev/null; sips -s format jp2 -s formatOptions 50 "$t/$z.png" --out $p/$z.jp2 >/dev/null; done
fi
# The smallest size has a format of its own, which only iconutil makes.
mkdir "$t/i.iconset"; cp $p/16.png "$t/i.iconset/icon_16x16.png"; iconutil -c icns "$t/i.iconset" -o "$t/16.icns"
node -e '
const fs = require("fs"), b = fs.readFileSync(process.argv[1]), part = (t, d) => { const h = Buffer.alloc(8); h.write(t, "latin1"); h.writeUInt32BE(d.length + 8, 4); return Buffer.concat([h, d]); };
let small; for (let o = 8; o < b.length; o += b.readUInt32BE(o + 4)) if (b.toString("latin1", o, o + 4) === "ic04") small = b.subarray(o + 8, o + b.readUInt32BE(o + 4));
const all = [part("ic04", small), ...[["ic11", "32.png"], ["ic12", "64.png"], ["ic07", "128.png"], ["ic13", "256.jp2"], ["ic14", "512.jp2"]].map(([t, f]) => part(t, fs.readFileSync(`painting/${f}`)))];
fs.writeFileSync("Theseus.icns", part("icns", Buffer.concat(all)));' "$t/16.icns"
rm -rf "$t"; ls -l Theseus.icns | awk '{print $5, $9}'
