# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards, one Brown Choc switch, and unidentified small support boards. Photo confirms XIAO-nRF52840; software Sense identity does not prove physical variant.
- One-button test FLASHED successfully once under Seth's approval, verified 2026-11-13T21:39:14Z. Copy exit 0; USB returned from 2886:0045 to 2886:8045 with same serial B90DD3A223F1946B and /dev/cu.usbmodem1101. Bootloader drive disappeared normally. No more reset/flash is needed.
- Earlier worker no-flash report and Overseer reset request were superseded by the final successful report.
- BLE advertising, pairing, switch behavior, and TV support remain untested. Expected BLE name: Open Clicker Button. Switch remains disconnected as last known.
- Mac SSH: sethgho@100.64.185.78. Bootloader 0.6.1 (November 12, 2021), SoftDevice S140 7.3.0; neither updated.
- Source worktree /home/wilson/dev/open-clicker-xiao-button, branch bench/xiao-button-test. Local commits 856987d, 3de85cf; diagram commit 531c06d. Unmerged/unpushed.
- Stack Seeed nRF52 1.1.13 / Bluefruit 0.21.0 / S140 7.3.0. Application-only UF2. Two builds matched; 12 logic scenarios, 6 UF2 tests, ShellCheck passed.
- One Volume Increment tap per debounced press; explicit release; stable-release gate on startup/reconnect; no queued disconnected taps.
- UF2 /home/wilson/porch-files/out/open-clicker-button.uf2. Report, instructions, flash report alongside it.
- Mac UF2 /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2. SHA256 8351c074972182ca41eff4420a4b175cce396233ad7b5a68d9b052d84dd324d4.
- Private partial backup /Users/sethgho/dev/open-clicker-bench/local/backups/xiao-before-button-20261113T205755Z/. Never commit/publish readback.
- Job xiao-wiring-diagram created and inspected accurate two-wire SVG and PNG, plus instructions. Copies in /home/wilson/porch-files/out/ and /home/wilson/.porch/files/out/, basename open-clicker-button-wiring.{png,svg,md}. Source under firmware/xiao-button/docs/ in isolated worktree.
- Diagram uses a simplified two-contact switch symbol, not an assumed underside layout. Support-board type and exact switch underside remain unidentified.
- Porch serves the delivery copies at /files/out/open-clicker-button-wiring.png (also .svg and .md).
- No pairing/HID tests or serial-port opens. Original dirty checkout and ESP32-C6 firmware untouched. Website health unchecked.

## Decisions

- Product: nRF52840 BLE TV remote; factory PCBA for solder-free Kit.
- Deployment/push/flash requires approval. The one-board flash approval has been used once; no additional write authorized.
- Wiring: D0/P0.02/Arduino 0 (top-left, components up, USB at top) → switch electrical contact; other contact → GND (right side second pad down). Internal pull-up; no resistor/diode needed.
- Wire only unpowered, with secure insulated connections; USB power initially, second XIAO disconnected. Leave supply, Reset, and battery pads unused.
- Extra board is not required. Breadboard/perfboard use needs proper headers/pins, not bare pads resting against it. Do not assume support-board wiring or Choc fit.
- First HID target: computer at low volume, playback stopped; TV later. Bench pairing lacks production window/MITM protection.

## Next

- Deliver diagram. Ask for top/bottom photos of support boards and underside of switch before a board-specific layout.
- Seth must disconnect USB before wiring; inspect a photo of completed connections before power returns.
- Then test discovery/pairing, no unsolicited volume changes, one tap per press, no five-second-hold repeat, and no automatic tap on reconnect while held. Disconnect USB if volume repeats.
