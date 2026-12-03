# -*- coding: utf-8 -*-
"""DIGVGA.EXE 배경음악 - 원판 PC 스피커 곡 셋을 애드립(OPL2) VGM 으로 편곡해 SOUND.DAT 하나로 묶는다.

   쓰는 법 :  python tools/mkmusic.py [만들 폴더] [--vgm]   (기본: digger 폴더)
              --vgm 을 주면 묶기 전의 VGM 파일도 따로 남긴다 (들어 보기용)

   SOUND.DAT 구조 (allycat, korea, kv 판과 같은 틀, 표시만 다르다)
       0..7    "DGSND10" + 0
       8..9    곡 수
       10..    곡마다 20바이트  이름 12 / 시작 위치 4 / 길이 4
       그 뒤   VGM 자료

   곡 (원판 music(n) 의 n 순서, musvgm.c 와 같다)
       DGBONUS  0  보너스   원판 가락 (롯시니 "윌리엄 텔" 서곡 끝부분) - 금관, 말발굽 북
       DGGAME   1  게임     원판 가락 (Hot Butter "Popcorn") - 신시사이저 가락과 메아리, 옥타브 베이스
       DGDEATH  2  죽음     원판 가락 (쇼팽 장송 행진곡) - 오르간, 낮은 북
   가락과 박자는 원판 자료(DS:45E4, 4866, 4AAC)에서 그대로 읽는다: 원판은 72.8 Hz 로
   한 걸음씩 가며 음 길이 x 3 / 6 / 10 걸음 동안 울린다.
"""
import os, struct, sys, math
SR = 44100
TICK = SR * 65536 / 1193182.0           # BIOS 시계 한 틱 (약 55ms) 의 샘플 수

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
_G = bytes(0x100) + open(os.path.join(ROOT, 'tools', 'blob0.bin'), 'rb').read()
DSEG = _G[0x8E70:]
STEP = 1193182.0 * 4 / 65536            # 원판 soundint 빠르기 (Hz)


def dw(o):
    return struct.unpack_from('<H', DSEG, o)[0]


def div_to_midi(div):
    return None if div in (0, 0x7D00) else int(round(69 + 12 * math.log2(1193182.0 / div / 440.0)))


# ---------------------------------------------------------------- 음색 ------
# (모듈레이터 20 40 60 80 E0), (캐리어 20 40 60 80 E0), C0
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
# 리듬부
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
    """'E5/4 B4/2 r/2 ...' -> [(시작, 길이, midi 또는 None)]"""
    out, t = [], 0
    for tok in text.split():
        name, ln = tok.split('/')
        ln = int(ln)
        out.append((t, ln, None if name == 'r' else midi(name)))
        t += ln
    return out, t


# ---------------------------------------------------------------- 악보 틀 ---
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
                v.w(0xB0 + e[3], last_b0.get(e[3], 0))     # 음높이는 두고 키만 뗀다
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
    struct.pack_into('<I', hdr, 0x50, 3579545)                 # YM3812 클럭
    print('%-12s %6d bytes  %5.1fs%s' % (name, DATA + len(v.d),
          v.samples / SR, '  (loop)' if loop_offset is not None else ''))
    return name, bytes(hdr) + bytes(v.d)


def bundle(path, songs):
    head = bytearray(b'DGSND10\0')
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




# ---------------------------------------------------------------- 디거 곡 ----
P_SYNTH  = ((0x21, 0x15, 0xF3, 0x14, 0x00), (0x21, 0x00, 0xF3, 0x26, 0x00), 0x0C)   # 모그 같은 가락
P_ECHO   = ((0x21, 0x15, 0xF3, 0x14, 0x00), (0x21, 0x10, 0xF3, 0x26, 0x00), 0x0C)   # 메아리 (작게)
P_SQBASS = ((0x21, 0x14, 0xF4, 0x17, 0x00), (0x21, 0x02, 0xF6, 0x28, 0x00), 0x0A)
P_STAB   = ((0x01, 0x1C, 0xF5, 0x46, 0x00), (0x01, 0x08, 0xF6, 0x47, 0x00), 0x06)
P_HORN   = ((0x21, 0x18, 0x85, 0x16, 0x00), (0x21, 0x04, 0x75, 0x17, 0x00), 0x0E)
P_ORGAN  = ((0x32, 0x16, 0xF0, 0x05, 0x00), (0x31, 0x04, 0xF0, 0x05, 0x00), 0x01)
P_ORGLOW = ((0x31, 0x1A, 0xF0, 0x05, 0x00), (0x31, 0x08, 0xF0, 0x05, 0x00), 0x01)

