#!/bin/bash
# Retakes the README's pictures from the real game: the same automated ride every time, drawn offscreen at 1600 x 900.
#   scripts/screenshots.sh           everything into out/frames, then the chosen ones into docs/screenshots
#   scripts/screenshots.sh --only-frames    leaves docs/screenshots alone
# Needs a real Mac with Apple silicon: on GitHub's virtual graphics chip the title screen comes out garbled. docs/gameplay.gif is a recording and is not made here.
set -euo pipefail
cd "$(dirname "$0")/.."
app="${DOWNHILL_APP:-build/Downhill.app}"
mkdir -p out/frames
"$app/Contents/MacOS/Downhill" --proof "$PWD/out/frames"
[[ "${1:-}" == "--only-frames" ]] && exit 0
take() { sips -s format jpeg -s formatOptions 85 "out/frames/$1.png" --out "docs/screenshots/desktop-$2.jpg" >/dev/null; }
take 01_title title
take 20_carve_left carve
take 06_windlip flip
take 15_the_edge edge
take 19_results results
take 33_impact replay
