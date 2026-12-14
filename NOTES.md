# Soft Serve - NOTES

Facts checked from primary sources, and what is not verified. Every line names its source.
Written for M0 on Dec 14, 2026. Nothing is built yet.

Source short names used below:

- **PLAN** - the Notion page "Soft Serve - Spec + Build Plan v0.2", read in full Dec 14, 2026 (last edited 07:50 UTC that day).
- **SDK** - github.com/resolume/ffgl, branch master, commit 5b6e078 (Sep 18, 2026), cloned Dec 14.
- **WIKI** - github.com/resolume/ffgl wiki, commit c2902ec (Jul 15, 2025), cloned Dec 14.
- **SC** - github.com/richerd22/safety-curtain, commit 2fee0fd (Dec 3, 2026), cloned Dec 14.
- **JB** - get-juicebar.com, pages fetched Dec 14.
- **LIST** - resolume.com/blog/11828 "World wide FFGL plugins list", fetched Dec 14.
- **RUN** - a command run in the builder's own machine on Dec 14.

## 1. What the builder can reach

| Thing | Answer | Source |
| --- | --- | --- |
| The Notion plan page | Yes - opened and read in full, read-only use | RUN: Notion connector fetch of the page |
| GitHub as richerd22 | Yes - the API reports login `richerd22` and admin + push rights on `richerd22/softserve` | RUN: `gh api user`, `gh api repos/richerd22/softserve` |
| Clone | Yes - `richerd22/softserve` is attached and was empty (no branches) at start | RUN: `git ls-remote origin` printed nothing |
| Push | Allowed by the API permissions and a dry-run push was accepted. No real push has been made - see the warning below | RUN: `git push --dry-run` |
| Other repositories | Read-only clones of public repos work (SDK, WIKI, SC). No API or write access outside `richerd22/softserve` | RUN: clones succeeded; `gh api repos/richerd22/soft-serve` was refused as out of scope |
| The machine | Linux only - Ubuntu 24.04, x86_64. Has clang, gcc, cmake, node 22, python 3, headless Chromium. No macOS, no `xcrun`, no `codesign` | RUN: `uname -a`, `which` |
| So, on this machine | Possible: the browser prototype, the site, the flavour reader in C++ and JavaScript with tests, contact sheets. Not possible: compiling the Mac bundle, signing, notarizing, anything inside Resolume | Follows from the row above |
| Lifetime | The machine is temporary. Work that is not pushed is lost when the session ends | The builder's environment notes |

**The repository is public, and that is approved.** `richerd22/softserve` was created Dec 14, 2026 08:09 UTC with visibility `public` (RUN: `gh api repos/richerd22/softserve`). PLAN said private until stop G. At stop A (Dec 14) the owner answered: name `softserve` yes, public is fine. Source: owner's reply at stop A.

**Who the builder is.** PLAN was written for "Duet". The kickoff was pasted into a Claude Code cloud session, so that is what is running. What that means for the Duet credit is not verified - PLAN says the credit does not cover "Claude Code sessions that Duet starts", and this session was not started by Duet. Check Settings > Usage.

## 2. The plugin format

### Which FFGL version Resolume 7.29 loads

- A plugin that declares FFGL API 2.1 loads in Arena 7.29. Source: SC `src/Plugin.m` line 186 declares `{ 2, 1, ... }`, and SC `README.md` says "Tested on macOS 26 with Arena 7.29".
- The SDK's own examples all declare API 2.1. Source: SDK `source/plugins/Gradients/FFGLGradients.cpp`, `source/plugins/Events/FFGLEvents.cpp`.
- The SDK refuses a major version below 2. Source: SDK `source/lib/ffgl/FFGLPluginInfo.cpp` line 36, `assert( dwAPIMajorVersion >= 2 )`.
- "Plugins compiled with the master branch will work in Resolume 7.3.1 and up." Source: SDK `README.md`.
- Features on master that need a newer host: display names and value-change events need Resolume 7.4.0, dynamic dropdown elements need 7.4.1. Source: SDK `README.md`, "Master branch changes since FFGL 2.2".
- The last tagged SDK release is v2.2. Master is newer and its header mentions "FFGL 2.3" (dynamic display names). Source: `git ls-remote --tags` on SDK; SDK `source/lib/ffgl/FFGL.h` lines 91-93.
- Not verified: any statement from Resolume naming the exact FFGL version 7.29 implements. None was found.
- Proposal: pin SDK master at 5b6e078 and declare API 2.1, as the examples do.

### Which OpenGL version a plugin gets on Mac

