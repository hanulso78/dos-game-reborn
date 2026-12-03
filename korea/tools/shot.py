# -*- coding: utf-8 -*-
"""Launch the game in DOSBox and capture its window from outside (the game itself is untouched).

   Usage :  python tools/shot.py             makes all four in docs/
            python tools/shot.py title_vga   just one

   Opens the DOSBox window, sends a few keys to reach the wanted screen,
   then takes the picture with DOSBox's own screenshot (Ctrl+F5).  Runs with sound off.
   The DOSBox window briefly comes to the front while keys are sent.
"""
import os, sys, time, glob, shutil, subprocess, tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DOSBOX = os.environ.get('DOSBOX', r'D:\Works\dos-dev-system\dosbox\dosbox.exe')
OUT = os.path.join(ROOT, 'docs')

#  name            launch cmd     keys to send       seconds to wait (after launch, after keys)
SHOTS = [
    ('title_vga',  'koreavga',    '',                 7, 0),
    ('play_vga',   'koreavga',    '{ENTER}',          7, 9),
    ('editor_vga', 'koreavga',    '{DOWN},{ENTER}',   7, 4),
    ('title_mono', 'korea',       '',                 7, 0),
]

CONF = '''[sdl]
fullscreen=false
output=surface
windowresolution=original
[dosbox]
machine=svga_s3
memsize=32
captures=%s
[mixer]
nosound=true
[cpu]
core=auto
cycles=max
[autoexec]
mount C "%s"
C:
%s
exit
'''

#  SDL only receives keys while its window is in front.  So the DOSBox window is pulled to the front
#  (trying several times) and keys are sent only once it is confirmed to be in front.
#  The image comes from DOSBox's own capture (Ctrl+F5) - it is at the game's resolution
#  and other windows overlapping it do not matter.
PS = r'''
Add-Type -AssemblyName System.Windows.Forms,Microsoft.VisualBasic
Add-Type @"
using System;using System.Runtime.InteropServices;
public class W{
 [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
 [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h,int c);
 [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr h,IntPtr a,int x,int y,int w,int t,uint f);
 [DllImport("user32.dll")] public static extern bool AttachThreadInput(uint a,uint b,bool c);
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h,IntPtr p);
 [DllImport("user32.dll",EntryPoint="GetWindowThreadProcessId")] public static extern uint GetWinPid(IntPtr h,ref int p);
 [DllImport("kernel32.dll")] public static extern uint GetCurrentThreadId();
}
"@
$p=Get-Process -Id DOSPID -ErrorAction SilentlyContinue
if($p -eq $null){Write-Output "no process";exit}
$h=$p.MainWindowHandle
if($h -eq 0){Write-Output "no window";exit}
$SEND='SENDKEYS'
$ok=$false
for($i=0;$i -lt 20 -and -not $ok;$i++){                         # bring to front, until it works
  $fgw=[W]::GetForegroundWindow()
  $fgt=[W]::GetWindowThreadProcessId($fgw,[IntPtr]::Zero)
  [void][W]::AttachThreadInput($fgt,[W]::GetCurrentThreadId(),$true)
  [void][W]::ShowWindow($h,9)                                   # SW_RESTORE
  [void][W]::SetWindowPos($h,[IntPtr]-1,0,0,0,0,0x0003)         # HWND_TOPMOST
  [void][W]::SetForegroundWindow($h)
  try{[Microsoft.VisualBasic.Interaction]::AppActivate(DOSPID)}catch{}
  [void][W]::AttachThreadInput($fgt,[W]::GetCurrentThreadId(),$false)
  Start-Sleep -Milliseconds 500
  $q=0; [void][W]::GetWinPid([W]::GetForegroundWindow(),[ref]$q)
  $ok = ($q -eq DOSPID)
}
if(-not $ok){Write-Output "not focused";exit}                   # keys must not go to another window
function Send-Key($k){                                          # check again right before sending
  $q=0; [void][W]::GetWinPid([W]::GetForegroundWindow(),[ref]$q)
  if($q -ne DOSPID){Write-Output "focus lost";exit}
  [System.Windows.Forms.SendKeys]::SendWait($k)
}
foreach($k in $SEND.Split(',')){                                # one key at a time, slowly
  if($k -ne ''){
    Send-Key $k
    Start-Sleep -Milliseconds 700
  }
}
Start-Sleep -Milliseconds AFTERMS
Send-Key "^{F5}"                                                # DOSBox screenshot
Start-Sleep -Milliseconds 1500
Write-Output "ok"
'''

def shoot(name, cmd, keys, wait, after):
    out = os.path.join(OUT, name + '.png')
    cap = os.path.join(tempfile.gettempdir(), 'koreacap')
    shutil.rmtree(cap, ignore_errors=True)
    os.makedirs(cap, exist_ok=True)
    conf = os.path.join(tempfile.gettempdir(), 'koreashot.conf')
    open(conf, 'w').write(CONF % (cap, ROOT, cmd))
    p = subprocess.Popen([DOSBOX, '-conf', conf, '-noconsole'], cwd=os.path.dirname(DOSBOX))
    time.sleep(wait)
    ps = (PS.replace('DOSPID', str(p.pid))
            .replace('SENDKEYS', keys).replace('AFTERMS', str(int(after * 1000))))
    sc = os.path.join(tempfile.gettempdir(), 'koreashot.ps1')
    open(sc, 'w').write(ps)
    r = subprocess.run(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', sc],
                       capture_output=True, text=True)
    subprocess.run(['taskkill', '/PID', str(p.pid), '/F'], capture_output=True)   # close only the one we launched
    got = sorted(glob.glob(os.path.join(cap, '*.png')))
    if got:
        shutil.copyfile(got[-1], out)
    print('%-11s %s %s' % (name, (r.stdout + r.stderr).strip().replace('\n', ' '),
                           os.path.basename(got[-1]) if got else 'NO SHOT'))
    return bool(got)

def main():
    os.makedirs(OUT, exist_ok=True)
    want = sys.argv[1:]
    for s in SHOTS:
        if want and s[0] not in want:
            continue
        for _ in range(4):              # retry if another window steals focus
            if shoot(*s):
                break
            time.sleep(3)

if __name__ == '__main__':
    main()
