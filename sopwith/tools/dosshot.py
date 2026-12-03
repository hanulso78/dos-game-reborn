# DOSBox 에서 시험판(SOPWTST.EXE)을 돌려 저장된 화면을 한 장으로 모은다.
#   python tools/dosshot.py 스크립트.txt 결과.png "게임 인자" [sopwtst.exe]
# 스크립트 줄: <프레임> shot <이름> / <프레임> quit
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
''' % (os.environ.get('SW_CYCLES', 'max'), ROOT, exe, args))   # SW_CYCLES=fixed 15000 : 486DX-33 쯤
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
