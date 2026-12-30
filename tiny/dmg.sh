#!/bin/bash
# Puts a signed Theseus.app into a disk image, with an arrow to Applications: tiny/dmg.sh APP OUT.dmg. With SIGN="Developer ID Application: …"
# the image is signed too, and Apple looks it over. People download this one; Theseus updates itself from Theseus.zip.
# How the window looks is in tiny/dmg: back.tiff is drawn by back.swift, and DS_Store was written by layout.py (pip: ds_store, mac_alias).
set -eu; cd "$(dirname "$0")/.."; app=$1; dmg=$2; stage=$(mktemp -d); trap 'rm -rf "$stage"' EXIT
mkdir "$stage/.background"; ditto "$app" "$stage/Theseus.app"; ln -s /Applications "$stage/Applications"; cp tiny/dmg/back.tiff "$stage/.background/"; cp tiny/dmg/DS_Store "$stage/.DS_Store"
rm -f "$dmg"; hdiutil create -quiet -srcfolder "$stage" -volname Theseus -fs HFS+ -format ULMO "$dmg"
[ -n "${SIGN:-}" ] || { echo "made $dmg, not signed" >&2; exit 0; }
codesign --force --timestamp --sign "$SIGN" "$dmg"; said=$(xcrun notarytool submit "$dmg" --keychain-profile theseus --wait --output-format json); state=$(echo "$said" | plutil -extract status raw -o - -)
[ "$state" = Accepted ] || { echo "Apple said of the disk image: $state" >&2; exit 1; }
xcrun stapler staple -q "$dmg"; spctl --assess --type open --context context:primary-signature --verbose=2 "$dmg"; echo "made $dmg, $(stat -f %z "$dmg") bytes" >&2
