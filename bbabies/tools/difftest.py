# Runs the original (emulator) and the translated C (hosttest.exe) with the same key script and compares the state at every poll
#   python tools/difftest.py script maxticks [name]   (env: EVERY=n every n-th poll, HOST=hostvga.exe)
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
script, n = sys.argv[1], int(sys.argv[2])
name = sys.argv[3] if len(sys.argv) > 3 else 'd'
every = int(os.environ.get('EVERY', '1'))
R = emu.ROOT
fe = os.path.join(R, '_%s_emu.txt' % name)
fh = os.path.join(R, '_%s_host.txt' % name)
env = dict(os.environ, EVERY=str(every))
host = os.path.join(R, os.environ.get('HOST', 'hosttest.exe'))
p = subprocess.run([host, script, str(n), fh], env=env, capture_output=True, text=True)
print('host:', p.stdout.strip()[-300:])
m = emu.Machine(keys=emu.parse_keys(script))
print('emu :', m.run(n, trace=fe, every=every))
a = open(fe).read().split('\n')
b = open(fh).read().split('\n')
for k, (x, y) in enumerate(zip(a, b)):
    if x != y:
        print('DIFF at line %d\n emu : %s\n host: %s' % (k, x, y))
        sys.exit(1)
print('same (%d / %d lines)' % (min(len(a), len(b)) - 1, max(len(a), len(b)) - 1))