- The SDK includes `<OpenGL/gl3.h>` on macOS - the core profile header. Source: SDK `FFGL.h` line 309.
- Every shader in the SDK starts `#version 410 core`. Source: SDK `FFGLGradients.cpp`, `source/lib/ffglquickstart/FFGLPlugin.h` line 213, `FFGLSource.cpp` line 14.
- The SDK Mac build links `-framework OpenGL -framework Carbon -framework AppKit`, C++17, libc++, deployment target 10.15. Source: SDK `build/osx/FFGL.xcconfig`.
- "OpenGL 4.6 extensions" in the SDK README comes from glew, which is not used on macOS. Source: SDK `README.md`; SDK `CMakeLists.txt` ("we need glew (except on macOS)").
- So: write the shader for GLSL 4.10 core. That maps closely to WebGL2 (GLSL ES 3.00) for the shared core file - the mapping is the builder's inference, not verified until M1 and M3.
- Not verified: the context version Resolume 7.29 actually creates on Apple silicon. The probe in M3 should log `glGetString(GL_VERSION)`.
- Resolume 7.29 needs macOS Ventura 13.4 or later. Source: web search summary of the Resolume 7.29 release post (resolume.com/blog/34693) - the post itself was not opened, so treat as not verified.

### The plugin must leave the GL state as it found it

- "FFGL requires us to leave the context in a default state on return." Source: SDK `FFGLGradients.cpp` comments; the SDK supplies scoped bindings for this in `source/lib/ffglex/`.

### How colour pickers are declared - differs from PLAN

- There is no single "colour" parameter kind. A colour is several float parameters in a row: `FF_TYPE_RED`, `FF_TYPE_GREEN`, `FF_TYPE_BLUE` (+ optional `FF_TYPE_ALPHA`), or `FF_TYPE_HUE`, `FF_TYPE_SATURATION`, `FF_TYPE_BRIGHTNESS` (+ optional `FF_TYPE_ALPHA`). Source: SDK `FFGL.h` lines 421-435; SDK `FFGLGradients.cpp` and `FFGLEvents.cpp`.
- For an HSB colour the host treats the group as one picker handled through the hue parameter's id: visibility, display name and value events raised on the hue id affect the whole picker. RGB parameters are each on their own id. Source: SDK `FFGLEvents.cpp`, comments in `Randomize()`.
- **Difference from PLAN (SDK wins, rule 1):** PLAN's contract 2 lists parameters 11-16 as six colours. In the format that is 18 float parameters (6 x 3), so the plugin has 28 parameters, not 16. The order still freezes at stop G; the numbering in PLAN needs updating.
- **Decided in M4:** the pickers are HSB plus alpha, like the SDK examples, so each colour is 4 parameters and the plugin has 34: 0 Flavour, 1 Melt, 2 Swirl, 3 Sprinkles, 4 Pulse, 5 Tub, 6 Follow the beat, 7 Paste flavour, 8 Keep this one, 9 Make your own, 10-33 Colour 1-6 (hue, Sat, Bri, Alpha). Alpha is read but not used yet. Probe row 8 decides whether it stays (if not, 28). The order freezes at stop G.
- Proposal: use HSB triplets, because one id then hides, renames and moves a whole picker. To be confirmed by the probe.
- Not verified: how Resolume 7.29 draws either group (one picker or three sliders). That is probe row "does a colour group show as a picker".

### Other parameter facts the plan leans on

- Parameter names are at most 16 one-byte ASCII characters; longer names are cut. Source: SDK `source/lib/ffgl/FFGLPluginManager.h` comments. All of PLAN's names fit ("Follow the beat" is 15).
- The parameter name is the identity used when a composition is saved; the display name is only what is shown. Source: SDK `README.md`. This is why names and order freeze at stop G.
- A plugin can change a shown name while running: `SetParamDisplayName( id, name, true )`. Source: SDK `FFGLPluginManager.h`; `FFGLEvents.cpp`.
- A plugin can hide a parameter: `SetParamVisibility( id, visible, true )`. Note the example has these calls commented out. Source: SDK `FFGLEvents.cpp`.
- A plugin can change its own values and tell the host: `RaiseParamEvent( id, FF_EVENT_FLAG_VALUE )`, including text and colours. Source: SDK `FFGLEvents.cpp`.
- A plugin can replace a dropdown's list while running: `SetParamElements( id, names, values, true )`, event flag `FF_EVENT_FLAG_ELEMENTS`. Source: SDK `FFGLPluginManager.h` line 349; `FFGL.h` line 449.
- Text parameters arrive as a C string through `SetTextParameter`. Source: SDK `FFGL.cpp` lines 670-683.
- The host gives BPM and bar phase (`SetBeatInfo( bpm, barPhase )`), a clock (`SetTime`, needs `SetTimeSupported( true )`), its name and version (`SetHostInfo`), and FFT data through a buffer parameter with usage `FF_USAGE_FFT`. Source: SDK `FFGL.h`; `source/lib/ffgl/FFGLPluginSDK.h`.
- Phase is the position in a 4-beat bar, 0 to 1. Source: WIKI "3. Get to know the framework better".
- The plugin can write into Resolume's log: `FFGLLog::LogToHost`. Source: SDK `FFGLGradients.cpp`; `FFGL.h` line 88.
- All of the above is what the SDK offers. Whether Resolume 7.29 honours each one is not verified - that is the M3 probe.

