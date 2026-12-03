# -*- coding: utf-8 -*-
"""SOPVGA.EXE background music - builds AdLib (OPL2) VGM tunes and bundles them into a single SOUND.DAT.

   usage :  python tools/mkmusic.py [output folder] [--vgm]   (default: sopwith folder)
            with --vgm the VGM files before bundling are also kept separately (for listening)

   SOUND.DAT layout (same frame as the allycat version, only the marker differs)
       0..7    "SWSND10" + 0
       8..9    tune count
       10..    20 bytes per tune  name 12 / start offset 4 / length 4
       then    VGM data (YM3812, waits based on 44100Hz)

   tunes (same order as in swopl.c)
       SWTITLE  title and menus   brass arrangement of the original title tune (score tunes[]) (loops)
       SWFLY    in flight         WWI-style march, trio is the original theme (loops)
       SWWIN    on winning        short fanfare
       SWOVER   game over         slowly descending G minor

   instrument table, VGM writing and bundling are the same as allycat/tools/mkmusic.py.
"""
import os, struct, sys, math

SR = 44100
TICK = SR * 65536 / 1193182.0           # samples per BIOS clock tick (about 55ms)

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
EXE = open(os.path.join(ROOT, 'SOPWITH2.EXE'), 'rb').read()
DSEG = EXE[0x9B60:]                     # data segment initial values

# ---------------------------------------------------------------- instruments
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


# ---------------------------------------------------------------- score frame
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
                v.w(0xB0 + e[3], last_b0.get(e[3], 0))     # keep the pitch, release only the key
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
    head = bytearray(b'SWSND10\0')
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



# ---------------------------------------------------------------- helpers ----
TONES = {'G': 'G B D', 'D7': 'D F# A C', 'C': 'C E G', 'A7': 'A C# E G', 'D': 'D F# A',
         'E7': 'E G# B D', 'Am': 'A C E', 'Em': 'E G B', 'G7': 'G B D F', 'F': 'F A C',
         'Dm': 'D F A', 'Gm': 'G Bb D', 'Cm': 'C Eb G', 'Eb': 'Eb G Bb', 'Bb': 'Bb D F'}


def pcs(name):
    return [(NAMES[x[0]] + x[1:].count('#') - x[1:].count('b')) % 12 for x in TONES[name].split()]


def voicing(name, lo=55, n=3):
    """the n chord tones nearest above lo (closed voicing)"""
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
    """per bar 'C' or 'D7 G' (half a bar each) -> [(start in 16ths within the bar, length, name)]"""
    out = []
    for b, text in enumerate(bars):
        names = text.split()
        ln = 16 // len(names)            # one, two or four per bar
        for k, n in enumerate(names):
            out.append((b * 16 + k * ln, ln, n))
    return out


