# Poll points: where interrupts (int 8 of the virtual clock -> runtime music handler / BIOS -> int 1Ch) may be injected
#   1) POLLS: wait loops only an interrupt can end ("branch, loop head"): when that branch goes back to the head.
#      Time is advanced to the next tick (waiting).
#        015B:070B -> 0707  until the music queue is empty (cmp [bx+6],0 / jne)
#        015B:0719 -> 070D  then until the last note's length counter [43] reaches 0 (the int 8 handler counts it down)
#   2) INT16: int 16h sites (AH=1 for INKEY$, AH=0 to wait for a key) - asm2c/emu poll at each site.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan, image

B = 0x15B0
POLLS = [(B + 0x070B, B + 0x0707), (B + 0x0719, B + 0x070D)]
SPINS = sorted(a for a, i in scan.code.items()
               if i.mnemonic == 'loop' and (i.operands[0].imm & 0xFFFFF) == a)
INT16 = sorted(a for a, i in scan.code.items() if i.mnemonic == 'int' and i.operands[0].imm == 0x16)
if __name__ == '__main__':
    print('polls:', ' '.join('%05x->%05x' % p for p in POLLS))
    print('spins:', ' '.join('%05x' % a for a in SPINS))
    print('int16:', ' '.join('%05x' % a for a in INT16))
