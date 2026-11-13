#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
home="$root/local/xiao-button"
core="$home/sketchbook/hardware/Seeeduino/nrf52"
"$here/test.sh"
[[ -x "$home/bin/arduino-cli" ]] || { echo 'Run firmware/xiao-button/setup.sh first.' >&2; exit 1; }
mkdir -p "$home/artifacts"
# Compile only. No upload, serial port, bootloader burn, or device discovery command.
# Skip nrfutil ZIP packaging and Seeed's tracker-only UF2 wrapper.
"$home/bin/arduino-cli" --config-file "$home/arduino-cli.yaml" compile \
  --fqbn Seeeduino:nrf52:xiaonRF52840Sense:softdevice=s140v6,debug=l0 \
  --clean --jobs 2 --build-path "$home/build" \
  --build-property "runtime.tools.arm-none-eabi-gcc.path=$home/tools/gcc" \
  --build-property "runtime.tools.CMSIS-5.7.0.path=$home/tools/cmsis-seeed" \
  --build-property recipe.objcopy.zip.pattern=/usr/bin/true \
  --build-property recipe.objcopy.uf2.pattern=/usr/bin/true \
  "$here/button_test" 2>&1 | tee "$home/build.log"
# -c is essential: without it the upstream converter can copy to device volumes.
python3 "$core/tools/uf2conv/uf2conv.py" -c -f 0xADA52840 \
  -o "$home/artifacts/open-clicker-button.uf2" "$home/build/button_test.ino.hex"
python3 "$here/verify_uf2.py" "$home/artifacts/open-clicker-button.uf2"
cp "$home/build/button_test.ino.hex" "$home/build/button_test.ino.elf" "$home/artifacts/"
(cd "$home/artifacts" && sha256sum open-clicker-button.uf2 button_test.ino.hex button_test.ino.elf > SHA256SUMS)
cat "$home/artifacts/SHA256SUMS"
