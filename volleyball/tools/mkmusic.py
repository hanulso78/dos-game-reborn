# -*- coding: utf-8 -*-
"""VOLLVGA.EXE background music - builds AdLib (OPL2) VGM songs and packs them into a single SOUND.DAT.

   Usage :  python tools/mkmusic.py [--vgm]     (--vgm: also keep the separate VGM files before packing)

   SOUND.DAT layout (same format as the sopwith/allycat versions, only the tag is "AVSND10")
       0..7    "AVSND10" + 0
       8..9    song count
       10..    20 bytes per song: name 12 / start offset 4 / length 4
       then    VGM data (YM3812, waits based on 44100Hz)

   Songs (same order as in avmusic.c)
       AVTITLE  menu         upbeat summer pop in G major, 124 bpm (steel drum melody, thumping bass drum), loops
       AVPLAY   in match     8-bit chiptune in E minor, 164 bpm (square lead + echo, arpeggios), loops
       AVWIN    match end    short fanfare

   Instrument table, VGM writing and packing are the same as sopwith/tools/mkmusic.py.
"""
import os, struct, sys, math

SR = 44100
TICK = SR * 65536 / 1193182.0           # samples per BIOS clock tick (about 55ms)

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')

# ---------------------------------------------------------------- instruments ------
# (modulator 20 40 60 80 E0), (carrier 20 40 60 80 E0), C0
P_BASS    = ((0x20, 0x1D, 0xB4, 0x0F, 0x00), (0x21, 0x00, 0xC3, 0x0F, 0x00), 0x3E)
P_UPRIGHT = ((0x01, 0x15, 0xF6, 0x58, 0x00), (0x01, 0x00, 0xF4, 0x58, 0x00), 0x0A)
P_PIZZ    = ((0x01, 0x1C, 0xF8, 0x7A, 0x00), (0x01, 0x02, 0xF6, 0x7A, 0x00), 0x08)
P_PIANO   = ((0x01, 0x4F, 0xF1, 0x53, 0x00), (0x11, 0x06, 0xD2, 0x74, 0x00), 0x06)
P_MUTED   = ((0x21, 0x1A, 0x85, 0x17, 0x00), (0x21, 0x04, 0x74, 0x17, 0x00), 0x0C)
P_BRASS   = ((0x21, 0x16, 0x86, 0x16, 0x00), (0x21, 0x02, 0x74, 0x17, 0x00), 0x0E)
P_TROMB   = ((0x21, 0x1A, 0x53, 0x17, 0x00), (0x21, 0x02, 0x63, 0x18, 0x00), 0x0C)
P_CLAR    = ((0x32, 0x1E, 0x74, 0x17, 0x00), (0x21, 0x04, 0x74, 0x17, 0x00), 0x0A)
P_SAX     = ((0x31, 0x17, 0x73, 0x17, 0x00), (0x21, 0x03, 0x74, 0x17, 0x00), 0x0A)
P_FLUTE   = ((0x61, 0x22, 0x74, 0x16, 0x00), (0x21, 0x02, 0x63, 0x16, 0x00), 0x08)
P_VIBES   = ((0x07, 0x22, 0xF4, 0x45, 0x00), (0x01, 0x04, 0xF3, 0x45, 0x00), 0x02)
P_GLOCK   = ((0x06, 0x1F, 0xF6, 0x44, 0x00), (0x01, 0x06, 0xF4, 0x44, 0x00), 0x00)
P_PLUCK   = ((0x01, 0x1B, 0xF6, 0x56, 0x00), (0x01, 0x08, 0xF4, 0x57, 0x00), 0x0A)
P_PAD     = ((0x21, 0x22, 0x54, 0x24, 0x00), (0x21, 0x10, 0x53, 0x25, 0x00), 0x0C)
P_STRINGS = ((0x31, 0x1C, 0x51, 0x13, 0x00), (0x21, 0x10, 0x52, 0x14, 0x00), 0x0E)
# rhythm section
P_BD      = ((0x00, 0x0B, 0xD8, 0x0F, 0x00), (0x00, 0x04, 0xF5, 0x0F, 0x00), 0x38)
P_HH_SD   = ((0x01, 0x10, 0xF8, 0x0F, 0x00), (0x01, 0x0A, 0xF7, 0x0F, 0x00), 0x39)
P_TOM_CY  = ((0x04, 0x08, 0xF7, 0x0F, 0x00), (0x0E, 0x10, 0xC9, 0x0F, 0x00), 0x3D)

