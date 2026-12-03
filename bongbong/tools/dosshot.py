# -*- coding: utf-8 -*-
"""Runs DOSBox without a window, feeds keys per a script (BBTEST) and captures the screen.
   python tools/dosshot.py script.txt outdir [exe]
   exe is relative to this folder (default bongvga.exe).  Captured BMPs are converted to PNG and put in outdir.
   script lines: <ms> key <char|0x-hex> / <ms> shot <name> / <ms> quit   (see tp.c)"""
import os, sys, glob, shutil, subprocess, tempfile
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DOSBOX = os.path.abspath(os.path.join(ROOT, '..', '..', '..', 'dosbox', 'dosbox.exe'))

script, outdir = sys.argv[1], os.path.abspath(sys.argv[2])
exe = sys.argv[3] if len(sys.argv) > 3 else 'bongvga.exe'

run = tempfile.mkdtemp(prefix='bbshot')                 # run separately so the high score file doesn't get mixed in
for f in ['16X16.DAT', '16X16B.DAT', 'B_ST.DAT', 'SOUND.DAT', 'HSMALL.FNT', 'ESMALL.FNT', 'CWSDPMI.EXE']:
    shutil.copy(os.path.join(ROOT, f), run)
shutil.copy(os.path.join(ROOT, exe), os.path.join(run, 'GAME.EXE'))
shutil.copy(script, os.path.join(run, 'BBTEST.TXT'))
conf = os.path.join(run, 'run.conf')
open(conf, 'w').write('''[dosbox]
machine=svga_s3
memsize=32
[cpu]
core=auto
cycles=max
[mixer]
nosound=true
[autoexec]
mount C "%s"
C:
set BBTEST=BBTEST.TXT
GAME.EXE
exit
''' % run)
env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
subprocess.run([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX), env=env, timeout=600)
os.makedirs(outdir, exist_ok=True)
n = 0
for fn in sorted(glob.glob(os.path.join(run, '*.BMP'))):
    name = os.path.splitext(os.path.basename(fn))[0].lower()
    Image.open(fn).convert('RGB').resize((640, 400), Image.NEAREST).save(os.path.join(outdir, name + '.png'))
    n += 1
shutil.rmtree(run, ignore_errors=True)
print('%d shots -> %s' % (n, outdir))
