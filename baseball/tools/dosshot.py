
#   python tools/dosshot.py script.txt result.png [exe] [args]
#   script lines: "tick +key [press]" / "tick hexscan" / "tick shot name" / "tick quit"
#   env: CYCLES (default max), BBDIR (other folder, e.g. release), KEEP=1 (keep BMP), REAL=1 (real-time sync on)
import os, sys, subprocess, glob, tempfile
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get('BBDIR') or os.path.abspath(os.path.join(HERE, '..'))
DOSBOX = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..', 'dosbox', 'dosbox.exe'))

script, out = sys.argv[1], sys.argv[2]
exe = sys.argv[3] if len(sys.argv) > 3 else 'baseball.exe'
arg = sys.argv[4] if len(sys.argv) > 4 else ''
open(os.path.join(ROOT, 'BBTEST.TXT'), 'w').write(open(script, encoding='utf-8').read().encode('ascii', 'ignore').decode())
for f in glob.glob(os.path.join(ROOT, '*.BMP')) + glob.glob(os.path.join(ROOT, 'BBLOG.TXT')):
    os.remove(f)
conf = os.path.join(tempfile.gettempdir(), 'bbrun.conf')
open(conf, 'w').write('''[dosbox]
machine=svga_s3
memsize=32
[speaker]
pcspeaker=false
tandy=off
[sblaster]
sbtype=%s
[gus]
gus=false
[mixer]
nosound=true
[cpu]
core=auto
cycles=%s
[autoexec]
mount C "%s"
C:
set BBTEST=BBTEST.TXT
%s
%s %s > BBOUT.TXT
exit
''' % ('sb16' if os.environ.get('ADLIB') else 'none', os.environ.get('CYCLES', 'max'), ROOT,
       'set BBSNDTEST=1' if os.environ.get('ADLIB') else '', exe, arg))
subprocess.run([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX), timeout=900)
names = [ln.split()[2] for ln in open(script, encoding='utf-8') if len(ln.split()) >= 3 and ln.split()[1] == 'shot']
imgs = []
for n in names:
    fn = os.path.join(ROOT, n.upper() + '.BMP')
    if os.path.exists(fn):
        imgs.append(Image.open(fn).convert('RGB'))
        if not os.environ.get('KEEP'):
            os.remove(fn)
cols = 3
W = Image.new('RGB', (cols * 322, max(1, (len(imgs) + cols - 1) // cols) * 202), (60, 60, 60))
for i, im in enumerate(imgs):
    W.paste(im, ((i % cols) * 322, (i // cols) * 202))
W = W.resize((W.width * 2, W.height * 2), Image.NEAREST)
W.save(out)
print('%d shots' % len(imgs))
log = os.path.join(ROOT, 'BBLOG.TXT')
if os.path.exists(log):
    print(open(log).read().strip())
out2 = os.path.join(ROOT, 'BBOUT.TXT')
if os.path.exists(out2) and open(out2, 'rb').read().strip():
    print('stdout:', open(out2, 'rb').read().decode('latin1').strip()[-2000:])
