# Soft Serve - BUILD LOG

Per milestone: what was built, what was checked and how, what is not verified, what it cost if known.

## M0 - Step zero and the ground check (Dec 14, 2026)

**Built**

- NOTES.md. No code.

**Checked, and how**

- The plan page was opened through the Notion connector and read in full.
- The FFGL SDK (resolume/ffgl master 5b6e078) was cloned and read: README, LICENSE, FFGL.h, the plugin base classes, the Gradients and Events examples, the Mac build settings, PluginIds.txt. The wiki was cloned and read.
- Safety Curtain (richerd22/safety-curtain 2fee0fd) was cloned and read: README, build.sh, tools/release.sh, the docs, the Pages workflow, the plugin header in src/Plugin.m.
- Reach: GitHub login and permissions through the API, a dry-run push, the machine type with uname.
- Name check: all 40 Juicebar browse pages (356 items), the Resolume plugin list post, four web searches.
- Juicebar: home, FAQ, about, contact and free pages.

**Not verified**

- The Resolume forum thread for the plugin list - the forum refused automated reads (HTTP 403).
- Anything about how Resolume 7.29 behaves. Every host behaviour in NOTES.md is what the SDK offers, not what was seen in Resolume. That is M3.
- Whether this session is paid for by the Duet credit.
- Trademark registers for the name.

**Stop A - answered Dec 14**

- Name: `softserve`, yes.
- The repository is public, and the owner said that is fine. Pushed after that answer.
- On Juicebar's account and licence check: "free plugin so haha. we'll see." Left open for M9.

**Cost**

- Not known. Look at Settings > Usage.

## M1 - browser prototype (Dec 14)

**Built**

- `shader/core.glsl` - the one shader, shared by the page and the plugin.
- `site/js/engine.js`, `site/js/gl.js`, `proto/softserve-m1.html` - a full-screen player with the knobs, keys, the code, Copy, 4K, Follow 120 BPM, and two test switches (hue rotate, colorize) to see how it survives Resolume effects.
- `tools/sheet.mjs` - contact sheets from headless Chromium.

**Checked, and how**

- `sheets/m1-blends.png`, `sheets/m1-motion.png` - looked at them; retuned the shader twice because the first look had 2-3 flat regions with straight seams.
- Banding: `sheets/m1-banding-check.png` is a crop stretched to full contrast. Smooth dither, no steps.
- Speed on this machine (software GL, no GPU, 4 CPUs): 12 fps at 1280x720, 5 at 1080p, 2 at 4K. That says nothing about a real GPU.

**Not verified**

- Safari. Only Chromium is here.
- Whether it looks dope. That is stop B, and it is yours.

## M2 - the flavour format (Dec 14)

**Built**

- `site/js/flavour.js` and `plugin/src/flavour.{h,cpp}` - the same reader and writer twice.
- `flavour/tests.txt` (good, sloppy, links, broken - with the exact error text) and `flavour/blend-tests.txt`.
- `flavours/01 Classics.txt` - 8 flavours.

**Checked, and how**

- Both readers pass the same files. Each side writes every flavour and the other side reads it back (`tools/test-all.sh`).

## M3/M4 - the plugin (Dec 14)

**Built**

- `plugin/src/SoftServe.{h,cpp}`, `engine.{h,cpp}`, `store.{h,cpp}` - the FFGL source plugin. 34 parameters (see NOTES.md).
- `plugin/build-mac.sh` - Mac build, universal, ad-hoc signed unless SIGN_ID is set; `install`, `probe`, `linux` targets.
- `probe/Probe.cpp` and `probe/PROBE.md` - 13 questions only Resolume can answer.
- `tools/host/host.cpp` - a small FFGL host for Linux (EGL, no window) that loads the plugin through plugMain only and writes PNGs.
- `tools/compare-plugin.mjs` - plugin frame vs browser frame.

**Checked, and how**

- The plugin loads and renders in `tools/host` (Mesa llvmpipe, GL 4.5 core).
- Plugin vs page at the same frozen time, sprinkles off: mean difference 0.002-0.005 out of 255, never more than 2. They are the same picture.
- Paste: a good code loads and the knob shows its name; a broken one logs the reason and changes nothing.
- Keep this one: writes `My Flavours.txt`, 8 per file, then `My Flavours 2.txt`...; the Tub list refreshes with a value event. 40 keeps made 5 files, sorted in number order.
- Make your own: the six pickers get value events and the knob reads "Your own".
- Soak: 5000 frames following a 128 BPM beat with a bar every 20 frames - memory flat at 100 MB. Then 20000 frames with 40 keeps and pastes - flat within 1 MB.
- The shader passes glslangValidator as GLSL 4.10 core and as GLSL ES 3.00.
- clang with -Wall -Wextra: no warnings in our code.
- Windows: every file compiles with MinGW, and a DLL links against FFGL's own static GLEW, exporting plugMain.

