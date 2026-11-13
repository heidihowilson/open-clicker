# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. His photo shows Model: XIAO-nRF52840.
- One board is connected to Seth's Mac (SSH sethgho@100.64.185.78).
- After Seth double-pressed Reset, job read-xiao-bootloader verified /Volumes/XIAO-SENSE, containing INFO_UF2.TXT and CURRENT.UF2.
- Bootloader 0.6.1, dated November 12, 2021; SoftDevice S140 7.3.0. Model Seeed XIAO nRF52840; Board ID Seeed_XIAO_nRF52840_Sense; bootloader USB VID:PID 2886:0045.
- Application-mode USB previously reported Seeed XIAO nRF52840 Sense, VID:PID 2886:8045, serial paths /dev/cu.usbmodem1101 and /dev/tty.usbmodem1101.
- Software identifiers do not prove the physical Sense variant. Hardware revision and application version remain unknown.
- Existing repo firmware targets ESP32-C6. No nRF toolchain or firmware was found in the earlier job's checked Mac locations.
- Both identification jobs changed no files or board state, opened no serial ports, and flashed nothing. Seth performed the Reset action.
- Hardware records: hardware/README.md. Older history: shared memory open-remote-project.md.
- Working tree contains many existing modified files and two untracked persistence files. Leave them intact.
- Current deployment health was not checked.

## Decisions

- Product direction from prior history: nRF52840, BLE TV remote, factory-assembled boards for the solder-free Kit.
- Every deployment and push needs approval under this project's policy.
- Keep the switch disconnected until the one-button test firmware and wiring are reviewed. Do not reuse ESP32 firmware binaries.

## Next

- Prepare and compile a separate XIAO one-button BLE HID bench test; no flash without approval. Candidate stack: Seeed nRF52/Bluefruit.
- Verify D0/P0.02-to-GND switch wiring, internal pull-up, debounce, and explicit HID press/release before use.
- Preserve the current UF2 before any later approved flash, where the bootloader permits readback.
