import struct
import unittest
from check_android_elf import validate_elf


def fixture(machine=183, typ=3, align=16384, vaddr=0, size=120, phnum=1):
    ident = b"\x7fELF\x02\x01\x01" + bytes(9)
    header = struct.pack("<16sHHIQQQIHHHHHH", ident, typ, machine, 1, 0,
                         64, 0, 0, 64, 56, phnum, 0, 0, 0)
    segment = struct.pack("<IIQQQQQQ", 1, 5, 0, vaddr, 0, size, size, align)
    return header + segment


class ElfTest(unittest.TestCase):
    def test_valid(self):
        self.assertEqual(validate_elf(fixture()), 1)

    def test_4k(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(align=4096))

    def test_wrong_machine(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(machine=62))

    def test_not_shared(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(typ=2))

    def test_bad_congruence(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(vaddr=4096))

    def test_bad_size(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(size=999))

    def test_truncated(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture()[:100])

    def test_bad_header_count(self):
        with self.assertRaises(ValueError):
            validate_elf(fixture(phnum=2))


if __name__ == "__main__":
    unittest.main()
