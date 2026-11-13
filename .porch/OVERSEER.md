# Open Clicker: Overseer notes

## State

- Seth has two Seeed XIAO nRF52840 boards and one Brown switch.
- Seth confirmed the planned XIAO boards. His photo shows a Seeed Studio board marked Model: XIAO-nRF52840. Hardware revision remains unchecked.
- Hardware records are in hardware/README.md. Older project history is in shared memory open-remote-project.md.
- The working tree contains many existing modified files and two untracked persistence files. Leave them intact.
- No firmware or deployment changes occurred during arrival and identification. Current deployment health was not checked.

## Decisions

- Product direction from prior history: nRF52840, BLE TV remote, factory-assembled boards for the solder-free Kit.
- Every deployment and push needs approval under this project's policy.

## Next

- Connect one XIAO to the Mac with a USB data cable. Identify its USB interface and bootloader before flashing.
- One switch is sufficient for an initial one-button BLE test; it does not provide a complete remote.
- Prepare the nRF52840 bench test when Seth is ready. Do not reuse the ESP32 firmware binary.
