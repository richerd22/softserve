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
| 1 | Does a dropdown take new items while running? | Press **Grow the list** twice. Open **Growing list**. | The Tub list refreshes after Keep this one. | not run |
| 2 | Does a param's shown name change? | Press **Rename it**. | Nothing yet - fallback is fine. Tells us if names can show state. | not run |
| 3 | Does a slider show our own text? | Move **Own text**. It should read "own 42%". | The Flavour knob shows the flavour name. | not run |
| 4 | Can you paste a long line into a text param? | Paste a whole flavour code (or a link) into **Paste here**. The log shows the bytes. | Paste flavour. | not run |
| 5 | Can the plugin write a file next to itself? | Press **Write a file**. The log shows the path. Look in Finder. | Keep this one writes to the Flavours folder. | not run |
| 6 | Do pickers follow when code moves them? | Press **Move pickers**. Both colour swatches in the panel should jump. | Make your own seeds the pickers from the current look. | not run |
| 7 | Does hide/show work live? | Press **Hide or show**. **Now you see me** should vanish and come back. | The six pickers hide until Make your own is on. | not run |
| 8 | Picker with alpha vs without | Compare **With alpha** and **No alpha** in the panel. Does the alpha one show an alpha slider? Is one nicer? | Picked HSB + alpha (34 params). If no-alpha looks the same, drop alpha (28). | not run |
| 9 | What do BPM and bar phase look like? | Play the deck at 120 BPM. **Beat readout** shows "bpm phase". The white bar on the bottom fills once per... bar or beat? Log lines show each wrap. | Follow the beat swirls once a bar. If phase wraps every beat, change it. | not run |
| 10 | What GL does Resolume give us? | Read the `GL_VERSION`, `GL_RENDERER`, `GLSL` lines in the log. | Shader is `#version 410 core`. | not run |
| 11 | Host name and plugin folder | `host` and `plugin folder` lines in the log. | Flavours folder location. | not run |
| 12 | Saved compositions survive a new param | Save a composition with probe A in it (set some knobs). Quit. Run `plugin/build-mac.sh probe` and copy `build/probe/B` over the installed folder. Open the composition. Knobs kept? **Added in B** at its default (0.75)? | Adding params in v1.1 without breaking people's sets. | not run |
| 13 | Two copies at once | Put SS Probe in two clips. Grow the list in one. Does the other change? | Each Soft Serve clip has its own tub list. | not run |

## What to send back

The filled table and the `SS Probe:` lines from the log. A screenshot of the
panel after row 6 and row 8 helps.

## Afterwards

Delete `~/Documents/Resolume Arena/Extra Effects/SS Probe/`. It also leaves
a file `Probe wrote this.txt` in that folder if row 5 worked - it goes with it.
