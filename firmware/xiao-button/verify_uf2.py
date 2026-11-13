#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check S140 v7 app writes below this bench bootloader's 0xEA000 readback limit."""
import struct
import sys
from pathlib import Path


def verify(data):
    if not data or len(data) % 512:
        raise ValueError('Invalid UF2 length')
    count = len(data) // 512
    addresses = set()
    vectors = None
    for number in range(count):
        block = data[number * 512:(number + 1) * 512]
        m0, m1, flags, address, size, index, total, family = struct.unpack_from('<8I', block)
        end = struct.unpack_from('<I', block, 508)[0]
        if (m0, m1, end) != (0x0A324655, 0x9E5D5157, 0x0AB16F30):
            raise ValueError('Invalid UF2 magic')
        if flags != 0x2000 or family != 0xADA52840:
            raise ValueError('Not an nRF52840 main-flash UF2')
        if size != 256 or index != number or total != count:
            raise ValueError('Invalid UF2 block layout')
        if address % 256 or not 0x27000 <= address < 0xEA000:
            raise ValueError('Write outside application region')
        if address in addresses:
            raise ValueError('Duplicate address')
        addresses.add(address)
        if address == 0x27000:
            vectors = struct.unpack_from('<2I', block, 32)
    if vectors is None:
        raise ValueError('Missing application vectors')
    sp, pc = vectors
    if sp % 8 or not 0x20006000 < sp <= 0x20040000:
        raise ValueError('Invalid initial stack')
    if not pc & 1 or (pc & ~1) // 256 * 256 not in addresses:
        raise ValueError('Invalid reset vector')
    return f'{count} blocks; addresses 0x{min(addresses):x}..0x{max(addresses) + 256:x}; family 0xADA52840'


if __name__ == '__main__':
    print(verify(Path(sys.argv[1]).read_bytes()))
