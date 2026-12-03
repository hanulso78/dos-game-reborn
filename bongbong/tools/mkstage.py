# -*- coding: utf-8 -*-
"""Builds stages 11-20 of B_ST.DAT.  Follows the rules of original stages 1-10, but
   accounts for "two ducks per floor" so that a person can actually clear them.

  row 1     ladder cells (no floor above, so all '.')
  rows 2,5,8,11   walking rows (items/ladders)
  rows 3,6,9      platform rows ( 2 left end / 3 right end / 4 middle / 5 single / 6 ladder )
  rows 4,7,10     ladder cells
  row 12         the code always fills it with floor (3)

[Movement confirmed in the game]
  - walk      : one cell.  But it first turns to face a side it isn't facing.
  - jump      : skips two cells (jumps over the middle cell).  Cannot clear three or more.
                => only platform gaps of width 1 can be crossed.  Width 2 and up cannot.
  - ladder    : up/down.  Ducks cannot reach mid-ladder cells (rows 4,7,10).
  - duck      : walks back and forth over cells 1-19 of its floor, ignoring gaps/spikes/items.
                Overlapping on the same cell kills.  Cannot be jumped over either (both cells
                passed are checked).  => the only way to avoid a duck is "leaving the floor by ladder".
                Ducks cannot reach cell 20 of the bottom floor, so it is itself a refuge.

[Rules therefore enforced]
  1. On a row with ducks, from any cell a refuge (ladder/cell 20) must be reachable
     within 3 moves.
  2. Platforms on duck rows only get width-1 gaps so the row is not cut into pieces.
  3. After placing spikes, condition 1 is rechecked; if they block an escape route they are removed.
  4. Duck speed is lower than in the original (two at a time, so the game scales it by 2/3 again).
"""
import random

WALK = [11, 8, 5, 2]          # bottom floor -> top floor
PLAT = {11: 12, 8: 9, 5: 6, 2: 3}
LGROUP = (11, 8, 5)           # ladder groups : from lower row w to upper row w-3

ESCAPE_MAX = 2                # moves allowed to a refuge (walk 1, jump 2)


def new_grid():
    return [['.'] * 21 for _ in range(13)]     # [row][col], 1..20 used


def make_platform(rng, safe):
    """solid mask for cols 1..19 with gaps punched in.
       If safe=True (a row ducks walk on), only width-1 gaps are punched so the row is not cut apart."""
    solid = [False] * 21
    for c in range(1, 20):
        solid[c] = True
    used = []

    def far(c, w):
        return all(abs(c - u) > 2 and abs(c + w - 1 - u) > 2 for u in used)

    if not safe:
        for _ in range(rng.randint(1, 2)):        # wide gap that can't be crossed
            for _try in range(40):
                w = rng.choice([2, 2, 3])
                c = rng.randint(3, 17 - w)
                if far(c, w):
                    used += [c, c + w - 1]
                    for k in range(c, c + w):
                        solid[k] = False
                    break

    for _ in range(rng.randint(3, 5)):            # one-cell gap crossed by jumping
        for _try in range(40):
            c = rng.randint(2, 18)
            if solid[c] and solid[c-1] and solid[c+1] and far(c, 1):
                used.append(c)
                solid[c] = False
                break
    return solid


def lay_tiles(g, row, solid):
    c = 1
    while c <= 19:
        if not solid[c]:
            c += 1; continue
        e = c
        while e + 1 <= 19 and solid[e + 1]:
            e += 1
        if e == c:
            g[row][c] = '5'
        else:
            for k in range(c, e + 1):
                g[row][k] = '4'
            if c != 1:  g[row][c] = '2'
            if e != 19: g[row][e] = '3'
        c = e + 1


def can_stand(g, solid, w, c):
    if c < 1 or c > 20: return False
    if c == 20 and w != 11: return False
    if not solid[PLAT[w]][c]: return False
    return g[w][c] != '7'