**Not verified**

- Anything on a Mac. build.sh has not been run - there is no Mac here. Waiting on the Mac folder.
- Anything in Resolume. That is the probe, on the Mac.
- The Windows DLL has never been loaded by anything.

**Found and fixed**

- My test host first showed memory growing 32 KB a frame. It was the host, not the plugin: it never waited for the GPU, so Mesa queued work forever. A real host presents each frame; the test host now calls glFinish.
- "My Flavours.txt" sorted after "My Flavours 5.txt". Tub files now sort by name with numbers by value.

**For stop B**

- The edges between colour fields are softer than M1's first try but still fairly crisp - you can see a seam move across. Say if you want them softer.

## M6 - the candidates (Dec 14) - drafted, waiting on the cut

**Built**

- `tools/candidates.py` -> `flavours/candidates/` - 146 candidates, numbered, in 11 tubs. `flavours/candidates/CUT.md` explains the cut.
- `sheets/candidates/` - one sheet per tub (plain, hue rotated, colorized) and `00 all.png`.
- `flavours/02 After Hours.txt`, `flavours/03 Neon.txt` - provisional, so the plugin has its 24 built-in flavours now.

**Checked, and how**

- Every candidate parses with the site's reader (the sheet script stops on any that does not).
- Looked at all the sheets.

**Not verified**

- Trademarks for any name. Known brand names were left out from memory only.
- Whether E5170F is the Alarm Box red.

**Stop F** - yours: the numbers to kill. See CUT.md for the Guest tub question.

## M5 - the site (Dec 14) - built, not hosted

**Built**

- `site/index.template.html` -> `site/index.html`, one self-contained file. The background is the real shader. Play it (tubs, knobs, Swirl, Follow 120 BPM), Make one (4-6 colours, name, soft/grain/move, Shake it, Copy code, Copy link, Download file, paste a code or link), Tubs (the built-in tubs, tap to play, Download tub), Get it (three steps), the promise.
- A Content-Security-Policy in the page that forbids any outside load or connection.
- `tools/check-site.mjs` - the checks below, plus screenshots in `sheets/site-*.png`.
- `docs/drafts/pages.yml` - the hosting, copied from Safety Curtain. Not active.

**Checked, and how** (headless Chromium, `node tools/check-site.mjs`)

- A flavour made on an emulated iPhone 13 -> its link -> opened on a 1440x900 laptop: same flavour, same code.
- Network log: each page load made exactly 1 request - the page file itself. Zero to any other site.
- With localStorage, sessionStorage, indexedDB and cookies all made to throw: no errors. The page uses none of them.
- A broken link says why and plays nothing new. The paste box loads a good code and explains a bad one.
- Download tub gives a file the flavour reader loads.

**Not verified**

- Safari and a real phone. Only Chromium is here.
- The poster type. It asks for Helvetica Neue Condensed Black, which is on Macs but not on this Linux box, so the screenshots show a fallback.

**Stop E** - yours: hosting and the DNS record. Proposal: GitHub Pages like curtain.cold.fyi, with `docs/drafts/pages.yml` moved into `.github/workflows/`. Nothing is hosted.

## M7 / M8 / M9 - prepared, not done (Dec 14)

**Built**

- `installer/App.m` - the installer, modelled on Safety Curtain's: Install / Update, Flavours Folder, Make Flavours (opens the site), Uninstall to the Trash. Never overwrites your Flavours folder. Also `--install`, `--uninstall`, `--status` from a terminal.
- `plugin/build-mac.sh` now builds the app around the plugin folder; `tools/release.sh` signs and notarizes twice like Safety Curtain, with SIGN_ID and NOTARY_PROFILE from your shell. It makes zip files and publishes nothing.
- `README.md`, `LICENSE` (Safety Curtain's MIT text, plus the FFGL SDK's notice).
- `plugin/build-win.bat` and `docs/drafts/windows.yml` - Windows build with Visual Studio, GLEW taken from the FFGL repository at the pinned commit. The workflow is a draft outside `.github/`.
- `docs/drafts/juicebar-note.md`, `docs/drafts/forum-post.md` - drafts only.

**Checked, and how**

- The two shell scripts pass `bash -n`.
- Windows: the same sources link into a DLL with MinGW against FFGL's own glew32s.lib (see M3/M4).

**Not verified**