PC = {'C': 0, 'C#': 1, 'Db': 1, 'D': 2, 'D#': 3, 'Eb': 3, 'E': 4, 'F': 5, 'F#': 6, 'Gb': 6,
      'G': 7, 'G#': 8, 'Ab': 8, 'A': 9, 'A#': 10, 'Bb': 10, 'B': 11}


def chord_pcs(name):
    """화음 이름 (Dm, F, A7, Cm) -> (근음, 음 이름 번호들)"""
    root = name[:2] if len(name) > 1 and name[1] in '#b' else name[:1]
    q = name[len(root):]
    r = PC[root]
    iv = {'m': (0, 3, 7), '7': (0, 4, 7, 10), 'm7': (0, 3, 7, 10)}.get(q, (0, 4, 7))
    return r, [(r + i) % 12 for i in iv]


def voicing(name, lo=55):
    """lo (G3) 위로 가장 가까운 자리바꿈 세 음 (칠화음은 5도를 뺀다)"""
    r, pcs = chord_pcs(name)
    use = pcs if len(pcs) == 3 else [pcs[0], pcs[1], pcs[3]]
    return sorted(lo + (pc - lo) % 12 for pc in use)


def tune(base):
    """원판 곡 자료 -> [(음, 길이)], 끝 표시 7D64 까지"""
    out, i = [], 0
    while True:
        d, l = struct.unpack_from('<HH', DSEG, base + 4 * i)
        if d == 0x7D64:
            return out
        out.append((div_to_midi(d), l))
        i += 1


def place(notes, mul):
    """[(음, 길이)] -> [(시작 걸음, 길이 걸음, 음)], 전체 걸음"""
    t, out = 0, []
    for m, l in notes:
        out.append((t, l * mul, m))
        t += l * mul
    return out, t


