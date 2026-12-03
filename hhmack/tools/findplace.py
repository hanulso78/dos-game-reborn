# Find gap filling: events where the same floor piece is XOR-placed again where a cut-away (cutdel) piece was
import sys
for fn in sys.argv[1:]:
    gone = {}
    for ln in open(fn):
        a = ln.split()
        poll, op = int(a[0]), a[1]
        if op == 'cls':
            gone.clear(); continue
        k = (a[2], a[3], a[4])
        if op == 'cutdel' and a[2] in ('7e45', '7e87', '7ec9', '7f0b'):
            gone[k] = poll
        elif op == 'xor' and k in gone and poll - gone[k] > 50:
            print(fn, 'place', k, 'poll', poll, '(cut at', gone[k], ')')
            del gone[k]