def reachable(g, solid):
    """set of (col,row) the player can reach from (20,11)"""
    start = (20, 11)
    seen = set([start]); stack = [start]
    while stack:
        c, w = stack.pop()
        nxt = []
        if c > 1 and can_stand(g, solid, w, c - 1): nxt.append((c - 1, w))
        if ((c < 20 and w == 11) or c < 19) and can_stand(g, solid, w, c + 1):
            nxt.append((c + 1, w))
        if c > 2 and can_stand(g, solid, w, c - 2): nxt.append((c - 2, w))      # jump left
        if c <= 17 and can_stand(g, solid, w, c + 2): nxt.append((c + 2, w))    # jump right
        if g[w][c] == '6' and w - 3 >= 2 and can_stand(g, solid, w - 3, c):
            nxt.append((c, w - 3))
        if w + 3 <= 11 and g[w+1][c] == '6' and can_stand(g, solid, w + 3, c):
            nxt.append((c, w + 3))
        for p in nxt:
            if p not in seen:
                seen.add(p); stack.append(p)
    return seen


def refuges(g, w):
    """cells on row w from which one can escape the ducks"""
    r = set()
    for c in range(1, 21):
        if g[w][c] == '6':                       # ladder going up
            r.add(c)
        if w + 1 <= 11 and g[w+1][c] == '6':     # ladder going down
            r.add(c)
    if w == 11:
        r.add(20)                                # ducks only come as far as cell 19
    return r


def escape_cost(g, solid, w, c, ref):
    """how many moves from cell c to a refuge (walk 1, jump 2).  A large number if unreachable."""
    if c in ref: return 0
    best = 99
    dist = {c: 0}
    front = [c]
    while front:
        nf = []
        for p in front:
            d = dist[p]
            if d >= ESCAPE_MAX: continue
            for step, cost in ((-1, 1), (1, 1), (-2, 2), (2, 2)):
                q = p + step
                nd = d + cost
                if nd > ESCAPE_MAX: continue
                if not can_stand(g, solid, w, q): continue
                if q > 19 and w != 11: continue
                if nd < dist.get(q, 99):
                    dist[q] = nd
                    if q in ref: best = min(best, nd)
                    else: nf.append(q)
        front = nf
    return best


def row_safe(g, solid, w, reach):
    """is duck row w survivable for a person"""
    ref = refuges(g, w)
    if not ref: return False
    for c in range(1, 21):
        if (c, w) not in reach: continue
        if not can_stand(g, solid, w, c): continue
        if escape_cost(g, solid, w, c, ref) > ESCAPE_MAX:
            return False
    return True


def uncovered(g, solid, w, reach):
    ref = refuges(g, w)
    bad = []
    for c in range(1, 21):
        if (c, w) not in reach: continue
        if not can_stand(g, solid, w, c): continue
        if not ref or escape_cost(g, solid, w, c, ref) > ESCAPE_MAX:
            bad.append(c)
    return bad


def put_ladder(g, w, c):
    g[w][c] = '6'; g[w-1][c] = '6'; g[w-2][c] = '6'


def build(rng, enemy_rows):
    g = new_grid()
    solid = {}
    for w in (8, 5, 2):
        pr = PLAT[w]
        solid[pr] = make_platform(rng, w in enemy_rows)
        lay_tiles(g, pr, solid[pr])
    solid[12] = [True] * 21
    for c in range(1, 21):
        g[12][c] = '3'

    # ---- place ladders ------------------------------------------------------
    # group w provides refuges on row w (going up) and row w-3 (coming down).
    cand = {}
    for w in LGROUP:
        hi = 16 if w == 11 else 20    # bottom floor ladders kept away from the start position
        cand[w] = [c for c in range(2, hi)
                   if solid[PLAT[w]][c] and solid[w-2][c]]
        if len(cand[w]) < 2:
            return None

    chosen = {w: [] for w in LGROUP}

    def place(w, c):
        if c not in cand[w]: return False
        if any(abs(c - p) < 3 for p in chosen[w]): return False
        if len(chosen[w]) >= 6: return False
        chosen[w].append(c); put_ladder(g, w, c)
        return True

    for w in LGROUP:                            # 2-3 by default
        pool = cand[w][:]; rng.shuffle(pool)
        want = rng.randint(2, 3)
        for c in pool:
            if len(chosen[w]) >= want: break
            place(w, c)
        if not chosen[w]: return None

    # keep adding ladders until the empty corners of duck rows are covered
    for _round in range(16):
        reach = reachable(g, solid)
        need = {}
        for w in enemy_rows:
            bad = uncovered(g, solid, w, reach)
            if bad: need[w] = bad
        if not need: break
        best = None
        for w, bad in need.items():
            for grp in (w, w + 3):              # the two groups that give row w refuges
                if grp not in LGROUP: continue
                for c in cand[grp]:
                    if any(abs(c - p) < 3 for p in chosen[grp]): continue
                    if len(chosen[grp]) >= 6: continue
                    gain = sum(1 for b in bad if abs(b - c) <= ESCAPE_MAX)
                    if gain and (best is None or gain > best[0]):
                        best = (gain, grp, c)
        if best is None: return None
        place(best[1], best[2])
    else:
        return None

    reach = reachable(g, solid)
    for w in enemy_rows:
        if not row_safe(g, solid, w, reach):
            return None
    return g, solid, chosen


