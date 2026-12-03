# -*- coding: utf-8 -*-
"""Background music for KVVGA.EXE - composes new AdLib (OPL2) VGM tunes and bundles them into a single SOUND.DAT.

   Usage :  python tools/mkmusic.py [output folder] [--vgm]   (default: kv folder)
              with --vgm the VGM files are also kept separately before bundling (for listening)

   SOUND.DAT layout (same frame as the korea version, only the tag differs)
       0..7    "KVSND10" + 0
       8..9    song count
       10..    20 bytes per song  name 12 / start offset 4 / length 4
       then    VGM data

       KVTITLE.VGM  title/menu     slow, majestic pyramid theme (looped)
       KVGAME.VGM   in game        maqsum rhythm + melody + oud-style broken chords (looped)
       KVBEAT.VGM   in game, F3    percussion and bass only (looped) - where the original had its "tick-tock"
       KVCLEAR.VGM  stage clear    fanfare rising on the hijaz scale
       KVDIE.VGM    death          sinking melody
       KVOVER.VGM   game over      slow ending

   All tunes are newly composed here.  The scale is D hijaz (D Eb F# G A Bb C) -
   the Phrygian dominant that gives a Middle Eastern/Egyptian feel.
   OPL2 rhythm mode: melody channels 0..5 + bass drum/snare/hi-hat/tom/cymbal.
       0 melody (flute)   1 melody doubling   2 bass   3..5 chords/oud-style plucking
"""
import os, struct, sys

SR = 44100

# ---------------------------------------------------------------- instruments ------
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
    """'E5/4 B4/2 r/2 ...' -> [(start, length, midi or None)]  unit: sixteenth note"""
    out, t = [], 0
    for tok in text.split():
        name, ln = tok.split('/')
        ln = int(ln)
        out.append((t, ln, None if name == 'r' else midi(name)))
        t += ln
    return out, t

# ---------------------------------------------------------------- score frame ---
class Song:
    def __init__(self, bpm):
        self.tick_samples = SR * 60.0 / bpm / 4          # one sixteenth-note step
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
    """effect=True means a sound effect: leaves the rhythm section/global setup alone and only silences the channels it used
       (because it is played on top of a tune that is sounding)"""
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
    """list of (name, VGM data) -> SOUND.DAT"""
    head = bytearray(b'KVSND10\0')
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

# ---------------------------------------------------------------- more instruments --
# reed flute (ney) feel: soft melody with breath mixed in
P_NEY    = ((0x61, 0x22, 0x74, 0x16, 0x00), (0x21, 0x00, 0x63, 0x16, 0x00), 0x08)
# oud plucking: fast decay of a plucked string
P_OUD    = ((0x03, 0x19, 0xF5, 0x46, 0x00), (0x01, 0x04, 0xF3, 0x47, 0x00), 0x0A)
# brass fanfare
P_BRASS  = ((0x21, 0x16, 0x86, 0x16, 0x00), (0x21, 0x00, 0x74, 0x17, 0x00), 0x0E)

# ---------------------------------------------------------------- helper functions --
CHORDS = {
    'D':  ('D4', 'F#4', 'A4'),
    'Gm': ('G3', 'Bb3', 'D4'),
    'Cm': ('C4', 'Eb4', 'G4'),
    'Eb': ('Eb4', 'G4', 'Bb4'),
    'Bb': ('Bb3', 'D4', 'F4'),
}
ROOT = {'D': 'D2', 'Gm': 'G2', 'Cm': 'C2', 'Eb': 'Eb2', 'Bb': 'Bb1'}


def put_lines(s, t, lines, ch, shift=0, gap=0.12):
    for b, line in enumerate(lines):
        s.melody(t + b * 16, line, ch, shift, gap)


def maqsum(s, t, bars, fill=True, light=False):
    """Egyptian maqsum rhythm: dum - tek - - tek - dum - - - tek - - tek (sixteenth steps)"""
    for b in range(bars):
        o = t + b * 16
        s.drum(o, BD | (CYM if b == 0 and not light else 0))
        s.drum(o + 2, SD)
        s.drum(o + 6, SD)
        s.drum(o + 8, BD)
        s.drum(o + 12, SD)
        if not light:
            s.drum(o + 14, SD)
            for k in (4, 10):
                s.drum(o + k, HH)
        last = fill and b % 4 == 3
        if last:
            for k, m in zip((9, 11, 13, 15), (50, 47, 45, 43)):
                s.tom_pitch(o + k, m)
                s.drum(o + k, TOM)


