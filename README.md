<p align="center">
  <a href="https://github.com/au12/downhill/releases/latest/download/Downhill.pkg"><img src="docs/icon.png" width="118" height="118" alt="Downhill icon: a carved track below snowy peaks"></a>
</p>

<h1 align="center">Downhill</h1>

<p align="center">
  <strong>Backcountry snowboarding for Mac.</strong><br>
  Pick your line down Halden East Face. Land a trick and watch it back from four angles.
</p>

<p align="center">
  <a href="https://github.com/au12/downhill/releases/latest/download/Downhill.pkg"><img src="https://img.shields.io/badge/Download_for_Mac-FF6A2B?style=for-the-badge&logo=apple&logoColor=white" height="40" alt="Download for Mac"></a>
</p>

<p align="center">
  <a href="https://github.com/au12/downhill/releases/latest"><img src="https://img.shields.io/github/v/release/au12/downhill?label=version&color=3774AD" alt="Newest version"></a>
  <a href="docs/install.md"><img src="https://img.shields.io/badge/macOS-14_or_later-3774AD?logo=apple&logoColor=white" alt="macOS 14 or later"></a>
  <a href="docs/install.md"><img src="https://img.shields.io/badge/Apple_silicon-M1_or_later-3774AD" alt="Apple silicon, M1 or later"></a>
  <a href="docs/install.md#the-installer"><img src="https://img.shields.io/badge/signed-notarized_by_Apple-3774AD" alt="Signed, and notarized by Apple"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-3774AD" alt="MIT license"></a>
</p>

<p align="center">
  <a href="docs/playing.md#controls">🎮 Controls</a> &nbsp;·&nbsp;
  <a href="docs/playing.md">🏂 How to play</a> &nbsp;·&nbsp;
  <a href="docs/replays.md">🎬 Replays</a> &nbsp;·&nbsp;
  <a href="docs/settings.md">⚙️ Settings</a> &nbsp;·&nbsp;
  <a href="docs/troubleshooting.md">🛟 Help</a> &nbsp;·&nbsp;
  <a href="CHANGELOG.md">✨ What's new</a>
</p>

<p align="center">
  <picture>
    <source media="(prefers-reduced-motion: reduce)" srcset="docs/screenshots/desktop-edge.jpg">
    <img src="docs/gameplay.gif" width="800" alt="A rider in orange launches off The Edge, lands a backflip 720 melon and rides out through powder.">
  </picture>
  <br>
  <sub>The Edge · Backflip 720 melon · 26,810 points</sub>
</p>

## Install

1. **[Download Downhill.pkg](https://github.com/au12/downhill/releases/latest/download/Downhill.pkg)** and open it.
2. Click through the installer. Downhill opens by itself when it's done.
3. Press **Return** on the keyboard, **A** on Xbox or **Cross** on PlayStation to drop in.

Or paste this into Terminal. It downloads the same installer:

```sh
curl -fsSL https://raw.githubusercontent.com/au12/downhill/main/get.sh | bash
```

You need a Mac with **Apple silicon** and **macOS 14 or later**. [Updating, removing and building it yourself](docs/install.md)

## What you get

- **A real mountain.** 586 meters down over 1.42 km and 21 gates, in a little over a minute. At gate 8, go left for the bigger jump or right for speed. [The course and scoring](docs/playing.md#ride-halden-east-face)
- **Snow that matters.** Powder, groomed snow and blue ice each ride differently, and what you see is what the board feels. [How it works](docs/how-it-works.md)
- **Spins, flips and grabs** that chain with the gates for up to 5× points.
- **Your best trick, filmed.** Cross the finish and the camera cuts to it. Save it as a 1080p video, wide or vertical. [Replays](docs/replays.md)
- **Keyboard or controller.** Xbox, PlayStation and other gamepads, with vibration. [Connecting one](docs/playing.md#connecting-a-controller)
- **Offline.** No account, no ads. Scores and videos stay on your Mac.

| ![The rider digs an edge into powder between the trees.](docs/screenshots/desktop-carve.jpg) | ![The rider is upside down over Windlip with the valley below.](docs/screenshots/desktop-flip.jpg) |
| --- | --- |
| **Hold an edge** through the trees | **Backflip** off Windlip |
| ![The replay camera leads the rider into a landing as snow fans out behind the board.](docs/screenshots/desktop-replay.jpg) | ![The rider hangs upside down over The Edge with the valley far below.](docs/screenshots/desktop-edge.jpg) |
| **Watch it back** from four angles | **Go big** off The Edge |
| ![The title screen: Downhill, Halden East Face, Start run.](docs/screenshots/desktop-title.jpg) | ![The results: 128,510 points, 21 of 21 gates, best trick a backflip 720 melon.](docs/screenshots/desktop-results.jpg) |
| **Drop in** with one key | **Beat your best** |

## Controls

| | Keyboard | Xbox | PlayStation |
| --- | --- | --- | --- |
| Carve or spin | A / D or ← / → | Left stick | Left stick |
| Tuck / brake | W / S or ↑ / ↓ | RT / LT | R2 / L2 |
| Jump, then grab | Space | A | Cross |
| Backflip / frontflip | Z / X | LB / RB | L1 / R1 |
| Watch / save your trick | V / E | X / Y | Square / Triangle |

[Every control](docs/playing.md#controls)

## Good to know

- Intel Macs can't run it.
- There is one mountain and one rider, and scores aren't shared online.
- The game never goes online, so it can't tell you about updates.
- Something wrong? **Help > Check Everything** in the game usually knows. [Troubleshooting](docs/troubleshooting.md)

## All the pages

[Install](docs/install.md) · [How to play](docs/playing.md) · [Replays](docs/replays.md) · [Settings and saves](docs/settings.md) · [Troubleshooting](docs/troubleshooting.md) · [Under the hood](docs/how-it-works.md) · [Contribute](CONTRIBUTING.md) · [Changelog](CHANGELOG.md) · [Roadmap](ROADMAP.md)

## Credits

Downhill was made by [Ethan](https://x.com/ethanplusai) and contributors at [ethanplusai/downhill](https://github.com/ethanplusai/downhill). This fork adds the signed installer, built-in checks and reports, and these pages. Everything is under the [MIT License](LICENSE).
