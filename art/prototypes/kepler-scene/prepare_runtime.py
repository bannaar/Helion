#!/usr/bin/env python3
"""Offline derivative only; requires Pillow in the artist's existing environment.

Not required by CMake, the server, or the client. Never edits the raster master.
"""
from pathlib import Path
import struct
from PIL import Image


def prepare(source, destination, side=128):
    if side not in (128, 256):
        raise ValueError("scene sprites are bounded to128 or256 pixels")
    image = Image.open(source).convert('RGBA')
    image = image.resize((side, side), Image.Resampling.LANCZOS)
    # Generated master has an almost-opaque253 body and faint exterior specks.
    # Make the body opaque; retain intermediate edge coverage for antialiasing.
    image.putalpha(image.getchannel('A').point(lambda a: 255 if a >= 248 else 0 if a <= 4 else a))
    rgba = image.tobytes()
    bgra = bytearray()
    for y in range(side - 1, -1, -1):
        for x in range(side):
            i = (y * side + x) * 4
            red, green, blue, alpha = rgba[i:i+4]
            bgra.extend((blue, green, red, alpha))
    header = struct.pack('<2sIHHI', b'BM', 122 + len(bgra), 0, 0, 122)
    dib = struct.pack('<IiiHHIIiiII', 108, side, side, 1, 32, 3, len(bgra), 2835, 2835, 0, 0)
    dib += struct.pack('<IIIII', 0xff0000, 0xff00, 0xff, 0xff000000, 0x73524742) + bytes(48)
    Path(destination).write_bytes(header + dib + bgra)
    with Image.open(destination) as check:
        assert check.convert('RGBA').tobytes() == rgba


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source')
    parser.add_argument('destination')
    parser.add_argument('--side', type=int, choices=(128,256), default=128)
    args = parser.parse_args()
    prepare(args.source, args.destination, args.side)