def bass_groove(s, t, chords, ch=2):
    """root - root - fifth - root - semitone up - root (hijaz bass)"""
    for b, name in enumerate(chords):
        r = midi(ROOT[name])
        for st, ln, off in ((0, 3, 0), (3, 3, 0), (6, 2, 7), (8, 2, 0), (10, 2, 1), (12, 4, 0)):
            s.note(t + b * 16 + st, ln, ch, r + off, gap=0.3)


def oud_arp(s, t, chords, up=0):
    order = [0, 1, 2, 1, 0, 2, 1, 2, 0, 1, 2, 3, 2, 1, 2, 1]
    for b, name in enumerate(chords):
        tones = [midi(n) + up for n in CHORDS[name]]
        tones.append(tones[0] + 12)
        for k in range(16):
            if k % 2 == 0 or k in (11, 13, 15):
                s.note(t + b * 16 + k, 1, 3 + (k % 3), tones[order[k]], gap=0.0)


def pads(s, t, chords, ln=16):
    for b, name in enumerate(chords):
        for v, n in enumerate(CHORDS[name]):
            s.note(t + b * ln, ln, 3 + v, midi(n), gap=0.4)


# ---------------------------------------------------------------- melodies ------
THEME_A = [
    "D5/2 Eb5/2 F#5/4 G5/2 F#5/2 Eb5/4",
    "D5/4 C5/2 Bb4/2 A4/8",
    "Bb4/2 C5/2 D5/4 Eb5/2 D5/2 C5/4",
    "Bb4/4 A4/2 G4/2 A4/8",
    "D5/2 Eb5/2 F#5/4 A5/4 G5/2 F#5/2",
    "G5/4 F#5/2 Eb5/2 D5/8",
    "C5/2 Bb4/2 A4/2 Bb4/2 C5/4 Eb5/4",
    "D5/12 r/4",
]
CHORDS_A = ['D', 'D', 'Gm', 'D', 'D', 'Gm', 'Cm', 'D']

THEME_B = [
    "A5/2 A5/2 Bb5/2 A5/2 G5/4 F#5/4",
    "G5/2 G5/2 A5/2 G5/2 F#5/4 Eb5/4",
    "F#5/2 G5/2 F#5/2 Eb5/2 D5/4 C5/4",
    "D5/8 A4/8",
    "Bb4/2 C5/2 D5/2 Eb5/2 F#5/4 G5/4",
    "A5/4 G5/2 F#5/2 Eb5/4 D5/4",
    "Eb5/2 D5/2 C5/2 Bb4/2 A4/4 Bb4/2 C5/2",
    "D5/12 r/4",
]
CHORDS_B = ['D', 'Cm', 'D', 'D', 'Gm', 'D', 'Cm', 'D']

TITLE = [
    "D5/8 Eb5/4 F#5/4",
    "G5/6 F#5/2 Eb5/8",
    "D5/4 C5/4 Bb4/4 C5/4",
    "D5/16",
    "A5/8 G5/4 F#5/4",
    "G5/6 A5/2 Bb5/8",
    "A5/4 G5/4 F#5/4 Eb5/4",
    "D5/16",
]
CHORDS_T = ['D', 'Cm', 'Gm', 'D', 'D', 'Gm', 'Cm', 'D']


# ---------------------------------------------------------------- songs --------
def song_game():
    s = Song(138)
    s.patch(0, 0, P_NEY)
    s.patch(0, 1, P_LEAD2)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_OUD)
    # 2-bar intro: bass and rhythm only
    bass_groove(s, 0, ['D', 'D'])
    maqsum(s, 0, 2, fill=False, light=True)
    t = 32
    s.loop_tick = t
    # A: flute melody + oud plucking
    put_lines(s, t, THEME_A, 0)
    oud_arp(s, t, CHORDS_A)
    bass_groove(s, t, CHORDS_A)
    maqsum(s, t, 8)
    t += 8 * 16
    # B: high melody, doubling an octave below
    put_lines(s, t, THEME_B, 0)
    put_lines(s, t, THEME_B, 1, shift=-12)
    oud_arp(s, t, CHORDS_B)
    bass_groove(s, t, CHORDS_B)
    maqsum(s, t, 8)
    t += 8 * 16
    # A': melody doubled in octaves and the oud an octave higher too
    put_lines(s, t, THEME_A, 0, shift=12)
    put_lines(s, t, THEME_A, 1)
    oud_arp(s, t, CHORDS_A, up=12)
    bass_groove(s, t, CHORDS_A)
    maqsum(s, t, 8)
    t += 8 * 16
    # B': the oud plucks the melody and the flute rests -> they meet in the last bar
    put_lines(s, t, THEME_B, 3, shift=-12, gap=0.05)
    put_lines(s, t, THEME_B, 1)
    bass_groove(s, t, CHORDS_B)
    maqsum(s, t, 8)
    t += 8 * 16
    s.end_tick = t
    return s


