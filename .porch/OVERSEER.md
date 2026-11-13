# Open Clicker: Overseer notes

## State

- Seth reports that two nRF52840 modules have arrived. He has only one Brown switch.
- Exact module model and revision are not yet confirmed. The planned bench order listed Seeed XIAO nRF52840, non-Sense.
- Hardware records are in hardware/README.md. Older project history is in shared memory open-remote-project.md.
- The working tree contains many existing modified files and two untracked persistence files. Leave them intact.
- This run made no firmware or deployment changes. Current deployment health was not checked.

## Decisions

- Product direction from prior history: nRF52840, BLE TV remote, factory-assembled boards for the solder-free Kit.
- Every deployment and push needs approval under this project's policy.

## Next

- Confirm the arrived board model before selecting firmware or GPIO pins.
- One switch is sufficient for an initial one-button BLE test; it does not provide a complete remote.
- Prepare the nRF52840 bench test when Seth is ready. Do not reuse the ESP32 firmware binary.
