# -*- coding: utf-8 -*-
"""KOREAVGA.EXE background music - builds AdLib (OPL2) VGM songs and bundles them into SOUND.DAT.

   Usage :  python mkmusic.py [output folder] [--vgm]   (default: one level above this folder)
            --vgm also keeps the VGM files before bundling (for listening)

   SOUND.DAT layout
       0..7    "KRSND10" + 0
       8..9    song count (2 bytes, low byte first)
       10..    20 bytes per song  name 12 (0-padded) / start offset 4 / length 4
       then    VGM data (VGM files as-is)

       KTITLE.VGM  menu         Arirang - rock arrangement (D major, 132 BPM, looped)
       KGAME.VGM   in game      Korobeiniki -> Arirang medley (170 BPM, looped)
       KCLEAR.VGM  stage clear  short fanfare made from the "neomeoganda" phrase
       KOVER.VGM   game over    slow, sinking minor tune
       KCOUNT.VGM  effect       "ding" when converting bonus to score (uses channel 5 only)

   Both melodies are old folk songs (no copyright); the arrangements are new.
   OPL2 rhythm mode: melodic channels 0..5 + bass drum/snare/hi-hat/tom/cymbal.
       0 lead   1 lead double (octave)   2 bass   3..5 chords or gayageum-style plucking
"""
import os, struct, sys

SR = 44100

# ---------------------------------------------------------------- patches ---
# (modulator 20 40 60 80 E0), (carrier 20 40 60 80 E0), C0
P_LEAD   = ((0x21, 0x15, 0xF4, 0x35, 0x00), (0x21, 0x02, 0xF2, 0x15, 0x00), 0x0C)
P_LEAD2  = ((0x21, 0x18, 0xF4, 0x35, 0x00), (0x21, 0x0A, 0xF2, 0x15, 0x00), 0x0C)
P_BASS   = ((0x20, 0x1D, 0xB4, 0x0F, 0x00), (0x21, 0x00, 0xC3, 0x0F, 0x00), 0x3E)
P_STAB   = ((0x22, 0x1E, 0xF3, 0x16, 0x00), (0x21, 0x10, 0xF3, 0x16, 0x00), 0x01)
P_PLUCK  = ((0x01, 0x1B, 0xF6, 0x56, 0x00), (0x01, 0x06, 0xF4, 0x57, 0x00), 0x0A)
P_PAD    = ((0x21, 0x22, 0x74, 0x24, 0x00), (0x21, 0x0C, 0x63, 0x25, 0x00), 0x0C)
# rhythm section
P_BD     = ((0x00, 0x07, 0xD8, 0x0F, 0x00), (0x00, 0x00, 0xF5, 0x0F, 0x00), 0x38)
P_HH_SD  = ((0x01, 0x0C, 0xF8, 0x0F, 0x00), (0x01, 0x04, 0xF7, 0x0F, 0x00), 0x39)
P_TOM_CY = ((0x04, 0x05, 0xF7, 0x0F, 0x00), (0x0E, 0x0C, 0xC9, 0x0F, 0x00), 0x3D)

BD, SD, TOM, CYM, HH = 0x10, 0x08, 0x04, 0x02, 0x01

OP1 = [0x00, 0x01, 0x02, 0x08, 0x09, 0x0A, 0x10, 0x11, 0x12]
OP2 = [0x03, 0x04, 0x05, 0x0B, 0x0C, 0x0D, 0x13, 0x14, 0x15]

def fnum_block(midi):
    f = 440.0 * 2.0 ** ((midi - 69) / 12.0)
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
    """'E5/4 B4/2 r/2 ...' -> [(start, length, midi or None)]  unit: 16th notes"""
    out, t = [], 0
    for tok in text.split():
        name, ln = tok.split('/')
        ln = int(ln)
        out.append((t, ln, None if name == 'r' else midi(name)))
        t += ln
    return out, t

