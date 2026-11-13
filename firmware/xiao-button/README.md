# XIAO one-button BLE bench test

This standalone test does not change the ESP32-C6 application or its build tools.
**Build only. Do not flash, reset, or connect the switch during preparation.**
A later flash needs separate approval. Do not update the bootloader.

## Selected stack and compatibility

- Seeed nRF52 Boards **1.1.13**, not the mbed-enabled package.
- Bundled Bluefruit **0.21.0**, TinyUSB **1.7.0**, and nRFCrypto **0.0.5**.
- S140 **7.3.0**, firmware ID **0x0123**; GCC **9.2.1**, release **9-2019q4**.
- Arduino CLI **1.3.1** and CMSIS **5.7.0**.
- FQBN: `Seeeduino:nrf52:xiaonRF52840Sense:softdevice=s140v6,debug=l0`.

The menu key `s140v6` is misleading. The pinned board definition selects S140 7.3.0.
The Sense build matches the installed software identity and USB IDs.
It does not prove that the physical board has Sense sensors. This test uses no sensors.
The standard and Sense variants both map Arduino pin **0** to **D0/P0.02**.

The connected board reports bootloader **0.6.1**, dated **November 12, 2021**.
It reports S140 7.3.0, Board-ID `Seeed_XIAO_nRF52840_Sense`, and boot USB `2886:0045`.
The private CURRENT.UF2 readback confirms S140 ID 140, version 7003000, and firmware ID 0x0123.
All 152,728 supplied SoftDevice bytes match the pinned core's S140 7.3.0 image.
The application starts at **0x27000**, immediately above this SoftDevice.

The core bundles bootloader 0.6.2 files. **Do not use them.** Compilation does not require a bootloader update.
The generated UF2 uses nRF52840 application family **0xADA52840**, supported by the upstream 0.6.1 UF2 implementation.
The verifier rejects MBR, SoftDevice, bootloader, UICR, and reserved-region writes.
Its upper limit is **0xEA000**, the connected bootloader's readback boundary.
This is stricter than the core linker's **0xED000** application limit.

This establishes file-format and memory-layout compatibility, not a successful device run.

## Reproduce the build

Use Linux x86_64. The Mac is not required for compilation.
Host prerequisites: Bash, curl, tar, sha256sum, Python 3, and a C++ compiler with AddressSanitizer support.
Keep at least 3 GiB free. Setup checks disk space before downloads.

From the repository root:

```sh
./firmware/xiao-button/setup.sh
./firmware/xiao-button/test.sh
./firmware/xiao-button/build.sh
```

`downloads.lock` pins every downloaded archive by URL and SHA-256.
The core archive also pins its bundled libraries and UF2 converter.
Setup uses only ignored `local/xiao-button/` files. It changes no system defaults.
It installs no nrfjprog, nrfutil, Python packages, or privileged software.
Arduino's required discovery/monitor binaries are pinned locally; the scripts do not open a port.
Empty local indexes prevent mutable package selection. Do not run an index or core update here.

`build.sh` contains the complete compile command and disables ZIP packaging and Seeed's tracker-only UF2 wrapper.
It runs the bundled converter with **`-c`**, which means conversion only.
Without `-c`, that converter can copy firmware to device volumes.

Outputs:

- `local/xiao-button/artifacts/open-clicker-button.uf2`
- `local/xiao-button/artifacts/button_test.ino.hex` and `.elf`
- `local/xiao-button/artifacts/SHA256SUMS`
- `local/xiao-button/build.log`

Do not commit outputs or CURRENT.UF2. The repository already ignores `local/`.

## Input and transport behavior

Only a deliberate switch press can start a HID tap.
The service has one 16-bit consumer-control input report, ID 1. It has no keyboard or mouse reports.

- D0 uses `INPUT_PULLUP`. Pressed means LOW.
- Each input level must remain stable for **30 ms**.
- Startup, connection, or subscription readiness requires a stable release before a new press.
- An accepted press sends consumer **Volume Increment, 0x00E9**.
- The release report is **0x0000**, sent after **60 ms**, even if the switch stays down.
- A held switch does not repeat. Presses during an active tap are discarded, not queued.
- Encryption and the report notification subscription must both be ready.
- Disconnected and pre-subscription inputs are discarded. Reconnection never replays them.
- A failed press is not retried. The test requests disconnection.
- A failed release gets two retries, **10 ms** apart. The third failure requests disconnection.
- Lost readiness during a tap also requests disconnection. No stale release enters a new session.
- GATT attribute values remain neutral. Startup and connection events send no HID notifications.

A synchronous BLE event callback changes the session number on every connection or disconnection.
One short scheduler-suspended section protects the connection snapshot and nonblocking report submission.
Interrupts stay enabled. The report uses `sd_ble_gatts_hvx` directly, not Bluefruit's blocking queue-slot wait.
No wait or delay belongs inside this section.

