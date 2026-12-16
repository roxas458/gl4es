#!/usr/bin/env python3
"""Verify Android ARM64 shared-library ELF headers and 16 KiB PT_LOAD alignment."""
import argparse
import struct
from pathlib import Path


def validate_elf(data):
    if len(data) < 64 or data[:6] != b"\x7fELF\x02\x01" or data[6] != 1:
        raise ValueError("expected little-endian ELF64")
    header = struct.unpack_from("<16sHHIQQQIHHHHHH", data)
    if header[1] != 3 or header[2] != 183 or header[3] != 1:
        raise ValueError("expected AArch64 ET_DYN shared object")
    phoff, phentsize, phnum = header[5], header[9], header[10]
    if phentsize != 56 or not phnum or phoff < 64 or phoff + phentsize * phnum > len(data):
        raise ValueError("invalid program header table")
    loads = 0
    for i in range(phnum):
        typ, flags, offset, vaddr, paddr, filesz, memsz, align = struct.unpack_from(
            "<IIQQQQQQ", data, phoff + i * phentsize)
        if typ != 1:
            continue
        loads += 1
        if align < 16384 or align & (align - 1) or (vaddr - offset) % align:
            raise ValueError(f"PT_LOAD {i} is not 16 KiB compatible")
        if filesz > memsz or offset + filesz > len(data):
            raise ValueError(f"PT_LOAD {i} has invalid file bounds")
    if not loads:
        raise ValueError("no loadable segments")
    return loads


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    args = parser.parse_args()
    try:
        loads = validate_elf(args.library.read_bytes())
    except (OSError, ValueError, struct.error) as exc:
        parser.exit(1, f"ELF check failed: {exc}\n")
    print(f"{args.library}: AArch64 ET_DYN, {loads} aligned PT_LOAD segment(s)")


if __name__ == "__main__":
    main()