def pick_chords(ev, bar, total, cands, split=False):
    """마디(또는 반 마디)마다 가락 음을 가장 많이 품는 화음 (센박에 무게)"""
    seg = bar // 2 if split else bar
    out = []
    for s in range(0, total, seg):
        best, bs = None, -1e9
        for k, c in enumerate(cands):
            _, pcs = chord_pcs(c)
            sc = -k * 0.01
            for t, l, m in ev:
                if m is None or t + l <= s or t >= s + seg:
                    continue
                w = min(t + l, s + seg) - max(t, s)
                if (t - s) % (bar // 4) == 0:
                    w *= 1.5
                if t == s:
                    w *= 1.5
                sc += w if m % 12 in pcs else -0.6 * w
            if sc > bs:
                best, bs = c, sc
        out.append((s, seg, best))
    return out


def song_game():
    """Popcorn: 신시 가락 + 반 박 늦은 메아리, 옥타브로 뛰는 베이스, 뒷박 화음, 북"""
    mul = 6
    ev, total = place(tune(0x4866), mul)
    bar = 16 * mul                              # 8 분음표 여덟 = 한 마디
    e8 = 2 * mul
    s = Song(tick_samples=SR / STEP)
    s.patch(0, 0, P_SYNTH)
    s.patch(0, 1, P_ECHO)
    s.patch(0, 2, P_SQBASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_STAB)
    s.loop_tick = 0
    for t, l, m in ev:
        s.note(t, l, 0, m, gap=2)
        s.note(t + 3 * mul // 2, l, 1, m, gap=2)
    chords = pick_chords(ev, bar, total, ['Dm', 'F', 'C', 'Bb', 'Gm', 'Am', 'A', 'G'])
    for st, ln, c in chords:
        r, _ = chord_pcs(c)
        low = 36 + (r - 36) % 12                          # C2..B2
        for k in range(ln // e8):
            s.note(st + k * e8, e8, 2, low + (12 if k % 2 else 0), gap=3)
        for k in range(ln // (2 * e8)):                   # 뒷박
            for v, n in enumerate(voicing(c)):
                s.note(st + k * 2 * e8 + e8, e8 // 2, 3 + v, n, gap=1)
    q = 4 * mul
    for b in range(0, total, bar):
        for k in range(4):
            s.drum(b + k * q, BD if k % 2 == 0 else SD)
        for k in range(8):
            s.drum(b + k * e8, HH)
        if (b // bar) % 4 == 3:                           # 네 마디마다 작은 채움
            for k, m in zip((5, 6, 7), (50, 45, 41)):
                s.tom_pitch(b + k * e8, m)
                s.drum(b + k * e8, TOM)
    s.end_tick = total
    return s, chords


def song_bonus():
    """윌리엄 텔: 금관 가락 + 한 옥타브 아래 겹침, 말발굽 베이스와 북, 현악 화음"""
    mul = 3
    ev, total = place(tune(0x45E4), mul)
    bar = 16 * mul
    u = mul
    s = Song(tick_samples=SR / STEP)
    s.patch(0, 0, P_BRASS)
    s.patch(0, 1, P_HORN)
    s.patch(0, 2, P_SQBASS)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_STRINGS)
    s.loop_tick = 0
    for t, l, m in ev:
        s.note(t, l, 0, m, gap=2)
        s.note(t, l, 1, m - 12, gap=2)
    chords = pick_chords(ev, bar, total, ['F', 'C', 'C7', 'Bb', 'Dm', 'A', 'D', 'Gm', 'G'], split=True)
    for st, ln, c in chords:
        r, _ = chord_pcs(c)
        low = 36 + (r - 36) % 12
        for k in range(0, ln, 8 * u):                     # 다-다-당: 근음 근음 5도
            s.note(st + k, 2 * u, 2, low, gap=1)
            s.note(st + k + 2 * u, 2 * u, 2, low, gap=1)
            s.note(st + k + 4 * u, 4 * u, 2, low + 7, gap=2)
        for v, n in enumerate(voicing(c, 60)):
            s.note(st, ln, 3 + v, n, gap=2)
    for b in range(0, total, 8 * u):
        s.drum(b, BD)
        s.drum(b + 2 * u, SD)
        s.drum(b + 4 * u, SD | HH)
        s.drum(b + 6 * u, HH)
    s.end_tick = total
    return s, chords


def song_death():
    """장송 행진곡: 오르간과 낮은 오르간, 느린 북.  한 번만 (원판도 곡 뒤는 쉼)"""
    mul = 10
    ev, total = place(tune(0x4AAC), mul)
    ev = [e for e in ev if e[2] is not None]
    first = ev[0][0]
    end = max(t + l for t, l, m in ev)
    s = Song(tick_samples=SR / STEP)
    s.patch(0, 0, P_ORGAN)
    s.patch(0, 1, P_ORGLOW)
    s.patch(0, 2, P_ORGLOW)
    for ch in (3, 4, 5):
        s.patch(0, ch, P_PAD)
    for t, l, m in ev:
        s.note(t, l, 0, m, gap=3)
        s.note(t, l, 1, m - 12, gap=3)
    # 화음: C 단조, 가락이 D 로 갈 때 G, B 에서 G, 다시 C 에서 C 단조
    marks = [(first, 'Cm')]
    for t, l, m in ev:
        want = 'G' if m % 12 in (2, 11) else ('Cm' if m % 12 in (0, 3) else marks[-1][1])
        if want != marks[-1][1]:
            marks.append((t, want))
    marks.append((end, None))
    for (t0, c), (t1, _) in zip(marks, marks[1:]):
        if t1 > t0:
            r, _ = chord_pcs(c)
            s.note(t0, t1 - t0, 2, 36 + (r - 36) % 12, gap=2)
            for v, n in enumerate(voicing(c, 55)):
                s.note(t0, t1 - t0, 3 + v, n, gap=2)
    for t in range(first, end, 4 * mul):                  # 낮은 북
        s.tom_pitch(t, 36)
        s.drum(t, TOM | (BD if (t - first) % (8 * mul) == 0 else 0))
    s.end_tick = end + 2 * mul
    return s, marks[:-1]


SONGS = [('DGBONUS.VGM', song_bonus), ('DGGAME.VGM', song_game), ('DGDEATH.VGM', song_death)]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    out = args[0] if args else ROOT
    songs = []
    for name, f in SONGS:
        s, chords = f()
        if '--chords' in sys.argv:
            print(name, ' '.join(c for _, _, c in chords) if len(chords[0]) == 3 else chords)
        songs.append(render(s, name))
    bundle(os.path.join(out, 'SOUND.DAT'), songs)
    if '--vgm' in sys.argv:
        for name, data in songs:
            with open(os.path.join(out, name), 'wb') as f:
                f.write(data)


if __name__ == '__main__':
    main()