Advertising runs until power is removed and restarts after disconnection.
Pairing uses **Just Works**, with no passkey input or MITM protection. The stack can store bonds.
Use this only for a supervised USB bench test. Nearby hosts can attempt pairing.
This is not the product's pairing policy, profile system, or battery firmware.
There is no USB HID, serial command interface, battery service, or status LED interface.

## Physical wiring: later bench session only

Keep the second XIAO disconnected. Use USB power only. Do not connect a battery.

1. Disconnect USB power before wiring.
2. Put the selected board component-side up, with its USB connector at the top.
3. Find **D0**, the top pad on the left edge.
4. Find **GND**, the second pad from the top on the right edge.
5. Connect one metal switch contact to D0.
6. Connect the other metal switch contact to GND.
7. Check the joints and remove loose wire strands before applying power.

```text
D0 / P0.02 / Arduino 0 ---- normally-open Brown Choc switch ---- GND
```

Use the two electrical contacts, not the plastic locating pins. The switch has no polarity.
Do not connect the switch to VBUS/5V, 3V3, Reset, or the battery pads.
Do not use Arduino pin 2: that is **D2/P0.28**, not P0.02.
No external resistor or diode is needed for this one-switch circuit.
Use secure insulated connections. Do not hold loose wires against powered pads.
The official top-view diagram and the pinned core both confirm this mapping.

## Future flash: separate approval required

Before approval, preserve CURRENT.UF2 and INFO_UF2.TXT in an ignored private directory.
Verify the backup checksum. CURRENT.UF2 is not a complete chip backup.
This readback covers **0x1000..0xEA000**. It excludes MBR, upper flash, UICR, and external QSPI flash.
Do not promise full bond/settings recovery. Restoration has not been tested.

After approval, confirm that only the selected board is connected.
Confirm the expected INFO_UF2.TXT and artifact checksum again.
If the volume has disappeared, stop; do not reset a board without the agreed next step.

The future Mac copy command is below. **Do not run it during preparation.**
The job report supplies the exact artifact checksum and private backup path.

```sh
/bin/cp -X /Users/sethgho/dev/open-clicker-bench/local/artifacts/open-clicker-button.uf2 /Volumes/XIAO-SENSE/NEW.UF2
```

That copy writes the application and normally restarts the board. Never copy a bootloader or merged image instead.

## Test after an approved flash

Start with a computer, not a TV. Set a low volume and stop audio playback.

1. Pair **Open Clicker Button** in the computer's Bluetooth settings.
2. Leave the switch released for a moment after pairing.
3. Confirm that pairing alone causes no volume action.
4. Press the switch once.
5. Confirm one volume-up tap on a host with software volume control.
6. Hold the switch for five seconds.
7. Confirm that the hold causes only one tap.
8. Release the switch before each further press.
9. Disconnect Bluetooth while holding the switch.
10. Reconnect without releasing it.
11. Confirm that reconnection causes no volume action.
12. Release the switch, then press it again.
13. Repeat startup with the switch held to check release-before-arm behavior.

If pairing requests unsupported passkey entry, stop and record that result.
If volume repeats, disconnect USB immediately. Record the host model, OS version, and exact symptom.
External Mac audio outputs may not support software volume; an ignored tap does not prove a transport fault.
A packet trace can distinguish accepted notifications from host behavior.
Only then test a TV at low volume. Pairing success does not establish TV support.

## Evidence and limits

The preparation build used **118,164 bytes** of program storage and **13,936 bytes** of globals.
The UF2 has **462 blocks**, occupies **236,544 bytes**, and targets **0x27000..0x43E00** (exclusive end).

Host tests cover 12 input/transport scenarios with AddressSanitizer and UndefinedBehaviorSanitizer.
They include bounce, held startup, notification readiness, session changes, failed reports, discarded input, and timer wrap.
Six Python tests check UF2 structure, vectors, family, duplicate addresses, and protected-region rejection.
These tests do not simulate radio scheduling, pairing, the physical switch, or host HID behavior.
Those checks still need an approved flash and a real bench session.

The upstream converter emits a Python escape-sequence warning. Conversion and verification still pass.

## Sources

- [Seeed getting started and pin tables](https://wiki.seeedstudio.com/XIAO_BLE/)
- [Seeed official top-view pinout](https://files.seeedstudio.com/wiki/XIAO-BLE/XIAO_nRF52840_front_pinout.png)
- [Seeed package index](https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json)
- Pinned archive: `boards.txt`, both XIAO `variant.cpp` files, `wiring_digital.c`, and `nrf52840_s140_v7.ld`.
- Pinned S140 API: `nrf_sdm.h`; Bluefruit: `BLEHidGeneric.cpp`, `BLECharacteristic.cpp`, and `bluefruit.cpp`.
- [Upstream 0.6.1 application UF2 family handling](https://github.com/adafruit/Adafruit_nRF52_Bootloader/blob/0.6.1/src/usb/uf2/ghostfat.c)
