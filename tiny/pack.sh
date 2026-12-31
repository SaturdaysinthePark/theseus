#!/bin/bash
# Puts the interface and all built-in features into one packed file: tiny/pack.sh TO. The app unpacks it at the start in less than a thousandth of a second (`shipped` in pkg/tiny/more.h).
# Each file is `name length` on a line and then its bytes, in the order of the names, so the same files always make the same pack.
set -euo pipefail; to=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); cd "$(dirname "$0")"; plain=$(mktemp)
{ printf '%s\n' face.html private.js gather.js lists.js look.js room.js; find builtin texts -type f ! -name '.*' | LC_ALL=C sort; } | while read -r f; do printf '%s %s\n' "$f" "$(stat -f %z "$f")"; cat "$f"; done > "$plain"
compression_tool -encode -a lzfse -i "$plain" -o "$to"; compression_tool -decode -a lzfse -i "$to" | cmp - "$plain"; rm -f "$plain"
