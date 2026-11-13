# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. Photo: Model XIAO-nRF52840.
- One board is connected to his Mac (SSH sethgho@100.64.185.78). Switch remains disconnected.
- Bootloader volume /Volumes/XIAO-SENSE: bootloader 0.6.1 (November 12, 2021), SoftDevice S140 7.3.0, Board ID Seeed_XIAO_nRF52840_Sense, USB 2886:0045, serial B90DD3A223F1946B. Software identity does not prove physical Sense variant.
- Original application USB: 2886:8045, /dev/cu.usbmodem1101.
- Standalone firmware: /home/wilson/dev/open-clicker-xiao-button, branch bench/xiao-button-test, commits 856987d and 3de85cf. Neither merged nor pushed.
- Stack: Seeed nRF52 1.1.13, Bluefruit 0.21.0, S140 7.3.0. UF2 writes application space only. Two clean builds matched.
- Checks passed: 12 logic scenarios, 6 UF2 tests, ShellCheck. Physical operation/pairing/TV support are untested.
- Firmware sends one Volume Increment tap per debounced press with explicit release, requires stable release on startup/reconnect, and queues no disconnected taps.
- Artifacts/report/instructions: /home/wilson/porch-files/out/open-clicker-button.{uf2}, open-clicker-button-report.md, open-clicker-button-instructions.md.
- Mac artifact: /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2. SHA256 8351c074972182ca41eff4420a4b175cce396233ad7b5a68d9b052d84dd324d4.
- Private partial backup: /Users/sethgho/dev/open-clicker-bench/local/backups/xiao-before-button-20261113T205755Z/. Never commit or publish readback.
- Before this approval, no job flashed or reset the board; readback hashes remained unchanged. Flash outcome is not yet known.
- Original checkout has unrelated modifications; preserve them. ESP32-C6 firmware remains untouched by bench work.
- Hardware records: hardware/README.md. Older history: shared memory open-remote-project.md. Website deployment health unchecked.

## Decisions

- Product: nRF52840 BLE TV remote; factory PCBA for solder-free Kit.
- Every deployment, push, and firmware flash requires approval.
- Seth approved this one-button UF2 flash through the approval card. Authorization covers this selected board's application write and automatic restart only; no pairing, other board, bootloader update, push, or website deployment.
- Wiring verified: D0 = P0.02 = Arduino 0, top-left with USB at top; switch to GND, right side second pad from top. Internal pull-up, no external resistor/diode.
- Wire only unpowered with secure insulated connections; USB power initially, second board disconnected.
- First HID target: computer at low volume, then TV. Bench pairing has no production pairing window or MITM protection.

## Next

- Execute approved flash only after rechecking board/volume identity, sole connected candidate, backup availability, and UF2 checksum. Stop on mismatch or missing volume; never create the volume directory.
- Authorized command: ssh sethgho@100.64.185.78 '/bin/cp -X /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2 /Volumes/XIAO-SENSE/NEW.UF2'
- Verify USB application return without pairing or serial-port opening. Do not retry ambiguous writes automatically.
- Keep switch disconnected until unpowered wiring instructions are given. Then test pairing, deliberate tap, hold, and reconnect behavior with Seth.
