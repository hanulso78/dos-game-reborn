# -*- coding: utf-8 -*-
"""Bundles several BB0n.VGM files into one SOUND.DAT.
   usage :  python mksnd.py [folder with the songs] [output file]
       0..7    "BBSND10"           (last byte is 0)
       8..9    song count           (2 bytes, little-endian)
       10..    20 bytes per song    name 12 / offset 4 / length 4
       then    VGM data (untouched originals)
"""
import os, struct, sys

NAMES = ["BB00.VGM",   # title screen
         "BB01.VGM",   # in game (loops)
         "BB02.VGM",   # stage cleared
         "BB03.VGM",   # game over
         "BB04.VGM",   # all 20 stages cleared
         "BB05.VGM",   # falling "wheee~"
         "BB06.VGM",   # high scores (loops)
         "BB07.VGM"]   # continue (loops)

src = sys.argv[1] if len(sys.argv) > 1 else "."
out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(src, "SOUND.DAT")

have = [(n, open(os.path.join(src, n), "rb").read())
        for n in NAMES if os.path.exists(os.path.join(src, n))]
if not have:
    print("곡을 하나도 못 찾았습니다:", src); sys.exit(1)

head = 8 + 2 + 20 * len(have)
toc, data, off = bytearray(), bytearray(), head
for name, body in have:
    if body[:4] != b'Vgm ':
        print("VGM 이 아닙니다:", name); sys.exit(1)
    toc += name.encode("ascii").ljust(12, b'\0')
    toc += struct.pack("<II", off, len(body))
    data += body
    off += len(body)

with open(out, "wb") as f:
    f.write(b"BBSND10\0")
    f.write(struct.pack("<H", len(have)))
    f.write(bytes(toc))
    f.write(bytes(data))

print("%s %d바이트 - 곡 %d개" % (out, head + len(data), len(have)))
for name, body in have:
    print("   %-10s %6d바이트" % (name, len(body)))
