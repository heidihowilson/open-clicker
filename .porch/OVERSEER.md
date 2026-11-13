# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. Photo: Model XIAO-nRF52840. Switch remains disconnected.
- Mac: SSH sethgho@100.64.185.78. Selected USB serial B90DD3A223F1946B.
- Bootloader identity verified: 0.6.1 (November 12, 2021), SoftDevice S140 7.3.0, Board ID Seeed_XIAO_nRF52840_Sense. Software identity does not prove physical Sense variant.
- Job flash-xiao-test reported matching prechecks but NO FLASH: the worker lacked its own approval event and requested another card. Do not repeat approval requests; Seth already approved the selected flash here.
- Overseer then rechecked INFO_UF2.TXT and artifact checksum successfully. Before any write, the next inspection showed USB application PID 0x8045, serial B90DD3A223F1946B, and diskutil could not find /Volumes/XIAO-SENSE. The reason for leaving bootloader mode is unknown. No flash command was executed by the Overseer.
- Current application identity/function remains unverified; do not claim test firmware is loaded.
- Standalone source: /home/wilson/dev/open-clicker-xiao-button, branch bench/xiao-button-test, commits 856987d and 3de85cf; unmerged/unpushed.
- Stack: Seeed nRF52 1.1.13, Bluefruit 0.21.0, S140 7.3.0. Application-only UF2. Two clean builds matched.
- Checks passed: 12 logic scenarios, 6 UF2 tests, ShellCheck. Physical operation/pairing/TV support untested.
- Test sends one Volume Increment tap per debounced press with explicit release, requires stable release on startup/reconnect, and queues no disconnected taps. Expected BLE name: Open Clicker Button.
- Artifacts: /home/wilson/porch-files/out/open-clicker-button.uf2; adjacent open-clicker-button-report.md and open-clicker-button-instructions.md.
- Mac artifact: /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2. SHA256 8351c074972182ca41eff4420a4b175cce396233ad7b5a68d9b052d84dd324d4.
- Private partial backup: /Users/sethgho/dev/open-clicker-bench/local/backups/xiao-before-button-20261113T205755Z/. Never commit/publish readback.
- Original checkout has unrelated modifications; preserve them. ESP32-C6 firmware untouched by bench work. Website health unchecked.

## Decisions

- Product: nRF52840 BLE TV remote; factory PCBA for solder-free Kit.
- Every deployment, push, and firmware flash requires approval.
- Seth approved this selected board's one-button application flash and automatic restart. No pairing, other board, bootloader update, push, or website deploy is authorized. Approval has not been used for a write.
- Verified wiring: D0 = P0.02 = Arduino 0, top-left with USB at top; switch to GND, right side second pad from top. Internal pull-up; no external resistor/diode.
- Wire only unpowered with secure insulated connections; USB power initially, second board disconnected.
- First HID target: computer at low volume, then TV. Bench pairing lacks a production pairing window and MITM protection.

## Next

- Ask Seth to double-press Reset again; the required bootloader volume disappeared before writing.
- Recheck sole selected device, mounted volume, identity, backup, and UF2 checksum. Stop on mismatch; never create a volume directory.
- Execute the already-approved flash in the approval-owning Overseer context; the worker did not inherit the approval event.
- Authorized command: ssh sethgho@100.64.185.78 '/bin/cp -X /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2 /Volumes/XIAO-SENSE/NEW.UF2'
- Verify USB application return without pairing or serial access. Do not retry ambiguous writes automatically.
- Keep switch disconnected until unpowered wiring instructions are given. Later test pairing, deliberate tap, hold, and reconnect with Seth.
