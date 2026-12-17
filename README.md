# Soft Serve

**A living gradient for Resolume.** Drop it in a clip slot. Leave it and it looks good. Touch one knob and it is an instrument. Free. Mac, Arena and Avenue.

**[softserve.cold.fyi](https://softserve.cold.fyi)**

> Status: 1.0. Tested in Resolume Arena 7.29 on an Apple silicon Mac, 60 fps at 3840 x 2160. Signed and notarized. Not yet tested in Avenue or on Windows. See [BUILD-LOG.md](BUILD-LOG.md).

Soft color that drifts and folds into itself, with no hard edges and no loop you can spot. Made to sit under everything else on the wall.

- **Leave it.** Untouched, it drifts slowly. Walk-in, changeovers, end of night.
- **Play it.** Flavor on one knob, Melt on another, Swirl on a button. That is the whole instrument.
- **Share it.** Every look is a flavor: one line of text you can paste, post or send as a link.

## Install

1. Download **SoftServe.dmg** from the [latest release](https://github.com/richerd22/softserve/releases/latest) and open it.
2. Drag **Soft Serve** onto **Applications**.
3. Quit Resolume. Open Soft Serve from Applications and click **Install**. macOS asks once for access to Documents.
4. Open Resolume. **Soft Serve** is under Sources.

To install by hand instead, copy the `Soft Serve` folder from `SoftServe-folder.zip` into `~/Documents/Resolume Arena/Extra Effects/` (or Resolume Avenue).

## Update

Download the new DMG, drag Soft Serve onto Applications again (replace it), quit Resolume, open it and click **Install**. Your own flavors are never touched.

## Uninstall

1. Quit Resolume.
2. Open Soft Serve from Applications and click **Uninstall...**. It moves the plugin to the Trash, so your own flavors can still be fished out of it.
3. Drag Soft Serve from Applications to the Trash.

By hand: delete `~/Documents/Resolume Arena/Extra Effects/Soft Serve` (and the same under Resolume Avenue), then the app. Your kept flavors live in that folder's `Flavors` folder - copy it somewhere first if you want them.

## The knobs

| Knob | What it does |
|---|---|
| **Flavor** | Moves through the flavors in the tub, blending between them. Every position is a look. |
| **Melt** | Speed. Lava lamp at one end, runny at the other. |
| **Swirl** | Twists the colors from a random point, then settles. Tap it on the beat. |
| **Sprinkles** | Grain. Middle is as the flavor was made. |
| **Pulse** | Breathing. Link it to audio or BPM in Resolume. |
| **Tub** | Which set of flavors the Flavor knob moves through. |
| **Follow the beat** | Swirls by itself at the start of each bar, from Resolume's BPM. |
| **Paste flavor** | Paste a flavor code or link. It loads and stays. |
| **Keep this one** | Saves what is on screen as a flavor in the My Flavors tub. |
| **Make your own** | Six color pickers drive the picture instead of the Flavor knob. |

## Flavors

A flavor is one line:

```
softserve1 / Blue Raspberry / 0A1F5C 1E6BFF 8FD3FF F6F1E7 / soft 60 / grain 20 / move 35
```

A name, 4 to 6 colors, and three numbers from 0 to 100: how soft the blend is, how much grain, how far the color moves. Anything after that the plugin does not know, it skips, so an old plugin reads a newer code.

A **tub** is a text file with up to 8 of those lines. Lines starting with `#` are notes; the first one names the tub. The plugin reads every `.txt` file in the `Flavors` folder next to it, on top of the 96 built-in flavors. Keep this one writes `My Flavors.txt` there.

Make flavors in the browser at [softserve.cold.fyi](https://softserve.cold.fyi). It runs the same drawing code as the plugin, so what you see there is what Resolume draws. A link carries the flavor after the `#`, which never reaches a server.

## The promise

No account. No license key. No analytics. The plugin never goes online. The site loads nothing from anywhere else and stores nothing.

## Building it

Mac, with the Xcode command line tools (no Xcode, no cmake):

```
node tools/build.mjs          # after changing the shader, a flavor file or the site
plugin/build-mac.sh           # build/Soft Serve/ and build/Soft Serve.app
plugin/build-mac.sh install   # also into Arena's Extra Effects (quit Resolume first)
sh tools/test-all.sh          # every check that does not need Resolume
```

How it fits together:

- `shader/core.glsl` - the one drawing file, used by the plugin and the site.
- `flavor/tests.txt` - the shared tests both flavor readers have to pass.
- `flavors/` - the built-in tubs. `flavors/candidates/` - drafts for the cut.
- `plugin/` - the FFGL plugin, with a pinned copy of the FFGL SDK.
- `site/` - the site, built into one file.
- `probe/` - a throwaway plugin that asks Resolume the questions the plugin depends on.
- `tools/host/` - a small FFGL host for Linux, so the plugin can be tested without Resolume.

## License

MIT, see [LICENSE](LICENSE). The FFGL SDK in `plugin/ffgl` keeps its own BSD license.

Third Polar Arch.
