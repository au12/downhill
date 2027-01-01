#!/bin/bash
# From a copy of the source: builds the game and its installer, then opens the installer.
# To just play, download Downhill.pkg from the newest release instead.
set -euo pipefail
cd "$(dirname "$0")"
rm -rf build/Downhill.app
./scripts/build.sh
./scripts/make_pkg.sh
open dist/Downhill.pkg
