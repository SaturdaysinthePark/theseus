#!/bin/bash
# Every test, two suites at a time (SIDE=4 for four) and behind everything else, as somebody may be working on this Mac: tiny/all.sh [folder for what they said]
cd "$(dirname "$0")/.." || exit 1; out=${1:-$(mktemp -d)}; mkdir -p "$out"; rm -f "$out"/*.txt
if pgrep -f 'node tiny/[a-z]*\.mjs' >/dev/null; then echo "tests are running already"; exit 1; fi
one() { set -- $1; for turn in $(seq 1 60); do [ "$(sysctl -n vm.loadavg | awk '{print int($2)}')" -lt 24 ] && break; sleep 2; done; f="$out/$1${2:-}.txt"; nice -n 10 perl -e 'alarm 150; exec @ARGV' node "tiny/$1.mjs" $2 > "$f" 2>&1; echo "$1${2:+ $2}: $(grep -c '^ok' "$f") ok, $(tail -1 "$f" | cut -c1-80)"; grep FAIL "$f" | cut -c1-260; }
export -f one; export out
printf '%s\n' test usage slash split drag point notes copilot update basics features more side pops ext web rooms room attack mine easy kept hello reach reading plan three 'many leave' 'many away' 'many trap1' 'many trap2' 'many trap3' 'many list' | xargs -P "${SIDE:-2}" -I {} bash -c 'one "{}"'
echo "= all in all: $(cat "$out"/*.txt | grep -c '^ok') ok, $(cat "$out"/*.txt | grep -c '^FAIL') failed"
