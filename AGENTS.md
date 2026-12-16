# Working on JoyGlide

Reply in the contributor's language. Keep public user-facing documentation in English and Japanese. Read README.md, README.ja.md and SECURITY.md before changing input or permissions.

## Purpose

JoyGlide maps one-handed controller input to macOS mouse and keyboard actions. Preserve the default A click and ZR scroll on the right, right directional button click and ZL scroll on the left. Users must be able to stop output from the JG menu. Prefer small changes that improve pointing, reading, switching apps and recovery after disconnects.

## Where to work

| Area | Files |
| --- | --- |
| Bluetooth and report decoding | `src/controllers/` (Switch 2 BLE and original Joy-Con HID) |
| Motion, gestures, macros and event output | `src/input/` |
| App lifecycle and UI | `src/main.m`, `src/ui/` |
| Local HTTP and configuration validation | `src/web/` |
| Tests | `tests/` |
| Configuration, icon, backup utilities | `config/`, `resources/`, `scripts/` |
| Guides and README assets | `guides/`, `assets/` |
| Static Studio | docs/index.html, docs/app.js, docs/i18n.js, docs/style.css |

## Development loop

1. Inspect the working tree and preserve unrelated work. Work on main unless a separate branch is requested. Keep the app name and bundle identifier stable. Preserve existing stored button indices and action IDs.
2. Add a regression test for changes to input, macros or request validation. Run `./Dev.command check` and `node --check docs/app.js`. See [development](guides/DEVELOPMENT.md) for signing choices. Only use `./Dev.command` when installing on the current Mac is intended.
3. For UI changes test both capture paths, cancellation, the full assignment grid, existing drafts and the two-controller mode. For live tests use harmless actions, restore the previous mapping and disclose what hardware was actually tested.
4. Pushing docs/ to main automatically publishes Studio. Confirm publication is intended before pushing. Verify release links, app version and both READMEs when packaging. Never publish a private signing key, local build directory, connection code or personal configuration.

## Security invariants

- Keep the listener on loopback. Validate Host, Origin, size, credential and typed configuration before changing state. Do not relax checks to test from localhost.
- Keep recording explicit, focused and cancellable. A browser request must never directly synthesize input. Preserve local confirmation, per-step validation and cancellation on pause or disconnect.
- Do not log input events, clipboard contents or session credentials. Use synthetic examples in tests and reports. Never suggest disabling Gatekeeper, SIP or privacy controls.
- Do not introduce external scripts, trackers or unnecessary dependencies. Verify provenance and licenses before importing code or assets. Report vulnerabilities privately.

## Next priorities

Test Bluetooth reconnects, sleep/wake, accessibility persistence and hardware-specific mappings. Improve permission guidance, English UI coverage and release signing. Document observed limitations before expanding the supported-device list.