### Plugin ID rules

- The ID is exactly 4 characters, not null terminated. The plugin name field is 16 characters. Source: SDK `FFGL.h` lines 471-472.
- The SDK keeps a plain list of the IDs its own examples use: RF01, RM01, OFPX, RS01, RS02, RS03 (and RS04 in the Events example). Source: SDK `build/PluginIds.txt`; `FFGLEvents.cpp`.
- Safety Curtain uses `SCBD`. Source: SC `src/Plugin.m` line 186.
- Not verified: any central registry of IDs. None was found in the SDK or the wiki.
- Proposal: `SFSV` for Soft Serve, and a different one for the probe (`SFPR`). Neither is in the list above. Uniqueness against every third-party plugin cannot be checked.

### The install folder

- SDK: copy the bundle to `~/Documents/Resolume/Extra Effects`. Source: SDK `README.md`, Mac quickstart.
- Safety Curtain, which is installed and working on Arena 7.29: `~/Documents/Resolume Arena/Extra Effects/Safety Curtain/` and the same under `Resolume Avenue`. Its installer looks for both host folders. Source: SC `build.sh` (install step), `src/App.m` lines 21-34, `docs/user-guide.md`.
- These two disagree on the folder name. SC is the one tested on 7.29, so use SC's path.
- So the Flavours folder (proposal): `~/Documents/Resolume Arena/Extra Effects/Soft Serve/Flavours/`, bundle beside it as `Soft Serve/SoftServe.bundle`. A bundle inside a subfolder of Extra Effects does load - SC does exactly that. Source: SC `build.sh`.
- Resolume loads plugins at launch; restart after every install. Source: SC `docs/developing.md`.
- Not verified: whether the plugin may write a file there. SC only reads there, and its installer needs the Documents permission prompt. Source: SC `docs/how-it-works.md`, `build.sh` (NSDocumentsFolderUsageDescription). That is a probe row.

### Mac build and release, as Safety Curtain does it

- One shell script, clang only, no Xcode project: `-arch arm64 -arch x86_64 -mmacosx-version-min=11.0`, `clang -bundle`, an Info.plist written by the script with package type `BNDL`. Source: SC `build.sh`.
- Apple silicon Resolume cannot load an Intel-only plugin, so the bundle must be universal. Source: SDK `README.md`.
- Soft Serve uses the SDK, which is C++ - so `clang++ -std=c++17` over the SDK's `source/lib` files plus the plugin. The SDK's own flags are in `build/osx/FFGL.xcconfig`. A clang-only build of the SDK has not been tried - not verified until M3.
- Signing: `codesign --force --options runtime --timestamp --sign "$SIGN_ID"`; ad-hoc signature for local builds. Source: SC `build.sh`.
- Release: notarize the plugin folder zip, staple, rebuild the installer app around it, notarize and staple the app. `spctl` reports a plugin bundle as "rejected (not an app)" and that is expected. Source: SC `tools/release.sh`, `docs/developing.md`.
- Bundle identifiers follow `fyi.cold.ffgl.SafetyCurtain`. Source: SC `build.sh`. Proposal: `fyi.cold.ffgl.SoftServe`.
- A hazard SC hit: Resolume loads a plugin library, asks what it is, and unloads it again. Work queued from the plugin crashed Resolume until the image was pinned. Source: SC `docs/how-it-works.md`. Soft Serve should queue nothing outside the host's calls.

### Licences

- FFGL SDK: BSD 3-clause, "Copyright 2023 FreeFrame". Source and binary redistribution must keep the copyright notice, the conditions and the disclaimer; binary form must reproduce them in the documentation or other materials. Source: SDK `LICENSE.md`; `FFGL.h` lines 15-38.
- Safety Curtain: MIT, "Copyright (c) 2026 Third Polar Arch". Source: SC `LICENSE`.
- PLAN M7 asks for the same licence as SC with the SDK's notice kept. MIT plus a bundled BSD 3-clause notice is the result. Source: PLAN.

