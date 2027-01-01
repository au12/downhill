# Changelog

## v0.1.0 — 2027-01-01

The first release with an installer: download one file, open it and ride. Nothing to build and no security warnings to click away.

### Added
- **A Mac installer.** `Downhill.pkg` is signed and notarized by Apple. It puts the game in Applications and opens it. There is a one-line install for the terminal too.
- **Help > Check Everything.** Goes through what a ride needs, from the graphics chip to the replay folder, and says in plain words how to fix what fails.
- **Help > Make a Report.** One file that says what works, what doesn't and what happened before, with everything personal left out. Nothing is sent anywhere. `Downhill --report` prints it in Terminal when the game won't open.
- **Help > Debug Mode.** Records a timeline for a report, and switches itself off after a week.
- **Pages for everything.** How to play, replays, settings, installing and troubleshooting each have their own page, and Help links to them.

### Changed
- **The app's ID is now `com.au12.downhill`.** If you built an older copy yourself, its best score and settings come along the first time you open this one.
