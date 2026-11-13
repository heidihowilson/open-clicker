# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch. His photo shows Model: XIAO-nRF52840.
- Job identify-xiao confirmed one board connected to Seth's Mac (sethgho@100.64.185.78).
- USB reports Seeed XIAO nRF52840 Sense, VID:PID 2886:8045. USB software naming does not establish the physical Sense variant.
- Serial interfaces: /dev/cu.usbmodem1101 and /dev/tty.usbmodem1101. ioreg associates both with the XIAO.
- No bootloader volume or INFO_UF2.TXT was mounted. Hardware revision, application version, and bootloader version remain unknown.
- Existing repo firmware targets ESP32-C6. No nRF toolchain or firmware was found in the job's checked Mac locations.
- The identification job changed no files or board state. It opened no serial port, reset nothing, and flashed nothing.
- Hardware records are in hardware/README.md. Older history is in shared memory open-remote-project.md.
- The working tree contains many existing modified files and two untracked persistence files. Leave them intact.
- Current deployment health was not checked.

## Decisions

- Product direction from prior history: nRF52840, BLE TV remote, factory-assembled boards for the solder-free Kit.
- Every deployment and push needs approval under this project's policy.
- Keep the switch disconnected until the one-button test firmware and wiring are reviewed. Do not reuse ESP32 firmware binaries.

## Next

- Ask Seth to double-press the XIAO Reset button so we can read the bootloader's INFO_UF2.TXT. No flashing yet.
- Prepare a separate XIAO one-button BLE HID test when requested. Candidate stack: Seeed nRF52/Bluefruit.
- Candidate wiring: D0/P0.02 to switch to GND, internal pull-up, debounce, explicit HID press/release. Verify before use.
