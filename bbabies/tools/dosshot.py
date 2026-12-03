# Runs the DOS build in DOSBox in test mode (BBTEST) and collects its screenshots into one image (no window)
#   python tools/dosshot.py script.txt result.png [exe]
#   script lines: "tick +key [hold]" / "tick scanhex" / "tick shot name" / "tick quit"
#   env: CYCLES (default max), BBDIR (another folder), KEEP=1 (keep the BMPs), REAL=1 (real-time pacing on, speed in BBLOG.TXT)
import os, sys, subprocess, tempfile
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get('BBDIR') or os.path.abspath(os.path.join(HERE, '..'))
DOSBOX = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..', 'dosbox', 'dosbox.exe'))

script, out = sys.argv[1], sys.argv[2]
exe = sys.argv[3] if len(sys.argv) > 3 else 'babies.exe'
text = open(script, encoding='utf-8').read().encode('ascii', 'ignore').decode()
open(os.path.join(ROOT, 'BBTEST.TXT'), 'w').write(text)
names = [ln.split()[2] for ln in text.splitlines() if len(ln.split()) >= 3 and ln.split()[1] == 'shot']
for n in names + ['BBLOG']:
    for ext in ('.BMP', '.TXT'):
        fn = os.path.join(ROOT, n.upper() + ext)
        if os.path.exists(fn) and (ext == '.BMP' or n == 'BBLOG'):
            os.remove(fn)
conf = os.path.join(tempfile.gettempdir(), 'bbrun.conf')
open(conf, 'w').write('''[dosbox]
machine=svga_s3
memsize=32
[speaker]
pcspeaker=false
tandy=off
[sblaster]
sbtype=none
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
%s > BBOUT.TXT
exit
''' % (os.environ.get('CYCLES', 'max'), ROOT, ('set BBREAL=1' if os.environ.get('REAL') else ''), exe))
env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
subprocess.run([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX), timeout=900, env=env)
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
W.save(out)
print('%d shots' % len(imgs))
log = os.path.join(ROOT, 'BBLOG.TXT')
if os.path.exists(log):
    print(open(log).read().strip())
out2 = os.path.join(ROOT, 'BBOUT.TXT')
if os.path.exists(out2) and open(out2, 'rb').read().strip():
    print('stdout:', open(out2, 'rb').read().decode('latin1').strip()[-2000:])