BD, SD, TOM, CYM, HH = 0x10, 0x08, 0x04, 0x02, 0x01

OP1 = [0x00, 0x01, 0x02, 0x08, 0x09, 0x0A, 0x10, 0x11, 0x12]
OP2 = [0x03, 0x04, 0x05, 0x0B, 0x0C, 0x0D, 0x13, 0x14, 0x15]


def fnum_block(m):
    f = 440.0 * 2.0 ** ((m - 69) / 12.0)
    for blk in range(8):
        fn = int(round(f * (1 << (20 - blk)) / 49716.0))
        if fn < 1024 and (fn >= 300 or blk == 7):
            return fn, blk
    return 1023, 7


NAMES = {'C': 0, 'D': 2, 'E': 4, 'F': 5, 'G': 7, 'A': 9, 'B': 11}


def midi(name):
    k = NAMES[name[0]]
    i = 1
    while i < len(name) and name[i] in '#b':
        k += 1 if name[i] == '#' else -1
        i += 1
    return (int(name[i:]) + 1) * 12 + k


def seq(text):
    """'E5/4 B4/2 r/2 ...' -> [(start, length, midi or None)]"""
    out, t = [], 0
    for tok in text.split():
        name, ln = tok.split('/')
        ln = int(ln)
        out.append((t, ln, None if name == 'r' else midi(name)))
        t += ln
    return out, t


# ---------------------------------------------------------------- score framework ---
class Song:
    def __init__(self, bpm=None, div=4, tick_samples=None):
        self.tick_samples = tick_samples if tick_samples else SR * 60.0 / bpm / div
        self.ev = []
        self.loop_tick = None
        self.end_tick = 0

    def patch(self, t, ch, p):
        self.ev.append((t, 0, 'patch', ch, p))

    def note(self, t, ln, ch, m, gap=0.12, shift=0):
        if m is None:
            return
        self.ev.append((t, 2, 'on', ch, m + shift))
        self.ev.append((t + ln - min(gap, ln * 0.5), 1, 'off', ch, 0))
        self.end_tick = max(self.end_tick, t + ln)

    def melody(self, t, text, ch, shift=0, gap=0.12):
        notes, total = seq(text)
        for st, ln, m in notes:
            self.note(t + st, ln, ch, m, gap, shift)
        return total

    def drum(self, t, mask):
        self.ev.append((t, 3, 'drum', mask, 0))
        self.end_tick = max(self.end_tick, t + 1)

    def tom_pitch(self, t, m):
        self.ev.append((t, 0, 'tompitch', 8, m))


class Writer:
    def __init__(self):
        self.d = bytearray()
        self.samples = 0

    def w(self, reg, val):
        self.d += bytes((0x5A, reg & 0xFF, val & 0xFF))

    def wait_until(self, s):
        n = int(round(s)) - self.samples
        if n <= 0:
            return
        self.samples += n
        while n > 65535:
            self.d += bytes((0x61, 0xFF, 0xFF))
            n -= 65535
        self.d += bytes((0x61, n & 0xFF, n >> 8))

    def patch(self, ch, p):
        mod, car, c0 = p
        for r, v in zip((0x20, 0x40, 0x60, 0x80, 0xE0), mod):
            self.w(r + OP1[ch], v)
        for r, v in zip((0x20, 0x40, 0x60, 0x80, 0xE0), car):
            self.w(r + OP2[ch], v)
        self.w(0xC0 + ch, c0)


