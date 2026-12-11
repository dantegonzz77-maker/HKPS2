#!/usr/bin/env python3
"""Validate the ISO9660 root and PS2 boot files in an HKPS2 OPL image."""

import struct
import sys

SECTOR_SIZE = 2048
BOOT_FILENAME = "HKPS_000.01;1"
BOOT_LINE = r"BOOT2 = cdrom0:\HKPS_000.01;1"


def read_iso_file(image, extent, size):
    start = extent * SECTOR_SIZE
    end = start + size
    if start < 0 or end > len(image):
        raise ValueError("ISO directory entry points outside the image")
    return image[start:end]


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "build/HKPS2.iso"
    expected_elf_path = sys.argv[2] if len(sys.argv) > 2 else None
    with open(path, "rb") as source:
        image = source.read()

    if len(image) < 17 * SECTOR_SIZE or len(image) % SECTOR_SIZE:
        raise ValueError("ISO size is truncated or not sector-aligned")

    pvd = image[16 * SECTOR_SIZE:17 * SECTOR_SIZE]
    if pvd[1:6] != b"CD001" or pvd[6] != 1:
        raise ValueError("missing ISO9660 primary volume descriptor")

    root_record = pvd[156:190]
    root_length = root_record[0]
    if root_length < 34 or root_record[25] & 0x02 == 0:
        raise ValueError("invalid ISO9660 root directory record")

    root_extent = struct.unpack_from("<I", root_record, 2)[0]
    root_size = struct.unpack_from("<I", root_record, 10)[0]
    directory = read_iso_file(image, root_extent, root_size)

    entries = {}
    offset = 0
    while offset < len(directory):
        record_length = directory[offset]
        if record_length == 0:
            offset = ((offset // SECTOR_SIZE) + 1) * SECTOR_SIZE
            continue
        if record_length < 34 or offset + record_length > len(directory):
            raise ValueError("malformed ISO9660 directory record")

        record = directory[offset:offset + record_length]
        name_length = record[32]
        if 33 + name_length > record_length:
            raise ValueError("malformed ISO9660 filename")
        name = record[33:33 + name_length].decode("ascii", "strict")
        if name not in ("\x00", "\x01"):
            extent = struct.unpack_from("<I", record, 2)[0]
            size = struct.unpack_from("<I", record, 10)[0]
            is_directory = bool(record[25] & 0x02)
            entries[name] = (extent, size, is_directory)
        offset += record_length

    for required in (BOOT_FILENAME, "SYSTEM.CNF;1"):
        if required not in entries:
            raise ValueError("missing ISO root file: " + required)
        if entries[required][2]:
            raise ValueError(required + " must be a regular file")

    boot_extent, boot_size, _ = entries[BOOT_FILENAME]
    boot_elf = read_iso_file(image, boot_extent, boot_size)
    if len(boot_elf) < 52 or boot_elf[:4] != b"\x7fELF":
        raise ValueError(BOOT_FILENAME + " is not a complete ELF executable")
    if boot_elf[4] != 1 or boot_elf[5] != 1:
        raise ValueError(BOOT_FILENAME + " must be ELF32 little-endian")
    elf_type, elf_machine = struct.unpack_from("<HH", boot_elf, 16)
    if elf_type != 2 or elf_machine != 8:
        raise ValueError(BOOT_FILENAME + " must be ET_EXEC / EM_MIPS")
    entry_point = struct.unpack_from("<I", boot_elf, 24)[0]
    if entry_point == 0:
        raise ValueError(BOOT_FILENAME + " has a zero entry point")

    if expected_elf_path:
        with open(expected_elf_path, "rb") as source:
            if boot_elf != source.read():
                raise ValueError("ISO boot executable differs from the standalone ELF")

    cnf_extent, cnf_size, _ = entries["SYSTEM.CNF;1"]
    system_cnf = read_iso_file(image, cnf_extent, cnf_size).decode("ascii", "strict")
    lines = [line.strip() for line in system_cnf.splitlines()]
    if BOOT_LINE not in lines:
        raise ValueError("SYSTEM.CNF BOOT2 must point to " + BOOT_LINE)
    if "VER = 1.00" not in lines:
        raise ValueError("SYSTEM.CNF is missing the expected disc version")

    print("ISO9660 primary descriptor: PASS")
    print("Root contains " + BOOT_FILENAME + " and SYSTEM.CNF: PASS")
    print("Boot file is ELF32 little-endian ET_EXEC / EM_MIPS with an entry point: PASS")
    if expected_elf_path:
        print("Embedded boot ELF matches standalone ELF byte-for-byte: PASS")
    print("SYSTEM.CNF BOOT2 entry: PASS")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, UnicodeError) as error:
        print("ISO verification failed: " + str(error), file=sys.stderr)
        raise SystemExit(1)