# ---------------------------------------------------------------- score frame
class Song:
    def __init__(self, bpm):
        self.tick_samples = SR * 60.0 / bpm / 4          # one 16th-note step
        self.ev = []                                     # (step, order, kind, values...)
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

    def level(self, t, ch, tl):
        self.ev.append((t, 0, 'level', ch, tl))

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
        if car:
            for r, v in zip((0x20, 0x40, 0x60, 0x80, 0xE0), car):
                self.w(r + OP2[ch], v)
        self.w(0xC0 + ch, c0)

def render(song, name, effect=False):
    """effect=True means a sound effect: leaves the rhythm section/global settings alone and only turns off the channels it used
       (because it is played on top of a song that is sounding)"""
    v = Writer()
    rhythm = 0x20
    if not effect:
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
    carrier_patch = {}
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
                carrier_patch[e[3]] = e[4]
            elif kind == 'on':
                fn, blk = fnum_block(e[4])
                v.w(0xB0 + e[3], blk << 2 | fn >> 8)          # key off first
                v.w(0xA0 + e[3], fn & 0xFF)
                v.w(0xB0 + e[3], 0x20 | blk << 2 | fn >> 8)
            elif kind == 'off':
                v.w(0xB0 + e[3], 0x00)
            elif kind == 'drum':
                mask |= e[3]
            elif kind == 'tompitch':
                fn, blk = fnum_block(e[4])
                v.w(0xA8, fn & 0xFF)
                v.w(0xB8, blk << 2 | fn >> 8)
            elif kind == 'level':
                ch, tl = e[3], e[4]
                v.w(0x40 + OP2[ch], tl)
            i += 1
        if mask:
            v.w(0xBD, rhythm & ~mask)
            v.w(0xBD, rhythm | mask)

    v.wait_until(song.end_tick * song.tick_samples)
    used = sorted({e[3] for e in song.ev if e[2] == 'on'}) if effect else range(9)
    for ch in used:
        v.w(0xB0 + ch, 0x00)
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
    print('%-11s %6d 바이트  %5.1f초%s' % (name, DATA + len(v.d),
          v.samples / SR, '  (되풀이)' if loop_offset is not None else ''))
    return name, bytes(hdr) + bytes(v.d)

def bundle(path, songs):
    """(name, VGM data) list -> SOUND.DAT"""
    head = bytearray(b'KRSND10\0')
    head += struct.pack('<H', len(songs))
    off = len(head) + 20 * len(songs)
    body = bytearray()
    for name, data in songs:
        head += name.encode('ascii').ljust(12, b'\0')[:12]
        head += struct.pack('<II', off + len(body), len(data))
        body += data
    with open(path, 'wb') as f:
        f.write(bytes(head) + bytes(body))
    print('%s  %d 바이트, %d 곡' % (os.path.basename(path), len(head) + len(body), len(songs)))

# ---------------------------------------------------------------- accompaniment patterns
def bass_octaves(s, t, roots, ch=2, bars=None):
    """Drives the root in eighth-note octaves every bar"""
    for b, root in enumerate(roots):
        r = midi(root)
        for k in range(8):
            s.note(t + b * 16 + k * 2, 2, ch, r + (12 if k % 2 else 0), gap=0.35)

def bass_drive(s, t, roots, ch=2):
    """Root in eighth notes, rising 5th-octave on the last beat"""
    for b, root in enumerate(roots):
        r = midi(root)
        pat = [0, 0, 12, 0, 0, 0, 12, 7]
        for k in range(8):
            s.note(t + b * 16 + k * 2, 2, ch, r + pat[k], gap=0.3)

CHORD = {'Am': ('A3', 'C4', 'E4'), 'E': ('G#3', 'B3', 'E4'), 'Dm': ('A3', 'D4', 'F4'),
         'C': ('G3', 'C4', 'E4'), 'F': ('A3', 'C4', 'F4'), 'G': ('G3', 'B3', 'D4'),
         'D': ('A3', 'D4', 'F#4'), 'Bm': ('B3', 'D4', 'F#4'), 'A': ('A3', 'C#4', 'E4'),
         'Em': ('G3', 'B3', 'E4')}

