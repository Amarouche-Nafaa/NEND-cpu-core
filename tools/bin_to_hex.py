#!/usr/bin/env python3
"""Convert a flat binary image into little-endian 32-bit $readmemh words."""

from __future__ import annotations

import argparse
from pathlib import Path


def convert_binary_to_hex(source: Path, destination: Path) -> None:
    data = source.read_bytes()
    padded_length = (len(data) + 3) & ~3
    if padded_length != len(data):
        data += bytes(padded_length - len(data))

    words = [
        f"{int.from_bytes(data[offset:offset + 4], byteorder='little'):08x}"
        for offset in range(0, len(data), 4)
    ]
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text("\n".join(words) + ("\n" if words else ""), encoding="ascii")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path, help="input flat binary file")
    parser.add_argument("hex", type=Path, help="output $readmemh text file")
    args = parser.parse_args()

    if not args.binary.is_file():
        parser.error(f"input binary does not exist: {args.binary}")

    convert_binary_to_hex(args.binary, args.hex)
    print(f"Wrote {args.hex}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
