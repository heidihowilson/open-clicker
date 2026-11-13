# SPDX-License-Identifier: MIT
import struct
import unittest
from verify_uf2 import verify


def block():
    data = bytearray(512)
    struct.pack_into('<8I', data, 0, 0x0A324655, 0x9E5D5157, 0x2000,
                     0x27000, 256, 0, 1, 0xADA52840)
    struct.pack_into('<2I', data, 32, 0x20040000, 0x27009)
    struct.pack_into('<I', data, 508, 0x0AB16F30)
    return data


class Uf2Tests(unittest.TestCase):
    def test_valid(self):
        self.assertIn('1 blocks', verify(block()))

    def test_invalid_length(self):
        for data in (b'', block()[:-1]):
            with self.assertRaises(ValueError):
                verify(data)

    def test_no_protected_region_writes(self):
        for address in (0, 0x26000, 0xEA000, 0xED000, 0xF4000, 0xFF000, 0x10001000):
            data = block()
            struct.pack_into('<I', data, 12, address)
            with self.subTest(address=hex(address)), self.assertRaises(ValueError):
                verify(data)

    def test_headers_and_vectors(self):
        for offset, value in ((0, 0), (4, 0), (8, 0), (8, 0x2001),
                              (12, 0x27001), (16, 512), (20, 1), (24, 2),
                              (28, 0), (32, 0), (36, 0x27008),
                              (36, 0x28001), (508, 0)):
            data = block()
            struct.pack_into('<I', data, offset, value)
            with self.subTest(offset=offset, value=value), self.assertRaises(ValueError):
                verify(data)

    def test_missing_vectors(self):
        data = block()
        struct.pack_into('<I', data, 12, 0x28000)
        with self.assertRaises(ValueError):
            verify(data)

    def test_duplicate_address(self):
        first, second = block(), block()
        struct.pack_into('<I', first, 24, 2)
        struct.pack_into('<2I', second, 20, 1, 2)
        with self.assertRaises(ValueError):
            verify(first + second)