def render(song, name):
    v = Writer()
    rhythm = 0x20
    v.w(0x01, 0x20)
    v.w(0x08, 0x00)
    v.patch(6, P_BD)
    v.patch(7, P_HH_SD)
    v.patch(8, P_TOM_CY)
    for ch, m in ((6, 36), (7, 60), (8, 50)):
        fn, blk = fnum_block(m)
        v.w(0xA0 + ch, fn & 0xFF)
        v.w(0xB0 + ch, blk << 2 | fn >> 8)
    v.w(0xBD, rhythm)

    events = sorted(song.ev, key=lambda e: (e[0], e[1]))
    loop_offset = None
    last_b0 = {}
    i = 0
    while i < len(events):
        t = events[i][0]
        if song.loop_tick is not None and loop_offset is None and t >= song.loop_tick:
            v.wait_until(song.loop_tick * song.tick_samples)
            loop_offset = len(v.d)
        v.wait_until(t * song.tick_samples)
        mask = 0
        while i < len(events) and events[i][0] == t:
            e = events[i]
            kind = e[2]
            if kind == 'patch':
                v.patch(e[3], e[4])
            elif kind == 'on':
                fn, blk = fnum_block(e[4])
                v.w(0xB0 + e[3], blk << 2 | fn >> 8)
                v.w(0xA0 + e[3], fn & 0xFF)
                v.w(0xB0 + e[3], 0x20 | blk << 2 | fn >> 8)
                last_b0[e[3]] = blk << 2 | fn >> 8
            elif kind == 'off':
                v.w(0xB0 + e[3], last_b0.get(e[3], 0))     # keep the pitch, only release the key
            elif kind == 'drum':
                mask |= e[3]
            elif kind == 'tompitch':
                fn, blk = fnum_block(e[4])
                v.w(0xA8, fn & 0xFF)
                v.w(0xB8, blk << 2 | fn >> 8)
            i += 1
        if mask:
            v.w(0xBD, rhythm & ~mask)
            v.w(0xBD, rhythm | mask)

    v.wait_until(song.end_tick * song.tick_samples)
    for ch in range(9):
        v.w(0xB0 + ch, 0x00)
    v.w(0xBD, rhythm)
    v.d += b'\x66'

    DATA = 0x100
    hdr = bytearray(DATA)
    hdr[0:4] = b'Vgm '
    struct.pack_into('<I', hdr, 0x04, DATA + len(v.d) - 4)
    struct.pack_into('<I', hdr, 0x08, 0x151)
    struct.pack_into('<I', hdr, 0x18, v.samples)
    if loop_offset is not None:
        struct.pack_into('<I', hdr, 0x1C, DATA + loop_offset - 0x1C)
        struct.pack_into('<I', hdr, 0x20, v.samples - int(round(song.loop_tick * song.tick_samples)))
    struct.pack_into('<I', hdr, 0x34, DATA - 0x34)
    struct.pack_into('<I', hdr, 0x50, 3579545)                 # YM3812 clock
    print('%-12s %6d bytes  %5.1fs%s' % (name, DATA + len(v.d),
          v.samples / SR, '  (loop)' if loop_offset is not None else ''))
    return name, bytes(hdr) + bytes(v.d)


def bundle(path, songs):
    head = bytearray(b'AVSND10\0')
    head += struct.pack('<H', len(songs))
    off = len(head) + 20 * len(songs)
    body = bytearray()
    for name, data in songs:
        head += name.encode('ascii').ljust(12, b'\0')[:12]
        head += struct.pack('<II', off + len(body), len(data))
        body += data
    with open(path, 'wb') as f:
        f.write(bytes(head) + bytes(body))
    print('%s  %d bytes, %d songs' % (os.path.basename(path), len(head) + len(body), len(songs)))



