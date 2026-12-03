# run the test build (SOPWTST.EXE) in DOSBox and gather the saved screens into one image.
#   python tools/dosshot.py script.txt result.png "game args" [sopwtst.exe]
# script lines: <frame> shot <name> / <frame> quit
import os, sys, subprocess, glob, tempfile
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DOSBOX = os.path.abspath(os.path.join(ROOT, '..', '..', '..', 'dosbox', 'dosbox.exe'))

script, out, args = sys.argv[1], sys.argv[2], sys.argv[3]
exe = sys.argv[4] if len(sys.argv) > 4 else 'sopwtst.exe'
open(os.path.join(ROOT, 'soptest.txt'), 'w').write(open(script).read())
for f in glob.glob(os.path.join(ROOT, '*.BMP')) + glob.glob(os.path.join(ROOT, 'soplog.txt')):
    os.remove(f)
conf = os.path.join(tempfile.gettempdir(), 'soprun.conf')
open(conf, 'w').write('''[dosbox]
machine=svga_s3
memsize=32
[cpu]
core=auto
cycles=%s
[autoexec]
mount C "%s"
C:
%s %s
exit
''' % (os.environ.get('SW_CYCLES', 'max'), ROOT, exe, args))   # SW_CYCLES=fixed 15000 : about a 486DX-33
subprocess.run([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX), timeout=900)
names = [ln.split()[2] for ln in open(script) if len(ln.split()) >= 3 and ln.split()[1] == 'shot']
imgs = []
for n in names:
    fn = os.path.join(ROOT, n.upper() + '.BMP')
    if os.path.exists(fn):
        imgs.append(Image.open(fn).convert('RGB'))
        os.remove(fn)
cols = 3
W = Image.new('RGB', (cols * 322, max(1, (len(imgs) + cols - 1) // cols) * 202), (60, 60, 60))
for i, im in enumerate(imgs):
    W.paste(im, ((i % cols) * 322, (i // cols) * 202))
W = W.resize((W.width * 2, W.height * 2), Image.NEAREST)
W.save(out)
print('%d shots' % len(imgs))
log = os.path.join(ROOT, 'soplog.txt')
if os.path.exists(log):
    print(open(log).read().strip())
