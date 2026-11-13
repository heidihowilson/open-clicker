# Open Clicker: one-switch wiring

![Direct two-wire circuit](open-clicker-button-wiring.png)

## Wire the switch

The approved flash is complete. No additional flash or reset is needed.
Physical switch operation and Bluetooth pairing remain untested.

1. Disconnect USB before wiring.
2. Keep the second XIAO disconnected.
3. Put the selected XIAO component-side up, with USB at the top.
4. Connect **D0**, the top-left pad, to one switch electrical contact.
5. Connect **GND**, the second pad down on the right, to the other electrical contact.
6. Use secure, insulated connections.
7. Inspect the connections for shorts and loose wire strands.
8. Restore USB power only after the inspection.

Use the **two metal electrical contacts**, not the plastic mounting posts.
The switch has no polarity. The diagram's A and B labels are arbitrary contact names.
The switch symbol is simplified. It is **not an underside pin layout**.
The exact Brown Kailh Choc subtype and its underside have not been confirmed.
If you cannot identify both electrical contacts, stop before connecting power.

Do not connect the switch to **5V, 3V3, Reset, or battery pads**.
Do not connect a battery. Do not hold loose wires against powered pads.
No external resistor or diode is needed: the firmware uses `INPUT_PULLUP`.
**D0 = P0.02 = Arduino pin 0**. Arduino pin 2 is D2/P0.28, not P0.02.

## Your small boards

No extra board is needed for this direct two-wire circuit.
A small solderless breadboard or solderable perfboard can help with proper pins or headers.
Resting bare pads on a board does not make a connection.
Your small boards are not identified. Their connections, header spacing, and Choc fit have not been checked.

**Send clear top and bottom photos of your small boards and the switch underside, beside a ruler.**
Those photos are needed before a board-specific layout.

## First test

Use a computer at low volume, with audio playback stopped.
Pair **Open Clicker Button**, then release the switch before testing.
Pairing alone must not change the volume.
One press should give one volume-up tap. A five-second hold must not repeat.
Disconnect USB immediately if the volume repeats.

## Verification — 2026-11-13

- The uploaded board photo shows the component side and USB orientation used in the diagram.
- [Seeed's official front pinout](https://files.seeedstudio.com/wiki/XIAO-BLE/XIAO_nRF52840_front_pinout.png) confirms the pad positions.
- [Seeed's pin table](https://wiki.seeedstudio.com/XIAO_BLE/) confirms D0/P0.02/Arduino 0.
- The pinned Seeed nRF52 Boards **1.1.13** archive was checked again against `downloads.lock`.
- Archive SHA-256: `5243bd456e8b7a3328725e17e6c6efc9712662f5aa27b7dc807911aeb0e93071`.
- In both `variants/Seeed_XIAO_nRF52840/variant.cpp` and `variants/Seeed_XIAO_nRF52840_Sense/variant.cpp`, `g_ADigitalPinMap[0]` is `2`.
- `button_test/button_test.ino` selects Arduino pin `0` and `INPUT_PULLUP`.
- The completed flash report records application USB return at `2026-11-13T21:39:14Z`.
- This diagram job performed no flash, reset, remote device operation, push, or deployment.

The SVG contains no external assets. It is a technical drawing, not a generated pinout image.
The PNG preview is 1600 × 1400 pixels. The drawing is not to scale.

To reproduce the PNG from the repository root with the installed free SVG renderer:

```sh
rsvg-convert \
  -o firmware/xiao-button/docs/open-clicker-button-wiring.png \
  firmware/xiao-button/docs/open-clicker-button-wiring.svg
```
