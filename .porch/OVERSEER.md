# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. Photo: Model XIAO-nRF52840. Switch remains disconnected.
- FLASH SUCCEEDED: final job flash-xiao-test report verifies the approved copy ran once, exit 0, at 2026-11-13T21:39:14Z. It supersedes the job's earlier no-flash report.
- The selected board returned from bootloader USB 2886:0045 to application USB 2886:8045, same serial B90DD3A223F1946B and location 0x01100000; /dev/cu.usbmodem1101 returned and /Volumes/XIAO-SENSE disappeared. No retry occurred.
- The volume disappearance seen by the Overseer was consistent with the completed flash. The earlier request for Seth to reset again is withdrawn; no reset is needed.
- BLE advertising, pairing, physical button behavior, and TV support remain untested. Expected BLE name: Open Clicker Button.
- Bootloader 0.6.1 (November 12, 2021), SoftDevice S140 7.3.0, Board ID Seeed_XIAO_nRF52840_Sense. Neither was updated. Software identity does not prove physical Sense variant.
- Mac SSH: sethgho@100.64.185.78.
- Standalone source: /home/wilson/dev/open-clicker-xiao-button, branch bench/xiao-button-test, commits 856987d and 3de85cf; unmerged/unpushed.
- Stack: Seeed nRF52 1.1.13, Bluefruit 0.21.0, S140 7.3.0. Application-only UF2. Two clean builds matched.
- Checks passed: 12 logic scenarios, 6 UF2 tests, ShellCheck. The test sends one Volume Increment tap per debounced press with explicit release; requires stable release on startup/reconnect; queues no disconnected taps.
- Artifacts: /home/wilson/porch-files/out/open-clicker-button.uf2; adjacent open-clicker-button-report.md, open-clicker-button-instructions.md, open-clicker-button-flash-report.md.
- Mac artifact: /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2. SHA256 8351c074972182ca41eff4420a4b175cce396233ad7b5a68d9b052d84dd324d4.
- Private partial backup: /Users/sethgho/dev/open-clicker-bench/local/backups/xiao-before-button-20261113T205755Z/. Never commit/publish readback.
- No pairing, HID test, or serial-port open occurred. Original dirty checkout and ESP32-C6 firmware untouched. Website health unchecked.

## Decisions

- Product: nRF52840 BLE TV remote; factory PCBA for solder-free Kit.
- Every deployment, push, and firmware flash requires approval. Seth's approved one-board application flash has now been executed once; no further write is authorized by it.
- Verified wiring: D0 = P0.02 = Arduino 0, top-left with components facing up and USB at top; switch to GND, right side second pad from top. Internal pull-up; no external resistor/diode.
- Wire only unpowered with secure insulated connections. USB power initially; second board disconnected. Never connect the switch to power, Reset, or battery pads.
- First HID target: computer at low volume with playback stopped, then TV. Bench pairing lacks a production pairing window and MITM protection.

## Next

- Tell Seth the final flash succeeded and withdraw the prior reset request.
- Seth must disconnect USB before wiring one switch contact to D0 and the other to GND. Inspect connections before restoring power.
- Then test discovery/pairing, no unsolicited volume changes, one tap per press, no repeat during five-second hold, and no automatic tap on reconnect while held. Disconnect USB if volume repeats.
