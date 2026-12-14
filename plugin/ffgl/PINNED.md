# FFGL SDK - pinned copy

These are the `source/lib/ffgl` and `source/lib/ffglex` folders of
https://github.com/resolume/ffgl at commit
`5b6e07840277df9ec35a228b9eb067636316350f` (master, Sep 18, 2026),
unchanged. The SDK's licence is in `LICENSE.md` next to this file and must ship
with every binary.

Not copied: `ffglquickstart` (Soft Serve does not use it), the Xcode and Visual
Studio projects, CMake files, glew. Soft Serve compiles these files directly - see
`plugin/build-mac.sh` and `plugin/sdk.cpp`.

To update: copy the two folders from a newer commit, change the hash above, run
the tests and the Linux host check, and write the change in BUILD-LOG.md.
