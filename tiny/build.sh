#!/bin/bash
# Builds Theseus into out/tiny: tiny/build.sh, or checks it: tiny/build.sh check, or tries its small tests: tiny/build.sh test [-k nonsense --seeds 200]
# Theseus has a Blood version of its own, in tiny/blood. The other packages here keep theirs, so it is built from a small copy without them.
set -euo pipefail; cd "$(dirname "$0")/.."; root=$PWD; v=$(cat tiny/blood); blood=${BLOOD:-$HOME/.blood/toolchains/v$v/blood}
[ -x "$blood" ] || { echo "Blood $v is missing: blood toolchain install $v"; exit 1; }
ws=out/blood; mkdir -p $ws/pkg out; rsync -a --delete pkg/tiny/ $ws/pkg/tiny/; printf 'Workspace {\n    members: ["pkg/*"]\n    toolchain: "%s"\n}\n' "$v" > $ws/workspace.blood; cd $ws
case ${1:-} in check|test) what=$1; shift; exec "$blood" $what pkg/tiny "$@" ;; *) exec "$blood" build tiny.main --opt z --lto full -o "$root/out/tiny" ;; esac