# ---------------------------------------------------------------- helpers --
TONES = {'G': 'G B D', 'D7': 'D F# A C', 'C': 'C E G', 'A7': 'A C# E G', 'D': 'D F# A',
         'E7': 'E G# B D', 'Am': 'A C E', 'Em': 'E G B', 'G7': 'G B D F', 'F': 'F A C',
         'Dm': 'D F A', 'Gm': 'G Bb D', 'Cm': 'C Eb G', 'Eb': 'Eb G Bb', 'Bb': 'Bb D F'}


def pcs(name):
    return [(NAMES[x[0]] + x[1:].count('#') - x[1:].count('b')) % 12 for x in TONES[name].split()]


def voicing(name, lo=55, n=3):
    """n closest chord tones above lo (closed voicing)"""
    p = pcs(name)
    out, m = [], lo
    while len(out) < n:
        if m % 12 in p:
            out.append(m)
        m += 1
    return out


def bass_root(name, lo=36):
    r = pcs(name)[0]
    m = lo + (r - lo % 12) % 12
    return m


def bars_chords(bars):
    """per bar 'C' or 'D7 G' (half a bar each) -> [(start within bar in 16ths, length, name)]"""
    out = []
    for b, text in enumerate(bars):
        names = text.split()
        ln = 16 // len(names)            # one, two or four per bar
        for k, n in enumerate(names):
            out.append((b * 16 + k * ln, ln, n))
    return out



# ---------------------------------------------------------------- summer instruments --
P_STEEL   = ((0x03, 0x1E, 0xF5, 0x45, 0x00), (0x01, 0x00, 0xF4, 0x46, 0x00), 0x08)   # steel drum
P_MARIMBA = ((0x04, 0x20, 0xFA, 0x78, 0x00), (0x01, 0x00, 0xF7, 0x77, 0x00), 0x06)
P_ORGAN   = ((0x21, 0x28, 0xF4, 0x07, 0x00), (0x21, 0x00, 0xF4, 0x07, 0x00), 0x07)   # offbeat chords (short)

TONES.update({'C': 'C E G', 'F': 'F A C', 'G': 'G B D', 'G7': 'G B D F', 'Am': 'A C E', 'Em': 'E G B',
              'Dm': 'D F A', 'Fmaj7': 'F A C E', 'Em7': 'E G B D', 'Dm7': 'D F A C', 'Cmaj7': 'C E G B',
              'Am7': 'A C E G'})


