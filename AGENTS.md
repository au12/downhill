# Downhill: notes for agents

**Goal:** one great snowboard run on a Mac that anybody can install and understand in a minute.

A fork of [ethanplusai/downhill](https://github.com/ethanplusai/downhill), following Adam's app playbook. The ride, the look and the sound are Ethan's. Keep changes to `src/` small so upstream can still be merged.

## Settled

- **The credit stays:** Ethan's name in the README, the About window and `LICENSE`.
- **The bundle ID is `com.au12.downhill`.** Upstream's is `ai.ethanplus.Spindrift`; `keepOldSaves()` copies its best score and settings once.
- **Apple silicon only,** macOS 14 or later. The renderer needs the Apple7 graphics family.
- **It never goes online.** Help's links open the browser. No update check, no sending of reports.
- **No dependencies and no Xcode project.** `scripts/build.sh` is one `clang++` call, and the shaders are compiled when the game starts.
- **Settings live in the menu bar,** not in a screen of their own. See `ROADMAP.md`.
- **US English everywhere,** comments and names in the code too. `tests/docs_check.py` fails on British spellings; fix those again after merging upstream.

## Where things are

- `src/Diagnostics.h`: debug mode, the records, the crash handler, the report. Every line goes through `scrub()`. New code that can fail calls `diag::trouble`; anything else worth knowing calls `diag::log`.
- `checks` in `src/Game.mm`: what Help > Check Everything looks at, in the order of a ride.
- `pkg/` and `scripts/make_pkg.sh`: the installer. `scripts/apple-sign.sh` is the same file as in the other au12 Mac repos.
- `CONTRIBUTING.md`: where to change the course, the board and the camera, and how to test.

## Test

`python3 tests/docs_check.py` runs anywhere. `scripts/test.sh` needs an Apple silicon Mac; CI runs it on the signed app. GitHub's Macs have only a virtual graphics chip, so how the game looks and how smoothly it runs is checked on a real Mac.

## Release

One commit on `main` with the new `VERSION`, its section in `CHANGELOG.md`, `ROADMAP.md` and the docs. CI does the rest and makes the tag. To try the installer first, run Build and release by hand with the dry run on. A release fails when it can't be signed and notarized.