def tune_notes():
    """reads the original score (tunes[], DS:0037..) by the same rules as the original playnote.
       -> (tick, length, midi or None) for one cycle (356 ticks)"""
    tofs = struct.unpack_from('<7H', DSEG, 0x9BB)

    def cstr(o):
        s = b''
        while DSEG[o]:
            s += bytes([DSEG[o]])
            o += 1
        return s.decode()
    tunes = [cstr(o) for o in tofs]
    noteofs = [0, 2, 3, 5, 7, 8, 10]
    freq = [440, 466, 494, 523, 554, 587, 622, 659, 698, 740, 784, 831]
    line = pos = 0
    oct_ = 0x100
    t, out = 0, []
    wrapped = False
    while True:
        first, digits, adj, dotted, idx, nc = 1, '', 0, 2, 0, ''
        while True:
            if line == 0 and pos == 0:
                oct_ = 0x100
            c = tunes[line][pos].upper() if pos < len(tunes[line]) else ''
            pos += 1
            if not c:
                line += 1
                pos = 0
                if not tunes[line]:
                    line = 0
                    wrapped = True
                if first:
                    continue
                break
            first = 0
            if c == '/':
                break
            if c.isalpha():
                if c <= 'G':
                    idx = noteofs[ord(c) - 65]
                nc = c
            elif c == '>':
                oct_ <<= 1
            elif c == '<':
                oct_ >>= 1
            elif c == '+':
                adj += 1
            elif c == '-':
                adj -= 1
            elif c == '.':
                dotted = 3
            elif c.isdigit():
                digits += c
        d = int(digits) if digits else 4
        dur = ((dotted * 1440) // (d * 60)) >> 1
        if nc == 'R':
            m = None
        else:
            i, o = idx + adj, 0x100
            while i < 0:
                i += 12
                o >>= 1
            while i >= 12:
                i -= 12
                o <<= 1
            f = (freq[i] * oct_ * o) >> 16
            m = int(round(69 + 12 * math.log2(f / 440.0)))
        if wrapped:                     # went around once, back at the first note
            return out, t
        out.append((t, dur, m))
        t += dur


def oompah(s, t, chords, chs=(1, 2, 3), bassch=4, drums=True, snare=True):
    """march accompaniment: bass on beats 1, 3 (root, fifth), chords on beats 2, 4, bass drum/snare"""
    for st, ln, name in chords:
        root = bass_root(name, 36)
        for k in range(0, ln, 4):
            b = t + st + k
            if (st + k) % 8 == 0:
                s.note(b, 3, bassch, root if (st + k) % 16 == 0 or ln < 16 else root + 7 - (12 if root + 7 > 50 else 0), gap=0.5)
                if drums:
                    s.drum(b, BD)
            else:
                for v, m in enumerate(voicing(name, 55)):
                    s.note(b, 2, chs[v], m, gap=0.4)
                if drums and snare:
                    s.drum(b, SD)


# ---------------------------------------------------------------- title -----
TITLE_CHORDS = [(0, 'G'), (22, 'D7'), (31, 'G'), (40, 'C'), (49, 'A7'), (58, 'D'), (67, 'C'),
                (89, 'D7'), (92, 'G'), (95, 'C'), (98, 'G'),
                (116, 'G'), (138, 'D7'), (147, 'G'), (156, 'C'), (165, 'A7'), (174, 'D'),
                (183, 'C'), (189, 'D'), (205, 'A7'), (208, 'D'), (211, 'A7'), (214, 'D'),
                (232, 'D7'), (235, 'G'), (251, 'E7'), (267, 'Am'), (283, 'D7'), (296, 'G'),
                (299, 'D7'), (302, 'G'), (311, 'Em'), (320, 'C'), (323, 'D7'), (332, 'G'), (356, None)]


def song_title():
    """title: arrangement of the original title tune (six-line score, one cycle 356 ticks).
       Melody and timing are as in the original (one tick = one BIOS clock tick).  Plays twice.
         cycle 1  clarinet melody, long horn chords, tuba bass, bass drum only
         cycle 2  trumpet melody + in the second half the flute an octave above, chords cut on every beat
                  like a march, snare, cymbal
    """
    s = Song(tick_samples=TICK)
    notes, period = tune_notes()
    s.loop_tick = 0
    for rep in range(2):
        t0 = rep * period
        s.patch(t0, 0, P_CLAR if rep == 0 else P_BRASS)
        for ch in (1, 2, 3):
            s.patch(t0, ch, P_MUTED)
        s.patch(t0, 4, P_BASS)
        s.patch(t0, 5, P_FLUTE)
        for st, ln, m in notes:
            s.note(t0 + st, ln, 0, m, gap=0.25)
            if rep == 1 and st >= 232:
                s.note(t0 + st, ln, 5, None if m is None else m + 12, gap=0.25)
        for k in range(len(TITLE_CHORDS) - 1):
            st, name = TITLE_CHORDS[k]
            en = TITLE_CHORDS[k + 1][0]
            chord = voicing(name, 55)
            root = bass_root(name, 36)
            if rep == 0:
                for v, m in enumerate(chord):
                    s.note(t0 + st, en - st, 1 + v, m, gap=0.5)
                s.note(t0 + st, en - st, 4, root, gap=0.5)
                s.drum(t0 + st, BD)
            else:                   # cut on every beat (9 ticks)
                b = st
                while b < en:
                    ln = min(9, en - b)
                    for v, m in enumerate(chord):
                        s.note(t0 + b, max(1, ln - 3), 1 + v, m, gap=0.3)
                    s.note(t0 + b, ln, 4, root if (b - st) % 18 == 0 else root + 7 - (12 if root + 7 > 50 else 0), gap=0.4)
                    s.drum(t0 + b, BD if (b - st) % 18 == 0 else SD)
                    b += ln
        s.drum(t0, CYM | BD)
    s.drum(period + 232, CYM | BD)
    s.end_tick = 2 * period
    return s


# ---------------------------------------------------------------- in flight -
MARCH_A = [
    "D5/4 B4/2 C5/2 D5/4 G5/4",
    "F#5/2 E5/2 D5/2 C5/2 B4/4 D5/4",
    "E5/4 C5/2 D5/2 E5/4 A5/4",
    "G5/2 F#5/2 E5/2 D5/2 C#5/4 A4/4",
    "D5/4 F#5/2 G5/2 A5/4 D5/4",
    "E5/2 F#5/2 G5/2 E5/2 F#5/4 D5/4",
    "B4/2 C5/2 D5/2 B4/2 A4/4 F#4/4",
    "G4/8 r/4 D5/4",
]
MARCH_A2 = MARCH_A[:6] + ["C5/2 B4/2 A4/2 G4/2 F#4/4 A4/4", "G4/4 D4/2 G4/2 G4/4 r/4"]
MARCH_A_CH = ['G', 'D7 G', 'C Am', 'A7', 'D', 'A7 D', 'D7', 'G']
MARCH_A2_CH = MARCH_A_CH[:6] + ['D7', 'G']
# trio: original theme reshaped into 4 beats, in C major (written a fifth down from G)
MARCH_B = [
    "B4/4 D5/4 D5/8", "C5/2 B4/2 A4/4 B4/8", "C5/4 C#5/4 D5/8", "D5/12 r/2 D5/2",
    "E5/4 G5/4 G5/8", "A5/2 G5/2 E5/4 D5/8", "B4/4 D5/4 D5/8", "C5/2 B4/2 A4/4 B4/8",
    "C5/4 C#5/4 D5/8", "E5/4 A5/4 A5/8", "G5/2 F#5/2 E5/4 D5/8", "D5/4 G5/8 G5/4",
    "G#5/8 A5/8", "A5/4 C6/8 B5/2 A5/2", "G5/4 B5/4 A5/4 F#5/4", "G5/12 r/4",
]
MARCH_B_CH = ['C', 'G7 C', 'F D7 G G', 'G7', 'F', 'G7 Dm C C', 'C', 'G7 C',
              'F D7 G G', 'D7', 'D7 G', 'G7 C C C', 'A7 Dm', 'G7', 'C G7', 'C']


def song_fly():
    """in flight (loops): WWI-style march, one beat = quarter note at 116.
         intro 2 bars   snare roll, D7 chord three times
         A (16 bars)    trumpet melody, the flute doubles an octave above in the last eight bars
         trio (16)      original title theme reshaped into 4 beats in C major, trombone and clarinet
         back to A (loops from after the intro)
       oom-pah accompaniment: tuba on beats 1, 3, horn on 2, 4.  It is heard together with the plane sound (PC speaker),
       so the volume is set not to stand out too much.
    """
    s = Song(bpm=116, div=4)
    BAR = 16
    s.patch(0, 0, P_BRASS)
    for ch in (1, 2, 3):
        s.patch(0, ch, P_MUTED)
    s.patch(0, 4, P_BASS)
    s.patch(0, 5, P_FLUTE)
    # intro
    for k in range(16):
        s.drum(k, SD)
    s.drum(0, BD)
    for b in (16, 20, 24):
        for v, m in enumerate(voicing('D7', 55)):
            s.note(b, 3, 1 + v, m, gap=0.3)
        s.note(b, 3, 4, bass_root('D7', 36), gap=0.3)
        s.note(b, 3, 0, 74, gap=0.3)
        s.drum(b, BD | CYM if b == 16 else BD)
    t = 2 * BAR
    s.loop_tick = t
    # A
    for b, line in enumerate(MARCH_A):
        s.melody(t + b * BAR, line, 0, gap=0.3)
    oompah(s, t, bars_chords(MARCH_A_CH))
    t += 8 * BAR
    for b, line in enumerate(MARCH_A2):
        s.melody(t + b * BAR, line, 0, gap=0.3)
        s.melody(t + b * BAR, line, 5, shift=12, gap=0.3)
    oompah(s, t, bars_chords(MARCH_A2_CH))
    s.drum(2 * BAR, CYM | BD)
    s.drum(10 * BAR, CYM | BD)
    t += 8 * BAR
    # trio
    s.patch(t, 0, P_TROMB)
    s.patch(t, 5, P_CLAR)
    for b, line in enumerate(MARCH_B):
        s.melody(t + b * BAR, line, 0, shift=-19, gap=0.25)
        s.melody(t + b * BAR, line, 5, shift=-7, gap=0.25)
    oompah(s, t, bars_chords(MARCH_B_CH), snare=False)
    s.drum(t, CYM | BD)
    for k in range(12, 16):                  # snare roll before the transition
        s.drum(t + 15 * BAR + k, SD)
    s.patch(t + 16 * BAR, 0, P_BRASS)
    s.patch(t + 16 * BAR, 5, P_FLUTE)
    t += 16 * BAR
    s.end_tick = t
    return s


# ---------------------------------------------------------------- win / end -
def song_win():
    """on winning: short fanfare (two trumpets, horn, tom instead of timpani, cymbal)"""
    s = Song(bpm=132, div=4)
    s.patch(0, 0, P_BRASS)
    s.patch(0, 1, P_BRASS)
    for ch in (2, 3):
        s.patch(0, ch, P_MUTED)
    s.patch(0, 4, P_BASS)
    s.melody(0, "D5/2 D5/1 D5/1 G5/4 D5/2 G5/2 B5/8 A5/2 G5/2 F#5/2 A5/2 G5/12", 0, gap=0.25)
    s.melody(0, "B4/2 B4/1 B4/1 D5/4 B4/2 D5/2 G5/8 F#5/2 E5/2 D5/2 C5/2 B4/12", 1, gap=0.25)
    for st, ln, name in ((0, 8, 'G'), (8, 8, 'G'), (16, 4, 'C'), (20, 4, 'D7'), (24, 12, 'G')):
        ch = voicing(name, 55)
        for v, m in enumerate(ch[1:]):
            s.note(st, ln, 2 + v, m, gap=0.4)
        s.note(st, ln, 4, bass_root(name, 36), gap=0.4)
    for k, m in enumerate((43, 43, 43, 50)):
        s.tom_pitch(k * 2, m)
        s.drum(k * 2, TOM)
    s.drum(0, BD | CYM)
    s.drum(8, BD)
    s.drum(24, BD | CYM)
    s.end_tick = 40
    return s


def song_over():
    """game over: slowly descending G minor (clarinet, string chords, tuba)"""
    s = Song(bpm=76, div=4)
    s.patch(0, 0, P_CLAR)
    for ch in (1, 2, 3):
        s.patch(0, ch, P_STRINGS)
    s.patch(0, 4, P_BASS)
    s.melody(0, "D5/4 C5/4 Bb4/4 A4/4 G4/8 F#4/8 G4/16", 0, gap=0.3)
    for st, ln, name in ((0, 8, 'Gm'), (8, 8, 'Cm'), (16, 8, 'Gm'), (24, 8, 'D7'), (32, 16, 'Gm')):
        for v, m in enumerate(voicing(name, 55)):
            s.note(st, ln, 1 + v, m, gap=0.4)
        s.note(st, ln, 4, bass_root(name, 36), gap=0.4)
    s.drum(0, BD)
    s.drum(32, BD | CYM)
    s.end_tick = 48
    return s


def main():
    out = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].startswith('-') else ROOT
    songs = [render(song_title(), 'SWTITLE'), render(song_fly(), 'SWFLY'),
             render(song_win(), 'SWWIN'), render(song_over(), 'SWOVER')]
    if '--vgm' in sys.argv:
        for name, data in songs:
            open(os.path.join(out, name + '.VGM'), 'wb').write(data)
    bundle(os.path.join(out, 'SOUND.DAT'), songs)


if __name__ == '__main__':
    main()
