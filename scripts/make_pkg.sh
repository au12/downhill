#!/bin/bash
# Packs build/Downhill.app into dist/Downhill.pkg, a standard macOS installer.
# CI sets SIGN_IDENTITY="Developer ID Installer: …" to sign it.
set -euo pipefail
cd "$(dirname "$0")/.."
app="build/Downhill.app"
[[ -d "$app" ]] || { echo "Run ./scripts/build.sh first" >&2; exit 1; }
version="$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' "$app/Contents/Info.plist")"
work="build/pkg"
rm -rf "$work"
mkdir -p "$work/root/Applications" "$work/packages" dist
ditto "$app" "$work/root/Applications/Downhill.app"
chmod 755 pkg/scripts/*

# Never let Installer "relocate" the app onto some other copy with the same bundle ID.
pkgbuild --analyze --root "$work/root" "$work/app.plist" >/dev/null
/usr/libexec/PlistBuddy -c "Set :0:BundleIsRelocatable false" "$work/app.plist"
pkgbuild --quiet --root "$work/root" --component-plist "$work/app.plist" --identifier com.au12.downhill.app \
    --version "$version" --install-location / --ownership recommended --scripts pkg/scripts "$work/packages/DownhillApp.pkg"

sed "s/__VERSION__/$version/g" pkg/Distribution.xml > "$work/Distribution.xml"
sign=()
if [[ -n "${SIGN_IDENTITY:-}" ]]; then
    sign=(--sign "$SIGN_IDENTITY")
    if [[ -n "${APPLE_SIGN_KEYCHAIN:-}" ]]; then sign+=(--keychain "$APPLE_SIGN_KEYCHAIN"); fi
fi
productbuild --quiet --distribution "$work/Distribution.xml" --resources pkg/resources \
    --package-path "$work/packages" --version "$version" "${sign[@]+"${sign[@]}"}" dist/Downhill.pkg
echo "dist/Downhill.pkg ($version)"