def stabs(s, t, chords, syncopated=False):
    """Short chord stab on every offbeat (eighth after the beat)"""
    for b, name in enumerate(chords):
        spots = (2, 6, 10, 14) if not syncopated else (2, 5, 8, 10, 14)
        for k in spots:
            for v, n in enumerate(CHORD[name]):
                s.note(t + b * 16 + k, 1, 3 + v, midi(n), gap=0.25)

def pluck_arp(s, t, chords, up=12):
    """Arpeggio running up and down in 16th notes, like plucking a gayageum"""
    order = [0, 1, 2, 3, 2, 1, 0, 1, 2, 3, 2, 1, 0, 2, 3, 2]
    for b, name in enumerate(chords):
        tones = [midi(n) + up for n in CHORD[name]]
        tones.append(tones[0] + 12)
        for k in range(16):
            s.note(t + b * 16 + k, 1, 3 + (k % 3), tones[order[k]], gap=0.0)

def drums_rock(s, t, bars, busy=False, crash=True, fill=True):
    for b in range(bars):
        o = t + b * 16
        s.drum(o, BD | (CYM if crash and b == 0 else 0))
        s.drum(o + 4, SD)
        s.drum(o + 8, BD)
        if busy:
            s.drum(o + 6, BD)
            s.drum(o + 11, BD)
        s.drum(o + 12, SD)
        step = 1 if busy else 2
        for k in range(0, 16, step):
            if k not in (0, 4, 8, 12) or not busy:
                s.drum(o + k, HH)
        last = fill and b == bars - 1
        if last:
            for k, m in zip((8, 10, 12, 13, 14, 15), (55, 52, 50, 48, 45, 43)):
                s.tom_pitch(o + k, m)
                s.drum(o + k, TOM if k < 12 or k % 2 == 0 else SD)

def drums_build(s, t, bars):
    """Intro: snare drives from eighths -> sixteenths"""
    for b in range(bars):
        o = t + b * 16
        s.drum(o, BD | CYM if b == 0 else BD)
        step = 2 if b < bars - 1 else 1
        for k in range(0, 16, step):
            s.drum(o + k, SD if k >= 8 or b == bars - 1 else HH)

# ---------------------------------------------------------------- melodies --
KOROBEINIKI = [
    "E5/4 B4/2 C5/2 D5/4 C5/2 B4/2",
    "A4/4 A4/2 C5/2 E5/4 D5/2 C5/2",
    "B4/6 C5/2 D5/4 E5/4",
    "C5/4 A4/4 A4/4 r/4",
    "r/2 D5/4 F5/2 A5/4 G5/2 F5/2",
    "E5/6 C5/2 E5/4 D5/2 C5/2",
    "B4/4 B4/2 C5/2 D5/4 E5/4",
    "C5/4 A4/4 A4/4 r/4",
]
K_ROOTS  = ['E2', 'A2', 'G#2', 'A2', 'D2', 'C2', 'E2', 'A2']
K_CHORDS = ['E', 'Am', 'E', 'Am', 'Dm', 'C', 'E', 'Am']

# First two lines of Arirang ("Arirang arirang arariyo / Arirang gogaero neomeoganda") - C major
ARIRANG = [
    "G4/6 A4/2 G4/4 A4/4",
    "C5/6 D5/2 C5/4 D5/4",
    "E5/4 D5/2 C5/2 A4/4 C5/2 D5/2",
    "C5/4 A4/4 G4/8",
    "G4/6 A4/2 G4/4 A4/4",
    "C5/6 D5/2 C5/4 D5/4",
    "E5/4 D5/2 C5/2 A4/4 G4/2 A4/2",
    "C5/12 r/4",
]
A_ROOTS  = ['C2', 'F2', 'A2', 'C2', 'C2', 'F2', 'A2', 'C2']
A_CHORDS = ['C', 'F', 'Am', 'C', 'C', 'F', 'Am', 'C']

