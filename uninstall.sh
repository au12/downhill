#!/bin/bash
# Removes Downhill, its records and its settings, best score included. Saved replays stay in Downloads.
set -uo pipefail
pkill -x Downhill 2>/dev/null || true
sudo rm -rf /Applications/Downhill.app
sudo pkgutil --forget com.au12.downhill.app >/dev/null 2>&1 || true
rm -rf "$HOME/Library/Logs/Downhill"
defaults delete com.au12.downhill >/dev/null 2>&1 || true
echo "Downhill is removed. Your replays are still in Downloads / Downhill Replays."