- `installer/App.m` has never been compiled - there is no Mac here. Same for `plugin/build-mac.sh` and `tools/release.sh` past a syntax check.
- `plugin/build-win.bat` and the Windows workflow have never run.
- No app icon yet: `installer/AppIcon.icns` does not exist, so the app gets the default icon. Design work, yours or later.

**Waiting on**

- Mac folder (Remote Control) - to build, run the probe, and get Soft Serve into Resolume (stops C and D).
- Stop G (sign, notarize, release, go public with the site), stop H (the workflow, who tests on Windows), stop I (send or not).

## Dec 17 - answers, and the wrap-up before the Mac

**The owner said**

- Stop F: "whatever u think best". The builder made the cut: 96 in 12 tubs (`flavours/candidates/CUT.md`). Guest is the 12th draft tub's place taken by Extra Scoop, the best leftovers.
- Stop E: GitHub Pages is fine. The workflow is now in `.github/workflows/pages.yml`.
- The red: E5170F is fine. No tie-ins needed - it just has to be dope on its own.
- Stop H: get it done. `.github/workflows/windows.yml` added. Testers: maybe the Bijou PC after a run; nothing else.
- Overall: get it done and live. Release follows once it works in Resolume.

**Changed**

- All 12 tubs are compiled into the plugin (not 24 flavours plus files), so a clean install has all 96 on the knob and updates never have to touch the Flavours folder. Checked in the test host: the Tub list shows all 12.
- Both workflows run only on the repository's default branch (this branch - there is no main).
- `docs/HANDOFF-MAC.md` - everything left, for the MacBook chat, plus the owner's clicks for Pages and DNS.

**Not verified**

- Repository settings (Pages source, custom domain) could not be read or changed from here - the GitHub access refused that API. They are the owner's clicks in HANDOFF-MAC.md.
- Neither workflow has run yet.
- First workflow runs, on b1999d3: **Windows build passed** with Visual Studio on GitHub's Windows machine, and made `SoftServe-windows-not-tested` (290 KB). Still never loaded in Resolume on Windows. **Site failed** at "configure-pages", because Pages is not switched on in the repository settings yet - the owner's click (HANDOFF-MAC.md). It will pass once that is done.
- A private preview of the site was put up as a Claude artifact so the owner could see it (same page, minus the page's own security header, which the artifact viewer's frame needs out). Downloads do not work inside that viewer; they do on the real site.

## Dec 17 - first build on the MacBook (step 2 of HANDOFF-MAC)

Apple command line tools only (Apple clang, the macOS SDK); no Xcode project, no cmake.

**Found and fixed**