def song_beat():
    s = Song(138)
    s.patch(0, 2, P_BASS)
    s.loop_tick = 0
    bass_groove(s, 0, CHORDS_A)
    maqsum(s, 0, 8)
    s.end_tick = 8 * 16
    return s


def song_title():
    s = Song(76)
    s.patch(0, 0, P_NEY)
    s.patch(0, 1, P_LEAD2)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PAD)
    t = 0
    s.loop_tick = 0
    for rep in range(2):
        put_lines(s, t, TITLE, 0)
        if rep:
            put_lines(s, t, TITLE, 1, shift=-12)
        pads(s, t, CHORDS_T)
        for b, name in enumerate(CHORDS_T):
            s.note(t + b * 16, 8, 2, midi(ROOT[name]), gap=0.3)
            s.note(t + b * 16 + 8, 8, 2, midi(ROOT[name]) + 12 if b % 2 else midi(ROOT[name]), gap=0.3)
            s.tom_pitch(t + b * 16, 38)
            s.drum(t + b * 16, BD | TOM | (CYM if b % 4 == 0 else 0))
            s.drum(t + b * 16 + 8, TOM)
            if rep:
                s.drum(t + b * 16 + 12, SD)
                s.drum(t + b * 16 + 14, SD)
        t += 8 * 16
    s.end_tick = t
    return s


def song_clear():
    s = Song(150)
    s.patch(0, 0, P_BRASS)
    s.patch(0, 1, P_BRASS)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_STAB)
    run = "D5/1 Eb5/1 F#5/1 G5/1 A5/1 Bb5/1 C6/1 D6/1 A5/2 F#5/2 D6/12"
    s.melody(0, run, 0, gap=0.05)
    s.melody(0, run, 1, shift=-12, gap=0.05)
    for v, n in enumerate(CHORDS['D']):
        s.note(12, 12, 3 + v, midi(n) + 12, gap=0.3)
    s.note(0, 8, 2, midi('D2'))
    s.note(8, 4, 2, midi('A2'))
    s.note(12, 12, 2, midi('D2'))
    for k in range(0, 8):
        s.drum(k, SD)
    s.drum(8, BD)
    s.drum(10, BD)
    s.drum(12, BD | CYM)
    s.end_tick = 24
    return s


def song_die():
    s = Song(96)
    s.patch(0, 0, P_NEY)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PAD)
    s.melody(0, "C5/2 Bb4/2 A4/2 G4/2 F#4/2 Eb4/2 D4/12", 0, gap=0.2)
    pads(s, 0, ['Gm'], ln=8)
    pads(s, 8, ['D'], ln=16)
    s.note(0, 8, 2, midi('G2'))
    s.note(8, 16, 2, midi('D2'))
    s.tom_pitch(0, 40)
    s.drum(0, TOM)
    s.drum(8, BD | TOM)
    s.end_tick = 24
    return s


def song_over():
    s = Song(60)
    s.patch(0, 0, P_NEY)
    s.patch(0, 2, P_BASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PAD)
    s.melody(0, "D5/4 C5/4 Bb4/4 A4/4 G4/6 A4/2 D4/12 r/4", 0, gap=0.25)
    pads(s, 0, ['Gm', 'Cm'], ln=8)
    pads(s, 16, ['D'], ln=20)
    for st, ln, r in ((0, 8, 'G2'), (8, 8, 'C2'), (16, 20, 'D2')):
        s.note(st, ln, 2, midi(r), gap=0.3)
    s.drum(0, BD | CYM)
    s.drum(16, BD | TOM)
    s.end_tick = 40
    return s


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    out = args[0] if args else os.path.join(here, '..')
    songs = [render(song_title(), 'KVTITLE.VGM'),
             render(song_game(),  'KVGAME.VGM'),
             render(song_beat(),  'KVBEAT.VGM'),
             render(song_clear(), 'KVCLEAR.VGM'),
             render(song_die(),   'KVDIE.VGM'),
             render(song_over(),  'KVOVER.VGM')]
    bundle(os.path.join(out, 'SOUND.DAT'), songs)
    if '--vgm' in sys.argv:
        for name, data in songs:
            with open(os.path.join(out, name), 'wb') as f:
                f.write(data)


if __name__ == '__main__':
    main()