def transpose(names, k):
    out = []
    for n in names:
        m = midi(n) + k
        octave, step = divmod(m, 12)
        out.append(['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'][step] + str(octave - 1))
    return out

def put_lines(s, t, lines, ch, shift=0, gap=0.12):
    for b, line in enumerate(lines):
        s.melody(t + b * 16, line, ch, shift, gap)

# ---------------------------------------------------------------- songs -----
def song_game():
    s = Song(170)
    s.patch(0, 0, P_LEAD)
    s.patch(0, 1, P_LEAD2)
    s.patch(0, 2, P_BASS)
    s.patch(0, 3, P_STAB); s.patch(0, 4, P_STAB); s.patch(0, 5, P_STAB)

    # Intro 2 bars: A octave bass + snare drive
    bass_octaves(s, 0, ['A2', 'A2'])
    stabs(s, 0, ['Am', 'E'])
    drums_build(s, 0, 2)
    t = 32
    s.loop_tick = t

    # Korobeiniki 1: lead + octave bass + offbeat chords
    put_lines(s, t, KOROBEINIKI, 0)
    bass_octaves(s, t, K_ROOTS)
    stabs(s, t, K_CHORDS)
    drums_rock(s, t, 8, busy=False)
    t += 8 * 16

    # Korobeiniki 2: double an octave up and tighten the drums
    put_lines(s, t, KOROBEINIKI, 0)
    put_lines(s, t, KOROBEINIKI, 1, shift=12)
    bass_drive(s, t, K_ROOTS)
    stabs(s, t, K_CHORDS, syncopated=True)
    drums_rock(s, t, 8, busy=True)
    t += 8 * 16

    # Arirang 1: melody over gayageum-style arpeggios
    for ch in (3, 4, 5):
        s.patch(t, ch, P_PLUCK)
    put_lines(s, t, ARIRANG, 0, shift=12)
    pluck_arp(s, t, A_CHORDS)
    bass_octaves(s, t, A_ROOTS)
    drums_rock(s, t, 8, busy=False)
    t += 8 * 16

    # Arirang 2: octave double + chords + tight drums, fill at the end
    for ch in (3, 4, 5):
        s.patch(t, ch, P_STAB)
    put_lines(s, t, ARIRANG, 0, shift=12)
    put_lines(s, t, ARIRANG, 1, shift=24)
    bass_drive(s, t, A_ROOTS)
    stabs(s, t, A_CHORDS, syncopated=True)
    drums_rock(s, t, 8, busy=True)
    t += 8 * 16
    for ch in (3, 4, 5):                        # restore the chord patches before looping
        s.patch(t - 1, ch, P_STAB)
    s.end_tick = t
    return s

def song_title():
    s = Song(132)
    k = 2                                       # to D major
    lines = []
    for line in ARIRANG:
        toks = []
        for tok in line.split():
            name, ln = tok.split('/')
            toks.append((name if name == 'r' else transpose([name], k)[0]) + '/' + ln)
        lines.append(' '.join(toks))
    roots  = transpose(A_ROOTS, k)
    chords = ['D', 'G', 'Bm', 'D', 'D', 'G', 'Bm', 'D']

    s.patch(0, 0, P_LEAD)
    s.patch(0, 1, P_LEAD2)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PLUCK)

    # Intro: 2 bars of gayageum-style plucking + drum drive
    pluck_arp(s, 0, ['D', 'D'])
    bass_octaves(s, 0, ['D2', 'D2'])
    drums_build(s, 0, 2)
    t = 32
    s.loop_tick = t

    put_lines(s, t, lines, 0, shift=12)
    pluck_arp(s, t, chords)
    bass_octaves(s, t, roots)
    drums_rock(s, t, 8)
    t += 8 * 16

    put_lines(s, t, lines, 0, shift=12)
    put_lines(s, t, lines, 1, shift=24)
    pluck_arp(s, t, chords, up=24)
    bass_drive(s, t, roots)
    drums_rock(s, t, 8, busy=True)
    t += 8 * 16
    s.end_tick = t
    return s

