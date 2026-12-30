#!/bin/bash
# Makes the Theseus.dmg that people download, and the Theseus.zip that updates come from: built, signed, looked over by Apple, and with Apple's ticket in it. It publishes nothing.
# Once on this Mac: a "Developer ID Application" certificate in the Keychain, and the name and password for Apple's check, which
# "xcrun notarytool store-credentials theseus" asks for and keeps in the Keychain too. None of that is ever in this folder.
set -eu; cd "$(dirname "$0")/.."; version=$(cat tiny/version); app=out/Theseus.app; zip=out/release/Theseus.zip
say() { echo "$*" >&2; }
found=$(security find-identity -v -p codesigning | sed -n 's/.*"\(Developer ID Application: .*\)"/\1/p' | sort -u)
SIGN=${SIGN:-$found}; [ -n "$SIGN" ] || { say "There is no Developer ID Application certificate in the Keychain yet."; exit 1; }
[ "$(echo "$SIGN" | wc -l)" -eq 1 ] || { say "There are several certificates. Choose one with SIGN=\"…\":"; say "$SIGN"; exit 1; }
xcrun notarytool history --keychain-profile theseus >/dev/null 2>&1 || { say "Apple's check can't be reached with the profile \"theseus\". Run: xcrun notarytool store-credentials theseus"; exit 1; }
[ -z "$(git status --porcelain -- pkg/tiny tiny)" ] || { say "Commit pkg/tiny and tiny first, so that it is known what is in this version."; exit 1; }
export PATH="$HOME/.blood/bin:$PATH" SIGN; tiny/build.sh; tiny/app.sh Theseus io.github.saturdaysinthepark.theseus
mkdir -p out/release; rm -f "$zip"; ditto -c -k --keepParent "$app" "$zip"
said=$(xcrun notarytool submit "$zip" --keychain-profile theseus --wait --output-format json); id=$(echo "$said" | plutil -extract id raw -o - -); state=$(echo "$said" | plutil -extract status raw -o - -)
[ "$state" = Accepted ] || { say "Apple said: $state"; xcrun notarytool log "$id" --keychain-profile theseus >&2; exit 1; }
xcrun stapler staple "$app"; spctl --assess --type execute --verbose=2 "$app"; rm -f "$zip"; ditto -c -k --keepParent "$app" "$zip"
tiny/dmg.sh "$app" out/release/Theseus.dmg
say "Theseus $version is ready: $zip, $(stat -f %z "$zip") bytes"; shasum -a 256 "$zip" out/release/Theseus.dmg
