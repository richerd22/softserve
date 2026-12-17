# Hand-off - the MacBook part

For the chat that works on the MacBook. Everything that can be done without a Mac is done
and pushed on the branch `claude/vigilant-gates-m8kv0k` of github.com/richerd22/softserve
(it is also the repository's default branch - there is no `main`).
Read `BUILD-LOG.md` for what was checked and how. The plan is the Notion page
"Soft Serve - Spec + Build Plan v0.2".

## What the owner has already said yes to (Dec 17)

- The look, the site, the flavour cut (96 in 12 tubs, made by the builder - see `flavours/candidates/CUT.md`).
- Hosting the site on GitHub Pages at softserve.cold.fyi (stop E). The workflow is in `.github/workflows/pages.yml`.
- The Windows build workflow (stop H). Nobody tests on Windows yet; maybe the Bijou PC after a run, nothing on the owner's own machines. The download must say "built, not tested on Windows".
- "Let's just get it done and live" - release and go live once it works in Resolume.

Still never by an agent: sending the Juicebar note or the forum post (`docs/drafts/`, stop I).
Spending money and installing software on the MacBook still need a yes for that exact thing.

## On the MacBook - in order

The MacBook has: Apple command line tools (clang), a Developer ID Application certificate,
notarytool. No Xcode, no cmake. Node is needed for `tools/build.mjs --check` (if it is not
installed, that check is skipped by `plugin/build-mac.sh`; do not install it without a yes).

1. **Get the code.** `git clone https://github.com/richerd22/softserve ~/Developer/softserve`
   (or pull, if the folder exists).
2. **Build.** Quit Resolume. `plugin/build-mac.sh` - makes `build/Soft Serve/` and
   `build/Soft Serve.app`. This script and `installer/App.m` have never been run: expect
   small compile fixes. Fix, commit, push.
3. **Probe (stop C).** `plugin/build-mac.sh probe install`, then follow `probe/PROBE.md`
   row by row in Resolume. Fill the Result column, commit it. If a row fails, use the
   plan's fallback table and change the plugin.
4. **Plugin in Resolume.** `plugin/build-mac.sh install`. Check the M3/M4 "done when":
   - Soft Serve shows under Sources; a clip plays on a layer.
   - Frame rate at 3840 x 2160 with Sprinkles up, written in BUILD-LOG.md (target 60).
   - A code copied from the site, pasted into Paste flavour, looks the same.
   - Keep this one makes a file in `Extra Effects/Soft Serve/Flavours/` that loads after restarting Resolume.
   - A broken code changes nothing and crashes nothing (the log says why).
   - One hour with Follow the beat on: memory flat (Activity Monitor, Arena's memory).
   - All 12 tubs and 96 flavours are on the Tub list and the knob.
5. **Stop D - the owner plays it.** First run the RLATH RIG backup, then add Flavour and
   Melt to device knobs 2 and 4 in a **copy** of RLATH RIG. Never touch the Bijou preset.
   The owner plays for five minutes on the APC and picks the Swirl button.
6. **Release (stop G, already a yes).**
   `SIGN_ID="Developer ID Application: ... (TEAMID)" NOTARY_PROFILE=<profile> tools/release.sh`
   Then from a clean user folder: Gatekeeper opens the app with no warning, Install works,
   the plugin loads. Then publish a GitHub release `v1.0.0` with `build/SoftServe.zip` and
   `build/SoftServe-folder.zip`. The README and the site link to
   `releases/latest`. After that, take the "1.0 is not out yet" lines out of
   `site/index.template.html` and `README.md`, run `node tools/build.mjs`, commit, push.
   From here the flavour format and the parameter order never break.
7. **Icon.** `installer/AppIcon.icns` does not exist; the app has the default icon until
   someone makes one. Optional for 1.0.

## On GitHub and DNS - the owner's clicks

The builder's GitHub access could not change repository settings. In a browser:

1. github.com/richerd22/softserve > Settings > Pages > Source: **GitHub Actions**.
2. Same page > Custom domain: `softserve.cold.fyi`, then tick Enforce HTTPS once offered.
3. At the DNS host for cold.fyi: a CNAME record `softserve` -> `richerd22.github.io`
   (GitHub's documented way for a subdomain; how curtain.cold.fyi was set up is not
   written in that repository - match it if it differs).
4. Actions > Site > Run workflow (or push anything under `site/`).
5. Add softserve.cold.fyi to the Domain Registry.

## Windows

Actions > Windows build > Run workflow. The result is an artifact named
`SoftServe-windows-not-tested` on that run. If someone tries it (Bijou PC, after a show):
put the `Soft Serve` folder in `Documents\Resolume Arena\Extra Effects\`, open Resolume,
check it is under Sources and renders. Write what happened in BUILD-LOG.md.

## Checks that run anywhere

`sh tools/test-all.sh` - flavour tests on both sides, the cross-check, and on Linux the
plugin in a test host and the site checks. Run it after any change.