def song_clear():
    s = Song(180)
    s.patch(0, 0, P_LEAD)
    s.patch(0, 1, P_LEAD2)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4):                           # channel 5 is reserved for the effect (KCOUNT)
        s.patch(0, ch, P_STAB)
    # Drive the "neomeoganda" phrase and end on C
    line = "E5/1 D5/1 C5/1 A4/1 G4/1 A4/1 C5/2 E5/2 G5/2 C6/8"
    s.melody(0, line, 0, gap=0.05)
    s.melody(0, line, 1, shift=-12, gap=0.05)
    for st, name in ((0, 'Am'), (4, 'F'), (8, 'G'), (12, 'C')):
        for v, n in enumerate(CHORD[name][1:]):     # the bass takes the root
            s.note(st, 4 if st < 12 else 8, 3 + v, midi(n) + 12, gap=0.2)
    for st, r in ((0, 'A2'), (4, 'F2'), (8, 'G2'), (12, 'C2')):
        s.note(st, 4 if st < 12 else 8, 2, midi(r))
    for k in range(12):
        s.drum(k, SD if k % 2 else BD | SD)
    s.drum(12, BD | CYM)
    s.end_tick = 24
    return s

def song_over():
    s = Song(84)
    s.patch(0, 0, P_LEAD)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PAD)
    s.melody(0, "E5/4 C5/4 A4/4 G#4/4 A4/12", 0, gap=0.3)
    for st, ln, name in ((0, 8, 'Am'), (8, 8, 'E'), (16, 12, 'Am')):
        for v, n in enumerate(CHORD[name]):
            s.note(st, ln, 3 + v, midi(n), gap=0.3)
    for st, ln, r in ((0, 4, 'A2'), (4, 4, 'G2'), (8, 4, 'F2'), (12, 4, 'E2'), (16, 12, 'A1')):
        s.note(st, ln, 2, midi(r), gap=0.3)
    s.drum(0, BD | CYM)
    s.drum(8, BD)
    s.drum(16, BD | CYM)
    s.end_tick = 28
    return s

# Effect patch: short bell with a metallic edge (no sustain, dies away at once)
P_COIN = ((0x03, 0x1A, 0xF6, 0x47, 0x00), (0x01, 0x02, 0xF7, 0x48, 0x00), 0x06)

def effect_count():
    """Once per 10 bonus points - a "ding" that ends within one clock tick (55ms) (channel 5)"""
    s = Song(60)                                # one 16th-note step = 1/4 s
    s.tick_samples = SR * 0.012                 # here one step = 12ms
    s.patch(0, 5, P_COIN)
    s.note(0, 1.5, 5, midi('E6'), gap=0.0)
    s.note(1.5, 2.5, 5, midi('B6'), gap=0.0)
    s.end_tick = 4
    return s

def main():
    here = os.path.dirname(os.path.abspath(__file__))
    args = [a for a in sys.argv[1:] if a != '--vgm']
    out = args[0] if args else os.path.join(here, '..')
    songs = [render(song_title(),   'KTITLE.VGM'),
             render(song_game(),    'KGAME.VGM'),
             render(song_clear(),   'KCLEAR.VGM'),
             render(song_over(),    'KOVER.VGM'),
             render(effect_count(), 'KCOUNT.VGM', effect=True)]
    bundle(os.path.join(out, 'SOUND.DAT'), songs)
    if '--vgm' in sys.argv:
        for name, data in songs:
            with open(os.path.join(out, name), 'wb') as f:
                f.write(data)

if __name__ == '__main__':
    main()
