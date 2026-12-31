# Copyright 2026 Nils Kopal. SPDX-License-Identifier: Apache-2.0
"""Build a Latin UI glyph atlas from the redistributable Roboto fonts."""
from PIL import ImageFont


def arrow(cp, size):
    # Roboto's Latin subset lacks directional arrows. Use a simple stroke
    # at the same baseline as the digits beside it.
    side = max(7, size * 3 // 4) | 1
    mid = side // 2
    coverage = bytearray(side * side)
    for i in range(side):
        for j in range(side):
            x, y = (j, i) if cp in (0x2190, 0x2192) else (i, j)
            if cp in (0x2192, 0x2193):
                y = side - 1 - y
            if x == mid or (y < mid and abs(x - mid) == y):
                coverage[j * side + i] = 255
    return coverage, side


def generate(directory, out):
    chars = list(range(32, 127)) + list(range(160, 256)) + [
        0x2013, 0x2014, 0x2018, 0x2019, 0x201c, 0x201d, 0x201e, 0x2022,
        0x2026, 0x2039, 0x203a, 0x20ac, 0x2190, 0x2191, 0x2192, 0x2193,
        0x2212, 0x25b2, 0x25bc, 0x2713,
    ]
    table = []
    data = bytearray()
    for size in range(11, 21):
        for weight in ("Regular", "Medium"):
            font = ImageFont.truetype(str(directory / f"Roboto-{weight}.ttf"), size,
                                      layout_engine=ImageFont.Layout.BASIC)
            for cp in chars:
                if 0x2190 <= cp <= 0x2193:
                    mask, side = arrow(cp, size)
                    w = h = side
                    left, top, advance = 1, -side, side + 2
                else:
                    mask, (left, top) = font.getmask2(chr(cp), mode="L", anchor="ls")
                    w, h = mask.size
                    advance = round(font.getlength(chr(cp)))
                table.append(f"{{{len(data)},{left},{top},{w},{h},{advance}}}")
                data.extend(bytes(mask))
    with (out / "minux_font.h").open("w") as f:
        print("struct UiGlyph { unsigned offset; signed char x, y, w, h, advance; };", file=f)
        print("static const unsigned codes[] = {" + ",".join(map(str, chars)) + "};", file=f)
        print("static const UiGlyph glyphs[] = {" + ",\n".join(table) + "};", file=f)
        print("static const unsigned char coverage[] = {", file=f)
        for start in range(0, len(data), 64):
            print(",".join(map(str, data[start:start+64])) + ",", file=f)
        print("};", file=f)
    (out / "Roboto-NOTICE.txt").write_text(
        "Roboto, Copyright 2015 Google Inc.\n"
        "https://github.com/google/roboto\n"
        "Rasterized glyphs, licensed under the Apache License, Version 2.0.\n"
        "See the distributed MiniGui LICENSE.\n")
