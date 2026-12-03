# 배경 RLE 풀기 (114e:4812 / 47b1 와 같은 규칙): 바이트 윗 두 비트 11 = (아래 6비트) 번 되풀이할 다음 바이트
#   줄 너비 wb 바이트, 줄 수 h.  풀린 바이트열과 다음 그림 시작 오프셋을 돌려준다.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def decode(data, si, wb, h):
    out = bytearray()
    for row in range(h):
        cx = wb
        while cx > 0:
            b = data[si]; si += 1
            if b & 0xC0 == 0xC0:
                n = b & 0x3F
                v = data[si]; si += 1
                while True:
                    out.append(v); cx -= 1; n = (n - 1) & 0xFF
                    if n == 0:
                        break
                cx += 1
            else:
                out.append(b)
            cx -= 1
    return out, si


if __name__ == '__main__':
    import image
    base = 0x0C72 * 16
    data = image.IMG[base:base + 0x10000]
    si = 0
    while si < 0xB910:
        try:
            o, n = decode(data, si, 0x34, 152)
        except IndexError:
            break
        print('big %04x -> %04x (%d bytes)' % (si, n, n - si))
        si = n