def groove(s, t, chord, sh=0, bd=True, stabs=True, arp_ch=None):
    """one bar of accompaniment: bouncing octave bass (ch4), offbeat chord stabs (ch2,3), thumping bass drum, offbeat hi-hat"""
    r = bass_root(chord, 36) + sh
    for k in range(0, 16, 2):
        s.note(t + k, 2, 4, r + (12 if k % 4 == 2 else 0), gap=0.4)
    if stabs:
        v = [m + sh for m in voicing(chord, 60, 3)]
        for k in (2, 6, 10, 14):
            s.note(t + k, 2, 2, v[1], gap=0.9)
            s.note(t + k, 2, 3, v[2], gap=0.9)
    if arp_ch is not None:                           # sparkling eighth-note arpeggio
        arp = [m + sh for m in voicing(chord, 72, 3)]
        for k in range(0, 16, 2):
            s.note(t + k, 2, arp_ch, arp[(k // 2) % 3], gap=0.5)
    for k in (2, 6, 10, 14):
        s.drum(t + k, HH)
    if bd:
        for k in (0, 4, 8, 12):
            s.drum(t + k, BD)
    s.drum(t + 4, SD)
    s.drum(t + 12, SD)


def song_title():
    """Menu: upbeat summer pop in G major, 124 bpm.  G D Em C progression, steel drum melody,
       on the second pass a marimba doubles an octave below, plus a glockenspiel arpeggio."""
    s = Song(bpm=124, div=4)
    s.patch(0, 0, P_STEEL)
    s.patch(0, 1, P_MARIMBA)
    s.patch(0, 2, P_ORGAN)
    s.patch(0, 3, P_ORGAN)
    s.patch(0, 4, P_BASS)
    s.patch(0, 5, P_GLOCK)
    BAR = 16
    CH = ['G', 'D', 'Em', 'C', 'G', 'D', 'C', 'D']
    MEL = ["D5/2 G5/2 B5/2 D6/4 B5/2 C6/2 B5/2", "A5/4 F#5/2 A5/2 D6/4 C6/2 A5/2",
           "B5/2 G5/2 E5/2 G5/2 B5/4 E6/4", "C6/2 B5/2 A5/2 G5/2 E5/4 G5/4",
           "D6/2 D6/2 B5/2 D6/2 G6/4 F#6/2 E6/2", "F#6/4 D6/2 A5/2 F#5/4 A5/4",
           "E6/2 D6/2 C6/2 B5/2 A5/2 G5/2 E5/2 G5/2", "A5/4 B5/2 C6/2 D6/8"]
    t = 0
    for rep in range(2):
        for b in range(8):
            groove(s, t, CH[b], arp_ch=5 if rep else None)
            s.melody(t, MEL[b], 0, gap=0.15)
            if rep:
                s.melody(t, MEL[b], 1, shift=-12, gap=0.15)
            if b == 7:
                for k in range(12, 16):
                    s.drum(t + k, SD)
            t += BAR
        s.drum(t, CYM | BD)
    s.drum(0, CYM | BD)
    s.loop_tick = 0
    s.end_tick = t
    return s


# Chiptune instruments: OPL2 has no square wave, so FM imitates one.  Feedback/modulation kept low so it does not sound harsh, with a slight decay
P_SQ      = ((0x22, 0x1E, 0xF2, 0x2F, 0x00), (0x21, 0x04, 0xF2, 0x1F, 0x00), 0x08)   # lead (soft square)
P_SQ_ECHO = ((0x22, 0x22, 0xF2, 0x2F, 0x00), (0x21, 0x16, 0xF2, 0x1F, 0x00), 0x08)   # echo (quiet)
P_PULSE   = ((0x21, 0x28, 0xF4, 0x2F, 0x00), (0x21, 0x10, 0xF4, 0x3F, 0x00), 0x06)   # arpeggio (quiet and short)
P_TRI     = ((0x20, 0x3F, 0xF0, 0x0F, 0x00), (0x20, 0x00, 0xF0, 0x0F, 0x00), 0x00)   # bass (sine imitating a triangle wave)


def song_play():
    """Match: 8-bit chiptune in E minor, 164 bpm (newly composed).  Everything plays from the first bar.
       Square lead + echo one beat behind, sixteenth-note chord arpeggios, triangle bass jumping in octaves,
       noise drums.  A 8 bars (Em C G D) + B 8 bars (C D Em Em C D B B), looped."""
    TONES.update({'B': 'B D# F#'})
    s = Song(bpm=164, div=4)
    BAR = 16
    for ch, pt in ((0, P_SQ), (1, P_SQ_ECHO), (2, P_PULSE), (4, P_TRI)):
        s.patch(0, ch, pt)
    A_CH = ['Em', 'C', 'G', 'D', 'Em', 'C', 'G', 'D']
    A = ["E5/2 G5/2 B5/2 E6/2 D6/2 B5/2 G5/2 B5/2", "C6/4 B5/2 A5/2 G5/2 E5/2 G5/4",
         "D5/2 G5/2 B5/2 D6/2 G6/4 F#6/2 D6/2", "F#6/4 E6/2 D6/2 A5/8",
         "E6/2 E6/1 E6/1 D6/2 E6/2 G6/4 E6/4", "C6/2 D6/2 E6/2 G6/2 E6/2 C6/2 A5/4",
         "B5/2 D6/2 G6/2 B6/2 A6/2 G6/2 D6/4", "F#6/2 A6/2 F#6/2 D6/2 A5/2 D6/2 F#6/4"]
    B_CH = ['C', 'D', 'Em', 'Em', 'C', 'D', 'B', 'B']
    B = ["G6/4 E6/4 C6/4 E6/4", "F#6/4 D6/4 A5/4 D6/4",
         "G6/2 F#6/2 E6/2 D6/2 B5/4 E6/4", "E6/2 F#6/2 G6/2 A6/2 B6/8",
         "C7/4 B6/2 G6/2 E6/4 G6/4", "A6/4 F#6/2 D6/2 A5/4 D6/4",
         "D#6/2 F#6/2 B6/2 A6/2 F#6/2 D#6/2 B5/4", "B5/2 C#6/2 D#6/2 F#6/2 B6/8"]

    def bar(t, chord, line, roll=False):
        # lead + echo one beat (eighth note) behind
        s.melody(t, line, 0, shift=-12, gap=0.25)          # an octave lower for softness
        s.melody(t + 2, line, 1, shift=-12, gap=0.25)
        # sixteenth-note chord arpeggio (up and down)
        v = voicing(chord, 57, 3)
        arp = [v[0], v[1], v[2], v[1]]
        for k in range(16):
            s.note(t + k, 1, 2, arp[k % 4], gap=0.2)
        # triangle bass: eighth notes, jumping between root and octave
        r = bass_root(chord, 36)
        for k in range(0, 16, 2):
            s.note(t + k, 2, 4, r + (12 if k % 4 == 2 else 0), gap=0.3)
        # noise drums: kick 1, 3, 3& / snare 2, 4 / eighth-note hi-hat
        for k in range(0, 16, 2):
            s.drum(t + k, HH)
        for k in (0, 8, 10):
            s.drum(t + k, BD)
        s.drum(t + 4, SD)
        s.drum(t + 12, SD)
        if roll:
            for k in range(12, 16):
                s.drum(t + k, SD)

    t = 0
    s.loop_tick = 0
    for b in range(8):
        bar(t, A_CH[b], A[b], roll=(b == 7))
        t += BAR
    for b in range(8):
        bar(t, B_CH[b], B[b], roll=(b == 7))
        t += BAR
    s.end_tick = t
    return s


def song_win():
    """Match end: short, bright fanfare (steel drum + brass)"""
    s = Song(bpm=140, div=4)
    s.patch(0, 0, P_STEEL)
    s.patch(0, 1, P_BRASS)
    s.patch(0, 2, P_BRASS)
    s.patch(0, 3, P_MUTED)
    s.patch(0, 4, P_BASS)
    s.melody(0, "C5/2 E5/2 G5/2 C6/4 G5/2 C6/2 E6/8 D6/2 E6/2 G6/12", 0, gap=0.2)
    s.melody(0, "E4/2 G4/2 C5/2 E5/4 C5/2 E5/2 G5/8 F5/2 G5/2 B5/12", 1, gap=0.25)
    for st, ln, name in ((0, 8, 'C'), (8, 8, 'C'), (16, 4, 'F'), (20, 4, 'G'), (24, 12, 'C')):
        v = voicing(name, 52, 3)
        s.note(st, ln, 2, v[1], gap=0.3)
        s.note(st, ln, 3, v[2], gap=0.3)
        s.note(st, ln, 4, bass_root(name, 36), gap=0.3)
    for k, m in enumerate((43, 45, 48, 50)):
        s.tom_pitch(16 + k, m)
        s.drum(16 + k, TOM)
    s.drum(0, BD | CYM)
    s.drum(8, BD | SD)
    s.drum(24, BD | CYM)
    s.end_tick = 40
    return s


def main():
    songs = [render(song_title(), 'AVTITLE'), render(song_play(), 'AVPLAY'), render(song_win(), 'AVWIN')]
    if '--vgm' in sys.argv:
        for name, data in songs:
            open(os.path.join(ROOT, name + '.VGM'), 'wb').write(data)
    bundle(os.path.join(ROOT, 'SOUND.DAT'), songs)


if __name__ == '__main__':
    main()