- `plugin/build-mac.sh` built, but **exported nothing**: `-fvisibility=hidden` hid `plugMain`, and on the Mac `FFGL.h` gives it no export attribute. Resolume would not have found the entry point, so the plugin would never have loaded. The Linux test build does not use that flag, which is why the checks passed. Now the build drops the flag and exports exactly `_plugMain` and `_SetLogCallback` (the second so log lines reach Resolume's log; the probe reports through it).
- `plugin/build-mac.sh probe` failed: `EXTRA_FLAGS=(...) bundle ...` - bash cannot set an array as a command prefix, so clang got the literal `()`. Now assigned on its own line.

**Checked**

- `build/Soft Serve/`, `build/Soft Serve.app`, `build/probe/A`, `build/probe/B` build; universal (arm64 + x86_64); `codesign --verify --deep --strict` passes on the app (ad-hoc).
- `nm -gU` shows `_plugMain` and `_SetLogCallback` on both architectures in all bundles.
- A tiny loader (dlopen, `plugMain(FF_GETINFO)`) reads back FFGL 2.1, `SFSV` "Soft Serve" and `SFPR` "SS Probe", both type 1 (source). No GL in that check.
- `sh tools/test-all.sh`: all passed (plugin host check skipped - Linux only).
- `installer/App.m` compiled with no changes needed.

**Not verified**

- Nothing has been loaded in Resolume yet. Next: stop C, the probe (`probe/PROBE.md`).

## Dec 17 - stop C, the probe, in Resolume Arena 7.29.0

All 13 rows run with the owner at the MacBook; results are in `probe/PROBE.md`.
The probe loaded and logged through Resolume, which confirms the export fix above.

**Changed because of it**

- Row 6: Resolume ignores a hue-only value event for a colour picker; it follows when every part (hue, sat, bri, alpha) gets one. `MakeYourOwn` now raises all four per picker.
- Probe B gained **Push values** / **Pushed slider** (row 6b) to find that out. It also showed that setting an option list's value from code moves its selection, which Keep this one relies on.

**Not verified**

- Soft Serve itself has not been opened in Resolume yet (step 4 next). It is installed in Arena's Extra Effects; the probe folder is removed.

## Dec 17 - Soft Serve in Resolume Arena 7.29.0 (step 4 of HANDOFF-MAC)

**Checked with the owner, in Arena**

- Soft Serve shows under Sources, plays on a layer, 60 fps at 1920 x 1080.
- Tub list: all 12 tubs, plus **My Flavors** after a Keep. The knob shows flavor names.
- Paste flavor: a code loads (log `loaded Electric Lime`, the output changes). A broken code changes nothing and logs why (`needs at least 4 colors`). No crash.
- Keep this one wrote `Flavors/My Flavors.txt` ("Kept 1"); after quitting and reopening Resolume it is on the Tub list and loads.
- Make your own: the six pickers appear showing the colors on screen (the row-6 fix works).
- 3480 x 2160 (the owner typed 3480, not 3840) with Sprinkles at 1.0 and Melt at 0.54: 59.9 - 60.1 fps, GPU 32%. Apple M5 Pro.

**Changed**

- The knob shows the nearer flavor name; "A / B" was cut off in Resolume's slider.
- flavour -> flavor and colour -> color everywhere (owner's call, before 1.0): the UI, the Flavors folder, file names, site, docs. Past BUILD-LOG entries are left as they were written. The rename broke the C++ blend tests silently (a hard-coded length of "flavour "), which dropped 2 checks; fixed and back to 113.
- The knob's text is asked to refresh (value event) after a paste, tub change or Make your own.

**Known quirk - next round**

- After a paste, Resolume still shows the old name on the Flavor knob until the knob is touched: it seems to re-read a slider's text only when its value changes. The look itself changes. Possible fix: nudge the value by a hair; not done, it could fight a MIDI mapping.

**Not verified yet**

- One hour with Follow the beat on, memory flat (running now).

## Dec 17 - 1.0 released (stop G)

- One hour, Follow the beat on, 3840 x 2160, Sprinkles 1.0: Arena's memory footprint 1,331 MB at the start, 1,307 - 1,323 MB throughout, 1,309 MB at the end. Flat. No plugin errors in Arena's log.
- 3840 x 2160: 59.7 - 60.4 fps, GPU 25 - 29% (M5 Pro).
- `tools/release.sh` with the owner's Developer ID (team 6GCWN8E5NQ) and the `safety-curtain` notary profile: both submissions Accepted and stapled. A quarantined copy of each zip passes `spctl` as "Notarized Developer ID"; the downloaded app's `--status` reads the install.
- Found on the way: the Mac zips lacked FFGL's BSD notice (the Windows build had it). Now `FFGL license.md` is in the plugin folder on both.
- Published https://github.com/richerd22/softserve/releases/tag/v1.0.0 with SoftServe.zip, SoftServe-folder.zip and SoftServe-windows-not-tested.zip (from the passing Windows run on 2e165c6, minus .exp/.lib). The `releases/latest/download/SoftServe.zip` link serves the notarized file byte for byte.

**Still open**

- Stop D: the owner plays it on the APC (copy of RLATH RIG, knobs 2 and 4; never the Bijou preset).
- The site: Pages source and custom domain are the owner's clicks; CNAME is done.
- The Flavor knob's text after a paste (see above).
- Avenue and Windows: not tested.

- Dec 17: the site is live at https://softserve.cold.fyi (Pages from Actions, HTTPS enforced). The first deploy failed on a GitHub race - the artifact was uploaded but not yet visible to deploy-pages 0.4 s later; a re-run passed.

## Dec 17 - 1.0.1: a DMG, an icon, uninstall steps

The owner found a zip landing in Downloads confusing. Standing rule from here: Mac releases are a drag-to-Applications DMG.

- `tools/make-dmg.sh`: Soft Serve.app, an arrow, and an Applications shortcut on a drawn background (`tools/dmg-background.swift`), laid out by Finder. `tools/release.sh` signs, notarizes and staples the DMG as a third submission. The app zip is gone; `SoftServe-folder.zip` stays for installing by hand.
- `installer/AppIcon.icns`, drawn by `tools/app-icon.swift`: a soft swirl in Strawberry, Vanilla Bean and Blue Raspberry.
- Install, Update and Uninstall steps in README; install and uninstall on the site.
- licence -> license where it was still British.
- Fixed a misleading unbraced `if` in `SetFloatParameter` (PT_MAKE) from the knob-text change; the compiler flagged it.
- Checked: all three submissions Accepted and stapled; a quarantined copy of the DMG and the app inside it pass `spctl` as "Notarized Developer ID"; the DMG window was looked at.
