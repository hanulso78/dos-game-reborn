# Run the DOS build in test mode (DIGTEST) under DOSBox and combine the saved screens into one image
#   python tools/dosshot.py script.txt result.png [exe] [args...]
# script lines: <frame> key <scancode-hex> / <frame> shot <name> / <frame> quit
import os, sys, subprocess, glob, tempfile, shutil
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DOSBOX = os.path.abspath(os.path.join(ROOT, '..', '..', '..', 'dosbox', 'dosbox.exe'))

script, out = sys.argv[1], sys.argv[2]
exe = sys.argv[3] if len(sys.argv) > 3 else 'digger.exe'
args = ' '.join(sys.argv[4:])
open(os.path.join(ROOT, 'DIGTEST.TXT'), 'w').write(open(script, encoding='utf-8').read())
for f in glob.glob(os.path.join(ROOT, '*.BMP')) + glob.glob(os.path.join(ROOT, 'DIGLOG.TXT')):
    os.remove(f)
conf = os.path.join(tempfile.gettempdir(), 'digrun.conf')
open(conf, 'w').write('''[dosbox]
machine=svga_s3
memsize=32
[cpu]
core=auto
cycles=max
[autoexec]
mount C "%s"
C:
set DIGTEST=DIGTEST.TXT
%s %s
exit
''' % (ROOT, exe, args))
subprocess.run([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX), timeout=600)
names = [ln.split()[2] for ln in open(script, encoding='utf-8') if len(ln.split()) >= 3 and ln.split()[1] == 'shot']
imgs = []
for n in names:
    fn = os.path.join(ROOT, n.upper() + '.BMP')
    if os.path.exists(fn):
        imgs.append(Image.open(fn).convert('RGB'))
        if os.environ.get('KEEP'):             # KEEP=directory : keep the BMPs
            os.makedirs(os.environ['KEEP'], exist_ok=True)
            shutil.move(fn, os.path.join(os.environ['KEEP'], n.upper() + '.BMP'))
        else:
            os.remove(fn)
cols = 3 if len(imgs) > 2 else max(1, len(imgs))
W = Image.new('RGB', (cols * 322, max(1, (len(imgs) + cols - 1) // cols) * 202), (60, 60, 60))
for i, im in enumerate(imgs):
    W.paste(im, ((i % cols) * 322, (i // cols) * 202))
W = W.resize((W.width * 2, W.height * 2), Image.NEAREST)
W.save(out)
print('%d shots' % len(imgs))
log = os.path.join(ROOT, 'DIGLOG.TXT')
if os.path.exists(log):
    print(open(log).read().strip())
