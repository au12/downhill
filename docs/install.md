# Install, update, remove

You need a Mac with **Apple silicon** (M1 or later) and **macOS 14 or later**. Intel Macs can't run it.

## The installer

[Download Downhill.pkg](https://github.com/au12/downhill/releases/latest/download/Downhill.pkg) and open it. It is signed with a Developer ID and notarized by Apple, so it opens like any other installer. It puts Downhill in your Applications folder and opens it.

<img src="screenshots/desktop-installer.png" width="560" alt="The Downhill installer">

## From the terminal

This downloads the same installer, checks its signature and opens it:

```sh
curl -fsSL https://raw.githubusercontent.com/au12/downhill/main/get.sh | bash
```

## Update

Download the newest installer and open it. Your best score and settings stay. The game never goes online, so it doesn't tell you about a new version; [the releases](https://github.com/au12/downhill/releases) do.

## Remove

Drag Downhill from Applications to the Trash. To remove its settings, best score and records too:

```sh
curl -fsSL https://raw.githubusercontent.com/au12/downhill/main/uninstall.sh | bash
```

Your saved replays stay in Downloads either way.

## Build it yourself

You need Xcode or the Command Line Tools. If you need the tools, run `xcode-select --install` first.

```sh
git clone https://github.com/au12/downhill.git
cd downhill
./scripts/build.sh
open build/Downhill.app
```

The build script uses ad hoc signing for your Mac. It includes the [MIT license](../LICENSE) at `Downhill.app/Contents/Resources/LICENSE.txt`. It leaves an existing build untouched. To build another copy, run `./scripts/build.sh build/second-run` and open `build/second-run/Downhill.app`.

`./install.sh` builds the game and the installer, then opens the installer.
