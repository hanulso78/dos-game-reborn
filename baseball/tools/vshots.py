# Screenshots at given ticks with the host test builds, combined into one image: CGA (hosttest) and 256-color (hostvga) side by side
#   python tools/vshots.py sel|ball|both script result.png tick1 tick2 ... [-cga] [-vga]
#   env BBGAM=BALL.GAM to put in place beforehand
import sys, os, subprocess
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
game, script, out = sys.argv[1], sys.argv[2], sys.argv[3]
ticks = [int(a) for a in sys.argv[4:] if not a.startswith('-')]
flags = [a for a in sys.argv[4:] if a.startswith('-')]
which = ['cga', 'vga']
if '-cga' in flags:
    which = ['cga']
if '-vga' in flags:
    which = ['vga']
os.makedirs(os.path.join(ROOT, '_shots'), exist_ok=True)
rows = []
for kind in which:
    exe = 'hosttest.exe' if kind == 'cga' else 'hostvga.exe'
    args = [os.path.join(ROOT, exe), game, script, str(max(ticks) + 1), '-']
    names = []
    for t in ticks:
        n = '_shots/%s_%05d.bmp' % (kind, t)
        names.append(n)
        args.append('%d:%s' % (t, n))
    r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    print(kind, r.stdout.strip()[-300:])
    imgs = []
    for n in names:
        fn = os.path.join(ROOT, n)
        im = Image.open(fn).convert('RGB') if os.path.exists(fn) else Image.new('RGB', (320, 200), (80, 0, 0))
        if os.environ.get('BBHIT') and os.path.exists(fn + '.hit'):
            hit = open(fn + '.hit', 'rb').read()
            px = im.load()
            miss = 0
            for i, b in enumerate(hit):
                if not b:
                    miss += 1
                    x, y = i % 320, i // 320
                    r, g, bl = px[x, y]
                    px[x, y] = (255, g // 3, 255)
            print(n, 'miss', miss)
        imgs.append(im)
    rows.append(imgs)
cols = len(ticks) if len(ticks) <= 4 else 4
nr = (len(ticks) + cols - 1) // cols
W = Image.new('RGB', (cols * 322, nr * len(rows) * 202), (40, 40, 40))
for ri, imgs in enumerate(rows):
    for i, im in enumerate(imgs):
        W.paste(im, ((i % cols) * 322, ((i // cols) * len(rows) + ri) * 202))
scale = 2 if cols * 322 * 2 <= 2600 else 1
W = W.resize((W.width * scale, W.height * scale), Image.NEAREST)
W.save(os.path.join(ROOT, out))
