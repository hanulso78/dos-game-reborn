# Connected components (8-neighbour): picture (2-D value array) -> [(value, [points...], bbox)]
def components(a, vals=(0, 2, 3)):
    h, w = len(a), len(a[0])
    seen = [[False] * w for _ in range(h)]
    out = []
    for y in range(h):
        for x in range(w):
            v = a[y][x]
            if seen[y][x] or v not in vals:
                continue
            st = [(x, y)]
            seen[y][x] = True
            pts = []
            while st:
                px, py = st.pop()
                pts.append((px, py))
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        nx, ny = px + dx, py + dy
                        if 0 <= nx < w and 0 <= ny < h and not seen[ny][nx] and a[ny][nx] == v:
                            seen[ny][nx] = True
                            st.append((nx, ny))
            xs = [p[0] for p in pts]
            ys = [p[1] for p in pts]
            out.append((v, pts, (min(xs), min(ys), max(xs), max(ys))))
    return out


def blobs(a, vals):
    """treat the values in vals as one blob (e.g. red+black stipple = dirt mound)"""
    h, w = len(a), len(a[0])
    b = [[1 if a[y][x] in vals else 0 for x in range(w)] for y in range(h)]
    return [c for c in components(b, (1,))]
