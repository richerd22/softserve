# SS Probe - questions only Resolume can answer

A throwaway plugin (`SFPR`, "SS Probe"). It never ships. Each row below is
something Soft Serve leans on that the FFGL SDK allows but that only a real
Resolume can confirm. Run it once on the Mac, fill in the Result column, and
the plugin gets changed wherever a row fails.

Everything here already passed in `tools/host` on Linux, a host I wrote
to the FFGL spec. That proves the plugin sends the right calls. It does not
prove Resolume does what we hope with them.

## Build and install

Quit Resolume first.

```
plugin/build-mac.sh probe install            # Arena
plugin/build-mac.sh probe install avenue     # Avenue
```

That puts probe A in `~/Documents/Resolume Arena/Extra Effects/SS Probe/`.
Open Resolume, find **SS Probe** under Sources, drop it in a clip, and turn on
Resolume's log. Where that log is was not verified - check Resolume's own
help for your version. Every probe line starts with `SS Probe:`.

## The table

| # | Question | How | Soft Serve needs it for | Result |
|---|---|---|---|---|
| 1 | Does a dropdown take new items while running? | Press **Grow the list** twice. Open **Growing list**. | The Tub list refreshes after Keep this one. | **Pass.** 2 clicks: 4 items. With 2 items Resolume draws the list as buttons, with more as a dropdown. |
| 2 | Does a param's shown name change? | Press **Rename it**. | Nothing yet - fallback is fine. Tells us if names can show state. | **Pass.** Shows "Renamed!". |
| 3 | Does a slider show our own text? | Move **Own text**. It should read "own 42%". | The Flavour knob shows the flavour name. | **Pass.** Reads "own 26%" etc. as the slider moves. |
| 4 | Can you paste a long line into a text param? | Paste a whole flavour code (or a link) into **Paste here**. The log shows the bytes. | Paste flavour. | **Pass.** A whole flavour code arrived: 93 bytes, intact. |
| 5 | Can the plugin write a file next to itself? | Press **Write a file**. The log shows the path. Look in Finder. | Keep this one writes to the Flavours folder. | **Pass.** Wrote `Probe wrote this.txt` in the plugin folder (Finder did not refresh, the file is there). |
| 6 | Do pickers follow when code moves them? | Press **Move pickers**. Both colour swatches in the panel should jump. | Make your own seeds the pickers from the current look. | **Fail as written, pass with a fix.** Hue-only events move the output but not the panel. Raising a value event on every part (hue, sat, bri, alpha) moves the panel (B's **Push values**, row 6b below). Soft Serve changed to do that. |
| 7 | Does hide/show work live? | Press **Hide or show**. **Now you see me** should vanish and come back. | The six pickers hide until Make your own is on. | **Pass.** Vanishes and comes back. |
| 8 | Picker with alpha vs without | Compare **With alpha** and **No alpha** in the panel. Does the alpha one show an alpha slider? Is one nicer? | Picked HSB + alpha (34 params). If no-alpha looks the same, drop alpha (28). | With alpha: a large picker (PICK / HSB / RGB / Palette). No alpha: three small sliders. Kept alpha - the big picker is the nicer one. |
| 9 | What do BPM and bar phase look like? | Play the deck at 120 BPM. **Beat readout** shows "bpm phase". The white bar on the bottom fills once per... bar or beat? Log lines show each wrap. | Follow the beat swirls once a bar. If phase wraps every beat, change it. | **Once a bar.** At 120 BPM the phase wraps every 2.0 s (4 beats). No change. |
| 10 | What GL does Resolume give us? | Read the `GL_VERSION`, `GL_RENDERER`, `GLSL` lines in the log. | Shader is `#version 410 core`. | `GL_VERSION 4.1 Metal - 90.5`, `GL_RENDERER Apple M5 Pro`, `GLSL 4.10`. Matches `#version 410 core`. |
| 11 | Host name and plugin folder | `host` and `plugin folder` lines in the log. | Flavours folder location. | `host "Resolume Arena" version "7.29.0 33052"`; plugin folder is `.../Extra Effects/SS Probe`. |
| 12 | Saved compositions survive a new param | Save a composition with probe A in it (set some knobs). Quit. Run `plugin/build-mac.sh probe` and copy `build/probe/B` over the installed folder. Open the composition. Knobs kept? **Added in B** at its default (0.75)? | Adding params in v1.1 without breaking people's sets. | **Pass.** Knobs kept after A -> B; **Added in B** at 0.75. |
| 13 | Two copies at once | Put SS Probe in two clips. Grow the list in one. Does the other change? | Each Soft Serve clip has its own tub list. | **Pass.** Each clip has its own list (5 items vs 2). |

Row 6b (build B only): **Push values** moves a plain slider, both pickers (event on every part) and the Growing list's selection from code. All three followed in the panel - so the Tub list can jump to a new tub after Keep this one.

Run Dec 17 2026, Resolume Arena 7.29.0 on an Apple M5 Pro MacBook Pro.

## What to send back

The filled table and the `SS Probe:` lines from the log. A screenshot of the
panel after row 6 and row 8 helps.

## Afterwards

Delete `~/Documents/Resolume Arena/Extra Effects/SS Probe/`. It also leaves
a file `Probe wrote this.txt` in that folder if row 5 worked - it goes with it.
