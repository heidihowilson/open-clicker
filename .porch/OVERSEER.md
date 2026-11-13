# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. His photo shows Model: XIAO-nRF52840.
- One board is connected to Seth's Mac (SSH sethgho@100.64.185.78). Seth double-pressed Reset; bootloader mounted at /Volumes/XIAO-SENSE.
- Verified bootloader 0.6.1 (November 12, 2021), SoftDevice S140 7.3.0, Board ID Seeed_XIAO_nRF52840_Sense, boot USB 2886:0045. Software identity does not prove physical Sense variant.
- Application-mode USB was 2886:8045, serial /dev/cu.usbmodem1101.
- Job xiao-button-test prepared and compiled standalone firmware in /home/wilson/dev/open-clicker-xiao-button, branch bench/xiao-button-test, commits 856987d and 3de85cf. Neither merged nor pushed.
- Stack: Seeed nRF52 1.1.13, Bluefruit 0.21.0, S140 7.3.0. UF2 writes only application space, not bootloader or SoftDevice. Two clean builds matched.
- Checks passed: 12 logic scenarios, 6 UF2 tests, ShellCheck. Pairing and physical/TV operation remain untested.
- Action: one Volume Increment tap per debounced press, explicit release, stable-release requirement on startup/reconnect, no queued disconnected taps.
- UF2: /home/wilson/porch-files/out/open-clicker-button.uf2. Report and instructions sit beside it as open-clicker-button-report.md and open-clicker-button-instructions.md.
- Mac artifact: /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2. SHA256 8351c074972182ca41eff4420a4b175cce396233ad7b5a68d9b052d84dd324d4.
- Private pre-flash backup: /Users/sethgho/dev/open-clicker-bench/local/backups/xiao-before-button-20261113T205755Z/. CURRENT.UF2 is not a complete chip backup. Never commit or publish it.
- No flash, reset by the jobs, serial-port open, bootloader change, or deployment occurred. Board readback hashes remained unchanged.
- Original checkout has many unrelated modifications; leave them intact. Existing ESP32-C6 firmware was not changed.
- Hardware records: hardware/README.md. Older history: shared memory open-remote-project.md. Deployment health was not checked.

## Decisions

- Product direction: nRF52840, BLE TV remote, factory-assembled boards for the solder-free Kit.
- Every deployment, push, and firmware flash needs approval under project policy.
- Verified wiring: D0 = P0.02 = Arduino 0, top-left pad with USB at top; switch to GND (right side, second pad from top). Internal pull-up; no external resistor or diode for this test.
- Wire only unpowered, using secure insulated connections. USB power only initially; second board disconnected.
- First HID target is a computer at low volume, then TV. Bench pairing lacks a production pairing window and MITM protection.

## Next

- Request approval to flash the compiled one-button UF2. Do not act before approval.
- Before writing, recheck selected board/volume identity and artifact checksum. Stop if the expected volume is absent or identity differs.
- Approved flash command: ssh sethgho@100.64.185.78 '/bin/cp -X /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2 /Volumes/XIAO-SENSE/NEW.UF2'
- Keep the switch disconnected until wiring instructions are given. Then test pairing, intentional press/release, held-button behavior, and reconnect behavior.
