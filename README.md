# Soft Serve

**A living gradient for Resolume.** Drop it in a clip slot. Leave it and it looks good. Touch one knob and it is an instrument. Free. Mac, Arena and Avenue.

**[softserve.cold.fyi](https://softserve.cold.fyi)** - not live yet.

> Status: built and tested on Linux in a test host. Not yet run in Resolume, not yet built on a Mac, no release yet. See [BUILD-LOG.md](BUILD-LOG.md).

Soft colour that drifts and folds into itself, with no hard edges and no loop you can spot. Made to sit under everything else on the wall.

- **Leave it.** Untouched, it drifts slowly. Walk-in, changeovers, end of night.
- **Play it.** Flavour on one knob, Melt on another, Swirl on a button. That is the whole instrument.
- **Share it.** Every look is a flavour: one line of text you can paste, post or send as a link.

## Install

1. Download `SoftServe.zip` from the [latest release](https://github.com/richerd22/softserve/releases/latest), unzip it, and open **Soft Serve**.
2. Quit Resolume, then click **Install**. macOS asks once for access to Documents.
3. Open Resolume. **Soft Serve** is under Sources.

The same app updates and uninstalls it. To install by hand, copy the `Soft Serve` folder from `SoftServe-folder.zip` into `~/Documents/Resolume Arena/Extra Effects/` (or Resolume Avenue).

## The knobs

| Knob | What it does |
|---|---|
| **Flavour** | Moves through the flavours in the tub, blending between them. Every position is a look. |
| **Melt** | Speed. Lava lamp at one end, runny at the other. |
| **Swirl** | Twists the colours from a random point, then settles. Tap it on the beat. |
| **Sprinkles** | Grain. Middle is as the flavour was made. |
| **Pulse** | Breathing. Link it to audio or BPM in Resolume. |
| **Tub** | Which set of flavours the Flavour knob moves through. |
| **Follow the beat** | Swirls by itself at the start of each bar, from Resolume's BPM. |
| **Paste flavour** | Paste a flavour code or link. It loads and stays. |
| **Keep this one** | Saves what is on screen as a flavour in the My Flavours tub. |
| **Make your own** | Six colour pickers drive the picture instead of the Flavour knob. |

## Flavours

A flavour is one line:

```
softserve1 / Blue Raspberry / 0A1F5C 1E6BFF 8FD3FF F6F1E7 / soft 60 / grain 20 / move 35
```

A name, 4 to 6 colours, and three numbers from 0 to 100: how soft the blend is, how much grain, how far the colour moves. Anything after that the plugin does not know, it skips, so an old plugin reads a newer code.

A **tub** is a text file with up to 8 of those lines. Lines starting with `#` are notes; the first one names the tub. The plugin reads every `.txt` file in the `Flavours` folder next to it, on top of the 24 built-in flavours. Keep this one writes `My Flavours.txt` there.

Make flavours in the browser at [softserve.cold.fyi](https://softserve.cold.fyi). It runs the same drawing code as the plugin, so what you see there is what Resolume draws. A link carries the flavour after the `#`, which never reaches a server.

## The promise

No account. No licence key. No analytics. The plugin never goes online. The site loads nothing from anywhere else and stores nothing.

## Building it

Mac, with the Xcode command line tools (no Xcode, no cmake):

```
node tools/build.mjs          # after changing the shader, a flavour file or the site
plugin/build-mac.sh           # build/Soft Serve/ and build/Soft Serve.app
plugin/build-mac.sh install   # also into Arena's Extra Effects (quit Resolume first)
sh tools/test-all.sh          # every check that does not need Resolume
```

How it fits together:

- `shader/core.glsl` - the one drawing file, used by the plugin and the site.
- `flavour/tests.txt` - the shared tests both flavour readers have to pass.
- `flavours/` - the built-in tubs. `flavours/candidates/` - drafts for the cut.
- `plugin/` - the FFGL plugin, with a pinned copy of the FFGL SDK.
- `site/` - the site, built into one file.
- `probe/` - a throwaway plugin that asks Resolume the questions the plugin depends on.
- `tools/host/` - a small FFGL host for Linux, so the plugin can be tested without Resolume.

## Licence

MIT, see [LICENSE](LICENSE). The FFGL SDK in `plugin/ffgl` keeps its own BSD licence.

Third Polar Arch.