ITEM = '#abc'


def place_items(g, solid, rng, n_food, nospike, enemy_rows):
    cells = []
    for w in WALK:
        for c in range(1, 21):
            if w == 11 and c == 20: continue          # player start position
            if g[w][c] != '.': continue
            if not solid[PLAT[w]][c]: continue
            cells.append((c, w))
    rng.shuffle(cells)
    reach = reachable(g, solid)
    good = [p for p in cells if p in reach]
    if len(good) < n_food + 10:
        return False
    for i in range(n_food):
        c, w = good[i]; g[w][c] = '#'
    rest = good[n_food:]
    for i in range(rng.randint(2, 3)):                # bonus pots
        c, w = rest.pop(); g[w][c] = rng.choice('ab')
    for _ in range(rng.randint(1, 2)):                # moving platform spawn tiles
        for i in range(len(rest)):                    # not placed on duck rows
            c, w = rest.pop()
            if w in enemy_rows: continue
            g[w][c] = 'c'; break

    for i in range(rng.randint(4, 7)):                # instant-death pillars
        for _ in range(len(rest)):
            c, w = rest.pop()
            if not spike_ok(g, solid, c, w, nospike, enemy_rows): continue
            g[w][c] = '7'
            if w in enemy_rows and not row_safe(g, solid, w, reachable(g, solid)):
                g[w][c] = '.'                         # removed if it blocks an escape route
                continue
            break
    return True


def spike_ok(g, solid, c, w, nospike, enemy_rows):
    # not placed right next to the start position (right end of the bottom floor)
    if w == 11 and c >= 17: return False
    # not placed on the cell you stand on after climbing a ladder (unavoidable death)
    if (c, w) in nospike: return False
    # not placed if the adjacent cell already has spikes - two in a row
    # cannot be cleared even by a jump (two-cell skip)
    if c > 1 and g[w][c-1] == '7': return False
    if c < 20 and g[w][c+1] == '7': return False
    # keep the cells right next to a refuge clear - the entrance to escape into must not be blocked
    if w in enemy_rows:
        ref = refuges(g, w)
        if any(abs(c - r) <= 1 for r in ref): return False
    return True


