# Poll points (where one tick passes)
#   Off-Road installs no timer/keyboard interrupts.  The main loop does one frame of work,
#   rests for CPU speed with "mov cx,[004C] / loop $", then peeks at the BIOS keyboard buffer.
#   So the poll point (= tick) is just before the end-of-frame empty loop: keyboard scan codes go into the BIOS buffer there.
#     0633 main loop (game), 078B title loop
#   int 16h AH=0 (key wait) spots poll until a key arrives.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan, image

B = image.CSEG * 16
POLLAT = [B + 0x06AF, B + 0x0794]
# In-place empty loops (loop $): the translated C finishes with CX = 0 (time is matched in ticks by sys_dos)
SPINS = sorted(a for a, i in scan.code.items()
               if i.mnemonic == 'loop' and (i.operands[0].imm & 0xFFFFF) == a)
POLLS = []
INT16 = sorted(a for a, i in scan.code.items() if i.mnemonic == 'int' and i.operands[0].imm == 0x16)
if __name__ == '__main__':
    print('poll at:', ' '.join('%04x' % (a - B) for a in POLLAT))
    print('spins:', ' '.join('%04x' % (a - B) for a in SPINS))
    print('int16:', ' '.join('%04x' % (a - B) for a in INT16))
