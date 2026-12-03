# 대조 시험용 키 기록(-v 파일) 만들기
#   python tools/mkhist.py 씨앗 프레임수 출력.his [종류]
# 종류  fly   : 이륙해서 오르내리며 쏘고 폭탄을 떨군다 (기본)
#       wild  : 아무 키나 마구
#       home  : 날다가 H 로 기지에 돌아간다
# 기록 = 난수 씨앗(워드), 빈 워드, {gamecount, 키 비트} 쌍 (키가 바뀔 때만)
import random, struct, sys

K_ACCEL, K_DEACC, K_FLAPU, K_FLAPD, K_FLIP, K_SHOT = 1, 2, 4, 8, 0x10, 0x20
K_BOMB, K_HOME, K_SOUND = 0x100, 0x200, 0x400


def gen(seed, n, kind):
    r = random.Random(seed)
    keys = [0] * n
    f = 1
    if kind != 'wild':
        for k in range(4):                     # 이륙: 가속 네 번
            keys[f + 2 * k] = K_ACCEL
        f += 12
    while f < n:
        if kind == 'wild':
            k = 0
            for bit in (K_ACCEL, K_DEACC, K_FLAPU, K_FLAPD, K_FLIP, K_SHOT, K_BOMB, K_HOME):
                if r.random() < 0.12:
                    k |= bit
            if r.random() < 0.01:
                k |= K_SOUND
        else:
            k = 0
            p = r.random()
            if p < 0.25:
                k = K_FLAPU
            elif p < 0.45:
                k = K_FLAPD
            elif p < 0.5:
                k = K_FLIP
            elif p < 0.55:
                k = K_ACCEL
            elif p < 0.58:
                k = K_DEACC
            if r.random() < 0.35:
                k |= K_SHOT
            if r.random() < 0.12:
                k |= K_BOMB
            if kind == 'home' and r.random() < 0.03:
                k = K_HOME
        hold = r.randint(1, 6)
        for i in range(f, min(n, f + hold)):
            keys[i] = k
        f += hold + r.randint(0, 4)
    data = struct.pack('<HH', r.randint(1, 0xFFFF), 0x6000)
    last = 0
    for g in range(n):
        if keys[g] != last:
            data += struct.pack('<HH', g, keys[g])
            last = keys[g]
    return data


if __name__ == '__main__':
    seed, n, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    kind = sys.argv[4] if len(sys.argv) > 4 else 'fly'
    open(out, 'wb').write(gen(seed, n, kind))