def break_runs(g, solid, rng, nospike, enemy_rows):
    """If three or more items are lined up in a row, break them by turning the middle one into a death pillar.
       (a jump skips two cells, so a single pillar can be jumped over)"""
    for w in WALK:
        c = 1
        while c <= 20:
            if g[w][c] not in ITEM:
                c += 1; continue
            e = c
            while e + 1 <= 20 and g[w][e+1] in ITEM:
                e += 1
            L = e - c + 1
            if L >= 3:
                spots = [c + L // 2] if L < 6 else [c + L // 3, c + 2 * L // 3]
                for p in spots:
                    # try the middle first, otherwise anywhere in the run (only runs of three need breaking)
                    order = [p, p - 1, p + 1] + list(range(c, e + 1))
                    for q in order:
                        if not (c <= q <= e): continue
                        if g[w][q] not in ITEM: continue
                        if not spike_ok(g, solid, q, w, nospike, enemy_rows): continue
                        keep = g[w][q]
                        g[w][q] = '7'
                        if w in enemy_rows and not row_safe(g, solid, w,
                                                           reachable(g, solid)):
                            g[w][q] = keep       # restored if it blocks an escape route
                            continue
                        break
            c = e + 1


def tour_cost(g, solid, foods):
    """moves needed starting from (20,11) to pick up food nearest-first - for estimating time"""
    nodes = [(20, 11)] + list(foods)
    def bfs(src):
        d = {src: 0}; st = [src]
        while st:
            c, w = st.pop(); dd = d[(c, w)]
            nx = []
            if c > 1 and can_stand(g, solid, w, c-1): nx.append(((c-1, w), 1))
            if ((c < 20 and w == 11) or c < 19) and can_stand(g, solid, w, c+1):
                nx.append(((c+1, w), 1))
            if c > 2 and can_stand(g, solid, w, c-2): nx.append(((c-2, w), 2))
            if c <= 17 and can_stand(g, solid, w, c+2): nx.append(((c+2, w), 2))
            if g[w][c] == '6' and w-3 >= 2 and can_stand(g, solid, w-3, c):
                nx.append(((c, w-3), 3))
            if w+3 <= 11 and g[w+1][c] == '6' and can_stand(g, solid, w+3, c):
                nx.append(((c, w+3), 3))
            for p, k in nx:
                if dd + k < d.get(p, 9999):
                    d[p] = dd + k; st.append(p)
        return d
    dmap = {n: bfs(n) for n in nodes}
    cur = (20, 11); left = set(foods); total = 0
    while left:
        nxt = min(left, key=lambda p: dmap[cur].get(p, 9999))
        total += dmap[cur].get(nxt, 9999)
        cur = nxt; left.discard(nxt)
    return total


def make_stage(seed, n_food, enemy_rows):
    rng = random.Random(seed)
    for attempt in range(6000):
        r = build(rng, enemy_rows)
        if not r: continue
        g, solid, lad = r
        nospike = set()
        for w, cols in lad.items():
            for c in cols:
                nospike.add((c, w - 3))       # cell you stand on after climbing the ladder
                nospike.add((c, w))           # cell below the ladder (where you stand after coming down)
        if not place_items(g, solid, rng, n_food, nospike, enemy_rows): continue
        break_runs(g, solid, rng, nospike, enemy_rows)
        # recheck that all food is reachable (a death pillar may have blocked the way)
        reach = reachable(g, solid)
        foods = [(c, w) for w in WALK for c in range(1, 21) if g[w][c] == '#']
        if len(foods) < n_food - 3: continue
        if not all(p in reach for p in foods): continue
        if len(reach) < 45: continue        # discard stages that are too cramped
        if any(not row_safe(g, solid, w, reach) for w in enemy_rows): continue
        # can it all be collected within 100 s (about 0.15 s per move, half extra to dodge ducks)
        if tour_cost(g, solid, foods) > 260: continue
        return g
    return None


# duck speeds.  Row order is 11, 8, 5, 2.  0 means no duck on that row.
# From stage 11 two appear per row and the game slows them again by 2/3, so
# actual speeds are 4->2, 5->3, 6->4, 7->4 cells/s (a person is about 7 cells/s).
SPEED = {
    11: (4, 0, 4, 0), 12: (4, 0, 5, 0), 13: (5, 0, 4, 4), 14: (5, 0, 5, 0),
    15: (5, 4, 0, 5), 16: (5, 0, 5, 4), 17: (6, 0, 5, 0), 18: (6, 5, 0, 5),
    19: (6, 0, 6, 5), 20: (7, 5, 0, 6),
}
FOOD = {11: 13, 12: 14, 13: 14, 14: 15, 15: 14, 16: 15, 17: 15, 18: 16, 19: 15, 20: 16}

if __name__ == '__main__':
    out = []
    for st in range(11, 21):
        sp = SPEED[st]
        erows = [WALK[i] for i in range(4) if sp[i]]
        g = None
        for s in range(40):
            g = make_stage(7000 + st * 97 + s, FOOD[st], erows)
            if g: break
        if g is None:
            raise SystemExit("스테이지 %d 만들기 실패" % st)
        out.append('{ stage %d }' % st)
        for r in range(1, 12):
            out.append(''.join(g[r][1:21]))
        n = sum(''.join(g[r][1:21]).count('#') for r in range(1, 12))
        out.append('%d %d %d %d %d' % (sp + (n,)))
        print('stage %2d  오리줄 %s  먹이 %d' % (st, erows, n))
    open('/tmp/gen/new_stages.txt', 'w').write('\r\n'.join(out) + '\r\n')
    print('총 %d 줄' % len(out))