## 3. How curtain.cold.fyi is hosted (needed at M5)

- GitHub Pages, published from the `site/` folder by a GitHub Actions workflow, `.github/workflows/pages.yml`. Source: SC `README.md`, `.github/workflows/pages.yml`.
- That means "the same hosting" for Soft Serve needs a workflow, and rule 4 says no workflow without a stop. It belongs in stop E.
- There is no CNAME file in the SC repository, so the custom domain is set in the repository's Pages settings or elsewhere. Source: RUN: file listing of SC. Where the DNS record lives is not verified.
- GitHub Pages on a private repository depends on the account's plan - not verified for richerd22.

## 4. The name check

- Juicebar: all 356 listed items were read on Dec 14 (browse pages 1 to 40). Nothing is called Soft Serve. Nearest names: SoftCropper and SoftTile (both effects). Source: JB `/browse/1` to `/browse/40`.
- Juicebar does have gradient plugins: ColorGradient, QuadGradient, Gradient Cloner, GradientColorize. Names only - not opened. Source: JB browse pages.
- Resolume's plugin list post: no Soft Serve. Source: LIST.
- Resolume's bundled example source is called "Gradient Example". Source: SDK `FFGLGradients.cpp`.
- Web searches for "Soft Serve" with Resolume, FFGL, FreeFrame, VJ, TouchDesigner, ISF, After Effects, VST and GitHub returned no VJ tool or plugin by that name. Source: four web searches, Dec 14.
- Outside VJ software: Soft Serve is a well known open source Git server by Charm (github.com/charmbracelet/soft-serve, binary `soft`). Different field. It does mean a repo or search for "soft-serve" on GitHub lands there first. Source: web search, Dec 14.
- Outside software: SoftServe is also a large IT services company - from the builder's memory, not verified.
- Not checked: trademark registers, the Resolume forum (see below), Gumroad, Patreon.
- Result: no clash found in Resolume plugins, FFGL or VJ software. Not a legal clearance.

## 5. Juicebar and the forum list

- Juicebar calls itself "the official marketplace for Resolume", a collaboration between Resolume, Eyesupply and Haute Technique, run by Juicebar B.V. in Eindhoven. Source: JB home, `/about`; resolume.com/blog/19494.
- How it takes outside plugins, in its own words: "I have my own plugin. Can I put it in your store? Yes you can. Please contact us, send us a demo and we'll schedule a call to get to know each other better." Contact: contact@get-juicebar.com. Source: JB `/faq`, `/contact`.
- "Each and every plugin is checked by us ... We check and screen every developer." Source: JB `/faq`.
- It lists free plugins: 9 on the free page on Dec 14, six of them by Haute, plus ioGenerative and Dan Chelger. Source: JB `/free`.
- **Conflict with the promise:** plugins from Juicebar are installed by the Juicebar app, need a signed-in account, and "are secured by a license check and thus need Juicebar with a valid account to work properly". Source: JB `/faq`. Soft Serve promises no account and no licence key (PLAN). Whether a free plugin on Juicebar can skip that check is not verified - it is the first question for the M9 note.
- Juicebar supports Resolume Avenue and Arena. Source: JB `/faq`.
- Resolume's blog post about Juicebar says nothing about submissions - it is three sentences and a link. Source: resolume.com/blog/19494.
- The plugin list: the blog post LIST says "This list contains all the FFGL effects for Resolume we know about at the moment. Most of them are free, some are premium", grouped by Resolume version, each entry a name and a link, some marked Mac only or Windows only. Several entries are GitHub repositories. Source: LIST.
- **Not verified - the forum thread.** resolume.com/forum/viewtopic.php?p=48455 and two other forum pages returned HTTP 403 to automated reads, twice. So how an entry gets added (search snippets suggest people post in the thread and a moderator replies "Added them to the list") is from search snippets only. Someone with a browser should read the thread before M9.

## 6. Other things PLAN says that the sources change or sharpen

- PLAN: "Parameter kinds: slider, switch, button, dropdown, text, file, whole number, colour." The header has no single colour kind - see section 2. Source: SDK `FFGL.h`.
- PLAN: "The format added changing display names in version 2.3." Confirmed in the header comment; the README puts the host requirement at Resolume 7.4.0. Source: SDK `FFGL.h` lines 91-93, `README.md`.
- PLAN says the Mac build must be clang only with no cmake. The SDK ships an Xcode project and CMake files, neither needed - the library is plain C++ files. Source: SDK `build/osx`, `CMakeLists.txt`, `source/lib`.
- PLAN's repository layout calls the folder `soft-serve`. The repository that exists is `softserve`. Source: PLAN; RUN.
