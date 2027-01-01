#!/bin/bash
# One-line install: downloads the newest Downhill.pkg, checks Apple's notarization and opens it in Installer.
#   curl -fsSL https://raw.githubusercontent.com/au12/downhill/main/get.sh | bash
set -euo pipefail
if [[ "$(uname -s)" != Darwin || "$(sysctl -n hw.optional.arm64 2>/dev/null || echo 0)" != 1 ]]; then
    echo "Downhill needs a Mac with Apple silicon (M1 or later)." >&2
    exit 1
fi
if [[ "$(sw_vers -productVersion | cut -d. -f1)" -lt 14 ]]; then
    echo "Downhill needs macOS 14 or later." >&2
    exit 1
fi
pkg="$HOME/Downloads/Downhill.pkg"
echo "Downloading Downhill to your Downloads folder…"
curl -fL --progress-bar -o "$pkg" https://github.com/au12/downhill/releases/latest/download/Downhill.pkg
if ! spctl --assess --type install "$pkg"; then
    rm -f "$pkg"
    echo "The download isn't the signed installer, so it was deleted. Try again." >&2
    exit 1
fi
echo "Opening the installer"
open "$pkg"
