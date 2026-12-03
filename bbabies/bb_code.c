/* bb_code.c - Bouncing Babies (BBABIES.EXE) translated by tools/asm2c.py.  Do not edit. */
#include "cpu.h"

void bb_run_code(void)
{
    uint32_t jkey;
    int AF_ = 0;
    CS_ = SEG(0x0);
    goto L0001a;

/* ---- f_0000_001a */
L0001a:
    TR(0x0001a); CYC(20); VH(0x0001a); PUSH(CS_); PUSH(0x001f); CS_ = SEG(0x826); goto L08260; /* 0000:001a lcall 0x826, 0 */
L0001f:
    TR(0x0001f); CYC(59); PUSH(BP); /* 0000:001f push bp */
    TR(0x00020); BP = SP; /* 0000:0020 mov bp, sp */
    TR(0x00022); { uint16_t a_ = SP, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   SP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0022 sub sp, 0 */
    TR(0x00026); VH(0x00026); PUSH(CS_); PUSH(0x002b); CS_ = SEG(0x15b); goto L02c8e; /* 0000:0026 lcall 0x15b, 0x16de */
L0002b:
    TR(0x0002b); CYC(20); VH(0x0002b); PUSH(CS_); PUSH(0x0030); CS_ = SEG(0x15b); goto L01d39; /* 0000:002b lcall 0x15b, 0x789 */
L00030:
    TR(0x00030); CYC(32); BX = 0x1; /* 0000:0030 mov bx, 1 */
    TR(0x00033); VH(0x00033); PUSH(CS_); PUSH(0x0038); CS_ = SEG(0x15b); goto L02009; /* 0000:0033 lcall 0x15b, 0xa59 */
L00038:
    TR(0x00038); CYC(23); PUSH(0x003b); goto L00e9a; /* 0000:0038 call 0xe9a */
L0003b:
    TR(0x0003b); CYC(44); BX = 0x78; /* 0000:003b mov bx, 0x78 */
    TR(0x0003e); DX = 0x10; /* 0000:003e mov dx, 0x10 */
    TR(0x00041); VH(0x00041); PUSH(CS_); PUSH(0x0046); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0041 lcall 0x15b, 0x19ac */
L00046:
    TR(0x00046); CYC(44); BX = 0xcae; /* 0000:0046 mov bx, 0xcae */
    TR(0x00049); DX = 0xffff; /* 0000:0049 mov dx, 0xffff */
    TR(0x0004c); VH(0x0004c); PUSH(CS_); PUSH(0x0051); CS_ = SEG(0x15b); goto L02f65; /* 0000:004c lcall 0x15b, 0x19b5 */
L00051:
    TR(0x00051); CYC(32); BX = 0xd; /* 0000:0051 mov bx, 0xd */
    TR(0x00054); VH(0x00054); PUSH(CS_); PUSH(0x0059); CS_ = SEG(0x15b); goto L02217; /* 0000:0054 lcall 0x15b, 0xc67 */
L00059:
    TR(0x00059); CYC(32); BX = 0x13; /* 0000:0059 mov bx, 0x13 */
    TR(0x0005c); VH(0x0005c); PUSH(CS_); PUSH(0x0061); CS_ = SEG(0x15b); goto L02231; /* 0000:005c lcall 0x15b, 0xc81 */
L00061:
    TR(0x00061); CYC(20); VH(0x00061); PUSH(CS_); PUSH(0x0066); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0061 lcall 0x15b, 0x2641 */
L00066:
    TR(0x00066); CYC(32); BX = 0x16c0; /* 0000:0066 mov bx, 0x16c0 */
    TR(0x00069); VH(0x00069); PUSH(CS_); PUSH(0x006e); CS_ = SEG(0x15b); goto L036b1; /* 0000:0069 lcall 0x15b, 0x2101 */
L0006e:
    TR(0x0006e); CYC(32); BX = 0xe; /* 0000:006e mov bx, 0xe */
    TR(0x00071); VH(0x00071); PUSH(CS_); PUSH(0x0076); CS_ = SEG(0x15b); goto L02217; /* 0000:0071 lcall 0x15b, 0xc67 */
L00076:
    TR(0x00076); CYC(32); BX = 0x13; /* 0000:0076 mov bx, 0x13 */
    TR(0x00079); VH(0x00079); PUSH(CS_); PUSH(0x007e); CS_ = SEG(0x15b); goto L02231; /* 0000:0079 lcall 0x15b, 0xc81 */
L0007e:
    TR(0x0007e); CYC(20); VH(0x0007e); PUSH(CS_); PUSH(0x0083); CS_ = SEG(0x15b); goto L03bf1; /* 0000:007e lcall 0x15b, 0x2641 */
L00083:
    TR(0x00083); CYC(32); BX = 0x1b; /* 0000:0083 mov bx, 0x1b */
    TR(0x00086); VH(0x00086); PUSH(CS_); PUSH(0x008b); CS_ = SEG(0x15b); goto L02aca; /* 0000:0086 lcall 0x15b, 0x151a */
L0008b:
    TR(0x0008b); CYC(20); VH(0x0008b); PUSH(CS_); PUSH(0x0090); CS_ = SEG(0x15b); goto L036b1; /* 0000:008b lcall 0x15b, 0x2101 */
L00090:
    TR(0x00090); CYC(32); BX = 0x1a; /* 0000:0090 mov bx, 0x1a */
    TR(0x00093); VH(0x00093); PUSH(CS_); PUSH(0x0098); CS_ = SEG(0x15b); goto L02aca; /* 0000:0093 lcall 0x15b, 0x151a */
L00098:
    TR(0x00098); CYC(20); VH(0x00098); PUSH(CS_); PUSH(0x009d); CS_ = SEG(0x15b); goto L036b1; /* 0000:0098 lcall 0x15b, 0x2101 */
L0009d:
    TR(0x0009d); CYC(32); BX = 0x16ce; /* 0000:009d mov bx, 0x16ce */
    TR(0x000a0); VH(0x000a0); PUSH(CS_); PUSH(0x00a5); CS_ = SEG(0x15b); goto L036b1; /* 0000:00a0 lcall 0x15b, 0x2101 */
L000a5:
    TR(0x000a5); CYC(32); BX = 0xf; /* 0000:00a5 mov bx, 0xf */
    TR(0x000a8); VH(0x000a8); PUSH(CS_); PUSH(0x00ad); CS_ = SEG(0x15b); goto L02217; /* 0000:00a8 lcall 0x15b, 0xc67 */
L000ad:
    TR(0x000ad); CYC(32); BX = 0x13; /* 0000:00ad mov bx, 0x13 */
    TR(0x000b0); VH(0x000b0); PUSH(CS_); PUSH(0x00b5); CS_ = SEG(0x15b); goto L02231; /* 0000:00b0 lcall 0x15b, 0xc81 */
L000b5:
    TR(0x000b5); CYC(20); VH(0x000b5); PUSH(CS_); PUSH(0x00ba); CS_ = SEG(0x15b); goto L03bf1; /* 0000:00b5 lcall 0x15b, 0x2641 */
L000ba:
    TR(0x000ba); CYC(32); BX = 0x16e6; /* 0000:00ba mov bx, 0x16e6 */
    TR(0x000bd); VH(0x000bd); PUSH(CS_); PUSH(0x00c2); CS_ = SEG(0x15b); goto L036b1; /* 0000:00bd lcall 0x15b, 0x2101 */
L000c2:
    TR(0x000c2); CYC(32); BX = 0x10; /* 0000:00c2 mov bx, 0x10 */
    TR(0x000c5); VH(0x000c5); PUSH(CS_); PUSH(0x00ca); CS_ = SEG(0x15b); goto L02217; /* 0000:00c5 lcall 0x15b, 0xc67 */
L000ca:
    TR(0x000ca); CYC(32); BX = 0x13; /* 0000:00ca mov bx, 0x13 */
    TR(0x000cd); VH(0x000cd); PUSH(CS_); PUSH(0x00d2); CS_ = SEG(0x15b); goto L02231; /* 0000:00cd lcall 0x15b, 0xc81 */
L000d2:
    TR(0x000d2); CYC(20); VH(0x000d2); PUSH(CS_); PUSH(0x00d7); CS_ = SEG(0x15b); goto L03bf1; /* 0000:00d2 lcall 0x15b, 0x2641 */
L000d7:
    TR(0x000d7); CYC(32); BX = 0x16f6; /* 0000:00d7 mov bx, 0x16f6 */
    TR(0x000da); VH(0x000da); PUSH(CS_); PUSH(0x00df); CS_ = SEG(0x15b); goto L036b1; /* 0000:00da lcall 0x15b, 0x2101 */
L000df:
    TR(0x000df); CYC(164); WW(DS_, 0x1680, 0xffff); /* 0000:00df mov word ptr [0x1680], 0xffff */
    TR(0x000e5); WW(DS_, 0x1682, 0x1); /* 0000:00e5 mov word ptr [0x1682], 1 */
    TR(0x000eb); WW(DS_, 0x1684, 0x3); /* 0000:00eb mov word ptr [0x1684], 3 */
    TR(0x000f1); WW(DS_, 0x1686, 0x1); /* 0000:00f1 mov word ptr [0x1686], 1 */
    TR(0x000f7); WW(DS_, 0x1688, 0x1); /* 0000:00f7 mov word ptr [0x1688], 1 */
    TR(0x000fd); BX = 0x1e; /* 0000:00fd mov bx, 0x1e */
    TR(0x00100); DX = 0xb0; /* 0000:0100 mov dx, 0xb0 */
    TR(0x00103); VH(0x00103); PUSH(CS_); PUSH(0x0108); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0103 lcall 0x15b, 0x19ac */
L00108:
    TR(0x00108); CYC(44); BX = 0x8b2; /* 0000:0108 mov bx, 0x8b2 */
    TR(0x0010b); DX = 0xffff; /* 0000:010b mov dx, 0xffff */
    TR(0x0010e); VH(0x0010e); PUSH(CS_); PUSH(0x0113); CS_ = SEG(0x15b); goto L02f65; /* 0000:010e lcall 0x15b, 0x19b5 */
L00113:
    TR(0x00113); CYC(15); goto L001da; /* 0000:0113 jmp 0x1da */
L00116:
    TR(0x00116); CYC(27); AX = 0x1e; /* 0000:0116 mov ax, 0x1e */
    TR(0x00119); goto L00138; /* 0000:0119 jmp 0x138 */
L0011c:
    TR(0x0011c); CYC(46); BX = RW(DS_, 0x168a); /* 0000:011c mov bx, word ptr [0x168a] */
    TR(0x00120); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0120 xor dx, dx */
    TR(0x00122); VH(0x00122); PUSH(CS_); PUSH(0x0127); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0122 lcall 0x15b, 0x19ac */
L00127:
    TR(0x00127); CYC(52); CX = BX; /* 0000:0127 mov cx, bx */
    TR(0x00129); BX = 0xa44; /* 0000:0129 mov bx, 0xa44 */
    TR(0x0012c); DX = 0xffff; /* 0000:012c mov dx, 0xffff */
    TR(0x0012f); VH(0x0012f); PUSH(CS_); PUSH(0x0134); CS_ = SEG(0x15b); goto L02f65; /* 0000:012f lcall 0x15b, 0x19b5 */
L00134:
    TR(0x00134); CYC(16); CX += 0x12; /* 0000:0134 add cx, 0x12 */
    TR(0x00137); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 0000:0137 xchg cx, ax */
L00138:
    TR(0x00138); CYC(58); WW(DS_, 0x168a, AX); /* 0000:0138 mov word ptr [0x168a], ax */
    TR(0x0013b); /* 0000:013b cmp word ptr [0x168a], 0x66 */
    TR(0x00140); if ((int16_t)RW(DS_, 0x168a) <= (int16_t)0x66) goto L0011c; /* 0000:0140 jle 0x11c */
L00142:
    TR(0x00142); CYC(104); WW(DS_, 0x168c, 0x0); /* 0000:0142 mov word ptr [0x168c], 0 */
    TR(0x00148); WW(DS_, 0x168e, 0x0); /* 0000:0148 mov word ptr [0x168e], 0 */
    TR(0x0014e); WW(DS_, 0x1690, 0x1); /* 0000:014e mov word ptr [0x1690], 1 */
    TR(0x00154); BX = 0x1; /* 0000:0154 mov bx, 1 */
    TR(0x00157); VH(0x00157); PUSH(CS_); PUSH(0x015c); CS_ = SEG(0x15b); goto L02217; /* 0000:0157 lcall 0x15b, 0xc67 */
L0015c:
    TR(0x0015c); CYC(32); BX = 0x14; /* 0000:015c mov bx, 0x14 */
    TR(0x0015f); VH(0x0015f); PUSH(CS_); PUSH(0x0164); CS_ = SEG(0x15b); goto L02231; /* 0000:015f lcall 0x15b, 0xc81 */
L00164:
    TR(0x00164); CYC(20); VH(0x00164); PUSH(CS_); PUSH(0x0169); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0164 lcall 0x15b, 0x2641 */
L00169:
    TR(0x00169); CYC(32); BX = 0x1704; /* 0000:0169 mov bx, 0x1704 */
    TR(0x0016c); VH(0x0016c); PUSH(CS_); PUSH(0x0171); CS_ = SEG(0x15b); goto L036b1; /* 0000:016c lcall 0x15b, 0x2101 */
L00171:
    TR(0x00171); CYC(32); BX = 0x170e; /* 0000:0171 mov bx, 0x170e */
    TR(0x00174); VH(0x00174); PUSH(CS_); PUSH(0x0179); CS_ = SEG(0x15b); goto L037c3; /* 0000:0174 lcall 0x15b, 0x2213 */
L00179:
    TR(0x00179); CYC(42); BX = RW(DS_, 0x168c); /* 0000:0179 mov bx, word ptr [0x168c] */
    TR(0x0017d); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:017d inc bx */
    TR(0x0017e); VH(0x0017e); PUSH(CS_); PUSH(0x0183); CS_ = SEG(0x15b); goto L036ac; /* 0000:017e lcall 0x15b, 0x20fc */
L00183:
    TR(0x00183); CYC(104); WW(DS_, 0x1692, 0x0); /* 0000:0183 mov word ptr [0x1692], 0 */
    TR(0x00189); WW(DS_, 0x1680, 0x0); /* 0000:0189 mov word ptr [0x1680], 0 */
    TR(0x0018f); WW(DS_, 0x1694, 0x0); /* 0000:018f mov word ptr [0x1694], 0 */
    TR(0x00195); BX = 0x1; /* 0000:0195 mov bx, 1 */
    TR(0x00198); VH(0x00198); PUSH(CS_); PUSH(0x019d); CS_ = SEG(0x15b); goto L02217; /* 0000:0198 lcall 0x15b, 0xc67 */
L0019d:
    TR(0x0019d); CYC(40); DX = BX; /* 0000:019d mov dx, bx */
    TR(0x0019f); BX = 0x1e; /* 0000:019f mov bx, 0x1e */
    TR(0x001a2); VH(0x001a2); PUSH(CS_); PUSH(0x01a7); CS_ = SEG(0x15b); goto L02231; /* 0000:01a2 lcall 0x15b, 0xc81 */
L001a7:
    TR(0x001a7); CYC(20); VH(0x001a7); PUSH(CS_); PUSH(0x01ac); CS_ = SEG(0x15b); goto L03bf1; /* 0000:01a7 lcall 0x15b, 0x2641 */
L001ac:
    TR(0x001ac); CYC(40); CX = BX; /* 0000:01ac mov cx, bx */
    TR(0x001ae); BX = 0x1714; /* 0000:01ae mov bx, 0x1714 */
    TR(0x001b1); VH(0x001b1); PUSH(CS_); PUSH(0x01b6); CS_ = SEG(0x15b); goto L036b1; /* 0000:01b1 lcall 0x15b, 0x2101 */
L001b6:
    TR(0x001b6); CYC(124); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:01b6 xchg dx, ax */
    TR(0x001b7); WW(DS_, 0x1682, AX); /* 0000:01b7 mov word ptr [0x1682], ax */
    TR(0x001ba); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 0000:01ba xchg cx, ax */
    TR(0x001bb); WW(DS_, 0x1684, AX); /* 0000:01bb mov word ptr [0x1684], ax */
    TR(0x001be); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 0000:01be xchg cx, ax */
    TR(0x001bf); WW(DS_, 0x1686, AX); /* 0000:01bf mov word ptr [0x1686], ax */
    TR(0x001c2); WW(DS_, 0x1688, AX); /* 0000:01c2 mov word ptr [0x1688], ax */
    TR(0x001c5); BX = CX; /* 0000:01c5 mov bx, cx */
    TR(0x001c7); DX = 0xb0; /* 0000:01c7 mov dx, 0xb0 */
    TR(0x001ca); VH(0x001ca); PUSH(CS_); PUSH(0x01cf); CS_ = SEG(0x15b); goto L02f5c; /* 0000:01ca lcall 0x15b, 0x19ac */
L001cf:
    TR(0x001cf); CYC(44); BX = 0x8b2; /* 0000:01cf mov bx, 0x8b2 */
    TR(0x001d2); DX = 0xffff; /* 0000:01d2 mov dx, 0xffff */
    TR(0x001d5); VH(0x001d5); PUSH(CS_); PUSH(0x01da); CS_ = SEG(0x15b); goto L02f65; /* 0000:01d5 lcall 0x15b, 0x19b5 */
L001da:
    TR(0x001da); CYC(27); AX = 0x1b; /* 0000:01da mov ax, 0x1b */
    TR(0x001dd); goto L008d9; /* 0000:01dd jmp 0x8d9 */
L001e0:
    TR(0x001e0); CYC(24); WW(DS_, 0x1696, 0x0); /* 0000:01e0 mov word ptr [0x1696], 0 */
L001e6:
    TR(0x001e6); CYC(18); BX = RW(DS_, 0x1680); /* 0000:01e6 mov bx, word ptr [0x1680] */
L001ea:
    TR(0x001ea); CYC(8); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:01ea and bx, bx */
L001ec:
    TR(0x001ec); CYC(12); if (ZF) goto L001f1; /* 0000:01ec je 0x1f1 */
L001ee:
    TR(0x001ee); CYC(15); goto L004a6; /* 0000:01ee jmp 0x4a6 */
L001f1:
    TR(0x001f1); CYC(40); /* 0000:01f1 cmp word ptr [0x168a], 9 */
    TR(0x001f6); if (RW(DS_, 0x168a) == 0x9) goto L001fb; /* 0000:01f6 je 0x1fb */
L001f8:
    TR(0x001f8); CYC(15); goto L00220; /* 0000:01f8 jmp 0x220 */
L001fb:
    TR(0x001fb); CYC(66); DI = RW(DS_, 0x168a); /* 0000:01fb mov di, word ptr [0x168a] */
    TR(0x001ff); DI <<= 1; /* 0000:01ff shl di, 1 */
    TR(0x00201); /* 0000:0201 cmp word ptr [di + 0xc48], 0 */
    TR(0x00206); if (RW(DS_, (uint16_t)(DI + 0xc48)) != 0x0) goto L0020b; /* 0000:0206 jne 0x20b */
L00208:
    TR(0x00208); CYC(15); goto L004a6; /* 0000:0208 jmp 0x4a6 */
L0020b:
    TR(0x0020b); CYC(40); /* 0000:020b cmp word ptr [0x1688], 1 */
    TR(0x00210); if (RW(DS_, 0x1688) == 0x1) goto L00215; /* 0000:0210 je 0x215 */
L00212:
    TR(0x00212); CYC(15); goto L0027e; /* 0000:0212 jmp 0x27e */
L00215:
    TR(0x00215); CYC(32); BX = 0x1724; /* 0000:0215 mov bx, 0x1724 */
    TR(0x00218); VH(0x00218); PUSH(CS_); PUSH(0x021d); CS_ = SEG(0x15b); goto L0310c; /* 0000:0218 lcall 0x15b, 0x1b5c */
L0021d:
    TR(0x0021d); CYC(15); goto L004a6; /* 0000:021d jmp 0x4a6 */
L00220:
    TR(0x00220); CYC(40); /* 0000:0220 cmp word ptr [0x168a], 0x11 */
    TR(0x00225); if (RW(DS_, 0x168a) == 0x11) goto L0022a; /* 0000:0225 je 0x22a */
L00227:
    TR(0x00227); CYC(15); goto L0024f; /* 0000:0227 jmp 0x24f */
L0022a:
    TR(0x0022a); CYC(66); DI = RW(DS_, 0x168a); /* 0000:022a mov di, word ptr [0x168a] */
    TR(0x0022e); DI <<= 1; /* 0000:022e shl di, 1 */
    TR(0x00230); /* 0000:0230 cmp word ptr [di + 0xc48], 0 */
    TR(0x00235); if (RW(DS_, (uint16_t)(DI + 0xc48)) != 0x0) goto L0023a; /* 0000:0235 jne 0x23a */
L00237:
    TR(0x00237); CYC(15); goto L004a6; /* 0000:0237 jmp 0x4a6 */
L0023a:
    TR(0x0023a); CYC(40); /* 0000:023a cmp word ptr [0x1688], 2 */
    TR(0x0023f); if (RW(DS_, 0x1688) == 0x2) goto L00244; /* 0000:023f je 0x244 */
L00241:
    TR(0x00241); CYC(15); goto L0027e; /* 0000:0241 jmp 0x27e */
L00244:
    TR(0x00244); CYC(32); BX = 0x1724; /* 0000:0244 mov bx, 0x1724 */
    TR(0x00247); VH(0x00247); PUSH(CS_); PUSH(0x024c); CS_ = SEG(0x15b); goto L0310c; /* 0000:0247 lcall 0x15b, 0x1b5c */
L0024c:
    TR(0x0024c); CYC(15); goto L004a6; /* 0000:024c jmp 0x4a6 */
L0024f:
    TR(0x0024f); CYC(40); /* 0000:024f cmp word ptr [0x168a], 0x17 */
    TR(0x00254); if (RW(DS_, 0x168a) == 0x17) goto L00259; /* 0000:0254 je 0x259 */
L00256:
    TR(0x00256); CYC(15); goto L004a6; /* 0000:0256 jmp 0x4a6 */
L00259:
    TR(0x00259); CYC(66); DI = RW(DS_, 0x168a); /* 0000:0259 mov di, word ptr [0x168a] */
    TR(0x0025d); DI <<= 1; /* 0000:025d shl di, 1 */
    TR(0x0025f); /* 0000:025f cmp word ptr [di + 0xc48], 0 */
    TR(0x00264); if (RW(DS_, (uint16_t)(DI + 0xc48)) != 0x0) goto L00269; /* 0000:0264 jne 0x269 */
L00266:
    TR(0x00266); CYC(15); goto L004a6; /* 0000:0266 jmp 0x4a6 */
L00269:
    TR(0x00269); CYC(40); /* 0000:0269 cmp word ptr [0x1688], 3 */
    TR(0x0026e); if (RW(DS_, 0x1688) == 0x3) goto L00273; /* 0000:026e je 0x273 */
    TR(0x00270); CYC(15); goto L0027e; /* 0000:0270 jmp 0x27e */
L00273:
    TR(0x00273); CYC(32); BX = 0x1724; /* 0000:0273 mov bx, 0x1724 */
    TR(0x00276); VH(0x00276); PUSH(CS_); PUSH(0x027b); CS_ = SEG(0x15b); goto L0310c; /* 0000:0276 lcall 0x15b, 0x1b5c */
L0027b:
    TR(0x0027b); CYC(15); goto L004a6; /* 0000:027b jmp 0x4a6 */
L0027e:
    TR(0x0027e); CYC(174); DI = RW(DS_, 0x168a); /* 0000:027e mov di, word ptr [0x168a] */
    TR(0x00282); DI <<= 1; /* 0000:0282 shl di, 1 */
    TR(0x00284); AX = RW(DS_, (uint16_t)(DI + 0xba0)); /* 0000:0284 mov ax, word ptr [di + 0xba0] */
    TR(0x00288); WW(DS_, 0x1698, AX); /* 0000:0288 mov word ptr [0x1698], ax */
    TR(0x0028b); AX = RW(DS_, (uint16_t)(DI + 0xbd8)); /* 0000:028b mov ax, word ptr [di + 0xbd8] */
    TR(0x0028f); WW(DS_, 0x169a, AX); /* 0000:028f mov word ptr [0x169a], ax */
    TR(0x00292); AX = RW(DS_, (uint16_t)(DI + 0xc10)); /* 0000:0292 mov ax, word ptr [di + 0xc10] */
    TR(0x00296); WW(DS_, 0x169c, AX); /* 0000:0296 mov word ptr [0x169c], ax */
    TR(0x00299); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0299 cmp word ptr [0x169c], 1 */
    TR(0x0029e); if (ZF) goto L002a3; /* 0000:029e je 0x2a3 */
L002a0:
    TR(0x002a0); CYC(15); goto L002bb; /* 0000:02a0 jmp 0x2bb */
L002a3:
    TR(0x002a3); CYC(56); BX = RW(DS_, 0x1698); /* 0000:02a3 mov bx, word ptr [0x1698] */
    TR(0x002a7); DX = RW(DS_, 0x169a); /* 0000:02a7 mov dx, word ptr [0x169a] */
    TR(0x002ab); VH(0x002ab); PUSH(CS_); PUSH(0x02b0); CS_ = SEG(0x15b); goto L02f5c; /* 0000:02ab lcall 0x15b, 0x19ac */
L002b0:
    TR(0x002b0); CYC(44); BX = 0xa44; /* 0000:02b0 mov bx, 0xa44 */
    TR(0x002b3); DX = 0xffff; /* 0000:02b3 mov dx, 0xffff */
    TR(0x002b6); VH(0x002b6); PUSH(CS_); PUSH(0x02bb); CS_ = SEG(0x15b); goto L02f65; /* 0000:02b6 lcall 0x15b, 0x19b5 */
L002bb:
    TR(0x002bb); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:02bb cmp word ptr [0x169c], 2 */
    TR(0x002c0); if (ZF) goto L002c5; /* 0000:02c0 je 0x2c5 */
L002c2:
    TR(0x002c2); CYC(15); goto L002dd; /* 0000:02c2 jmp 0x2dd */
L002c5:
    TR(0x002c5); CYC(56); BX = RW(DS_, 0x1698); /* 0000:02c5 mov bx, word ptr [0x1698] */
    TR(0x002c9); DX = RW(DS_, 0x169a); /* 0000:02c9 mov dx, word ptr [0x169a] */
    TR(0x002cd); VH(0x002cd); PUSH(CS_); PUSH(0x02d2); CS_ = SEG(0x15b); goto L02f5c; /* 0000:02cd lcall 0x15b, 0x19ac */
L002d2:
    TR(0x002d2); CYC(44); BX = 0xa8a; /* 0000:02d2 mov bx, 0xa8a */
    TR(0x002d5); DX = 0xffff; /* 0000:02d5 mov dx, 0xffff */
    TR(0x002d8); VH(0x002d8); PUSH(CS_); PUSH(0x02dd); CS_ = SEG(0x15b); goto L02f65; /* 0000:02d8 lcall 0x15b, 0x19b5 */
L002dd:
    TR(0x002dd); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:02dd cmp word ptr [0x169c], 3 */
    TR(0x002e2); if (ZF) goto L002e7; /* 0000:02e2 je 0x2e7 */
L002e4:
    TR(0x002e4); CYC(15); goto L002ff; /* 0000:02e4 jmp 0x2ff */
L002e7:
    TR(0x002e7); CYC(56); BX = RW(DS_, 0x1698); /* 0000:02e7 mov bx, word ptr [0x1698] */
    TR(0x002eb); DX = RW(DS_, 0x169a); /* 0000:02eb mov dx, word ptr [0x169a] */
    TR(0x002ef); VH(0x002ef); PUSH(CS_); PUSH(0x02f4); CS_ = SEG(0x15b); goto L02f5c; /* 0000:02ef lcall 0x15b, 0x19ac */
L002f4:
    TR(0x002f4); CYC(44); BX = 0xad0; /* 0000:02f4 mov bx, 0xad0 */
    TR(0x002f7); DX = 0xffff; /* 0000:02f7 mov dx, 0xffff */
    TR(0x002fa); VH(0x002fa); PUSH(CS_); PUSH(0x02ff); CS_ = SEG(0x15b); goto L02f65; /* 0000:02fa lcall 0x15b, 0x19b5 */
L002ff:
    TR(0x002ff); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:02ff cmp word ptr [0x169c], 4 */
    TR(0x00304); if (ZF) goto L00309; /* 0000:0304 je 0x309 */
    TR(0x00306); CYC(15); goto L00321; /* 0000:0306 jmp 0x321 */
L00309:
    TR(0x00309); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0309 mov bx, word ptr [0x1698] */
    TR(0x0030d); DX = RW(DS_, 0x169a); /* 0000:030d mov dx, word ptr [0x169a] */
    TR(0x00311); VH(0x00311); PUSH(CS_); PUSH(0x0316); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0311 lcall 0x15b, 0x19ac */
L00316:
    TR(0x00316); CYC(44); BX = 0xb16; /* 0000:0316 mov bx, 0xb16 */
    TR(0x00319); DX = 0xffff; /* 0000:0319 mov dx, 0xffff */
    TR(0x0031c); VH(0x0031c); PUSH(CS_); PUSH(0x0321); CS_ = SEG(0x15b); goto L02f65; /* 0000:031c lcall 0x15b, 0x19b5 */
L00321:
    TR(0x00321); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0321 cmp word ptr [0x168a], 9 */
    TR(0x00326); if (ZF) goto L0032b; /* 0000:0326 je 0x32b */
L00328:
    TR(0x00328); CYC(15); goto L00341; /* 0000:0328 jmp 0x341 */
L0032b:
    TR(0x0032b); CYC(44); BX = 0x3e; /* 0000:032b mov bx, 0x3e */
    TR(0x0032e); DX = 0xb5; /* 0000:032e mov dx, 0xb5 */
    TR(0x00331); VH(0x00331); PUSH(CS_); PUSH(0x0336); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0331 lcall 0x15b, 0x19ac */
L00336:
    TR(0x00336); CYC(44); BX = 0xa44; /* 0000:0336 mov bx, 0xa44 */
    TR(0x00339); DX = 0xffff; /* 0000:0339 mov dx, 0xffff */
    TR(0x0033c); VH(0x0033c); PUSH(CS_); PUSH(0x0341); CS_ = SEG(0x15b); goto L02f65; /* 0000:033c lcall 0x15b, 0x19b5 */
L00341:
    TR(0x00341); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x11; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0341 cmp word ptr [0x168a], 0x11 */
    TR(0x00346); if (ZF) goto L0034b; /* 0000:0346 je 0x34b */
L00348:
    TR(0x00348); CYC(15); goto L00361; /* 0000:0348 jmp 0x361 */
L0034b:
    TR(0x0034b); CYC(44); BX = 0x98; /* 0000:034b mov bx, 0x98 */
    TR(0x0034e); DX = 0xb5; /* 0000:034e mov dx, 0xb5 */
    TR(0x00351); VH(0x00351); PUSH(CS_); PUSH(0x0356); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0351 lcall 0x15b, 0x19ac */
L00356:
    TR(0x00356); CYC(44); BX = 0xa44; /* 0000:0356 mov bx, 0xa44 */
    TR(0x00359); DX = 0xffff; /* 0000:0359 mov dx, 0xffff */
    TR(0x0035c); VH(0x0035c); PUSH(CS_); PUSH(0x0361); CS_ = SEG(0x15b); goto L02f65; /* 0000:035c lcall 0x15b, 0x19b5 */
L00361:
    TR(0x00361); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x17; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0361 cmp word ptr [0x168a], 0x17 */
    TR(0x00366); if (ZF) goto L0036b; /* 0000:0366 je 0x36b */
L00368:
    TR(0x00368); CYC(15); goto L00381; /* 0000:0368 jmp 0x381 */
L0036b:
    TR(0x0036b); CYC(44); BX = 0xf2; /* 0000:036b mov bx, 0xf2 */
    TR(0x0036e); DX = 0xb5; /* 0000:036e mov dx, 0xb5 */
    TR(0x00371); VH(0x00371); PUSH(CS_); PUSH(0x0376); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0371 lcall 0x15b, 0x19ac */
L00376:
    TR(0x00376); CYC(44); BX = 0xa44; /* 0000:0376 mov bx, 0xa44 */
    TR(0x00379); DX = 0xffff; /* 0000:0379 mov dx, 0xffff */
    TR(0x0037c); VH(0x0037c); PUSH(CS_); PUSH(0x0381); CS_ = SEG(0x15b); goto L02f65; /* 0000:037c lcall 0x15b, 0x19b5 */
L00381:
    TR(0x00381); CYC(32); BX = 0x1748; /* 0000:0381 mov bx, 0x1748 */
    TR(0x00384); VH(0x00384); PUSH(CS_); PUSH(0x0389); CS_ = SEG(0x15b); goto L0310c; /* 0000:0384 lcall 0x15b, 0x1b5c */
L00389:
    TR(0x00389); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0389 cmp word ptr [0x168a], 9 */
    TR(0x0038e); if (ZF) goto L00393; /* 0000:038e je 0x393 */
L00390:
    TR(0x00390); CYC(15); goto L003a9; /* 0000:0390 jmp 0x3a9 */
L00393:
    TR(0x00393); CYC(44); BX = 0x3e; /* 0000:0393 mov bx, 0x3e */
    TR(0x00396); DX = 0xb5; /* 0000:0396 mov dx, 0xb5 */
    TR(0x00399); VH(0x00399); PUSH(CS_); PUSH(0x039e); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0399 lcall 0x15b, 0x19ac */
L0039e:
    TR(0x0039e); CYC(44); BX = 0xa44; /* 0000:039e mov bx, 0xa44 */
    TR(0x003a1); DX = 0xffff; /* 0000:03a1 mov dx, 0xffff */
    TR(0x003a4); VH(0x003a4); PUSH(CS_); PUSH(0x03a9); CS_ = SEG(0x15b); goto L02f65; /* 0000:03a4 lcall 0x15b, 0x19b5 */
L003a9:
    TR(0x003a9); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x11; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:03a9 cmp word ptr [0x168a], 0x11 */
    TR(0x003ae); if (ZF) goto L003b3; /* 0000:03ae je 0x3b3 */
L003b0:
    TR(0x003b0); CYC(15); goto L003c9; /* 0000:03b0 jmp 0x3c9 */
L003b3:
    TR(0x003b3); CYC(44); BX = 0x98; /* 0000:03b3 mov bx, 0x98 */
    TR(0x003b6); DX = 0xb5; /* 0000:03b6 mov dx, 0xb5 */
    TR(0x003b9); VH(0x003b9); PUSH(CS_); PUSH(0x03be); CS_ = SEG(0x15b); goto L02f5c; /* 0000:03b9 lcall 0x15b, 0x19ac */
L003be:
    TR(0x003be); CYC(44); BX = 0xa44; /* 0000:03be mov bx, 0xa44 */
    TR(0x003c1); DX = 0xffff; /* 0000:03c1 mov dx, 0xffff */
    TR(0x003c4); VH(0x003c4); PUSH(CS_); PUSH(0x03c9); CS_ = SEG(0x15b); goto L02f65; /* 0000:03c4 lcall 0x15b, 0x19b5 */
L003c9:
    TR(0x003c9); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x17; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:03c9 cmp word ptr [0x168a], 0x17 */
    TR(0x003ce); if (ZF) goto L003d3; /* 0000:03ce je 0x3d3 */
L003d0:
    TR(0x003d0); CYC(15); goto L003e9; /* 0000:03d0 jmp 0x3e9 */
L003d3:
    TR(0x003d3); CYC(44); BX = 0xf2; /* 0000:03d3 mov bx, 0xf2 */
    TR(0x003d6); DX = 0xb5; /* 0000:03d6 mov dx, 0xb5 */
    TR(0x003d9); VH(0x003d9); PUSH(CS_); PUSH(0x03de); CS_ = SEG(0x15b); goto L02f5c; /* 0000:03d9 lcall 0x15b, 0x19ac */
L003de:
    TR(0x003de); CYC(44); BX = 0xa44; /* 0000:03de mov bx, 0xa44 */
    TR(0x003e1); DX = 0xffff; /* 0000:03e1 mov dx, 0xffff */
    TR(0x003e4); VH(0x003e4); PUSH(CS_); PUSH(0x03e9); CS_ = SEG(0x15b); goto L02f65; /* 0000:03e4 lcall 0x15b, 0x19b5 */
L003e9:
    TR(0x003e9); CYC(130); DI = RW(DS_, 0x168a); /* 0000:03e9 mov di, word ptr [0x168a] */
    TR(0x003ed); DI <<= 1; /* 0000:03ed shl di, 1 */
    TR(0x003ef); WW(DS_, (uint16_t)(DI + 0xc48), 0x0); /* 0000:03ef mov word ptr [di + 0xc48], 0 */
    TR(0x003f5); AX = RW(DS_, 0x1692); /* 0000:03f5 mov ax, word ptr [0x1692] */
    TR(0x003f8); AX++; /* 0000:03f8 inc ax */
    TR(0x003f9); WW(DS_, 0x1692, AX); /* 0000:03f9 mov word ptr [0x1692], ax */
    TR(0x003fc); /* 0000:03fc cmp word ptr [0x1692], 1 */
    TR(0x00401); if (RW(DS_, 0x1692) == 0x1) goto L00406; /* 0000:0401 je 0x406 */
L00403:
    TR(0x00403); CYC(15); goto L0041e; /* 0000:0403 jmp 0x41e */
L00406:
    TR(0x00406); CYC(40); BX = 0x1e; /* 0000:0406 mov bx, 0x1e */
    TR(0x00409); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0409 xor dx, dx */
    TR(0x0040b); VH(0x0040b); PUSH(CS_); PUSH(0x0410); CS_ = SEG(0x15b); goto L02f5c; /* 0000:040b lcall 0x15b, 0x19ac */
L00410:
    TR(0x00410); CYC(44); BX = 0xa44; /* 0000:0410 mov bx, 0xa44 */
    TR(0x00413); DX = 0xffff; /* 0000:0413 mov dx, 0xffff */
    TR(0x00416); VH(0x00416); PUSH(CS_); PUSH(0x041b); CS_ = SEG(0x15b); goto L02f65; /* 0000:0416 lcall 0x15b, 0x19b5 */
L0041b:
    TR(0x0041b); CYC(15); goto L006ba; /* 0000:041b jmp 0x6ba */
L0041e:
    TR(0x0041e); CYC(40); /* 0000:041e cmp word ptr [0x1692], 2 */
    TR(0x00423); if (RW(DS_, 0x1692) == 0x2) goto L00428; /* 0000:0423 je 0x428 */
L00425:
    TR(0x00425); CYC(15); goto L00440; /* 0000:0425 jmp 0x440 */
L00428:
    TR(0x00428); CYC(40); BX = 0x30; /* 0000:0428 mov bx, 0x30 */
    TR(0x0042b); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:042b xor dx, dx */
    TR(0x0042d); VH(0x0042d); PUSH(CS_); PUSH(0x0432); CS_ = SEG(0x15b); goto L02f5c; /* 0000:042d lcall 0x15b, 0x19ac */
L00432:
    TR(0x00432); CYC(44); BX = 0xa44; /* 0000:0432 mov bx, 0xa44 */
    TR(0x00435); DX = 0xffff; /* 0000:0435 mov dx, 0xffff */
    TR(0x00438); VH(0x00438); PUSH(CS_); PUSH(0x043d); CS_ = SEG(0x15b); goto L02f65; /* 0000:0438 lcall 0x15b, 0x19b5 */
L0043d:
    TR(0x0043d); CYC(15); goto L006ba; /* 0000:043d jmp 0x6ba */
L00440:
    TR(0x00440); CYC(40); /* 0000:0440 cmp word ptr [0x1692], 3 */
    TR(0x00445); if (RW(DS_, 0x1692) == 0x3) goto L0044a; /* 0000:0445 je 0x44a */
L00447:
    TR(0x00447); CYC(15); goto L00462; /* 0000:0447 jmp 0x462 */
L0044a:
    TR(0x0044a); CYC(40); BX = 0x42; /* 0000:044a mov bx, 0x42 */
    TR(0x0044d); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:044d xor dx, dx */
    TR(0x0044f); VH(0x0044f); PUSH(CS_); PUSH(0x0454); CS_ = SEG(0x15b); goto L02f5c; /* 0000:044f lcall 0x15b, 0x19ac */
L00454:
    TR(0x00454); CYC(44); BX = 0xa44; /* 0000:0454 mov bx, 0xa44 */
    TR(0x00457); DX = 0xffff; /* 0000:0457 mov dx, 0xffff */
    TR(0x0045a); VH(0x0045a); PUSH(CS_); PUSH(0x045f); CS_ = SEG(0x15b); goto L02f65; /* 0000:045a lcall 0x15b, 0x19b5 */
L0045f:
    TR(0x0045f); CYC(15); goto L006ba; /* 0000:045f jmp 0x6ba */
L00462:
    TR(0x00462); CYC(40); /* 0000:0462 cmp word ptr [0x1692], 4 */
    TR(0x00467); if (RW(DS_, 0x1692) == 0x4) goto L0046c; /* 0000:0467 je 0x46c */
L00469:
    TR(0x00469); CYC(15); goto L00484; /* 0000:0469 jmp 0x484 */
L0046c:
    TR(0x0046c); CYC(40); BX = 0x54; /* 0000:046c mov bx, 0x54 */
    TR(0x0046f); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:046f xor dx, dx */
    TR(0x00471); VH(0x00471); PUSH(CS_); PUSH(0x0476); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0471 lcall 0x15b, 0x19ac */
L00476:
    TR(0x00476); CYC(44); BX = 0xa44; /* 0000:0476 mov bx, 0xa44 */
    TR(0x00479); DX = 0xffff; /* 0000:0479 mov dx, 0xffff */
    TR(0x0047c); VH(0x0047c); PUSH(CS_); PUSH(0x0481); CS_ = SEG(0x15b); goto L02f65; /* 0000:047c lcall 0x15b, 0x19b5 */
L00481:
    TR(0x00481); CYC(15); goto L006ba; /* 0000:0481 jmp 0x6ba */
L00484:
    TR(0x00484); CYC(40); /* 0000:0484 cmp word ptr [0x1692], 5 */
    TR(0x00489); if (RW(DS_, 0x1692) == 0x5) goto L0048e; /* 0000:0489 je 0x48e */
    TR(0x0048b); CYC(15); goto L004a6; /* 0000:048b jmp 0x4a6 */
L0048e:
    TR(0x0048e); CYC(40); BX = 0x66; /* 0000:048e mov bx, 0x66 */
    TR(0x00491); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0491 xor dx, dx */
    TR(0x00493); VH(0x00493); PUSH(CS_); PUSH(0x0498); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0493 lcall 0x15b, 0x19ac */
L00498:
    TR(0x00498); CYC(44); BX = 0xa44; /* 0000:0498 mov bx, 0xa44 */
    TR(0x0049b); DX = 0xffff; /* 0000:049b mov dx, 0xffff */
    TR(0x0049e); VH(0x0049e); PUSH(CS_); PUSH(0x04a3); CS_ = SEG(0x15b); goto L02f65; /* 0000:049e lcall 0x15b, 0x19b5 */
L004a3:
    TR(0x004a3); CYC(15); goto L00d61; /* 0000:04a3 jmp 0xd61 */
L004a6:
    TR(0x004a6); CYC(18); DI = RW(DS_, 0x168a); /* 0000:04a6 mov di, word ptr [0x168a] */
L004aa:
    TR(0x004aa); CYC(8); DI <<= 1; /* 0000:04aa shl di, 1 */
L004ac:
    TR(0x004ac); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc48)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:04ac cmp word ptr [di + 0xc48], 0 */
L004b1:
    TR(0x004b1); CYC(12); BX = 0x0; /* 0000:04b1 mov bx, 0 */
L004b4:
    TR(0x004b4); CYC(12); if (!ZF) goto L004b7; /* 0000:04b4 jne 0x4b7 */
L004b6:
    TR(0x004b6); CYC(4); BX--; /* 0000:04b6 dec bx */
L004b7:
    TR(0x004b7); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:04b7 cmp word ptr [di + 0xc4a], 0 */
L004bc:
    TR(0x004bc); CYC(24); DX = 0x0; /* 0000:04bc mov dx, 0 */
    TR(0x004bf); if (!ZF) goto L004c2; /* 0000:04bf jne 0x4c2 */
L004c1:
    TR(0x004c1); CYC(4); DX--; /* 0000:04c1 dec dx */
L004c2:
    TR(0x004c2); CYC(8); DX &= BX; /* 0000:04c2 and dx, bx */
L004c4:
    TR(0x004c4); CYC(20); DX &= DX; /* 0000:04c4 and dx, dx */
    TR(0x004c6); if ((uint16_t)DX == 0) goto L004cb; /* 0000:04c6 je 0x4cb */
L004c8:
    TR(0x004c8); CYC(15); goto L006ba; /* 0000:04c8 jmp 0x6ba */
L004cb:
    TR(0x004cb); CYC(54); DI = RW(DS_, 0x168a); /* 0000:04cb mov di, word ptr [0x168a] */
    TR(0x004cf); DI <<= 1; /* 0000:04cf shl di, 1 */
    TR(0x004d1); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc48)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:04d1 cmp word ptr [di + 0xc48], 0 */
L004d6:
    TR(0x004d6); CYC(24); BX = 0x0; /* 0000:04d6 mov bx, 0 */
    TR(0x004d9); if (ZF) goto L004dc; /* 0000:04d9 je 0x4dc */
L004db:
    TR(0x004db); CYC(4); BX--; /* 0000:04db dec bx */
L004dc:
    TR(0x004dc); CYC(40); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:04dc cmp word ptr [di + 0xc4a], 0 */
    TR(0x004e1); DX = 0x0; /* 0000:04e1 mov dx, 0 */
L004e4:
    TR(0x004e4); CYC(12); if (ZF) goto L004e7; /* 0000:04e4 je 0x4e7 */
L004e6:
    TR(0x004e6); CYC(4); DX--; /* 0000:04e6 dec dx */
L004e7:
    TR(0x004e7); CYC(28); DX &= BX; /* 0000:04e7 and dx, bx */
    TR(0x004e9); DX &= DX; /* 0000:04e9 and dx, dx */
    TR(0x004eb); if ((uint16_t)DX != 0) goto L004f0; /* 0000:04eb jne 0x4f0 */
L004ed:
    TR(0x004ed); CYC(15); goto L004ff; /* 0000:04ed jmp 0x4ff */
L004f0:
    TR(0x004f0); CYC(63); WW(DS_, (uint16_t)(DI + 0xc48), 0x0); /* 0000:04f0 mov word ptr [di + 0xc48], 0 */
    TR(0x004f6); WW(DS_, 0x1696, 0xffff); /* 0000:04f6 mov word ptr [0x1696], 0xffff */
    TR(0x004fc); goto L00569; /* 0000:04fc jmp 0x569 */
L004ff:
    TR(0x004ff); CYC(54); DI = RW(DS_, 0x168a); /* 0000:04ff mov di, word ptr [0x168a] */
    TR(0x00503); DI <<= 1; /* 0000:0503 shl di, 1 */
    TR(0x00505); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc48)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0505 cmp word ptr [di + 0xc48], 0 */
L0050a:
    TR(0x0050a); CYC(12); BX = 0x0; /* 0000:050a mov bx, 0 */
L0050d:
    TR(0x0050d); CYC(12); if (!ZF) goto L00510; /* 0000:050d jne 0x510 */
L0050f:
    TR(0x0050f); CYC(4); BX--; /* 0000:050f dec bx */
L00510:
    TR(0x00510); CYC(52); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0510 cmp word ptr [di + 0xc4a], 0 */
    TR(0x00515); DX = 0x0; /* 0000:0515 mov dx, 0 */
    TR(0x00518); if (ZF) goto L0051b; /* 0000:0518 je 0x51b */
L0051a:
    TR(0x0051a); CYC(4); DX--; /* 0000:051a dec dx */
L0051b:
    TR(0x0051b); CYC(28); DX &= BX; /* 0000:051b and dx, bx */
    TR(0x0051d); DX &= DX; /* 0000:051d and dx, dx */
    TR(0x0051f); if ((uint16_t)DX != 0) goto L00524; /* 0000:051f jne 0x524 */
L00521:
    TR(0x00521); CYC(15); goto L0052d; /* 0000:0521 jmp 0x52d */
L00524:
    TR(0x00524); CYC(39); WW(DS_, (uint16_t)(DI + 0xc4a), 0x0); /* 0000:0524 mov word ptr [di + 0xc4a], 0 */
    TR(0x0052a); goto L00617; /* 0000:052a jmp 0x617 */
L0052d:
    TR(0x0052d); CYC(54); DI = RW(DS_, 0x168a); /* 0000:052d mov di, word ptr [0x168a] */
    TR(0x00531); DI <<= 1; /* 0000:0531 shl di, 1 */
    TR(0x00533); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc48)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0533 cmp word ptr [di + 0xc48], 0 */
L00538:
    TR(0x00538); CYC(24); BX = 0x0; /* 0000:0538 mov bx, 0 */
    TR(0x0053b); if (ZF) goto L0053e; /* 0000:053b je 0x53e */
L0053d:
    TR(0x0053d); CYC(4); BX--; /* 0000:053d dec bx */
L0053e:
    TR(0x0053e); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:053e cmp word ptr [di + 0xc4a], 0 */
L00543:
    TR(0x00543); CYC(24); DX = 0x0; /* 0000:0543 mov dx, 0 */
    TR(0x00546); if (!ZF) goto L00549; /* 0000:0546 jne 0x549 */
L00548:
    TR(0x00548); CYC(4); DX--; /* 0000:0548 dec dx */
L00549:
    TR(0x00549); CYC(28); DX &= BX; /* 0000:0549 and dx, bx */
    TR(0x0054b); DX &= DX; /* 0000:054b and dx, dx */
    TR(0x0054d); if ((uint16_t)DX != 0) goto L00552; /* 0000:054d jne 0x552 */
    TR(0x0054f); CYC(15); goto L00569; /* 0000:054f jmp 0x569 */
L00552:
    TR(0x00552); CYC(99); BX = RW(DS_, (uint16_t)(DI + 0xc48)); /* 0000:0552 mov bx, word ptr [di + 0xc48] */
    TR(0x00556); WW(DS_, (uint16_t)(DI + 0xc4a), BX); /* 0000:0556 mov word ptr [di + 0xc4a], bx */
    TR(0x0055a); WW(DS_, (uint16_t)(DI + 0xc48), 0x0); /* 0000:055a mov word ptr [di + 0xc48], 0 */
    TR(0x00560); WW(DS_, 0x1696, 0x0); /* 0000:0560 mov word ptr [0x1696], 0 */
    TR(0x00566); goto L00569; /* 0000:0566 jmp 0x569 */
L00569:
    TR(0x00569); CYC(174); DI = RW(DS_, 0x168a); /* 0000:0569 mov di, word ptr [0x168a] */
    TR(0x0056d); DI <<= 1; /* 0000:056d shl di, 1 */
    TR(0x0056f); AX = RW(DS_, (uint16_t)(DI + 0xba0)); /* 0000:056f mov ax, word ptr [di + 0xba0] */
    TR(0x00573); WW(DS_, 0x1698, AX); /* 0000:0573 mov word ptr [0x1698], ax */
    TR(0x00576); AX = RW(DS_, (uint16_t)(DI + 0xbd8)); /* 0000:0576 mov ax, word ptr [di + 0xbd8] */
    TR(0x0057a); WW(DS_, 0x169a, AX); /* 0000:057a mov word ptr [0x169a], ax */
    TR(0x0057d); AX = RW(DS_, (uint16_t)(DI + 0xc10)); /* 0000:057d mov ax, word ptr [di + 0xc10] */
    TR(0x00581); WW(DS_, 0x169c, AX); /* 0000:0581 mov word ptr [0x169c], ax */
    TR(0x00584); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0584 cmp word ptr [0x169c], 1 */
    TR(0x00589); if (ZF) goto L0058e; /* 0000:0589 je 0x58e */
L0058b:
    TR(0x0058b); CYC(15); goto L005a6; /* 0000:058b jmp 0x5a6 */
L0058e:
    TR(0x0058e); CYC(56); BX = RW(DS_, 0x1698); /* 0000:058e mov bx, word ptr [0x1698] */
    TR(0x00592); DX = RW(DS_, 0x169a); /* 0000:0592 mov dx, word ptr [0x169a] */
    TR(0x00596); VH(0x00596); PUSH(CS_); PUSH(0x059b); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0596 lcall 0x15b, 0x19ac */
L0059b:
    TR(0x0059b); CYC(44); BX = 0xa44; /* 0000:059b mov bx, 0xa44 */
    TR(0x0059e); DX = 0xffff; /* 0000:059e mov dx, 0xffff */
    TR(0x005a1); VH(0x005a1); PUSH(CS_); PUSH(0x05a6); CS_ = SEG(0x15b); goto L02f65; /* 0000:05a1 lcall 0x15b, 0x19b5 */
L005a6:
    TR(0x005a6); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:05a6 cmp word ptr [0x169c], 2 */
    TR(0x005ab); if (ZF) goto L005b0; /* 0000:05ab je 0x5b0 */
L005ad:
    TR(0x005ad); CYC(15); goto L005c8; /* 0000:05ad jmp 0x5c8 */
L005b0:
    TR(0x005b0); CYC(56); BX = RW(DS_, 0x1698); /* 0000:05b0 mov bx, word ptr [0x1698] */
    TR(0x005b4); DX = RW(DS_, 0x169a); /* 0000:05b4 mov dx, word ptr [0x169a] */
    TR(0x005b8); VH(0x005b8); PUSH(CS_); PUSH(0x05bd); CS_ = SEG(0x15b); goto L02f5c; /* 0000:05b8 lcall 0x15b, 0x19ac */
L005bd:
    TR(0x005bd); CYC(44); BX = 0xa8a; /* 0000:05bd mov bx, 0xa8a */
    TR(0x005c0); DX = 0xffff; /* 0000:05c0 mov dx, 0xffff */
    TR(0x005c3); VH(0x005c3); PUSH(CS_); PUSH(0x05c8); CS_ = SEG(0x15b); goto L02f65; /* 0000:05c3 lcall 0x15b, 0x19b5 */
L005c8:
    TR(0x005c8); CYC(28); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:05c8 cmp word ptr [0x169c], 3 */
L005cd:
    TR(0x005cd); CYC(12); if (ZF) goto L005d2; /* 0000:05cd je 0x5d2 */
L005cf:
    TR(0x005cf); CYC(15); goto L005ea; /* 0000:05cf jmp 0x5ea */
L005d2:
    TR(0x005d2); CYC(56); BX = RW(DS_, 0x1698); /* 0000:05d2 mov bx, word ptr [0x1698] */
    TR(0x005d6); DX = RW(DS_, 0x169a); /* 0000:05d6 mov dx, word ptr [0x169a] */
    TR(0x005da); VH(0x005da); PUSH(CS_); PUSH(0x05df); CS_ = SEG(0x15b); goto L02f5c; /* 0000:05da lcall 0x15b, 0x19ac */
L005df:
    TR(0x005df); CYC(44); BX = 0xad0; /* 0000:05df mov bx, 0xad0 */
    TR(0x005e2); DX = 0xffff; /* 0000:05e2 mov dx, 0xffff */
    TR(0x005e5); VH(0x005e5); PUSH(CS_); PUSH(0x05ea); CS_ = SEG(0x15b); goto L02f65; /* 0000:05e5 lcall 0x15b, 0x19b5 */
L005ea:
    TR(0x005ea); CYC(28); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:05ea cmp word ptr [0x169c], 4 */
L005ef:
    TR(0x005ef); CYC(12); if (ZF) goto L005f4; /* 0000:05ef je 0x5f4 */
L005f1:
    TR(0x005f1); CYC(15); goto L0060c; /* 0000:05f1 jmp 0x60c */
L005f4:
    TR(0x005f4); CYC(56); BX = RW(DS_, 0x1698); /* 0000:05f4 mov bx, word ptr [0x1698] */
    TR(0x005f8); DX = RW(DS_, 0x169a); /* 0000:05f8 mov dx, word ptr [0x169a] */
    TR(0x005fc); VH(0x005fc); PUSH(CS_); PUSH(0x0601); CS_ = SEG(0x15b); goto L02f5c; /* 0000:05fc lcall 0x15b, 0x19ac */
L00601:
    TR(0x00601); CYC(24); BX = 0xb16; /* 0000:0601 mov bx, 0xb16 */
    TR(0x00604); DX = 0xffff; /* 0000:0604 mov dx, 0xffff */
L00607:
    TR(0x00607); CYC(20); VH(0x00607); PUSH(CS_); PUSH(0x060c); CS_ = SEG(0x15b); goto L02f65; /* 0000:0607 lcall 0x15b, 0x19b5 */
L0060c:
    TR(0x0060c); CYC(38); BX = RW(DS_, 0x1696); /* 0000:060c mov bx, word ptr [0x1696] */
    TR(0x00610); BX &= BX; /* 0000:0610 and bx, bx */
    TR(0x00612); if ((uint16_t)BX == 0) goto L00617; /* 0000:0612 je 0x617 */
    TR(0x00614); CYC(15); goto L006ba; /* 0000:0614 jmp 0x6ba */
L00617:
    TR(0x00617); CYC(98); DI = RW(DS_, 0x168a); /* 0000:0617 mov di, word ptr [0x168a] */
    TR(0x0061b); DI <<= 1; /* 0000:061b shl di, 1 */
    TR(0x0061d); AX = RW(DS_, (uint16_t)(DI + 0xba2)); /* 0000:061d mov ax, word ptr [di + 0xba2] */
    TR(0x00621); WW(DS_, 0x1698, AX); /* 0000:0621 mov word ptr [0x1698], ax */
    TR(0x00624); AX = RW(DS_, (uint16_t)(DI + 0xbda)); /* 0000:0624 mov ax, word ptr [di + 0xbda] */
    TR(0x00628); WW(DS_, 0x169a, AX); /* 0000:0628 mov word ptr [0x169a], ax */
L0062b:
    TR(0x0062b); CYC(76); AX = RW(DS_, (uint16_t)(DI + 0xc12)); /* 0000:062b mov ax, word ptr [di + 0xc12] */
    TR(0x0062f); WW(DS_, 0x169c, AX); /* 0000:062f mov word ptr [0x169c], ax */
    TR(0x00632); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0632 cmp word ptr [0x169c], 1 */
    TR(0x00637); if (ZF) goto L0063c; /* 0000:0637 je 0x63c */
L00639:
    TR(0x00639); CYC(15); goto L00654; /* 0000:0639 jmp 0x654 */
L0063c:
    TR(0x0063c); CYC(56); BX = RW(DS_, 0x1698); /* 0000:063c mov bx, word ptr [0x1698] */
    TR(0x00640); DX = RW(DS_, 0x169a); /* 0000:0640 mov dx, word ptr [0x169a] */
    TR(0x00644); VH(0x00644); PUSH(CS_); PUSH(0x0649); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0644 lcall 0x15b, 0x19ac */
L00649:
    TR(0x00649); CYC(44); BX = 0xa44; /* 0000:0649 mov bx, 0xa44 */
    TR(0x0064c); DX = 0xffff; /* 0000:064c mov dx, 0xffff */
    TR(0x0064f); VH(0x0064f); PUSH(CS_); PUSH(0x0654); CS_ = SEG(0x15b); goto L02f65; /* 0000:064f lcall 0x15b, 0x19b5 */
L00654:
    TR(0x00654); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0654 cmp word ptr [0x169c], 2 */
    TR(0x00659); if (ZF) goto L0065e; /* 0000:0659 je 0x65e */
L0065b:
    TR(0x0065b); CYC(15); goto L00676; /* 0000:065b jmp 0x676 */
L0065e:
    TR(0x0065e); CYC(36); BX = RW(DS_, 0x1698); /* 0000:065e mov bx, word ptr [0x1698] */
    TR(0x00662); DX = RW(DS_, 0x169a); /* 0000:0662 mov dx, word ptr [0x169a] */
L00666:
    TR(0x00666); CYC(20); VH(0x00666); PUSH(CS_); PUSH(0x066b); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0666 lcall 0x15b, 0x19ac */
L0066b:
    TR(0x0066b); CYC(44); BX = 0xa8a; /* 0000:066b mov bx, 0xa8a */
    TR(0x0066e); DX = 0xffff; /* 0000:066e mov dx, 0xffff */
    TR(0x00671); VH(0x00671); PUSH(CS_); PUSH(0x0676); CS_ = SEG(0x15b); goto L02f65; /* 0000:0671 lcall 0x15b, 0x19b5 */
L00676:
    TR(0x00676); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0676 cmp word ptr [0x169c], 3 */
    TR(0x0067b); if (ZF) goto L00680; /* 0000:067b je 0x680 */
L0067d:
    TR(0x0067d); CYC(15); goto L00698; /* 0000:067d jmp 0x698 */
L00680:
    TR(0x00680); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0680 mov bx, word ptr [0x1698] */
    TR(0x00684); DX = RW(DS_, 0x169a); /* 0000:0684 mov dx, word ptr [0x169a] */
    TR(0x00688); VH(0x00688); PUSH(CS_); PUSH(0x068d); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0688 lcall 0x15b, 0x19ac */
L0068d:
    TR(0x0068d); CYC(44); BX = 0xad0; /* 0000:068d mov bx, 0xad0 */
    TR(0x00690); DX = 0xffff; /* 0000:0690 mov dx, 0xffff */
    TR(0x00693); VH(0x00693); PUSH(CS_); PUSH(0x0698); CS_ = SEG(0x15b); goto L02f65; /* 0000:0693 lcall 0x15b, 0x19b5 */
L00698:
    TR(0x00698); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0698 cmp word ptr [0x169c], 4 */
    TR(0x0069d); if (ZF) goto L006a2; /* 0000:069d je 0x6a2 */
L0069f:
    TR(0x0069f); CYC(15); goto L006ba; /* 0000:069f jmp 0x6ba */
L006a2:
    TR(0x006a2); CYC(56); BX = RW(DS_, 0x1698); /* 0000:06a2 mov bx, word ptr [0x1698] */
    TR(0x006a6); DX = RW(DS_, 0x169a); /* 0000:06a6 mov dx, word ptr [0x169a] */
    TR(0x006aa); VH(0x006aa); PUSH(CS_); PUSH(0x06af); CS_ = SEG(0x15b); goto L02f5c; /* 0000:06aa lcall 0x15b, 0x19ac */
L006af:
    TR(0x006af); CYC(44); BX = 0xb16; /* 0000:06af mov bx, 0xb16 */
    TR(0x006b2); DX = 0xffff; /* 0000:06b2 mov dx, 0xffff */
    TR(0x006b5); VH(0x006b5); PUSH(CS_); PUSH(0x06ba); CS_ = SEG(0x15b); goto L02f65; /* 0000:06b5 lcall 0x15b, 0x19b5 */
L006ba:
    TR(0x006ba); CYC(18); BX = RW(DS_, 0x1680); /* 0000:06ba mov bx, word ptr [0x1680] */
L006be:
    TR(0x006be); CYC(20); BX &= BX; /* 0000:06be and bx, bx */
    TR(0x006c0); if ((uint16_t)BX == 0) goto L006c5; /* 0000:06c0 je 0x6c5 */
L006c2:
    TR(0x006c2); CYC(15); goto L00acc; /* 0000:06c2 jmp 0xacc */
L006c5:
    TR(0x006c5); CYC(20); VH(0x006c5); PUSH(CS_); PUSH(0x06ca); CS_ = SEG(0x15b); goto L02aad; /* 0000:06c5 lcall 0x15b, 0x14fd */
L006ca:
    TR(0x006ca); CYC(32); DX = 0x169e; /* 0000:06ca mov dx, 0x169e */
    TR(0x006cd); VH(0x006cd); PUSH(CS_); PUSH(0x06d2); CS_ = SEG(0x15b); goto L0217c; /* 0000:06cd lcall 0x15b, 0xbcc */
L006d2:
    TR(0x006d2); CYC(28); BX = DX; /* 0000:06d2 mov bx, dx */
    TR(0x006d4); DX = 0x1; /* 0000:06d4 mov dx, 1 */
    TR(0x006d7); CX = BX; /* 0000:06d7 mov cx, bx */
L006d9:
    TR(0x006d9); CYC(20); VH(0x006d9); PUSH(CS_); PUSH(0x06de); CS_ = SEG(0x15b); goto L02b84; /* 0000:06d9 lcall 0x15b, 0x15d4 */
L006de:
    TR(0x006de); CYC(28); DX = CX; /* 0000:06de mov dx, cx */
    TR(0x006e0); VH(0x006e0); PUSH(CS_); PUSH(0x06e5); CS_ = SEG(0x15b); goto L0217c; /* 0000:06e0 lcall 0x15b, 0xbcc */
L006e5:
    TR(0x006e5); CYC(44); BX = 0x1752; /* 0000:06e5 mov bx, 0x1752 */
    TR(0x006e8); AX = 0x169e; /* 0000:06e8 mov ax, 0x169e */
    TR(0x006eb); VH(0x006eb); PUSH(CS_); PUSH(0x06f0); CS_ = SEG(0x15b); goto L021ec; /* 0000:06eb lcall 0x15b, 0xc3c */
L006f0:
    TR(0x006f0); CYC(12); DX = 0x0; /* 0000:06f0 mov dx, 0 */
L006f3:
    TR(0x006f3); CYC(12); if (!ZF) goto L006f6; /* 0000:06f3 jne 0x6f6 */
    TR(0x006f5); CYC(4); DX--; /* 0000:06f5 dec dx */
L006f6:
    TR(0x006f6); CYC(32); BX = 0x1758; /* 0000:06f6 mov bx, 0x1758 */
    TR(0x006f9); VH(0x006f9); PUSH(CS_); PUSH(0x06fe); CS_ = SEG(0x15b); goto L021ec; /* 0000:06f9 lcall 0x15b, 0xc3c */
L006fe:
    TR(0x006fe); CYC(24); CX = 0x0; /* 0000:06fe mov cx, 0 */
    TR(0x00701); if (!ZF) goto L00704; /* 0000:0701 jne 0x704 */
    TR(0x00703); CYC(4); CX--; /* 0000:0703 dec cx */
L00704:
    TR(0x00704); CYC(28); CX |= DX; /* 0000:0704 or cx, dx */
    TR(0x00706); CX &= CX; /* 0000:0706 and cx, cx */
    TR(0x00708); if ((uint16_t)CX != 0) goto L0070d; /* 0000:0708 jne 0x70d */
L0070a:
    TR(0x0070a); CYC(15); goto L00713; /* 0000:070a jmp 0x713 */
L0070d:
    TR(0x0070d); CYC(24); WW(DS_, 0x1688, 0x1); /* 0000:070d mov word ptr [0x1688], 1 */
L00713:
    TR(0x00713); CYC(44); BX = 0x175e; /* 0000:0713 mov bx, 0x175e */
    TR(0x00716); AX = 0x169e; /* 0000:0716 mov ax, 0x169e */
    TR(0x00719); VH(0x00719); PUSH(CS_); PUSH(0x071e); CS_ = SEG(0x15b); goto L021ec; /* 0000:0719 lcall 0x15b, 0xc3c */
L0071e:
    TR(0x0071e); CYC(24); DX = 0x0; /* 0000:071e mov dx, 0 */
    TR(0x00721); if (!ZF) goto L00724; /* 0000:0721 jne 0x724 */
    TR(0x00723); CYC(4); DX--; /* 0000:0723 dec dx */
L00724:
    TR(0x00724); CYC(12); BX = 0x1764; /* 0000:0724 mov bx, 0x1764 */
L00727:
    TR(0x00727); CYC(20); VH(0x00727); PUSH(CS_); PUSH(0x072c); CS_ = SEG(0x15b); goto L021ec; /* 0000:0727 lcall 0x15b, 0xc3c */
L0072c:
    TR(0x0072c); CYC(24); CX = 0x0; /* 0000:072c mov cx, 0 */
    TR(0x0072f); if (!ZF) goto L00732; /* 0000:072f jne 0x732 */
    TR(0x00731); CYC(4); CX--; /* 0000:0731 dec cx */
L00732:
    TR(0x00732); CYC(16); CX |= DX; /* 0000:0732 or cx, dx */
    TR(0x00734); { uint16_t a_ = CX, b_ = CX; unsigned r_ = (unsigned)(a_ & b_);   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0734 and cx, cx */
L00736:
    TR(0x00736); CYC(12); if (!ZF) goto L0073b; /* 0000:0736 jne 0x73b */
L00738:
    TR(0x00738); CYC(15); goto L00741; /* 0000:0738 jmp 0x741 */
L0073b:
    TR(0x0073b); CYC(24); WW(DS_, 0x1688, 0x2); /* 0000:073b mov word ptr [0x1688], 2 */
L00741:
    TR(0x00741); CYC(44); BX = 0x176a; /* 0000:0741 mov bx, 0x176a */
    TR(0x00744); AX = 0x169e; /* 0000:0744 mov ax, 0x169e */
    TR(0x00747); VH(0x00747); PUSH(CS_); PUSH(0x074c); CS_ = SEG(0x15b); goto L021ec; /* 0000:0747 lcall 0x15b, 0xc3c */
L0074c:
    TR(0x0074c); CYC(24); DX = 0x0; /* 0000:074c mov dx, 0 */
    TR(0x0074f); if (!ZF) goto L00752; /* 0000:074f jne 0x752 */
    TR(0x00751); CYC(4); DX--; /* 0000:0751 dec dx */
L00752:
    TR(0x00752); CYC(32); BX = 0x1770; /* 0000:0752 mov bx, 0x1770 */
    TR(0x00755); VH(0x00755); PUSH(CS_); PUSH(0x075a); CS_ = SEG(0x15b); goto L021ec; /* 0000:0755 lcall 0x15b, 0xc3c */
L0075a:
    TR(0x0075a); CYC(24); CX = 0x0; /* 0000:075a mov cx, 0 */
    TR(0x0075d); if (!ZF) goto L00760; /* 0000:075d jne 0x760 */
    TR(0x0075f); CYC(4); CX--; /* 0000:075f dec cx */
L00760:
    TR(0x00760); CYC(28); CX |= DX; /* 0000:0760 or cx, dx */
    TR(0x00762); CX &= CX; /* 0000:0762 and cx, cx */
    TR(0x00764); if ((uint16_t)CX != 0) goto L00769; /* 0000:0764 jne 0x769 */
L00766:
    TR(0x00766); CYC(15); goto L0076f; /* 0000:0766 jmp 0x76f */
L00769:
    TR(0x00769); CYC(24); WW(DS_, 0x1688, 0x3); /* 0000:0769 mov word ptr [0x1688], 3 */
L0076f:
    TR(0x0076f); CYC(24); BX = 0x1776; /* 0000:076f mov bx, 0x1776 */
    TR(0x00772); AX = 0x169e; /* 0000:0772 mov ax, 0x169e */
L00775:
    TR(0x00775); CYC(20); VH(0x00775); PUSH(CS_); PUSH(0x077a); CS_ = SEG(0x15b); goto L021ec; /* 0000:0775 lcall 0x15b, 0xc3c */
L0077a:
    TR(0x0077a); CYC(12); DX = 0x0; /* 0000:077a mov dx, 0 */
L0077d:
    TR(0x0077d); CYC(12); if (!ZF) goto L00780; /* 0000:077d jne 0x780 */
    TR(0x0077f); CYC(4); DX--; /* 0000:077f dec dx */
L00780:
    TR(0x00780); CYC(32); BX = 0x177c; /* 0000:0780 mov bx, 0x177c */
    TR(0x00783); VH(0x00783); PUSH(CS_); PUSH(0x0788); CS_ = SEG(0x15b); goto L021ec; /* 0000:0783 lcall 0x15b, 0xc3c */
L00788:
    TR(0x00788); CYC(24); CX = 0x0; /* 0000:0788 mov cx, 0 */
    TR(0x0078b); if (!ZF) goto L0078e; /* 0000:078b jne 0x78e */
    TR(0x0078d); CYC(4); CX--; /* 0000:078d dec cx */
L0078e:
    TR(0x0078e); CYC(16); CX |= DX; /* 0000:078e or cx, dx */
    TR(0x00790); { uint16_t a_ = CX, b_ = CX; unsigned r_ = (unsigned)(a_ & b_);   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0790 and cx, cx */
L00792:
    TR(0x00792); CYC(12); if (!ZF) goto L00797; /* 0000:0792 jne 0x797 */
L00794:
    TR(0x00794); CYC(15); goto L007ae; /* 0000:0794 jmp 0x7ae */
L00797:
    TR(0x00797); CYC(80); AX = RW(DS_, 0x1688); /* 0000:0797 mov ax, word ptr [0x1688] */
    TR(0x0079a); AX--; /* 0000:079a dec ax */
    TR(0x0079b); WW(DS_, 0x1688, AX); /* 0000:079b mov word ptr [0x1688], ax */
    TR(0x0079e); /* 0000:079e cmp word ptr [0x1688], 1 */
    TR(0x007a3); if ((int16_t)RW(DS_, 0x1688) < (int16_t)0x1) goto L007a8; /* 0000:07a3 jl 0x7a8 */
    TR(0x007a5); CYC(15); goto L007ae; /* 0000:07a5 jmp 0x7ae */
L007a8:
    TR(0x007a8); CYC(24); WW(DS_, 0x1688, 0x1); /* 0000:07a8 mov word ptr [0x1688], 1 */
L007ae:
    TR(0x007ae); CYC(24); BX = 0x1782; /* 0000:07ae mov bx, 0x1782 */
    TR(0x007b1); AX = 0x169e; /* 0000:07b1 mov ax, 0x169e */
L007b4:
    TR(0x007b4); CYC(20); VH(0x007b4); PUSH(CS_); PUSH(0x07b9); CS_ = SEG(0x15b); goto L021ec; /* 0000:07b4 lcall 0x15b, 0xc3c */
L007b9:
    TR(0x007b9); CYC(24); DX = 0x0; /* 0000:07b9 mov dx, 0 */
    TR(0x007bc); if (!ZF) goto L007bf; /* 0000:07bc jne 0x7bf */
    TR(0x007be); CYC(4); DX--; /* 0000:07be dec dx */
L007bf:
    TR(0x007bf); CYC(32); BX = 0x1788; /* 0000:07bf mov bx, 0x1788 */
    TR(0x007c2); VH(0x007c2); PUSH(CS_); PUSH(0x07c7); CS_ = SEG(0x15b); goto L021ec; /* 0000:07c2 lcall 0x15b, 0xc3c */
L007c7:
    TR(0x007c7); CYC(24); CX = 0x0; /* 0000:07c7 mov cx, 0 */
    TR(0x007ca); if (!ZF) goto L007cd; /* 0000:07ca jne 0x7cd */
L007cc:
    TR(0x007cc); CYC(4); CX--; /* 0000:07cc dec cx */
L007cd:
    TR(0x007cd); CYC(28); CX |= DX; /* 0000:07cd or cx, dx */
    TR(0x007cf); CX &= CX; /* 0000:07cf and cx, cx */
    TR(0x007d1); if ((uint16_t)CX != 0) goto L007d6; /* 0000:07d1 jne 0x7d6 */
L007d3:
    TR(0x007d3); CYC(15); goto L007ed; /* 0000:07d3 jmp 0x7ed */
L007d6:
    TR(0x007d6); CYC(80); AX = RW(DS_, 0x1688); /* 0000:07d6 mov ax, word ptr [0x1688] */
    TR(0x007d9); AX++; /* 0000:07d9 inc ax */
    TR(0x007da); WW(DS_, 0x1688, AX); /* 0000:07da mov word ptr [0x1688], ax */
    TR(0x007dd); /* 0000:07dd cmp word ptr [0x1688], 3 */
    TR(0x007e2); if ((int16_t)RW(DS_, 0x1688) > (int16_t)0x3) goto L007e7; /* 0000:07e2 jg 0x7e7 */
L007e4:
    TR(0x007e4); CYC(15); goto L007ed; /* 0000:07e4 jmp 0x7ed */
L007e7:
    TR(0x007e7); CYC(24); WW(DS_, 0x1688, 0x3); /* 0000:07e7 mov word ptr [0x1688], 3 */
L007ed:
    TR(0x007ed); CYC(32); BX = 0x1b; /* 0000:07ed mov bx, 0x1b */
    TR(0x007f0); VH(0x007f0); PUSH(CS_); PUSH(0x07f5); CS_ = SEG(0x15b); goto L02aca; /* 0000:07f0 lcall 0x15b, 0x151a */
L007f5:
    TR(0x007f5); CYC(16); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:07f5 xchg bx, ax */
    TR(0x007f6); BX = 0x169e; /* 0000:07f6 mov bx, 0x169e */
L007f9:
    TR(0x007f9); CYC(20); VH(0x007f9); PUSH(CS_); PUSH(0x07fe); CS_ = SEG(0x15b); goto L021ec; /* 0000:07f9 lcall 0x15b, 0xc3c */
L007fe:
    TR(0x007fe); CYC(12); if (!ZF) goto L00803; /* 0000:07fe jne 0x803 */
    TR(0x00800); CYC(15); goto L0147f; /* 0000:0800 jmp 0x147f */
L00803:
    TR(0x00803); CYC(18); AX = RW(DS_, 0x1688); /* 0000:0803 mov ax, word ptr [0x1688] */
L00806:
    TR(0x00806); CYC(17); { uint16_t a_ = AX, b_ = RW(DS_, 0x1686); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0806 cmp ax, word ptr [0x1686] */
L0080a:
    TR(0x0080a); CYC(12); if (!ZF) goto L0080f; /* 0000:080a jne 0x80f */
L0080c:
    TR(0x0080c); CYC(15); goto L008cf; /* 0000:080c jmp 0x8cf */
L0080f:
    TR(0x0080f); CYC(40); { uint16_t a_ = RW(DS_, 0x1686), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:080f cmp word ptr [0x1686], 1 */
    TR(0x00814); if (ZF) goto L00819; /* 0000:0814 je 0x819 */
L00816:
    TR(0x00816); CYC(15); goto L0082f; /* 0000:0816 jmp 0x82f */
L00819:
    TR(0x00819); CYC(44); BX = 0x1e; /* 0000:0819 mov bx, 0x1e */
    TR(0x0081c); DX = 0xb0; /* 0000:081c mov dx, 0xb0 */
    TR(0x0081f); VH(0x0081f); PUSH(CS_); PUSH(0x0824); CS_ = SEG(0x15b); goto L02f5c; /* 0000:081f lcall 0x15b, 0x19ac */
L00824:
    TR(0x00824); CYC(44); BX = 0x8b2; /* 0000:0824 mov bx, 0x8b2 */
    TR(0x00827); DX = 0xffff; /* 0000:0827 mov dx, 0xffff */
    TR(0x0082a); VH(0x0082a); PUSH(CS_); PUSH(0x082f); CS_ = SEG(0x15b); goto L02f65; /* 0000:082a lcall 0x15b, 0x19b5 */
L0082f:
    TR(0x0082f); CYC(40); { uint16_t a_ = RW(DS_, 0x1686), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:082f cmp word ptr [0x1686], 2 */
    TR(0x00834); if (ZF) goto L00839; /* 0000:0834 je 0x839 */
L00836:
    TR(0x00836); CYC(15); goto L0084f; /* 0000:0836 jmp 0x84f */
L00839:
    TR(0x00839); CYC(44); BX = 0x78; /* 0000:0839 mov bx, 0x78 */
    TR(0x0083c); DX = 0xb0; /* 0000:083c mov dx, 0xb0 */
    TR(0x0083f); VH(0x0083f); PUSH(CS_); PUSH(0x0844); CS_ = SEG(0x15b); goto L02f5c; /* 0000:083f lcall 0x15b, 0x19ac */
L00844:
    TR(0x00844); CYC(44); BX = 0x8b2; /* 0000:0844 mov bx, 0x8b2 */
    TR(0x00847); DX = 0xffff; /* 0000:0847 mov dx, 0xffff */
    TR(0x0084a); VH(0x0084a); PUSH(CS_); PUSH(0x084f); CS_ = SEG(0x15b); goto L02f65; /* 0000:084a lcall 0x15b, 0x19b5 */
L0084f:
    TR(0x0084f); CYC(40); { uint16_t a_ = RW(DS_, 0x1686), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:084f cmp word ptr [0x1686], 3 */
    TR(0x00854); if (ZF) goto L00859; /* 0000:0854 je 0x859 */
L00856:
    TR(0x00856); CYC(15); goto L0086f; /* 0000:0856 jmp 0x86f */
L00859:
    TR(0x00859); CYC(44); BX = 0xd2; /* 0000:0859 mov bx, 0xd2 */
    TR(0x0085c); DX = 0xb0; /* 0000:085c mov dx, 0xb0 */
    TR(0x0085f); VH(0x0085f); PUSH(CS_); PUSH(0x0864); CS_ = SEG(0x15b); goto L02f5c; /* 0000:085f lcall 0x15b, 0x19ac */
L00864:
    TR(0x00864); CYC(44); BX = 0x8b2; /* 0000:0864 mov bx, 0x8b2 */
    TR(0x00867); DX = 0xffff; /* 0000:0867 mov dx, 0xffff */
    TR(0x0086a); VH(0x0086a); PUSH(CS_); PUSH(0x086f); CS_ = SEG(0x15b); goto L02f65; /* 0000:086a lcall 0x15b, 0x19b5 */
L0086f:
    TR(0x0086f); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:086f cmp word ptr [0x1688], 1 */
    TR(0x00874); if (ZF) goto L00879; /* 0000:0874 je 0x879 */
L00876:
    TR(0x00876); CYC(15); goto L0088f; /* 0000:0876 jmp 0x88f */
L00879:
    TR(0x00879); CYC(44); BX = 0x1e; /* 0000:0879 mov bx, 0x1e */
    TR(0x0087c); DX = 0xb0; /* 0000:087c mov dx, 0xb0 */
    TR(0x0087f); VH(0x0087f); PUSH(CS_); PUSH(0x0884); CS_ = SEG(0x15b); goto L02f5c; /* 0000:087f lcall 0x15b, 0x19ac */
L00884:
    TR(0x00884); CYC(44); BX = 0x8b2; /* 0000:0884 mov bx, 0x8b2 */
    TR(0x00887); DX = 0xffff; /* 0000:0887 mov dx, 0xffff */
    TR(0x0088a); VH(0x0088a); PUSH(CS_); PUSH(0x088f); CS_ = SEG(0x15b); goto L02f65; /* 0000:088a lcall 0x15b, 0x19b5 */
L0088f:
    TR(0x0088f); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:088f cmp word ptr [0x1688], 2 */
    TR(0x00894); if (ZF) goto L00899; /* 0000:0894 je 0x899 */
L00896:
    TR(0x00896); CYC(15); goto L008af; /* 0000:0896 jmp 0x8af */
L00899:
    TR(0x00899); CYC(44); BX = 0x78; /* 0000:0899 mov bx, 0x78 */
    TR(0x0089c); DX = 0xb0; /* 0000:089c mov dx, 0xb0 */
    TR(0x0089f); VH(0x0089f); PUSH(CS_); PUSH(0x08a4); CS_ = SEG(0x15b); goto L02f5c; /* 0000:089f lcall 0x15b, 0x19ac */
L008a4:
    TR(0x008a4); CYC(44); BX = 0x8b2; /* 0000:08a4 mov bx, 0x8b2 */
    TR(0x008a7); DX = 0xffff; /* 0000:08a7 mov dx, 0xffff */
    TR(0x008aa); VH(0x008aa); PUSH(CS_); PUSH(0x08af); CS_ = SEG(0x15b); goto L02f65; /* 0000:08aa lcall 0x15b, 0x19b5 */
L008af:
    TR(0x008af); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:08af cmp word ptr [0x1688], 3 */
    TR(0x008b4); if (ZF) goto L008b9; /* 0000:08b4 je 0x8b9 */
L008b6:
    TR(0x008b6); CYC(15); goto L008cf; /* 0000:08b6 jmp 0x8cf */
L008b9:
    TR(0x008b9); CYC(44); BX = 0xd2; /* 0000:08b9 mov bx, 0xd2 */
    TR(0x008bc); DX = 0xb0; /* 0000:08bc mov dx, 0xb0 */
    TR(0x008bf); VH(0x008bf); PUSH(CS_); PUSH(0x08c4); CS_ = SEG(0x15b); goto L02f5c; /* 0000:08bf lcall 0x15b, 0x19ac */
L008c4:
    TR(0x008c4); CYC(44); BX = 0x8b2; /* 0000:08c4 mov bx, 0x8b2 */
    TR(0x008c7); DX = 0xffff; /* 0000:08c7 mov dx, 0xffff */
    TR(0x008ca); VH(0x008ca); PUSH(CS_); PUSH(0x08cf); CS_ = SEG(0x15b); goto L02f65; /* 0000:08ca lcall 0x15b, 0x19b5 */
L008cf:
    TR(0x008cf); CYC(18); AX = RW(DS_, 0x1688); /* 0000:08cf mov ax, word ptr [0x1688] */
L008d2:
    TR(0x008d2); CYC(18); WW(DS_, 0x1686, AX); /* 0000:08d2 mov word ptr [0x1686], ax */
L008d5:
    TR(0x008d5); CYC(18); AX = RW(DS_, 0x168a); /* 0000:08d5 mov ax, word ptr [0x168a] */
L008d8:
    TR(0x008d8); CYC(4); AX--; /* 0000:08d8 dec ax */
L008d9:
    TR(0x008d9); CYC(18); WW(DS_, 0x168a, AX); /* 0000:08d9 mov word ptr [0x168a], ax */
L008dc:
    TR(0x008dc); CYC(28); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:08dc cmp word ptr [0x168a], 2 */
L008e1:
    TR(0x008e1); CYC(12); if (SF != OF) goto L008e6; /* 0000:08e1 jl 0x8e6 */
L008e3:
    TR(0x008e3); CYC(15); goto L001e0; /* 0000:08e3 jmp 0x1e0 */
L008e6:
    TR(0x008e6); CYC(87); AX = RW(DS_, 0x1682); /* 0000:08e6 mov ax, word ptr [0x1682] */
    TR(0x008e9); AX++; /* 0000:08e9 inc ax */
    TR(0x008ea); WW(DS_, 0x1682, AX); /* 0000:08ea mov word ptr [0x1682], ax */
    TR(0x008ed); AX = RW(DS_, 0x1684); /* 0000:08ed mov ax, word ptr [0x1684] */
    TR(0x008f0); /* 0000:08f0 cmp ax, word ptr [0x1682] */
    TR(0x008f4); if ((int16_t)AX > (int16_t)RW(DS_, 0x1682)) goto L008f9; /* 0000:08f4 jg 0x8f9 */
L008f6:
    TR(0x008f6); CYC(15); goto L00907; /* 0000:08f6 jmp 0x907 */
L008f9:
    TR(0x008f9); CYC(38); BX = RW(DS_, 0x1680); /* 0000:08f9 mov bx, word ptr [0x1680] */
    TR(0x008fd); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:08fd and bx, bx */
    TR(0x008ff); if (ZF) goto L00904; /* 0000:08ff je 0x904 */
L00901:
    TR(0x00901); CYC(15); goto L00a1b; /* 0000:0901 jmp 0xa1b */
L00904:
    TR(0x00904); CYC(15); goto L009dc; /* 0000:0904 jmp 0x9dc */
L00907:
    TR(0x00907); CYC(38); BX = RW(DS_, 0x1680); /* 0000:0907 mov bx, word ptr [0x1680] */
    TR(0x0090b); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:090b and bx, bx */
    TR(0x0090d); if (!ZF) goto L00912; /* 0000:090d jne 0x912 */
L0090f:
    TR(0x0090f); CYC(15); goto L0093b; /* 0000:090f jmp 0x93b */
L00912:
    TR(0x00912); CYC(20); VH(0x00912); PUSH(CS_); PUSH(0x0917); CS_ = SEG(0x15b); goto L03080; /* 0000:0912 lcall 0x15b, 0x1ad0 */
L00917:
    TR(0x00917); CYC(32); DI = 0x178e; /* 0000:0917 mov di, 0x178e */
    TR(0x0091a); VH(0x0091a); PUSH(CS_); PUSH(0x091f); CS_ = SEG(0x15b); goto L02987; /* 0000:091a lcall 0x15b, 0x13d7 */
L0091f:
    TR(0x0091f); CYC(32); BX = 0xaa; /* 0000:091f mov bx, 0xaa */
    TR(0x00922); VH(0x00922); PUSH(CS_); PUSH(0x0927); CS_ = SEG(0x15b); goto L02e27; /* 0000:0922 lcall 0x15b, 0x1877 */
L00927:
    TR(0x00927); CYC(32); DI = 0x1792; /* 0000:0927 mov di, 0x1792 */
    TR(0x0092a); VH(0x0092a); PUSH(CS_); PUSH(0x092f); CS_ = SEG(0x15b); goto L0284f; /* 0000:092a lcall 0x15b, 0x129f */
L0092f:
    TR(0x0092f); CYC(20); VH(0x0092f); PUSH(CS_); PUSH(0x0934); CS_ = SEG(0x15b); goto L03a3a; /* 0000:092f lcall 0x15b, 0x248a */
L00934:
    TR(0x00934); CYC(37); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0934 xchg bx, ax */
    TR(0x00935); WW(DS_, 0x1684, AX); /* 0000:0935 mov word ptr [0x1684], ax */
    TR(0x00938); goto L009ad; /* 0000:0938 jmp 0x9ad */
L0093b:
    TR(0x0093b); CYC(47); AX = RW(DS_, 0x168c); /* 0000:093b mov ax, word ptr [0x168c] */
    TR(0x0093e); { uint16_t a_ = AX, b_ = RW(DS_, 0x168e); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:093e cmp ax, word ptr [0x168e] */
    TR(0x00942); if (!ZF && SF == OF) goto L00947; /* 0000:0942 jg 0x947 */
L00944:
    TR(0x00944); CYC(15); goto L00954; /* 0000:0944 jmp 0x954 */
L00947:
    TR(0x00947); CYC(23); PUSH(0x094a); goto L00a62; /* 0000:0947 call 0xa62 */
L0094a:
    TR(0x0094a); CYC(55); AX = RW(DS_, 0x168e); /* 0000:094a mov ax, word ptr [0x168e] */
    TR(0x0094d); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:094d inc ax */
    TR(0x0094e); WW(DS_, 0x168e, AX); /* 0000:094e mov word ptr [0x168e], ax */
    TR(0x00951); goto L009ad; /* 0000:0951 jmp 0x9ad */
L00954:
    TR(0x00954); CYC(128); WW(DS_, 0x168e, 0x0); /* 0000:0954 mov word ptr [0x168e], 0 */
    TR(0x0095a); WW(DS_, 0x1684, 0x1e); /* 0000:095a mov word ptr [0x1684], 0x1e */
    TR(0x00960); AX = RW(DS_, 0x1690); /* 0000:0960 mov ax, word ptr [0x1690] */
    TR(0x00963); AX++; /* 0000:0963 inc ax */
    TR(0x00964); WW(DS_, 0x1690, AX); /* 0000:0964 mov word ptr [0x1690], ax */
    TR(0x00967); { uint16_t a_ = RW(DS_, 0x1690), b_ = 0xf; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0967 cmp word ptr [0x1690], 0xf */
    TR(0x0096c); if (ZF) goto L00971; /* 0000:096c je 0x971 */
L0096e:
    TR(0x0096e); CYC(15); goto L009ad; /* 0000:096e jmp 0x9ad */
L00971:
    TR(0x00971); CYC(96); WW(DS_, 0x1690, 0x1); /* 0000:0971 mov word ptr [0x1690], 1 */
    TR(0x00977); AX = RW(DS_, 0x168c); /* 0000:0977 mov ax, word ptr [0x168c] */
    TR(0x0097a); AX++; /* 0000:097a inc ax */
    TR(0x0097b); WW(DS_, 0x168c, AX); /* 0000:097b mov word ptr [0x168c], ax */
    TR(0x0097e); BX = 0x1; /* 0000:097e mov bx, 1 */
    TR(0x00981); VH(0x00981); PUSH(CS_); PUSH(0x0986); CS_ = SEG(0x15b); goto L02217; /* 0000:0981 lcall 0x15b, 0xc67 */
L00986:
    TR(0x00986); CYC(32); BX = 0x14; /* 0000:0986 mov bx, 0x14 */
    TR(0x00989); VH(0x00989); PUSH(CS_); PUSH(0x098e); CS_ = SEG(0x15b); goto L02231; /* 0000:0989 lcall 0x15b, 0xc81 */
L0098e:
    TR(0x0098e); CYC(20); VH(0x0098e); PUSH(CS_); PUSH(0x0993); CS_ = SEG(0x15b); goto L03bf1; /* 0000:098e lcall 0x15b, 0x2641 */
L00993:
    TR(0x00993); CYC(32); BX = 0x1704; /* 0000:0993 mov bx, 0x1704 */
    TR(0x00996); VH(0x00996); PUSH(CS_); PUSH(0x099b); CS_ = SEG(0x15b); goto L036b1; /* 0000:0996 lcall 0x15b, 0x2101 */
L0099b:
    TR(0x0099b); CYC(32); BX = 0x170e; /* 0000:099b mov bx, 0x170e */
    TR(0x0099e); VH(0x0099e); PUSH(CS_); PUSH(0x09a3); CS_ = SEG(0x15b); goto L037c3; /* 0000:099e lcall 0x15b, 0x2213 */
L009a3:
    TR(0x009a3); CYC(42); BX = RW(DS_, 0x168c); /* 0000:09a3 mov bx, word ptr [0x168c] */
    TR(0x009a7); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:09a7 inc bx */
    TR(0x009a8); VH(0x009a8); PUSH(CS_); PUSH(0x09ad); CS_ = SEG(0x15b); goto L036ac; /* 0000:09a8 lcall 0x15b, 0x20fc */
L009ad:
    TR(0x009ad); CYC(80); WW(DS_, 0x1682, 0x1); /* 0000:09ad mov word ptr [0x1682], 1 */
    TR(0x009b3); BX = RW(DS_, 0xba4); /* 0000:09b3 mov bx, word ptr [0xba4] */
    TR(0x009b7); DX = RW(DS_, 0xbdc); /* 0000:09b7 mov dx, word ptr [0xbdc] */
    TR(0x009bb); VH(0x009bb); PUSH(CS_); PUSH(0x09c0); CS_ = SEG(0x15b); goto L02f5c; /* 0000:09bb lcall 0x15b, 0x19ac */
L009c0:
    TR(0x009c0); CYC(44); BX = 0xa44; /* 0000:09c0 mov bx, 0xa44 */
    TR(0x009c3); DX = 0xffff; /* 0000:09c3 mov dx, 0xffff */
    TR(0x009c6); VH(0x009c6); PUSH(CS_); PUSH(0x09cb); CS_ = SEG(0x15b); goto L02f65; /* 0000:09c6 lcall 0x15b, 0x19b5 */
L009cb:
    TR(0x009cb); CYC(62); WW(DS_, 0xc4c, 0x1); /* 0000:09cb mov word ptr [0xc4c], 1 */
    TR(0x009d1); BX = RW(DS_, 0x1680); /* 0000:09d1 mov bx, word ptr [0x1680] */
    TR(0x009d5); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:09d5 and bx, bx */
    TR(0x009d7); if (ZF) goto L009dc; /* 0000:09d7 je 0x9dc */
L009d9:
    TR(0x009d9); CYC(15); goto L00a1b; /* 0000:09d9 jmp 0xa1b */
L009dc:
    TR(0x009dc); CYC(40); { uint16_t a_ = RW(DS_, 0xc80), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:09dc cmp word ptr [0xc80], 1 */
    TR(0x009e1); if (ZF) goto L009e6; /* 0000:09e1 je 0x9e6 */
L009e3:
    TR(0x009e3); CYC(15); goto L00a1b; /* 0000:09e3 jmp 0xa1b */
L009e6:
    TR(0x009e6); CYC(72); AX = RW(DS_, 0x1694); /* 0000:09e6 mov ax, word ptr [0x1694] */
    TR(0x009e9); AX++; /* 0000:09e9 inc ax */
    TR(0x009ea); WW(DS_, 0x1694, AX); /* 0000:09ea mov word ptr [0x1694], ax */
    TR(0x009ed); BX = 0x1; /* 0000:09ed mov bx, 1 */
    TR(0x009f0); VH(0x009f0); PUSH(CS_); PUSH(0x09f5); CS_ = SEG(0x15b); goto L02217; /* 0000:09f0 lcall 0x15b, 0xc67 */
L009f5:
    TR(0x009f5); CYC(32); BX = 0x1e; /* 0000:09f5 mov bx, 0x1e */
    TR(0x009f8); VH(0x009f8); PUSH(CS_); PUSH(0x09fd); CS_ = SEG(0x15b); goto L02231; /* 0000:09f8 lcall 0x15b, 0xc81 */
L009fd:
    TR(0x009fd); CYC(20); VH(0x009fd); PUSH(CS_); PUSH(0x0a02); CS_ = SEG(0x15b); goto L03bf1; /* 0000:09fd lcall 0x15b, 0x2641 */
L00a02:
    TR(0x00a02); CYC(32); BX = 0x1796; /* 0000:0a02 mov bx, 0x1796 */
    TR(0x00a05); VH(0x00a05); PUSH(CS_); PUSH(0x0a0a); CS_ = SEG(0x15b); goto L036b1; /* 0000:0a05 lcall 0x15b, 0x2101 */
L00a0a:
    TR(0x00a0a); CYC(32); BX = 0x17a2; /* 0000:0a0a mov bx, 0x17a2 */
    TR(0x00a0d); VH(0x00a0d); PUSH(CS_); PUSH(0x0a12); CS_ = SEG(0x15b); goto L037c3; /* 0000:0a0d lcall 0x15b, 0x2213 */
L00a12:
    TR(0x00a12); CYC(38); BX = RW(DS_, 0x1694); /* 0000:0a12 mov bx, word ptr [0x1694] */
    TR(0x00a16); VH(0x00a16); PUSH(CS_); PUSH(0x0a1b); CS_ = SEG(0x15b); goto L036ac; /* 0000:0a16 lcall 0x15b, 0x20fc */
L00a1b:
    TR(0x00a1b); CYC(20); VH(0x00a1b); PUSH(CS_); PUSH(0x0a20); CS_ = SEG(0x15b); goto L03080; /* 0000:0a1b lcall 0x15b, 0x1ad0 */
L00a20:
    TR(0x00a20); CYC(32); DI = 0x17aa; /* 0000:0a20 mov di, 0x17aa */
    TR(0x00a23); VH(0x00a23); PUSH(CS_); PUSH(0x0a28); CS_ = SEG(0x15b); goto L02987; /* 0000:0a23 lcall 0x15b, 0x13d7 */
L00a28:
    TR(0x00a28); CYC(32); BX = 0xaa; /* 0000:0a28 mov bx, 0xaa */
    TR(0x00a2b); VH(0x00a2b); PUSH(CS_); PUSH(0x0a30); CS_ = SEG(0x15b); goto L02e27; /* 0000:0a2b lcall 0x15b, 0x1877 */
L00a30:
    TR(0x00a30); CYC(32); DI = 0x17ae; /* 0000:0a30 mov di, 0x17ae */
    TR(0x00a33); VH(0x00a33); PUSH(CS_); PUSH(0x0a38); CS_ = SEG(0x15b); goto L0284f; /* 0000:0a33 lcall 0x15b, 0x129f */
L00a38:
    TR(0x00a38); CYC(20); VH(0x00a38); PUSH(CS_); PUSH(0x0a3d); CS_ = SEG(0x15b); goto L03a3a; /* 0000:0a38 lcall 0x15b, 0x248a */
L00a3d:
    TR(0x00a3d); CYC(104); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0a3d xchg bx, ax */
    TR(0x00a3e); WW(DS_, 0x168a, AX); /* 0000:0a3e mov word ptr [0x168a], ax */
    TR(0x00a41); DI = RW(DS_, 0x168a); /* 0000:0a41 mov di, word ptr [0x168a] */
    TR(0x00a45); { uint16_t a_ = DI; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DI = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 0000:0a45 shl di, 1 */
    TR(0x00a47); BX = RW(DS_, (uint16_t)(DI + 0xc82)); /* 0000:0a47 mov bx, word ptr [di + 0xc82] */
    TR(0x00a4b); DX = RW(DS_, (uint16_t)(DI + 0xc98)); /* 0000:0a4b mov dx, word ptr [di + 0xc98] */
    TR(0x00a4f); VH(0x00a4f); PUSH(CS_); PUSH(0x0a54); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0a4f lcall 0x15b, 0x19ac */
L00a54:
    TR(0x00a54); CYC(44); BX = 0xb5c; /* 0000:0a54 mov bx, 0xb5c */
    TR(0x00a57); DX = 0xffff; /* 0000:0a57 mov dx, 0xffff */
    TR(0x00a5a); VH(0x00a5a); PUSH(CS_); PUSH(0x0a5f); CS_ = SEG(0x15b); goto L02f65; /* 0000:0a5a lcall 0x15b, 0x19b5 */
L00a5f:
    TR(0x00a5f); CYC(15); goto L001da; /* 0000:0a5f jmp 0x1da */

/* ---- f_0000_0a62 */
L00a62:
    TR(0x00a62); CYC(20); VH(0x00a62); PUSH(CS_); PUSH(0x0a67); CS_ = SEG(0x15b); goto L03080; /* 0000:0a62 lcall 0x15b, 0x1ad0 */
L00a67:
    TR(0x00a67); CYC(32); DI = 0x17b2; /* 0000:0a67 mov di, 0x17b2 */
    TR(0x00a6a); VH(0x00a6a); PUSH(CS_); PUSH(0x0a6f); CS_ = SEG(0x15b); goto L02987; /* 0000:0a6a lcall 0x15b, 0x13d7 */
L00a6f:
    TR(0x00a6f); CYC(32); BX = 0xaa; /* 0000:0a6f mov bx, 0xaa */
    TR(0x00a72); VH(0x00a72); PUSH(CS_); PUSH(0x0a77); CS_ = SEG(0x15b); goto L02e27; /* 0000:0a72 lcall 0x15b, 0x1877 */
L00a77:
    TR(0x00a77); CYC(32); DI = 0x17b6; /* 0000:0a77 mov di, 0x17b6 */
    TR(0x00a7a); VH(0x00a7a); PUSH(CS_); PUSH(0x0a7f); CS_ = SEG(0x15b); goto L0284f; /* 0000:0a7a lcall 0x15b, 0x129f */
L00a7f:
    TR(0x00a7f); CYC(20); VH(0x00a7f); PUSH(CS_); PUSH(0x0a84); CS_ = SEG(0x15b); goto L03a3a; /* 0000:0a7f lcall 0x15b, 0x248a */
L00a84:
    TR(0x00a84); CYC(74); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0a84 xchg bx, ax */
    TR(0x00a85); WW(DS_, 0x1684, AX); /* 0000:0a85 mov word ptr [0x1684], ax */
    TR(0x00a88); { uint16_t a_ = RW(DS_, 0x1684), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0a88 cmp word ptr [0x1684], 9 */
    TR(0x00a8d); BX = 0x0; /* 0000:0a8d mov bx, 0 */
    TR(0x00a90); if (!ZF) goto L00a93; /* 0000:0a90 jne 0xa93 */
    TR(0x00a92); CYC(4); BX--; /* 0000:0a92 dec bx */
L00a93:
    TR(0x00a93); CYC(52); { uint16_t a_ = RW(DS_, 0x1684), b_ = 0x11; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0a93 cmp word ptr [0x1684], 0x11 */
    TR(0x00a98); DX = 0x0; /* 0000:0a98 mov dx, 0 */
    TR(0x00a9b); if (!ZF) goto L00a9e; /* 0000:0a9b jne 0xa9e */
    TR(0x00a9d); CYC(4); DX--; /* 0000:0a9d dec dx */
L00a9e:
    TR(0x00a9e); CYC(60); DX |= BX; /* 0000:0a9e or dx, bx */
    TR(0x00aa0); { uint16_t a_ = RW(DS_, 0x1684), b_ = 0x17; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0aa0 cmp word ptr [0x1684], 0x17 */
    TR(0x00aa5); BX = 0x0; /* 0000:0aa5 mov bx, 0 */
    TR(0x00aa8); if (!ZF) goto L00aab; /* 0000:0aa8 jne 0xaab */
    TR(0x00aaa); CYC(4); BX--; /* 0000:0aaa dec bx */
L00aab:
    TR(0x00aab); CYC(60); BX |= DX; /* 0000:0aab or bx, dx */
    TR(0x00aad); { uint16_t a_ = RW(DS_, 0x1684), b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0aad cmp word ptr [0x1684], 7 */
    TR(0x00ab2); DX = 0x0; /* 0000:0ab2 mov dx, 0 */
    TR(0x00ab5); if (!ZF) goto L00ab8; /* 0000:0ab5 jne 0xab8 */
    TR(0x00ab7); CYC(4); DX--; /* 0000:0ab7 dec dx */
L00ab8:
    TR(0x00ab8); CYC(60); DX |= BX; /* 0000:0ab8 or dx, bx */
    TR(0x00aba); { uint16_t a_ = RW(DS_, 0x1684), b_ = 0xf; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0aba cmp word ptr [0x1684], 0xf */
    TR(0x00abf); BX = 0x0; /* 0000:0abf mov bx, 0 */
    TR(0x00ac2); if (!ZF) goto L00ac5; /* 0000:0ac2 jne 0xac5 */
    TR(0x00ac4); CYC(4); BX--; /* 0000:0ac4 dec bx */
L00ac5:
    TR(0x00ac5); CYC(28); BX |= DX; /* 0000:0ac5 or bx, dx */
    TR(0x00ac7); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0ac7 and bx, bx */
    TR(0x00ac9); if (!ZF) goto L00a62; /* 0000:0ac9 jne 0xa62 */
    TR(0x00acb); CYC(20); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0acb ret  */
L00acc:
    TR(0x00acc); CYC(27); AX = 0x1; /* 0000:0acc mov ax, 1 */
    TR(0x00acf); goto L00b07; /* 0000:0acf jmp 0xb07 */
L00ad2:
    TR(0x00ad2); CYC(20); VH(0x00ad2); PUSH(CS_); PUSH(0x0ad7); CS_ = SEG(0x15b); goto L02aad; /* 0000:0ad2 lcall 0x15b, 0x14fd */
L00ad7:
    TR(0x00ad7); CYC(12); DX = 0x169e; /* 0000:0ad7 mov dx, 0x169e */
L00ada:
    TR(0x00ada); CYC(20); VH(0x00ada); PUSH(CS_); PUSH(0x0adf); CS_ = SEG(0x15b); goto L0217c; /* 0000:0ada lcall 0x15b, 0xbcc */
L00adf:
    TR(0x00adf); CYC(4); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:0adf xchg dx, ax */
L00ae0:
    TR(0x00ae0); CYC(12); BX = 0x17ba; /* 0000:0ae0 mov bx, 0x17ba */
L00ae3:
    TR(0x00ae3); CYC(20); VH(0x00ae3); PUSH(CS_); PUSH(0x0ae8); CS_ = SEG(0x15b); goto L021ec; /* 0000:0ae3 lcall 0x15b, 0xc3c */
L00ae8:
    TR(0x00ae8); CYC(12); if (!ZF) goto L00aed; /* 0000:0ae8 jne 0xaed */
L00aea:
    TR(0x00aea); CYC(15); goto L00b9e; /* 0000:0aea jmp 0xb9e */
L00aed:
    TR(0x00aed); CYC(12); BX = 0x1b; /* 0000:0aed mov bx, 0x1b */
L00af0:
    TR(0x00af0); CYC(20); VH(0x00af0); PUSH(CS_); PUSH(0x0af5); CS_ = SEG(0x15b); goto L02aca; /* 0000:0af0 lcall 0x15b, 0x151a */
L00af5:
    TR(0x00af5); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0af5 xchg bx, ax */
L00af6:
    TR(0x00af6); CYC(12); BX = 0x169e; /* 0000:0af6 mov bx, 0x169e */
L00af9:
    TR(0x00af9); CYC(20); VH(0x00af9); PUSH(CS_); PUSH(0x0afe); CS_ = SEG(0x15b); goto L021ec; /* 0000:0af9 lcall 0x15b, 0xc3c */
L00afe:
    TR(0x00afe); CYC(12); if (!ZF) goto L00b03; /* 0000:0afe jne 0xb03 */
    TR(0x00b00); CYC(15); goto L0147f; /* 0000:0b00 jmp 0x147f */
L00b03:
    TR(0x00b03); CYC(18); AX = RW(DS_, 0x16a2); /* 0000:0b03 mov ax, word ptr [0x16a2] */
L00b06:
    TR(0x00b06); CYC(4); AX++; /* 0000:0b06 inc ax */
L00b07:
    TR(0x00b07); CYC(18); WW(DS_, 0x16a2, AX); /* 0000:0b07 mov word ptr [0x16a2], ax */
L00b0a:
    TR(0x00b0a); CYC(28); { uint16_t a_ = RW(DS_, 0x16a2), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0b0a cmp word ptr [0x16a2], 3 */
L00b0f:
    TR(0x00b0f); CYC(12); if (ZF || SF != OF) goto L00ad2; /* 0000:0b0f jle 0xad2 */
L00b11:
    TR(0x00b11); CYC(28); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x17; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b11 cmp word ptr [0x168a], 0x17 */
L00b16:
    TR(0x00b16); CYC(24); BX = 0x0; /* 0000:0b16 mov bx, 0 */
    TR(0x00b19); if (!ZF) goto L00b1c; /* 0000:0b19 jne 0xb1c */
L00b1b:
    TR(0x00b1b); CYC(4); BX--; /* 0000:0b1b dec bx */
L00b1c:
    TR(0x00b1c); CYC(18); DI = RW(DS_, 0x168a); /* 0000:0b1c mov di, word ptr [0x168a] */
L00b20:
    TR(0x00b20); CYC(8); DI <<= 1; /* 0000:0b20 shl di, 1 */
L00b22:
    TR(0x00b22); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b22 cmp word ptr [di + 0xc4a], 1 */
L00b27:
    TR(0x00b27); CYC(12); DX = 0x0; /* 0000:0b27 mov dx, 0 */
L00b2a:
    TR(0x00b2a); CYC(12); if (!ZF) goto L00b2d; /* 0000:0b2a jne 0xb2d */
L00b2c:
    TR(0x00b2c); CYC(4); DX--; /* 0000:0b2c dec dx */
L00b2d:
    TR(0x00b2d); CYC(16); DX &= BX; /* 0000:0b2d and dx, bx */
    TR(0x00b2f); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ & b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b2f and dx, dx */
L00b31:
    TR(0x00b31); CYC(12); if (!ZF) goto L00b36; /* 0000:0b31 jne 0xb36 */
L00b33:
    TR(0x00b33); CYC(15); goto L00b3f; /* 0000:0b33 jmp 0xb3f */
L00b36:
    TR(0x00b36); CYC(39); WW(DS_, 0x1688, 0x3); /* 0000:0b36 mov word ptr [0x1688], 3 */
    TR(0x00b3c); goto L00803; /* 0000:0b3c jmp 0x803 */
L00b3f:
    TR(0x00b3f); CYC(40); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x11; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b3f cmp word ptr [0x168a], 0x11 */
    TR(0x00b44); BX = 0x0; /* 0000:0b44 mov bx, 0 */
L00b47:
    TR(0x00b47); CYC(12); if (!ZF) goto L00b4a; /* 0000:0b47 jne 0xb4a */
L00b49:
    TR(0x00b49); CYC(4); BX--; /* 0000:0b49 dec bx */
L00b4a:
    TR(0x00b4a); CYC(18); DI = RW(DS_, 0x168a); /* 0000:0b4a mov di, word ptr [0x168a] */
L00b4e:
    TR(0x00b4e); CYC(8); DI <<= 1; /* 0000:0b4e shl di, 1 */
L00b50:
    TR(0x00b50); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b50 cmp word ptr [di + 0xc4a], 1 */
L00b55:
    TR(0x00b55); CYC(12); DX = 0x0; /* 0000:0b55 mov dx, 0 */
L00b58:
    TR(0x00b58); CYC(12); if (!ZF) goto L00b5b; /* 0000:0b58 jne 0xb5b */
L00b5a:
    TR(0x00b5a); CYC(4); DX--; /* 0000:0b5a dec dx */
L00b5b:
    TR(0x00b5b); CYC(8); DX &= BX; /* 0000:0b5b and dx, bx */
L00b5d:
    TR(0x00b5d); CYC(8); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ & b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b5d and dx, dx */
L00b5f:
    TR(0x00b5f); CYC(12); if (!ZF) goto L00b64; /* 0000:0b5f jne 0xb64 */
L00b61:
    TR(0x00b61); CYC(15); goto L00b6d; /* 0000:0b61 jmp 0xb6d */
L00b64:
    TR(0x00b64); CYC(39); WW(DS_, 0x1688, 0x2); /* 0000:0b64 mov word ptr [0x1688], 2 */
    TR(0x00b6a); goto L00803; /* 0000:0b6a jmp 0x803 */
L00b6d:
    TR(0x00b6d); CYC(28); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b6d cmp word ptr [0x168a], 9 */
L00b72:
    TR(0x00b72); CYC(24); BX = 0x0; /* 0000:0b72 mov bx, 0 */
    TR(0x00b75); if (!ZF) goto L00b78; /* 0000:0b75 jne 0xb78 */
L00b77:
    TR(0x00b77); CYC(4); BX--; /* 0000:0b77 dec bx */
L00b78:
    TR(0x00b78); CYC(18); DI = RW(DS_, 0x168a); /* 0000:0b78 mov di, word ptr [0x168a] */
L00b7c:
    TR(0x00b7c); CYC(8); DI <<= 1; /* 0000:0b7c shl di, 1 */
L00b7e:
    TR(0x00b7e); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0xc4a)), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b7e cmp word ptr [di + 0xc4a], 1 */
L00b83:
    TR(0x00b83); CYC(12); DX = 0x0; /* 0000:0b83 mov dx, 0 */
L00b86:
    TR(0x00b86); CYC(12); if (!ZF) goto L00b89; /* 0000:0b86 jne 0xb89 */
L00b88:
    TR(0x00b88); CYC(4); DX--; /* 0000:0b88 dec dx */
L00b89:
    TR(0x00b89); CYC(8); DX &= BX; /* 0000:0b89 and dx, bx */
L00b8b:
    TR(0x00b8b); CYC(8); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ & b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b8b and dx, dx */
L00b8d:
    TR(0x00b8d); CYC(12); if (!ZF) goto L00b92; /* 0000:0b8d jne 0xb92 */
L00b8f:
    TR(0x00b8f); CYC(15); goto L00b9b; /* 0000:0b8f jmp 0xb9b */
L00b92:
    TR(0x00b92); CYC(39); WW(DS_, 0x1688, 0x1); /* 0000:0b92 mov word ptr [0x1688], 1 */
    TR(0x00b98); goto L00803; /* 0000:0b98 jmp 0x803 */
L00b9b:
    TR(0x00b9b); CYC(15); goto L00803; /* 0000:0b9b jmp 0x803 */
L00b9e:
    TR(0x00b9e); CYC(27); AX = 0x1; /* 0000:0b9e mov ax, 1 */
    TR(0x00ba1); goto L00c67; /* 0000:0ba1 jmp 0xc67 */
L00ba4:
    TR(0x00ba4); CYC(66); DI = RW(DS_, 0x168a); /* 0000:0ba4 mov di, word ptr [0x168a] */
    TR(0x00ba8); DI <<= 1; /* 0000:0ba8 shl di, 1 */
    TR(0x00baa); /* 0000:0baa cmp word ptr [di + 0xc4a], 0 */
    TR(0x00baf); if (RW(DS_, (uint16_t)(DI + 0xc4a)) != 0x0) goto L00bb4; /* 0000:0baf jne 0xbb4 */
L00bb1:
    TR(0x00bb1); CYC(15); goto L00c57; /* 0000:0bb1 jmp 0xc57 */
L00bb4:
    TR(0x00bb4); CYC(174); DI = RW(DS_, 0x168a); /* 0000:0bb4 mov di, word ptr [0x168a] */
    TR(0x00bb8); DI <<= 1; /* 0000:0bb8 shl di, 1 */
    TR(0x00bba); AX = RW(DS_, (uint16_t)(DI + 0xba2)); /* 0000:0bba mov ax, word ptr [di + 0xba2] */
    TR(0x00bbe); WW(DS_, 0x1698, AX); /* 0000:0bbe mov word ptr [0x1698], ax */
    TR(0x00bc1); AX = RW(DS_, (uint16_t)(DI + 0xbda)); /* 0000:0bc1 mov ax, word ptr [di + 0xbda] */
    TR(0x00bc5); WW(DS_, 0x169a, AX); /* 0000:0bc5 mov word ptr [0x169a], ax */
    TR(0x00bc8); AX = RW(DS_, (uint16_t)(DI + 0xc12)); /* 0000:0bc8 mov ax, word ptr [di + 0xc12] */
    TR(0x00bcc); WW(DS_, 0x169c, AX); /* 0000:0bcc mov word ptr [0x169c], ax */
    TR(0x00bcf); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0bcf cmp word ptr [0x169c], 1 */
    TR(0x00bd4); if (ZF) goto L00bd9; /* 0000:0bd4 je 0xbd9 */
L00bd6:
    TR(0x00bd6); CYC(15); goto L00bf1; /* 0000:0bd6 jmp 0xbf1 */
L00bd9:
    TR(0x00bd9); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0bd9 mov bx, word ptr [0x1698] */
    TR(0x00bdd); DX = RW(DS_, 0x169a); /* 0000:0bdd mov dx, word ptr [0x169a] */
    TR(0x00be1); VH(0x00be1); PUSH(CS_); PUSH(0x0be6); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0be1 lcall 0x15b, 0x19ac */
L00be6:
    TR(0x00be6); CYC(44); BX = 0xa44; /* 0000:0be6 mov bx, 0xa44 */
    TR(0x00be9); DX = 0xffff; /* 0000:0be9 mov dx, 0xffff */
    TR(0x00bec); VH(0x00bec); PUSH(CS_); PUSH(0x0bf1); CS_ = SEG(0x15b); goto L02f65; /* 0000:0bec lcall 0x15b, 0x19b5 */
L00bf1:
    TR(0x00bf1); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0bf1 cmp word ptr [0x169c], 2 */
    TR(0x00bf6); if (ZF) goto L00bfb; /* 0000:0bf6 je 0xbfb */
L00bf8:
    TR(0x00bf8); CYC(15); goto L00c13; /* 0000:0bf8 jmp 0xc13 */
L00bfb:
    TR(0x00bfb); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0bfb mov bx, word ptr [0x1698] */
    TR(0x00bff); DX = RW(DS_, 0x169a); /* 0000:0bff mov dx, word ptr [0x169a] */
    TR(0x00c03); VH(0x00c03); PUSH(CS_); PUSH(0x0c08); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0c03 lcall 0x15b, 0x19ac */
L00c08:
    TR(0x00c08); CYC(44); BX = 0xa8a; /* 0000:0c08 mov bx, 0xa8a */
    TR(0x00c0b); DX = 0xffff; /* 0000:0c0b mov dx, 0xffff */
    TR(0x00c0e); VH(0x00c0e); PUSH(CS_); PUSH(0x0c13); CS_ = SEG(0x15b); goto L02f65; /* 0000:0c0e lcall 0x15b, 0x19b5 */
L00c13:
    TR(0x00c13); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0c13 cmp word ptr [0x169c], 3 */
    TR(0x00c18); if (ZF) goto L00c1d; /* 0000:0c18 je 0xc1d */
L00c1a:
    TR(0x00c1a); CYC(15); goto L00c35; /* 0000:0c1a jmp 0xc35 */
L00c1d:
    TR(0x00c1d); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0c1d mov bx, word ptr [0x1698] */
    TR(0x00c21); DX = RW(DS_, 0x169a); /* 0000:0c21 mov dx, word ptr [0x169a] */
    TR(0x00c25); VH(0x00c25); PUSH(CS_); PUSH(0x0c2a); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0c25 lcall 0x15b, 0x19ac */
L00c2a:
    TR(0x00c2a); CYC(44); BX = 0xad0; /* 0000:0c2a mov bx, 0xad0 */
    TR(0x00c2d); DX = 0xffff; /* 0000:0c2d mov dx, 0xffff */
    TR(0x00c30); VH(0x00c30); PUSH(CS_); PUSH(0x0c35); CS_ = SEG(0x15b); goto L02f65; /* 0000:0c30 lcall 0x15b, 0x19b5 */
L00c35:
    TR(0x00c35); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0c35 cmp word ptr [0x169c], 4 */
    TR(0x00c3a); if (ZF) goto L00c3f; /* 0000:0c3a je 0xc3f */
L00c3c:
    TR(0x00c3c); CYC(15); goto L00c57; /* 0000:0c3c jmp 0xc57 */
L00c3f:
    TR(0x00c3f); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0c3f mov bx, word ptr [0x1698] */
    TR(0x00c43); DX = RW(DS_, 0x169a); /* 0000:0c43 mov dx, word ptr [0x169a] */
    TR(0x00c47); VH(0x00c47); PUSH(CS_); PUSH(0x0c4c); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0c47 lcall 0x15b, 0x19ac */
L00c4c:
    TR(0x00c4c); CYC(44); BX = 0xb16; /* 0000:0c4c mov bx, 0xb16 */
    TR(0x00c4f); DX = 0xffff; /* 0000:0c4f mov dx, 0xffff */
    TR(0x00c52); VH(0x00c52); PUSH(CS_); PUSH(0x0c57); CS_ = SEG(0x15b); goto L02f65; /* 0000:0c52 lcall 0x15b, 0x19b5 */
L00c57:
    TR(0x00c57); CYC(66); DI = RW(DS_, 0x168a); /* 0000:0c57 mov di, word ptr [0x168a] */
    TR(0x00c5b); BX = DI; /* 0000:0c5b mov bx, di */
    TR(0x00c5d); DI <<= 1; /* 0000:0c5d shl di, 1 */
    TR(0x00c5f); WW(DS_, (uint16_t)(DI + 0xc4a), 0x0); /* 0000:0c5f mov word ptr [di + 0xc4a], 0 */
    TR(0x00c65); BX++; /* 0000:0c65 inc bx */
    TR(0x00c66); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0c66 xchg bx, ax */
L00c67:
    TR(0x00c67); CYC(58); WW(DS_, 0x168a, AX); /* 0000:0c67 mov word ptr [0x168a], ax */
    TR(0x00c6a); /* 0000:0c6a cmp word ptr [0x168a], 0x1b */
    TR(0x00c6f); if ((int16_t)RW(DS_, 0x168a) > (int16_t)0x1b) goto L00c74; /* 0000:0c6f jg 0xc74 */
L00c71:
    TR(0x00c71); CYC(15); goto L00ba4; /* 0000:0c71 jmp 0xba4 */
L00c74:
    TR(0x00c74); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0c74 cmp word ptr [0x1688], 1 */
    TR(0x00c79); if (ZF) goto L00c7e; /* 0000:0c79 je 0xc7e */
    TR(0x00c7b); CYC(15); goto L00c94; /* 0000:0c7b jmp 0xc94 */
L00c7e:
    TR(0x00c7e); CYC(44); BX = 0x1e; /* 0000:0c7e mov bx, 0x1e */
    TR(0x00c81); DX = 0xb0; /* 0000:0c81 mov dx, 0xb0 */
    TR(0x00c84); VH(0x00c84); PUSH(CS_); PUSH(0x0c89); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0c84 lcall 0x15b, 0x19ac */
L00c89:
    TR(0x00c89); CYC(44); BX = 0x8b2; /* 0000:0c89 mov bx, 0x8b2 */
    TR(0x00c8c); DX = 0xffff; /* 0000:0c8c mov dx, 0xffff */
    TR(0x00c8f); VH(0x00c8f); PUSH(CS_); PUSH(0x0c94); CS_ = SEG(0x15b); goto L02f65; /* 0000:0c8f lcall 0x15b, 0x19b5 */
L00c94:
    TR(0x00c94); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0c94 cmp word ptr [0x1688], 2 */
    TR(0x00c99); if (ZF) goto L00c9e; /* 0000:0c99 je 0xc9e */
L00c9b:
    TR(0x00c9b); CYC(15); goto L00cb4; /* 0000:0c9b jmp 0xcb4 */
L00c9e:
    TR(0x00c9e); CYC(44); BX = 0x78; /* 0000:0c9e mov bx, 0x78 */
    TR(0x00ca1); DX = 0xb0; /* 0000:0ca1 mov dx, 0xb0 */
    TR(0x00ca4); VH(0x00ca4); PUSH(CS_); PUSH(0x0ca9); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0ca4 lcall 0x15b, 0x19ac */
L00ca9:
    TR(0x00ca9); CYC(44); BX = 0x8b2; /* 0000:0ca9 mov bx, 0x8b2 */
    TR(0x00cac); DX = 0xffff; /* 0000:0cac mov dx, 0xffff */
    TR(0x00caf); VH(0x00caf); PUSH(CS_); PUSH(0x0cb4); CS_ = SEG(0x15b); goto L02f65; /* 0000:0caf lcall 0x15b, 0x19b5 */
L00cb4:
    TR(0x00cb4); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0cb4 cmp word ptr [0x1688], 3 */
    TR(0x00cb9); if (ZF) goto L00cbe; /* 0000:0cb9 je 0xcbe */
L00cbb:
    TR(0x00cbb); CYC(15); goto L00cd4; /* 0000:0cbb jmp 0xcd4 */
L00cbe:
    TR(0x00cbe); CYC(44); BX = 0xd2; /* 0000:0cbe mov bx, 0xd2 */
    TR(0x00cc1); DX = 0xb0; /* 0000:0cc1 mov dx, 0xb0 */
    TR(0x00cc4); VH(0x00cc4); PUSH(CS_); PUSH(0x0cc9); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0cc4 lcall 0x15b, 0x19ac */
L00cc9:
    TR(0x00cc9); CYC(44); BX = 0x8b2; /* 0000:0cc9 mov bx, 0x8b2 */
    TR(0x00ccc); DX = 0xffff; /* 0000:0ccc mov dx, 0xffff */
    TR(0x00ccf); VH(0x00ccf); PUSH(CS_); PUSH(0x0cd4); CS_ = SEG(0x15b); goto L02f65; /* 0000:0ccf lcall 0x15b, 0x19b5 */
L00cd4:
    TR(0x00cd4); CYC(44); BX = 0x78; /* 0000:0cd4 mov bx, 0x78 */
    TR(0x00cd7); DX = 0x10; /* 0000:0cd7 mov dx, 0x10 */
    TR(0x00cda); VH(0x00cda); PUSH(CS_); PUSH(0x0cdf); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0cda lcall 0x15b, 0x19ac */
L00cdf:
    TR(0x00cdf); CYC(44); BX = 0xcae; /* 0000:0cdf mov bx, 0xcae */
    TR(0x00ce2); DX = 0xffff; /* 0000:0ce2 mov dx, 0xffff */
    TR(0x00ce5); VH(0x00ce5); PUSH(CS_); PUSH(0x0cea); CS_ = SEG(0x15b); goto L02f65; /* 0000:0ce5 lcall 0x15b, 0x19b5 */
L00cea:
    TR(0x00cea); CYC(32); BX = 0xd; /* 0000:0cea mov bx, 0xd */
    TR(0x00ced); VH(0x00ced); PUSH(CS_); PUSH(0x0cf2); CS_ = SEG(0x15b); goto L02217; /* 0000:0ced lcall 0x15b, 0xc67 */
L00cf2:
    TR(0x00cf2); CYC(32); BX = 0x13; /* 0000:0cf2 mov bx, 0x13 */
    TR(0x00cf5); VH(0x00cf5); PUSH(CS_); PUSH(0x0cfa); CS_ = SEG(0x15b); goto L02231; /* 0000:0cf5 lcall 0x15b, 0xc81 */
L00cfa:
    TR(0x00cfa); CYC(20); VH(0x00cfa); PUSH(CS_); PUSH(0x0cff); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0cfa lcall 0x15b, 0x2641 */
L00cff:
    TR(0x00cff); CYC(32); BX = 0x17c0; /* 0000:0cff mov bx, 0x17c0 */
    TR(0x00d02); VH(0x00d02); PUSH(CS_); PUSH(0x0d07); CS_ = SEG(0x15b); goto L036b1; /* 0000:0d02 lcall 0x15b, 0x2101 */
L00d07:
    TR(0x00d07); CYC(32); BX = 0xe; /* 0000:0d07 mov bx, 0xe */
    TR(0x00d0a); VH(0x00d0a); PUSH(CS_); PUSH(0x0d0f); CS_ = SEG(0x15b); goto L02217; /* 0000:0d0a lcall 0x15b, 0xc67 */
L00d0f:
    TR(0x00d0f); CYC(32); BX = 0x13; /* 0000:0d0f mov bx, 0x13 */
    TR(0x00d12); VH(0x00d12); PUSH(CS_); PUSH(0x0d17); CS_ = SEG(0x15b); goto L02231; /* 0000:0d12 lcall 0x15b, 0xc81 */
L00d17:
    TR(0x00d17); CYC(20); VH(0x00d17); PUSH(CS_); PUSH(0x0d1c); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0d17 lcall 0x15b, 0x2641 */
L00d1c:
    TR(0x00d1c); CYC(32); BX = 0x17ce; /* 0000:0d1c mov bx, 0x17ce */
    TR(0x00d1f); VH(0x00d1f); PUSH(CS_); PUSH(0x0d24); CS_ = SEG(0x15b); goto L036b1; /* 0000:0d1f lcall 0x15b, 0x2101 */
L00d24:
    TR(0x00d24); CYC(32); BX = 0xf; /* 0000:0d24 mov bx, 0xf */
    TR(0x00d27); VH(0x00d27); PUSH(CS_); PUSH(0x0d2c); CS_ = SEG(0x15b); goto L02217; /* 0000:0d27 lcall 0x15b, 0xc67 */
L00d2c:
    TR(0x00d2c); CYC(32); BX = 0x13; /* 0000:0d2c mov bx, 0x13 */
    TR(0x00d2f); VH(0x00d2f); PUSH(CS_); PUSH(0x0d34); CS_ = SEG(0x15b); goto L02231; /* 0000:0d2f lcall 0x15b, 0xc81 */
L00d34:
    TR(0x00d34); CYC(20); VH(0x00d34); PUSH(CS_); PUSH(0x0d39); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0d34 lcall 0x15b, 0x2641 */
L00d39:
    TR(0x00d39); CYC(32); BX = 0x17e8; /* 0000:0d39 mov bx, 0x17e8 */
    TR(0x00d3c); VH(0x00d3c); PUSH(CS_); PUSH(0x0d41); CS_ = SEG(0x15b); goto L036b1; /* 0000:0d3c lcall 0x15b, 0x2101 */
L00d41:
    TR(0x00d41); CYC(32); BX = 0x10; /* 0000:0d41 mov bx, 0x10 */
    TR(0x00d44); VH(0x00d44); PUSH(CS_); PUSH(0x0d49); CS_ = SEG(0x15b); goto L02217; /* 0000:0d44 lcall 0x15b, 0xc67 */
L00d49:
    TR(0x00d49); CYC(32); BX = 0x13; /* 0000:0d49 mov bx, 0x13 */
    TR(0x00d4c); VH(0x00d4c); PUSH(CS_); PUSH(0x0d51); CS_ = SEG(0x15b); goto L02231; /* 0000:0d4c lcall 0x15b, 0xc81 */
L00d51:
    TR(0x00d51); CYC(20); VH(0x00d51); PUSH(CS_); PUSH(0x0d56); CS_ = SEG(0x15b); goto L03bf1; /* 0000:0d51 lcall 0x15b, 0x2641 */
L00d56:
    TR(0x00d56); CYC(32); BX = 0x17c0; /* 0000:0d56 mov bx, 0x17c0 */
    TR(0x00d59); VH(0x00d59); PUSH(CS_); PUSH(0x0d5e); CS_ = SEG(0x15b); goto L036b1; /* 0000:0d59 lcall 0x15b, 0x2101 */
L00d5e:
    TR(0x00d5e); CYC(15); goto L00116; /* 0000:0d5e jmp 0x116 */
L00d61:
    TR(0x00d61); CYC(27); AX = 0x1; /* 0000:0d61 mov ax, 1 */
    TR(0x00d64); goto L00e2a; /* 0000:0d64 jmp 0xe2a */
L00d67:
    TR(0x00d67); CYC(66); DI = RW(DS_, 0x168a); /* 0000:0d67 mov di, word ptr [0x168a] */
    TR(0x00d6b); DI <<= 1; /* 0000:0d6b shl di, 1 */
    TR(0x00d6d); /* 0000:0d6d cmp word ptr [di + 0xc4a], 0 */
    TR(0x00d72); if (RW(DS_, (uint16_t)(DI + 0xc4a)) != 0x0) goto L00d77; /* 0000:0d72 jne 0xd77 */
L00d74:
    TR(0x00d74); CYC(15); goto L00e1a; /* 0000:0d74 jmp 0xe1a */
L00d77:
    TR(0x00d77); CYC(174); DI = RW(DS_, 0x168a); /* 0000:0d77 mov di, word ptr [0x168a] */
    TR(0x00d7b); DI <<= 1; /* 0000:0d7b shl di, 1 */
    TR(0x00d7d); AX = RW(DS_, (uint16_t)(DI + 0xba2)); /* 0000:0d7d mov ax, word ptr [di + 0xba2] */
    TR(0x00d81); WW(DS_, 0x1698, AX); /* 0000:0d81 mov word ptr [0x1698], ax */
    TR(0x00d84); AX = RW(DS_, (uint16_t)(DI + 0xbda)); /* 0000:0d84 mov ax, word ptr [di + 0xbda] */
    TR(0x00d88); WW(DS_, 0x169a, AX); /* 0000:0d88 mov word ptr [0x169a], ax */
    TR(0x00d8b); AX = RW(DS_, (uint16_t)(DI + 0xc12)); /* 0000:0d8b mov ax, word ptr [di + 0xc12] */
    TR(0x00d8f); WW(DS_, 0x169c, AX); /* 0000:0d8f mov word ptr [0x169c], ax */
    TR(0x00d92); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0d92 cmp word ptr [0x169c], 1 */
    TR(0x00d97); if (ZF) goto L00d9c; /* 0000:0d97 je 0xd9c */
    TR(0x00d99); CYC(15); goto L00db4; /* 0000:0d99 jmp 0xdb4 */
L00d9c:
    TR(0x00d9c); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0d9c mov bx, word ptr [0x1698] */
    TR(0x00da0); DX = RW(DS_, 0x169a); /* 0000:0da0 mov dx, word ptr [0x169a] */
    TR(0x00da4); VH(0x00da4); PUSH(CS_); PUSH(0x0da9); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0da4 lcall 0x15b, 0x19ac */
L00da9:
    TR(0x00da9); CYC(44); BX = 0xa44; /* 0000:0da9 mov bx, 0xa44 */
    TR(0x00dac); DX = 0xffff; /* 0000:0dac mov dx, 0xffff */
    TR(0x00daf); VH(0x00daf); PUSH(CS_); PUSH(0x0db4); CS_ = SEG(0x15b); goto L02f65; /* 0000:0daf lcall 0x15b, 0x19b5 */
L00db4:
    TR(0x00db4); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0db4 cmp word ptr [0x169c], 2 */
    TR(0x00db9); if (ZF) goto L00dbe; /* 0000:0db9 je 0xdbe */
    TR(0x00dbb); CYC(15); goto L00dd6; /* 0000:0dbb jmp 0xdd6 */
L00dbe:
    TR(0x00dbe); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0dbe mov bx, word ptr [0x1698] */
    TR(0x00dc2); DX = RW(DS_, 0x169a); /* 0000:0dc2 mov dx, word ptr [0x169a] */
    TR(0x00dc6); VH(0x00dc6); PUSH(CS_); PUSH(0x0dcb); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0dc6 lcall 0x15b, 0x19ac */
L00dcb:
    TR(0x00dcb); CYC(44); BX = 0xa8a; /* 0000:0dcb mov bx, 0xa8a */
    TR(0x00dce); DX = 0xffff; /* 0000:0dce mov dx, 0xffff */
    TR(0x00dd1); VH(0x00dd1); PUSH(CS_); PUSH(0x0dd6); CS_ = SEG(0x15b); goto L02f65; /* 0000:0dd1 lcall 0x15b, 0x19b5 */
L00dd6:
    TR(0x00dd6); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0dd6 cmp word ptr [0x169c], 3 */
    TR(0x00ddb); if (ZF) goto L00de0; /* 0000:0ddb je 0xde0 */
    TR(0x00ddd); CYC(15); goto L00df8; /* 0000:0ddd jmp 0xdf8 */
L00de0:
    TR(0x00de0); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0de0 mov bx, word ptr [0x1698] */
    TR(0x00de4); DX = RW(DS_, 0x169a); /* 0000:0de4 mov dx, word ptr [0x169a] */
    TR(0x00de8); VH(0x00de8); PUSH(CS_); PUSH(0x0ded); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0de8 lcall 0x15b, 0x19ac */
L00ded:
    TR(0x00ded); CYC(44); BX = 0xad0; /* 0000:0ded mov bx, 0xad0 */
    TR(0x00df0); DX = 0xffff; /* 0000:0df0 mov dx, 0xffff */
    TR(0x00df3); VH(0x00df3); PUSH(CS_); PUSH(0x0df8); CS_ = SEG(0x15b); goto L02f65; /* 0000:0df3 lcall 0x15b, 0x19b5 */
L00df8:
    TR(0x00df8); CYC(40); { uint16_t a_ = RW(DS_, 0x169c), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0df8 cmp word ptr [0x169c], 4 */
    TR(0x00dfd); if (ZF) goto L00e02; /* 0000:0dfd je 0xe02 */
    TR(0x00dff); CYC(15); goto L00e1a; /* 0000:0dff jmp 0xe1a */
L00e02:
    TR(0x00e02); CYC(56); BX = RW(DS_, 0x1698); /* 0000:0e02 mov bx, word ptr [0x1698] */
    TR(0x00e06); DX = RW(DS_, 0x169a); /* 0000:0e06 mov dx, word ptr [0x169a] */
    TR(0x00e0a); VH(0x00e0a); PUSH(CS_); PUSH(0x0e0f); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0e0a lcall 0x15b, 0x19ac */
L00e0f:
    TR(0x00e0f); CYC(44); BX = 0xb16; /* 0000:0e0f mov bx, 0xb16 */
    TR(0x00e12); DX = 0xffff; /* 0000:0e12 mov dx, 0xffff */
    TR(0x00e15); VH(0x00e15); PUSH(CS_); PUSH(0x0e1a); CS_ = SEG(0x15b); goto L02f65; /* 0000:0e15 lcall 0x15b, 0x19b5 */
L00e1a:
    TR(0x00e1a); CYC(66); DI = RW(DS_, 0x168a); /* 0000:0e1a mov di, word ptr [0x168a] */
    TR(0x00e1e); BX = DI; /* 0000:0e1e mov bx, di */
    TR(0x00e20); DI <<= 1; /* 0000:0e20 shl di, 1 */
    TR(0x00e22); WW(DS_, (uint16_t)(DI + 0xc4a), 0x0); /* 0000:0e22 mov word ptr [di + 0xc4a], 0 */
    TR(0x00e28); BX++; /* 0000:0e28 inc bx */
    TR(0x00e29); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0e29 xchg bx, ax */
L00e2a:
    TR(0x00e2a); CYC(58); WW(DS_, 0x168a, AX); /* 0000:0e2a mov word ptr [0x168a], ax */
    TR(0x00e2d); /* 0000:0e2d cmp word ptr [0x168a], 0x1b */
    TR(0x00e32); if ((int16_t)RW(DS_, 0x168a) > (int16_t)0x1b) goto L00e37; /* 0000:0e32 jg 0xe37 */
L00e34:
    TR(0x00e34); CYC(15); goto L00d67; /* 0000:0e34 jmp 0xd67 */
L00e37:
    TR(0x00e37); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0e37 cmp word ptr [0x1688], 1 */
    TR(0x00e3c); if (ZF) goto L00e41; /* 0000:0e3c je 0xe41 */
L00e3e:
    TR(0x00e3e); CYC(15); goto L00e57; /* 0000:0e3e jmp 0xe57 */
L00e41:
    TR(0x00e41); CYC(44); BX = 0x1e; /* 0000:0e41 mov bx, 0x1e */
    TR(0x00e44); DX = 0xb0; /* 0000:0e44 mov dx, 0xb0 */
    TR(0x00e47); VH(0x00e47); PUSH(CS_); PUSH(0x0e4c); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0e47 lcall 0x15b, 0x19ac */
L00e4c:
    TR(0x00e4c); CYC(44); BX = 0x8b2; /* 0000:0e4c mov bx, 0x8b2 */
    TR(0x00e4f); DX = 0xffff; /* 0000:0e4f mov dx, 0xffff */
    TR(0x00e52); VH(0x00e52); PUSH(CS_); PUSH(0x0e57); CS_ = SEG(0x15b); goto L02f65; /* 0000:0e52 lcall 0x15b, 0x19b5 */
L00e57:
    TR(0x00e57); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0e57 cmp word ptr [0x1688], 2 */
    TR(0x00e5c); if (ZF) goto L00e61; /* 0000:0e5c je 0xe61 */
L00e5e:
    TR(0x00e5e); CYC(15); goto L00e77; /* 0000:0e5e jmp 0xe77 */
L00e61:
    TR(0x00e61); CYC(44); BX = 0x78; /* 0000:0e61 mov bx, 0x78 */
    TR(0x00e64); DX = 0xb0; /* 0000:0e64 mov dx, 0xb0 */
    TR(0x00e67); VH(0x00e67); PUSH(CS_); PUSH(0x0e6c); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0e67 lcall 0x15b, 0x19ac */
L00e6c:
    TR(0x00e6c); CYC(44); BX = 0x8b2; /* 0000:0e6c mov bx, 0x8b2 */
    TR(0x00e6f); DX = 0xffff; /* 0000:0e6f mov dx, 0xffff */
    TR(0x00e72); VH(0x00e72); PUSH(CS_); PUSH(0x0e77); CS_ = SEG(0x15b); goto L02f65; /* 0000:0e72 lcall 0x15b, 0x19b5 */
L00e77:
    TR(0x00e77); CYC(40); { uint16_t a_ = RW(DS_, 0x1688), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0e77 cmp word ptr [0x1688], 3 */
    TR(0x00e7c); if (ZF) goto L00e81; /* 0000:0e7c je 0xe81 */
    TR(0x00e7e); CYC(15); goto L00e97; /* 0000:0e7e jmp 0xe97 */
L00e81:
    TR(0x00e81); CYC(44); BX = 0xd2; /* 0000:0e81 mov bx, 0xd2 */
    TR(0x00e84); DX = 0xb0; /* 0000:0e84 mov dx, 0xb0 */
    TR(0x00e87); VH(0x00e87); PUSH(CS_); PUSH(0x0e8c); CS_ = SEG(0x15b); goto L02f5c; /* 0000:0e87 lcall 0x15b, 0x19ac */
L00e8c:
    TR(0x00e8c); CYC(44); BX = 0x8b2; /* 0000:0e8c mov bx, 0x8b2 */
    TR(0x00e8f); DX = 0xffff; /* 0000:0e8f mov dx, 0xffff */
    TR(0x00e92); VH(0x00e92); PUSH(CS_); PUSH(0x0e97); CS_ = SEG(0x15b); goto L02f65; /* 0000:0e92 lcall 0x15b, 0x19b5 */
L00e97:
    TR(0x00e97); CYC(15); goto L0003b; /* 0000:0e97 jmp 0x3b */

/* ---- f_0000_0e9a */
L00e9a:
    TR(0x00e9a); CYC(20); VH(0x00e9a); PUSH(CS_); PUSH(0x0e9f); CS_ = SEG(0x15b); goto L01d39; /* 0000:0e9a lcall 0x15b, 0x789 */
L00e9f:
    TR(0x00e9f); CYC(32); BX = 0x1; /* 0000:0e9f mov bx, 1 */
    TR(0x00ea2); VH(0x00ea2); PUSH(CS_); PUSH(0x0ea7); CS_ = SEG(0x15b); goto L02009; /* 0000:0ea2 lcall 0x15b, 0xa59 */
L00ea7:
    TR(0x00ea7); CYC(111); /* 0000:0ea7 nop  */
    TR(0x00ea8); /* 0000:0ea8 nop  */
    TR(0x00ea9); /* 0000:0ea9 nop  */
    TR(0x00eaa); /* 0000:0eaa nop  */
    TR(0x00eab); /* 0000:0eab nop  */
    TR(0x00eac); /* 0000:0eac nop  */
    TR(0x00ead); /* 0000:0ead nop  */
    TR(0x00eae); /* 0000:0eae nop  */
    TR(0x00eaf); /* 0000:0eaf nop  */
    TR(0x00eb0); /* 0000:0eb0 nop  */
    TR(0x00eb1); /* 0000:0eb1 nop  */
    TR(0x00eb2); /* 0000:0eb2 nop  */
    TR(0x00eb3); /* 0000:0eb3 nop  */
    TR(0x00eb4); /* 0000:0eb4 nop  */
    TR(0x00eb5); /* 0000:0eb5 nop  */
    TR(0x00eb6); /* 0000:0eb6 nop  */
    TR(0x00eb7); /* 0000:0eb7 nop  */
    TR(0x00eb8); /* 0000:0eb8 nop  */
    TR(0x00eb9); /* 0000:0eb9 nop  */
    TR(0x00eba); /* 0000:0eba nop  */
    TR(0x00ebb); /* 0000:0ebb nop  */
    TR(0x00ebc); AX = 0x1; /* 0000:0ebc mov ax, 1 */
    TR(0x00ebf); goto L00f3a; /* 0000:0ebf jmp 0xf3a */
L00ec2:
    TR(0x00ec2); CYC(32); BX = 0x16a4; /* 0000:0ec2 mov bx, 0x16a4 */
    TR(0x00ec5); VH(0x00ec5); PUSH(CS_); PUSH(0x0eca); CS_ = SEG(0x15b); goto L02cf8; /* 0000:0ec5 lcall 0x15b, 0x1748 */
L00eca:
    TR(0x00eca); CYC(32); BX = 0x16a4; /* 0000:0eca mov bx, 0x16a4 */
    TR(0x00ecd); VH(0x00ecd); PUSH(CS_); PUSH(0x0ed2); CS_ = SEG(0x15b); goto L02a92; /* 0000:0ecd lcall 0x15b, 0x14e2 */
L00ed2:
    TR(0x00ed2); CYC(49); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0ed2 xchg bx, ax */
    TR(0x00ed3); WW(DS_, 0x16a8, AX); /* 0000:0ed3 mov word ptr [0x16a8], ax */
    TR(0x00ed6); AX = 0x1; /* 0000:0ed6 mov ax, 1 */
    TR(0x00ed9); goto L00f2a; /* 0000:0ed9 jmp 0xf2a */
L00edc:
    TR(0x00edc); CYC(62); BX = 0x16a4; /* 0000:0edc mov bx, 0x16a4 */
    TR(0x00edf); DX = RW(DS_, 0x16aa); /* 0000:0edf mov dx, word ptr [0x16aa] */
    TR(0x00ee3); CX = 0x1; /* 0000:0ee3 mov cx, 1 */
    TR(0x00ee6); VH(0x00ee6); PUSH(CS_); PUSH(0x0eeb); CS_ = SEG(0x15b); goto L02b92; /* 0000:0ee6 lcall 0x15b, 0x15e2 */
L00eeb:
    TR(0x00eeb); CYC(20); VH(0x00eeb); PUSH(CS_); PUSH(0x0ef0); CS_ = SEG(0x15b); goto L02a99; /* 0000:0eeb lcall 0x15b, 0x14e9 */
L00ef0:
    TR(0x00ef0); CYC(74); BX += 0xffd0; /* 0000:0ef0 add bx, -0x30 */
    TR(0x00ef3); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0ef3 xchg bx, ax */
    TR(0x00ef4); WW(DS_, 0x16ac, AX); /* 0000:0ef4 mov word ptr [0x16ac], ax */
    TR(0x00ef7); { uint16_t a_ = RW(DS_, 0x16ac), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0ef7 cmp word ptr [0x16ac], 0 */
    TR(0x00efc); if (SF != OF) goto L00f01; /* 0000:0efc jl 0xf01 */
L00efe:
    TR(0x00efe); CYC(15); goto L00f07; /* 0000:0efe jmp 0xf07 */
L00f01:
    TR(0x00f01); CYC(24); WW(DS_, 0x16ac, 0x0); /* 0000:0f01 mov word ptr [0x16ac], 0 */
L00f07:
    TR(0x00f07); CYC(90); CX = RW(DS_, 0x16ac); /* 0000:0f07 mov cx, word ptr [0x16ac] */
    TR(0x00f0b); DX = RW(DS_, 0x168a); /* 0000:0f0b mov dx, word ptr [0x168a] */
    TR(0x00f0f); DX--; /* 0000:0f0f dec dx */
    TR(0x00f10); BX = RW(DS_, 0x16aa); /* 0000:0f10 mov bx, word ptr [0x16aa] */
    TR(0x00f14); AX = BX; /* 0000:0f14 mov ax, bx */
    TR(0x00f16); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0f16 dec bx */
    TR(0x00f17); VH(0x00f17); PUSH(CS_); PUSH(0x0f1c); CS_ = SEG(0x15b); goto L03041; /* 0000:0f17 lcall 0x15b, 0x1a91 */
L00f1c:
    TR(0x00f1c); CYC(40); BX = 0x48; /* 0000:0f1c mov bx, 0x48 */
    TR(0x00f1f); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0f1f sub bx, ax */
    TR(0x00f21); VH(0x00f21); PUSH(CS_); PUSH(0x0f26); CS_ = SEG(0x15b); goto L03041; /* 0000:0f21 lcall 0x15b, 0x1a91 */
L00f26:
    TR(0x00f26); CYC(22); AX = RW(DS_, 0x16aa); /* 0000:0f26 mov ax, word ptr [0x16aa] */
    TR(0x00f29); AX++; /* 0000:0f29 inc ax */
L00f2a:
    TR(0x00f2a); CYC(65); WW(DS_, 0x16aa, AX); /* 0000:0f2a mov word ptr [0x16aa], ax */
    TR(0x00f2d); AX = RW(DS_, 0x16a8); /* 0000:0f2d mov ax, word ptr [0x16a8] */
    TR(0x00f30); /* 0000:0f30 cmp ax, word ptr [0x16aa] */
    TR(0x00f34); if ((int16_t)AX >= (int16_t)RW(DS_, 0x16aa)) goto L00edc; /* 0000:0f34 jge 0xedc */
L00f36:
    TR(0x00f36); CYC(22); AX = RW(DS_, 0x168a); /* 0000:0f36 mov ax, word ptr [0x168a] */
    TR(0x00f39); AX++; /* 0000:0f39 inc ax */
L00f3a:
    TR(0x00f3a); CYC(58); WW(DS_, 0x168a, AX); /* 0000:0f3a mov word ptr [0x168a], ax */
    TR(0x00f3d); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x15; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0f3d cmp word ptr [0x168a], 0x15 */
    TR(0x00f42); if (!ZF && SF == OF) goto L00f47; /* 0000:0f42 jg 0xf47 */
L00f44:
    TR(0x00f44); CYC(15); goto L00ec2; /* 0000:0f44 jmp 0xec2 */
L00f47:
    TR(0x00f47); CYC(36); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0f47 xor bx, bx */
    TR(0x00f49); DX = BX; /* 0000:0f49 mov dx, bx */
    TR(0x00f4b); VH(0x00f4b); PUSH(CS_); PUSH(0x0f50); CS_ = SEG(0x15b); goto L02ef2; /* 0000:0f4b lcall 0x15b, 0x1942 */
L00f50:
    TR(0x00f50); CYC(44); BX = 0x47; /* 0000:0f50 mov bx, 0x47 */
    TR(0x00f53); DX = 0x15; /* 0000:0f53 mov dx, 0x15 */
    TR(0x00f56); VH(0x00f56); PUSH(CS_); PUSH(0x0f5b); CS_ = SEG(0x15b); goto L02ef8; /* 0000:0f56 lcall 0x15b, 0x1948 */
L00f5b:
    TR(0x00f5b); CYC(44); BX = 0x8b2; /* 0000:0f5b mov bx, 0x8b2 */
    TR(0x00f5e); DX = 0x192; /* 0000:0f5e mov dx, 0x192 */
    TR(0x00f61); VH(0x00f61); PUSH(CS_); PUSH(0x0f66); CS_ = SEG(0x15b); goto L02efe; /* 0000:0f61 lcall 0x15b, 0x194e */
L00f66:
    TR(0x00f66); CYC(20); VH(0x00f66); PUSH(CS_); PUSH(0x0f6b); CS_ = SEG(0x15b); goto L01d39; /* 0000:0f66 lcall 0x15b, 0x789 */
L00f6b:
    TR(0x00f6b); CYC(91); /* 0000:0f6b nop  */
    TR(0x00f6c); /* 0000:0f6c nop  */
    TR(0x00f6d); /* 0000:0f6d nop  */
    TR(0x00f6e); /* 0000:0f6e nop  */
    TR(0x00f6f); /* 0000:0f6f nop  */
    TR(0x00f70); /* 0000:0f70 nop  */
    TR(0x00f71); /* 0000:0f71 nop  */
    TR(0x00f72); /* 0000:0f72 nop  */
    TR(0x00f73); /* 0000:0f73 nop  */
    TR(0x00f74); /* 0000:0f74 nop  */
    TR(0x00f75); /* 0000:0f75 nop  */
    TR(0x00f76); /* 0000:0f76 nop  */
    TR(0x00f77); /* 0000:0f77 nop  */
    TR(0x00f78); /* 0000:0f78 nop  */
    TR(0x00f79); /* 0000:0f79 nop  */
    TR(0x00f7a); /* 0000:0f7a nop  */
    TR(0x00f7b); AX = 0x1; /* 0000:0f7b mov ax, 1 */
    TR(0x00f7e); goto L01031; /* 0000:0f7e jmp 0x1031 */
L00f81:
    TR(0x00f81); CYC(32); BX = 0x16a4; /* 0000:0f81 mov bx, 0x16a4 */
    TR(0x00f84); VH(0x00f84); PUSH(CS_); PUSH(0x0f89); CS_ = SEG(0x15b); goto L02cf8; /* 0000:0f84 lcall 0x15b, 0x1748 */
L00f89:
    TR(0x00f89); CYC(32); BX = 0x16a4; /* 0000:0f89 mov bx, 0x16a4 */
    TR(0x00f8c); VH(0x00f8c); PUSH(CS_); PUSH(0x0f91); CS_ = SEG(0x15b); goto L02a92; /* 0000:0f8c lcall 0x15b, 0x14e2 */
L00f91:
    TR(0x00f91); CYC(49); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0f91 xchg bx, ax */
    TR(0x00f92); WW(DS_, 0x16ae, AX); /* 0000:0f92 mov word ptr [0x16ae], ax */
    TR(0x00f95); AX = 0x1; /* 0000:0f95 mov ax, 1 */
    TR(0x00f98); goto L0101e; /* 0000:0f98 jmp 0x101e */
L00f9b:
    TR(0x00f9b); CYC(62); BX = 0x16a4; /* 0000:0f9b mov bx, 0x16a4 */
    TR(0x00f9e); DX = RW(DS_, 0x16aa); /* 0000:0f9e mov dx, word ptr [0x16aa] */
    TR(0x00fa2); CX = 0x1; /* 0000:0fa2 mov cx, 1 */
    TR(0x00fa5); VH(0x00fa5); PUSH(CS_); PUSH(0x0faa); CS_ = SEG(0x15b); goto L02b92; /* 0000:0fa5 lcall 0x15b, 0x15e2 */
L00faa:
    TR(0x00faa); CYC(20); VH(0x00faa); PUSH(CS_); PUSH(0x0faf); CS_ = SEG(0x15b); goto L02a99; /* 0000:0faa lcall 0x15b, 0x14e9 */
L00faf:
    TR(0x00faf); CYC(74); BX += 0xffd0; /* 0000:0faf add bx, -0x30 */
    TR(0x00fb2); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:0fb2 xchg bx, ax */
    TR(0x00fb3); WW(DS_, 0x16ac, AX); /* 0000:0fb3 mov word ptr [0x16ac], ax */
    TR(0x00fb6); { uint16_t a_ = RW(DS_, 0x16ac), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0fb6 cmp word ptr [0x16ac], 0 */
    TR(0x00fbb); if (SF != OF) goto L00fc0; /* 0000:0fbb jl 0xfc0 */
L00fbd:
    TR(0x00fbd); CYC(15); goto L00fc6; /* 0000:0fbd jmp 0xfc6 */
L00fc0:
    TR(0x00fc0); CYC(24); WW(DS_, 0x16ac, 0x0); /* 0000:0fc0 mov word ptr [0x16ac], 0 */
L00fc6:
    TR(0x00fc6); CYC(36); CX = RW(DS_, 0x16ac); /* 0000:0fc6 mov cx, word ptr [0x16ac] */
    TR(0x00fca); DX = RW(DS_, 0x168a); /* 0000:0fca mov dx, word ptr [0x168a] */
L00fce:
    TR(0x00fce); CYC(46); DX--; /* 0000:0fce dec dx */
    TR(0x00fcf); BX = RW(DS_, 0x16aa); /* 0000:0fcf mov bx, word ptr [0x16aa] */
    TR(0x00fd3); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0fd3 dec bx */
    TR(0x00fd4); VH(0x00fd4); PUSH(CS_); PUSH(0x0fd9); CS_ = SEG(0x15b); goto L03041; /* 0000:0fd4 lcall 0x15b, 0x1a91 */
L00fd9:
    TR(0x00fd9); CYC(90); CX = RW(DS_, 0x16ac); /* 0000:0fd9 mov cx, word ptr [0x16ac] */
    TR(0x00fdd); DX = RW(DS_, 0x16aa); /* 0000:0fdd mov dx, word ptr [0x16aa] */
    TR(0x00fe1); DX--; /* 0000:0fe1 dec dx */
    TR(0x00fe2); BX = RW(DS_, 0x168a); /* 0000:0fe2 mov bx, word ptr [0x168a] */
    TR(0x00fe6); { uint16_t a_ = BX, b_ = 0x1f; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0fe6 add bx, 0x1f */
    TR(0x00fe9); VH(0x00fe9); PUSH(CS_); PUSH(0x0fee); CS_ = SEG(0x15b); goto L03041; /* 0000:0fe9 lcall 0x15b, 0x1a91 */
L00fee:
    TR(0x00fee); CYC(97); CX = RW(DS_, 0x16ac); /* 0000:0fee mov cx, word ptr [0x16ac] */
    TR(0x00ff2); DX = 0x11; /* 0000:0ff2 mov dx, 0x11 */
    TR(0x00ff5); DX -= RW(DS_, 0x168a); /* 0000:0ff5 sub dx, word ptr [0x168a] */
    TR(0x00ff9); BX = RW(DS_, 0x16aa); /* 0000:0ff9 mov bx, word ptr [0x16aa] */
    TR(0x00ffd); { uint16_t a_ = BX, b_ = 0x3f; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0ffd add bx, 0x3f */
    TR(0x01000); VH(0x01000); PUSH(CS_); PUSH(0x1005); CS_ = SEG(0x15b); goto L03041; /* 0000:1000 lcall 0x15b, 0x1a91 */
L01005:
    TR(0x01005); CYC(89); CX = RW(DS_, 0x16ac); /* 0000:1005 mov cx, word ptr [0x16ac] */
    TR(0x01009); DX = RW(DS_, 0x16aa); /* 0000:1009 mov dx, word ptr [0x16aa] */
    TR(0x0100d); DX--; /* 0000:100d dec dx */
    TR(0x0100e); BX = 0x70; /* 0000:100e mov bx, 0x70 */
    TR(0x01011); { uint16_t a_ = BX, b_ = RW(DS_, 0x168a); unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1011 sub bx, word ptr [0x168a] */
    TR(0x01015); VH(0x01015); PUSH(CS_); PUSH(0x101a); CS_ = SEG(0x15b); goto L03041; /* 0000:1015 lcall 0x15b, 0x1a91 */
L0101a:
    TR(0x0101a); CYC(22); AX = RW(DS_, 0x16aa); /* 0000:101a mov ax, word ptr [0x16aa] */
    TR(0x0101d); AX++; /* 0000:101d inc ax */
L0101e:
    TR(0x0101e); CYC(65); WW(DS_, 0x16aa, AX); /* 0000:101e mov word ptr [0x16aa], ax */
    TR(0x01021); AX = RW(DS_, 0x16ae); /* 0000:1021 mov ax, word ptr [0x16ae] */
    TR(0x01024); /* 0000:1024 cmp ax, word ptr [0x16aa] */
    TR(0x01028); if ((int16_t)AX < (int16_t)RW(DS_, 0x16aa)) goto L0102d; /* 0000:1028 jl 0x102d */
L0102a:
    TR(0x0102a); CYC(15); goto L00f9b; /* 0000:102a jmp 0xf9b */
L0102d:
    TR(0x0102d); CYC(22); AX = RW(DS_, 0x168a); /* 0000:102d mov ax, word ptr [0x168a] */
    TR(0x01030); AX++; /* 0000:1030 inc ax */
L01031:
    TR(0x01031); CYC(58); WW(DS_, 0x168a, AX); /* 0000:1031 mov word ptr [0x168a], ax */
    TR(0x01034); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1034 cmp word ptr [0x168a], 0x10 */
    TR(0x01039); if (!ZF && SF == OF) goto L0103e; /* 0000:1039 jg 0x103e */
L0103b:
    TR(0x0103b); CYC(15); goto L00f81; /* 0000:103b jmp 0xf81 */
L0103e:
    TR(0x0103e); CYC(36); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:103e xor bx, bx */
    TR(0x01040); DX = BX; /* 0000:1040 mov dx, bx */
    TR(0x01042); VH(0x01042); PUSH(CS_); PUSH(0x1047); CS_ = SEG(0x15b); goto L02ef2; /* 0000:1042 lcall 0x15b, 0x1942 */
L01047:
    TR(0x01047); CYC(40); BX = 0xf; /* 0000:1047 mov bx, 0xf */
    TR(0x0104a); DX = BX; /* 0000:104a mov dx, bx */
    TR(0x0104c); VH(0x0104c); PUSH(CS_); PUSH(0x1051); CS_ = SEG(0x15b); goto L02ef8; /* 0000:104c lcall 0x15b, 0x1948 */
L01051:
    TR(0x01051); CYC(44); BX = 0xa44; /* 0000:1051 mov bx, 0xa44 */
    TR(0x01054); DX = 0x46; /* 0000:1054 mov dx, 0x46 */
    TR(0x01057); VH(0x01057); PUSH(CS_); PUSH(0x105c); CS_ = SEG(0x15b); goto L02efe; /* 0000:1057 lcall 0x15b, 0x194e */
L0105c:
    TR(0x0105c); CYC(40); BX = 0x20; /* 0000:105c mov bx, 0x20 */
    TR(0x0105f); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:105f xor dx, dx */
    TR(0x01061); VH(0x01061); PUSH(CS_); PUSH(0x1066); CS_ = SEG(0x15b); goto L02ef2; /* 0000:1061 lcall 0x15b, 0x1942 */
L01066:
    TR(0x01066); CYC(44); BX = 0x2f; /* 0000:1066 mov bx, 0x2f */
    TR(0x01069); DX = 0xf; /* 0000:1069 mov dx, 0xf */
    TR(0x0106c); VH(0x0106c); PUSH(CS_); PUSH(0x1071); CS_ = SEG(0x15b); goto L02ef8; /* 0000:106c lcall 0x15b, 0x1948 */
L01071:
    TR(0x01071); CYC(44); BX = 0xb16; /* 0000:1071 mov bx, 0xb16 */
    TR(0x01074); DX = 0x46; /* 0000:1074 mov dx, 0x46 */
    TR(0x01077); VH(0x01077); PUSH(CS_); PUSH(0x107c); CS_ = SEG(0x15b); goto L02efe; /* 0000:1077 lcall 0x15b, 0x194e */
L0107c:
    TR(0x0107c); CYC(40); BX = 0x40; /* 0000:107c mov bx, 0x40 */
    TR(0x0107f); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:107f xor dx, dx */
    TR(0x01081); VH(0x01081); PUSH(CS_); PUSH(0x1086); CS_ = SEG(0x15b); goto L02ef2; /* 0000:1081 lcall 0x15b, 0x1942 */
L01086:
    TR(0x01086); CYC(44); BX = 0x4f; /* 0000:1086 mov bx, 0x4f */
    TR(0x01089); DX = 0xf; /* 0000:1089 mov dx, 0xf */
    TR(0x0108c); VH(0x0108c); PUSH(CS_); PUSH(0x1091); CS_ = SEG(0x15b); goto L02ef8; /* 0000:108c lcall 0x15b, 0x1948 */
L01091:
    TR(0x01091); CYC(44); BX = 0xad0; /* 0000:1091 mov bx, 0xad0 */
    TR(0x01094); DX = 0x46; /* 0000:1094 mov dx, 0x46 */
    TR(0x01097); VH(0x01097); PUSH(CS_); PUSH(0x109c); CS_ = SEG(0x15b); goto L02efe; /* 0000:1097 lcall 0x15b, 0x194e */
L0109c:
    TR(0x0109c); CYC(40); BX = 0x60; /* 0000:109c mov bx, 0x60 */
    TR(0x0109f); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:109f xor dx, dx */
    TR(0x010a1); VH(0x010a1); PUSH(CS_); PUSH(0x10a6); CS_ = SEG(0x15b); goto L02ef2; /* 0000:10a1 lcall 0x15b, 0x1942 */
L010a6:
    TR(0x010a6); CYC(44); BX = 0x6f; /* 0000:10a6 mov bx, 0x6f */
    TR(0x010a9); DX = 0xf; /* 0000:10a9 mov dx, 0xf */
    TR(0x010ac); VH(0x010ac); PUSH(CS_); PUSH(0x10b1); CS_ = SEG(0x15b); goto L02ef8; /* 0000:10ac lcall 0x15b, 0x1948 */
L010b1:
    TR(0x010b1); CYC(44); BX = 0xa8a; /* 0000:10b1 mov bx, 0xa8a */
    TR(0x010b4); DX = 0x46; /* 0000:10b4 mov dx, 0x46 */
    TR(0x010b7); VH(0x010b7); PUSH(CS_); PUSH(0x10bc); CS_ = SEG(0x15b); goto L02efe; /* 0000:10b7 lcall 0x15b, 0x194e */
L010bc:
    TR(0x010bc); CYC(20); VH(0x010bc); PUSH(CS_); PUSH(0x10c1); CS_ = SEG(0x15b); goto L01d39; /* 0000:10bc lcall 0x15b, 0x789 */
L010c1:
    TR(0x010c1); CYC(91); /* 0000:10c1 nop  */
    TR(0x010c2); /* 0000:10c2 nop  */
    TR(0x010c3); /* 0000:10c3 nop  */
    TR(0x010c4); /* 0000:10c4 nop  */
    TR(0x010c5); /* 0000:10c5 nop  */
    TR(0x010c6); /* 0000:10c6 nop  */
    TR(0x010c7); /* 0000:10c7 nop  */
    TR(0x010c8); /* 0000:10c8 nop  */
    TR(0x010c9); /* 0000:10c9 nop  */
    TR(0x010ca); /* 0000:10ca nop  */
    TR(0x010cb); /* 0000:10cb nop  */
    TR(0x010cc); /* 0000:10cc nop  */
    TR(0x010cd); /* 0000:10cd nop  */
    TR(0x010ce); /* 0000:10ce nop  */
    TR(0x010cf); /* 0000:10cf nop  */
    TR(0x010d0); /* 0000:10d0 nop  */
    TR(0x010d1); AX = 0x1; /* 0000:10d1 mov ax, 1 */
    TR(0x010d4); goto L01143; /* 0000:10d4 jmp 0x1143 */
L010d7:
    TR(0x010d7); CYC(32); BX = 0x16a4; /* 0000:10d7 mov bx, 0x16a4 */
    TR(0x010da); VH(0x010da); PUSH(CS_); PUSH(0x10df); CS_ = SEG(0x15b); goto L02cf8; /* 0000:10da lcall 0x15b, 0x1748 */
L010df:
    TR(0x010df); CYC(32); BX = 0x16a4; /* 0000:10df mov bx, 0x16a4 */
    TR(0x010e2); VH(0x010e2); PUSH(CS_); PUSH(0x10e7); CS_ = SEG(0x15b); goto L02a92; /* 0000:10e2 lcall 0x15b, 0x14e2 */
L010e7:
    TR(0x010e7); CYC(49); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:10e7 xchg bx, ax */
    TR(0x010e8); WW(DS_, 0x16b0, AX); /* 0000:10e8 mov word ptr [0x16b0], ax */
    TR(0x010eb); AX = 0x1; /* 0000:10eb mov ax, 1 */
    TR(0x010ee); goto L01133; /* 0000:10ee jmp 0x1133 */
L010f1:
    TR(0x010f1); CYC(62); BX = 0x16a4; /* 0000:10f1 mov bx, 0x16a4 */
    TR(0x010f4); DX = RW(DS_, 0x16aa); /* 0000:10f4 mov dx, word ptr [0x16aa] */
    TR(0x010f8); CX = 0x1; /* 0000:10f8 mov cx, 1 */
    TR(0x010fb); VH(0x010fb); PUSH(CS_); PUSH(0x1100); CS_ = SEG(0x15b); goto L02b92; /* 0000:10fb lcall 0x15b, 0x15e2 */
L01100:
    TR(0x01100); CYC(20); VH(0x01100); PUSH(CS_); PUSH(0x1105); CS_ = SEG(0x15b); goto L02a99; /* 0000:1100 lcall 0x15b, 0x14e9 */
L01105:
    TR(0x01105); CYC(74); BX += 0xffd0; /* 0000:1105 add bx, -0x30 */
    TR(0x01108); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:1108 xchg bx, ax */
    TR(0x01109); WW(DS_, 0x16ac, AX); /* 0000:1109 mov word ptr [0x16ac], ax */
    TR(0x0110c); { uint16_t a_ = RW(DS_, 0x16ac), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:110c cmp word ptr [0x16ac], 0 */
    TR(0x01111); if (SF != OF) goto L01116; /* 0000:1111 jl 0x1116 */
L01113:
    TR(0x01113); CYC(15); goto L0111c; /* 0000:1113 jmp 0x111c */
L01116:
    TR(0x01116); CYC(24); WW(DS_, 0x16ac, 0x0); /* 0000:1116 mov word ptr [0x16ac], 0 */
L0111c:
    TR(0x0111c); CYC(82); CX = RW(DS_, 0x16ac); /* 0000:111c mov cx, word ptr [0x16ac] */
    TR(0x01120); DX = RW(DS_, 0x168a); /* 0000:1120 mov dx, word ptr [0x168a] */
    TR(0x01124); DX--; /* 0000:1124 dec dx */
    TR(0x01125); BX = RW(DS_, 0x16aa); /* 0000:1125 mov bx, word ptr [0x16aa] */
    TR(0x01129); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1129 dec bx */
    TR(0x0112a); VH(0x0112a); PUSH(CS_); PUSH(0x112f); CS_ = SEG(0x15b); goto L03041; /* 0000:112a lcall 0x15b, 0x1a91 */
L0112f:
    TR(0x0112f); CYC(22); AX = RW(DS_, 0x16aa); /* 0000:112f mov ax, word ptr [0x16aa] */
    TR(0x01132); AX++; /* 0000:1132 inc ax */
L01133:
    TR(0x01133); CYC(65); WW(DS_, 0x16aa, AX); /* 0000:1133 mov word ptr [0x16aa], ax */
    TR(0x01136); AX = RW(DS_, 0x16b0); /* 0000:1136 mov ax, word ptr [0x16b0] */
    TR(0x01139); /* 0000:1139 cmp ax, word ptr [0x16aa] */
    TR(0x0113d); if ((int16_t)AX >= (int16_t)RW(DS_, 0x16aa)) goto L010f1; /* 0000:113d jge 0x10f1 */
L0113f:
    TR(0x0113f); CYC(22); AX = RW(DS_, 0x168a); /* 0000:113f mov ax, word ptr [0x168a] */
    TR(0x01142); AX++; /* 0000:1142 inc ax */
L01143:
    TR(0x01143); CYC(58); WW(DS_, 0x168a, AX); /* 0000:1143 mov word ptr [0x168a], ax */
    TR(0x01146); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1146 cmp word ptr [0x168a], 0x10 */
    TR(0x0114b); if (ZF || SF != OF) goto L010d7; /* 0000:114b jle 0x10d7 */
L0114d:
    TR(0x0114d); CYC(36); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:114d xor bx, bx */
    TR(0x0114f); DX = BX; /* 0000:114f mov dx, bx */
    TR(0x01151); VH(0x01151); PUSH(CS_); PUSH(0x1156); CS_ = SEG(0x15b); goto L02ef2; /* 0000:1151 lcall 0x15b, 0x1942 */
L01156:
    TR(0x01156); CYC(40); BX = 0xf; /* 0000:1156 mov bx, 0xf */
    TR(0x01159); DX = BX; /* 0000:1159 mov dx, bx */
    TR(0x0115b); VH(0x0115b); PUSH(CS_); PUSH(0x1160); CS_ = SEG(0x15b); goto L02ef8; /* 0000:115b lcall 0x15b, 0x1948 */
L01160:
    TR(0x01160); CYC(44); BX = 0xb5c; /* 0000:1160 mov bx, 0xb5c */
    TR(0x01163); DX = 0x46; /* 0000:1163 mov dx, 0x46 */
    TR(0x01166); VH(0x01166); PUSH(CS_); PUSH(0x116b); CS_ = SEG(0x15b); goto L02efe; /* 0000:1166 lcall 0x15b, 0x194e */
L0116b:
    TR(0x0116b); CYC(15); goto L01451; /* 0000:116b jmp 0x1451 */
L0116e:
    TR(0x0116e); CYC(20); VH(0x0116e); PUSH(CS_); PUSH(0x1173); CS_ = SEG(0x15b); goto L01d39; /* 0000:116e lcall 0x15b, 0x789 */
L01173:
    TR(0x01173); CYC(27); AX = 0xc5; /* 0000:1173 mov ax, 0xc5 */
    TR(0x01176); goto L01193; /* 0000:1176 jmp 0x1193 */
L01179:
    TR(0x01179); CYC(46); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:1179 xor bx, bx */
    TR(0x0117b); DX = RW(DS_, 0x168a); /* 0000:117b mov dx, word ptr [0x168a] */
    TR(0x0117f); VH(0x0117f); PUSH(CS_); PUSH(0x1184); CS_ = SEG(0x15b); goto L02fb3; /* 0000:117f lcall 0x15b, 0x1a03 */
L01184:
    TR(0x01184); CYC(44); BX = 0x13f; /* 0000:1184 mov bx, 0x13f */
    TR(0x01187); CX = 0x3; /* 0000:1187 mov cx, 3 */
    TR(0x0118a); VH(0x0118a); PUSH(CS_); PUSH(0x118f); CS_ = SEG(0x15b); goto L02fb9; /* 0000:118a lcall 0x15b, 0x1a09 */
L0118f:
    TR(0x0118f); CYC(22); AX = RW(DS_, 0x168a); /* 0000:118f mov ax, word ptr [0x168a] */
    TR(0x01192); AX++; /* 0000:1192 inc ax */
L01193:
    TR(0x01193); CYC(58); WW(DS_, 0x168a, AX); /* 0000:1193 mov word ptr [0x168a], ax */
    TR(0x01196); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0xc7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1196 cmp word ptr [0x168a], 0xc7 */
    TR(0x0119c); if (ZF || SF != OF) goto L01179; /* 0000:119c jle 0x1179 */
L0119e:
    TR(0x0119e); CYC(44); BX = 0x14; /* 0000:119e mov bx, 0x14 */
    TR(0x011a1); DX = 0xc4; /* 0000:11a1 mov dx, 0xc4 */
    TR(0x011a4); VH(0x011a4); PUSH(CS_); PUSH(0x11a9); CS_ = SEG(0x15b); goto L02fb3; /* 0000:11a4 lcall 0x15b, 0x1a03 */
L011a9:
    TR(0x011a9); CYC(40); DX = BX; /* 0000:11a9 mov dx, bx */
    TR(0x011ab); CX = 0x3; /* 0000:11ab mov cx, 3 */
    TR(0x011ae); VH(0x011ae); PUSH(CS_); PUSH(0x11b3); CS_ = SEG(0x15b); goto L02fb9; /* 0000:11ae lcall 0x15b, 0x1a09 */
L011b3:
    TR(0x011b3); CYC(40); BX = 0x14; /* 0000:11b3 mov bx, 0x14 */
    TR(0x011b6); DX = BX; /* 0000:11b6 mov dx, bx */
    TR(0x011b8); VH(0x011b8); PUSH(CS_); PUSH(0x11bd); CS_ = SEG(0x15b); goto L02fb3; /* 0000:11b8 lcall 0x15b, 0x1a03 */
L011bd:
    TR(0x011bd); CYC(40); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:11bd xor bx, bx */
    TR(0x011bf); CX = 0x3; /* 0000:11bf mov cx, 3 */
    TR(0x011c2); VH(0x011c2); PUSH(CS_); PUSH(0x11c7); CS_ = SEG(0x15b); goto L02fb9; /* 0000:11c2 lcall 0x15b, 0x1a09 */
L011c7:
    TR(0x011c7); CYC(27); AX = 0x1e; /* 0000:11c7 mov ax, 0x1e */
    TR(0x011ca); goto L011f8; /* 0000:11ca jmp 0x11f8 */
L011cd:
    TR(0x011cd); CYC(46); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:11cd xor bx, bx */
    TR(0x011cf); DX = RW(DS_, 0x168a); /* 0000:11cf mov dx, word ptr [0x168a] */
    TR(0x011d3); VH(0x011d3); PUSH(CS_); PUSH(0x11d8); CS_ = SEG(0x15b); goto L02fb3; /* 0000:11d3 lcall 0x15b, 0x1a03 */
L011d8:
    TR(0x011d8); CYC(52); AX = BX; /* 0000:11d8 mov ax, bx */
    TR(0x011da); BX = 0x12; /* 0000:11da mov bx, 0x12 */
    TR(0x011dd); CX = 0xffff; /* 0000:11dd mov cx, 0xffff */
    TR(0x011e0); VH(0x011e0); PUSH(CS_); PUSH(0x11e5); CS_ = SEG(0x15b); goto L02fb9; /* 0000:11e0 lcall 0x15b, 0x1a09 */
L011e5:
    TR(0x011e5); CYC(28); { uint16_t a_ = DX, b_ = BX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:11e5 add dx, bx */
    TR(0x011e7); VH(0x011e7); PUSH(CS_); PUSH(0x11ec); CS_ = SEG(0x15b); goto L02fb9; /* 0000:11e7 lcall 0x15b, 0x1a09 */
L011ec:
    TR(0x011ec); CYC(24); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:11ec xchg bx, ax */
    TR(0x011ed); VH(0x011ed); PUSH(CS_); PUSH(0x11f2); CS_ = SEG(0x15b); goto L02fb9; /* 0000:11ed lcall 0x15b, 0x1a09 */
L011f2:
    TR(0x011f2); CYC(30); AX = RW(DS_, 0x168a); /* 0000:11f2 mov ax, word ptr [0x168a] */
    TR(0x011f5); AX += 0x1e; /* 0000:11f5 add ax, 0x1e */
L011f8:
    TR(0x011f8); CYC(58); WW(DS_, 0x168a, AX); /* 0000:11f8 mov word ptr [0x168a], ax */
    TR(0x011fb); /* 0000:11fb cmp word ptr [0x168a], 0x96 */
    TR(0x01201); if ((int16_t)RW(DS_, 0x168a) <= (int16_t)0x96) goto L011cd; /* 0000:1201 jle 0x11cd */
L01203:
    TR(0x01203); CYC(64); BX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:1203 xor bx, bx */
    TR(0x01205); DX = 0x15; /* 0000:1205 mov dx, 0x15 */
    TR(0x01208); CX = 0x2; /* 0000:1208 mov cx, 2 */
    TR(0x0120b); AX = 0x3; /* 0000:120b mov ax, 3 */
    TR(0x0120e); VH(0x0120e); PUSH(CS_); PUSH(0x1213); CS_ = SEG(0x15b); goto L032c6; /* 0000:120e lcall 0x15b, 0x1d16 */
L01213:
    TR(0x01213); CYC(44); BX = 0x122; /* 0000:1213 mov bx, 0x122 */
    TR(0x01216); DX = 0x9b; /* 0000:1216 mov dx, 0x9b */
    TR(0x01219); VH(0x01219); PUSH(CS_); PUSH(0x121e); CS_ = SEG(0x15b); goto L02fb3; /* 0000:1219 lcall 0x15b, 0x1a03 */
L0121e:
    TR(0x0121e); CYC(44); BX = 0x13f; /* 0000:121e mov bx, 0x13f */
    TR(0x01221); CX = 0xffff; /* 0000:1221 mov cx, 0xffff */
    TR(0x01224); VH(0x01224); PUSH(CS_); PUSH(0x1229); CS_ = SEG(0x15b); goto L02fb9; /* 0000:1224 lcall 0x15b, 0x1a09 */
L01229:
    TR(0x01229); CYC(44); BX = 0x122; /* 0000:1229 mov bx, 0x122 */
    TR(0x0122c); DX = 0x9b; /* 0000:122c mov dx, 0x9b */
    TR(0x0122f); VH(0x0122f); PUSH(CS_); PUSH(0x1234); CS_ = SEG(0x15b); goto L02fb3; /* 0000:122f lcall 0x15b, 0x1a03 */
L01234:
    TR(0x01234); CYC(44); DX = 0xb9; /* 0000:1234 mov dx, 0xb9 */
    TR(0x01237); CX = 0xffff; /* 0000:1237 mov cx, 0xffff */
    TR(0x0123a); VH(0x0123a); PUSH(CS_); PUSH(0x123f); CS_ = SEG(0x15b); goto L02fb9; /* 0000:123a lcall 0x15b, 0x1a09 */
L0123f:
    TR(0x0123f); CYC(56); BX = 0x13f; /* 0000:123f mov bx, 0x13f */
    TR(0x01242); DX = 0xb9; /* 0000:1242 mov dx, 0xb9 */
    TR(0x01245); CX = 0xffff; /* 0000:1245 mov cx, 0xffff */
    TR(0x01248); VH(0x01248); PUSH(CS_); PUSH(0x124d); CS_ = SEG(0x15b); goto L02fb9; /* 0000:1248 lcall 0x15b, 0x1a09 */
L0124d:
    TR(0x0124d); CYC(68); BX = 0x136; /* 0000:124d mov bx, 0x136 */
    TR(0x01250); DX = 0xbb; /* 0000:1250 mov dx, 0xbb */
    TR(0x01253); CX = 0xb; /* 0000:1253 mov cx, 0xb */
    TR(0x01256); AX = 0x2; /* 0000:1256 mov ax, 2 */
    TR(0x01259); VH(0x01259); PUSH(CS_); PUSH(0x125e); CS_ = SEG(0x15b); goto L03474; /* 0000:1259 lcall 0x15b, 0x1ec4 */
L0125e:
    TR(0x0125e); CYC(68); BX = 0x136; /* 0000:125e mov bx, 0x136 */
    TR(0x01261); DX = 0xbb; /* 0000:1261 mov dx, 0xbb */
    TR(0x01264); CX = 0x1; /* 0000:1264 mov cx, 1 */
    TR(0x01267); AX = 0x2; /* 0000:1267 mov ax, 2 */
    TR(0x0126a); VH(0x0126a); PUSH(CS_); PUSH(0x126f); CS_ = SEG(0x15b); goto L032c6; /* 0000:126a lcall 0x15b, 0x1d16 */
L0126f:
    TR(0x0126f); CYC(64); BX = 0x136; /* 0000:126f mov bx, 0x136 */
    TR(0x01272); DX = 0xbb; /* 0000:1272 mov dx, 0xbb */
    TR(0x01275); CX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:1275 xor cx, cx */
    TR(0x01277); AX = 0x2; /* 0000:1277 mov ax, 2 */
    TR(0x0127a); VH(0x0127a); PUSH(CS_); PUSH(0x127f); CS_ = SEG(0x15b); goto L032c6; /* 0000:127a lcall 0x15b, 0x1d16 */
L0127f:
    TR(0x0127f); CYC(68); BX = 0x136; /* 0000:127f mov bx, 0x136 */
    TR(0x01282); DX = 0xbb; /* 0000:1282 mov dx, 0xbb */
    TR(0x01285); CX = 0x4; /* 0000:1285 mov cx, 4 */
    TR(0x01288); AX = 0x2; /* 0000:1288 mov ax, 2 */
    TR(0x0128b); VH(0x0128b); PUSH(CS_); PUSH(0x1290); CS_ = SEG(0x15b); goto L03474; /* 0000:128b lcall 0x15b, 0x1ec4 */
L01290:
    TR(0x01290); CYC(68); BX = 0x136; /* 0000:1290 mov bx, 0x136 */
    TR(0x01293); DX = 0xbb; /* 0000:1293 mov dx, 0xbb */
    TR(0x01296); CX = 0x3; /* 0000:1296 mov cx, 3 */
    TR(0x01299); AX = 0x2; /* 0000:1299 mov ax, 2 */
    TR(0x0129c); VH(0x0129c); PUSH(CS_); PUSH(0x12a1); CS_ = SEG(0x15b); goto L032c6; /* 0000:129c lcall 0x15b, 0x1d16 */
L012a1:
    TR(0x012a1); CYC(32); BX = 0x17f8; /* 0000:12a1 mov bx, 0x17f8 */
    TR(0x012a4); VH(0x012a4); PUSH(CS_); PUSH(0x12a9); CS_ = SEG(0x15b); goto L0344e; /* 0000:12a4 lcall 0x15b, 0x1e9e */
L012a9:
    TR(0x012a9); CYC(32); BX = 0x17fc; /* 0000:12a9 mov bx, 0x17fc */
    TR(0x012ac); VH(0x012ac); PUSH(CS_); PUSH(0x12b1); CS_ = SEG(0x15b); goto L03457; /* 0000:12ac lcall 0x15b, 0x1ea7 */
L012b1:
    TR(0x012b1); CYC(68); BX = 0x136; /* 0000:12b1 mov bx, 0x136 */
    TR(0x012b4); DX = 0xbb; /* 0000:12b4 mov dx, 0xbb */
    TR(0x012b7); CX = 0xd; /* 0000:12b7 mov cx, 0xd */
    TR(0x012ba); AX = 0x3; /* 0000:12ba mov ax, 3 */
    TR(0x012bd); VH(0x012bd); PUSH(CS_); PUSH(0x12c2); CS_ = SEG(0x15b); goto L03474; /* 0000:12bd lcall 0x15b, 0x1ec4 */
L012c2:
    TR(0x012c2); CYC(64); BX = 0x123; /* 0000:12c2 mov bx, 0x123 */
    TR(0x012c5); DX = 0x9c; /* 0000:12c5 mov dx, 0x9c */
    TR(0x012c8); CX = 0x3; /* 0000:12c8 mov cx, 3 */
    TR(0x012cb); AX = CX; /* 0000:12cb mov ax, cx */
    TR(0x012cd); VH(0x012cd); PUSH(CS_); PUSH(0x12d2); CS_ = SEG(0x15b); goto L032c6; /* 0000:12cd lcall 0x15b, 0x1d16 */
L012d2:
    TR(0x012d2); CYC(44); BX = 0x12c; /* 0000:12d2 mov bx, 0x12c */
    TR(0x012d5); DX = 0xa5; /* 0000:12d5 mov dx, 0xa5 */
    TR(0x012d8); VH(0x012d8); PUSH(CS_); PUSH(0x12dd); CS_ = SEG(0x15b); goto L02fb3; /* 0000:12d8 lcall 0x15b, 0x1a03 */
L012dd:
    TR(0x012dd); CYC(44); BX = 0x138; /* 0000:12dd mov bx, 0x138 */
    TR(0x012e0); CX = 0x2; /* 0000:12e0 mov cx, 2 */
    TR(0x012e3); VH(0x012e3); PUSH(CS_); PUSH(0x12e8); CS_ = SEG(0x15b); goto L02fb9; /* 0000:12e3 lcall 0x15b, 0x1a09 */
L012e8:
    TR(0x012e8); CYC(44); BX = 0x12c; /* 0000:12e8 mov bx, 0x12c */
    TR(0x012eb); DX = 0xa6; /* 0000:12eb mov dx, 0xa6 */
    TR(0x012ee); VH(0x012ee); PUSH(CS_); PUSH(0x12f3); CS_ = SEG(0x15b); goto L02fb3; /* 0000:12ee lcall 0x15b, 0x1a03 */
L012f3:
    TR(0x012f3); CYC(44); BX = 0x138; /* 0000:12f3 mov bx, 0x138 */
    TR(0x012f6); CX = 0x2; /* 0000:12f6 mov cx, 2 */
    TR(0x012f9); VH(0x012f9); PUSH(CS_); PUSH(0x12fe); CS_ = SEG(0x15b); goto L02fb9; /* 0000:12f9 lcall 0x15b, 0x1a09 */
L012fe:
    TR(0x012fe); CYC(44); BX = 0x12c; /* 0000:12fe mov bx, 0x12c */
    TR(0x01301); DX = 0xa7; /* 0000:1301 mov dx, 0xa7 */
    TR(0x01304); VH(0x01304); PUSH(CS_); PUSH(0x1309); CS_ = SEG(0x15b); goto L02fb3; /* 0000:1304 lcall 0x15b, 0x1a03 */
L01309:
    TR(0x01309); CYC(44); BX = 0x138; /* 0000:1309 mov bx, 0x138 */
    TR(0x0130c); CX = 0x2; /* 0000:130c mov cx, 2 */
    TR(0x0130f); VH(0x0130f); PUSH(CS_); PUSH(0x1314); CS_ = SEG(0x15b); goto L02fb9; /* 0000:130f lcall 0x15b, 0x1a09 */
L01314:
    TR(0x01314); CYC(44); BX = 0x131; /* 0000:1314 mov bx, 0x131 */
    TR(0x01317); DX = 0xa0; /* 0000:1317 mov dx, 0xa0 */
    TR(0x0131a); VH(0x0131a); PUSH(CS_); PUSH(0x131f); CS_ = SEG(0x15b); goto L02fb3; /* 0000:131a lcall 0x15b, 0x1a03 */
L0131f:
    TR(0x0131f); CYC(44); DX = 0xac; /* 0000:131f mov dx, 0xac */
    TR(0x01322); CX = 0x2; /* 0000:1322 mov cx, 2 */
    TR(0x01325); VH(0x01325); PUSH(CS_); PUSH(0x132a); CS_ = SEG(0x15b); goto L02fb9; /* 0000:1325 lcall 0x15b, 0x1a09 */
L0132a:
    TR(0x0132a); CYC(44); BX = 0x132; /* 0000:132a mov bx, 0x132 */
    TR(0x0132d); DX = 0xa0; /* 0000:132d mov dx, 0xa0 */
    TR(0x01330); VH(0x01330); PUSH(CS_); PUSH(0x1335); CS_ = SEG(0x15b); goto L02fb3; /* 0000:1330 lcall 0x15b, 0x1a03 */
L01335:
    TR(0x01335); CYC(44); DX = 0xac; /* 0000:1335 mov dx, 0xac */
    TR(0x01338); CX = 0x2; /* 0000:1338 mov cx, 2 */
    TR(0x0133b); VH(0x0133b); PUSH(CS_); PUSH(0x1340); CS_ = SEG(0x15b); goto L02fb9; /* 0000:133b lcall 0x15b, 0x1a09 */
L01340:
    TR(0x01340); CYC(44); BX = 0x133; /* 0000:1340 mov bx, 0x133 */
    TR(0x01343); DX = 0xa0; /* 0000:1343 mov dx, 0xa0 */
    TR(0x01346); VH(0x01346); PUSH(CS_); PUSH(0x134b); CS_ = SEG(0x15b); goto L02fb3; /* 0000:1346 lcall 0x15b, 0x1a03 */
L0134b:
    TR(0x0134b); CYC(44); DX = 0xac; /* 0000:134b mov dx, 0xac */
    TR(0x0134e); CX = 0x2; /* 0000:134e mov cx, 2 */
    TR(0x01351); VH(0x01351); PUSH(CS_); PUSH(0x1356); CS_ = SEG(0x15b); goto L02fb9; /* 0000:1351 lcall 0x15b, 0x1a09 */
L01356:
    TR(0x01356); CYC(52); /* 0000:1356 nop  */
    TR(0x01357); /* 0000:1357 nop  */
    TR(0x01358); /* 0000:1358 nop  */
    TR(0x01359); /* 0000:1359 nop  */
    TR(0x0135a); /* 0000:135a nop  */
    TR(0x0135b); BX = 0x1356; /* 0000:135b mov bx, 0x1356 */
    TR(0x0135e); VH(0x0135e); PUSH(CS_); PUSH(0x1363); CS_ = SEG(0x15b); goto L02cb9; /* 0000:135e lcall 0x15b, 0x1709 */
L01363:
    TR(0x01363); CYC(27); AX = 0x1; /* 0000:1363 mov ax, 1 */
    TR(0x01366); goto L01396; /* 0000:1366 jmp 0x1396 */
L01369:
    TR(0x01369); CYC(78); BX = RW(DS_, 0x168a); /* 0000:1369 mov bx, word ptr [0x168a] */
    TR(0x0136d); DX = BX; /* 0000:136d mov dx, bx */
    TR(0x0136f); BX <<= 1; /* 0000:136f shl bx, 1 */
    TR(0x01371); CX = BX; /* 0000:1371 mov cx, bx */
    TR(0x01373); { uint16_t a_ = BX, b_ = 0xba2; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:1373 add bx, 0xba2 */
    TR(0x01377); VH(0x01377); PUSH(CS_); PUSH(0x137c); CS_ = SEG(0x15b); goto L02cf1; /* 0000:1377 lcall 0x15b, 0x1741 */
L0137c:
    TR(0x0137c); CYC(60); BX = CX; /* 0000:137c mov bx, cx */
    TR(0x0137e); { uint16_t a_ = CX, b_ = 0xbda; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:137e add cx, 0xbda */
    TR(0x01382); AX = BX; /* 0000:1382 mov ax, bx */
    TR(0x01384); BX = CX; /* 0000:1384 mov bx, cx */
    TR(0x01386); VH(0x01386); PUSH(CS_); PUSH(0x138b); CS_ = SEG(0x15b); goto L02cf1; /* 0000:1386 lcall 0x15b, 0x1741 */
L0138b:
    TR(0x0138b); CYC(36); { uint16_t a_ = AX, b_ = 0xc12; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:138b add ax, 0xc12 */
    TR(0x0138e); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:138e xchg bx, ax */
    TR(0x0138f); VH(0x0138f); PUSH(CS_); PUSH(0x1394); CS_ = SEG(0x15b); goto L02cf1; /* 0000:138f lcall 0x15b, 0x1741 */
L01394:
    TR(0x01394); CYC(8); DX++; /* 0000:1394 inc dx */
    TR(0x01395); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:1395 xchg dx, ax */
L01396:
    TR(0x01396); CYC(58); WW(DS_, 0x168a, AX); /* 0000:1396 mov word ptr [0x168a], ax */
    TR(0x01399); /* 0000:1399 cmp word ptr [0x168a], 0x1b */
    TR(0x0139e); if ((int16_t)RW(DS_, 0x168a) <= (int16_t)0x1b) goto L01369; /* 0000:139e jle 0x1369 */
L013a0:
    TR(0x013a0); CYC(35); /* 0000:13a0 nop  */
    TR(0x013a1); /* 0000:13a1 nop  */
    TR(0x013a2); AX = 0x1; /* 0000:13a2 mov ax, 1 */
    TR(0x013a5); goto L013c8; /* 0000:13a5 jmp 0x13c8 */
L013a8:
    TR(0x013a8); CYC(70); BX = RW(DS_, 0x168a); /* 0000:13a8 mov bx, word ptr [0x168a] */
    TR(0x013ac); BX <<= 1; /* 0000:13ac shl bx, 1 */
    TR(0x013ae); DX = BX; /* 0000:13ae mov dx, bx */
    TR(0x013b0); { uint16_t a_ = BX, b_ = 0xc82; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:13b0 add bx, 0xc82 */
    TR(0x013b4); VH(0x013b4); PUSH(CS_); PUSH(0x13b9); CS_ = SEG(0x15b); goto L02cf1; /* 0000:13b4 lcall 0x15b, 0x1741 */
L013b9:
    TR(0x013b9); CYC(44); { uint16_t a_ = DX, b_ = 0xc98; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:13b9 add dx, 0xc98 */
    TR(0x013bd); BX = DX; /* 0000:13bd mov bx, dx */
    TR(0x013bf); VH(0x013bf); PUSH(CS_); PUSH(0x13c4); CS_ = SEG(0x15b); goto L02cf1; /* 0000:13bf lcall 0x15b, 0x1741 */
L013c4:
    TR(0x013c4); CYC(22); AX = RW(DS_, 0x168a); /* 0000:13c4 mov ax, word ptr [0x168a] */
    TR(0x013c7); AX++; /* 0000:13c7 inc ax */
L013c8:
    TR(0x013c8); CYC(58); WW(DS_, 0x168a, AX); /* 0000:13c8 mov word ptr [0x168a], ax */
    TR(0x013cb); { uint16_t a_ = RW(DS_, 0x168a), b_ = 0xa; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:13cb cmp word ptr [0x168a], 0xa */
    TR(0x013d0); if (ZF || SF != OF) goto L013a8; /* 0000:13d0 jle 0x13a8 */
L013d2:
    TR(0x013d2); CYC(20); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:13d2 ret  */
L01451:
    TR(0x01451); CYC(32); BX = 0x13d3; /* 0000:1451 mov bx, 0x13d3 */
    TR(0x01454); VH(0x01454); PUSH(CS_); PUSH(0x1459); CS_ = SEG(0x15b); goto L02cb9; /* 0000:1454 lcall 0x15b, 0x1709 */
L01459:
    TR(0x01459); CYC(23); AX = 0; /* 0000:1459 xor ax, ax */
    TR(0x0145b); goto L01471; /* 0000:145b jmp 0x1471 */
L0145e:
    TR(0x0145e); CYC(70); BX = RW(DS_, 0x168a); /* 0000:145e mov bx, word ptr [0x168a] */
    TR(0x01462); DX = BX; /* 0000:1462 mov dx, bx */
    TR(0x01464); BX <<= 1; /* 0000:1464 shl bx, 1 */
    TR(0x01466); { uint16_t a_ = BX, b_ = 0xcae; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:1466 add bx, 0xcae */
    TR(0x0146a); VH(0x0146a); PUSH(CS_); PUSH(0x146f); CS_ = SEG(0x15b); goto L02cf1; /* 0000:146a lcall 0x15b, 0x1741 */
L0146f:
    TR(0x0146f); CYC(8); DX++; /* 0000:146f inc dx */
    TR(0x01470); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:1470 xchg dx, ax */
L01471:
    TR(0x01471); CYC(58); WW(DS_, 0x168a, AX); /* 0000:1471 mov word ptr [0x168a], ax */
    TR(0x01474); /* 0000:1474 cmp word ptr [0x168a], 0x4e8 */
    TR(0x0147a); if ((int16_t)RW(DS_, 0x168a) <= (int16_t)0x4e8) goto L0145e; /* 0000:147a jle 0x145e */
L0147c:
    TR(0x0147c); CYC(15); goto L0116e; /* 0000:147c jmp 0x116e */
L0147f:
    TR(0x0147f); CYC(15); goto L01482; /* 0000:147f jmp 0x1482 */
L01482:
    TR(0x01482); CYC(20); VH(0x01482); PUSH(CS_); PUSH(0x1487); CS_ = SEG(0x15b); goto L01d39; /* 0000:1482 lcall 0x15b, 0x789 */
L01487:
    TR(0x01487); CYC(28); BX = 0; /* 0000:1487 xor bx, bx */
    TR(0x01489); VH(0x01489); PUSH(CS_); PUSH(0x148e); CS_ = SEG(0x15b); goto L02009; /* 0000:1489 lcall 0x15b, 0xa59 */
L0148e:
    TR(0x0148e); CYC(32); BX = 0x7; /* 0000:148e mov bx, 7 */
    TR(0x01491); VH(0x01491); PUSH(CS_); PUSH(0x1496); CS_ = SEG(0x15b); goto L01dd0; /* 0000:1491 lcall 0x15b, 0x820 */
L01496:
    TR(0x01496); CYC(32); BX = 0x28; /* 0000:1496 mov bx, 0x28 */
    TR(0x01499); VH(0x01499); PUSH(CS_); PUSH(0x149e); CS_ = SEG(0x15b); goto L03bdb; /* 0000:1499 lcall 0x15b, 0x262b */
L0149e:
    TR(0x0149e); CYC(20); VH(0x0149e); PUSH(CS_); PUSH(0x14a3); CS_ = SEG(0x15b); goto L03bf1; /* 0000:149e lcall 0x15b, 0x2641 */
L014a3:
    TR(0x014a3); CYC(32); BX = 0x1800; /* 0000:14a3 mov bx, 0x1800 */
    TR(0x014a6); VH(0x014a6); PUSH(CS_); PUSH(0x14ab); CS_ = SEG(0x15b); goto L036c5; /* 0000:14a6 lcall 0x15b, 0x2115 */
L014ab:
    TR(0x014ab); CYC(20); VH(0x014ab); PUSH(CS_); PUSH(0x14b0); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14ab lcall 0x15b, 0x2641 */
L014b0:
    TR(0x014b0); CYC(32); BX = 0x1820; /* 0000:14b0 mov bx, 0x1820 */
    TR(0x014b3); VH(0x014b3); PUSH(CS_); PUSH(0x14b8); CS_ = SEG(0x15b); goto L036c5; /* 0000:14b3 lcall 0x15b, 0x2115 */
L014b8:
    TR(0x014b8); CYC(20); VH(0x014b8); PUSH(CS_); PUSH(0x14bd); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14b8 lcall 0x15b, 0x2641 */
L014bd:
    TR(0x014bd); CYC(32); BX = 0x1842; /* 0000:14bd mov bx, 0x1842 */
    TR(0x014c0); VH(0x014c0); PUSH(CS_); PUSH(0x14c5); CS_ = SEG(0x15b); goto L036c5; /* 0000:14c0 lcall 0x15b, 0x2115 */
L014c5:
    TR(0x014c5); CYC(20); VH(0x014c5); PUSH(CS_); PUSH(0x14ca); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14c5 lcall 0x15b, 0x2641 */
L014ca:
    TR(0x014ca); CYC(32); BX = 0x1854; /* 0000:14ca mov bx, 0x1854 */
    TR(0x014cd); VH(0x014cd); PUSH(CS_); PUSH(0x14d2); CS_ = SEG(0x15b); goto L036c5; /* 0000:14cd lcall 0x15b, 0x2115 */
L014d2:
    TR(0x014d2); CYC(20); VH(0x014d2); PUSH(CS_); PUSH(0x14d7); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14d2 lcall 0x15b, 0x2641 */
L014d7:
    TR(0x014d7); CYC(32); BX = 0x1858; /* 0000:14d7 mov bx, 0x1858 */
    TR(0x014da); VH(0x014da); PUSH(CS_); PUSH(0x14df); CS_ = SEG(0x15b); goto L036c5; /* 0000:14da lcall 0x15b, 0x2115 */
L014df:
    TR(0x014df); CYC(20); VH(0x014df); PUSH(CS_); PUSH(0x14e4); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14df lcall 0x15b, 0x2641 */
L014e4:
    TR(0x014e4); CYC(32); BX = 0x1874; /* 0000:14e4 mov bx, 0x1874 */
    TR(0x014e7); VH(0x014e7); PUSH(CS_); PUSH(0x14ec); CS_ = SEG(0x15b); goto L036c5; /* 0000:14e7 lcall 0x15b, 0x2115 */
L014ec:
    TR(0x014ec); CYC(20); VH(0x014ec); PUSH(CS_); PUSH(0x14f1); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14ec lcall 0x15b, 0x2641 */
L014f1:
    TR(0x014f1); CYC(32); BX = 0x1854; /* 0000:14f1 mov bx, 0x1854 */
    TR(0x014f4); VH(0x014f4); PUSH(CS_); PUSH(0x14f9); CS_ = SEG(0x15b); goto L036c5; /* 0000:14f4 lcall 0x15b, 0x2115 */
L014f9:
    TR(0x014f9); CYC(20); VH(0x014f9); PUSH(CS_); PUSH(0x14fe); CS_ = SEG(0x15b); goto L03bf1; /* 0000:14f9 lcall 0x15b, 0x2641 */
L014fe:
    TR(0x014fe); CYC(32); BX = 0x188e; /* 0000:14fe mov bx, 0x188e */
    TR(0x01501); VH(0x01501); PUSH(CS_); PUSH(0x1506); CS_ = SEG(0x15b); goto L036c5; /* 0000:1501 lcall 0x15b, 0x2115 */
L01506:
    TR(0x01506); CYC(20); VH(0x01506); PUSH(CS_); PUSH(0x150b); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1506 lcall 0x15b, 0x2641 */
L0150b:
    TR(0x0150b); CYC(32); BX = 0x1854; /* 0000:150b mov bx, 0x1854 */
    TR(0x0150e); VH(0x0150e); PUSH(CS_); PUSH(0x1513); CS_ = SEG(0x15b); goto L036c5; /* 0000:150e lcall 0x15b, 0x2115 */
L01513:
    TR(0x01513); CYC(20); VH(0x01513); PUSH(CS_); PUSH(0x1518); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1513 lcall 0x15b, 0x2641 */
L01518:
    TR(0x01518); CYC(32); BX = 0x189a; /* 0000:1518 mov bx, 0x189a */
    TR(0x0151b); VH(0x0151b); PUSH(CS_); PUSH(0x1520); CS_ = SEG(0x15b); goto L036c5; /* 0000:151b lcall 0x15b, 0x2115 */
L01520:
    TR(0x01520); CYC(20); VH(0x01520); PUSH(CS_); PUSH(0x1525); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1520 lcall 0x15b, 0x2641 */
L01525:
    TR(0x01525); CYC(32); BX = 0x18aa; /* 0000:1525 mov bx, 0x18aa */
    TR(0x01528); VH(0x01528); PUSH(CS_); PUSH(0x152d); CS_ = SEG(0x15b); goto L036c5; /* 0000:1528 lcall 0x15b, 0x2115 */
L0152d:
    TR(0x0152d); CYC(20); VH(0x0152d); PUSH(CS_); PUSH(0x1532); CS_ = SEG(0x15b); goto L03bf1; /* 0000:152d lcall 0x15b, 0x2641 */
L01532:
    TR(0x01532); CYC(32); BX = 0x18c6; /* 0000:1532 mov bx, 0x18c6 */
    TR(0x01535); VH(0x01535); PUSH(CS_); PUSH(0x153a); CS_ = SEG(0x15b); goto L036c5; /* 0000:1535 lcall 0x15b, 0x2115 */
L0153a:
    TR(0x0153a); CYC(20); VH(0x0153a); PUSH(CS_); PUSH(0x153f); CS_ = SEG(0x15b); goto L03bf1; /* 0000:153a lcall 0x15b, 0x2641 */
L0153f:
    TR(0x0153f); CYC(32); BX = 0x18dc; /* 0000:153f mov bx, 0x18dc */
    TR(0x01542); VH(0x01542); PUSH(CS_); PUSH(0x1547); CS_ = SEG(0x15b); goto L036c5; /* 0000:1542 lcall 0x15b, 0x2115 */
L01547:
    TR(0x01547); CYC(20); VH(0x01547); PUSH(CS_); PUSH(0x154c); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1547 lcall 0x15b, 0x2641 */
L0154c:
    TR(0x0154c); CYC(32); BX = 0x1854; /* 0000:154c mov bx, 0x1854 */
    TR(0x0154f); VH(0x0154f); PUSH(CS_); PUSH(0x1554); CS_ = SEG(0x15b); goto L036c5; /* 0000:154f lcall 0x15b, 0x2115 */
L01554:
    TR(0x01554); CYC(20); VH(0x01554); PUSH(CS_); PUSH(0x1559); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1554 lcall 0x15b, 0x2641 */
L01559:
    TR(0x01559); CYC(32); BX = 0x18e8; /* 0000:1559 mov bx, 0x18e8 */
    TR(0x0155c); VH(0x0155c); PUSH(CS_); PUSH(0x1561); CS_ = SEG(0x15b); goto L036c5; /* 0000:155c lcall 0x15b, 0x2115 */
L01561:
    TR(0x01561); CYC(32); BX = 0x19; /* 0000:1561 mov bx, 0x19 */
    TR(0x01564); VH(0x01564); PUSH(CS_); PUSH(0x1569); CS_ = SEG(0x15b); goto L02217; /* 0000:1564 lcall 0x15b, 0xc67 */
L01569:
    TR(0x01569); CYC(32); BX = 0x1; /* 0000:1569 mov bx, 1 */
    TR(0x0156c); VH(0x0156c); PUSH(CS_); PUSH(0x1571); CS_ = SEG(0x15b); goto L02231; /* 0000:156c lcall 0x15b, 0xc81 */
L01571:
    TR(0x01571); CYC(20); VH(0x01571); PUSH(CS_); PUSH(0x1576); CS_ = SEG(0x15b); goto L03bf1; /* 0000:1571 lcall 0x15b, 0x2641 */
L01576:
    TR(0x01576); CYC(32); BX = 0x190a; /* 0000:1576 mov bx, 0x190a */
    TR(0x01579); VH(0x01579); PUSH(CS_); PUSH(0x157e); CS_ = SEG(0x15b); goto L036b1; /* 0000:1579 lcall 0x15b, 0x2101 */
L0157e:
    TR(0x0157e); CYC(20); VH(0x0157e); PUSH(CS_); PUSH(0x1583); CS_ = SEG(0x15b); goto L02aad; /* 0000:157e lcall 0x15b, 0x14fd */
L01583:
    TR(0x01583); CYC(40); DX = BX; /* 0000:1583 mov dx, bx */
    TR(0x01585); BX = 0x1b; /* 0000:1585 mov bx, 0x1b */
    TR(0x01588); VH(0x01588); PUSH(CS_); PUSH(0x158d); CS_ = SEG(0x15b); goto L02aca; /* 0000:1588 lcall 0x15b, 0x151a */
L0158d:
    TR(0x0158d); CYC(24); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:158d xchg dx, ax */
    TR(0x0158e); VH(0x0158e); PUSH(CS_); PUSH(0x1593); CS_ = SEG(0x15b); goto L021ec; /* 0000:158e lcall 0x15b, 0xc3c */
L01593:
    TR(0x01593); CYC(12); if (!ZF) goto L0157e; /* 0000:1593 jne 0x157e */
    TR(0x01595); CYC(20); VH(0x01595); PUSH(CS_); PUSH(0x159a); CS_ = SEG(0x15b); goto L01d39; /* 0000:1595 lcall 0x15b, 0x789 */
L0159a:
    TR(0x0159a); CYC(28); BX = 0; /* 0000:159a xor bx, bx */
    TR(0x0159c); VH(0x0159c); PUSH(CS_); PUSH(0x15a1); CS_ = SEG(0x15b); goto L02009; /* 0000:159c lcall 0x15b, 0xa59 */
L015a1:
    TR(0x015a1); CYC(32); BX = 0x50; /* 0000:15a1 mov bx, 0x50 */
    TR(0x015a4); VH(0x015a4); PUSH(CS_); PUSH(0x15a9); CS_ = SEG(0x15b); goto L03bdb; /* 0000:15a4 lcall 0x15b, 0x262b */
L015a9:
    TR(0x015a9); CYC(20); VH(0x015a9); PUSH(CS_); PUSH(0x15ae); CS_ = SEG(0x15b); goto L02764; /* 0000:15a9 lcall 0x15b, 0x11b4 */
L015ae:
    TR(0x015ae); CYC(20); VH(0x015ae); PUSH(CS_); PUSH(0x15b3); CS_ = SEG(0x15b); goto L0275b; /* 0000:15ae lcall 0x15b, 0x11ab */
    bb_fault(0x015b3, 3);

/* ---- f_015b_002f */
L015df:
    TR(0x015df); CYC(116); PUSH(BP); /* 015b:002f push bp */
    TR(0x015e0); PUSH(SI); /* 015b:0030 push si */
    TR(0x015e1); PUSH(DI); /* 015b:0031 push di */
    TR(0x015e2); do_int(0x10); /* 015b:0032 int 0x10 */
L015e4:
    TR(0x015e4); CYC(24); DI = POP(); /* 015b:0034 pop di */
    TR(0x015e5); SI = POP(); /* 015b:0035 pop si */
L015e6:
    TR(0x015e6); CYC(32); BP = POP(); /* 015b:0036 pop bp */
    TR(0x015e7); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0037 ret  */
L015ea:
    TR(0x015ea); CYC(33); WW(DS_, 0xe, BX); /* 015b:003a mov word ptr [0xe], bx */
    TR(0x015ee); goto L02505; /* 015b:003e jmp 0x2505 */

/* ---- f_015b_007a */
L0162a:
    TR(0x0162a); CYC(31); AH = 0xf; /* 015b:007a mov ah, 0xf */
    TR(0x0162c); PUSH(0x007f); goto L015df; /* 015b:007c call 0x15df */
L0162f:
    TR(0x0162f); CYC(62); BX = 0x47; /* 015b:007f mov bx, 0x47 */
    TR(0x01632); AL = RB(DS_, (uint16_t)(BX + AL)); /* 015b:0082 xlatb  */
    TR(0x01633); PUSH(AX); /* 015b:0083 push ax */
    TR(0x01634); AH = 0x0; /* 015b:0084 mov ah, 0 */
    TR(0x01636); PUSH(0x0089); goto L015df; /* 015b:0086 call 0x15df */
L01639:
    TR(0x01639); CYC(68); AX = POP(); /* 015b:0089 pop ax */
    TR(0x0163a); WB(DS_, 0x50, AL); /* 015b:008a mov byte ptr [0x50], al */
    TR(0x0163d); WB(DS_, 0x4f, AL); /* 015b:008d mov byte ptr [0x4f], al */
    TR(0x01640); AH = 0x28; /* 015b:0090 mov ah, 0x28 */
    TR(0x01642); { uint8_t a_ = AL, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:0092 cmp al, 2 */
    TR(0x01644); if (CF) goto L01653; /* 015b:0094 jb 0x1653 */
L01646:
    TR(0x01646); CYC(28); AH = 0x50; /* 015b:0096 mov ah, 0x50 */
    TR(0x01648); { uint8_t a_ = AL, b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:0098 cmp al, 7 */
    TR(0x0164a); if (!ZF) goto L01653; /* 015b:009a jne 0x1653 */
    TR(0x0164c); CYC(30); CX = 0xc0b; /* 015b:009c mov cx, 0xc0b */
    TR(0x0164f); WW(DS_, 0x56, CX); /* 015b:009f mov word ptr [0x56], cx */
L01653:
    TR(0x01653); CYC(39); WB(DS_, 0x602, AH); /* 015b:00a3 mov byte ptr [0x602], ah */
    TR(0x01657); PUSH(0x00aa); goto L019c8; /* 015b:00a7 call 0x19c8 */
L0165a:
    TR(0x0165a); CYC(863); IF_ = 0; /* 015b:00aa cli  */
    TR(0x0165b); AX = DS_; /* 015b:00ab mov ax, ds */
    TR(0x0165d); PUSH(DS_); /* 015b:00ad push ds */
    TR(0x0165e); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:00ae xor dx, dx */
    TR(0x01660); DS_ = DX; /* 015b:00b0 mov ds, dx */
    TR(0x01662); WW(DS_, 0x510, AX); /* 015b:00b2 mov word ptr [0x510], ax */
    TR(0x01665); AX = RW(DS_, 0x0); /* 015b:00b5 mov ax, word ptr [0] */
    TR(0x01668); WW(ES_, 0x5e2, AX); /* 015b:00b8 mov word ptr es:[0x5e2], ax */
    TR(0x0166c); AX = RW(DS_, 0x2); /* 015b:00bc mov ax, word ptr [2] */
    TR(0x0166f); WW(ES_, 0x5e4, AX); /* 015b:00bf mov word ptr es:[0x5e4], ax */
    TR(0x01673); AX = RW(DS_, 0x10); /* 015b:00c3 mov ax, word ptr [0x10] */
    TR(0x01676); WW(ES_, 0x5e6, AX); /* 015b:00c6 mov word ptr es:[0x5e6], ax */
    TR(0x0167a); AX = RW(DS_, 0x12); /* 015b:00ca mov ax, word ptr [0x12] */
    TR(0x0167d); WW(ES_, 0x5e8, AX); /* 015b:00cd mov word ptr es:[0x5e8], ax */
    TR(0x01681); WW(DS_, 0x0, 0x106c); /* 015b:00d1 mov word ptr [0], 0x106c */
    TR(0x01687); WW(DS_, 0x2, CS_); /* 015b:00d7 mov word ptr [2], cs */
    TR(0x0168b); WW(DS_, 0x10, 0x1074); /* 015b:00db mov word ptr [0x10], 0x1074 */
    TR(0x01691); WW(DS_, 0x12, CS_); /* 015b:00e1 mov word ptr [0x12], cs */
    TR(0x01695); AX = RW(DS_, 0x410); /* 015b:00e5 mov ax, word ptr [0x410] */
    TR(0x01698); WW(DS_, 0x51e, AX); /* 015b:00e8 mov word ptr [0x51e], ax */
    TR(0x0169b); AX = RW(DS_, 0x412); /* 015b:00eb mov ax, word ptr [0x412] */
    TR(0x0169e); WW(DS_, 0x520, AX); /* 015b:00ee mov word ptr [0x520], ax */
    TR(0x016a1); AX = RW(DS_, 0x90); /* 015b:00f1 mov ax, word ptr [0x90] */
    TR(0x016a4); WW(DS_, 0x51a, AX); /* 015b:00f4 mov word ptr [0x51a], ax */
    TR(0x016a7); AX = RW(DS_, 0x92); /* 015b:00f7 mov ax, word ptr [0x92] */
    TR(0x016aa); WW(DS_, 0x51c, AX); /* 015b:00fa mov word ptr [0x51c], ax */
    TR(0x016ad); AX = RW(DS_, 0x6c); /* 015b:00fd mov ax, word ptr [0x6c] */
    TR(0x016b0); WW(DS_, 0x516, AX); /* 015b:0100 mov word ptr [0x516], ax */
    TR(0x016b3); AX = RW(DS_, 0x6e); /* 015b:0103 mov ax, word ptr [0x6e] */
    TR(0x016b6); WW(DS_, 0x518, AX); /* 015b:0106 mov word ptr [0x518], ax */
    TR(0x016b9); AX = RW(DS_, 0x70); /* 015b:0109 mov ax, word ptr [0x70] */
    TR(0x016bc); WW(DS_, 0x512, AX); /* 015b:010c mov word ptr [0x512], ax */
    TR(0x016bf); AX = RW(DS_, 0x72); /* 015b:010f mov ax, word ptr [0x72] */
    TR(0x016c2); WW(DS_, 0x514, AX); /* 015b:0112 mov word ptr [0x514], ax */
    TR(0x016c5); AX = RW(DS_, 0x24); /* 015b:0115 mov ax, word ptr [0x24] */
    TR(0x016c8); WW(DS_, 0x3bc, AX); /* 015b:0118 mov word ptr [0x3bc], ax */
    TR(0x016cb); AX = RW(DS_, 0x26); /* 015b:011b mov ax, word ptr [0x26] */
    TR(0x016ce); WW(DS_, 0x3be, AX); /* 015b:011e mov word ptr [0x3be], ax */
    TR(0x016d1); WW(DS_, 0x90, 0x354); /* 015b:0121 mov word ptr [0x90], 0x354 */
    TR(0x016d7); WW(DS_, 0x92, CS_); /* 015b:0127 mov word ptr [0x92], cs */
    TR(0x016db); WW(DS_, 0x6c, 0x24b); /* 015b:012b mov word ptr [0x6c], 0x24b */
    TR(0x016e1); WW(DS_, 0x6e, CS_); /* 015b:0131 mov word ptr [0x6e], cs */
    TR(0x016e5); WW(DS_, 0x70, 0x32d); /* 015b:0135 mov word ptr [0x70], 0x32d */
    TR(0x016eb); WW(DS_, 0x72, CS_); /* 015b:013b mov word ptr [0x72], cs */
    TR(0x016ef); AX = RW(DS_, 0x20); /* 015b:013f mov ax, word ptr [0x20] */
    TR(0x016f2); WW(DS_, 0x3c0, AX); /* 015b:0142 mov word ptr [0x3c0], ax */
    TR(0x016f5); AX = RW(DS_, 0x22); /* 015b:0145 mov ax, word ptr [0x22] */
    TR(0x016f8); WW(DS_, 0x3c2, AX); /* 015b:0148 mov word ptr [0x3c2], ax */
    TR(0x016fb); DS_ = POP(); /* 015b:014b pop ds */
    TR(0x016fc); IF_ = 1; /* 015b:014c sti  */
L016fd:
    TR(0x016fd); CYC(12); BX = 0x5ea; /* 015b:014d mov bx, 0x5ea */
L01700:
    TR(0x01700); CYC(91); WW(DS_, 0x45, BX); /* 015b:0150 mov word ptr [0x45], bx */
    TR(0x01704); WW(DS_, (uint16_t)(BX + 0x4), 0x4); /* 015b:0154 mov word ptr [bx + 4], 4 */
    TR(0x01709); CX = 0x5f6; /* 015b:0159 mov cx, 0x5f6 */
    TR(0x0170c); WW(DS_, (uint16_t)(BX + 0x2), CX); /* 015b:015c mov word ptr [bx + 2], cx */
    TR(0x0170f); PUSH(0x0162); goto L01d2d; /* 015b:015f call 0x1d2d */
L01712:
    TR(0x01712); CYC(50); CX += 0x4; /* 015b:0162 add cx, 4 */
    TR(0x01715); WW(DS_, BX, CX); /* 015b:0165 mov word ptr [bx], cx */
    TR(0x01717); PUSH(CS_); PUSH(0x016c); CS_ = SEG(0x15b); goto L01d39; /* 015b:0167 lcall 0x15b, 0x789 */
L0171c:
    TR(0x0171c); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:016c ret  */
L0172b:
    TR(0x0172b); CYC(27); BL = 0x4; /* 015b:017b mov bl, 4 */
    TR(0x0172d); CF = 1; /* 015b:017d stc  */
    TR(0x0172e); goto L01732; /* 015b:017e jmp 0x1732 */
L01730:
    TR(0x01730); CYC(8); BL = 0x3; /* 015b:0180 mov bl, 3 */
L01732:
    TR(0x01732); CYC(23); PUSH(0x0185); goto L0173a; /* 015b:0182 call 0x173a */
L01735:
    TR(0x01735); CYC(16); { uint16_t o_ = RW(DS_, 0xc), s_ = RW(DS_, (uint16_t)(0xc + 2)); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 015b:0185 ljmp [0xc] */

/* ---- f_015b_018a */
L0173a:
    TR(0x0173a); CYC(12); if (CF) goto L0173e; /* 015b:018a jb 0x173e */
    TR(0x0173c); CYC(8); BL = 0x0; /* 015b:018c mov bl, 0 */
L0173e:
    TR(0x0173e); CYC(139); PUSH(BX); /* 015b:018e push bx */
    TR(0x0173f); PUSH(GETFLAGS()); /* 015b:018f pushf  */
    TR(0x01740); PUSH(DS_); /* 015b:0190 push ds */
    TR(0x01741); AX = 0; /* 015b:0191 xor ax, ax */
    TR(0x01743); DS_ = AX; /* 015b:0193 mov ds, ax */
    TR(0x01745); AX = RW(DS_, 0x51e); /* 015b:0195 mov ax, word ptr [0x51e] */
    TR(0x01748); { uint16_t a_ = AX, b_ = RW(DS_, 0x410); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0198 cmp ax, word ptr [0x410] */
    TR(0x0174c); WW(DS_, 0x410, AX); /* 015b:019c mov word ptr [0x410], ax */
    TR(0x0174f); DS_ = POP(); /* 015b:019f pop ds */
    TR(0x01750); PUSH(GETFLAGS()); /* 015b:01a0 pushf  */
    TR(0x01751); PUSH(CS_); PUSH(0x01a6); CS_ = SEG(0x15b); goto L01ea5; /* 015b:01a1 lcall 0x15b, 0x8f5 */
L01756:
    TR(0x01756); CYC(48); SETFLAGS(POP()); /* 015b:01a6 popf  */
    TR(0x01757); AX = RW(DS_, 0x4f); /* 015b:01a7 mov ax, word ptr [0x4f] */
    TR(0x0175a); WB(DS_, 0x50, AL); /* 015b:01aa mov byte ptr [0x50], al */
    TR(0x0175d); if (!ZF) goto L01767; /* 015b:01ad jne 0x1767 */
    TR(0x0175f); CYC(16); SETFLAGS(POP()); /* 015b:01af popf  */
    TR(0x01760); if (CF) goto L01770; /* 015b:01b0 jb 0x1770 */
    TR(0x01762); CYC(20); { uint8_t a_ = AH, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:01b2 cmp ah, al */
    TR(0x01764); if (ZF) goto L01770; /* 015b:01b4 je 0x1770 */
    TR(0x01766); CYC(4); PUSH(GETFLAGS()); /* 015b:01b6 pushf  */
L01767:
    TR(0x01767); CYC(35); SETFLAGS(POP()); /* 015b:01b7 popf  */
    TR(0x01768); AH = 0x0; /* 015b:01b8 mov ah, 0 */
    TR(0x0176a); PUSH(0x01bd); goto L015df; /* 015b:01ba call 0x15df */
L0176d:
    TR(0x0176d); CYC(23); PUSH(0x01c0); goto L01924; /* 015b:01bd call 0x1924 */
L01770:
    TR(0x01770); CYC(91); BX = POP(); /* 015b:01c0 pop bx */
    TR(0x01771); PUSH(DS_); /* 015b:01c1 push ds */
    TR(0x01772); AX = 0; /* 015b:01c2 xor ax, ax */
    TR(0x01774); DS_ = AX; /* 015b:01c4 mov ds, ax */
    TR(0x01776); WB(DS_, 0x501, BL); /* 015b:01c6 mov byte ptr [0x501], bl */
    TR(0x0177a); DS_ = POP(); /* 015b:01ca pop ds */
    TR(0x0177b); PUSH(CS_); PUSH(0x01d0); CS_ = SEG(0x15b); goto L0188a; /* 015b:01cb lcall 0x15b, 0x2da */
L01780:
    TR(0x01780); CYC(48); CX = 0x706; /* 015b:01d0 mov cx, 0x706 */
    TR(0x01783); { uint8_t a_ = RB(DS_, 0x50), b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:01d3 cmp byte ptr [0x50], 7 */
    TR(0x01788); if (!ZF) goto L0178d; /* 015b:01d8 jne 0x178d */
    TR(0x0178a); CYC(12); CX = 0xc0b; /* 015b:01da mov cx, 0xc0b */
L0178d:
    TR(0x0178d); CYC(41); WW(DS_, 0x56, CX); /* 015b:01dd mov word ptr [0x56], cx */
    TR(0x01791); PUSH(0x01e4); goto L019c3; /* 015b:01e1 call 0x19c3 */
L01794:
    TR(0x01794); CYC(603); IF_ = 0; /* 015b:01e4 cli  */
    TR(0x01795); AL = io_in(0x21); /* 015b:01e5 in al, 0x21 */
    TR(0x01797); AL |= 0x18; /* 015b:01e7 or al, 0x18 */
    TR(0x01799); io_out(0x21, AL); /* 015b:01e9 out 0x21, al */
    TR(0x0179b); PUSH(DS_); /* 015b:01eb push ds */
    TR(0x0179c); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:01ec xor ax, ax */
    TR(0x0179e); DS_ = AX; /* 015b:01ee mov ds, ax */
    TR(0x017a0); AX = RW(DS_, 0x51e); /* 015b:01f0 mov ax, word ptr [0x51e] */
    TR(0x017a3); WW(DS_, 0x410, AX); /* 015b:01f3 mov word ptr [0x410], ax */
    TR(0x017a6); AX = RW(DS_, 0x520); /* 015b:01f6 mov ax, word ptr [0x520] */
    TR(0x017a9); WW(DS_, 0x412, AX); /* 015b:01f9 mov word ptr [0x412], ax */
    TR(0x017ac); AX = RW(DS_, 0x51a); /* 015b:01fc mov ax, word ptr [0x51a] */
    TR(0x017af); WW(DS_, 0x90, AX); /* 015b:01ff mov word ptr [0x90], ax */
    TR(0x017b2); AX = RW(DS_, 0x51c); /* 015b:0202 mov ax, word ptr [0x51c] */
    TR(0x017b5); WW(DS_, 0x92, AX); /* 015b:0205 mov word ptr [0x92], ax */
    TR(0x017b8); AX = RW(DS_, 0x516); /* 015b:0208 mov ax, word ptr [0x516] */
    TR(0x017bb); WW(DS_, 0x6c, AX); /* 015b:020b mov word ptr [0x6c], ax */
    TR(0x017be); AX = RW(DS_, 0x518); /* 015b:020e mov ax, word ptr [0x518] */
    TR(0x017c1); WW(DS_, 0x6e, AX); /* 015b:0211 mov word ptr [0x6e], ax */
    TR(0x017c4); AX = RW(DS_, 0x512); /* 015b:0214 mov ax, word ptr [0x512] */
    TR(0x017c7); WW(DS_, 0x70, AX); /* 015b:0217 mov word ptr [0x70], ax */
    TR(0x017ca); AX = RW(DS_, 0x514); /* 015b:021a mov ax, word ptr [0x514] */
    TR(0x017cd); WW(DS_, 0x72, AX); /* 015b:021d mov word ptr [0x72], ax */
    TR(0x017d0); AX = RW(DS_, 0x3bc); /* 015b:0220 mov ax, word ptr [0x3bc] */
    TR(0x017d3); WW(DS_, 0x24, AX); /* 015b:0223 mov word ptr [0x24], ax */
    TR(0x017d6); AX = RW(DS_, 0x3be); /* 015b:0226 mov ax, word ptr [0x3be] */
    TR(0x017d9); WW(DS_, 0x26, AX); /* 015b:0229 mov word ptr [0x26], ax */
    TR(0x017dc); AX = RW(ES_, 0x5e2); /* 015b:022c mov ax, word ptr es:[0x5e2] */
    TR(0x017e0); WW(DS_, 0x0, AX); /* 015b:0230 mov word ptr [0], ax */
    TR(0x017e3); AX = RW(ES_, 0x5e4); /* 015b:0233 mov ax, word ptr es:[0x5e4] */
    TR(0x017e7); WW(DS_, 0x2, AX); /* 015b:0237 mov word ptr [2], ax */
    TR(0x017ea); AX = RW(ES_, 0x5e6); /* 015b:023a mov ax, word ptr es:[0x5e6] */
    TR(0x017ee); WW(DS_, 0x10, AX); /* 015b:023e mov word ptr [0x10], ax */
    TR(0x017f1); AX = RW(ES_, 0x5e8); /* 015b:0241 mov ax, word ptr es:[0x5e8] */
    TR(0x017f5); WW(DS_, 0x12, AX); /* 015b:0245 mov word ptr [0x12], ax */
    TR(0x017f8); DS_ = POP(); /* 015b:0248 pop ds */
    TR(0x017f9); IF_ = 1; /* 015b:0249 sti  */
    TR(0x017fa); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:024a ret  */

/* ---- f_015b_026a */
L0181a:
    TR(0x0181a); CYC(52); AL = 0x0; /* 015b:026a mov al, 0 */
    TR(0x0181c); { uint8_t t_ = RB(DS_, 0x10); WB(DS_, 0x10, AL); AL = t_; } /* 015b:026c xchg byte ptr [0x10], al */
    TR(0x01820); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0270 or al, al */
    TR(0x01822); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0272 ret  */
L01823:
    TR(0x01823); CYC(23); PUSH(0x0276); goto L04de6; /* 015b:0273 call 0x4de6 */
    bb_fault(0x01826, 3);
L0182e:
    TR(0x0182e); CYC(15); goto L02758; /* 015b:027e jmp 0x2758 */
L01831:
    TR(0x01831); CYC(119); PUSH(AX); /* 015b:0281 push ax */
    TR(0x01832); PUSH(DX); /* 015b:0282 push dx */
    TR(0x01833); PUSH(DS_); /* 015b:0283 push ds */
    TR(0x01834); DX = 0; /* 015b:0284 xor dx, dx */
    TR(0x01836); DS_ = DX; /* 015b:0286 mov ds, dx */
    TR(0x01838); DS_ = RW(DS_, 0x510); /* 015b:0288 mov ds, word ptr [0x510] */
    TR(0x0183c); /* 015b:028c cmp word ptr [0x43], 0 */
    TR(0x01841); if (RW(DS_, 0x43) == 0x0) goto L0184e; /* 015b:0291 je 0x184e */
L01843:
    TR(0x01843); CYC(39); { uint16_t a_ = RW(DS_, 0x43), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x43, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 015b:0293 dec word ptr [0x43] */
    TR(0x01847); if (!ZF) goto L0184e; /* 015b:0297 jne 0x184e */
L01849:
    TR(0x01849); CYC(20); PUSH(CS_); PUSH(0x029e); CS_ = SEG(0x15b); goto L01867; /* 015b:0299 lcall 0x15b, 0x2b7 */
L0184e:
    TR(0x0184e); CYC(59); WB(DS_, 0x42, (uint8_t)(RB(DS_, 0x42) - 1)); /* 015b:029e dec byte ptr [0x42] */
    TR(0x01852); { uint8_t a_ = RB(DS_, 0x42), b_ = 0x1f; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, 0x42, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:02a2 and byte ptr [0x42], 0x1f */
    TR(0x01857); if (!ZF) goto L0185f; /* 015b:02a7 jne 0x185f */
L01859:
    TR(0x01859); CYC(107); DS_ = POP(); /* 015b:02a9 pop ds */
    TR(0x0185a); DX = POP(); /* 015b:02aa pop dx */
    TR(0x0185b); AX = POP(); /* 015b:02ab pop ax */
    TR(0x0185c); jkey = bb_int(0xf0, 0x02ae); goto dispatch; /* 015b:02ac int 0xf0 */
L0185e:
    TR(0x0185e); CYC(4); { uint16_t o_ = POP(); CS_ = POP(); SETFLAGS(POP()); irq_leave(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:02ae iret  */
L0185f:
    TR(0x0185f); CYC(58); AL = 0x20; /* 015b:02af mov al, 0x20 */
    TR(0x01861); io_out(0x20, AL); /* 015b:02b1 out 0x20, al */
    TR(0x01863); DS_ = POP(); /* 015b:02b3 pop ds */
    TR(0x01864); DX = POP(); /* 015b:02b4 pop dx */
    TR(0x01865); AX = POP(); /* 015b:02b5 pop ax */
    TR(0x01866); { uint16_t o_ = POP(); CS_ = POP(); SETFLAGS(POP()); irq_leave(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:02b6 iret  */

/* ---- f_015b_02b7 */
L01867:
    TR(0x01867); CYC(103); PUSH(SI); /* 015b:02b7 push si */
    TR(0x01868); PUSH(BX); /* 015b:02b8 push bx */
    TR(0x01869); PUSH(CX); /* 015b:02b9 push cx */
    TR(0x0186a); BX = RW(DS_, 0x45); /* 015b:02ba mov bx, word ptr [0x45] */
    TR(0x0186e); /* 015b:02be cmp word ptr [bx + 6], 0 */
    TR(0x01872); if (RW(DS_, (uint16_t)(BX + 0x6)) == 0x0) goto L01892; /* 015b:02c2 je 0x1892 */
L01874:
    TR(0x01874); CYC(23); PUSH(0x02c7); goto L01cf6; /* 015b:02c4 call 0x1cf6 */
L01877:
    TR(0x01877); CYC(136); io_out(0x42, AL); /* 015b:02c7 out 0x42, al */
    TR(0x01879); AL = AH; /* 015b:02c9 mov al, ah */
    TR(0x0187b); io_out(0x42, AL); /* 015b:02cb out 0x42, al */
    TR(0x0187d); WW(DS_, 0x43, CX); /* 015b:02cd mov word ptr [0x43], cx */
    TR(0x01881); WB(DS_, 0x41, 0x0); /* 015b:02d1 mov byte ptr [0x41], 0 */
    TR(0x01886); CX = POP(); /* 015b:02d6 pop cx */
    TR(0x01887); BX = POP(); /* 015b:02d7 pop bx */
    TR(0x01888); SI = POP(); /* 015b:02d8 pop si */
    TR(0x01889); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:02d9 retf  */

/* ---- f_015b_02da */
L0188a:
    TR(0x0188a); CYC(65); PUSH(SI); /* 015b:02da push si */
    TR(0x0188b); PUSH(BX); /* 015b:02db push bx */
    TR(0x0188c); PUSH(CX); /* 015b:02dc push cx */
    TR(0x0188d); WB(DS_, 0x41, 0x0); /* 015b:02dd mov byte ptr [0x41], 0 */
L01892:
    TR(0x01892); CYC(36); { uint8_t a_ = RB(DS_, 0x41), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:02e2 cmp byte ptr [0x41], 0 */
    TR(0x01897); if (!ZF) goto L018d9; /* 015b:02e7 jne 0x18d9 */
L01899:
    TR(0x01899); CYC(54); IF_ = 0; /* 015b:02e9 cli  */
    TR(0x0189a); SI = RW(DS_, 0x45); /* 015b:02ea mov si, word ptr [0x45] */
    TR(0x0189e); BX = 0x5ea; /* 015b:02ee mov bx, 0x5ea */
    TR(0x018a1); { uint16_t a_ = BX, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:02f1 cmp bx, si */
    TR(0x018a3); if (ZF) goto L018ac; /* 015b:02f3 je 0x18ac */
L018a5:
    TR(0x018a5); CYC(23); PUSH(0x02f8); goto L04cca; /* 015b:02f5 call 0x4cca */
L018a8:
    TR(0x018a8); CYC(18); WW(DS_, 0x45, BX); /* 015b:02f8 mov word ptr [0x45], bx */
L018ac:
    TR(0x018ac); CYC(41); CX = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:02fc mov cx, word ptr [bx + 2] */
    TR(0x018af); PUSH(0x0302); goto L01d2d; /* 015b:02ff call 0x1d2d */
L018b2:
    TR(0x018b2); CYC(226); PUSH(AX); /* 015b:0302 push ax */
    TR(0x018b3); AL = io_in(0x61); /* 015b:0303 in al, 0x61 */
    TR(0x018b5); AL &= 0xfc; /* 015b:0305 and al, 0xfc */
    TR(0x018b7); io_out(0x61, AL); /* 015b:0307 out 0x61, al */
    TR(0x018b9); PUSH(DS_); /* 015b:0309 push ds */
    TR(0x018ba); AX = 0; /* 015b:030a xor ax, ax */
    TR(0x018bc); DS_ = AX; /* 015b:030c mov ds, ax */
    TR(0x018be); AX = RW(DS_, 0x3c0); /* 015b:030e mov ax, word ptr [0x3c0] */
    TR(0x018c1); WW(DS_, 0x20, AX); /* 015b:0311 mov word ptr [0x20], ax */
    TR(0x018c4); AX = RW(DS_, 0x3c2); /* 015b:0314 mov ax, word ptr [0x3c2] */
    TR(0x018c7); WW(DS_, 0x22, AX); /* 015b:0317 mov word ptr [0x22], ax */
    TR(0x018ca); DS_ = POP(); /* 015b:031a pop ds */
    TR(0x018cb); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:031b xor al, al */
    TR(0x018cd); io_out(0x40, AL); /* 015b:031d out 0x40, al */
    TR(0x018cf); io_out(0x40, AL); /* 015b:031f out 0x40, al */
    TR(0x018d1); AX = POP(); /* 015b:0321 pop ax */
    TR(0x018d2); WW(DS_, 0x43, 0x0); /* 015b:0322 mov word ptr [0x43], 0 */
    TR(0x018d8); IF_ = 1; /* 015b:0328 sti  */
L018d9:
    TR(0x018d9); CYC(12); CX = POP(); /* 015b:0329 pop cx */
L018da:
    TR(0x018da); CYC(58); BX = POP(); /* 015b:032a pop bx */
    TR(0x018db); SI = POP(); /* 015b:032b pop si */
    TR(0x018dc); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:032c retf  */
L018dd:
    TR(0x018dd); CYC(130); PUSH(BP); /* 015b:032d push bp */
    TR(0x018de); PUSH(DI); /* 015b:032e push di */
    TR(0x018df); PUSH(SI); /* 015b:032f push si */
    TR(0x018e0); PUSH(DS_); /* 015b:0330 push ds */
    TR(0x018e1); DX = 0; /* 015b:0331 xor dx, dx */
    TR(0x018e3); DS_ = DX; /* 015b:0333 mov ds, dx */
    TR(0x018e5); DS_ = RW(DS_, 0x510); /* 015b:0335 mov ds, word ptr [0x510] */
    TR(0x018e9); { uint8_t a_ = RB(DS_, 0xa), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0339 cmp byte ptr [0xa], 0 */
    TR(0x018ee); if (ZF) goto L018f4; /* 015b:033e je 0x18f4 */
    TR(0x018f0); CYC(23); { uint16_t o_ = RW(DS_, 0x2); PUSH(0x0344); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0340 call word ptr [2] */
L018f4:
    TR(0x018f4); CYC(36); { uint8_t a_ = RB(DS_, 0xb), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0344 cmp byte ptr [0xb], 0 */
    TR(0x018f9); if (ZF) goto L018ff; /* 015b:0349 je 0x18ff */
    TR(0x018fb); CYC(23); { uint16_t o_ = RW(DS_, 0x4); PUSH(0x034f); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:034b call word ptr [4] */
L018ff:
    TR(0x018ff); CYC(52); DS_ = POP(); /* 015b:034f pop ds */
    TR(0x01900); SI = POP(); /* 015b:0350 pop si */
    TR(0x01901); DI = POP(); /* 015b:0351 pop di */
    TR(0x01902); BP = POP(); /* 015b:0352 pop bp */
    TR(0x01903); { uint16_t o_ = POP(); CS_ = POP(); SETFLAGS(POP()); irq_leave(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:0353 iret  */

/* ---- f_015b_036d */
L0191d:
    TR(0x0191d); CYC(24); AH = RB(DS_, 0x54); /* 015b:036d mov ah, byte ptr [0x54] */
    TR(0x01921); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0371 dec ah */

/* ---- f_015b_0373 */
L01923:
    TR(0x01923); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0373 ret  */

/* ---- f_015b_0374 */
L01924:
    TR(0x01924); CYC(27); DX = 0x101; /* 015b:0374 mov dx, 0x101 */
    TR(0x01927); goto L0192d; /* 015b:0377 jmp 0x192d */

/* ---- f_015b_0379 */
L01929:
    TR(0x01929); CYC(18); DX = RW(DS_, 0x53); /* 015b:0379 mov dx, word ptr [0x53] */

/* ---- f_015b_037d */
L0192d:
    TR(0x0192d); CYC(41); WW(DS_, 0x53, DX); /* 015b:037d mov word ptr [0x53], dx */
    TR(0x01931); PUSH(0x0384); goto L01935; /* 015b:0381 call 0x1935 */
L01934:
    TR(0x01934); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0384 ret  */

/* ---- f_015b_0385 */
L01935:
    TR(0x01935); CYC(54); PUSH(AX); /* 015b:0385 push ax */
    TR(0x01936); BH = RB(DS_, 0x51); /* 015b:0386 mov bh, byte ptr [0x51] */
    TR(0x0193a); PUSH(0x038d); goto L0193f; /* 015b:038a call 0x193f */
L0193d:
    TR(0x0193d); CYC(32); AX = POP(); /* 015b:038d pop ax */
    TR(0x0193e); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:038e ret  */

/* ---- f_015b_038f */
L0193f:
    TR(0x0193f); CYC(55); { uint8_t t_ = DL; DL = DH; DH = t_; } /* 015b:038f xchg dl, dh */
    TR(0x01941); DH--; /* 015b:0391 dec dh */
    TR(0x01943); { uint8_t a_ = DL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0393 dec dl */
    TR(0x01945); AH = 0x2; /* 015b:0395 mov ah, 2 */
    TR(0x01947); PUSH(0x039a); goto L015df; /* 015b:0397 call 0x15df */
L0194a:
    TR(0x0194a); CYC(28); { uint8_t t_ = DL; DL = DH; DH = t_; } /* 015b:039a xchg dl, dh */
    TR(0x0194c); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:039c ret  */

/* ---- f_015b_039d */
L0194d:
    TR(0x0194d); CYC(53); PUSH(CX); /* 015b:039d push cx */
    TR(0x0194e); PUSH(DX); /* 015b:039e push dx */
    TR(0x0194f); PUSH(0x03a2); goto L01969; /* 015b:039f call 0x1969 */
L01952:
    TR(0x01952); CYC(31); AH = 0x6; /* 015b:03a2 mov ah, 6 */
    TR(0x01954); PUSH(0x03a7); goto L015df; /* 015b:03a4 call 0x15df */
L01957:
    TR(0x01957); CYC(15); goto L01963; /* 015b:03a7 jmp 0x1963 */
L01963:
    TR(0x01963); CYC(23); PUSH(0x03b6); goto L01988; /* 015b:03b3 call 0x1988 */
L01966:
    TR(0x01966); CYC(44); DX = POP(); /* 015b:03b6 pop dx */
    TR(0x01967); CX = POP(); /* 015b:03b7 pop cx */
    TR(0x01968); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:03b8 ret  */

/* ---- f_015b_03b9 */
L01969:
    TR(0x01969); CYC(23); PUSH(0x03bc); goto L01983; /* 015b:03b9 call 0x1983 */
L0196c:
    TR(0x0196c); CYC(108); CH = BH; /* 015b:03bc mov ch, bh */
    TR(0x0196e); CH--; /* 015b:03be dec ch */
    TR(0x01970); CL = 0x0; /* 015b:03c0 mov cl, 0 */
    TR(0x01972); DH = BL; /* 015b:03c2 mov dh, bl */
    TR(0x01974); DH--; /* 015b:03c4 dec dh */
    TR(0x01976); DL = RB(DS_, 0x602); /* 015b:03c6 mov dl, byte ptr [0x602] */
    TR(0x0197a); { uint8_t a_ = DL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:03ca dec dl */
    TR(0x0197c); AL = 0x1; /* 015b:03cc mov al, 1 */
    TR(0x0197e); BH = RB(DS_, 0x82); /* 015b:03ce mov bh, byte ptr [0x82] */
    TR(0x01982); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:03d2 ret  */

/* ---- f_015b_03d3 */
L01983:
    TR(0x01983); CYC(29); AL = RB(DS_, 0x51); /* 015b:03d3 mov al, byte ptr [0x51] */
    TR(0x01986); goto L0198b; /* 015b:03d6 jmp 0x198b */

/* ---- f_015b_03d8 */
L01988:
    TR(0x01988); CYC(14); AL = RB(DS_, 0x52); /* 015b:03d8 mov al, byte ptr [0x52] */
L0198b:
    TR(0x0198b); CYC(23); PUSH(0x03de); goto L019b1; /* 015b:03db call 0x19b1 */
L0198e:
    TR(0x0198e); CYC(12); if (!ZF) goto L019b0; /* 015b:03de jne 0x19b0 */
L01990:
    TR(0x01990); CYC(40); AH = RB(DS_, 0x50); /* 015b:03e0 mov ah, byte ptr [0x50] */
    TR(0x01994); { uint8_t a_ = AH, b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:03e4 cmp ah, 7 */
    TR(0x01997); if (ZF) goto L019b0; /* 015b:03e7 je 0x19b0 */
L01999:
    TR(0x01999); CYC(51); PUSH(DX); /* 015b:03e9 push dx */
    TR(0x0199a); DX = 0x800; /* 015b:03ea mov dx, 0x800 */
    TR(0x0199d); /* 015b:03ed cmp ah, 2 */
    TR(0x019a0); if (AH < 0x2) goto L019a4; /* 015b:03f0 jb 0x19a4 */
L019a2:
    TR(0x019a2); CYC(8); DH <<= 1; /* 015b:03f2 shl dh, 1 */
L019a4:
    TR(0x019a4); CYC(206); AH = 0; ZF = 1; SF = 0; /* 015b:03f4 xor ah, ah */
    TR(0x019a6); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } CF = OF = (DX != 0); /* 015b:03f6 mul dx */
    TR(0x019a8); PUSH(DS_); /* 015b:03f8 push ds */
    TR(0x019a9); DS_ = DX; /* 015b:03f9 mov ds, dx */
    TR(0x019ab); WW(DS_, 0x44e, AX); /* 015b:03fb mov word ptr [0x44e], ax */
    TR(0x019ae); DS_ = POP(); /* 015b:03fe pop ds */
    TR(0x019af); DX = POP(); /* 015b:03ff pop dx */
L019b0:
    TR(0x019b0); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0400 ret  */

/* ---- f_015b_0401 */
L019b1:
    TR(0x019b1); CYC(49); PUSH(AX); /* 015b:0401 push ax */
    TR(0x019b2); AL = RB(DS_, 0x50); /* 015b:0402 mov al, byte ptr [0x50] */
    TR(0x019b5); /* 015b:0405 cmp al, 7 */
    TR(0x019b7); if (AL == 0x7) goto L019bd; /* 015b:0407 je 0x19bd */
L019b9:
    TR(0x019b9); CYC(20); /* 015b:0409 cmp al, 4 */
    TR(0x019bb); if (AL >= 0x4) goto L019bf; /* 015b:040b jae 0x19bf */
L019bd:
    TR(0x019bd); CYC(8); AL = 0; /* 015b:040d xor al, al */
L019bf:
    TR(0x019bf); CYC(40); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:040f or al, al */
    TR(0x019c1); AX = POP(); /* 015b:0411 pop ax */
    TR(0x019c2); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0412 ret  */

/* ---- f_015b_0413 */
L019c3:
    TR(0x019c3); CYC(38); PUSH(AX); /* 015b:0413 push ax */
    TR(0x019c4); AL = 0x0; /* 015b:0414 mov al, 0 */
    TR(0x019c6); goto L019cb; /* 015b:0416 jmp 0x19cb */

/* ---- f_015b_0418 */
L019c8:
    TR(0x019c8); CYC(23); PUSH(AX); /* 015b:0418 push ax */
    TR(0x019c9); AL = 0x20; /* 015b:0419 mov al, 0x20 */
L019cb:
    TR(0x019cb); CYC(68); PUSH(CX); /* 015b:041b push cx */
    TR(0x019cc); PUSH(BX); /* 015b:041c push bx */
    TR(0x019cd); PUSH(AX); /* 015b:041d push ax */
    TR(0x019ce); PUSH(0x0421); goto L01929; /* 015b:041e call 0x1929 */
L019d1:
    TR(0x019d1); CYC(86); AX = POP(); /* 015b:0421 pop ax */
    TR(0x019d2); BX = POP(); /* 015b:0422 pop bx */
    TR(0x019d3); CX = RW(DS_, 0x56); /* 015b:0423 mov cx, word ptr [0x56] */
    TR(0x019d7); { uint8_t t_ = CL; CL = CH; CH = t_; } /* 015b:0427 xchg cl, ch */
    TR(0x019d9); /* 015b:0429 cmp byte ptr [0x108], 0 */
    TR(0x019de); if (RB(DS_, 0x108) == 0x0) goto L019e2; /* 015b:042e je 0x19e2 */
    TR(0x019e0); CYC(8); CH = 0x4; /* 015b:0430 mov ch, 4 */
L019e2:
    TR(0x019e2); CYC(39); { uint8_t a_ = CH, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   CH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0432 or ch, al */
    TR(0x019e4); AH = 0x1; /* 015b:0434 mov ah, 1 */
    TR(0x019e6); PUSH(0x0439); goto L015df; /* 015b:0436 call 0x15df */
L019e9:
    TR(0x019e9); CYC(44); CX = POP(); /* 015b:0439 pop cx */
    TR(0x019ea); AX = POP(); /* 015b:043a pop ax */
    TR(0x019eb); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:043b ret  */

/* ---- f_015b_0494 */
L01a44:
    TR(0x01a44); CYC(20); /* 015b:0494 cmp bl, ch */
    TR(0x01a46); if (BL >= CH) goto L01a70; /* 015b:0496 jae 0x1a70 */
L01a48:
    TR(0x01a48); CYC(38); WB(DS_, (uint16_t)(BX + DI), CL); /* 015b:0498 mov byte ptr [bx + di], cl */
    TR(0x01a4a); BX++; /* 015b:049a inc bx */
    TR(0x01a4b); { uint8_t a_ = CH, b_ = BL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:049b cmp ch, bl */
    TR(0x01a4d); if (ZF) goto L01a53; /* 015b:049d je 0x1a53 */
L01a4f:
    TR(0x01a4f); CYC(29); CL = RB(DS_, (uint16_t)(BX + SI)); /* 015b:049f mov cl, byte ptr [bx + si] */
    TR(0x01a51); goto L01a48; /* 015b:04a1 jmp 0x1a48 */

/* ---- f_015b_04a3 */
L01a53:
    TR(0x01a53); CYC(58); { uint16_t t_ = SI; SI = DI; DI = t_; } /* 015b:04a3 xchg si, di */
    TR(0x01a55); BX = 0x0; /* 015b:04a5 mov bx, 0 */
    TR(0x01a58); WW(DS_, 0x68, BX); /* 015b:04a8 mov word ptr [0x68], bx */
    TR(0x01a5c); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:04ac ret  */
L01a5f:
    TR(0x01a5f); CYC(34); WB(DS_, (uint16_t)(BX + DI), CL); /* 015b:04af mov byte ptr [bx + di], cl */
    TR(0x01a61); { uint8_t a_ = BL, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:04b1 cmp bl, ch */
    TR(0x01a63); if (!CF) goto L01a70; /* 015b:04b3 jae 0x1a70 */
L01a65:
    TR(0x01a65); CYC(27); { uint16_t a_ = RW(DS_, 0x68), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WW(DS_, 0x68, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:04b5 inc word ptr [0x68] */
L01a69:
    TR(0x01a69); CYC(106); DI = POP(); /* 015b:04b9 pop di */
    TR(0x01a6a); SI = POP(); /* 015b:04ba pop si */
    TR(0x01a6b); DX = POP(); /* 015b:04bb pop dx */
    TR(0x01a6c); CX = POP(); /* 015b:04bc pop cx */
    TR(0x01a6d); BX = POP(); /* 015b:04bd pop bx */
    TR(0x01a6e); AX = POP(); /* 015b:04be pop ax */
    TR(0x01a6f); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:04bf retf  */
L01a70:
    TR(0x01a70); CYC(39); WW(DS_, 0x68, 0x0); /* 015b:04c0 mov word ptr [0x68], 0 */
    TR(0x01a76); goto L0262c; /* 015b:04c6 jmp 0x262c */

/* ---- f_015b_04c9 */
L01a79:
    TR(0x01a79); CYC(24); { uint8_t a_ = RB(DS_, 0x10), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:04c9 cmp byte ptr [0x10], 0 */
L01a7e:
    TR(0x01a7e); CYC(12); if (!ZF) goto L01a91; /* 015b:04ce jne 0x1a91 */
L01a80:
    TR(0x01a80); CYC(28); { uint16_t a_ = RW(DS_, 0x12), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:04d0 cmp word ptr [0x12], 0 */
L01a85:
    TR(0x01a85); CYC(12); if (!ZF) goto L01a91; /* 015b:04d5 jne 0x1a91 */
L01a87:
    TR(0x01a87); CYC(15); PUSH(BP); /* 015b:04d7 push bp */
L01a88:
    TR(0x01a88); CYC(15); PUSH(SI); /* 015b:04d8 push si */
L01a89:
    TR(0x01a89); CYC(15); PUSH(DI); /* 015b:04d9 push di */
L01a8a:
    TR(0x01a8a); CYC(8); AH = 0x1; /* 015b:04da mov ah, 1 */
L01a8c:
    TR(0x01a8c); CYC(71); while (bb_int16_poll()) POLL_POINT(0x04dc); do_int(0x16); /* 015b:04dc int 0x16 */
L01a8e:
    TR(0x01a8e); CYC(12); DI = POP(); /* 015b:04de pop di */
L01a8f:
    TR(0x01a8f); CYC(12); SI = POP(); /* 015b:04df pop si */
L01a90:
    TR(0x01a90); CYC(12); BP = POP(); /* 015b:04e0 pop bp */
L01a91:
    TR(0x01a91); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:04e1 ret  */

/* ---- f_015b_04e2 */
L01a92:
    TR(0x01a92); CYC(23); PUSH(0x04e5); goto L01a79; /* 015b:04e2 call 0x1a79 */
L01a95:
    TR(0x01a95); CYC(12); if (ZF) goto L01a92; /* 015b:04e5 je 0x1a92 */
L01a97:
    TR(0x01a97); CYC(36); { uint8_t a_ = RB(DS_, 0x10), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:04e7 cmp byte ptr [0x10], 0 */
    TR(0x01a9c); if (ZF) goto L01aa6; /* 015b:04ec je 0x1aa6 */
    TR(0x01a9e); CYC(48); WB(DS_, 0x10, 0x0); /* 015b:04ee mov byte ptr [0x10], 0 */
    TR(0x01aa3); AL = 0x3; /* 015b:04f3 mov al, 3 */
    TR(0x01aa5); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:04f5 ret  */
L01aa6:
    TR(0x01aa6); CYC(40); { uint16_t a_ = RW(DS_, 0x12), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:04f6 cmp word ptr [0x12], 0 */
    TR(0x01aab); if (!ZF) goto L01aea; /* 015b:04fb jne 0x1aea */
L01aad:
    TR(0x01aad); CYC(53); PUSH(BP); /* 015b:04fd push bp */
    TR(0x01aae); PUSH(SI); /* 015b:04fe push si */
    TR(0x01aaf); PUSH(DI); /* 015b:04ff push di */
    TR(0x01ab0); AH = 0x0; /* 015b:0500 mov ah, 0 */
L01ab2:
    TR(0x01ab2); CYC(71); while (bb_int16_poll()) POLL_POINT(0x0502); do_int(0x16); /* 015b:0502 int 0x16 */
L01ab4:
    TR(0x01ab4); CYC(56); DI = POP(); /* 015b:0504 pop di */
    TR(0x01ab5); SI = POP(); /* 015b:0505 pop si */
    TR(0x01ab6); BP = POP(); /* 015b:0506 pop bp */
    TR(0x01ab7); AL |= AL; /* 015b:0507 or al, al */
    TR(0x01ab9); if ((uint8_t)AL != 0) goto L01ac5; /* 015b:0509 jne 0x1ac5 */
L01abb:
    TR(0x01abb); CYC(24); /* 015b:050b cmp ah, 0x3b */
    TR(0x01abe); if (AH < 0x3b) goto L01ac5; /* 015b:050e jb 0x1ac5 */
L01ac0:
    TR(0x01ac0); CYC(24); /* 015b:0510 cmp ah, 0x45 */
    TR(0x01ac3); if (AH < 0x45) goto L01ac8; /* 015b:0513 jb 0x1ac8 */
L01ac5:
    TR(0x01ac5); CYC(28); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0515 or al, al */
    TR(0x01ac7); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0517 ret  */
L01ac8:
    TR(0x01ac8); CYC(150); PUSH(SI); /* 015b:0518 push si */
    TR(0x01ac9); PUSH(AX); /* 015b:0519 push ax */
    TR(0x01aca); SI = 0x16; /* 015b:051a mov si, 0x16 */
    TR(0x01acd); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:051d xchg ah, al */
    TR(0x01acf); AL -= 0x3b; /* 015b:051f sub al, 0x3b */
    TR(0x01ad1); AL <<= 1; /* 015b:0521 shl al, 1 */
    TR(0x01ad3); AL <<= 1; /* 015b:0523 shl al, 1 */
    TR(0x01ad5); SI += AX; /* 015b:0525 add si, ax */
    TR(0x01ad7); AX = RW(DS_, SI); /* 015b:0527 mov ax, word ptr [si] */
    TR(0x01ad9); WW(DS_, 0x12, AX); /* 015b:0529 mov word ptr [0x12], ax */
    TR(0x01adc); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:052c or ax, ax */
    TR(0x01ade); AX = POP(); /* 015b:052e pop ax */
    TR(0x01adf); if (ZF) goto L01af9; /* 015b:052f je 0x1af9 */
    TR(0x01ae1); CYC(51); SI = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:0531 mov si, word ptr [si + 2] */
    TR(0x01ae4); WW(DS_, 0x14, SI); /* 015b:0534 mov word ptr [0x14], si */
    TR(0x01ae8); goto L01aeb; /* 015b:0538 jmp 0x1aeb */
L01aea:
    TR(0x01aea); CYC(15); PUSH(SI); /* 015b:053a push si */
L01aeb:
    TR(0x01aeb); CYC(86); SI = RW(DS_, 0x14); /* 015b:053b mov si, word ptr [0x14] */
    TR(0x01aef); AL = RB(DS_, SI); /* 015b:053f mov al, byte ptr [si] */
    TR(0x01af1); WW(DS_, 0x14, (uint16_t)(RW(DS_, 0x14) + 1)); /* 015b:0541 inc word ptr [0x14] */
    TR(0x01af5); WW(DS_, 0x12, (uint16_t)(RW(DS_, 0x12) - 1)); /* 015b:0545 dec word ptr [0x12] */
L01af9:
    TR(0x01af9); CYC(27); SI = POP(); /* 015b:0549 pop si */
    TR(0x01afa); goto L01ac5; /* 015b:054a jmp 0x1ac5 */
L01afc:
    TR(0x01afc); CYC(125); PUSH(DX); /* 015b:054c push dx */
    TR(0x01afd); PUSH(BX); /* 015b:054d push bx */
    TR(0x01afe); PUSH(CX); /* 015b:054e push cx */
    TR(0x01aff); PUSH(AX); /* 015b:054f push ax */
    TR(0x01b00); DX = RW(DS_, 0x53); /* 015b:0550 mov dx, word ptr [0x53] */
    TR(0x01b04); AX = POP(); /* 015b:0554 pop ax */
    TR(0x01b05); PUSH(AX); /* 015b:0555 push ax */
    TR(0x01b06); { uint8_t a_ = AL, b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0556 cmp al, 7 */
    TR(0x01b08); if (ZF) goto L01b55; /* 015b:0558 je 0x1b55 */
L01b0a:
    TR(0x01b0a); CYC(20); /* 015b:055a cmp al, 0x1d */
    TR(0x01b0c); if (AL == 0x1d) goto L01b5c; /* 015b:055c je 0x1b5c */
L01b0e:
    TR(0x01b0e); CYC(20); /* 015b:055e cmp al, 0x1c */
    TR(0x01b10); if (AL == 0x1c) goto L01b21; /* 015b:0560 je 0x1b21 */
L01b12:
    TR(0x01b12); CYC(20); /* 015b:0562 cmp al, 0xd */
    TR(0x01b14); if (AL == 0xd) goto L01b2b; /* 015b:0564 je 0x1b2b */
L01b16:
    TR(0x01b16); CYC(20); /* 015b:0566 cmp al, 0xa */
    TR(0x01b18); if (AL == 0xa) goto L01b2b; /* 015b:0568 je 0x1b2b */
L01b1a:
    TR(0x01b1a); CYC(20); { uint8_t a_ = AL, b_ = 0xc; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:056a cmp al, 0xc */
    TR(0x01b1c); if (ZF) goto L01b75; /* 015b:056c je 0x1b75 */
L01b1e:
    TR(0x01b1e); CYC(23); PUSH(0x0571); goto L01b7c; /* 015b:056e call 0x1b7c */
L01b21:
    TR(0x01b21); CYC(36); DH++; /* 015b:0571 inc dh */
    TR(0x01b23); { uint8_t a_ = DH, b_ = RB(DS_, 0x602); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:0573 cmp dh, byte ptr [0x602] */
    TR(0x01b27); if (!CF && !ZF) goto L01b2b; /* 015b:0577 ja 0x1b2b */
L01b29:
    TR(0x01b29); CYC(15); goto L01b4d; /* 015b:0579 jmp 0x1b4d */
L01b2b:
    TR(0x01b2b); CYC(32); DH = 0x1; /* 015b:057b mov dh, 1 */
    TR(0x01b2d); { uint8_t a_ = DL, b_ = 0x18; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:057d cmp dl, 0x18 */
    TR(0x01b30); if (CF) goto L01b4b; /* 015b:0580 jb 0x1b4b */
    TR(0x01b32); CYC(35); BX = 0x118; /* 015b:0582 mov bx, 0x118 */
    TR(0x01b35); PUSH(0x0588); goto L0194d; /* 015b:0585 call 0x194d */
L01b38:
    TR(0x01b38); CYC(44); DL = 0x18; /* 015b:0588 mov dl, 0x18 */
    TR(0x01b3a); { uint8_t a_ = RB(DS_, 0x68a), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:058a cmp byte ptr [0x68a], 2 */
    TR(0x01b3f); if (CF) goto L01b4d; /* 015b:058f jb 0x1b4d */
    TR(0x01b41); CYC(61); WB(DS_, 0x68a, (uint8_t)(RB(DS_, 0x68a) - 1)); /* 015b:0591 dec byte ptr [0x68a] */
    TR(0x01b45); WB(DS_, 0x68c, (uint8_t)(RB(DS_, 0x68c) - 1)); /* 015b:0595 dec byte ptr [0x68c] */
    TR(0x01b49); goto L01b4d; /* 015b:0599 jmp 0x1b4d */
L01b4b:
    TR(0x01b4b); CYC(8); DL++; /* 015b:059b inc dl */
L01b4d:
    TR(0x01b4d); CYC(23); PUSH(0x05a0); goto L0192d; /* 015b:059d call 0x192d */
L01b50:
    TR(0x01b50); CYC(68); AX = POP(); /* 015b:05a0 pop ax */
    TR(0x01b51); CX = POP(); /* 015b:05a1 pop cx */
    TR(0x01b52); BX = POP(); /* 015b:05a2 pop bx */
    TR(0x01b53); DX = POP(); /* 015b:05a3 pop dx */
    TR(0x01b54); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:05a4 ret  */
L01b55:
    TR(0x01b55); CYC(20); PUSH(CS_); PUSH(0x05aa); CS_ = SEG(0x15b); goto L01bd7; /* 015b:05a5 lcall 0x15b, 0x627 */
L01b5a:
    TR(0x01b5a); CYC(15); goto L01b50; /* 015b:05aa jmp 0x1b50 */
L01b5c:
    TR(0x01b5c); CYC(24); { uint8_t a_ = DH, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:05ac cmp dh, 1 */
    TR(0x01b5f); if (!CF && !ZF) goto L01b6e; /* 015b:05af ja 0x1b6e */
    TR(0x01b61); CYC(24); { uint8_t a_ = DL, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:05b1 cmp dl, 1 */
    TR(0x01b64); if (ZF) goto L01b4d; /* 015b:05b4 je 0x1b4d */
    TR(0x01b66); CYC(32); DL--; /* 015b:05b6 dec dl */
    TR(0x01b68); DH = RB(DS_, 0x602); /* 015b:05b8 mov dh, byte ptr [0x602] */
    TR(0x01b6c); DH++; /* 015b:05bc inc dh */
L01b6e:
    TR(0x01b6e); CYC(31); DH--; /* 015b:05be dec dh */
    TR(0x01b70); PUSH(0x05c3); goto L0192d; /* 015b:05c0 call 0x192d */
L01b73:
    TR(0x01b73); CYC(15); goto L01b50; /* 015b:05c3 jmp 0x1b50 */
L01b75:
    TR(0x01b75); CYC(20); PUSH(CS_); PUSH(0x05ca); CS_ = SEG(0x15b); goto L01d39; /* 015b:05c5 lcall 0x15b, 0x789 */
L01b7a:
    TR(0x01b7a); CYC(15); goto L01b50; /* 015b:05ca jmp 0x1b50 */

/* ---- f_015b_05cc */
L01b7c:
    TR(0x01b7c); CYC(38); PUSH(DX); /* 015b:05cc push dx */
    TR(0x01b7d); PUSH(0x05d0); goto L01929; /* 015b:05cd call 0x1929 */
L01b80:
    TR(0x01b80); CYC(71); DX = POP(); /* 015b:05d0 pop dx */
    TR(0x01b81); BL = RB(DS_, 0x81); /* 015b:05d1 mov bl, byte ptr [0x81] */
    TR(0x01b85); CX = 0x1; /* 015b:05d5 mov cx, 1 */
    TR(0x01b88); AH = 0x9; /* 015b:05d8 mov ah, 9 */
    TR(0x01b8a); PUSH(0x05dd); goto L015df; /* 015b:05da call 0x15df */
L01b8d:
    TR(0x01b8d); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:05dd ret  */

/* ---- f_015b_0627 */
L01bd7:
    TR(0x01bd7); CYC(23); PUSH(0x062a); goto L04e82; /* 015b:0627 call 0x4e82 */
L01bda:
    TR(0x01bda); CYC(39); CX = 0x320; /* 015b:062a mov cx, 0x320 */
    TR(0x01bdd); DX = 0x80; /* 015b:062d mov dx, 0x80 */
    TR(0x01be0); goto L01c0f; /* 015b:0630 jmp 0x1c0f */
L01c0f:
    TR(0x01c0f); CYC(20); DX |= DX; /* 015b:065f or dx, dx */
    TR(0x01c11); if ((uint16_t)DX != 0) goto L01c19; /* 015b:0661 jne 0x1c19 */
    TR(0x01c13); CYC(20); PUSH(CS_); PUSH(0x0668); CS_ = SEG(0x15b); goto L0188a; /* 015b:0663 lcall 0x15b, 0x2da */
L01c18:
    TR(0x01c18); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0668 ret  */
L01c19:
    TR(0x01c19); CYC(23); PUSH(0x066c); goto L01cac; /* 015b:0669 call 0x1cac */
L01c1c:
    TR(0x01c1c); CYC(43); { uint8_t t_ = DL; DL = DH; DH = t_; } /* 015b:066c xchg dl, dh */
    TR(0x01c1e); PUSH(DX); /* 015b:066e push dx */
    TR(0x01c1f); CX |= CX; /* 015b:066f or cx, cx */
    TR(0x01c21); if ((uint16_t)CX != 0) goto L01c27; /* 015b:0671 jne 0x1c27 */
L01c23:
    TR(0x01c23); CYC(23); CH = 0x2; /* 015b:0673 mov ch, 2 */
    TR(0x01c25); goto L01c33; /* 015b:0675 jmp 0x1c33 */
L01c27:
    TR(0x01c27); CYC(200); DX = 0x12; /* 015b:0677 mov dx, 0x12 */
    TR(0x01c2a); AX = 0x34dc; /* 015b:067a mov ax, 0x34dc */
    TR(0x01c2d); { uint16_t d_ = CX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x01c2d, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:067d div cx */
    TR(0x01c2f); CX = AX; /* 015b:067f mov cx, ax */
    TR(0x01c31); { uint8_t t_ = CL; CL = CH; CH = t_; } /* 015b:0681 xchg cl, ch */
L01c33:
    TR(0x01c33); CYC(51); PUSH(CX); /* 015b:0683 push cx */
    TR(0x01c34); BX = RW(DS_, 0x45); /* 015b:0684 mov bx, word ptr [0x45] */
    TR(0x01c38); CX = RW(DS_, (uint16_t)(BX + 0x4)); /* 015b:0688 mov cx, word ptr [bx + 4] */
L01c3b:
    TR(0x01c3b); CYC(23); PUSH(0x068e); goto L0181a; /* 015b:068b call 0x181a */
L01c3e:
    TR(0x01c3e); CYC(12); if (ZF) goto L01c43; /* 015b:068e je 0x1c43 */
    TR(0x01c40); CYC(15); goto L01823; /* 015b:0690 jmp 0x1823 */
L01c43:
    TR(0x01c43); CYC(29); /* 015b:0693 cmp cx, word ptr [bx + 6] */
    TR(0x01c46); if (CX == RW(DS_, (uint16_t)(BX + 0x6))) goto L01c3b; /* 015b:0696 je 0x1c3b */
L01c48:
    TR(0x01c48); CYC(51); CX = POP(); /* 015b:0698 pop cx */
    TR(0x01c49); AX = POP(); /* 015b:0699 pop ax */
    TR(0x01c4a); IF_ = 0; /* 015b:069a cli  */
    TR(0x01c4b); PUSH(0x069e); goto L01d19; /* 015b:069b call 0x1d19 */
L01c4e:
    TR(0x01c4e); CYC(31); AL = AH; /* 015b:069e mov al, ah */
    TR(0x01c50); PUSH(0x06a3); goto L01d19; /* 015b:06a0 call 0x1d19 */
L01c53:
    TR(0x01c53); CYC(31); AX = CX; /* 015b:06a3 mov ax, cx */
    TR(0x01c55); PUSH(0x06a8); goto L01d19; /* 015b:06a5 call 0x1d19 */
L01c58:
    TR(0x01c58); CYC(31); AL = AH; /* 015b:06a8 mov al, ah */
    TR(0x01c5a); PUSH(0x06ad); goto L01d19; /* 015b:06aa call 0x1d19 */
L01c5d:
    TR(0x01c5d); CYC(36); /* 015b:06ad cmp byte ptr [0x40], 0 */
    TR(0x01c62); if (RB(DS_, 0x40) == 0x0) goto L01c6b; /* 015b:06b2 je 0x1c6b */
L01c64:
    TR(0x01c64); CYC(28); { uint16_t a_ = RW(DS_, 0x43), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:06b4 cmp word ptr [0x43], 0 */
L01c69:
    TR(0x01c69); CYC(12); if (!ZF) goto L01caa; /* 015b:06b9 jne 0x1caa */
L01c6b:
    TR(0x01c6b); CYC(171); PUSH(ES_); /* 015b:06bb push es */
    TR(0x01c6c); AX = 0; /* 015b:06bc xor ax, ax */
    TR(0x01c6e); ES_ = AX; /* 015b:06be mov es, ax */
    TR(0x01c70); DX = 0x281; /* 015b:06c0 mov dx, 0x281 */
    TR(0x01c73); WW(ES_, 0x20, DX); /* 015b:06c3 mov word ptr es:[0x20], dx */
    TR(0x01c78); WW(ES_, 0x22, CS_); /* 015b:06c8 mov word ptr es:[0x22], cs */
    TR(0x01c7d); ES_ = POP(); /* 015b:06cd pop es */
    TR(0x01c7e); AX = 0x800; /* 015b:06ce mov ax, 0x800 */
    TR(0x01c81); io_out(0x40, AL); /* 015b:06d1 out 0x40, al */
    TR(0x01c83); AL = AH; /* 015b:06d3 mov al, ah */
    TR(0x01c85); io_out(0x40, AL); /* 015b:06d5 out 0x40, al */
    TR(0x01c87); /* 015b:06d7 cmp byte ptr [0x41], 0 */
    TR(0x01c8c); if (RB(DS_, 0x41) != 0x0) goto L01c98; /* 015b:06dc jne 0x1c98 */
L01c8e:
    TR(0x01c8e); CYC(46); AL = 0xb6; /* 015b:06de mov al, 0xb6 */
    TR(0x01c90); io_out(0x43, AL); /* 015b:06e0 out 0x43, al */
    TR(0x01c92); AL = io_in(0x61); /* 015b:06e2 in al, 0x61 */
    TR(0x01c94); AL |= 0x3; /* 015b:06e4 or al, 3 */
    TR(0x01c96); io_out(0x61, AL); /* 015b:06e6 out 0x61, al */
L01c98:
    TR(0x01c98); CYC(23); PUSH(0x06eb); goto L01cf6; /* 015b:06e8 call 0x1cf6 */
L01c9b:
    TR(0x01c9b); CYC(66); io_out(0x42, AL); /* 015b:06eb out 0x42, al */
    TR(0x01c9d); AL = AH; /* 015b:06ed mov al, ah */
    TR(0x01c9f); io_out(0x42, AL); /* 015b:06ef out 0x42, al */
    TR(0x01ca1); WW(DS_, 0x43, CX); /* 015b:06f1 mov word ptr [0x43], cx */
    TR(0x01ca5); WB(DS_, 0x41, 0x0); /* 015b:06f5 mov byte ptr [0x41], 0 */
L01caa:
    TR(0x01caa); CYC(4); IF_ = 1; /* 015b:06fa sti  */
L01cab:
    TR(0x01cab); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:06fb ret  */

/* ---- f_015b_06fc */
L01cac:
    TR(0x01cac); CYC(54); BX = RW(DS_, 0x45); /* 015b:06fc mov bx, word ptr [0x45] */
    TR(0x01cb0); /* 015b:0700 cmp byte ptr [0x40], 0 */
    TR(0x01cb5); if (RB(DS_, 0x40) != 0x0) goto L01ccb; /* 015b:0705 jne 0x1ccb */
L01cb7:
    TR(0x01cb7); CYC(28); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x6)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0707 cmp word ptr [bx + 6], 0 */
L01cbb:
    TR(0x01cbb); CYC(12); if (!ZF) { POLL_WAIT(0x0707); goto L01cb7; } /* 015b:070b jne 0x1cb7 */
L01cbd:
    TR(0x01cbd); CYC(28); { uint16_t a_ = RW(DS_, 0x43), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:070d cmp word ptr [0x43], 0 */
L01cc2:
    TR(0x01cc2); CYC(12); if (ZF) goto L01cf5; /* 015b:0712 je 0x1cf5 */
L01cc4:
    TR(0x01cc4); CYC(20); WB(DS_, 0x41, 0xff); /* 015b:0714 mov byte ptr [0x41], 0xff */
L01cc9:
    TR(0x01cc9); CYC(15); POLL_WAIT(0x070d); goto L01cbd; /* 015b:0719 jmp 0x1cbd */
L01ccb:
    TR(0x01ccb); CYC(28); { uint16_t a_ = BX, b_ = 0x5ea; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:071b cmp bx, 0x5ea */
    TR(0x01ccf); if (!ZF) goto L01cf5; /* 015b:071f jne 0x1cf5 */
L01cd1:
    TR(0x01cd1); CYC(50); PUSH(CX); /* 015b:0721 push cx */
    TR(0x01cd2); BX = 0x40c; /* 015b:0722 mov bx, 0x40c */
    TR(0x01cd5); PUSH(0x0728); goto L04c8a; /* 015b:0725 call 0x4c8a */
L01cd8:
    TR(0x01cd8); CYC(107); BX = SI; /* 015b:0728 mov bx, si */
    TR(0x01cda); WW(DS_, 0x45, BX); /* 015b:072a mov word ptr [0x45], bx */
    TR(0x01cde); WW(DS_, (uint16_t)(BX + 0x4), 0x400); /* 015b:072e mov word ptr [bx + 4], 0x400 */
    TR(0x01ce3); CX = 0xc; /* 015b:0733 mov cx, 0xc */
    TR(0x01ce6); { uint16_t a_ = CX, b_ = SI; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:0736 add cx, si */
    TR(0x01ce8); WW(DS_, (uint16_t)(BX + 0x2), CX); /* 015b:0738 mov word ptr [bx + 2], cx */
    TR(0x01ceb); PUSH(0x073e); goto L01d2d; /* 015b:073b call 0x1d2d */
L01cee:
    TR(0x01cee); CYC(46); { uint16_t a_ = CX, b_ = 0x400; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:073e add cx, 0x400 */
    TR(0x01cf2); WW(DS_, BX, CX); /* 015b:0742 mov word ptr [bx], cx */
    TR(0x01cf4); CX = POP(); /* 015b:0744 pop cx */
L01cf5:
    TR(0x01cf5); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0745 ret  */

/* ---- f_015b_0746 */
L01cf6:
    TR(0x01cf6); CYC(23); PUSH(0x0749); goto L01d05; /* 015b:0746 call 0x1d05 */
L01cf9:
    TR(0x01cf9); CYC(31); CH = AL; /* 015b:0749 mov ch, al */
    TR(0x01cfb); PUSH(0x074e); goto L01d05; /* 015b:074b call 0x1d05 */
L01cfe:
    TR(0x01cfe); CYC(31); CL = AL; /* 015b:074e mov cl, al */
    TR(0x01d00); PUSH(0x0753); goto L01d05; /* 015b:0750 call 0x1d05 */
L01d03:
    TR(0x01d03); CYC(8); AH = AL; /* 015b:0753 mov ah, al */

/* ---- f_015b_0755 */
L01d05:
    TR(0x01d05); CYC(65); SI = RW(DS_, (uint16_t)(BX + 0x8)); /* 015b:0755 mov si, word ptr [bx + 8] */
    TR(0x01d08); AL = RB(DS_, SI); /* 015b:0758 mov al, byte ptr [si] */
    TR(0x01d0a); SI++; /* 015b:075a inc si */
    TR(0x01d0b); { uint16_t a_ = SI, b_ = RW(DS_, BX); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:075b cmp si, word ptr [bx] */
    TR(0x01d0d); if (!ZF) goto L01d12; /* 015b:075d jne 0x1d12 */
    TR(0x01d0f); CYC(18); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:075f mov si, word ptr [bx + 2] */
L01d12:
    TR(0x01d12); CYC(65); WW(DS_, (uint16_t)(BX + 0x8), SI); /* 015b:0762 mov word ptr [bx + 8], si */
    TR(0x01d15); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x6)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(BX + 0x6), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0765 dec word ptr [bx + 6] */
    TR(0x01d18); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0768 ret  */

/* ---- f_015b_0769 */
L01d19:
    TR(0x01d19); CYC(65); SI = RW(DS_, (uint16_t)(BX + 0xa)); /* 015b:0769 mov si, word ptr [bx + 0xa] */
    TR(0x01d1c); WB(DS_, SI, AL); /* 015b:076c mov byte ptr [si], al */
    TR(0x01d1e); SI++; /* 015b:076e inc si */
    TR(0x01d1f); { uint16_t a_ = SI, b_ = RW(DS_, BX); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:076f cmp si, word ptr [bx] */
    TR(0x01d21); if (!ZF) goto L01d26; /* 015b:0771 jne 0x1d26 */
    TR(0x01d23); CYC(18); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:0773 mov si, word ptr [bx + 2] */
L01d26:
    TR(0x01d26); CYC(65); WW(DS_, (uint16_t)(BX + 0xa), SI); /* 015b:0776 mov word ptr [bx + 0xa], si */
    TR(0x01d29); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x6)), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WW(DS_, (uint16_t)(BX + 0x6), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:0779 inc word ptr [bx + 6] */
    TR(0x01d2c); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:077c ret  */

/* ---- f_015b_077d */
L01d2d:
    TR(0x01d2d); CYC(76); WW(DS_, (uint16_t)(BX + 0x8), CX); /* 015b:077d mov word ptr [bx + 8], cx */
    TR(0x01d30); WW(DS_, (uint16_t)(BX + 0xa), CX); /* 015b:0780 mov word ptr [bx + 0xa], cx */
    TR(0x01d33); WW(DS_, (uint16_t)(BX + 0x6), 0x0); /* 015b:0783 mov word ptr [bx + 6], 0 */
    TR(0x01d38); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0788 ret  */

/* ---- f_015b_0789 */
L01d39:
    TR(0x01d39); CYC(101); WW(DS_, 0x61a, SP); /* 015b:0789 mov word ptr [0x61a], sp */
    TR(0x01d3d); PUSH(AX); /* 015b:078d push ax */
    TR(0x01d3e); PUSH(BX); /* 015b:078e push bx */
    TR(0x01d3f); PUSH(CX); /* 015b:078f push cx */
    TR(0x01d40); PUSH(DX); /* 015b:0790 push dx */
    TR(0x01d41); PUSH(0x0794); goto L01983; /* 015b:0791 call 0x1983 */
L01d44:
    TR(0x01d44); CYC(44); DL = 0x27; /* 015b:0794 mov dl, 0x27 */
    TR(0x01d46); { uint8_t a_ = RB(DS_, 0x602), b_ = 0x28; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0796 cmp byte ptr [0x602], 0x28 */
    TR(0x01d4b); if (ZF) goto L01d4f; /* 015b:079b je 0x1d4f */
L01d4d:
    TR(0x01d4d); CYC(8); DL = 0x4f; /* 015b:079d mov dl, 0x4f */
L01d4f:
    TR(0x01d4f); CYC(75); DH = 0x18; /* 015b:079f mov dh, 0x18 */
    TR(0x01d51); BH = RB(DS_, 0x82); /* 015b:07a1 mov bh, byte ptr [0x82] */
    TR(0x01d55); CX = 0x0; /* 015b:07a5 mov cx, 0 */
    TR(0x01d58); AL = CL; /* 015b:07a8 mov al, cl */
    TR(0x01d5a); AH = 0x6; /* 015b:07aa mov ah, 6 */
    TR(0x01d5c); PUSH(0x07af); goto L015df; /* 015b:07ac call 0x15df */
L01d5f:
    TR(0x01d5f); CYC(15); goto L01d74; /* 015b:07af jmp 0x1d74 */

/* ---- f_015b_07b1 */
L01d61:
    TR(0x01d61); CYC(135); PUSH(AX); /* 015b:07b1 push ax */
    TR(0x01d62); PUSH(BX); /* 015b:07b2 push bx */
    TR(0x01d63); PUSH(CX); /* 015b:07b3 push cx */
    TR(0x01d64); PUSH(DX); /* 015b:07b4 push dx */
    TR(0x01d65); CX = 0x0; /* 015b:07b5 mov cx, 0 */
    TR(0x01d68); WW(DS_, 0x51, CX); /* 015b:07b8 mov word ptr [0x51], cx */
    TR(0x01d6c); AL = RB(DS_, 0x50); /* 015b:07bc mov al, byte ptr [0x50] */
    TR(0x01d6f); AH = 0x0; /* 015b:07bf mov ah, 0 */
    TR(0x01d71); PUSH(0x07c4); goto L015df; /* 015b:07c1 call 0x15df */
L01d74:
    TR(0x01d74); CYC(23); PUSH(0x07c7); goto L01d85; /* 015b:07c4 call 0x1d85 */
L01d77:
    TR(0x01d77); CYC(23); PUSH(0x07ca); goto L01f3a; /* 015b:07c7 call 0x1f3a */
L01d7a:
    TR(0x01d7a); CYC(23); PUSH(0x07cd); goto L01924; /* 015b:07ca call 0x1924 */
L01d7d:
    TR(0x01d7d); CYC(23); PUSH(0x07d0); goto L01988; /* 015b:07cd call 0x1988 */
L01d80:
    TR(0x01d80); CYC(82); DX = POP(); /* 015b:07d0 pop dx */
    TR(0x01d81); CX = POP(); /* 015b:07d1 pop cx */
    TR(0x01d82); BX = POP(); /* 015b:07d2 pop bx */
    TR(0x01d83); AX = POP(); /* 015b:07d3 pop ax */
    TR(0x01d84); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:07d4 retf  */

/* ---- f_015b_07d5 */
L01d85:
    TR(0x01d85); CYC(58); AL = RB(DS_, 0x50); /* 015b:07d5 mov al, byte ptr [0x50] */
    TR(0x01d88); WW(DS_, 0x5fc, 0x64); /* 015b:07d8 mov word ptr [0x5fc], 0x64 */
    TR(0x01d8e); { uint8_t a_ = AL, b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:07de cmp al, 6 */
    TR(0x01d90); if (ZF) goto L01da4; /* 015b:07e0 je 0x1da4 */
L01d92:
    TR(0x01d92); CYC(12); if (!CF) goto L01db0; /* 015b:07e2 jae 0x1db0 */
L01d94:
    TR(0x01d94); CYC(20); { uint8_t a_ = AL, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:07e4 cmp al, 4 */
    TR(0x01d96); if (CF) goto L01db0; /* 015b:07e6 jb 0x1db0 */
L01d98:
    TR(0x01d98); CYC(64); WB(DS_, 0x87, 0x2); /* 015b:07e8 mov byte ptr [0x87], 2 */
    TR(0x01d9d); WW(DS_, 0x5fa, 0xa0); /* 015b:07ed mov word ptr [0x5fa], 0xa0 */
    TR(0x01da3); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:07f3 ret  */
L01da4:
    TR(0x01da4); CYC(64); WB(DS_, 0x87, 0x1); /* 015b:07f4 mov byte ptr [0x87], 1 */
    TR(0x01da9); WW(DS_, 0x5fa, 0x140); /* 015b:07f9 mov word ptr [0x5fa], 0x140 */
    TR(0x01daf); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:07ff ret  */
L01db0:
    TR(0x01db0); CYC(40); WB(DS_, 0x87, 0x0); /* 015b:0800 mov byte ptr [0x87], 0 */
    TR(0x01db5); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0805 ret  */

/* ---- f_015b_0820 */
L01dd0:
    TR(0x01dd0); CYC(139); WW(DS_, 0x61a, SP); /* 015b:0820 mov word ptr [0x61a], sp */
    TR(0x01dd4); PUSH(AX); /* 015b:0824 push ax */
    TR(0x01dd5); PUSH(BX); /* 015b:0825 push bx */
    TR(0x01dd6); PUSH(CX); /* 015b:0826 push cx */
    TR(0x01dd7); PUSH(DX); /* 015b:0827 push dx */
    TR(0x01dd8); PUSH(SI); /* 015b:0828 push si */
    TR(0x01dd9); PUSH(DI); /* 015b:0829 push di */
    TR(0x01dda); CL = BL; /* 015b:082a mov cl, bl */
    TR(0x01ddc); PUSH(0x082f); goto L01e7f; /* 015b:082c call 0x1e7f */
L01ddf:
    TR(0x01ddf); CYC(12); if (ZF) goto L01e27; /* 015b:082f je 0x1e27 */
    TR(0x01de1); CYC(36); { uint8_t a_ = RB(DS_, 0x50), b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:0831 cmp byte ptr [0x50], 6 */
    TR(0x01de6); if (ZF) goto L01e1e; /* 015b:0836 je 0x1e1e */
    TR(0x01de8); CYC(49); WB(DS_, (uint16_t)(BX + DI), CL); /* 015b:0838 mov byte ptr [bx + di], cl */
    TR(0x01dea); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:083a inc bx */
    TR(0x01deb); CH = BL; /* 015b:083b mov ch, bl */
    TR(0x01ded); PUSH(0x0840); goto L01a53; /* 015b:083d call 0x1a53 */
L01df0:
    TR(0x01df0); CYC(48); CL = RB(DS_, (uint16_t)(BX + SI)); /* 015b:0840 mov cl, byte ptr [bx + si] */
    TR(0x01df2); WB(DS_, (uint16_t)(BX + DI), CL); /* 015b:0842 mov byte ptr [bx + di], cl */
    TR(0x01df4); { uint8_t a_ = BL, b_ = BL; unsigned r_ = (unsigned)(a_ | b_);   BL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0844 or bl, bl */
    TR(0x01df6); if (!ZF) goto L01e00; /* 015b:0846 jne 0x1e00 */
    TR(0x01df8); CYC(24); { uint8_t a_ = CL, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0848 cmp cl, 8 */
    TR(0x01dfb); if (CF) goto L01e00; /* 015b:084b jb 0x1e00 */
    TR(0x01dfd); CYC(12); { uint8_t a_ = CL, b_ = 0x10; unsigned r_ = (unsigned)(a_ | b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:084d or cl, 0x10 */
L01e00:
    TR(0x01e00); CYC(107); PUSH(BX); /* 015b:0850 push bx */
    TR(0x01e01); PUSH(CX); /* 015b:0851 push cx */
    TR(0x01e02); PUSH(DI); /* 015b:0852 push di */
    TR(0x01e03); PUSH(SI); /* 015b:0853 push si */
    TR(0x01e04); BH = BL; /* 015b:0854 mov bh, bl */
    TR(0x01e06); BL = CL; /* 015b:0856 mov bl, cl */
    TR(0x01e08); AH = 0xb; /* 015b:0858 mov ah, 0xb */
    TR(0x01e0a); PUSH(0x085d); goto L015df; /* 015b:085a call 0x15df */
L01e0d:
    TR(0x01e0d); CYC(72); SI = POP(); /* 015b:085d pop si */
    TR(0x01e0e); DI = POP(); /* 015b:085e pop di */
    TR(0x01e0f); CX = POP(); /* 015b:085f pop cx */
    TR(0x01e10); BX = POP(); /* 015b:0860 pop bx */
    TR(0x01e11); BX++; /* 015b:0861 inc bx */
    TR(0x01e12); { uint8_t a_ = BL, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0862 cmp bl, ch */
    TR(0x01e14); if (CF) goto L01df0; /* 015b:0864 jb 0x1df0 */
    TR(0x01e16); CYC(35); WB(DS_, 0x82, 0x0); /* 015b:0866 mov byte ptr [0x82], 0 */
    TR(0x01e1b); goto L01a69; /* 015b:086b jmp 0x1a69 */
L01e1e:
    TR(0x01e1e); CYC(39); WW(DS_, 0x68, 0x0); /* 015b:086e mov word ptr [0x68], 0 */
    TR(0x01e24); goto L02635; /* 015b:0874 jmp 0x2635 */
L01e27:
    TR(0x01e27); CYC(23); PUSH(0x087a); goto L01a44; /* 015b:0877 call 0x1a44 */
L01e2a:
    TR(0x01e2a); CYC(24); { uint8_t a_ = RB(DS_, (uint16_t)(BX + SI)), b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:087a cmp byte ptr [bx + si], 0x20 */
L01e2d:
    TR(0x01e2d); CYC(12); if (!CF) goto L01e1e; /* 015b:087d jae 0x1e1e */
    TR(0x01e2f); CYC(24); BX++; /* 015b:087f inc bx */
    TR(0x01e30); /* 015b:0880 cmp bl, ch */
    TR(0x01e32); if (BL >= CH) goto L01e39; /* 015b:0882 jae 0x1e39 */
    TR(0x01e34); CYC(39); { uint8_t a_ = RB(DS_, (uint16_t)(BX + SI)), b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:0884 cmp byte ptr [bx + si], 0x10 */
    TR(0x01e37); goto L01e2d; /* 015b:0887 jmp 0x1e2d */
L01e39:
    TR(0x01e39); CYC(220); BX = 0; /* 015b:0889 xor bx, bx */
    TR(0x01e3b); CL = RB(DS_, (uint16_t)(BX + SI)); /* 015b:088b mov cl, byte ptr [bx + si] */
    TR(0x01e3d); WB(DS_, (uint16_t)(BX + DI), CL); /* 015b:088d mov byte ptr [bx + di], cl */
    TR(0x01e3f); BX++; /* 015b:088f inc bx */
    TR(0x01e40); CH = RB(DS_, (uint16_t)(BX + SI)); /* 015b:0890 mov ch, byte ptr [bx + si] */
    TR(0x01e42); WB(DS_, (uint16_t)(BX + DI), CH); /* 015b:0892 mov byte ptr [bx + di], ch */
    TR(0x01e44); BX++; /* 015b:0894 inc bx */
    TR(0x01e45); DL = RB(DS_, (uint16_t)(BX + SI)); /* 015b:0895 mov dl, byte ptr [bx + si] */
    TR(0x01e47); WB(DS_, (uint16_t)(BX + DI), DL); /* 015b:0897 mov byte ptr [bx + di], dl */
    TR(0x01e49); DH = CL; /* 015b:0899 mov dh, cl */
    TR(0x01e4b); DH &= 0xf; /* 015b:089b and dh, 0xf */
    TR(0x01e4e); AL = CH; /* 015b:089e mov al, ch */
    TR(0x01e50); AL <<= 1; /* 015b:08a0 shl al, 1 */
    TR(0x01e52); AL &= 0x10; /* 015b:08a2 and al, 0x10 */
    TR(0x01e54); AL |= DL; /* 015b:08a4 or al, dl */
    TR(0x01e56); CH &= 0x7; /* 015b:08a6 and ch, 7 */
    TR(0x01e59); CH <<= 1; /* 015b:08a9 shl ch, 1 */
    TR(0x01e5b); CH <<= 1; /* 015b:08ab shl ch, 1 */
    TR(0x01e5d); CH <<= 1; /* 015b:08ad shl ch, 1 */
    TR(0x01e5f); CH <<= 1; /* 015b:08af shl ch, 1 */
    TR(0x01e61); /* 015b:08b1 test cl, 0x10 */
    TR(0x01e64); if ((uint8_t)(CL & 0x10) == 0) goto L01e69; /* 015b:08b4 je 0x1e69 */
    TR(0x01e66); CYC(12); CH |= 0x80; /* 015b:08b6 or ch, 0x80 */
L01e69:
    TR(0x01e69); CYC(87); { uint8_t a_ = CH, b_ = DH; unsigned r_ = (unsigned)(a_ | b_);   CH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:08b9 or ch, dh */
    TR(0x01e6b); BL = AL; /* 015b:08bb mov bl, al */
    TR(0x01e6d); BH = 0x0; /* 015b:08bd mov bh, 0 */
    TR(0x01e6f); WB(DS_, 0x81, CH); /* 015b:08bf mov byte ptr [0x81], ch */
    TR(0x01e73); WB(DS_, 0x82, CH); /* 015b:08c3 mov byte ptr [0x82], ch */
    TR(0x01e77); AH = 0xb; /* 015b:08c7 mov ah, 0xb */
    TR(0x01e79); PUSH(0x08cc); goto L015df; /* 015b:08c9 call 0x15df */
L01e7c:
    TR(0x01e7c); CYC(15); goto L01a69; /* 015b:08cc jmp 0x1a69 */

/* ---- f_015b_08cf */
L01e7f:
    TR(0x01e7f); CYC(20); BH |= BH; /* 015b:08cf or bh, bh */
    TR(0x01e81); if ((uint8_t)BH != 0) goto L01e1e; /* 015b:08d1 jne 0x1e1e */
    TR(0x01e83); CYC(73); DI = 0x6a; /* 015b:08d3 mov di, 0x6a */
    TR(0x01e86); SI = 0x7e; /* 015b:08d6 mov si, 0x7e */
    TR(0x01e89); CH = 0x3; /* 015b:08d9 mov ch, 3 */
    TR(0x01e8b); BX = RW(DS_, 0x68); /* 015b:08db mov bx, word ptr [0x68] */
    TR(0x01e8f); PUSH(0x08e2); goto L019b1; /* 015b:08df call 0x19b1 */
L01e92:
    TR(0x01e92); CYC(12); if (ZF) goto L01e99; /* 015b:08e2 je 0x1e99 */
    TR(0x01e94); CYC(20); SI = 0x83; /* 015b:08e4 mov si, 0x83 */
    TR(0x01e97); CH = 0x4; /* 015b:08e7 mov ch, 4 */
L01e99:
    TR(0x01e99); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:08e9 ret  */

/* ---- f_015b_08f5 */
L01ea5:
    TR(0x01ea5); CYC(52); BL = 0x0; /* 015b:08f5 mov bl, 0 */
    TR(0x01ea7); { uint8_t a_ = BL, b_ = RB(DS_, 0x11); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:08f7 cmp bl, byte ptr [0x11] */
    TR(0x01eab); WB(DS_, 0x11, BL); /* 015b:08fb mov byte ptr [0x11], bl */
    TR(0x01eaf); if (ZF) goto L01eb4; /* 015b:08ff je 0x1eb4 */
    TR(0x01eb1); CYC(23); PUSH(0x0904); goto L01f3a; /* 015b:0901 call 0x1f3a */
L01eb4:
    TR(0x01eb4); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:0904 retf  */

/* ---- f_015b_098a */
L01f3a:
    TR(0x01f3a); CYC(153); PUSH(AX); /* 015b:098a push ax */
    TR(0x01f3b); PUSH(BX); /* 015b:098b push bx */
    TR(0x01f3c); PUSH(CX); /* 015b:098c push cx */
    TR(0x01f3d); PUSH(DX); /* 015b:098d push dx */
    TR(0x01f3e); PUSH(SI); /* 015b:098e push si */
    TR(0x01f3f); PUSH(DI); /* 015b:098f push di */
    TR(0x01f40); DH = 0x18; /* 015b:0990 mov dh, 0x18 */
    TR(0x01f42); DL = 0x0; /* 015b:0992 mov dl, 0 */
    TR(0x01f44); BH = RB(DS_, 0x51); /* 015b:0994 mov bh, byte ptr [0x51] */
    TR(0x01f48); AH = 0x2; /* 015b:0998 mov ah, 2 */
    TR(0x01f4a); PUSH(0x099d); goto L015df; /* 015b:099a call 0x15df */
L01f4d:
    TR(0x01f4d); CYC(34); AL = RB(DS_, 0x11); /* 015b:099d mov al, byte ptr [0x11] */
    TR(0x01f50); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:09a0 or al, al */
    TR(0x01f52); if (!ZF) goto L01f6d; /* 015b:09a2 jne 0x1f6d */
L01f54:
    TR(0x01f54); CYC(71); BL = RB(DS_, 0x82); /* 015b:09a4 mov bl, byte ptr [0x82] */
    TR(0x01f58); CL = RB(DS_, 0x602); /* 015b:09a8 mov cl, byte ptr [0x602] */
    TR(0x01f5c); CH = 0x0; /* 015b:09ac mov ch, 0 */
    TR(0x01f5e); AH = 0x9; /* 015b:09ae mov ah, 9 */
    TR(0x01f60); PUSH(0x09b3); goto L015df; /* 015b:09b0 call 0x15df */
L01f63:
    TR(0x01f63); CYC(23); PUSH(0x09b6); goto L01929; /* 015b:09b3 call 0x1929 */
L01f66:
    TR(0x01f66); CYC(92); DI = POP(); /* 015b:09b6 pop di */
    TR(0x01f67); SI = POP(); /* 015b:09b7 pop si */
    TR(0x01f68); DX = POP(); /* 015b:09b8 pop dx */
    TR(0x01f69); CX = POP(); /* 015b:09b9 pop cx */
    TR(0x01f6a); BX = POP(); /* 015b:09ba pop bx */
    TR(0x01f6b); AX = POP(); /* 015b:09bb pop ax */
    TR(0x01f6c); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:09bc ret  */
L01f6d:
    TR(0x01f6d); CYC(31); BL = 0x7; /* 015b:09bd mov bl, 7 */
    TR(0x01f6f); PUSH(0x09c2); goto L019b1; /* 015b:09bf call 0x19b1 */
L01f72:
    TR(0x01f72); CYC(12); if (!ZF) goto L01f7d; /* 015b:09c2 jne 0x1f7d */
    TR(0x01f74); CYC(36); /* 015b:09c4 cmp byte ptr [0x7f], 0 */
    TR(0x01f79); if (RB(DS_, 0x7f) != 0x0) goto L01f7d; /* 015b:09c9 jne 0x1f7d */
    TR(0x01f7b); CYC(8); BL = 0x70; /* 015b:09cb mov bl, 0x70 */
L01f7d:
    TR(0x01f7d); CYC(64); DI = 0x16; /* 015b:09cd mov di, 0x16 */
    TR(0x01f80); AL = 0x31; /* 015b:09d0 mov al, 0x31 */
    TR(0x01f82); AH = 0x5; /* 015b:09d2 mov ah, 5 */
    TR(0x01f84); { uint8_t a_ = RB(DS_, 0x602), b_ = 0x28; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:09d4 cmp byte ptr [0x602], 0x28 */
    TR(0x01f89); if (ZF) goto L01f8d; /* 015b:09d9 je 0x1f8d */
    TR(0x01f8b); CYC(8); AH = 0xa; /* 015b:09db mov ah, 0xa */
L01f8d:
    TR(0x01f8d); CYC(69); PUSH(AX); /* 015b:09dd push ax */
    TR(0x01f8e); PUSH(BX); /* 015b:09de push bx */
    TR(0x01f8f); BL = RB(DS_, 0x81); /* 015b:09df mov bl, byte ptr [0x81] */
    TR(0x01f93); PUSH(0x09e6); goto L01fd9; /* 015b:09e3 call 0x1fd9 */
L01f96:
    TR(0x01f96); CYC(68); BX = DI; /* 015b:09e6 mov bx, di */
    TR(0x01f98); CX = RW(DS_, BX); /* 015b:09e8 mov cx, word ptr [bx] */
    TR(0x01f9a); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:09ea mov si, word ptr [bx + 2] */
    TR(0x01f9d); /* 015b:09ed cmp cx, 6 */
    TR(0x01fa0); if (CX < 0x6) goto L01fa5; /* 015b:09f0 jb 0x1fa5 */
    TR(0x01fa2); CYC(12); CX = 0x6; /* 015b:09f2 mov cx, 6 */
L01fa5:
    TR(0x01fa5); CYC(56); BX = POP(); /* 015b:09f5 pop bx */
    TR(0x01fa6); PUSH(BX); /* 015b:09f6 push bx */
    TR(0x01fa7); PUSH(CX); /* 015b:09f7 push cx */
    TR(0x01fa8); if (CX == 0) goto L01fb0; /* 015b:09f8 jcxz 0x1fb0 */
L01faa:
    TR(0x01faa); CYC(35); LODSB(DS_); /* 015b:09fa lodsb al, byte ptr [si] */
    TR(0x01fab); PUSH(0x09fe); goto L01fd3; /* 015b:09fb call 0x1fd3 */
L01fae:
    TR(0x01fae); CYC(17); if (--CX) goto L01faa; /* 015b:09fe loop 0x1faa */
L01fb0:
    TR(0x01fb0); CYC(44); BX = POP(); /* 015b:0a00 pop bx */
    TR(0x01fb1); CL = 0x7; /* 015b:0a01 mov cl, 7 */
    TR(0x01fb3); { uint8_t a_ = CL, b_ = BL; unsigned r_ = (unsigned)a_ - b_;   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0a03 sub cl, bl */
    TR(0x01fb5); BL = RB(DS_, 0x82); /* 015b:0a05 mov bl, byte ptr [0x82] */
L01fb9:
    TR(0x01fb9); CYC(31); AL = 0x20; /* 015b:0a09 mov al, 0x20 */
    TR(0x01fbb); PUSH(0x0a0e); goto L01fd9; /* 015b:0a0b call 0x1fd9 */
L01fbe:
    TR(0x01fbe); CYC(17); if (--CX) goto L01fb9; /* 015b:0a0e loop 0x1fb9 */
    TR(0x01fc0); CYC(64); DI += 0x4; /* 015b:0a10 add di, 4 */
    TR(0x01fc3); BX = POP(); /* 015b:0a13 pop bx */
    TR(0x01fc4); AX = POP(); /* 015b:0a14 pop ax */
    TR(0x01fc5); AL++; /* 015b:0a15 inc al */
    TR(0x01fc7); { uint8_t a_ = AL, b_ = 0x3a; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:0a17 cmp al, 0x3a */
    TR(0x01fc9); if (CF) goto L01fcd; /* 015b:0a19 jb 0x1fcd */
    TR(0x01fcb); CYC(8); AL = 0x30; /* 015b:0a1b mov al, 0x30 */
L01fcd:
    TR(0x01fcd); CYC(20); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0a1d dec ah */
    TR(0x01fcf); if (!ZF) goto L01f8d; /* 015b:0a1f jne 0x1f8d */
    TR(0x01fd1); CYC(15); goto L01f63; /* 015b:0a21 jmp 0x1f63 */

/* ---- f_015b_0a23 */
L01fd3:
    TR(0x01fd3); CYC(20); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0a23 cmp al, 0xd */
    TR(0x01fd5); if (!ZF) goto L01fd9; /* 015b:0a25 jne 0x1fd9 */
    TR(0x01fd7); CYC(8); AL = 0x1b; /* 015b:0a27 mov al, 0x1b */

/* ---- f_015b_0a29 */
L01fd9:
    TR(0x01fd9); CYC(88); PUSH(CX); /* 015b:0a29 push cx */
    TR(0x01fda); PUSH(DI); /* 015b:0a2a push di */
    TR(0x01fdb); PUSH(SI); /* 015b:0a2b push si */
    TR(0x01fdc); CX = 0x1; /* 015b:0a2c mov cx, 1 */
    TR(0x01fdf); AH = 0x9; /* 015b:0a2f mov ah, 9 */
    TR(0x01fe1); PUSH(0x0a34); goto L015df; /* 015b:0a31 call 0x15df */
L01fe4:
    TR(0x01fe4); CYC(39); { uint8_t a_ = DL, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:0a34 inc dl */
    TR(0x01fe6); AH = 0x2; /* 015b:0a36 mov ah, 2 */
    TR(0x01fe8); PUSH(0x0a3b); goto L015df; /* 015b:0a38 call 0x15df */
L01feb:
    TR(0x01feb); CYC(56); SI = POP(); /* 015b:0a3b pop si */
    TR(0x01fec); DI = POP(); /* 015b:0a3c pop di */
    TR(0x01fed); CX = POP(); /* 015b:0a3d pop cx */
    TR(0x01fee); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0a3e ret  */

/* ---- f_015b_0a59 */
L02009:
    TR(0x02009); CYC(139); WW(DS_, 0x61a, SP); /* 015b:0a59 mov word ptr [0x61a], sp */
    TR(0x0200d); PUSH(AX); /* 015b:0a5d push ax */
    TR(0x0200e); PUSH(BX); /* 015b:0a5e push bx */
    TR(0x0200f); PUSH(CX); /* 015b:0a5f push cx */
    TR(0x02010); PUSH(DX); /* 015b:0a60 push dx */
    TR(0x02011); PUSH(SI); /* 015b:0a61 push si */
    TR(0x02012); PUSH(DI); /* 015b:0a62 push di */
    TR(0x02013); CL = BL; /* 015b:0a63 mov cl, bl */
    TR(0x02015); PUSH(0x0a68); goto L020d3; /* 015b:0a65 call 0x20d3 */
L02018:
    TR(0x02018); CYC(31); AH = BL; /* 015b:0a68 mov ah, bl */
    TR(0x0201a); PUSH(0x0a6d); goto L01a44; /* 015b:0a6a call 0x1a44 */
L0201d:
    TR(0x0201d); CYC(60); CX = RW(DS_, SI); /* 015b:0a6d mov cx, word ptr [si] */
    TR(0x0201f); DX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:0a6f mov dx, word ptr [si + 2] */
    TR(0x02022); /* 015b:0a72 cmp ah, 3 */
    TR(0x02025); if (AH >= 0x3) goto L02029; /* 015b:0a75 jae 0x2029 */
L02027:
    TR(0x02027); CYC(8); DH = DL; /* 015b:0a77 mov dh, dl */
L02029:
    TR(0x02029); CYC(36); AH = RB(DS_, 0x602); /* 015b:0a79 mov ah, byte ptr [0x602] */
    TR(0x0202d); CL |= CL; /* 015b:0a7d or cl, cl */
    TR(0x0202f); if ((uint8_t)CL != 0) goto L0206c; /* 015b:0a7f jne 0x206c */
    TR(0x02031); CYC(24); /* 015b:0a81 cmp dh, 8 */
    TR(0x02034); if (DH >= 0x8) goto L02063; /* 015b:0a84 jae 0x2063 */
    TR(0x02036); CYC(24); /* 015b:0a86 cmp dl, 8 */
    TR(0x02039); if (DL >= 0x8) goto L02063; /* 015b:0a89 jae 0x2063 */
    TR(0x0203b); CYC(24); /* 015b:0a8b cmp ah, 0x50 */
    TR(0x0203e); if (AH != 0x50) goto L0204a; /* 015b:0a8e jne 0x204a */
    TR(0x02040); CYC(24); /* 015b:0a90 cmp dh, 4 */
    TR(0x02043); if (DH >= 0x4) goto L02063; /* 015b:0a93 jae 0x2063 */
    TR(0x02045); CYC(24); /* 015b:0a95 cmp dl, 4 */
    TR(0x02048); if (DL >= 0x4) goto L02063; /* 015b:0a98 jae 0x2063 */
L0204a:
    TR(0x0204a); CYC(32); AL = 0x2; /* 015b:0a9a mov al, 2 */
    TR(0x0204c); /* 015b:0a9c cmp ah, 0x28 */
    TR(0x0204f); if (AH == 0x28) goto L02059; /* 015b:0a9f je 0x2059 */
    TR(0x02051); CYC(20); CH |= CH; /* 015b:0aa1 or ch, ch */
    TR(0x02053); if ((uint8_t)CH == 0) goto L0208f; /* 015b:0aa3 je 0x208f */
    TR(0x02055); CYC(23); AL++; /* 015b:0aa5 inc al */
    TR(0x02057); goto L0208f; /* 015b:0aa7 jmp 0x208f */
L02059:
    TR(0x02059); CYC(28); AL--; /* 015b:0aa9 dec al */
    TR(0x0205b); CH |= CH; /* 015b:0aab or ch, ch */
    TR(0x0205d); if ((uint8_t)CH != 0) goto L0208f; /* 015b:0aad jne 0x208f */
    TR(0x0205f); CYC(23); AL--; /* 015b:0aaf dec al */
    TR(0x02061); goto L0208f; /* 015b:0ab1 jmp 0x208f */
L02063:
    TR(0x02063); CYC(39); WW(DS_, 0x68, 0x0); /* 015b:0ab3 mov word ptr [0x68], 0 */
    TR(0x02069); goto L02635; /* 015b:0ab9 jmp 0x2635 */
L0206c:
    TR(0x0206c); CYC(24); /* 015b:0abc cmp dx, 0 */
    TR(0x0206f); if (DX != 0x0) goto L02063; /* 015b:0abf jne 0x2063 */
L02071:
    TR(0x02071); CYC(36); { uint8_t a_ = RB(DS_, 0x50), b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0ac1 cmp byte ptr [0x50], 7 */
    TR(0x02076); if (ZF) goto L020c3; /* 015b:0ac6 je 0x20c3 */
L02078:
    TR(0x02078); CYC(40); AL = 0x6; /* 015b:0ac8 mov al, 6 */
    TR(0x0207a); { uint8_t a_ = CL, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:0aca cmp cl, 2 */
    TR(0x0207d); AH = 0x50; /* 015b:0acd mov ah, 0x50 */
    TR(0x0207f); if (ZF) goto L0208f; /* 015b:0acf je 0x208f */
L02081:
    TR(0x02081); CYC(36); AH = 0x28; /* 015b:0ad1 mov ah, 0x28 */
    TR(0x02083); AL--; /* 015b:0ad3 dec al */
    TR(0x02085); CL--; /* 015b:0ad5 dec cl */
    TR(0x02087); if ((uint8_t)CL != 0) goto L02063; /* 015b:0ad7 jne 0x2063 */
L02089:
    TR(0x02089); CYC(20); CH |= CH; /* 015b:0ad9 or ch, ch */
    TR(0x0208b); if ((uint8_t)CH != 0) goto L0208f; /* 015b:0adb jne 0x208f */
L0208d:
    TR(0x0208d); CYC(8); AL--; /* 015b:0add dec al */
L0208f:
    TR(0x0208f); CYC(158); CX = RW(DS_, SI); /* 015b:0adf mov cx, word ptr [si] */
    TR(0x02091); WW(DS_, DI, CX); /* 015b:0ae1 mov word ptr [di], cx */
    TR(0x02093); CX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:0ae3 mov cx, word ptr [si + 2] */
    TR(0x02096); WW(DS_, (uint16_t)(DI + 0x2), CX); /* 015b:0ae6 mov word ptr [di + 2], cx */
    TR(0x02099); WB(DS_, 0x602, AH); /* 015b:0ae9 mov byte ptr [0x602], ah */
    TR(0x0209d); CX = RW(DS_, 0x50); /* 015b:0aed mov cx, word ptr [0x50] */
    TR(0x020a1); WB(DS_, 0x50, AL); /* 015b:0af1 mov byte ptr [0x50], al */
    TR(0x020a4); WW(DS_, 0x51, DX); /* 015b:0af4 mov word ptr [0x51], dx */
    TR(0x020a8); { uint8_t a_ = AL, b_ = CL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0af8 cmp al, cl */
    TR(0x020aa); if (ZF) goto L020c8; /* 015b:0afa je 0x20c8 */
L020ac:
    TR(0x020ac); CYC(95); AX = 0x7; /* 015b:0afc mov ax, 7 */
    TR(0x020af); WW(DS_, 0x7e, AX); /* 015b:0aff mov word ptr [0x7e], ax */
    TR(0x020b2); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:0b02 xchg ah, al */
    TR(0x020b4); WW(DS_, 0x80, AX); /* 015b:0b04 mov word ptr [0x80], ax */
    TR(0x020b7); WB(DS_, 0x82, AH); /* 015b:0b07 mov byte ptr [0x82], ah */
    TR(0x020bb); PUSH(0x0b0e); goto L019b1; /* 015b:0b0b call 0x19b1 */
L020be:
    TR(0x020be); CYC(12); if (ZF) goto L020c3; /* 015b:0b0e je 0x20c3 */
L020c0:
    TR(0x020c0); CYC(14); WB(DS_, 0x82, AL); /* 015b:0b10 mov byte ptr [0x82], al */
L020c3:
    TR(0x020c3); CYC(20); PUSH(CS_); PUSH(0x0b18); CS_ = SEG(0x15b); goto L01d61; /* 015b:0b13 lcall 0x15b, 0x7b1 */
L020c8:
    TR(0x020c8); CYC(45); AL = RB(DS_, 0x52); /* 015b:0b18 mov al, byte ptr [0x52] */
    TR(0x020cb); AH = 0x5; /* 015b:0b1b mov ah, 5 */
    TR(0x020cd); PUSH(0x0b20); goto L015df; /* 015b:0b1d call 0x15df */
L020d0:
    TR(0x020d0); CYC(15); goto L01a69; /* 015b:0b20 jmp 0x1a69 */

/* ---- f_015b_0b23 */
L020d3:
    TR(0x020d3); CYC(20); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0b23 or bh, bh */
    TR(0x020d5); if (!ZF) goto L02063; /* 015b:0b25 jne 0x2063 */
L020d7:
    TR(0x020d7); CYC(70); DI = 0x6a; /* 015b:0b27 mov di, 0x6a */
    TR(0x020da); SI = 0x7a; /* 015b:0b2a mov si, 0x7a */
    TR(0x020dd); BX = RW(DS_, 0x68); /* 015b:0b2d mov bx, word ptr [0x68] */
    TR(0x020e1); CH = 0x4; /* 015b:0b31 mov ch, 4 */
    TR(0x020e3); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0b33 ret  */

/* ---- f_015b_0b91 */
L02141:
    TR(0x02141); CYC(50); PUSH(BX); /* 015b:0b91 push bx */
    TR(0x02142); PUSH(AX); /* 015b:0b92 push ax */
    TR(0x02143); BH |= BH; /* 015b:0b93 or bh, bh */
    TR(0x02145); if ((uint8_t)BH != 0) goto L02179; /* 015b:0b95 jne 0x2179 */
    TR(0x02147); CYC(28); { uint8_t a_ = BL, b_ = RB(DS_, 0x602); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0b97 cmp bl, byte ptr [0x602] */
    TR(0x0214b); if (ZF) goto L02176; /* 015b:0b9b je 0x2176 */
    TR(0x0214d); CYC(40); AH = RB(DS_, 0x50); /* 015b:0b9d mov ah, byte ptr [0x50] */
    TR(0x02151); /* 015b:0ba1 cmp bl, 0x50 */
    TR(0x02154); if (BL == 0x50) goto L0215b; /* 015b:0ba4 je 0x215b */
    TR(0x02156); CYC(24); /* 015b:0ba6 cmp bl, 0x28 */
    TR(0x02159); if (BL != 0x28) goto L02179; /* 015b:0ba9 jne 0x2179 */
L0215b:
    TR(0x0215b); CYC(24); { uint8_t a_ = AH, b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:0bab cmp ah, 7 */
    TR(0x0215e); if (ZF) goto L02176; /* 015b:0bae je 0x2176 */
    TR(0x02160); CYC(88); { uint8_t a_ = AH, b_ = 0x2; unsigned r_ = (unsigned)(a_ ^ b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0bb0 xor ah, 2 */
    TR(0x02163); WB(DS_, 0x602, BL); /* 015b:0bb3 mov byte ptr [0x602], bl */
    TR(0x02167); WB(DS_, 0x50, AH); /* 015b:0bb7 mov byte ptr [0x50], ah */
    TR(0x0216b); WW(DS_, 0x51, 0x0); /* 015b:0bbb mov word ptr [0x51], 0 */
    TR(0x02171); PUSH(CS_); PUSH(0x0bc6); CS_ = SEG(0x15b); goto L01d61; /* 015b:0bc1 lcall 0x15b, 0x7b1 */
L02176:
    TR(0x02176); CYC(44); AX = POP(); /* 015b:0bc6 pop ax */
    TR(0x02177); BX = POP(); /* 015b:0bc7 pop bx */
    TR(0x02178); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0bc8 ret  */
L02179:
    TR(0x02179); CYC(15); goto L02635; /* 015b:0bc9 jmp 0x2635 */

/* ---- f_015b_0bcc */
L0217c:
    TR(0x0217c); CYC(18); WW(DS_, 0x61a, SP); /* 015b:0bcc mov word ptr [0x61a], sp */

/* ---- f_015b_0bd0 */
L02180:
    TR(0x02180); CYC(15); PUSH(BX); /* 015b:0bd0 push bx */
L02181:
    TR(0x02181); CYC(23); PUSH(0x0bd4); goto L045c1; /* 015b:0bd1 call 0x45c1 */
L02184:
    TR(0x02184); CYC(12); if (CF) goto L02191; /* 015b:0bd4 jb 0x2191 */
L02186:
    TR(0x02186); CYC(15); PUSH(CX); /* 015b:0bd6 push cx */
L02187:
    TR(0x02187); CYC(15); PUSH(DX); /* 015b:0bd7 push dx */
L02188:
    TR(0x02188); CYC(8); CX = 0; /* 015b:0bd8 xor cx, cx */
L0218a:
    TR(0x0218a); CYC(18); DX = RW(DS_, BX); /* 015b:0bda mov dx, word ptr [bx] */
L0218c:
    TR(0x0218c); CYC(23); PUSH(0x0bdf); goto L0464f; /* 015b:0bdc call 0x464f */
L0218f:
    TR(0x0218f); CYC(12); DX = POP(); /* 015b:0bdf pop dx */
L02190:
    TR(0x02190); CYC(12); CX = POP(); /* 015b:0be0 pop cx */
L02191:
    TR(0x02191); CYC(8); { uint16_t t_ = DX; DX = BX; BX = t_; } /* 015b:0be1 xchg dx, bx */
L02193:
    TR(0x02193); CYC(23); PUSH(0x0be6); goto L04674; /* 015b:0be3 call 0x4674 */
L02196:
    TR(0x02196); CYC(15); PUSH(SI); /* 015b:0be6 push si */
L02197:
    TR(0x02197); CYC(15); PUSH(DI); /* 015b:0be7 push di */
L02198:
    TR(0x02198); CYC(8); DI = BX; /* 015b:0be8 mov di, bx */
L0219a:
    TR(0x0219a); CYC(8); SI = DX; /* 015b:0bea mov si, dx */
L0219c:
    TR(0x0219c); CYC(26); MOVSW(DS_); /* 015b:0bec movsw word ptr es:[di], word ptr [si] */
L0219d:
    TR(0x0219d); CYC(26); MOVSW(DS_); /* 015b:0bed movsw word ptr es:[di], word ptr [si] */
L0219e:
    TR(0x0219e); CYC(8); { uint16_t t_ = DX; DX = BX; BX = t_; } /* 015b:0bee xchg dx, bx */
L021a0:
    TR(0x021a0); CYC(28); { uint16_t a_ = RW(DS_, BX), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0bf0 cmp word ptr [bx], 0 */
L021a3:
    TR(0x021a3); CYC(12); if (ZF) goto L021ae; /* 015b:0bf3 je 0x21ae */
L021a5:
    TR(0x021a5); CYC(59); DI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:0bf5 mov di, word ptr [bx + 2] */
    TR(0x021a8); WW(DS_, (uint16_t)(DI + 0xfffe), DX); /* 015b:0bf8 mov word ptr [di - 2], dx */
    TR(0x021ab); PUSH(0x0bfe); goto L04617; /* 015b:0bfb call 0x4617 */
L021ae:
    TR(0x021ae); CYC(12); DI = POP(); /* 015b:0bfe pop di */
L021af:
    TR(0x021af); CYC(12); SI = POP(); /* 015b:0bff pop si */
L021b0:
    TR(0x021b0); CYC(12); BX = POP(); /* 015b:0c00 pop bx */
L021b1:
    TR(0x021b1); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:0c01 retf  */

/* ---- f_015b_0c3c */
L021ec:
    TR(0x021ec); CYC(15); PUSH(CX); /* 015b:0c3c push cx */
L021ed:
    TR(0x021ed); CYC(15); PUSH(SI); /* 015b:0c3d push si */
L021ee:
    TR(0x021ee); CYC(15); PUSH(DI); /* 015b:0c3e push di */
L021ef:
    TR(0x021ef); CYC(18); DI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:0c3f mov di, word ptr [bx + 2] */
L021f2:
    TR(0x021f2); CYC(18); CX = RW(DS_, BX); /* 015b:0c42 mov cx, word ptr [bx] */
L021f4:
    TR(0x021f4); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:0c44 xchg bx, ax */
L021f5:
    TR(0x021f5); CYC(18); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:0c45 mov si, word ptr [bx + 2] */
L021f8:
    TR(0x021f8); CYC(17); { uint16_t a_ = CX, b_ = RW(DS_, BX); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:0c48 cmp cx, word ptr [bx] */
L021fa:
    TR(0x021fa); CYC(12); if (CF || ZF) goto L021fe; /* 015b:0c4a jbe 0x21fe */
L021fc:
    TR(0x021fc); CYC(18); CX = RW(DS_, BX); /* 015b:0c4c mov cx, word ptr [bx] */
L021fe:
    TR(0x021fe); CYC(8); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0c4e cmp ax, ax */
L02200:
    TR(0x02200); CYC(9); while (CX) { uint8_t a_ = RB(DS_, SI), b_ = RB(ES_, DI); SI += DF ? -1 : 1; DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(ZF)) break; } /* 015b:0c50 repe cmpsb byte ptr [si], byte ptr es:[di] */
L02202:
    TR(0x02202); CYC(12); DI = POP(); /* 015b:0c52 pop di */
L02203:
    TR(0x02203); CYC(12); SI = POP(); /* 015b:0c53 pop si */
L02204:
    TR(0x02204); CYC(12); if (!ZF) goto L0220c; /* 015b:0c54 jne 0x220c */
L02206:
    TR(0x02206); CYC(18); CX = RW(DS_, BX); /* 015b:0c56 mov cx, word ptr [bx] */
L02208:
    TR(0x02208); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:0c58 xchg bx, ax */
L02209:
    TR(0x02209); CYC(17); { uint16_t a_ = CX, b_ = RW(DS_, BX); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:0c59 cmp cx, word ptr [bx] */
L0220b:
    TR(0x0220b); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:0c5b xchg bx, ax */
L0220c:
    TR(0x0220c); CYC(4); PUSH(GETFLAGS()); /* 015b:0c5c pushf  */
L0220d:
    TR(0x0220d); CYC(23); PUSH(0x0c60); goto L0460f; /* 015b:0c5d call 0x460f */
L02210:
    TR(0x02210); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:0c60 xchg bx, ax */
L02211:
    TR(0x02211); CYC(23); PUSH(0x0c64); goto L0460f; /* 015b:0c61 call 0x460f */
L02214:
    TR(0x02214); CYC(4); SETFLAGS(POP()); /* 015b:0c64 popf  */
L02215:
    TR(0x02215); CYC(12); CX = POP(); /* 015b:0c65 pop cx */
L02216:
    TR(0x02216); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:0c66 retf  */

/* ---- f_015b_0c67 */
L02217:
    TR(0x02217); CYC(121); PUSH(AX); /* 015b:0c67 push ax */
    TR(0x02218); PUSH(BX); /* 015b:0c68 push bx */
    TR(0x02219); PUSH(CX); /* 015b:0c69 push cx */
    TR(0x0221a); PUSH(DX); /* 015b:0c6a push dx */
    TR(0x0221b); PUSH(SI); /* 015b:0c6b push si */
    TR(0x0221c); PUSH(DI); /* 015b:0c6c push di */
    TR(0x0221d); CL = BL; /* 015b:0c6d mov cl, bl */
    TR(0x0221f); PUSH(0x0c72); goto L022ac; /* 015b:0c6f call 0x22ac */
L02222:
    TR(0x02222); CYC(15); goto L01a5f; /* 015b:0c72 jmp 0x1a5f */

/* ---- f_015b_0c81 */
L02231:
    TR(0x02231); CYC(139); WW(DS_, 0x61a, SP); /* 015b:0c81 mov word ptr [0x61a], sp */
    TR(0x02235); PUSH(AX); /* 015b:0c85 push ax */
    TR(0x02236); PUSH(BX); /* 015b:0c86 push bx */
    TR(0x02237); PUSH(CX); /* 015b:0c87 push cx */
    TR(0x02238); PUSH(DX); /* 015b:0c88 push dx */
    TR(0x02239); PUSH(SI); /* 015b:0c89 push si */
    TR(0x0223a); PUSH(DI); /* 015b:0c8a push di */
    TR(0x0223b); CL = BL; /* 015b:0c8b mov cl, bl */
    TR(0x0223d); PUSH(0x0c90); goto L022ac; /* 015b:0c8d call 0x22ac */
L02240:
    TR(0x02240); CYC(31); AH = BL; /* 015b:0c90 mov ah, bl */
    TR(0x02242); PUSH(0x0c95); goto L01a44; /* 015b:0c92 call 0x1a44 */
L02245:
    TR(0x02245); CYC(46); DX = RW(DS_, (uint16_t)(BX + SI)); /* 015b:0c95 mov dx, word ptr [bx + si] */
    TR(0x02247); BX++; /* 015b:0c97 inc bx */
    TR(0x02248); BX++; /* 015b:0c98 inc bx */
    TR(0x02249); DL |= DL; /* 015b:0c99 or dl, dl */
    TR(0x0224b); if ((uint8_t)DL == 0) goto L022a3; /* 015b:0c9b je 0x22a3 */
L0224d:
    TR(0x0224d); CYC(24); /* 015b:0c9d cmp dl, 0x1a */
    TR(0x02250); if (DL >= 0x1a) goto L022a3; /* 015b:0ca0 jae 0x22a3 */
L02252:
    TR(0x02252); CYC(36); /* 015b:0ca2 cmp byte ptr [0x11], 0 */
    TR(0x02257); if (RB(DS_, 0x11) == 0x0) goto L0225e; /* 015b:0ca7 je 0x225e */
    TR(0x02259); CYC(24); /* 015b:0ca9 cmp dl, 0x19 */
    TR(0x0225c); if (DL >= 0x19) goto L022a3; /* 015b:0cac jae 0x22a3 */
L0225e:
    TR(0x0225e); CYC(20); DH |= DH; /* 015b:0cae or dh, dh */
    TR(0x02260); if ((uint8_t)DH == 0) goto L022a3; /* 015b:0cb0 je 0x22a3 */
L02262:
    TR(0x02262); CYC(28); /* 015b:0cb2 cmp dh, byte ptr [0x602] */
    TR(0x02266); if (DH > RB(DS_, 0x602)) goto L022a3; /* 015b:0cb6 ja 0x22a3 */
L02268:
    TR(0x02268); CYC(60); AL = RB(DS_, (uint16_t)(BX + SI)); /* 015b:0cb8 mov al, byte ptr [bx + si] */
    TR(0x0226a); BX++; /* 015b:0cba inc bx */
    TR(0x0226b); CX = RW(DS_, (uint16_t)(BX + SI)); /* 015b:0cbb mov cx, word ptr [bx + si] */
    TR(0x0226d); /* 015b:0cbd cmp cl, 0x20 */
    TR(0x02270); if (CL >= 0x20) goto L022a3; /* 015b:0cc0 jae 0x22a3 */
L02272:
    TR(0x02272); CYC(24); /* 015b:0cc2 cmp ah, 3 */
    TR(0x02275); if (AH < 0x3) goto L0227e; /* 015b:0cc5 jb 0x227e */
    TR(0x02277); CYC(24); /* 015b:0cc7 cmp ah, 4 */
    TR(0x0227a); if (AH >= 0x4) goto L0227e; /* 015b:0cca jae 0x227e */
    TR(0x0227c); CYC(8); CH = CL; /* 015b:0ccc mov ch, cl */
L0227e:
    TR(0x0227e); CYC(24); /* 015b:0cce cmp ch, 0x20 */
    TR(0x02281); if (CH >= 0x20) goto L022a3; /* 015b:0cd1 jae 0x22a3 */
L02283:
    TR(0x02283); CYC(71); PUSH(DX); /* 015b:0cd3 push dx */
    TR(0x02284); WB(DS_, 0x55, AL); /* 015b:0cd4 mov byte ptr [0x55], al */
    TR(0x02287); WW(DS_, 0x56, CX); /* 015b:0cd7 mov word ptr [0x56], cx */
    TR(0x0228b); { uint8_t a_ = AH, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:0cdb cmp ah, 2 */
    TR(0x0228e); if (CF) goto L0229c; /* 015b:0cde jb 0x229c */
    TR(0x02290); CYC(20); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 015b:0ce0 or al, al */
    TR(0x02292); if (!ZF) goto L02299; /* 015b:0ce2 jne 0x2299 */
    TR(0x02294); CYC(23); PUSH(0x0ce7); goto L019c8; /* 015b:0ce4 call 0x19c8 */
L02297:
    TR(0x02297); CYC(15); goto L0229c; /* 015b:0ce7 jmp 0x229c */
L02299:
    TR(0x02299); CYC(23); PUSH(0x0cec); goto L019c3; /* 015b:0ce9 call 0x19c3 */
L0229c:
    TR(0x0229c); CYC(35); DX = POP(); /* 015b:0cec pop dx */
    TR(0x0229d); PUSH(0x0cf0); goto L0192d; /* 015b:0ced call 0x192d */
L022a0:
    TR(0x022a0); CYC(15); goto L01a69; /* 015b:0cf0 jmp 0x1a69 */
L022a3:
    TR(0x022a3); CYC(39); WW(DS_, 0x68, 0x0); /* 015b:0cf3 mov word ptr [0x68], 0 */
    TR(0x022a9); goto L02635; /* 015b:0cf9 jmp 0x2635 */

/* ---- f_015b_0cfc */
L022ac:
    TR(0x022ac); CYC(20); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:0cfc or bh, bh */
    TR(0x022ae); if (!ZF) goto L022a3; /* 015b:0cfe jne 0x22a3 */
L022b0:
    TR(0x022b0); CYC(70); DI = 0x6a; /* 015b:0d00 mov di, 0x6a */
    TR(0x022b3); SI = 0x53; /* 015b:0d03 mov si, 0x53 */
    TR(0x022b6); BX = RW(DS_, 0x68); /* 015b:0d06 mov bx, word ptr [0x68] */
    TR(0x022ba); CH = 0x5; /* 015b:0d0a mov ch, 5 */
    TR(0x022bc); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:0d0c ret  */
L02505:
    TR(0x02505); CYC(292); WW(DS_, 0x60a, AX); /* 015b:0f55 mov word ptr [0x60a], ax */
    TR(0x02508); AX += 0x81; /* 015b:0f58 add ax, 0x81 */
    TR(0x0250b); WW(DS_, 0x606, AX); /* 015b:0f5b mov word ptr [0x606], ax */
    TR(0x0250e); WW(DS_, 0x608, CX); /* 015b:0f5e mov word ptr [0x608], cx */
    TR(0x02512); WW(DS_, 0x60c, BP); /* 015b:0f62 mov word ptr [0x60c], bp */
    TR(0x02516); AX = POP(); /* 015b:0f66 pop ax */
    TR(0x02517); BX = POP(); /* 015b:0f67 pop bx */
    TR(0x02518); WW(DS_, 0x604, SP); /* 015b:0f68 mov word ptr [0x604], sp */
    TR(0x0251c); PUSH(BX); /* 015b:0f6c push bx */
    TR(0x0251d); PUSH(AX); /* 015b:0f6d push ax */
    TR(0x0251e); WW(DS_, 0x61e, BX); /* 015b:0f6e mov word ptr [0x61e], bx */
    TR(0x02522); AX -= 0x1f; /* 015b:0f72 sub ax, 0x1f */
    TR(0x02525); WW(DS_, 0x61c, AX); /* 015b:0f75 mov word ptr [0x61c], ax */
    TR(0x02528); WW(DS_, 0x618, 0x1152); /* 015b:0f78 mov word ptr [0x618], 0x1152 */
    TR(0x0252e); AX = 0; /* 015b:0f7e xor ax, ax */
    TR(0x02530); WW(DS_, 0x616, AX); /* 015b:0f80 mov word ptr [0x616], ax */
    TR(0x02533); WW(DS_, 0x614, AX); /* 015b:0f83 mov word ptr [0x614], ax */
    TR(0x02536); PUSH(CS_); PUSH(0x0f8b); CS_ = SEG(0x15b); goto L025bb; /* 015b:0f86 lcall 0x15b, 0x100b */
L0253b:
    TR(0x0253b); CYC(23); PUSH(0x0f8e); goto L0162a; /* 015b:0f8b call 0x162a */
L0253e:
    TR(0x0253e); CYC(23); PUSH(0x0f91); goto L04891; /* 015b:0f8e call 0x4891 */
L02541:
    TR(0x02541); CYC(52); WW(DS_, 0x90, DS_); /* 015b:0f91 mov word ptr [0x90], ds */
    TR(0x02545); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:0f95 retf  */

/* ---- f_015b_100b */
L025bb:
    TR(0x025bb); CYC(23); PUSH(0x100e); goto L0260d; /* 015b:100b call 0x260d */
    bb_fault(0x025be, 3);
L025bf:
    TR(0x025bf); CYC(45); WW(DS_, 0x60e, AX); /* 015b:100f mov word ptr [0x60e], ax */
    TR(0x025c2); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:1012 xchg di, ax */
    TR(0x025c3); PUSH(0x1016); goto L0260d; /* 015b:1013 call 0x260d */
    bb_fault(0x025c6, 3);
L025c7:
    TR(0x025c7); CYC(51); CX = AX; /* 015b:1017 mov cx, ax */
    TR(0x025c9); AX += DI; /* 015b:1019 add ax, di */
    TR(0x025cb); WW(DS_, 0x610, AX); /* 015b:101b mov word ptr [0x610], ax */
    TR(0x025ce); AX = 0; /* 015b:101e xor ax, ax */
    TR(0x025d0); while (CX) { STOSB(); CX--; } /* 015b:1020 rep stosb byte ptr es:[di], al */
L025d2:
    TR(0x025d2); CYC(41); WW(DS_, 0x614, AX); /* 015b:1022 mov word ptr [0x614], ax */
    TR(0x025d5); PUSH(0x1028); goto L025e1; /* 015b:1025 call 0x25e1 */
L025d8:
    TR(0x025d8); CYC(23); PUSH(0x102b); goto L046b8; /* 015b:1028 call 0x46b8 */
L025db:
    TR(0x025db); CYC(15); goto L02541; /* 015b:102b jmp 0x2541 */

/* ---- f_015b_1031 */
L025e1:
    TR(0x025e1); CYC(23); PUSH(0x1034); goto L0260d; /* 015b:1031 call 0x260d */
    bb_fault(0x025e4, 3);
L025e5:
    TR(0x025e5); CYC(53); AX -= 0x8; /* 015b:1035 sub ax, 8 */
    TR(0x025e8); WW(DS_, 0x612, AX); /* 015b:1038 mov word ptr [0x612], ax */
    TR(0x025eb); PUSH(0x103e); goto L0260d; /* 015b:103b call 0x260d */
    bb_fault(0x025ee, 3);
L025ef:
    TR(0x025ef); CYC(27); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:103f xchg di, ax */
    TR(0x025f0); PUSH(0x1043); goto L0260d; /* 015b:1040 call 0x260d */
    bb_fault(0x025f3, 3);
L025f4:
    TR(0x025f4); CYC(20); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1044 xchg cx, ax */
    TR(0x025f5); CX -= DI; /* 015b:1045 sub cx, di */
    TR(0x025f7); AX = 0; CF = 0; /* 015b:1047 xor ax, ax */
L025f9:
    TR(0x025f9); CYC(9); while (CX) { STOSB(); CX--; } /* 015b:1049 rep stosb byte ptr es:[di], al */
L025fb:
    TR(0x025fb); CYC(24); DI = 0x622; /* 015b:104b mov di, 0x622 */
    TR(0x025fe); CX = 0x13; /* 015b:104e mov cx, 0x13 */
L02601:
    TR(0x02601); CYC(9); while (CX) { STOSB(); CX--; } /* 015b:1051 rep stosb byte ptr es:[di], al */
L02603:
    TR(0x02603); CYC(28); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1053 dec ax */
    TR(0x02604); CX = 0xa; /* 015b:1054 mov cx, 0xa */
    TR(0x02607); DI = 0x92; /* 015b:1057 mov di, 0x92 */
L0260a:
    TR(0x0260a); CYC(9); while (CX) { STOSW(); CX--; } /* 015b:105a rep stosw word ptr es:[di], ax */
L0260c:
    TR(0x0260c); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:105c ret  */

/* ---- f_015b_105d */
L0260d:
    TR(0x0260d); CYC(130); SI = POP(); /* 015b:105d pop si */
    TR(0x0260e); LODSB(CS_); /* 015b:105e lodsb al, byte ptr cs:[si] */
    TR(0x02610); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:1060 cwde  */
    TR(0x02611); PUSH(SI); /* 015b:1061 push si */
    TR(0x02612); PUSH(DS_); /* 015b:1062 push ds */
    TR(0x02613); { uint16_t o_ = RW(DS_, 0x61c), s_ = RW(DS_, (uint16_t)(0x61c + 2)); SI = o_; DS_ = s_; } /* 015b:1063 lds si, ptr [0x61c] */
    TR(0x02617); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1067 add si, ax */
    TR(0x02619); LODSW(DS_); /* 015b:1069 lodsw ax, word ptr [si] */
    TR(0x0261a); DS_ = POP(); /* 015b:106a pop ds */
    TR(0x0261b); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:106b ret  */
L0262c:
    TR(0x0262c); CYC(32); BL = 0x2; /* 015b:107c mov bl, 2 */
    TR(0x0262e); AX = 0x3b3; /* 015b:107e mov ax, 0x3b3 */
    TR(0x02631); AX = 0x4b3; /* 015b:1081 mov ax, 0x4b3 */
    goto L02634;
L02632:
    TR(0x02632); CYC(8); BL = 0x4; /* 015b:1082 mov bl, 4 */
L02634:
    TR(0x02634); CYC(12); AX = 0x5b3; /* 015b:1084 mov ax, 0x5b3 */
    goto L02637;
L02635:
    TR(0x02635); CYC(8); BL = 0x5; /* 015b:1085 mov bl, 5 */
L02637:
    TR(0x02637); CYC(12); AX = 0x6b3; /* 015b:1087 mov ax, 0x6b3 */
    goto L0263a;
L02638:
    TR(0x02638); CYC(8); BL = 0x6; /* 015b:1088 mov bl, 6 */
L0263a:
    TR(0x0263a); CYC(12); AX = 0x7b3; /* 015b:108a mov ax, 0x7b3 */
    goto L0263d;
L0263b:
    TR(0x0263b); CYC(8); BL = 0x7; /* 015b:108b mov bl, 7 */
L0263d:
    TR(0x0263d); CYC(24); AX = 0x9b3; /* 015b:108d mov ax, 0x9b3 */
    TR(0x02640); AX = 0xbb3; /* 015b:1090 mov ax, 0xbb3 */
    goto L02643;
L02641:
    TR(0x02641); CYC(8); BL = 0xb; /* 015b:1091 mov bl, 0xb */
L02643:
    TR(0x02643); CYC(12); AX = 0xdb3; /* 015b:1093 mov ax, 0xdb3 */
    goto L02646;
L02644:
    TR(0x02644); CYC(8); BL = 0xd; /* 015b:1094 mov bl, 0xd */
L02646:
    TR(0x02646); CYC(12); AX = 0xeb3; /* 015b:1096 mov ax, 0xeb3 */
    goto L02649;
L02647:
    TR(0x02647); CYC(8); BL = 0xe; /* 015b:1097 mov bl, 0xe */
L02649:
    TR(0x02649); CYC(12); AX = 0x10b3; /* 015b:1099 mov ax, 0x10b3 */
    goto L0264c;
L0264a:
    TR(0x0264a); CYC(8); BL = 0x10; /* 015b:109a mov bl, 0x10 */
L0264c:
    TR(0x0264c); CYC(84); AX = 0x14b3; /* 015b:109c mov ax, 0x14b3 */
    TR(0x0264f); AX = 0x18b3; /* 015b:109f mov ax, 0x18b3 */
    TR(0x02652); AX = 0x19b3; /* 015b:10a2 mov ax, 0x19b3 */
    TR(0x02655); AX = 0x1bb3; /* 015b:10a5 mov ax, 0x1bb3 */
    TR(0x02658); AX = 0x32b3; /* 015b:10a8 mov ax, 0x32b3 */
    TR(0x0265b); AX = 0x33b3; /* 015b:10ab mov ax, 0x33b3 */
    TR(0x0265e); AX = 0x34b3; /* 015b:10ae mov ax, 0x34b3 */
    goto L02661;
L0265f:
    TR(0x0265f); CYC(8); BL = 0x34; /* 015b:10af mov bl, 0x34 */
L02661:
    TR(0x02661); CYC(48); AX = 0x35b3; /* 015b:10b1 mov ax, 0x35b3 */
    TR(0x02664); AX = 0x36b3; /* 015b:10b4 mov ax, 0x36b3 */
    TR(0x02667); AX = 0x37b3; /* 015b:10b7 mov ax, 0x37b3 */
    TR(0x0266a); AX = 0x39b3; /* 015b:10ba mov ax, 0x39b3 */
    goto L0266d;
L0266b:
    TR(0x0266b); CYC(8); BL = 0x39; /* 015b:10bb mov bl, 0x39 */
L0266d:
    TR(0x0266d); CYC(132); AX = 0x3ab3; /* 015b:10bd mov ax, 0x3ab3 */
    TR(0x02670); AX = 0x3db3; /* 015b:10c0 mov ax, 0x3db3 */
    TR(0x02673); AX = 0x3eb3; /* 015b:10c3 mov ax, 0x3eb3 */
    TR(0x02676); AX = 0x3fb3; /* 015b:10c6 mov ax, 0x3fb3 */
    TR(0x02679); AX = 0x40b3; /* 015b:10c9 mov ax, 0x40b3 */
    TR(0x0267c); AX = 0x43b3; /* 015b:10cc mov ax, 0x43b3 */
    TR(0x0267f); AX = 0x45b3; /* 015b:10cf mov ax, 0x45b3 */
    TR(0x02682); AX = 0x46b3; /* 015b:10d2 mov ax, 0x46b3 */
    TR(0x02685); AX = 0x47b3; /* 015b:10d5 mov ax, 0x47b3 */
    TR(0x02688); AX = 0x48b3; /* 015b:10d8 mov ax, 0x48b3 */
    TR(0x0268b); AX = 0x44b3; /* 015b:10db mov ax, 0x44b3 */
    goto L0268e;
L0268c:
    TR(0x0268c); CYC(8); BL = 0x44; /* 015b:10dc mov bl, 0x44 */
L0268e:
    TR(0x0268e); CYC(66); SP = RW(DS_, 0x61a); /* 015b:10de mov sp, word ptr [0x61a] */
    TR(0x02692); AX = 0x2b3; /* 015b:10e2 mov ax, 0x2b3 */
    TR(0x02695); AX = 0x3b3; /* 015b:10e5 mov ax, 0x3b3 */
    TR(0x02698); AX = 0x4b3; /* 015b:10e8 mov ax, 0x4b3 */
    TR(0x0269b); AX = 0x5b3; /* 015b:10eb mov ax, 0x5b3 */
    goto L0269e;
L0269c:
    TR(0x0269c); CYC(8); BL = 0x5; /* 015b:10ec mov bl, 5 */
L0269e:
    TR(0x0269e); CYC(397); AX = 0x6b3; /* 015b:10ee mov ax, 0x6b3 */
    TR(0x026a1); AX = 0x7b3; /* 015b:10f1 mov ax, 0x7b3 */
    TR(0x026a4); AX = 0x9b3; /* 015b:10f4 mov ax, 0x9b3 */
    TR(0x026a7); AX = 0xbb3; /* 015b:10f7 mov ax, 0xbb3 */
    TR(0x026aa); AX = 0xdb3; /* 015b:10fa mov ax, 0xdb3 */
    TR(0x026ad); AX = 0xeb3; /* 015b:10fd mov ax, 0xeb3 */
    TR(0x026b0); AX = 0x10b3; /* 015b:1100 mov ax, 0x10b3 */
    TR(0x026b3); AX = 0x14b3; /* 015b:1103 mov ax, 0x14b3 */
    TR(0x026b6); AX = 0x18b3; /* 015b:1106 mov ax, 0x18b3 */
    TR(0x026b9); AX = 0x19b3; /* 015b:1109 mov ax, 0x19b3 */
    TR(0x026bc); AX = 0x1bb3; /* 015b:110c mov ax, 0x1bb3 */
    TR(0x026bf); AX = 0x32b3; /* 015b:110f mov ax, 0x32b3 */
    TR(0x026c2); AX = 0x33b3; /* 015b:1112 mov ax, 0x33b3 */
    TR(0x026c5); AX = 0x34b3; /* 015b:1115 mov ax, 0x34b3 */
    TR(0x026c8); AX = 0x35b3; /* 015b:1118 mov ax, 0x35b3 */
    TR(0x026cb); AX = 0x36b3; /* 015b:111b mov ax, 0x36b3 */
    TR(0x026ce); AX = 0x37b3; /* 015b:111e mov ax, 0x37b3 */
    TR(0x026d1); AX = 0x39b3; /* 015b:1121 mov ax, 0x39b3 */
    TR(0x026d4); AX = 0x3ab3; /* 015b:1124 mov ax, 0x3ab3 */
    TR(0x026d7); AX = 0x3db3; /* 015b:1127 mov ax, 0x3db3 */
    TR(0x026da); AX = 0x3eb3; /* 015b:112a mov ax, 0x3eb3 */
    TR(0x026dd); AX = 0x3fb3; /* 015b:112d mov ax, 0x3fb3 */
    TR(0x026e0); AX = 0x40b3; /* 015b:1130 mov ax, 0x40b3 */
    TR(0x026e3); AX = 0x43b3; /* 015b:1133 mov ax, 0x43b3 */
    TR(0x026e6); AX = 0x45b3; /* 015b:1136 mov ax, 0x45b3 */
    TR(0x026e9); AX = 0x46b3; /* 015b:1139 mov ax, 0x46b3 */
    TR(0x026ec); AX = 0x47b3; /* 015b:113c mov ax, 0x47b3 */
    TR(0x026ef); AX = 0x48b3; /* 015b:113f mov ax, 0x48b3 */
    TR(0x026f2); AX = 0x44b3; /* 015b:1142 mov ax, 0x44b3 */
    TR(0x026f5); BP = RW(DS_, 0x604); /* 015b:1145 mov bp, word ptr [0x604] */
    TR(0x026f9); BP--; /* 015b:1149 dec bp */
    TR(0x026fa); BP--; /* 015b:114a dec bp */
    TR(0x026fb); PUSH(0x114e); goto L045f7; /* 015b:114b call 0x45f7 */
L026fe:
    TR(0x026fe); CYC(16); jkey = 0x015b0 + RW(DS_, 0x618); goto dispatch; /* 015b:114e jmp word ptr [0x618] */
L02746:
    TR(0x02746); CYC(23); PUSH(0x1199); goto L027c1; /* 015b:1196 call 0x27c1 */
L02749:
    TR(0x02749); CYC(15); goto L02755; /* 015b:1199 jmp 0x2755 */
L02755:
    TR(0x02755); CYC(23); PUSH(0x11a8); goto L02773; /* 015b:11a5 call 0x2773 */
L02758:
    TR(0x02758); CYC(19); CF = 1; /* 015b:11a8 stc  */
    TR(0x02759); goto L02765; /* 015b:11a9 jmp 0x2765 */

/* ---- f_015b_11ab */
L0275b:
    TR(0x0275b); CYC(44); BL = 0x13; /* 015b:11ab mov bl, 0x13 */
    TR(0x0275d); { uint8_t a_ = RB(DS_, 0x633), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:11ad cmp byte ptr [0x633], 0 */
    TR(0x02762); if (!ZF) goto L02746; /* 015b:11b2 jne 0x2746 */

/* ---- f_015b_11b4 */
L02764:
    TR(0x02764); CYC(4); CF = 0; /* 015b:11b4 clc  */
L02765:
    TR(0x02765); CYC(27); PUSH(GETFLAGS()); /* 015b:11b5 pushf  */
    TR(0x02766); PUSH(0x11b9); goto L04d9b; /* 015b:11b6 call 0x4d9b */
L02769:
    TR(0x02769); CYC(23); PUSH(0x11bc); goto L04947; /* 015b:11b9 call 0x4947 */
L0276c:
    TR(0x0276c); CYC(23); PUSH(0x11bf); goto L048a3; /* 015b:11bc call 0x48a3 */
L0276f:
    TR(0x0276f); CYC(19); SETFLAGS(POP()); /* 015b:11bf popf  */
    TR(0x02770); goto L01730; /* 015b:11c0 jmp 0x1730 */

/* ---- f_015b_11c3 */
L02773:
    TR(0x02773); CYC(23); PUSH(0x11c6); goto L0260d; /* 015b:11c3 call 0x260d */
    bb_fault(0x02776, 3);
L02777:
    TR(0x02777); CYC(20); AX |= AX; /* 015b:11c7 or ax, ax */
    TR(0x02779); if ((uint16_t)AX == 0) goto L02794; /* 015b:11c9 je 0x2794 */
    TR(0x0277b); CYC(23); PUSH(0x11ce); goto L04de6; /* 015b:11cb call 0x4de6 */
    bb_fault(0x0277e, 3);
L02787:
    TR(0x02787); CYC(74); BP = POP(); /* 015b:11d7 pop bp */
    TR(0x02788); AX = POP(); /* 015b:11d8 pop ax */
    TR(0x02789); DX = POP(); /* 015b:11d9 pop dx */
    TR(0x0278a); PUSH(BP); /* 015b:11da push bp */
    TR(0x0278b); PUSH(0x11de); goto L027e7; /* 015b:11db call 0x27e7 */
L0278e:
    TR(0x0278e); CYC(23); PUSH(0x11e1); goto L04c1e; /* 015b:11de call 0x4c1e */
L02791:
    TR(0x02791); CYC(15); goto L04d9b; /* 015b:11e1 jmp 0x4d9b */
L02794:
    TR(0x02794); CYC(23); PUSH(0x11e7); goto L04de6; /* 015b:11e4 call 0x4de6 */
    bb_fault(0x02797, 3);
L027a3:
    TR(0x027a3); CYC(74); BP = POP(); /* 015b:11f3 pop bp */
    TR(0x027a4); DI = POP(); /* 015b:11f4 pop di */
    TR(0x027a5); DX = POP(); /* 015b:11f5 pop dx */
    TR(0x027a6); PUSH(BP); /* 015b:11f6 push bp */
    TR(0x027a7); PUSH(0x11fa); goto L027b7; /* 015b:11f7 call 0x27b7 */
L027aa:
    TR(0x027aa); CYC(31); AL = 0x3a; /* 015b:11fa mov al, 0x3a */
    TR(0x027ac); PUSH(0x11ff); goto L04daf; /* 015b:11fc call 0x4daf */
L027af:
    TR(0x027af); CYC(31); DX = DI; /* 015b:11ff mov dx, di */
    TR(0x027b1); PUSH(0x1204); goto L027b7; /* 015b:1201 call 0x27b7 */
L027b4:
    TR(0x027b4); CYC(15); goto L04d9b; /* 015b:1204 jmp 0x4d9b */

/* ---- f_015b_1207 */
L027b7:
    TR(0x027b7); CYC(31); AL = DH; /* 015b:1207 mov al, dh */
    TR(0x027b9); PUSH(0x120c); goto L04dc1; /* 015b:1209 call 0x4dc1 */
L027bc:
    TR(0x027bc); CYC(23); AL = DL; /* 015b:120c mov al, dl */
    TR(0x027be); goto L04dc1; /* 015b:120e jmp 0x4dc1 */

/* ---- f_015b_1211 */
L027c1:
    TR(0x027c1); CYC(23); PUSH(0x1214); goto L04d9b; /* 015b:1211 call 0x4d9b */
L027c4:
    TR(0x027c4); CYC(70); PUSH(ES_); /* 015b:1214 push es */
    TR(0x027c5); PUSH(CS_); /* 015b:1215 push cs */
    TR(0x027c6); ES_ = POP(); /* 015b:1216 pop es */
    TR(0x027c7); DI = 0xd0d; /* 015b:1217 mov di, 0xd0d */
    TR(0x027ca); AL = BL; /* 015b:121a mov al, bl */
    TR(0x027cc); AH = 0x80; /* 015b:121c mov ah, 0x80 */
L027ce:
    TR(0x027ce); CYC(36); { uint8_t a_ = RB(ES_, DI), b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:121e cmp byte ptr es:[di], 0xff */
    TR(0x027d2); if (ZF) goto L027e0; /* 015b:1222 je 0x27e0 */
    TR(0x027d4); CYC(16); { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1224 scasb al, byte ptr es:[di] */
    TR(0x027d5); if (ZF) goto L027e1; /* 015b:1225 je 0x27e1 */
    TR(0x027d7); CYC(8); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:1227 xchg ah, al */
L027d9:
    TR(0x027d9); CYC(16); { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1229 scasb al, byte ptr es:[di] */
    TR(0x027da); if (!CF) goto L027d9; /* 015b:122a jae 0x27d9 */
    TR(0x027dc); CYC(23); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:122c xchg ah, al */
    TR(0x027de); goto L027ce; /* 015b:122e jmp 0x27ce */
L027e0:
    TR(0x027e0); CYC(4); DI++; /* 015b:1230 inc di */
L027e1:
    TR(0x027e1); CYC(35); ES_ = POP(); /* 015b:1231 pop es */
    TR(0x027e2); SI = DI; /* 015b:1232 mov si, di */
    TR(0x027e4); goto L04dd8; /* 015b:1234 jmp 0x4dd8 */

/* ---- f_015b_1237 */
L027e7:
    TR(0x027e7); CYC(27); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1237 xchg cx, ax */
    TR(0x027e8); PUSH(0x123b); goto L0260d; /* 015b:1238 call 0x260d */
    bb_fault(0x027eb, 3);
L027ec:
    TR(0x027ec); CYC(30); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 015b:123c xchg si, ax */
    TR(0x027ed); DS_ = RW(DS_, 0x61e); /* 015b:123d mov ds, word ptr [0x61e] */
    TR(0x027f1); BX = 0; /* 015b:1241 xor bx, bx */
L027f3:
    TR(0x027f3); CYC(36); LODSW(DS_); /* 015b:1243 lodsw ax, word ptr [si] */
    TR(0x027f4); AX |= AX; /* 015b:1244 or ax, ax */
    TR(0x027f6); if ((uint16_t)AX == 0) goto L02809; /* 015b:1246 je 0x2809 */
    TR(0x027f8); CYC(20); /* 015b:1248 cmp ax, cx */
    TR(0x027fa); if (AX >= CX) goto L02805; /* 015b:124a jae 0x2805 */
    TR(0x027fc); CYC(20); /* 015b:124c cmp ax, bx */
    TR(0x027fe); if (AX < BX) goto L02805; /* 015b:124e jb 0x2805 */
    TR(0x02800); CYC(39); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:1250 xchg bx, ax */
    TR(0x02801); LODSW(DS_); /* 015b:1251 lodsw ax, word ptr [si] */
    TR(0x02802); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:1252 xchg dx, ax */
    TR(0x02803); goto L027f3; /* 015b:1253 jmp 0x27f3 */
L02805:
    TR(0x02805); CYC(23); SI++; /* 015b:1255 inc si */
    TR(0x02806); SI++; /* 015b:1256 inc si */
    TR(0x02807); goto L027f3; /* 015b:1257 jmp 0x27f3 */
L02809:
    TR(0x02809); CYC(47); PUSH(ES_); /* 015b:1259 push es */
    TR(0x0280a); DS_ = POP(); /* 015b:125a pop ds */
    TR(0x0280b); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:125b or bx, bx */
    TR(0x0280d); if (ZF) goto L02811; /* 015b:125d je 0x2811 */
    TR(0x0280f); CYC(24); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:125f xchg dx, ax */
    TR(0x02810); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1260 ret  */
L02811:
    TR(0x02811); CYC(23); PUSH(0x1264); goto L04de6; /* 015b:1261 call 0x4de6 */
    bb_fault(0x02814, 3);
L02833:
    TR(0x02833); CYC(23); PUSH(0x1286); goto L04d9b; /* 015b:1283 call 0x4d9b */
L02836:
    TR(0x02836); CYC(15); goto L0172b; /* 015b:1286 jmp 0x172b */

/* ---- f_015b_129f */
L0284f:
    TR(0x0284f); CYC(12); SI = 0xaa; /* 015b:129f mov si, 0xaa */
L02852:
    TR(0x02852); CYC(15); goto L0285a; /* 015b:12a2 jmp 0x285a */
L0285a:
    TR(0x0285a); CYC(23); PUSH(0x12ad); goto L04e82; /* 015b:12aa call 0x4e82 */
L0285d:
    TR(0x0285d); CYC(70); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:12ad mov ax, word ptr [di + 2] */
    TR(0x02860); BX = RW(DS_, (uint16_t)(DI + 0x1)); /* 015b:12b0 mov bx, word ptr [di + 1] */
    TR(0x02863); DH = RB(DS_, DI); /* 015b:12b3 mov dh, byte ptr [di] */
    TR(0x02865); DL = 0x0; /* 015b:12b5 mov dl, 0 */
    TR(0x02867); BH |= 0x80; /* 015b:12b7 or bh, 0x80 */
L0286a:
    TR(0x0286a); CYC(106); CX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:12ba mov cx, word ptr [si + 2] */
    TR(0x0286d); DI = RW(DS_, (uint16_t)(SI + 0xffff)); /* 015b:12bd mov di, word ptr [si - 1] */
    TR(0x02870); SI = RW(DS_, (uint16_t)(SI + 0x1)); /* 015b:12c0 mov si, word ptr [si + 1] */
    TR(0x02873); DI &= 0xff00; /* 015b:12c3 and di, 0xff00 */
    TR(0x02877); SI |= 0x8000; /* 015b:12c7 or si, 0x8000 */
    TR(0x0287b); CH |= CH; /* 015b:12cb or ch, ch */
    TR(0x0287d); if ((uint8_t)CH == 0) goto L028e2; /* 015b:12cd je 0x28e2 */
L0287f:
    TR(0x0287f); CYC(8); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:12cf or ah, ah */
L02881:
    TR(0x02881); CYC(12); if (ZF) goto L028dc; /* 015b:12d1 je 0x28dc */
L02883:
    TR(0x02883); CYC(20); /* 015b:12d3 cmp ch, ah */
    TR(0x02885); if (CH >= AH) goto L0288c; /* 015b:12d5 jae 0x288c */
L02887:
    TR(0x02887); CYC(20); { uint16_t t_ = BX; BX = SI; SI = t_; } /* 015b:12d7 xchg bx, si */
    TR(0x02889); { uint16_t t_ = DX; DX = DI; DI = t_; } /* 015b:12d9 xchg dx, di */
    TR(0x0288b); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:12db xchg cx, ax */
L0288c:
    TR(0x0288c); CYC(40); AH -= CH; /* 015b:12dc sub ah, ch */
    TR(0x0288e); AH = (uint8_t)(0u - AH); /* 015b:12de neg ah */
    TR(0x02890); /* 015b:12e0 cmp ah, 0x18 */
    TR(0x02893); if (AH > 0x18) goto L028dc; /* 015b:12e3 ja 0x28dc */
L02895:
    TR(0x02895); CYC(50); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     AL = r_;     CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;   } } /* 015b:12e5 shl al, 1 */
    TR(0x02897); { uint8_t a_ = CL; unsigned c_ = CF; CF = a_ & 1; CL = (uint8_t)((a_ >> 1) | (c_ << 7)); } /* 015b:12e7 rcr cl, 1 */
    TR(0x02899); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:12e9 xchg cx, ax */
    TR(0x0289a); CL = CH; /* 015b:12ea mov cl, ch */
    TR(0x0289c); CH = 0x0; /* 015b:12ec mov ch, 0 */
    TR(0x0289e); if (CX == 0) goto L028f3; /* 015b:12ee jcxz 0x28f3 */
L028a0:
    TR(0x028a0); CYC(24); /* 015b:12f0 cmp cl, 0xe */
    TR(0x028a3); if ((int8_t)CL < (int8_t)0xe) goto L028b7; /* 015b:12f3 jl 0x28b7 */
    TR(0x028a5); CYC(20); DX |= DX; /* 015b:12f5 or dx, dx */
    TR(0x028a7); if ((uint16_t)DX == 0) goto L028ac; /* 015b:12f7 je 0x28ac */
    TR(0x028a9); CYC(12); BL |= 0x1; /* 015b:12f9 or bl, 1 */
L028ac:
    TR(0x028ac); CYC(40); DX = BX; /* 015b:12fc mov dx, bx */
    TR(0x028ae); BX = 0; /* 015b:12fe xor bx, bx */
    TR(0x028b0); { uint8_t a_ = CL, b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:1300 sub cl, 0x10 */
    TR(0x028b3); if (CF) goto L028d2; /* 015b:1303 jb 0x28d2 */
    TR(0x028b5); CYC(12); if (ZF) goto L028f3; /* 015b:1305 je 0x28f3 */
L028b7:
    TR(0x028b7); CYC(24); /* 015b:1307 cmp cl, 5 */
    TR(0x028ba); if ((int8_t)CL <= (int8_t)0x5) goto L028e5; /* 015b:130a jle 0x28e5 */
    TR(0x028bc); CYC(20); DL |= DL; /* 015b:130c or dl, dl */
    TR(0x028be); if ((uint8_t)DL == 0) goto L028c3; /* 015b:130e je 0x28c3 */
    TR(0x028c0); CYC(12); DH |= 0x1; /* 015b:1310 or dh, 1 */
L028c3:
    TR(0x028c3); CYC(56); DL = DH; /* 015b:1313 mov dl, dh */
    TR(0x028c5); DH = BL; /* 015b:1315 mov dh, bl */
    TR(0x028c7); BL = BH; /* 015b:1317 mov bl, bh */
    TR(0x028c9); BH = CH; /* 015b:1319 mov bh, ch */
    TR(0x028cb); { uint8_t a_ = CL, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:131b sub cl, 8 */
    TR(0x028ce); if (!CF && !ZF) goto L028e5; /* 015b:131e ja 0x28e5 */
    TR(0x028d0); CYC(12); if (ZF) goto L028f3; /* 015b:1320 je 0x28f3 */
L028d2:
    TR(0x028d2); CYC(36); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:1322 shl dx, 1 */
    TR(0x028d4); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:1324 rcl bx, 1 */
    TR(0x028d6); CL++; /* 015b:1326 inc cl */
    TR(0x028d8); if ((uint8_t)CL != 0) goto L028d2; /* 015b:1328 jne 0x28d2 */
    TR(0x028da); CYC(15); goto L028f3; /* 015b:132a jmp 0x28f3 */
L028dc:
    TR(0x028dc); CYC(24); BX = SI; /* 015b:132c mov bx, si */
    TR(0x028de); DX = DI; /* 015b:132e mov dx, di */
    TR(0x028e0); AX = CX; /* 015b:1330 mov ax, cx */
L028e2:
    TR(0x028e2); CYC(15); goto L0296a; /* 015b:1332 jmp 0x296a */
L028e5:
    TR(0x028e5); CYC(24); /* 015b:1335 test dl, 0x3f */
    TR(0x028e8); if ((uint8_t)(DL & 0x3f) == 0) goto L028ed; /* 015b:1338 je 0x28ed */
    TR(0x028ea); CYC(12); DL |= 0x20; /* 015b:133a or dl, 0x20 */
L028ed:
    TR(0x028ed); CYC(33); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:133d shr bx, 1 */
    TR(0x028ef); { uint16_t a_ = DX; unsigned c_ = CF; CF = a_ & 1; DX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:133f rcr dx, 1 */
    TR(0x028f1); if (--CX) goto L028ed; /* 015b:1341 loop 0x28ed */
L028f3:
    TR(0x028f3); CYC(24); /* 015b:1343 test dl, 0x3f */
    TR(0x028f6); if ((uint8_t)(DL & 0x3f) == 0) goto L028fb; /* 015b:1346 je 0x28fb */
    TR(0x028f8); CYC(12); DL |= 0x20; /* 015b:1348 or dl, 0x20 */
L028fb:
    TR(0x028fb); CYC(20); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     AL = r_;     OF = ((r_ >> 7) & 1) ^ CF;   } } /* 015b:134b shl al, 1 */
    TR(0x028fd); if (OF) goto L02910; /* 015b:134d jo 0x2910 */
L028ff:
    TR(0x028ff); CYC(28); { uint16_t a_ = DX, b_ = DI; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:134f add dx, di */
    TR(0x02901); { uint16_t a_ = BX, b_ = SI; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:1351 adc bx, si */
    TR(0x02903); if (!CF) goto L02952; /* 015b:1353 jae 0x2952 */
L02905:
    TR(0x02905); CYC(36); { uint16_t a_ = BX; unsigned c_ = CF; CF = a_ & 1; BX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:1355 rcr bx, 1 */
    TR(0x02907); { uint16_t a_ = DX; unsigned c_ = CF; CF = a_ & 1; DX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:1357 rcr dx, 1 */
    TR(0x02909); AH++; /* 015b:1359 inc ah */
    TR(0x0290b); if ((uint8_t)AH != 0) goto L02952; /* 015b:135b jne 0x2952 */
    TR(0x0290d); CYC(15); goto L02638; /* 015b:135d jmp 0x2638 */
L02910:
    TR(0x02910); CYC(44); { uint16_t a_ = DI, b_ = DX; unsigned r_ = (unsigned)a_ - b_;   DI = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:1360 sub di, dx */
    TR(0x02912); { uint16_t a_ = SI, b_ = BX; unsigned r_ = (unsigned)a_ - b_ - CF;   SI = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:1362 sbb si, bx */
    TR(0x02914); DX = DI; /* 015b:1364 mov dx, di */
    TR(0x02916); BX = SI; /* 015b:1366 mov bx, si */
    TR(0x02918); if (!CF) goto L02924; /* 015b:1368 jae 0x2924 */
    TR(0x0291a); CYC(40); BX = (uint16_t)~BX; /* 015b:136a not bx */
    TR(0x0291c); { uint16_t a_ = DX, b_ = 1; unsigned r_ = 0u - a_;   DX = (uint16_t)r_;   CF = (a_ != 0); } /* 015b:136c neg dx */
    TR(0x0291e); CF = !CF; /* 015b:136e cmc  */
    TR(0x0291f); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:136f adc bx, 0 */
    TR(0x02922); AL = (uint8_t)~AL; /* 015b:1372 not al */

/* ---- f_015b_1374 */
L02924:
    TR(0x02924); CYC(20); BX |= BX; /* 015b:1374 or bx, bx */
    TR(0x02926); if ((uint16_t)BX != 0) goto L02933; /* 015b:1376 jne 0x2933 */
L02928:
    TR(0x02928); CYC(24); { uint8_t a_ = AH, b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1378 sub ah, 0x10 */
    TR(0x0292b); if (CF || ZF) goto L02981; /* 015b:137b jbe 0x2981 */
L0292d:
    TR(0x0292d); CYC(28); { uint16_t t_ = DX; DX = BX; BX = t_; } /* 015b:137d xchg dx, bx */
    TR(0x0292f); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:137f or bx, bx */
    TR(0x02931); if (ZF) goto L02981; /* 015b:1381 je 0x2981 */
L02933:
    TR(0x02933); CYC(20); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0; } /* 015b:1383 or bh, bh */
    TR(0x02935); if (!ZF) goto L02946; /* 015b:1385 jne 0x2946 */
L02937:
    TR(0x02937); CYC(24); { uint8_t a_ = AH, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1387 sub ah, 8 */
    TR(0x0293a); if (CF || ZF) goto L02981; /* 015b:138a jbe 0x2981 */
L0293c:
    TR(0x0293c); CYC(40); BH = BL; /* 015b:138c mov bh, bl */
    TR(0x0293e); BL = DH; /* 015b:138e mov bl, dh */
    TR(0x02940); DH = DL; /* 015b:1390 mov dh, dl */
    TR(0x02942); DL = 0x0; /* 015b:1392 mov dl, 0 */
    TR(0x02944); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   SF = ((r_ >> 7) & 1);   CF = 0; } /* 015b:1394 or bh, bh */
L02946:
    TR(0x02946); CYC(12); if (SF) goto L02952; /* 015b:1396 js 0x2952 */
L02948:
    TR(0x02948); CYC(20); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1398 dec ah */
    TR(0x0294a); if (ZF) goto L02981; /* 015b:139a je 0x2981 */
L0294c:
    TR(0x0294c); CYC(28); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:139c shl dx, 1 */
    TR(0x0294e); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_);   OF = ((a_ >> 14) & 1) ^ CF; } /* 015b:139e rcl bx, 1 */
    TR(0x02950); if (!OF) goto L02948; /* 015b:13a0 jno 0x2948 */

/* ---- f_015b_13a2 */
L02952:
    TR(0x02952); CYC(24); { uint8_t a_ = DL, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:13a2 cmp dl, 0x80 */
    TR(0x02955); if (!CF && !ZF) goto L0295e; /* 015b:13a5 ja 0x295e */
L02957:
    TR(0x02957); CYC(12); if (CF) goto L0296a; /* 015b:13a7 jb 0x296a */
L02959:
    TR(0x02959); CYC(24); /* 015b:13a9 test dh, 1 */
    TR(0x0295c); if ((uint8_t)(DH & 0x1) == 0) goto L0296a; /* 015b:13ac je 0x296a */
L0295e:
    TR(0x0295e); CYC(36); { uint8_t a_ = DH, b_ = 0x1; unsigned r_ = (unsigned)a_ + b_;   DH = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:13ae add dh, 1 */
    TR(0x02961); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:13b1 adc bx, 0 */
    TR(0x02964); if (!CF) goto L0296a; /* 015b:13b4 jae 0x296a */
    TR(0x02966); CYC(20); AH++; /* 015b:13b6 inc ah */
    TR(0x02968); if ((uint8_t)AH == 0) goto L0297e; /* 015b:13b8 je 0x297e */
L0296a:
    TR(0x0296a); CYC(28); AL &= 0x80; /* 015b:13ba and al, 0x80 */
    TR(0x0296c); BH &= 0x7f; /* 015b:13bc and bh, 0x7f */
    TR(0x0296f); { uint8_t a_ = AL, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:13bf or al, bh */
L02971:
    TR(0x02971); CYC(18); WW(DS_, 0xac, AX); /* 015b:13c1 mov word ptr [0xac], ax */
L02974:
    TR(0x02974); CYC(54); AH = BL; /* 015b:13c4 mov ah, bl */
    TR(0x02976); AL = DH; /* 015b:13c6 mov al, dh */
    TR(0x02978); WW(DS_, 0xaa, AX); /* 015b:13c8 mov word ptr [0xaa], ax */
    TR(0x0297b); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:13cb ret  */
L0297c:
    TR(0x0297c); CYC(12); if (!SF) goto L02981; /* 015b:13cc jns 0x2981 */
L0297e:
    TR(0x0297e); CYC(15); goto L02638; /* 015b:13ce jmp 0x2638 */
L02981:
    TR(0x02981); CYC(40); WB(DS_, 0xad, 0x0); /* 015b:13d1 mov byte ptr [0xad], 0 */
    TR(0x02986); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:13d6 ret  */

/* ---- f_015b_13d7 */
L02987:
    TR(0x02987); CYC(27); SI = 0xaa; /* 015b:13d7 mov si, 0xaa */
    TR(0x0298a); goto L02992; /* 015b:13da jmp 0x2992 */
L02992:
    TR(0x02992); CYC(23); PUSH(0x13e5); goto L04e82; /* 015b:13e2 call 0x4e82 */

/* ---- f_015b_13e5 */
L02995:
    TR(0x02995); CYC(46); LODSW(DS_); /* 015b:13e5 lodsw ax, word ptr [si] */
    TR(0x02996); SI = RW(DS_, SI); /* 015b:13e6 mov si, word ptr [si] */
    TR(0x02998); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 015b:13e8 xchg si, ax */
    TR(0x02999); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:13e9 or ah, ah */
L0299b:
    TR(0x0299b); CYC(12); if (ZF) goto L02981; /* 015b:13eb je 0x2981 */
L0299d:
    TR(0x0299d); CYC(38); CX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:13ed mov cx, word ptr [di + 2] */
    TR(0x029a0); { uint8_t a_ = CH, b_ = CH; unsigned r_ = (unsigned)(a_ | b_);   CH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:13f0 or ch, ch */
    TR(0x029a2); if (ZF) goto L02981; /* 015b:13f2 je 0x2981 */
L029a4:
    TR(0x029a4); CYC(66); DI = RW(DS_, DI); /* 015b:13f4 mov di, word ptr [di] */
    TR(0x029a6); BX = AX; /* 015b:13f6 mov bx, ax */
    TR(0x029a8); AL ^= CL; /* 015b:13f8 xor al, cl */
    TR(0x029aa); AH -= 0x81; /* 015b:13fa sub ah, 0x81 */
    TR(0x029ad); CH -= 0x80; /* 015b:13fd sub ch, 0x80 */
    TR(0x029b0); { uint8_t a_ = AH, b_ = CH; unsigned r_ = (unsigned)a_ + b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:1400 add ah, ch */
L029b2:
    TR(0x029b2); CYC(12); if (OF) goto L0297c; /* 015b:1402 jo 0x297c */
L029b4:
    TR(0x029b4); CYC(50); AH += 0x80; /* 015b:1404 add ah, 0x80 */
    TR(0x029b7); PUSH(AX); /* 015b:1407 push ax */
    TR(0x029b8); PUSH(0x140b); goto L029d4; /* 015b:1408 call 0x29d4 */
L029bb:
    TR(0x029bb); CYC(12); DX = BX; /* 015b:140b mov dx, bx */
    TR(0x029bd); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:140d xchg bx, ax */
L029be:
    TR(0x029be); CYC(32); AX = POP(); /* 015b:140e pop ax */
    TR(0x029bf); BH |= BH; /* 015b:140f or bh, bh */
    TR(0x029c1); if ((int8_t)BH < 0) goto L029cd; /* 015b:1411 js 0x29cd */
L029c3:
    TR(0x029c3); CYC(36); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:1413 shl dx, 1 */
    TR(0x029c5); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:1415 rcl bx, 1 */
    TR(0x029c7); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:1417 or ah, ah */
    TR(0x029c9); if (!ZF) goto L02952; /* 015b:1419 jne 0x2952 */
L029cb:
    TR(0x029cb); CYC(15); goto L02981; /* 015b:141b jmp 0x2981 */
L029cd:
    TR(0x029cd); CYC(20); AH++; /* 015b:141d inc ah */
    TR(0x029cf); if ((uint8_t)AH == 0) goto L0297e; /* 015b:141f je 0x297e */
L029d1:
    TR(0x029d1); CYC(15); goto L02952; /* 015b:1421 jmp 0x2952 */

/* ---- f_015b_1424 */
L029d4:
    TR(0x029d4); CYC(553); BH = 0x0; /* 015b:1424 mov bh, 0 */
    TR(0x029d6); CH = BH; /* 015b:1426 mov ch, bh */
    TR(0x029d8); BL |= 0x80; /* 015b:1428 or bl, 0x80 */
    TR(0x029db); CL |= 0x80; /* 015b:142b or cl, 0x80 */
    TR(0x029de); PUSH(BX); /* 015b:142e push bx */
    TR(0x029df); PUSH(BX); /* 015b:142f push bx */
    TR(0x029e0); AX = SI; /* 015b:1430 mov ax, si */
    TR(0x029e2); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1432 mul di */
    TR(0x029e4); BX = DX; /* 015b:1434 mov bx, dx */
    TR(0x029e6); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1436 or ax, ax */
    TR(0x029e8); AX = POP(); /* 015b:1438 pop ax */
    TR(0x029e9); PUSH(GETFLAGS()); /* 015b:1439 pushf  */
    TR(0x029ea); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:143a mul di */
    TR(0x029ec); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:143c add bx, ax */
    TR(0x029ee); { uint16_t a_ = DX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_; } /* 015b:143e adc dx, 0 */
    TR(0x029f1); DI = DX; /* 015b:1441 mov di, dx */
    TR(0x029f3); AX = CX; /* 015b:1443 mov ax, cx */
    TR(0x029f5); { uint32_t p_ = (uint32_t)AX * SI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1445 mul si */
    TR(0x029f7); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:1447 add bx, ax */
L029f9:
    TR(0x029f9); CYC(12); { uint16_t a_ = DI, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_; } /* 015b:1449 adc di, dx */
    TR(0x029fb); SETFLAGS(POP()); /* 015b:144b popf  */
L029fc:
    TR(0x029fc); CYC(12); if (ZF) goto L02a01; /* 015b:144c je 0x2a01 */
L029fe:
    TR(0x029fe); CYC(12); BL |= 0x1; /* 015b:144e or bl, 1 */
L02a01:
    TR(0x02a01); CYC(97); AX = POP(); /* 015b:1451 pop ax */
    TR(0x02a02); AX = (uint16_t)(AL * CL); /* 015b:1452 mul cl */
    TR(0x02a04); { uint16_t a_ = AX, b_ = DI; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1454 add ax, di */
L02a06:
    TR(0x02a06); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1456 ret  */

/* ---- f_015b_1465 */
L02a15:
    TR(0x02a15); CYC(56); CX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:1465 mov cx, word ptr [di + 2] */
    TR(0x02a18); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:1468 mov ax, word ptr [si + 2] */
    TR(0x02a1b); CH |= CH; /* 015b:146b or ch, ch */
    TR(0x02a1d); if ((uint8_t)CH == 0) goto L02a62; /* 015b:146d je 0x2a62 */
    TR(0x02a1f); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:146f or ah, ah */
    TR(0x02a21); if (ZF) goto L029cb; /* 015b:1471 je 0x29cb */
    TR(0x02a23); CYC(52); AL ^= CL; /* 015b:1473 xor al, cl */
    TR(0x02a25); AH -= 0x80; /* 015b:1475 sub ah, 0x80 */
    TR(0x02a28); CH -= 0x80; /* 015b:1478 sub ch, 0x80 */
    TR(0x02a2b); { uint8_t a_ = AH, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:147b sub ah, ch */
    TR(0x02a2d); if (OF) goto L029b2; /* 015b:147d jo 0x29b2 */
    TR(0x02a2f); CYC(182); AH += 0x80; /* 015b:147f add ah, 0x80 */
    TR(0x02a32); PUSH(AX); /* 015b:1482 push ax */
    TR(0x02a33); CL |= 0x80; /* 015b:1483 or cl, 0x80 */
    TR(0x02a36); DX = RW(DS_, (uint16_t)(SI + 0x1)); /* 015b:1486 mov dx, word ptr [si + 1] */
    TR(0x02a39); AH = RB(DS_, SI); /* 015b:1489 mov ah, byte ptr [si] */
    TR(0x02a3b); AL = 0; /* 015b:148b xor al, al */
    TR(0x02a3d); DH |= 0x80; /* 015b:148d or dh, 0x80 */
    TR(0x02a40); BX = RW(DS_, (uint16_t)(DI + 0x1)); /* 015b:1490 mov bx, word ptr [di + 1] */
    TR(0x02a43); CH = RB(DS_, DI); /* 015b:1493 mov ch, byte ptr [di] */
    TR(0x02a45); CL = 0; /* 015b:1495 xor cl, cl */
    TR(0x02a47); BH |= 0x80; /* 015b:1497 or bh, 0x80 */
    TR(0x02a4a); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:149a shr dx, 1 */
    TR(0x02a4c); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:149c rcr ax, 1 */
    TR(0x02a4e); PUSH(0x14a1); goto L02a69; /* 015b:149e call 0x2a69 */
L02a51:
    TR(0x02a51); CYC(38); PUSH(SI); /* 015b:14a1 push si */
    TR(0x02a52); PUSH(0x14a5); goto L02a65; /* 015b:14a2 call 0x2a65 */
L02a55:
    TR(0x02a55); CYC(28); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:14a5 or ax, dx */
    TR(0x02a57); DX = SI; /* 015b:14a7 mov dx, si */
    TR(0x02a59); if (ZF) goto L02a5e; /* 015b:14a9 je 0x2a5e */
    TR(0x02a5b); CYC(12); DL |= 0x1; /* 015b:14ab or dl, 1 */
L02a5e:
    TR(0x02a5e); CYC(27); BX = POP(); /* 015b:14ae pop bx */
    TR(0x02a5f); goto L029be; /* 015b:14af jmp 0x29be */
L02a62:
    TR(0x02a62); CYC(15); goto L02641; /* 015b:14b2 jmp 0x2641 */

/* ---- f_015b_14b5 */
L02a65:
    TR(0x02a65); CYC(20); /* 015b:14b5 cmp dx, bx */
    TR(0x02a67); if (DX >= BX) goto L02a86; /* 015b:14b7 jae 0x2a86 */

/* ---- f_015b_14b9 */
L02a69:
    TR(0x02a69); CYC(186); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x02a69, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:14b9 div bx */
    TR(0x02a6b); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 015b:14bb xchg si, ax */
    TR(0x02a6c); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:14bc xor ax, ax */
    TR(0x02a6e); if (CX == 0) goto L02a85; /* 015b:14be jcxz 0x2a85 */
    TR(0x02a70); CYC(185); DI = DX; /* 015b:14c0 mov di, dx */
    TR(0x02a72); AX = SI; /* 015b:14c2 mov ax, si */
    TR(0x02a74); { uint32_t p_ = (uint32_t)AX * CX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:14c4 mul cx */
    TR(0x02a76); { uint16_t a_ = AX, b_ = 1; unsigned r_ = 0u - a_;   AX = (uint16_t)r_;   CF = (a_ != 0); } /* 015b:14c6 neg ax */
    TR(0x02a78); { uint16_t a_ = DI, b_ = DX; unsigned r_ = (unsigned)a_ - b_ - CF;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:14c8 sbb di, dx */
    TR(0x02a7a); DX = DI; /* 015b:14ca mov dx, di */
    TR(0x02a7c); if (!CF) goto L02a85; /* 015b:14cc jae 0x2a85 */
L02a7e:
    TR(0x02a7e); CYC(32); SI--; /* 015b:14ce dec si */
    TR(0x02a7f); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:14cf add ax, cx */
    TR(0x02a81); { uint16_t a_ = DX, b_ = BX; unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:14d1 adc dx, bx */
    TR(0x02a83); if (!CF) goto L02a7e; /* 015b:14d3 jae 0x2a7e */
L02a85:
    TR(0x02a85); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:14d5 ret  */
L02a86:
    TR(0x02a86); CYC(48); SI = 0xffff; /* 015b:14d6 mov si, 0xffff */
    TR(0x02a89); AX -= CX; /* 015b:14d9 sub ax, cx */
    TR(0x02a8b); { uint16_t a_ = DX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:14db add dx, ax */
    TR(0x02a8d); AX = CX; /* 015b:14dd mov ax, cx */
    TR(0x02a8f); if (!CF) goto L02a7e; /* 015b:14df jae 0x2a7e */
    TR(0x02a91); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:14e1 ret  */

/* ---- f_015b_14e2 */
L02a92:
    TR(0x02a92); CYC(38); PUSH(RW(DS_, BX)); /* 015b:14e2 push word ptr [bx] */
    TR(0x02a94); PUSH(0x14e7); goto L0460f; /* 015b:14e4 call 0x460f */
L02a97:
    TR(0x02a97); CYC(46); BX = POP(); /* 015b:14e7 pop bx */
    TR(0x02a98); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:14e8 retf  */

/* ---- f_015b_14e9 */
L02a99:
    TR(0x02a99); CYC(40); /* 015b:14e9 cmp word ptr [bx], 0 */
    TR(0x02a9c); if (RW(DS_, BX) == 0x0) goto L02b0d; /* 015b:14ec je 0x2b0d */
L02a9e:
    TR(0x02a9e); CYC(15); PUSH(SI); /* 015b:14ee push si */
L02a9f:
    TR(0x02a9f); CYC(59); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:14ef mov si, word ptr [bx + 2] */
    TR(0x02aa2); SI = RW(DS_, SI); /* 015b:14f2 mov si, word ptr [si] */
    TR(0x02aa4); PUSH(0x14f7); goto L0460f; /* 015b:14f4 call 0x460f */
L02aa7:
    TR(0x02aa7); CYC(62); BX = SI; /* 015b:14f7 mov bx, si */
    TR(0x02aa9); BH = 0x0; /* 015b:14f9 mov bh, 0 */
    TR(0x02aab); SI = POP(); /* 015b:14fb pop si */
    TR(0x02aac); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:14fc retf  */

/* ---- f_015b_14fd */
L02aad:
    TR(0x02aad); CYC(15); PUSH(AX); /* 015b:14fd push ax */
L02aae:
    TR(0x02aae); CYC(23); PUSH(0x1501); goto L01a79; /* 015b:14fe call 0x1a79 */
L02ab1:
    TR(0x02ab1); CYC(12); if (ZF) goto L02ae2; /* 015b:1501 je 0x2ae2 */
L02ab3:
    TR(0x02ab3); CYC(23); PUSH(0x1506); goto L01a92; /* 015b:1503 call 0x1a92 */
L02ab6:
    TR(0x02ab6); CYC(12); if (!ZF) goto L02ac5; /* 015b:1506 jne 0x2ac5 */
L02ab8:
    TR(0x02ab8); CYC(91); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:1508 xchg bx, ax */
    TR(0x02ab9); AX = POP(); /* 015b:1509 pop ax */
    TR(0x02aba); WW(DS_, 0x61a, SP); /* 015b:150a mov word ptr [0x61a], sp */
    TR(0x02abe); PUSH(DX); /* 015b:150e push dx */
    TR(0x02abf); PUSH(BX); /* 015b:150f push bx */
    TR(0x02ac0); BX = 0x2; /* 015b:1510 mov bx, 2 */
    TR(0x02ac3); goto L02ad7; /* 015b:1513 jmp 0x2ad7 */
L02ac5:
    TR(0x02ac5); CYC(28); BL = AL; /* 015b:1515 mov bl, al */
    TR(0x02ac7); BH = 0x0; /* 015b:1517 mov bh, 0 */
    TR(0x02ac9); AX = POP(); /* 015b:1519 pop ax */

/* ---- f_015b_151a */
L02aca:
    TR(0x02aca); CYC(18); WW(DS_, 0x61a, SP); /* 015b:151a mov word ptr [0x61a], sp */
L02ace:
    TR(0x02ace); CYC(8); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:151e or bh, bh */
L02ad0:
    TR(0x02ad0); CYC(12); if (!ZF) goto L02b0d; /* 015b:1520 jne 0x2b0d */
L02ad2:
    TR(0x02ad2); CYC(15); PUSH(DX); /* 015b:1522 push dx */
L02ad3:
    TR(0x02ad3); CYC(15); PUSH(BX); /* 015b:1523 push bx */
L02ad4:
    TR(0x02ad4); CYC(12); BX = 0x1; /* 015b:1524 mov bx, 1 */
L02ad7:
    TR(0x02ad7); CYC(23); PUSH(0x152a); goto L0458f; /* 015b:1527 call 0x458f */
L02ada:
    TR(0x02ada); CYC(8); { uint16_t t_ = DX; DX = BX; BX = t_; } /* 015b:152a xchg dx, bx */
L02adc:
    TR(0x02adc); CYC(12); { uint16_t t_ = POP(); WW(DS_, BX, t_); } /* 015b:152c pop word ptr [bx] */
L02ade:
    TR(0x02ade); CYC(8); BX = DX; /* 015b:152e mov bx, dx */
L02ae0:
    TR(0x02ae0); CYC(12); DX = POP(); /* 015b:1530 pop dx */
L02ae1:
    TR(0x02ae1); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1531 retf  */
L02ae2:
    TR(0x02ae2); CYC(12); AX = POP(); /* 015b:1532 pop ax */
L02ae3:
    TR(0x02ae3); CYC(12); BX = 0x10c; /* 015b:1533 mov bx, 0x10c */
L02ae6:
    TR(0x02ae6); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1536 retf  */
L02b0d:
    TR(0x02b0d); CYC(15); goto L0269c; /* 015b:155d jmp 0x269c */

/* ---- f_015b_15d4 */
L02b84:
    TR(0x02b84); CYC(82); WW(DS_, 0x61a, SP); /* 015b:15d4 mov word ptr [0x61a], sp */
    TR(0x02b88); PUSH(CX); /* 015b:15d8 push cx */
    TR(0x02b89); CX = RW(DS_, BX); /* 015b:15d9 mov cx, word ptr [bx] */
    TR(0x02b8b); CX -= DX; /* 015b:15db sub cx, dx */
    TR(0x02b8d); PUSH(0x15e0); goto L02c36; /* 015b:15dd call 0x2c36 */
L02b90:
    TR(0x02b90); CYC(46); CX = POP(); /* 015b:15e0 pop cx */
    TR(0x02b91); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:15e1 retf  */

/* ---- f_015b_15e2 */
L02b92:
    TR(0x02b92); CYC(42); WW(DS_, 0x61a, SP); /* 015b:15e2 mov word ptr [0x61a], sp */
    TR(0x02b96); { uint16_t a_ = DX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:15e6 dec dx */
    TR(0x02b97); { uint16_t t_ = CX; CX = DX; DX = t_; } /* 015b:15e7 xchg cx, dx */
    TR(0x02b99); if (SF != OF) goto L02c0f; /* 015b:15e9 jl 0x2c0f */
L02b9b:
    TR(0x02b9b); CYC(12); if (ZF) goto L02bb4; /* 015b:15eb je 0x2bb4 */
L02b9d:
    TR(0x02b9d); CYC(68); PUSH(DX); /* 015b:15ed push dx */
    TR(0x02b9e); PUSH(AX); /* 015b:15ee push ax */
    TR(0x02b9f); AX = RW(DS_, BX); /* 015b:15ef mov ax, word ptr [bx] */
    TR(0x02ba1); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:15f1 sub ax, cx */
    TR(0x02ba3); if (ZF || SF != OF) goto L02bb9; /* 015b:15f3 jle 0x2bb9 */
L02ba5:
    TR(0x02ba5); CYC(20); /* 015b:15f5 cmp ax, dx */
    TR(0x02ba7); if ((int16_t)AX >= (int16_t)DX) goto L02bab; /* 015b:15f7 jge 0x2bab */
    TR(0x02ba9); CYC(8); DX = AX; /* 015b:15f9 mov dx, ax */
L02bab:
    TR(0x02bab); CYC(23); PUSH(0x15fe); goto L0464f; /* 015b:15fb call 0x464f */
L02bae:
    TR(0x02bae); CYC(24); AX = POP(); /* 015b:15fe pop ax */
    TR(0x02baf); DX = POP(); /* 015b:15ff pop dx */
L02bb0:
    TR(0x02bb0); CYC(46); { uint16_t t_ = DX; DX = CX; CX = t_; } /* 015b:1600 xchg dx, cx */
    TR(0x02bb2); { uint16_t a_ = DX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1602 inc dx */
    TR(0x02bb3); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1603 retf  */
L02bb4:
    TR(0x02bb4); CYC(23); PUSH(0x1607); goto L02c36; /* 015b:1604 call 0x2c36 */
L02bb7:
    TR(0x02bb7); CYC(15); goto L02bb0; /* 015b:1607 jmp 0x2bb0 */
L02bb9:
    TR(0x02bb9); CYC(23); PUSH(0x160c); goto L0460f; /* 015b:1609 call 0x460f */
L02bbc:
    TR(0x02bbc); CYC(27); BX = 0x10c; /* 015b:160c mov bx, 0x10c */
    TR(0x02bbf); goto L02bae; /* 015b:160f jmp 0x2bae */
L02c0f:
    TR(0x02c0f); CYC(15); goto L02635; /* 015b:165f jmp 0x2635 */

/* ---- f_015b_1686 */
L02c36:
    TR(0x02c36); CYC(20); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1686 or dx, dx */
    TR(0x02c38); if (SF != OF) goto L02c0f; /* 015b:1688 jl 0x2c0f */
L02c3a:
    TR(0x02c3a); CYC(12); if (ZF) goto L02c4e; /* 015b:168a je 0x2c4e */
L02c3c:
    TR(0x02c3c); CYC(44); PUSH(DX); /* 015b:168c push dx */
    TR(0x02c3d); /* 015b:168d cmp dx, word ptr [bx] */
    TR(0x02c3f); if ((int16_t)DX <= (int16_t)RW(DS_, BX)) goto L02c49; /* 015b:168f jle 0x2c49 */
L02c41:
    TR(0x02c41); CYC(38); DX = RW(DS_, BX); /* 015b:1691 mov dx, word ptr [bx] */
    TR(0x02c43); CX |= CX; /* 015b:1693 or cx, cx */
    TR(0x02c45); if ((int16_t)CX >= 0) goto L02c49; /* 015b:1695 jge 0x2c49 */
L02c47:
    TR(0x02c47); CYC(8); CX = 0; /* 015b:1697 xor cx, cx */
L02c49:
    TR(0x02c49); CYC(23); PUSH(0x169c); goto L0464f; /* 015b:1699 call 0x464f */
L02c4c:
    TR(0x02c4c); CYC(32); DX = POP(); /* 015b:169c pop dx */
    TR(0x02c4d); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:169d ret  */
L02c4e:
    TR(0x02c4e); CYC(32); BX = 0x10c; /* 015b:169e mov bx, 0x10c */
    TR(0x02c51); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:16a1 ret  */
L02c52:
    TR(0x02c52); CYC(9); while (CX) { MOVSW(DS_); CX--; } /* 015b:16a2 rep movsw word ptr es:[di], word ptr [si] */
L02c54:
    TR(0x02c54); CYC(48); DS_ = DX; /* 015b:16a4 mov ds, dx */
    TR(0x02c56); AX = BP; /* 015b:16a6 mov ax, bp */
    TR(0x02c58); AX -= DX; /* 015b:16a8 sub ax, dx */
    TR(0x02c5a); /* 015b:16aa cmp ax, 0x1000 */
    TR(0x02c5d); if (AX < 0x1000) goto L02c62; /* 015b:16ad jb 0x2c62 */
L02c5f:
    TR(0x02c5f); CYC(12); AX = 0x1000; /* 015b:16af mov ax, 0x1000 */
L02c62:
    TR(0x02c62); CYC(68); SI = POP(); /* 015b:16b2 pop si */
    TR(0x02c63); DI = POP(); /* 015b:16b3 pop di */
    TR(0x02c64); DX = BP; /* 015b:16b4 mov dx, bp */
    TR(0x02c66); DX -= AX; /* 015b:16b6 sub dx, ax */
    TR(0x02c68); CL = 0x4; /* 015b:16b8 mov cl, 4 */
    TR(0x02c6a); AX <<= (CL & 0x1f); /* 015b:16ba shl ax, cl */
    TR(0x02c6c); SS_ = DX; /* 015b:16bc mov ss, dx */
L02c6e:
    TR(0x02c6e); CYC(8); SP = AX; /* 015b:16be mov sp, ax */
L02c70:
    TR(0x02c70); CYC(112); PUSH(DI); /* 015b:16c0 push di */
    TR(0x02c71); PUSH(SI); /* 015b:16c1 push si */
    TR(0x02c72); AX -= 0x201; /* 015b:16c2 sub ax, 0x201 */
    TR(0x02c75); PUSH(AX); /* 015b:16c5 push ax */
    TR(0x02c76); PUSH(SS_); /* 015b:16c6 push ss */
    TR(0x02c77); ES_ = POP(); /* 015b:16c7 pop es */
    TR(0x02c78); SI = AX; /* 015b:16c8 mov si, ax */
    TR(0x02c7a); DI = AX; /* 015b:16ca mov di, ax */
    TR(0x02c7c); AX++; /* 015b:16cc inc ax */
    TR(0x02c7d); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:16cd xchg cx, ax */
    TR(0x02c7e); DF = 1; /* 015b:16ce std  */
L02c7f:
    TR(0x02c7f); CYC(9); REP_MOVSB(DS_); /* 015b:16cf rep movsb byte ptr es:[di], byte ptr [si] */
L02c81:
    TR(0x02c81); CYC(70); DF = 0; /* 015b:16d1 cld  */
    TR(0x02c82); PUSH(SS_); /* 015b:16d2 push ss */
    TR(0x02c83); DS_ = POP(); /* 015b:16d3 pop ds */
    TR(0x02c84); AX = POP(); /* 015b:16d4 pop ax */
    TR(0x02c85); CX = 0x3980; /* 015b:16d5 mov cx, 0x3980 */
    TR(0x02c88); goto L015ea; /* 015b:16d8 jmp 0x15ea */

/* ---- f_015b_16de */
L02c8e:
    TR(0x02c8e); CYC(128); AL = 0x5; /* 015b:16de mov al, 5 */
    TR(0x02c90); WB(DS_, 0xb0, AL); /* 015b:16e0 mov byte ptr [0xb0], al */
    TR(0x02c93); DI = POP(); /* 015b:16e3 pop di */
    TR(0x02c94); SI = POP(); /* 015b:16e4 pop si */
    TR(0x02c95); WW(DS_, 0xae, SP); /* 015b:16e5 mov word ptr [0xae], sp */
    TR(0x02c99); PUSH(SI); /* 015b:16e9 push si */
    TR(0x02c9a); PUSH(DI); /* 015b:16ea push di */
    TR(0x02c9b); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:16eb retf  */

/* ---- f_015b_16f8 */
L02ca8:
    TR(0x02ca8); CYC(53); PUSH(SI); /* 015b:16f8 push si */
    TR(0x02ca9); PUSH(AX); /* 015b:16f9 push ax */
    TR(0x02caa); PUSH(0x16fd); goto L0260d; /* 015b:16fa call 0x260d */
    bb_fault(0x02cad, 3);
L02cae:
    TR(0x02cae); CYC(96); WW(DS_, 0x636, AX); /* 015b:16fe mov word ptr [0x636], ax */
    TR(0x02cb1); WB(DS_, 0x632, 0x1); /* 015b:1701 mov byte ptr [0x632], 1 */
    TR(0x02cb6); AX = POP(); /* 015b:1706 pop ax */
    TR(0x02cb7); SI = POP(); /* 015b:1707 pop si */
    TR(0x02cb8); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1708 retf  */

/* ---- f_015b_1709 */
L02cb9:
    TR(0x02cb9); CYC(20); PUSH(CS_); PUSH(0x170e); CS_ = SEG(0x15b); goto L02ca8; /* 015b:1709 lcall 0x15b, 0x16f8 */
L02cbe:
    TR(0x02cbe); CYC(111); PUSH(AX); /* 015b:170e push ax */
    TR(0x02cbf); PUSH(CX); /* 015b:170f push cx */
    TR(0x02cc0); PUSH(BX); /* 015b:1710 push bx */
    TR(0x02cc1); BX -= RW(DS_, 0x61c); /* 015b:1711 sub bx, word ptr [0x61c] */
    TR(0x02cc5); PUSH(DI); /* 015b:1715 push di */
    TR(0x02cc6); AX = 0; CF = 0; /* 015b:1716 xor ax, ax */
    TR(0x02cc8); DI = RW(DS_, 0x636); /* 015b:1718 mov di, word ptr [0x636] */
    TR(0x02ccc); DI--; /* 015b:171c dec di */
    TR(0x02ccd); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:171d dec di */
L02cce:
    TR(0x02cce); CYC(24); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:171e xchg bx, ax */
    TR(0x02ccf); { uint16_t a_ = AX, b_ = RW(ES_, DI); DI += DF ? -2 : 2; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint16_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 15) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:171f scasw ax, word ptr es:[di] */
    TR(0x02cd0); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:1720 xchg bx, ax */
    TR(0x02cd1); if (CF || ZF) goto L02cda; /* 015b:1721 jbe 0x2cda */
L02cd3:
    TR(0x02cd3); CYC(12); CX = 0xffff; /* 015b:1723 mov cx, 0xffff */
L02cd6:
    TR(0x02cd6); CYC(9); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 015b:1726 repne scasb al, byte ptr es:[di] */
L02cd8:
    TR(0x02cd8); CYC(15); goto L02cce; /* 015b:1728 jmp 0x2cce */
L02cda:
    TR(0x02cda); CYC(100); WW(DS_, 0x636, DI); /* 015b:172a mov word ptr [0x636], di */
    TR(0x02cde); DI = POP(); /* 015b:172e pop di */
    TR(0x02cdf); BX = POP(); /* 015b:172f pop bx */
    TR(0x02ce0); CX = POP(); /* 015b:1730 pop cx */
    TR(0x02ce1); AX = POP(); /* 015b:1731 pop ax */
    TR(0x02ce2); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1732 retf  */

/* ---- f_015b_1741 */
L02cf1:
    TR(0x02cf1); CYC(35); WB(DS_, 0x75e, 0x2); /* 015b:1741 mov byte ptr [0x75e], 2 */
    TR(0x02cf6); goto L02cfd; /* 015b:1746 jmp 0x2cfd */

/* ---- f_015b_1748 */
L02cf8:
    TR(0x02cf8); CYC(20); WB(DS_, 0x75e, 0x3); /* 015b:1748 mov byte ptr [0x75e], 3 */
L02cfd:
    TR(0x02cfd); CYC(23); PUSH(0x1750); goto L04e82; /* 015b:174d call 0x4e82 */
L02d00:
    TR(0x02d00); CYC(51); PUSH(BX); /* 015b:1750 push bx */
    TR(0x02d01); /* 015b:1751 cmp byte ptr [0x632], 0 */
    TR(0x02d06); if (RB(DS_, 0x632) != 0x0) goto L02d0d; /* 015b:1756 jne 0x2d0d */
L02d08:
    TR(0x02d08); CYC(20); PUSH(CS_); PUSH(0x175d); CS_ = SEG(0x15b); goto L02ca8; /* 015b:1758 lcall 0x15b, 0x16f8 */
L02d0d:
    TR(0x02d0d); CYC(41); SI = RW(DS_, 0x636); /* 015b:175d mov si, word ptr [0x636] */
    TR(0x02d11); PUSH(0x1764); goto L05175; /* 015b:1761 call 0x5175 */
L02d14:
    TR(0x02d14); CYC(20); /* 015b:1764 cmp al, 1 */
    TR(0x02d16); if (AL == 0x1) goto L02d53; /* 015b:1766 je 0x2d53 */
L02d18:
    TR(0x02d18); CYC(27); SI--; /* 015b:1768 dec si */
    TR(0x02d19); PUSH(0x176c); goto L04f90; /* 015b:1769 call 0x4f90 */
L02d1c:
    TR(0x02d1c); CYC(23); PUSH(0x176f); goto L05175; /* 015b:176c call 0x5175 */
L02d1f:
    TR(0x02d1f); CYC(20); /* 015b:176f cmp al, 0x2c */
    TR(0x02d21); if (AL == 0x2c) goto L02d29; /* 015b:1771 je 0x2d29 */
L02d23:
    TR(0x02d23); CYC(20); AL |= AL; /* 015b:1773 or al, al */
    TR(0x02d25); if ((uint8_t)AL != 0) goto L02d56; /* 015b:1775 jne 0x2d56 */
L02d27:
    TR(0x02d27); CYC(8); SI++; /* 015b:1777 inc si */
    TR(0x02d28); SI++; /* 015b:1778 inc si */
L02d29:
    TR(0x02d29); CYC(30); WW(DS_, 0x636, SI); /* 015b:1779 mov word ptr [0x636], si */
    TR(0x02d2d); DI = POP(); /* 015b:177d pop di */
L02d2e:
    TR(0x02d2e); CYC(34); AL = RB(DS_, 0x75e); /* 015b:177e mov al, byte ptr [0x75e] */
    TR(0x02d31); /* 015b:1781 cmp al, 3 */
    TR(0x02d33); if (AL == 0x3) goto L02d47; /* 015b:1783 je 0x2d47 */
L02d35:
    TR(0x02d35); CYC(28); SI = 0xaa; /* 015b:1785 mov si, 0xaa */
    TR(0x02d38); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:1788 cwde  */
    TR(0x02d39); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1789 xchg cx, ax */
    TR(0x02d3a); CX >>= 1; /* 015b:178a shr cx, 1 */
L02d3c:
    TR(0x02d3c); CYC(24); { uint8_t a_ = CL, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:178c cmp cl, 4 */
    TR(0x02d3f); if (!ZF) goto L02d44; /* 015b:178f jne 0x2d44 */
    TR(0x02d41); CYC(12); { uint16_t a_ = SI, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1791 sub si, 4 */
L02d44:
    TR(0x02d44); CYC(9); while (CX) { MOVSW(DS_); CX--; } /* 015b:1794 rep movsw word ptr es:[di], word ptr [si] */
L02d46:
    TR(0x02d46); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1796 ret  */
L02d47:
    TR(0x02d47); CYC(46); DX = DI; /* 015b:1797 mov dx, di */
    TR(0x02d49); BX = RW(DS_, 0xaa); /* 015b:1799 mov bx, word ptr [0xaa] */
    TR(0x02d4d); PUSH(CS_); PUSH(0x17a2); CS_ = SEG(0x15b); goto L02180; /* 015b:179d lcall 0x15b, 0xbd0 */
L02d52:
    TR(0x02d52); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:17a2 ret  */
L02d53:
    TR(0x02d53); CYC(15); goto L02632; /* 015b:17a3 jmp 0x2632 */
L02d56:
    TR(0x02d56); CYC(15); goto L0262c; /* 015b:17a6 jmp 0x262c */
L02e12:
    TR(0x02e12); CYC(23); PUSH(0x1865); goto L02e88; /* 015b:1862 call 0x2e88 */
L02e15:
    TR(0x02e15); CYC(46); CX = POP(); /* 015b:1865 pop cx */
    TR(0x02e16); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1866 retf  */
L02e25:
    TR(0x02e25); CYC(46); CX = POP(); /* 015b:1875 pop cx */
    TR(0x02e26); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1876 retf  */

/* ---- f_015b_1877 */
L02e27:
    TR(0x02e27); CYC(31); { uint16_t t_ = BX; BX = SI; SI = t_; } /* 015b:1877 xchg bx, si */
    TR(0x02e29); PUSH(0x187c); goto L02eda; /* 015b:1879 call 0x2eda */
L02e2c:
    TR(0x02e2c); CYC(71); { uint16_t t_ = BX; BX = SI; SI = t_; } /* 015b:187c xchg bx, si */
    TR(0x02e2e); PUSH(CX); /* 015b:187e push cx */
    TR(0x02e2f); CX = 0x2; /* 015b:187f mov cx, 2 */
    TR(0x02e32); { uint8_t a_ = RB(DS_, 0xad), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1882 cmp byte ptr [0xad], 0 */
    TR(0x02e37); if (ZF) goto L02e25; /* 015b:1887 je 0x2e25 */
L02e39:
    TR(0x02e39); CYC(36); /* 015b:1889 test byte ptr [0xac], 0x80 */
    TR(0x02e3e); if ((uint8_t)(RB(DS_, 0xac) & 0x80) == 0) goto L02e12; /* 015b:188e je 0x2e12 */
    TR(0x02e40); CYC(38); PUSH(CX); /* 015b:1890 push cx */
    TR(0x02e41); PUSH(0x1894); goto L02ebf; /* 015b:1891 call 0x2ebf */
L02e44:
    TR(0x02e44); CYC(50); CX = POP(); /* 015b:1894 pop cx */
    TR(0x02e45); PUSH(CX); /* 015b:1895 push cx */
    TR(0x02e46); PUSH(0x1899); goto L02e88; /* 015b:1896 call 0x2e88 */
L02e49:
    TR(0x02e49); CYC(48); CX = POP(); /* 015b:1899 pop cx */
    TR(0x02e4a); /* 015b:189a cmp byte ptr [0xad], 0 */
    TR(0x02e4f); if (RB(DS_, 0xad) == 0x0) goto L02e65; /* 015b:189f je 0x2e65 */
    TR(0x02e51); CYC(23); PUSH(0x18a4); goto L02ebf; /* 015b:18a1 call 0x2ebf */
L02e54:
    TR(0x02e54); CYC(24); CX = POP(); /* 015b:18a4 pop cx */
    TR(0x02e55); if (!ZF) goto L02e7a; /* 015b:18a5 jne 0x2e7a */
    TR(0x02e57); CYC(55); WB(DS_, 0xac, 0x80); /* 015b:18a7 mov byte ptr [0xac], 0x80 */
    TR(0x02e5c); { uint8_t a_ = RB(DS_, 0xad), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, 0xad, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:18ac inc byte ptr [0xad] */
    TR(0x02e60); if (!ZF) goto L02e7a; /* 015b:18b0 jne 0x2e7a */
    TR(0x02e62); CYC(15); goto L02638; /* 015b:18b2 jmp 0x2638 */
L02e65:
    TR(0x02e65); CYC(98); CX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:18b5 xor cx, cx */
    TR(0x02e67); WW(DS_, 0xa6, CX); /* 015b:18b7 mov word ptr [0xa6], cx */
    TR(0x02e6b); WW(DS_, 0xa8, CX); /* 015b:18bb mov word ptr [0xa8], cx */
    TR(0x02e6f); WW(DS_, 0xaa, CX); /* 015b:18bf mov word ptr [0xaa], cx */
    TR(0x02e73); WW(DS_, 0xac, 0x8180); /* 015b:18c3 mov word ptr [0xac], 0x8180 */
    TR(0x02e79); CX = POP(); /* 015b:18c9 pop cx */
L02e7a:
    TR(0x02e7a); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:18ca retf  */

/* ---- f_015b_18d8 */
L02e88:
    TR(0x02e88); CYC(59); PUSH(AX); /* 015b:18d8 push ax */
    TR(0x02e89); PUSH(BX); /* 015b:18d9 push bx */
    TR(0x02e8a); PUSH(DI); /* 015b:18da push di */
    TR(0x02e8b); AL = RB(DS_, 0xad); /* 015b:18db mov al, byte ptr [0xad] */
L02e8e:
    TR(0x02e8e); CYC(20); { uint8_t a_ = AL, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:18de sub al, 0x80 */
    TR(0x02e90); if (CF || ZF) goto L02eb8; /* 015b:18e0 jbe 0x2eb8 */
L02e92:
    TR(0x02e92); CYC(20); DI = 0xac; /* 015b:18e2 mov di, 0xac */
    TR(0x02e95); BL = AL; /* 015b:18e5 mov bl, al */
L02e97:
    TR(0x02e97); CYC(56); AL >>= 1; /* 015b:18e7 shr al, 1 */
    TR(0x02e99); AL >>= 1; /* 015b:18e9 shr al, 1 */
    TR(0x02e9b); AL >>= 1; /* 015b:18eb shr al, 1 */
    TR(0x02e9d); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:18ed cwde  */
    TR(0x02e9e); DI -= AX; /* 015b:18ee sub di, ax */
    TR(0x02ea0); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:18f0 sub cx, ax */
    TR(0x02ea2); if (CF) goto L02eb4; /* 015b:18f2 jb 0x2eb4 */
L02ea4:
    TR(0x02ea4); CYC(68); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:18f4 xchg bx, ax */
    TR(0x02ea5); AL &= 0x7; /* 015b:18f5 and al, 7 */
    TR(0x02ea7); BX = 0xc0; /* 015b:18f7 mov bx, 0xc0 */
    TR(0x02eaa); AL = RB(DS_, (uint16_t)(BX + AL)); /* 015b:18fa xlatb  */
    TR(0x02eab); WB(DS_, DI, (uint8_t)(RB(DS_, DI) & AL)); /* 015b:18fb and byte ptr [di], al */
    TR(0x02ead); AL = 0; CF = 0; /* 015b:18fd xor al, al */
    TR(0x02eaf); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:18ff dec di */
    TR(0x02eb0); DF = 1; /* 015b:1900 std  */
L02eb1:
    TR(0x02eb1); CYC(9); while (CX) { STOSB(); CX--; } /* 015b:1901 rep stosb byte ptr es:[di], al */
L02eb3:
    TR(0x02eb3); CYC(4); DF = 0; /* 015b:1903 cld  */
L02eb4:
    TR(0x02eb4); CYC(56); DI = POP(); /* 015b:1904 pop di */
    TR(0x02eb5); BX = POP(); /* 015b:1905 pop bx */
    TR(0x02eb6); AX = POP(); /* 015b:1906 pop ax */
    TR(0x02eb7); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1907 ret  */
L02eb8:
    TR(0x02eb8); CYC(35); WB(DS_, 0xad, 0x0); /* 015b:1908 mov byte ptr [0xad], 0 */
    TR(0x02ebd); goto L02eb4; /* 015b:190d jmp 0x2eb4 */

/* ---- f_015b_190f */
L02ebf:
    TR(0x02ebf); CYC(50); PUSH(SI); /* 015b:190f push si */
    TR(0x02ec0); SI = 0xab; /* 015b:1910 mov si, 0xab */
    TR(0x02ec3); CX >>= 1; /* 015b:1913 shr cx, 1 */
    TR(0x02ec5); PUSH(CX); /* 015b:1915 push cx */
L02ec6:
    TR(0x02ec6); CYC(49); WW(DS_, SI, (uint16_t)~RW(DS_, SI)); /* 015b:1916 not word ptr [si] */
    TR(0x02ec8); SI--; /* 015b:1918 dec si */
    TR(0x02ec9); SI--; /* 015b:1919 dec si */
    TR(0x02eca); if (--CX) goto L02ec6; /* 015b:191a loop 0x2ec6 */
    TR(0x02ecc); CYC(48); CX = POP(); /* 015b:191c pop cx */
    TR(0x02ecd); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x1)), b_ = 1; unsigned r_ = 0u - a_;   WB(DS_, (uint16_t)(SI + 0x1), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (a_ != 0);   OF = (a_ == 0x80); } /* 015b:191d neg byte ptr [si + 1] */
    TR(0x02ed0); if (!ZF) goto L02ed8; /* 015b:1920 jne 0x2ed8 */
L02ed2:
    TR(0x02ed2); CYC(52); SI++; /* 015b:1922 inc si */
    TR(0x02ed3); SI++; /* 015b:1923 inc si */
    TR(0x02ed4); { uint16_t a_ = RW(DS_, SI), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WW(DS_, SI, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1924 inc word ptr [si] */
    TR(0x02ed6); if (--CX && ZF) goto L02ed2; /* 015b:1926 loope 0x2ed2 */
L02ed8:
    TR(0x02ed8); CYC(32); SI = POP(); /* 015b:1928 pop si */
    TR(0x02ed9); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1929 ret  */

/* ---- f_015b_192a */
L02eda:
    TR(0x02eda); CYC(123); PUSH(DI); /* 015b:192a push di */
    TR(0x02edb); DI = 0xaa; /* 015b:192b mov di, 0xaa */
    TR(0x02ede); MOVSW(DS_); /* 015b:192e movsw word ptr es:[di], word ptr [si] */
    TR(0x02edf); MOVSW(DS_); /* 015b:192f movsw word ptr es:[di], word ptr [si] */
    TR(0x02ee0); DI = POP(); /* 015b:1930 pop di */
    TR(0x02ee1); { uint16_t a_ = SI, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1931 sub si, 4 */
    TR(0x02ee4); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1934 ret  */

/* ---- f_015b_1942 */
L02ef2:
    TR(0x02ef2); CYC(23); PUSH(0x1945); goto L04e82; /* 015b:1942 call 0x4e82 */
L02ef5:
    TR(0x02ef5); CYC(15); goto L04cf6; /* 015b:1945 jmp 0x4cf6 */

/* ---- f_015b_1948 */
L02ef8:
    TR(0x02ef8); CYC(23); PUSH(0x194b); goto L04e82; /* 015b:1948 call 0x4e82 */
L02efb:
    TR(0x02efb); CYC(15); goto L04d38; /* 015b:194b jmp 0x4d38 */

/* ---- f_015b_194e */
L02efe:
    TR(0x02efe); CYC(23); PUSH(0x1951); goto L04e82; /* 015b:194e call 0x4e82 */
L02f01:
    TR(0x02f01); CYC(89); PUSH(BX); /* 015b:1951 push bx */
    TR(0x02f02); PUSH(DX); /* 015b:1952 push dx */
    TR(0x02f03); CX = RW(DS_, 0x5fa); /* 015b:1953 mov cx, word ptr [0x5fa] */
    TR(0x02f07); DX = RW(DS_, 0x5fc); /* 015b:1957 mov dx, word ptr [0x5fc] */
    TR(0x02f0b); PUSH(0x195e); goto L04d13; /* 015b:195b call 0x4d13 */
L02f0e:
    TR(0x02f0e); CYC(12); if (CF) goto L02f14; /* 015b:195e jb 0x2f14 */
L02f10:
    TR(0x02f10); CYC(16); { uint16_t t_ = RW(DS_, 0x5fe); WW(DS_, 0x5fe, CX); CX = t_; } /* 015b:1960 xchg word ptr [0x5fe], cx */
L02f14:
    TR(0x02f14); CYC(31); AX++; /* 015b:1964 inc ax */
    TR(0x02f15); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 015b:1965 xchg si, ax */
    TR(0x02f16); PUSH(0x1969); goto L04d1e; /* 015b:1966 call 0x4d1e */
L02f19:
    TR(0x02f19); CYC(12); if (CF) goto L02f1f; /* 015b:1969 jb 0x2f1f */
L02f1b:
    TR(0x02f1b); CYC(16); { uint16_t t_ = RW(DS_, 0x600); WW(DS_, 0x600, DX); DX = t_; } /* 015b:196b xchg word ptr [0x600], dx */
L02f1f:
    TR(0x02f1f); CYC(31); AX++; /* 015b:196f inc ax */
    TR(0x02f20); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:1970 xchg di, ax */
    TR(0x02f21); PUSH(0x1974); goto L03e51; /* 015b:1971 call 0x3e51 */
L02f24:
    TR(0x02f24); CYC(340); AL = RB(DS_, 0x87); /* 015b:1974 mov al, byte ptr [0x87] */
    TR(0x02f27); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:1977 cwde  */
    TR(0x02f28); { uint32_t p_ = (uint32_t)AX * SI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1978 mul si */
    TR(0x02f2a); BP = AX; /* 015b:197a mov bp, ax */
    TR(0x02f2c); AX += 0x7; /* 015b:197c add ax, 7 */
    TR(0x02f2f); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f; AX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:197f sar ax, 1 */
    TR(0x02f31); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f; AX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:1981 sar ax, 1 */
    TR(0x02f33); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f; AX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:1983 sar ax, 1 */
    TR(0x02f35); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } CF = OF = (DX != 0); /* 015b:1985 mul di */
    TR(0x02f37); if (CF) goto L02f59; /* 015b:1987 jb 0x2f59 */
L02f39:
    TR(0x02f39); CYC(44); AX += 0x4; /* 015b:1989 add ax, 4 */
    TR(0x02f3c); DX = POP(); /* 015b:198c pop dx */
    TR(0x02f3d); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1); } /* 015b:198d cmp ax, dx */
    TR(0x02f3f); if (!CF && !ZF) goto L02f59; /* 015b:198f ja 0x2f59 */
L02f41:
    TR(0x02f41); CYC(83); BX = POP(); /* 015b:1991 pop bx */
    TR(0x02f42); WW(DS_, BX, BP); /* 015b:1992 mov word ptr [bx], bp */
    TR(0x02f44); WW(DS_, (uint16_t)(BX + 0x2), DI); /* 015b:1994 mov word ptr [bx + 2], di */
    TR(0x02f47); CX = BP; /* 015b:1997 mov cx, bp */
    TR(0x02f49); CF = 0; /* 015b:1999 clc  */
    TR(0x02f4a); PUSH(0x199d); goto L03f80; /* 015b:199a call 0x3f80 */
L02f4d:
    TR(0x02f4d); CYC(38); PUSH(DI); /* 015b:199d push di */
    TR(0x02f4e); PUSH(0x19a1); goto L03fd3; /* 015b:199e call 0x3fd3 */
L02f51:
    TR(0x02f51); CYC(23); PUSH(0x19a4); goto L03dd4; /* 015b:19a1 call 0x3dd4 */
L02f54:
    TR(0x02f54); CYC(28); DI = POP(); /* 015b:19a4 pop di */
    TR(0x02f55); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:19a5 dec di */
    TR(0x02f56); if (!ZF) goto L02f4d; /* 015b:19a6 jne 0x2f4d */
L02f58:
    TR(0x02f58); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:19a8 ret  */
L02f59:
    TR(0x02f59); CYC(15); goto L02635; /* 015b:19a9 jmp 0x2635 */

/* ---- f_015b_19ac */
L02f5c:
    TR(0x02f5c); CYC(23); PUSH(0x19af); goto L04e82; /* 015b:19ac call 0x4e82 */
L02f5f:
    TR(0x02f5f); CYC(23); PUSH(0x19b2); goto L04cf6; /* 015b:19af call 0x4cf6 */
L02f62:
    TR(0x02f62); CYC(15); goto L03e51; /* 015b:19b2 jmp 0x3e51 */

/* ---- f_015b_19b5 */
L02f65:
    TR(0x02f65); CYC(23); PUSH(0x19b8); goto L04e82; /* 015b:19b5 call 0x4e82 */
L02f68:
    TR(0x02f68); CYC(48); PUSH(BX); /* 015b:19b8 push bx */
    TR(0x02f69); PUSH(DX); /* 015b:19b9 push dx */
    TR(0x02f6a); CX = RW(DS_, 0x5fa); /* 015b:19ba mov cx, word ptr [0x5fa] */
L02f6e:
    TR(0x02f6e); CYC(33); SI = RW(DS_, BX); /* 015b:19be mov si, word ptr [bx] */
    TR(0x02f70); PUSH(SI); /* 015b:19c0 push si */
L02f71:
    TR(0x02f71); CYC(36); /* 015b:19c1 cmp byte ptr [0x87], 1 */
    TR(0x02f76); if (RB(DS_, 0x87) == 0x1) goto L02f7a; /* 015b:19c6 je 0x2f7a */
L02f78:
    TR(0x02f78); CYC(8); { uint16_t a_ = SI; unsigned n_ = 1 & 0x1f; SI = (uint16_t)((int16_t)a_ >> n_); } /* 015b:19c8 sar si, 1 */
L02f7a:
    TR(0x02f7a); CYC(8); CX += SI; /* 015b:19ca add cx, si */
L02f7c:
    TR(0x02f7c); CYC(75); CX--; /* 015b:19cc dec cx */
    TR(0x02f7d); DX = RW(DS_, 0x5fc); /* 015b:19cd mov dx, word ptr [0x5fc] */
    TR(0x02f81); DI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:19d1 mov di, word ptr [bx + 2] */
    TR(0x02f84); DX += DI; /* 015b:19d4 add dx, di */
    TR(0x02f86); DX--; /* 015b:19d6 dec dx */
    TR(0x02f87); PUSH(0x19da); goto L03ebb; /* 015b:19d7 call 0x3ebb */
L02f8a:
    TR(0x02f8a); CYC(12); if (!CF) goto L02fa1; /* 015b:19da jae 0x2fa1 */
L02f8c:
    TR(0x02f8c); CYC(12); CX = POP(); /* 015b:19dc pop cx */
L02f8d:
    TR(0x02f8d); CYC(12); AX = POP(); /* 015b:19dd pop ax */
L02f8e:
    TR(0x02f8e); CYC(8); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1); } /* 015b:19de inc al */
L02f90:
    TR(0x02f90); CYC(39); BX = POP(); /* 015b:19e0 pop bx */
    TR(0x02f91); CF = 1; /* 015b:19e1 stc  */
    TR(0x02f92); PUSH(0x19e5); goto L03f80; /* 015b:19e2 call 0x3f80 */
L02f95:
    TR(0x02f95); CYC(15); PUSH(DI); /* 015b:19e5 push di */
L02f96:
    TR(0x02f96); CYC(23); PUSH(0x19e9); goto L0404c; /* 015b:19e6 call 0x404c */
L02f99:
    TR(0x02f99); CYC(23); PUSH(0x19ec); goto L03dd4; /* 015b:19e9 call 0x3dd4 */
L02f9c:
    TR(0x02f9c); CYC(12); DI = POP(); /* 015b:19ec pop di */
L02f9d:
    TR(0x02f9d); CYC(4); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:19ed dec di */
L02f9e:
    TR(0x02f9e); CYC(12); if (!ZF) goto L02f95; /* 015b:19ee jne 0x2f95 */
L02fa0:
    TR(0x02fa0); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:19f0 ret  */
L02fa1:
    TR(0x02fa1); CYC(15); goto L02635; /* 015b:19f1 jmp 0x2635 */

/* ---- f_015b_1a03 */
L02fb3:
    TR(0x02fb3); CYC(23); PUSH(0x1a06); goto L04e82; /* 015b:1a03 call 0x4e82 */
L02fb6:
    TR(0x02fb6); CYC(15); goto L04cf6; /* 015b:1a06 jmp 0x4cf6 */

/* ---- f_015b_1a09 */
L02fb9:
    TR(0x02fb9); CYC(23); PUSH(0x1a0c); goto L04e82; /* 015b:1a09 call 0x4e82 */
L02fbc:
    TR(0x02fbc); CYC(23); PUSH(0x1a0f); goto L04d29; /* 015b:1a0c call 0x4d29 */
L02fbf:
    TR(0x02fbf); CYC(15); goto L041c8; /* 015b:1a0f jmp 0x41c8 */

/* ---- f_015b_1a91 */
L03041:
    TR(0x03041); CYC(23); PUSH(0x1a94); goto L04e82; /* 015b:1a91 call 0x4e82 */
L03044:
    TR(0x03044); CYC(36); AX = 0x3; /* 015b:1a94 mov ax, 3 */
    TR(0x03047); /* 015b:1a97 cmp cx, -1 */
    TR(0x0304a); if (CX == 0xffff) goto L0304d; /* 015b:1a9a je 0x304d */
L0304c:
    TR(0x0304c); CYC(4); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1a9c xchg cx, ax */
L0304d:
    TR(0x0304d); CYC(23); PUSH(0x1aa0); goto L03e9e; /* 015b:1a9d call 0x3e9e */
L03050:
    TR(0x03050); CYC(12); if (CF) goto L0305e; /* 015b:1aa0 jb 0x305e */
L03052:
    TR(0x03052); CYC(23); PUSH(0x1aa5); goto L04cf6; /* 015b:1aa2 call 0x4cf6 */
L03055:
    TR(0x03055); CYC(12); if (!CF) goto L0305d; /* 015b:1aa5 jae 0x305d */
L03057:
    TR(0x03057); CYC(23); PUSH(0x1aaa); goto L03e51; /* 015b:1aa7 call 0x3e51 */
L0305a:
    TR(0x0305a); CYC(23); PUSH(0x1aad); goto L03e35; /* 015b:1aaa call 0x3e35 */
L0305d:
    TR(0x0305d); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1aad ret  */
L0305e:
    TR(0x0305e); CYC(15); goto L02635; /* 015b:1aae jmp 0x2635 */

/* ---- f_015b_1ad0 */
L03080:
    TR(0x03080); CYC(23); PUSH(0x1ad3); goto L04e82; /* 015b:1ad0 call 0x4e82 */
L03083:
    TR(0x03083); CYC(15); goto L03094; /* 015b:1ad3 jmp 0x3094 */
L03094:
    TR(0x03094); CYC(582); AX = RW(DS_, 0xd0); /* 015b:1ae4 mov ax, word ptr [0xd0] */
    TR(0x03097); CX = RW(DS_, 0xc8); /* 015b:1ae7 mov cx, word ptr [0xc8] */
    TR(0x0309b); { uint32_t p_ = (uint32_t)AX * CX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1aeb mul cx */
    TR(0x0309d); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:1aed xchg di, ax */
    TR(0x0309e); BX = DX; /* 015b:1aee mov bx, dx */
    TR(0x030a0); AX = RW(DS_, 0xd2); /* 015b:1af0 mov ax, word ptr [0xd2] */
    TR(0x030a3); { uint32_t p_ = (uint32_t)AX * CX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1af3 mul cx */
    TR(0x030a5); BX += AX; /* 015b:1af5 add bx, ax */
    TR(0x030a7); AX = RW(DS_, 0xca); /* 015b:1af7 mov ax, word ptr [0xca] */
    TR(0x030aa); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0xd0); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1afa mul word ptr [0xd0] */
    TR(0x030ae); BX += AX; /* 015b:1afe add bx, ax */
    TR(0x030b0); { uint16_t a_ = DI, b_ = RW(DS_, 0xcc); unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:1b00 add di, word ptr [0xcc] */
    TR(0x030b4); { uint8_t a_ = BL, b_ = RB(DS_, 0xce); unsigned r_ = (unsigned)a_ + b_ + CF;   BL = (uint8_t)r_; } /* 015b:1b04 adc bl, byte ptr [0xce] */
    TR(0x030b8); BH = 0; /* 015b:1b08 xor bh, bh */
    TR(0x030ba); DX = DI; /* 015b:1b0a mov dx, di */
    TR(0x030bc); WW(DS_, 0xd0, DX); /* 015b:1b0c mov word ptr [0xd0], dx */
L030c0:
    TR(0x030c0); CYC(45); WW(DS_, 0xd2, BX); /* 015b:1b10 mov word ptr [0xd2], bx */
    TR(0x030c4); AX = 0x8800; /* 015b:1b14 mov ax, 0x8800 */
    TR(0x030c7); goto L02924; /* 015b:1b17 jmp 0x2924 */

/* ---- f_015b_1b5c */
L0310c:
    TR(0x0310c); CYC(60); WW(DS_, 0x61a, SP); /* 015b:1b5c mov word ptr [0x61a], sp */
    TR(0x03110); PUSH(AX); /* 015b:1b60 push ax */
    TR(0x03111); AX = 0x1b67; /* 015b:1b61 mov ax, 0x1b67 */
    TR(0x03114); goto L03c46; /* 015b:1b64 jmp 0x3c46 */
L03142:
    TR(0x03142); CYC(12); if (!CF) goto L03194; /* 015b:1b92 jae 0x3194 */
L03144:
    TR(0x03144); CYC(24); /* 015b:1b94 cmp dl, 0x41 */
    TR(0x03147); if (DL >= 0x41) goto L03194; /* 015b:1b97 jae 0x3194 */
L03149:
    TR(0x03149); CYC(20); { uint8_t a_ = DL, b_ = DL; unsigned r_ = (unsigned)(a_ | b_);   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:1b99 or dl, dl */
    TR(0x0314b); if (ZF) goto L03194; /* 015b:1b9b je 0x3194 */
L0314d:
    TR(0x0314d); CYC(36); WB(DS_, 0x8d, DL); /* 015b:1b9d mov byte ptr [0x8d], dl */
    TR(0x03151); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1ba1 ret  */
L03152:
    TR(0x03152); CYC(24); { uint8_t a_ = DL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1ba2 cmp dl, 0x20 */
    TR(0x03155); if (CF) goto L03194; /* 015b:1ba5 jb 0x3194 */
L03157:
    TR(0x03157); CYC(36); WB(DS_, 0x8c, DL); /* 015b:1ba7 mov byte ptr [0x8c], dl */
    TR(0x0315b); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1bab ret  */
L0316c:
    TR(0x0316c); CYC(12); if (!CF) goto L03194; /* 015b:1bbc jae 0x3194 */
L0316e:
    TR(0x0316e); CYC(24); { uint8_t a_ = DL, b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1bbe cmp dl, 7 */
    TR(0x03171); if (!CF) goto L03194; /* 015b:1bc1 jae 0x3194 */
L03173:
    TR(0x03173); CYC(36); WB(DS_, 0x8b, DL); /* 015b:1bc3 mov byte ptr [0x8b], dl */
    TR(0x03177); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1bc7 ret  */
L03194:
    TR(0x03194); CYC(15); goto L02635; /* 015b:1be4 jmp 0x2635 */
L03197:
    TR(0x03197); CYC(43); CL -= 0x40; /* 015b:1be7 sub cl, 0x40 */
    TR(0x0319a); CL += CL; /* 015b:1bea add cl, cl */
    TR(0x0319c); PUSH(0x1bef); goto L03cc8; /* 015b:1bec call 0x3cc8 */
L0319f:
    TR(0x0319f); CYC(12); if (ZF) goto L031b4; /* 015b:1bef je 0x31b4 */
L031a1:
    TR(0x031a1); CYC(20); /* 015b:1bf1 cmp al, 0x23 */
    TR(0x031a3); if (AL == 0x23) goto L031b6; /* 015b:1bf3 je 0x31b6 */
L031a5:
    TR(0x031a5); CYC(20); /* 015b:1bf5 cmp al, 0x2b */
    TR(0x031a7); if (AL == 0x2b) goto L031b6; /* 015b:1bf7 je 0x31b6 */
L031a9:
    TR(0x031a9); CYC(20); { uint8_t a_ = AL, b_ = 0x2d; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:1bf9 cmp al, 0x2d */
    TR(0x031ab); if (ZF) goto L031b2; /* 015b:1bfb je 0x31b2 */
L031ad:
    TR(0x031ad); CYC(23); PUSH(0x1c00); goto L03cee; /* 015b:1bfd call 0x3cee */
L031b0:
    TR(0x031b0); CYC(15); goto L031b4; /* 015b:1c00 jmp 0x31b4 */
L031b2:
    TR(0x031b2); CYC(8); CL--; /* 015b:1c02 dec cl */
L031b4:
    TR(0x031b4); CYC(8); CL--; /* 015b:1c04 dec cl */
L031b6:
    TR(0x031b6); CYC(48); AL = CL; /* 015b:1c06 mov al, cl */
    TR(0x031b8); BX = 0x1cef; /* 015b:1c08 mov bx, 0x1cef */
    TR(0x031bb); AL = RB(CS_, (uint16_t)(BX + AL)); /* 015b:1c0b xlatb  */
    TR(0x031bd); AL |= AL; /* 015b:1c0d or al, al */
    TR(0x031bf); if ((int8_t)AL < 0) goto L03194; /* 015b:1c0f js 0x3194 */
L031c1:
    TR(0x031c1); CYC(97); DH = RB(DS_, 0x8b); /* 015b:1c11 mov dh, byte ptr [0x8b] */
    TR(0x031c5); PUSH(AX); /* 015b:1c15 push ax */
    TR(0x031c6); PUSH(DX); /* 015b:1c16 push dx */
    TR(0x031c7); AL = RB(DS_, 0x8d); /* 015b:1c17 mov al, byte ptr [0x8d] */
    TR(0x031ca); WB(DS_, 0x8e, AL); /* 015b:1c1a mov byte ptr [0x8e], al */
    TR(0x031cd); PUSH(0x1c20); goto L03cc8; /* 015b:1c1d call 0x3cc8 */
L031d0:
    TR(0x031d0); CYC(12); if (ZF) goto L031e2; /* 015b:1c20 je 0x31e2 */
L031d2:
    TR(0x031d2); CYC(23); PUSH(0x1c25); goto L03d0f; /* 015b:1c22 call 0x3d0f */
L031d5:
    TR(0x031d5); CYC(24); /* 015b:1c25 cmp dl, 0x41 */
    TR(0x031d8); if (DL >= 0x41) goto L03194; /* 015b:1c28 jae 0x3194 */
L031da:
    TR(0x031da); CYC(20); DL |= DL; /* 015b:1c2a or dl, dl */
    TR(0x031dc); if ((uint8_t)DL == 0) goto L031e2; /* 015b:1c2c je 0x31e2 */
L031de:
    TR(0x031de); CYC(16); WB(DS_, 0x8e, DL); /* 015b:1c2e mov byte ptr [0x8e], dl */
L031e2:
    TR(0x031e2); CYC(56); DX = POP(); /* 015b:1c32 pop dx */
    TR(0x031e3); AX = POP(); /* 015b:1c33 pop ax */
    TR(0x031e4); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:1c34 cwde  */
    TR(0x031e5); BX = AX; /* 015b:1c35 mov bx, ax */
    TR(0x031e7); BX |= BX; /* 015b:1c37 or bx, bx */
    TR(0x031e9); if ((uint16_t)BX == 0) goto L031f9; /* 015b:1c39 je 0x31f9 */
L031eb:
    TR(0x031eb); CYC(60); BX = RW(CS_, (uint16_t)(BX + 0x1cfc)); /* 015b:1c3b mov bx, word ptr cs:[bx + 0x1cfc] */
    TR(0x031f0); CL = 0x6; /* 015b:1c40 mov cl, 6 */
    TR(0x031f2); { uint8_t a_ = CL, b_ = DH; unsigned r_ = (unsigned)a_ - b_;   CL = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:1c42 sub cl, dh */
    TR(0x031f4); { uint16_t a_ = BX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:1c44 shr bx, cl */
    TR(0x031f6); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:1c46 adc bx, 0 */
L031f9:
    TR(0x031f9); CYC(354); CX = BX; /* 015b:1c49 mov cx, bx */
    TR(0x031fb); DL = RB(DS_, 0x8e); /* 015b:1c4b mov dl, byte ptr [0x8e] */
    TR(0x031ff); AL = RB(DS_, 0x8c); /* 015b:1c4f mov al, byte ptr [0x8c] */
    TR(0x03202); AX = (uint16_t)(AL * DL); /* 015b:1c52 mul dl */
    TR(0x03204); PUSH(CX); /* 015b:1c54 push cx */
    TR(0x03205); CX = AX; /* 015b:1c55 mov cx, ax */
    TR(0x03207); DX = 0x2; /* 015b:1c57 mov dx, 2 */
    TR(0x0320a); AX = 0x2200; /* 015b:1c5a mov ax, 0x2200 */
    TR(0x0320d); { uint16_t d_ = CX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x0320d, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:1c5d div cx */
    TR(0x0320f); CX = POP(); /* 015b:1c5f pop cx */
    TR(0x03210); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1c60 or ax, ax */
    TR(0x03212); if (ZF) goto L0326b; /* 015b:1c62 je 0x326b */
L03214:
    TR(0x03214); CYC(15); PUSH(CX); /* 015b:1c64 push cx */
L03215:
    TR(0x03215); CYC(38); PUSH(AX); /* 015b:1c65 push ax */
    TR(0x03216); PUSH(0x1c69); goto L03cc8; /* 015b:1c66 call 0x3cc8 */
L03219:
    TR(0x03219); CYC(12); if (ZF) goto L03233; /* 015b:1c69 je 0x3233 */
L0321b:
    TR(0x0321b); CYC(20); { uint8_t a_ = AL, b_ = 0x2e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:1c6b cmp al, 0x2e */
    TR(0x0321d); if (!ZF) goto L03230; /* 015b:1c6d jne 0x3230 */
    TR(0x0321f); CYC(193); AX = POP(); /* 015b:1c6f pop ax */
    TR(0x03220); CX = 0x3; /* 015b:1c70 mov cx, 3 */
    TR(0x03223); { uint32_t p_ = (uint32_t)AX * CX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1c73 mul cx */
    TR(0x03225); AX >>= 1; /* 015b:1c75 shr ax, 1 */
    TR(0x03227); DX >>= 1; /* 015b:1c77 shr dx, 1 */
    TR(0x03229); DX |= DX; /* 015b:1c79 or dx, dx */
    TR(0x0322b); if ((uint16_t)DX == 0) goto L03215; /* 015b:1c7b je 0x3215 */
    TR(0x0322d); CYC(15); goto L02635; /* 015b:1c7d jmp 0x2635 */
L03230:
    TR(0x03230); CYC(23); PUSH(0x1c83); goto L03cee; /* 015b:1c80 call 0x3cee */
L03233:
    TR(0x03233); CYC(44); AX = POP(); /* 015b:1c83 pop ax */
    TR(0x03234); CX = POP(); /* 015b:1c84 pop cx */
    TR(0x03235); CX |= CX; /* 015b:1c85 or cx, cx */
    TR(0x03237); if ((uint16_t)CX == 0) goto L0326c; /* 015b:1c87 je 0x326c */
L03239:
    TR(0x03239); CYC(36); /* 015b:1c89 cmp byte ptr [0x8f], 1 */
    TR(0x0323e); if (RB(DS_, 0x8f) == 0x1) goto L0326c; /* 015b:1c8e je 0x326c */
L03240:
    TR(0x03240); CYC(82); PUSH(AX); /* 015b:1c90 push ax */
    TR(0x03241); PUSH(CX); /* 015b:1c91 push cx */
    TR(0x03242); CL = RB(DS_, 0x8f); /* 015b:1c92 mov cl, byte ptr [0x8f] */
    TR(0x03246); BX = 0x3; /* 015b:1c96 mov bx, 3 */
    TR(0x03249); /* 015b:1c99 cmp cl, 2 */
    TR(0x0324c); if (CL == 0x2) goto L03251; /* 015b:1c9c je 0x3251 */
L0324e:
    TR(0x0324e); CYC(12); BX = 0x7; /* 015b:1c9e mov bx, 7 */
L03251:
    TR(0x03251); CYC(165); { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:1ca1 mul bx */
    TR(0x03253); AX >>= (CL & 0x1f); /* 015b:1ca3 shr ax, cl */
    TR(0x03255); AX |= AX; /* 015b:1ca5 or ax, ax */
    TR(0x03257); if ((uint16_t)AX != 0) goto L0325a; /* 015b:1ca7 jne 0x325a */
    TR(0x03259); CYC(4); AX++; /* 015b:1ca9 inc ax */
L0325a:
    TR(0x0325a); CYC(35); CX = POP(); /* 015b:1caa pop cx */
    TR(0x0325b); PUSH(0x1cae); goto L0326c; /* 015b:1cab call 0x326c */
L0325e:
    TR(0x0325e); CYC(68); AX = POP(); /* 015b:1cae pop ax */
    TR(0x0325f); CL = RB(DS_, 0x8f); /* 015b:1caf mov cl, byte ptr [0x8f] */
    TR(0x03263); AX >>= (CL & 0x1f); /* 015b:1cb3 shr ax, cl */
    TR(0x03265); CX = 0; /* 015b:1cb5 xor cx, cx */
    TR(0x03267); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1cb7 or ax, ax */
    TR(0x03269); if (!ZF) goto L0326c; /* 015b:1cb9 jne 0x326c */
L0326b:
    TR(0x0326b); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1cbb ret  */

/* ---- f_015b_1cbc */
L0326c:
    TR(0x0326c); CYC(23); DX = AX; /* 015b:1cbc mov dx, ax */
    TR(0x0326e); goto L01c19; /* 015b:1cbe jmp 0x1c19 */
L03271:
    TR(0x03271); CYC(15); goto L02635; /* 015b:1cc1 jmp 0x2635 */
L03274:
    TR(0x03274); CYC(23); PUSH(0x1cc7); goto L03cc2; /* 015b:1cc4 call 0x3cc2 */
L03277:
    TR(0x03277); CYC(28); CL = 0x1; /* 015b:1cc7 mov cl, 1 */
    TR(0x03279); { uint8_t a_ = AL, b_ = 0x4c; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1cc9 cmp al, 0x4c */
    TR(0x0327b); if (ZF) goto L0329a; /* 015b:1ccb je 0x329a */
L0327d:
    TR(0x0327d); CYC(28); CL++; /* 015b:1ccd inc cl */
    TR(0x0327f); { uint8_t a_ = AL, b_ = 0x53; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1ccf cmp al, 0x53 */
    TR(0x03281); if (ZF) goto L0329a; /* 015b:1cd1 je 0x329a */
L03283:
    TR(0x03283); CYC(28); CL++; /* 015b:1cd3 inc cl */
    TR(0x03285); { uint8_t a_ = AL, b_ = 0x4e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1cd5 cmp al, 0x4e */
    TR(0x03287); if (ZF) goto L0329a; /* 015b:1cd7 je 0x329a */
L03289:
    TR(0x03289); CYC(28); CL = 0; /* 015b:1cd9 xor cl, cl */
    TR(0x0328b); { uint8_t a_ = AL, b_ = 0x46; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1cdb cmp al, 0x46 */
    TR(0x0328d); if (ZF) goto L03295; /* 015b:1cdd je 0x3295 */
L0328f:
    TR(0x0328f); CYC(28); CL--; /* 015b:1cdf dec cl */
    TR(0x03291); { uint8_t a_ = AL, b_ = 0x42; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1ce1 cmp al, 0x42 */
    TR(0x03293); if (!ZF) goto L03271; /* 015b:1ce3 jne 0x3271 */
L03295:
    TR(0x03295); CYC(36); WB(DS_, 0x40, CL); /* 015b:1ce5 mov byte ptr [0x40], cl */
    TR(0x03299); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1ce9 ret  */
L0329a:
    TR(0x0329a); CYC(36); WB(DS_, 0x8f, CL); /* 015b:1cea mov byte ptr [0x8f], cl */
    TR(0x0329e); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1cee ret  */

/* ---- f_015b_1d16 */
L032c6:
    TR(0x032c6); CYC(23); PUSH(0x1d19); goto L04e82; /* 015b:1d16 call 0x4e82 */
L032c9:
    TR(0x032c9); CYC(27); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:1d19 xchg bp, ax */
    TR(0x032ca); PUSH(0x1d1d); goto L04d29; /* 015b:1d1a call 0x4d29 */
L032cd:
    TR(0x032cd); CYC(35); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:1d1d xchg bp, ax */
    TR(0x032ce); BP = CX; /* 015b:1d1e mov bp, cx */
    TR(0x032d0); PUSH(0x1d23); goto L040c9; /* 015b:1d20 call 0x40c9 */
L032d3:
    TR(0x032d3); CYC(12); if (CF) goto L0331f; /* 015b:1d23 jb 0x331f */
L032d5:
    TR(0x032d5); CYC(31); CX = BP; /* 015b:1d25 mov cx, bp */
    TR(0x032d7); PUSH(0x1d2a); goto L03e51; /* 015b:1d27 call 0x3e51 */
L032da:
    TR(0x032da); CYC(58); SI = RW(DS_, 0x692); /* 015b:1d2a mov si, word ptr [0x692] */
    TR(0x032de); LODSW(DS_); /* 015b:1d2e lodsw ax, word ptr [si] */
    TR(0x032df); /* 015b:1d2f cmp ax, 0x1000 */
    TR(0x032e2); if (AX >= 0x1000) goto L032ec; /* 015b:1d32 jae 0x32ec */
    TR(0x032e4); CYC(23); PUSH(0x1d37); goto L044ff; /* 015b:1d34 call 0x44ff */
L032e7:
    TR(0x032e7); CYC(34); SI = RW(DS_, 0x692); /* 015b:1d37 mov si, word ptr [0x692] */
    TR(0x032eb); LODSW(DS_); /* 015b:1d3b lodsw ax, word ptr [si] */
L032ec:
    TR(0x032ec); CYC(155); AX--; /* 015b:1d3c dec ax */
    TR(0x032ed); WW(DS_, 0x64b, AX); /* 015b:1d3d mov word ptr [0x64b], ax */
    TR(0x032f0); WW(DS_, 0x647, SI); /* 015b:1d40 mov word ptr [0x647], si */
    TR(0x032f4); WW(DS_, 0x645, SI); /* 015b:1d44 mov word ptr [0x645], si */
    TR(0x032f8); AX += SI; /* 015b:1d48 add ax, si */
    TR(0x032fa); AX -= 0x5; /* 015b:1d4a sub ax, 5 */
    TR(0x032fd); WW(DS_, 0x649, AX); /* 015b:1d4d mov word ptr [0x649], ax */
    TR(0x03300); WW(DS_, 0x643, 0x0); /* 015b:1d50 mov word ptr [0x643], 0 */
    TR(0x03306); DX = 0x1; /* 015b:1d56 mov dx, 1 */
    TR(0x03309); PUSH(0x1d5c); goto L0343b; /* 015b:1d59 call 0x343b */
L0330c:
    TR(0x0330c); CYC(12); if (ZF) goto L0331e; /* 015b:1d5c je 0x331e */
L0330e:
    TR(0x0330e); CYC(38); PUSH(BX); /* 015b:1d5e push bx */
    TR(0x0330f); PUSH(0x1d62); goto L0341c; /* 015b:1d5f call 0x341c */
L03312:
    TR(0x03312); CYC(51); DX = POP(); /* 015b:1d62 pop dx */
    TR(0x03313); DX += BX; /* 015b:1d63 add dx, bx */
    TR(0x03315); AL = 0x40; /* 015b:1d65 mov al, 0x40 */
    TR(0x03317); PUSH(0x1d6a); goto L033e2; /* 015b:1d67 call 0x33e2 */
L0331a:
    TR(0x0331a); CYC(23); AL = 0xc0; /* 015b:1d6a mov al, 0xc0 */
    TR(0x0331c); goto L0332d; /* 015b:1d6c jmp 0x332d */
L0331e:
    TR(0x0331e); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1d6e ret  */
L0331f:
    TR(0x0331f); CYC(15); goto L02635; /* 015b:1d6f jmp 0x2635 */
L03322:
    TR(0x03322); CYC(23); PUSH(0x1d75); goto L033bc; /* 015b:1d72 call 0x33bc */
L03325:
    TR(0x03325); CYC(34); WW(DS_, 0x685, BX); /* 015b:1d75 mov word ptr [0x685], bx */
    TR(0x03329); WB(DS_, 0x683, CL); /* 015b:1d79 mov byte ptr [0x683], cl */
L0332d:
    TR(0x0332d); CYC(34); WB(DS_, 0x640, AL); /* 015b:1d7d mov byte ptr [0x640], al */
    TR(0x03330); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:1d80 or al, al */
    TR(0x03332); if (ZF) goto L0331e; /* 015b:1d82 je 0x331e */
L03334:
    TR(0x03334); CYC(12); if (!SF) goto L0333b; /* 015b:1d84 jns 0x333b */
L03336:
    TR(0x03336); CYC(23); PUSH(0x1d89); goto L03da8; /* 015b:1d86 call 0x3da8 */
L03339:
    TR(0x03339); CYC(15); goto L0333e; /* 015b:1d89 jmp 0x333e */
L0333b:
    TR(0x0333b); CYC(23); PUSH(0x1d8e); goto L03dc9; /* 015b:1d8b call 0x3dc9 */
L0333e:
    TR(0x0333e); CYC(12); if (CF) goto L03322; /* 015b:1d8e jb 0x3322 */
L03340:
    TR(0x03340); CYC(23); PUSH(0x1d93); goto L0343b; /* 015b:1d90 call 0x343b */
L03343:
    TR(0x03343); CYC(12); if (ZF) goto L03322; /* 015b:1d93 je 0x3322 */
L03345:
    TR(0x03345); CYC(23); PUSH(0x1d98); goto L0341c; /* 015b:1d95 call 0x341c */
L03348:
    TR(0x03348); CYC(28); DX = BX; /* 015b:1d98 mov dx, bx */
    TR(0x0334a); AL |= AL; /* 015b:1d9a or al, al */
    TR(0x0334c); if ((uint8_t)AL == 0) goto L0335b; /* 015b:1d9c je 0x335b */
L0334e:
    TR(0x0334e); CYC(24); /* 015b:1d9e cmp bx, 1 */
    TR(0x03351); if ((int16_t)BX <= (int16_t)0x1) goto L0335b; /* 015b:1da1 jle 0x335b */
L03353:
    TR(0x03353); CYC(45); AL = RB(DS_, 0x640); /* 015b:1da3 mov al, byte ptr [0x640] */
    TR(0x03356); AL = (uint8_t)(0u - AL); /* 015b:1da6 neg al */
    TR(0x03358); PUSH(0x1dab); goto L033e2; /* 015b:1da8 call 0x33e2 */
L0335b:
    TR(0x0335b); CYC(59); DX += RW(DS_, 0x63c); /* 015b:1dab add dx, word ptr [0x63c] */
    TR(0x0335f); AL = RB(DS_, 0x641); /* 015b:1daf mov al, byte ptr [0x641] */
    TR(0x03362); AL |= RB(DS_, 0x642); /* 015b:1db2 or al, byte ptr [0x642] */
    TR(0x03366); if ((uint8_t)AL == 0) goto L0336e; /* 015b:1db6 je 0x336e */
L03368:
    TR(0x03368); CYC(37); AL = RB(DS_, 0x640); /* 015b:1db8 mov al, byte ptr [0x640] */
    TR(0x0336b); PUSH(0x1dbe); goto L033e2; /* 015b:1dbb call 0x33e2 */
L0336e:
    TR(0x0336e); CYC(64); AX = RW(DS_, 0x687); /* 015b:1dbe mov ax, word ptr [0x687] */
    TR(0x03371); WW(DS_, 0x685, AX); /* 015b:1dc1 mov word ptr [0x685], ax */
    TR(0x03374); AL = RB(DS_, 0x684); /* 015b:1dc4 mov al, byte ptr [0x684] */
    TR(0x03377); WB(DS_, 0x683, AL); /* 015b:1dc7 mov byte ptr [0x683], al */
L0337a:
    TR(0x0337a); CYC(47); AX = RW(DS_, 0x63e); /* 015b:1dca mov ax, word ptr [0x63e] */
    TR(0x0337d); { uint16_t a_ = AX, b_ = RW(DS_, 0x63c); unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:1dcd sub ax, word ptr [0x63c] */
    TR(0x03381); if (ZF) goto L03322; /* 015b:1dd1 je 0x3322 */
L03383:
    TR(0x03383); CYC(12); if (CF) goto L033a1; /* 015b:1dd3 jb 0x33a1 */
L03385:
    TR(0x03385); CYC(27); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:1dd5 xchg dx, ax */
    TR(0x03386); PUSH(0x1dd9); goto L0343b; /* 015b:1dd6 call 0x343b */
L03389:
    TR(0x03389); CYC(12); if (ZF) goto L03322; /* 015b:1dd9 je 0x3322 */
L0338b:
    TR(0x0338b); CYC(20); AL |= AL; /* 015b:1ddb or al, al */
    TR(0x0338d); if ((uint8_t)AL == 0) goto L0337a; /* 015b:1ddd je 0x337a */
L0338f:
    TR(0x0338f); CYC(79); DX = BX; /* 015b:1ddf mov dx, bx */
    TR(0x03391); BX = RW(DS_, 0x687); /* 015b:1de1 mov bx, word ptr [0x687] */
    TR(0x03395); CL = RB(DS_, 0x684); /* 015b:1de5 mov cl, byte ptr [0x684] */
    TR(0x03399); AL = RB(DS_, 0x640); /* 015b:1de9 mov al, byte ptr [0x640] */
    TR(0x0339c); PUSH(0x1def); goto L033ea; /* 015b:1dec call 0x33ea */
L0339f:
    TR(0x0339f); CYC(15); goto L0337a; /* 015b:1def jmp 0x337a */
L033a1:
    TR(0x033a1); CYC(32); AX = (uint16_t)(0u - AX); /* 015b:1df1 neg ax */
    TR(0x033a3); { uint16_t a_ = AX, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1df3 cmp ax, 1 */
    TR(0x033a6); if (ZF || SF != OF) goto L033b9; /* 015b:1df6 jle 0x33b9 */
    TR(0x033a8); CYC(16); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1df8 dec ax */
    TR(0x033a9); CX = AX; /* 015b:1df9 mov cx, ax */
    TR(0x033ab); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:1dfb xchg dx, ax */
L033ac:
    TR(0x033ac); CYC(23); PUSH(0x1dff); goto L03dfe; /* 015b:1dfc call 0x3dfe */
L033af:
    TR(0x033af); CYC(17); if (--CX) goto L033ac; /* 015b:1dff loop 0x33ac */
    TR(0x033b1); CYC(45); AL = RB(DS_, 0x640); /* 015b:1e01 mov al, byte ptr [0x640] */
    TR(0x033b4); AL = (uint8_t)(0u - AL); /* 015b:1e04 neg al */
    TR(0x033b6); PUSH(0x1e09); goto L033e2; /* 015b:1e06 call 0x33e2 */
L033b9:
    TR(0x033b9); CYC(15); goto L03322; /* 015b:1e09 jmp 0x3322 */

/* ---- f_015b_1e0c */
L033bc:
    TR(0x033bc); CYC(48); AL = 0; /* 015b:1e0c xor al, al */
    TR(0x033be); { uint16_t a_ = RW(DS_, 0x643), b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   WW(DS_, 0x643, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1e0e sub word ptr [0x643], 6 */
    TR(0x033c3); if (CF) goto L033e1; /* 015b:1e13 jb 0x33e1 */
L033c5:
    TR(0x033c5); CYC(115); SI = RW(DS_, 0x645); /* 015b:1e15 mov si, word ptr [0x645] */
    TR(0x033c9); LODSW(DS_); /* 015b:1e19 lodsw ax, word ptr [si] */
    TR(0x033ca); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:1e1a xchg bx, ax */
    TR(0x033cb); LODSW(DS_); /* 015b:1e1b lodsw ax, word ptr [si] */
    TR(0x033cc); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1e1c xchg cx, ax */
    TR(0x033cd); LODSW(DS_); /* 015b:1e1d lodsw ax, word ptr [si] */
    TR(0x033ce); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:1e1e xchg dx, ax */
    TR(0x033cf); AL = CH; /* 015b:1e1f mov al, ch */
    TR(0x033d1); { uint16_t a_ = SI, b_ = RW(DS_, 0x649); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1e21 cmp si, word ptr [0x649] */
    TR(0x033d5); if (CF) goto L033dd; /* 015b:1e25 jb 0x33dd */
    TR(0x033d7); CYC(26); SI = RW(DS_, 0x692); /* 015b:1e27 mov si, word ptr [0x692] */
    TR(0x033db); SI++; /* 015b:1e2b inc si */
    TR(0x033dc); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1e2c inc si */
L033dd:
    TR(0x033dd); CYC(18); WW(DS_, 0x645, SI); /* 015b:1e2d mov word ptr [0x645], si */
L033e1:
    TR(0x033e1); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1e31 ret  */

/* ---- f_015b_1e32 */
L033e2:
    TR(0x033e2); CYC(34); BX = RW(DS_, 0x685); /* 015b:1e32 mov bx, word ptr [0x685] */
    TR(0x033e6); CL = RB(DS_, 0x683); /* 015b:1e36 mov cl, byte ptr [0x683] */

/* ---- f_015b_1e3a */
L033ea:
    TR(0x033ea); CYC(67); CH = AL; /* 015b:1e3a mov ch, al */
    TR(0x033ec); AX = RW(DS_, 0x643); /* 015b:1e3c mov ax, word ptr [0x643] */
    TR(0x033ef); AX += 0x6; /* 015b:1e3f add ax, 6 */
    TR(0x033f2); /* 015b:1e42 cmp ax, word ptr [0x64b] */
    TR(0x033f6); if (AX >= RW(DS_, 0x64b)) goto L03419; /* 015b:1e46 jae 0x3419 */
L033f8:
    TR(0x033f8); CYC(134); WW(DS_, 0x643, AX); /* 015b:1e48 mov word ptr [0x643], ax */
    TR(0x033fb); DI = RW(DS_, 0x647); /* 015b:1e4b mov di, word ptr [0x647] */
    TR(0x033ff); AX = BX; /* 015b:1e4f mov ax, bx */
    TR(0x03401); STOSW(); /* 015b:1e51 stosw word ptr es:[di], ax */
    TR(0x03402); AX = CX; /* 015b:1e52 mov ax, cx */
    TR(0x03404); STOSW(); /* 015b:1e54 stosw word ptr es:[di], ax */
    TR(0x03405); AX = DX; /* 015b:1e55 mov ax, dx */
    TR(0x03407); STOSW(); /* 015b:1e57 stosw word ptr es:[di], ax */
    TR(0x03408); { uint16_t a_ = DI, b_ = RW(DS_, 0x649); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:1e58 cmp di, word ptr [0x649] */
    TR(0x0340c); if (CF) goto L03414; /* 015b:1e5c jb 0x3414 */
    TR(0x0340e); CYC(26); DI = RW(DS_, 0x692); /* 015b:1e5e mov di, word ptr [0x692] */
    TR(0x03412); DI++; /* 015b:1e62 inc di */
    TR(0x03413); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:1e63 inc di */
L03414:
    TR(0x03414); CYC(38); WW(DS_, 0x647, DI); /* 015b:1e64 mov word ptr [0x647], di */
    TR(0x03418); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1e68 ret  */
L03419:
    TR(0x03419); CYC(15); goto L0263b; /* 015b:1e69 jmp 0x263b */

/* ---- f_015b_1e6c */
L0341c:
    TR(0x0341c); CYC(119); AX = RW(DS_, 0x685); /* 015b:1e6c mov ax, word ptr [0x685] */
    TR(0x0341f); { uint16_t t_ = RW(DS_, 0x687); WW(DS_, 0x687, AX); AX = t_; } /* 015b:1e6f xchg word ptr [0x687], ax */
    TR(0x03423); WW(DS_, 0x685, AX); /* 015b:1e73 mov word ptr [0x685], ax */
    TR(0x03426); AL = RB(DS_, 0x683); /* 015b:1e76 mov al, byte ptr [0x683] */
    TR(0x03429); { uint8_t t_ = RB(DS_, 0x684); WB(DS_, 0x684, AL); AL = t_; } /* 015b:1e79 xchg byte ptr [0x684], al */
    TR(0x0342d); WB(DS_, 0x683, AL); /* 015b:1e7d mov byte ptr [0x683], al */
    TR(0x03430); PUSH(0x1e83); goto L0415d; /* 015b:1e80 call 0x415d */
L03433:
    TR(0x03433); CYC(50); AL = CL; /* 015b:1e83 mov al, cl */
    TR(0x03435); WB(DS_, 0x641, AL); /* 015b:1e85 mov byte ptr [0x641], al */
    TR(0x03438); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1e88 or bx, bx */
    TR(0x0343a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1e8a ret  */

/* ---- f_015b_1e8b */
L0343b:
    TR(0x0343b); CYC(23); PUSH(0x1e8e); goto L04183; /* 015b:1e8b call 0x4183 */
L0343e:
    TR(0x0343e); CYC(86); WW(DS_, 0x63c, BX); /* 015b:1e8e mov word ptr [0x63c], bx */
    TR(0x03442); WW(DS_, 0x63e, DX); /* 015b:1e92 mov word ptr [0x63e], dx */
    TR(0x03446); AL = CL; /* 015b:1e96 mov al, cl */
    TR(0x03448); WB(DS_, 0x642, AL); /* 015b:1e98 mov byte ptr [0x642], al */
    TR(0x0344b); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:1e9b or bx, bx */
    TR(0x0344d); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1e9d ret  */

/* ---- f_015b_1e9e */
L0344e:
    TR(0x0344e); CYC(65); PUSH(AX); /* 015b:1e9e push ax */
    TR(0x0344f); PUSH(DI); /* 015b:1e9f push di */
    TR(0x03450); AL = 0x1; /* 015b:1ea0 mov al, 1 */
    TR(0x03452); DI = 0x652; /* 015b:1ea2 mov di, 0x652 */
    TR(0x03455); goto L03467; /* 015b:1ea5 jmp 0x3467 */

/* ---- f_015b_1ea7 */
L03457:
    TR(0x03457); CYC(65); PUSH(AX); /* 015b:1ea7 push ax */
    TR(0x03458); PUSH(DI); /* 015b:1ea8 push di */
    TR(0x03459); AL = 0x2; /* 015b:1ea9 mov al, 2 */
    TR(0x0345b); DI = 0x64e; /* 015b:1eab mov di, 0x64e */
    TR(0x0345e); goto L03467; /* 015b:1eae jmp 0x3467 */
L03467:
    TR(0x03467); CYC(169); { uint8_t a_ = RB(DS_, 0x666), b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0x666, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:1eb7 or byte ptr [0x666], al */
    TR(0x0346b); PUSH(SI); /* 015b:1ebb push si */
    TR(0x0346c); SI = BX; /* 015b:1ebc mov si, bx */
    TR(0x0346e); MOVSW(DS_); /* 015b:1ebe movsw word ptr es:[di], word ptr [si] */
    TR(0x0346f); MOVSW(DS_); /* 015b:1ebf movsw word ptr es:[di], word ptr [si] */
    TR(0x03470); SI = POP(); /* 015b:1ec0 pop si */
    TR(0x03471); DI = POP(); /* 015b:1ec1 pop di */
    TR(0x03472); AX = POP(); /* 015b:1ec2 pop ax */
    TR(0x03473); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:1ec3 retf  */

/* ---- f_015b_1ec4 */
L03474:
    TR(0x03474); CYC(23); PUSH(0x1ec7); goto L04e82; /* 015b:1ec4 call 0x4e82 */
L03477:
    TR(0x03477); CYC(86); PUSH(CX); /* 015b:1ec7 push cx */
    TR(0x03478); BP = CX; /* 015b:1ec8 mov bp, cx */
    TR(0x0347a); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:1eca xchg cx, ax */
    TR(0x0347b); WW(DS_, 0x5fa, BX); /* 015b:1ecb mov word ptr [0x5fa], bx */
    TR(0x0347f); WW(DS_, 0x5fc, DX); /* 015b:1ecf mov word ptr [0x5fc], dx */
    TR(0x03483); PUSH(0x1ed6); goto L04d29; /* 015b:1ed3 call 0x4d29 */
L03486:
    TR(0x03486); CYC(28); BX = BP; /* 015b:1ed6 mov bx, bp */
    TR(0x03488); PUSH(CS_); PUSH(0x1edd); CS_ = SEG(0x15b); goto L039a7; /* 015b:1ed8 lcall 0x15b, 0x23f7 */
L0348d:
    TR(0x0348d); CYC(47); SI = 0xaa; /* 015b:1edd mov si, 0xaa */
    TR(0x03490); DI = 0x548; /* 015b:1ee0 mov di, 0x548 */
    TR(0x03493); PUSH(0x1ee6); goto L02995; /* 015b:1ee3 call 0x2995 */
L03496:
    TR(0x03496); CYC(20); PUSH(CS_); PUSH(0x1eeb); CS_ = SEG(0x15b); goto L03a3e; /* 015b:1ee6 lcall 0x15b, 0x248e */
L0349b:
    TR(0x0349b); CYC(62); WW(DS_, 0x65e, BX); /* 015b:1eeb mov word ptr [0x65e], bx */
    TR(0x0349f); BX = 0; /* 015b:1eef xor bx, bx */
    TR(0x034a1); /* 015b:1ef1 test byte ptr [0x666], 1 */
    TR(0x034a6); if ((uint8_t)(RB(DS_, 0x666) & 0x1) == 0) goto L034b0; /* 015b:1ef6 je 0x34b0 */
L034a8:
    TR(0x034a8); CYC(43); SI = 0x652; /* 015b:1ef8 mov si, 0x652 */
    TR(0x034ab); AL = 0x8; /* 015b:1efb mov al, 8 */
    TR(0x034ad); PUSH(0x1f00); goto L03593; /* 015b:1efd call 0x3593 */
L034b0:
    TR(0x034b0); CYC(63); PUSH(BX); /* 015b:1f00 push bx */
    TR(0x034b1); BX = 0xffff; /* 015b:1f01 mov bx, 0xffff */
    TR(0x034b4); /* 015b:1f04 test byte ptr [0x666], 2 */
    TR(0x034b9); if ((uint8_t)(RB(DS_, 0x666) & 0x2) == 0) goto L034c3; /* 015b:1f09 je 0x34c3 */
L034bb:
    TR(0x034bb); CYC(43); SI = 0x64e; /* 015b:1f0b mov si, 0x64e */
    TR(0x034be); AL = 0x10; /* 015b:1f0e mov al, 0x10 */
    TR(0x034c0); PUSH(0x1f13); goto L03593; /* 015b:1f10 call 0x3593 */
L034c3:
    TR(0x034c3); CYC(32); AX = POP(); /* 015b:1f13 pop ax */
    TR(0x034c4); /* 015b:1f14 cmp ax, bx */
    TR(0x034c6); if (AX <= BX) goto L034e1; /* 015b:1f16 jbe 0x34e1 */
    TR(0x034c8); CYC(69); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:1f18 xchg bx, ax */
    TR(0x034c9); PUSH(AX); /* 015b:1f19 push ax */
    TR(0x034ca); AL = RB(DS_, 0x666); /* 015b:1f1a mov al, byte ptr [0x666] */
    TR(0x034cd); AL |= 0x20; /* 015b:1f1d or al, 0x20 */
    TR(0x034cf); CL = AL; /* 015b:1f1f mov cl, al */
    TR(0x034d1); AL &= 0x18; /* 015b:1f21 and al, 0x18 */
    TR(0x034d3); if ((uint8_t)AL == 0) goto L034dc; /* 015b:1f23 je 0x34dc */
    TR(0x034d5); CYC(20); AL ^= 0x18; /* 015b:1f25 xor al, 0x18 */
    TR(0x034d7); if ((uint8_t)AL == 0) goto L034dc; /* 015b:1f27 je 0x34dc */
    TR(0x034d9); CYC(12); CL ^= 0x18; /* 015b:1f29 xor cl, 0x18 */
L034dc:
    TR(0x034dc); CYC(28); WB(DS_, 0x666, CL); /* 015b:1f2c mov byte ptr [0x666], cl */
    TR(0x034e0); AX = POP(); /* 015b:1f30 pop ax */
L034e1:
    TR(0x034e1); CYC(72); WW(DS_, 0x652, AX); /* 015b:1f31 mov word ptr [0x652], ax */
    TR(0x034e4); WW(DS_, 0x64e, BX); /* 015b:1f34 mov word ptr [0x64e], bx */
    TR(0x034e8); /* 015b:1f38 test byte ptr [0x666], 4 */
    TR(0x034ed); if ((uint8_t)(RB(DS_, 0x666) & 0x4) != 0) goto L034f4; /* 015b:1f3d jne 0x34f4 */
L034ef:
    TR(0x034ef); CYC(23); PUSH(0x1f42); goto L03ef2; /* 015b:1f3f call 0x3ef2 */
L034f2:
    TR(0x034f2); CYC(15); goto L0351b; /* 015b:1f42 jmp 0x351b */
L034f4:
    TR(0x034f4); CYC(112); SI = 0x656; /* 015b:1f44 mov si, 0x656 */
    TR(0x034f7); DI = 0xaa; /* 015b:1f47 mov di, 0xaa */
    TR(0x034fa); MOVSW(DS_); /* 015b:1f4a movsw word ptr es:[di], word ptr [si] */
    TR(0x034fb); MOVSW(DS_); /* 015b:1f4b movsw word ptr es:[di], word ptr [si] */
    TR(0x034fc); /* 015b:1f4c cmp byte ptr [0xad], 0x81 */
    TR(0x03501); if (RB(DS_, 0xad) < 0x81) goto L03511; /* 015b:1f51 jb 0x3511 */
    TR(0x03503); CYC(71); WB(DS_, 0x666, (uint8_t)(RB(DS_, 0x666) | 0x40)); /* 015b:1f53 or byte ptr [0x666], 0x40 */
    TR(0x03508); DI -= 0x4; /* 015b:1f58 sub di, 4 */
    TR(0x0350b); SI = 0x37c; /* 015b:1f5b mov si, 0x37c */
    TR(0x0350e); PUSH(0x1f61); goto L02a15; /* 015b:1f5e call 0x2a15 */
L03511:
    TR(0x03511); CYC(44); WB(DS_, 0xad, (uint8_t)(RB(DS_, 0xad) + 0x8)); /* 015b:1f61 add byte ptr [0xad], 8 */
    TR(0x03516); PUSH(CS_); PUSH(0x1f6b); CS_ = SEG(0x15b); goto L03a3e; /* 015b:1f66 lcall 0x15b, 0x248e */
L0351b:
    TR(0x0351b); CYC(50); WW(DS_, 0x656, BX); /* 015b:1f6b mov word ptr [0x656], bx */
    TR(0x0351f); AX = POP(); /* 015b:1f6f pop ax */
    TR(0x03520); AX <<= 1; /* 015b:1f70 shl ax, 1 */
    TR(0x03522); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:1f72 xchg bp, ax */
    TR(0x03523); AX = 0; /* 015b:1f73 xor ax, ax */
L03525:
    TR(0x03525); CYC(24); /* 015b:1f75 test ax, 1 */
    TR(0x03528); if ((uint16_t)(AX & 0x1) != 0) goto L0356d; /* 015b:1f78 jne 0x356d */
L0352a:
    TR(0x0352a); CYC(83); PUSH(BP); /* 015b:1f7a push bp */
    TR(0x0352b); PUSH(AX); /* 015b:1f7b push ax */
    TR(0x0352c); AX++; /* 015b:1f7c inc ax */
    TR(0x0352d); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f; AX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:1f7d sar ax, 1 */
    TR(0x0352f); WW(DS_, 0x65c, AX); /* 015b:1f7f mov word ptr [0x65c], ax */
    TR(0x03532); PUSH(0x1f85); goto L03672; /* 015b:1f82 call 0x3672 */
L03535:
    TR(0x03535); CYC(69); WW(DS_, 0x660, BX); /* 015b:1f85 mov word ptr [0x660], bx */
    TR(0x03539); AX = (uint16_t)(0u - AX); /* 015b:1f89 neg ax */
    TR(0x0353b); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:1f8b xchg di, ax */
    TR(0x0353c); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:1f8c xchg bp, ax */
    TR(0x0353d); AX++; /* 015b:1f8d inc ax */
    TR(0x0353e); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f; AX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:1f8e sar ax, 1 */
    TR(0x03540); PUSH(0x1f93); goto L03672; /* 015b:1f90 call 0x3672 */
L03543:
    TR(0x03543); CYC(73); WW(DS_, 0x662, AX); /* 015b:1f93 mov word ptr [0x662], ax */
    TR(0x03546); BP = BX; /* 015b:1f96 mov bp, bx */
    TR(0x03548); WW(DS_, 0x65a, 0x0); /* 015b:1f98 mov word ptr [0x65a], 0 */
    TR(0x0354e); PUSH(0x1fa1); goto L035eb; /* 015b:1f9e call 0x35eb */
L03551:
    TR(0x03551); CYC(126); AX = RW(DS_, 0x65e); /* 015b:1fa1 mov ax, word ptr [0x65e] */
    TR(0x03554); WW(DS_, 0x65a, AX); /* 015b:1fa4 mov word ptr [0x65a], ax */
    TR(0x03557); AX -= RW(DS_, 0x65c); /* 015b:1fa7 sub ax, word ptr [0x65c] */
    TR(0x0355b); WW(DS_, 0x65c, AX); /* 015b:1fab mov word ptr [0x65c], ax */
    TR(0x0355e); DI = (uint16_t)(0u - DI); /* 015b:1fae neg di */
    TR(0x03560); WW(DS_, 0x660, (uint16_t)(0u - RW(DS_, 0x660))); /* 015b:1fb0 neg word ptr [0x660] */
    TR(0x03564); PUSH(0x1fb7); goto L035eb; /* 015b:1fb4 call 0x35eb */
L03567:
    TR(0x03567); CYC(44); AX = POP(); /* 015b:1fb7 pop ax */
    TR(0x03568); BP = POP(); /* 015b:1fb8 pop bp */
    TR(0x03569); /* 015b:1fb9 cmp ax, bp */
    TR(0x0356b); if (AX >= BP) goto L0358a; /* 015b:1fbb jae 0x358a */
L0356d:
    TR(0x0356d); CYC(62); DX = RW(DS_, 0x664); /* 015b:1fbd mov dx, word ptr [0x664] */
    TR(0x03571); AX++; /* 015b:1fc1 inc ax */
    TR(0x03572); DI = AX; /* 015b:1fc2 mov di, ax */
    TR(0x03574); AX <<= 1; /* 015b:1fc4 shl ax, 1 */
    TR(0x03576); AX--; /* 015b:1fc6 dec ax */
    TR(0x03577); DX += AX; /* 015b:1fc7 add dx, ax */
    TR(0x03579); if ((int16_t)DX < 0) goto L03583; /* 015b:1fc9 js 0x3583 */
L0357b:
    TR(0x0357b); CYC(32); AX = BP; /* 015b:1fcb mov ax, bp */
    TR(0x0357d); AX <<= 1; /* 015b:1fcd shl ax, 1 */
    TR(0x0357f); AX--; /* 015b:1fcf dec ax */
    TR(0x03580); DX -= AX; /* 015b:1fd0 sub dx, ax */
    TR(0x03582); BP--; /* 015b:1fd2 dec bp */
L03583:
    TR(0x03583); CYC(37); WW(DS_, 0x664, DX); /* 015b:1fd3 mov word ptr [0x664], dx */
    TR(0x03587); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:1fd7 xchg di, ax */
    TR(0x03588); goto L03525; /* 015b:1fd8 jmp 0x3525 */
L0358a:
    TR(0x0358a); CYC(60); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:1fda xor ax, ax */
    TR(0x0358c); WW(DS_, 0x664, AX); /* 015b:1fdc mov word ptr [0x664], ax */
    TR(0x0358f); WB(DS_, 0x666, AL); /* 015b:1fdf mov byte ptr [0x666], al */
    TR(0x03592); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:1fe2 ret  */

/* ---- f_015b_1fe3 */
L03593:
    TR(0x03593); CYC(116); DI = 0xaa; /* 015b:1fe3 mov di, 0xaa */
    TR(0x03596); BP = DI; /* 015b:1fe6 mov bp, di */
    TR(0x03598); MOVSW(DS_); /* 015b:1fe8 movsw word ptr es:[di], word ptr [si] */
    TR(0x03599); MOVSW(DS_); /* 015b:1fe9 movsw word ptr es:[di], word ptr [si] */
    TR(0x0359a); BX = 0; /* 015b:1fea xor bx, bx */
    TR(0x0359c); { uint8_t a_ = RB(DS_, 0xad), b_ = BL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:1fec cmp byte ptr [0xad], bl */
    TR(0x035a0); if (ZF) goto L035e7; /* 015b:1ff0 je 0x35e7 */
L035a2:
    TR(0x035a2); CYC(36); /* 015b:1ff2 test byte ptr [0xac], 0x80 */
    TR(0x035a7); if ((uint8_t)(RB(DS_, 0xac) & 0x80) == 0) goto L035b2; /* 015b:1ff7 je 0x35b2 */
    TR(0x035a9); CYC(48); WB(DS_, 0x666, (uint8_t)(RB(DS_, 0x666) | AL)); /* 015b:1ff9 or byte ptr [0x666], al */
    TR(0x035ad); WB(DS_, 0xac, (uint8_t)(RB(DS_, 0xac) ^ 0x80)); /* 015b:1ffd xor byte ptr [0xac], 0x80 */
L035b2:
    TR(0x035b2); CYC(43); SI = BP; /* 015b:2002 mov si, bp */
    TR(0x035b4); DI = 0x550; /* 015b:2004 mov di, 0x550 */
    TR(0x035b7); PUSH(0x200a); goto L02995; /* 015b:2007 call 0x2995 */
L035ba:
    TR(0x035ba); CYC(43); SI = BP; /* 015b:200a mov si, bp */
    TR(0x035bc); DI = 0x37c; /* 015b:200c mov di, 0x37c */
    TR(0x035bf); PUSH(0x2012); goto L04ec4; /* 015b:200f call 0x4ec4 */
L035c2:
    TR(0x035c2); CYC(12); if (!CF && !ZF) goto L035e8; /* 015b:2012 ja 0x35e8 */
L035c4:
    TR(0x035c4); CYC(134); SI = BP; /* 015b:2014 mov si, bp */
    TR(0x035c6); DI = 0x882; /* 015b:2016 mov di, 0x882 */
    TR(0x035c9); MOVSW(DS_); /* 015b:2019 movsw word ptr es:[di], word ptr [si] */
    TR(0x035ca); MOVSW(DS_); /* 015b:201a movsw word ptr es:[di], word ptr [si] */
    TR(0x035cb); BX = RW(DS_, 0x65e); /* 015b:201b mov bx, word ptr [0x65e] */
    TR(0x035cf); BX <<= 1; /* 015b:201f shl bx, 1 */
    TR(0x035d1); BX <<= 1; /* 015b:2021 shl bx, 1 */
    TR(0x035d3); BX <<= 1; /* 015b:2023 shl bx, 1 */
    TR(0x035d5); PUSH(CS_); PUSH(0x202a); CS_ = SEG(0x15b); goto L039a7; /* 015b:2025 lcall 0x15b, 0x23f7 */
L035da:
    TR(0x035da); CYC(43); SI = BP; /* 015b:202a mov si, bp */
    TR(0x035dc); DI = 0x882; /* 015b:202c mov di, 0x882 */
    TR(0x035df); PUSH(0x2032); goto L02995; /* 015b:202f call 0x2995 */
L035e2:
    TR(0x035e2); CYC(20); PUSH(CS_); PUSH(0x2037); CS_ = SEG(0x15b); goto L03a3e; /* 015b:2032 lcall 0x15b, 0x248e */
L035e7:
    TR(0x035e7); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2037 ret  */
L035e8:
    TR(0x035e8); CYC(15); goto L02635; /* 015b:2038 jmp 0x2635 */

/* ---- f_015b_203b */
L035eb:
    TR(0x035eb); CYC(12); AX = 0x4; /* 015b:203b mov ax, 4 */
L035ee:
    TR(0x035ee); CYC(190); PUSH(AX); /* 015b:203e push ax */
    TR(0x035ef); CX = BP; /* 015b:203f mov cx, bp */
    TR(0x035f1); DX = DI; /* 015b:2041 mov dx, di */
    TR(0x035f3); CX += RW(DS_, 0x5fa); /* 015b:2043 add cx, word ptr [0x5fa] */
    TR(0x035f7); DX += RW(DS_, 0x5fc); /* 015b:2047 add dx, word ptr [0x5fc] */
    TR(0x035fb); BX = RW(DS_, 0x65a); /* 015b:204b mov bx, word ptr [0x65a] */
    TR(0x035ff); AX = RW(DS_, 0x65e); /* 015b:204f mov ax, word ptr [0x65e] */
    TR(0x03602); AX <<= 1; /* 015b:2052 shl ax, 1 */
    TR(0x03604); AX += BX; /* 015b:2054 add ax, bx */
    TR(0x03606); WW(DS_, 0x65a, AX); /* 015b:2056 mov word ptr [0x65a], ax */
    TR(0x03609); AX = RW(DS_, 0x65c); /* 015b:2059 mov ax, word ptr [0x65c] */
    TR(0x0360c); AX += BX; /* 015b:205c add ax, bx */
    TR(0x0360e); { uint16_t a_ = AX, b_ = RW(DS_, 0x652); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:205e cmp ax, word ptr [0x652] */
    TR(0x03612); if (ZF) goto L0362a; /* 015b:2062 je 0x362a */
L03614:
    TR(0x03614); CYC(12); if (CF) goto L03621; /* 015b:2064 jb 0x3621 */
L03616:
    TR(0x03616); CYC(43); { uint16_t a_ = AX, b_ = RW(DS_, 0x64e); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 015b:2066 cmp ax, word ptr [0x64e] */
    TR(0x0361a); AL = RB(DS_, 0x666); /* 015b:206a mov al, byte ptr [0x666] */
    TR(0x0361d); if (ZF) goto L03635; /* 015b:206d je 0x3635 */
L0361f:
    TR(0x0361f); CYC(12); if (CF) goto L0365a; /* 015b:206f jb 0x365a */
L03621:
    TR(0x03621); CYC(36); { uint8_t a_ = RB(DS_, 0x666), b_ = 0x20; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 015b:2071 test byte ptr [0x666], 0x20 */
    TR(0x03626); if (!ZF) goto L0364d; /* 015b:2076 jne 0x364d */
L03628:
    TR(0x03628); CYC(15); goto L0365e; /* 015b:2078 jmp 0x365e */
L0362a:
    TR(0x0362a); CYC(36); /* 015b:207a test byte ptr [0x666], 8 */
    TR(0x0362f); if ((uint8_t)(RB(DS_, 0x666) & 0x8) == 0) goto L0364d; /* 015b:207f je 0x364d */
    TR(0x03631); CYC(23); AL = 0xf7; /* 015b:2081 mov al, 0xf7 */
    TR(0x03633); goto L0363b; /* 015b:2083 jmp 0x363b */
L03635:
    TR(0x03635); CYC(20); /* 015b:2085 test al, 0x10 */
    TR(0x03637); if ((uint8_t)(AL & 0x10) == 0) goto L0364d; /* 015b:2087 je 0x364d */
    TR(0x03639); CYC(8); AL = 0xef; /* 015b:2089 mov al, 0xef */
L0363b:
    TR(0x0363b); CYC(47); WB(DS_, 0x666, (uint8_t)(RB(DS_, 0x666) & AL)); /* 015b:208b and byte ptr [0x666], al */
    TR(0x0363f); PUSH(0x2092); goto L03ebb; /* 015b:208f call 0x3ebb */
L03642:
    TR(0x03642); CYC(12); if (!CF) goto L0365e; /* 015b:2092 jae 0x365e */
    TR(0x03644); CYC(53); PUSH(BP); /* 015b:2094 push bp */
    TR(0x03645); PUSH(DI); /* 015b:2095 push di */
    TR(0x03646); PUSH(0x2099); goto L041c8; /* 015b:2096 call 0x41c8 */
L03649:
    TR(0x03649); CYC(39); DI = POP(); /* 015b:2099 pop di */
    TR(0x0364a); BP = POP(); /* 015b:209a pop bp */
    TR(0x0364b); goto L0365e; /* 015b:209b jmp 0x365e */
L0364d:
    TR(0x0364d); CYC(23); PUSH(0x20a0); goto L03ebb; /* 015b:209d call 0x3ebb */
L03650:
    TR(0x03650); CYC(12); if (!CF) goto L0365e; /* 015b:20a0 jae 0x365e */
L03652:
    TR(0x03652); CYC(23); PUSH(0x20a5); goto L03e51; /* 015b:20a2 call 0x3e51 */
L03655:
    TR(0x03655); CYC(23); PUSH(0x20a8); goto L03e35; /* 015b:20a5 call 0x3e35 */
L03658:
    TR(0x03658); CYC(15); goto L0365e; /* 015b:20a8 jmp 0x365e */
L0365a:
    TR(0x0365a); CYC(20); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 015b:20aa test al, 0x20 */
    TR(0x0365c); if (ZF) goto L0364d; /* 015b:20ac je 0x364d */
L0365e:
    TR(0x0365e); CYC(28); AX = POP(); /* 015b:20ae pop ax */
    TR(0x0365f); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:20af dec ax */
    TR(0x03660); if (ZF) goto L03671; /* 015b:20b0 je 0x3671 */
L03662:
    TR(0x03662); CYC(63); { uint16_t t_ = RW(DS_, 0x660); WW(DS_, 0x660, BP); BP = t_; } /* 015b:20b2 xchg word ptr [0x660], bp */
    TR(0x03666); BP = (uint16_t)(0u - BP); /* 015b:20b6 neg bp */
    TR(0x03668); { uint16_t t_ = RW(DS_, 0x662); WW(DS_, 0x662, DI); DI = t_; } /* 015b:20b8 xchg word ptr [0x662], di */
    TR(0x0366c); DI = (uint16_t)(0u - DI); /* 015b:20bc neg di */
    TR(0x0366e); goto L035ee; /* 015b:20be jmp 0x35ee */
L03671:
    TR(0x03671); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:20c1 ret  */

/* ---- f_015b_20c2 */
L03672:
    TR(0x03672); CYC(46); BX = AX; /* 015b:20c2 mov bx, ax */
    TR(0x03674); DX = RW(DS_, 0x656); /* 015b:20c4 mov dx, word ptr [0x656] */
    TR(0x03678); { uint8_t a_ = DH, b_ = DH; unsigned r_ = (unsigned)(a_ | b_);   DH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:20c8 or dh, dh */
    TR(0x0367a); if (!ZF) goto L0368d; /* 015b:20ca jne 0x368d */
L0367c:
    TR(0x0367c); CYC(197); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:20cc mul dx */
    TR(0x0367e); AX += 0x80; /* 015b:20ce add ax, 0x80 */
    TR(0x03681); { uint8_t t_ = AL; AL = AH; AH = t_; } /* 015b:20d1 xchg al, ah */
    TR(0x03683); { uint8_t t_ = DL; DL = AH; AH = t_; } /* 015b:20d3 xchg dl, ah */
    TR(0x03685); { uint8_t a_ = RB(DS_, 0x666), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:20d5 test byte ptr [0x666], 0x40 */
    TR(0x0368a); if (ZF) goto L0368d; /* 015b:20da je 0x368d */
    TR(0x0368c); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:20dc xchg bx, ax */
L0368d:
    TR(0x0368d); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:20dd ret  */

/* ---- f_015b_20fc */
L036ac:
    TR(0x036ac); CYC(23); PUSH(0x20ff); goto L036ca; /* 015b:20fc call 0x36ca */
L036af:
    TR(0x036af); CYC(13); { uint8_t a_ = AL, b_ = RB(DS_, (uint16_t)(BX + DI)); unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:20ff add al, byte ptr [bx + di] */

/* ---- f_015b_2101 */
L036b1:
    TR(0x036b1); CYC(23); PUSH(0x2104); goto L036ca; /* 015b:2101 call 0x36ca */
L036b4:
    TR(0x036b4); CYC(40); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + DI)); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2104 add ax, word ptr [bx + di] */
    TR(0x036b6); PUSH(0x2109); goto L036ca; /* 015b:2106 call 0x36ca */
L036b9:
    TR(0x036b9); CYC(31); { uint8_t a_ = AL, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:2109 add al, 2 */
    TR(0x036bb); PUSH(0x210e); goto L036ca; /* 015b:210b call 0x36ca */
L036be:
    TR(0x036be); CYC(47); { uint8_t a_ = RB(SS_, (uint16_t)(BP + SI)), b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   WB(SS_, (uint16_t)(BP + SI), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:210e or byte ptr [bp + si], al */
    TR(0x036c0); PUSH(0x2113); goto L036ca; /* 015b:2110 call 0x36ca */
L036c3:
    TR(0x036c3); CYC(13); { uint8_t a_ = AL, b_ = RB(SS_, (uint16_t)(BP + SI)); unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:2113 add al, byte ptr [bp + si] */

/* ---- f_015b_2115 */
L036c5:
    TR(0x036c5); CYC(23); PUSH(0x2118); goto L036ca; /* 015b:2115 call 0x36ca */
L036c8:
    TR(0x036c8); CYC(17); { uint16_t a_ = AX, b_ = RW(SS_, (uint16_t)(BP + SI)); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2118 add ax, word ptr [bp + si] */

/* ---- f_015b_211a */
L036ca:
    TR(0x036ca); CYC(39); { uint16_t t_ = POP(); WW(DS_, 0x75e, t_); } /* 015b:211a pop word ptr [0x75e] */
    TR(0x036ce); PUSH(0x2121); goto L04e82; /* 015b:211e call 0x4e82 */
L036d1:
    TR(0x036d1); CYC(72); SI = RW(DS_, 0x75e); /* 015b:2121 mov si, word ptr [0x75e] */
    TR(0x036d5); LODSW(CS_); /* 015b:2125 lodsw ax, word ptr cs:[si] */
    TR(0x036d7); WW(DS_, 0x75e, AX); /* 015b:2127 mov word ptr [0x75e], ax */
    TR(0x036da); /* 015b:212a cmp al, 3 */
    TR(0x036dc); if (AL == 0x3) goto L03728; /* 015b:212c je 0x3728 */
L036de:
    TR(0x036de); CYC(20); /* 015b:212e cmp al, 2 */
    TR(0x036e0); if (AL == 0x2) goto L036f2; /* 015b:2130 je 0x36f2 */
    TR(0x036e2); CYC(72); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:2132 cwde  */
    TR(0x036e3); SI = BX; /* 015b:2133 mov si, bx */
    TR(0x036e5); DI = 0xae; /* 015b:2135 mov di, 0xae */
    TR(0x036e8); DI -= AX; /* 015b:2138 sub di, ax */
    TR(0x036ea); CX = AX; /* 015b:213a mov cx, ax */
    TR(0x036ec); CX >>= 1; /* 015b:213c shr cx, 1 */
    TR(0x036ee); while (CX) { MOVSW(DS_); CX--; } /* 015b:213e rep movsw word ptr es:[di], word ptr [si] */
    TR(0x036f0); goto L036f6; /* 015b:2140 jmp 0x36f6 */
L036f2:
    TR(0x036f2); CYC(18); WW(DS_, 0xaa, BX); /* 015b:2142 mov word ptr [0xaa], bx */
L036f6:
    TR(0x036f6); CYC(36); { uint8_t a_ = RB(DS_, 0x669), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2146 cmp byte ptr [0x669], 0 */
    TR(0x036fb); if (!ZF) goto L03722; /* 015b:214b jne 0x3722 */
    TR(0x036fd); CYC(23); PUSH(0x2150); goto L054ef; /* 015b:214d call 0x54ef */
L03700:
    TR(0x03700); CYC(36); /* 015b:2150 cmp byte ptr [0x668], 0 */
    TR(0x03705); if (RB(DS_, 0x668) != 0x0) goto L03757; /* 015b:2155 jne 0x3757 */
    TR(0x03707); CYC(35); AX++; /* 015b:2157 inc ax */
    TR(0x03708); CL = 0x0; /* 015b:2158 mov cl, 0 */
    TR(0x0370a); PUSH(0x215d); goto L0378f; /* 015b:215a call 0x378f */
L0370d:
    TR(0x0370d); CYC(23); PUSH(0x2160); goto L037b9; /* 015b:215d call 0x37b9 */
L03710:
    TR(0x03710); CYC(8); AL = 0x20; /* 015b:2160 mov al, 0x20 */
L03712:
    TR(0x03712); CYC(23); PUSH(0x2165); goto L048cd; /* 015b:2162 call 0x48cd */
L03715:
    TR(0x03715); CYC(36); { uint8_t a_ = RB(DS_, 0x75f), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2165 cmp byte ptr [0x75f], 1 */
    TR(0x0371a); if (CF) goto L0376b; /* 015b:216a jb 0x376b */
L0371c:
    TR(0x0371c); CYC(12); if (!CF && !ZF) goto L0371f; /* 015b:216c ja 0x371f */
L0371e:
    TR(0x0371e); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:216e ret  */
L0371f:
    TR(0x0371f); CYC(15); goto L04d54; /* 015b:216f jmp 0x4d54 */
L03722:
    TR(0x03722); CYC(23); { uint16_t o_ = RW(DS_, 0x66a); PUSH(0x2176); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2172 call word ptr [0x66a] */
L03726:
    TR(0x03726); CYC(15); goto L03715; /* 015b:2176 jmp 0x3715 */
L03728:
    TR(0x03728); CYC(36); { uint8_t a_ = RB(DS_, 0x669), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2178 cmp byte ptr [0x669], 0 */
    TR(0x0372d); if (!ZF) goto L03722; /* 015b:217d jne 0x3722 */
L0372f:
    TR(0x0372f); CYC(36); /* 015b:217f cmp byte ptr [0x668], 0 */
    TR(0x03734); if (RB(DS_, 0x668) != 0x0) goto L03745; /* 015b:2184 jne 0x3745 */
L03736:
    TR(0x03736); CYC(49); AX = RW(DS_, BX); /* 015b:2186 mov ax, word ptr [bx] */
    TR(0x03738); CL = 0x0; /* 015b:2188 mov cl, 0 */
    TR(0x0373a); PUSH(0x218d); goto L0378f; /* 015b:218a call 0x378f */
L0373d:
    TR(0x0373d); CYC(23); PUSH(0x2190); goto L04df2; /* 015b:218d call 0x4df2 */
L03740:
    TR(0x03740); CYC(23); PUSH(0x2193); goto L0460f; /* 015b:2190 call 0x460f */
L03743:
    TR(0x03743); CYC(15); goto L03715; /* 015b:2193 jmp 0x3715 */
L03745:
    TR(0x03745); CYC(31); AL = 0x22; /* 015b:2195 mov al, 0x22 */
    TR(0x03747); PUSH(0x219a); goto L048cd; /* 015b:2197 call 0x48cd */
L0374a:
    TR(0x0374a); CYC(23); PUSH(0x219d); goto L04df2; /* 015b:219a call 0x4df2 */
L0374d:
    TR(0x0374d); CYC(23); PUSH(0x21a0); goto L0460f; /* 015b:219d call 0x460f */
L03750:
    TR(0x03750); CYC(31); AL = 0x22; /* 015b:21a0 mov al, 0x22 */
    TR(0x03752); PUSH(0x21a5); goto L048cd; /* 015b:21a2 call 0x48cd */
L03755:
    TR(0x03755); CYC(15); goto L03760; /* 015b:21a5 jmp 0x3760 */
L03757:
    TR(0x03757); CYC(36); /* 015b:21a7 cmp byte ptr [si], 0x20 */
    TR(0x0375a); if (RB(DS_, SI) != 0x20) goto L0375d; /* 015b:21aa jne 0x375d */
    TR(0x0375c); CYC(4); SI++; /* 015b:21ac inc si */
L0375d:
    TR(0x0375d); CYC(23); PUSH(0x21b0); goto L037b9; /* 015b:21ad call 0x37b9 */
L03760:
    TR(0x03760); CYC(44); AL = 0x2c; /* 015b:21b0 mov al, 0x2c */
    TR(0x03762); /* 015b:21b2 cmp byte ptr [0x75f], 1 */
    TR(0x03767); if (RB(DS_, 0x75f) == 0x1) goto L03712; /* 015b:21b7 je 0x3712 */
    TR(0x03769); CYC(15); goto L03715; /* 015b:21b9 jmp 0x3715 */
L0376b:
    TR(0x0376b); CYC(23); PUSH(0x21be); goto L048de; /* 015b:21bb call 0x48de */
L0376e:
    TR(0x0376e); CYC(169); AL = AH; /* 015b:21be mov al, ah */
    TR(0x03770); AH = 0x0; /* 015b:21c0 mov ah, 0 */
    TR(0x03772); CL = 0xe; /* 015b:21c2 mov cl, 0xe */
    TR(0x03774); { uint8_t d_ = CL; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x03774, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 015b:21c4 div cl */
    TR(0x03776); CL -= AH; /* 015b:21c6 sub cl, ah */
    TR(0x03778); AL = CL; /* 015b:21c8 mov al, cl */
    TR(0x0377a); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:21ca cwde  */
    TR(0x0377b); AX += 0xe; /* 015b:21cb add ax, 0xe */
    TR(0x0377e); PUSH(0x21d1); goto L0378f; /* 015b:21ce call 0x378f */
L03781:
    TR(0x03781); CYC(24); { uint16_t a_ = AX, b_ = 0xe; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:21d1 sub ax, 0xe */
    TR(0x03784); if (CF || ZF) goto L037b8; /* 015b:21d4 jbe 0x37b8 */
    TR(0x03786); CYC(4); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:21d6 xchg cx, ax */
L03787:
    TR(0x03787); CYC(31); AL = 0x20; /* 015b:21d7 mov al, 0x20 */
    TR(0x03789); PUSH(0x21dc); goto L048cd; /* 015b:21d9 call 0x48cd */
L0378c:
    TR(0x0378c); CYC(17); if (--CX) goto L03787; /* 015b:21dc loop 0x3787 */
    TR(0x0378e); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:21de ret  */

/* ---- f_015b_21df */
L0378f:
    TR(0x0378f); CYC(38); PUSH(AX); /* 015b:21df push ax */
    TR(0x03790); PUSH(0x21e3); goto L048ef; /* 015b:21e0 call 0x48ef */
L03793:
    TR(0x03793); CYC(44); CH = AH; /* 015b:21e3 mov ch, ah */
    TR(0x03795); { uint8_t a_ = CH, b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:21e5 cmp ch, 0xff */
    TR(0x03798); AX = POP(); /* 015b:21e8 pop ax */
    TR(0x03799); if (ZF) goto L037b8; /* 015b:21e9 je 0x37b8 */
L0379b:
    TR(0x0379b); CYC(20); AH |= AH; /* 015b:21eb or ah, ah */
    TR(0x0379d); if ((uint8_t)AH != 0) goto L037ac; /* 015b:21ed jne 0x37ac */
L0379f:
    TR(0x0379f); CYC(38); PUSH(AX); /* 015b:21ef push ax */
    TR(0x037a0); PUSH(0x21f3); goto L048de; /* 015b:21f0 call 0x48de */
L037a3:
    TR(0x037a3); CYC(32); { uint8_t a_ = CH, b_ = AH; unsigned r_ = (unsigned)a_ - b_;   CH = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:21f3 sub ch, ah */
    TR(0x037a5); AX = POP(); /* 015b:21f5 pop ax */
    TR(0x037a6); if (CF) goto L037ac; /* 015b:21f6 jb 0x37ac */
L037a8:
    TR(0x037a8); CYC(20); { uint8_t a_ = AL, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:21f8 cmp al, ch */
    TR(0x037aa); if (CF || ZF) goto L037b8; /* 015b:21fa jbe 0x37b8 */
L037ac:
    TR(0x037ac); CYC(23); PUSH(0x21ff); goto L048de; /* 015b:21fc call 0x48de */
L037af:
    TR(0x037af); CYC(20); AH |= AH; /* 015b:21ff or ah, ah */
    TR(0x037b1); if ((uint8_t)AH == 0) goto L037b6; /* 015b:2201 je 0x37b6 */
    TR(0x037b3); CYC(23); PUSH(0x2206); goto L04d54; /* 015b:2203 call 0x4d54 */
L037b6:
    TR(0x037b6); CYC(8); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:2206 xor ax, ax */
L037b8:
    TR(0x037b8); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2208 ret  */

/* ---- f_015b_2209 */
L037b9:
    TR(0x037b9); CYC(32); LODSB(DS_); /* 015b:2209 lodsb al, byte ptr [si] */
    TR(0x037ba); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:220a or al, al */
    TR(0x037bc); if (ZF) goto L037b8; /* 015b:220c je 0x37b8 */
    TR(0x037be); CYC(23); PUSH(0x2211); goto L048cd; /* 015b:220e call 0x48cd */
L037c1:
    TR(0x037c1); CYC(15); goto L037b9; /* 015b:2211 jmp 0x37b9 */

/* ---- f_015b_2213 */
L037c3:
    TR(0x037c3); CYC(80); WW(DS_, 0x61a, SP); /* 015b:2213 mov word ptr [0x61a], sp */
    TR(0x037c7); PUSH(AX); /* 015b:2217 push ax */
    TR(0x037c8); PUSH(DX); /* 015b:2218 push dx */
    TR(0x037c9); DX = 0x622; /* 015b:2219 mov dx, 0x622 */
    TR(0x037cc); PUSH(CS_); PUSH(0x2221); CS_ = SEG(0x15b); goto L02180; /* 015b:221c lcall 0x15b, 0xbd0 */
L037d1:
    TR(0x037d1); CYC(138); DX = POP(); /* 015b:2221 pop dx */
    TR(0x037d2); WB(DS_, 0x669, 0x1); /* 015b:2222 mov byte ptr [0x669], 1 */
    TR(0x037d7); WW(DS_, 0x66a, 0x2237); /* 015b:2227 mov word ptr [0x66a], 0x2237 */
    TR(0x037dd); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:222d xor al, al */
    TR(0x037df); WB(DS_, 0x670, AL); /* 015b:222f mov byte ptr [0x670], al */
    TR(0x037e2); WB(DS_, 0x671, AL); /* 015b:2232 mov byte ptr [0x671], al */
    TR(0x037e5); AX = POP(); /* 015b:2235 pop ax */
    TR(0x037e6); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:2236 retf  */
L037e7:
    TR(0x037e7); CYC(34); AL = RB(DS_, 0x671); /* 015b:2237 mov al, byte ptr [0x671] */
    TR(0x037ea); AL |= AL; /* 015b:223a or al, al */
    TR(0x037ec); if ((uint8_t)AL != 0) goto L037f6; /* 015b:223c jne 0x37f6 */
L037ee:
    TR(0x037ee); CYC(38); PUSH(BX); /* 015b:223e push bx */
    TR(0x037ef); PUSH(0x2242); goto L03837; /* 015b:223f call 0x3837 */
L037f2:
    TR(0x037f2); CYC(26); BX = POP(); /* 015b:2242 pop bx */
    TR(0x037f3); AL = RB(DS_, 0x671); /* 015b:2243 mov al, byte ptr [0x671] */
L037f6:
    TR(0x037f6); CYC(52); WB(DS_, 0x670, AL); /* 015b:2246 mov byte ptr [0x670], al */
    TR(0x037f9); CX = RW(DS_, 0x66e); /* 015b:2249 mov cx, word ptr [0x66e] */
    TR(0x037fd); /* 015b:224d test al, 2 */
    TR(0x037ff); if ((uint8_t)(AL & 0x2) != 0) goto L03811; /* 015b:224f jne 0x3811 */
L03801:
    TR(0x03801); CYC(36); /* 015b:2251 cmp byte ptr [0x75e], 3 */
    TR(0x03806); if (RB(DS_, 0x75e) == 0x3) goto L0385c; /* 015b:2256 je 0x385c */
L03808:
    TR(0x03808); CYC(23); PUSH(0x225b); goto L05308; /* 015b:2258 call 0x5308 */
L0380b:
    TR(0x0380b); CYC(27); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:225b xchg cx, ax */
    TR(0x0380c); PUSH(0x225f); goto L04df9; /* 015b:225c call 0x4df9 */
L0380f:
    TR(0x0380f); CYC(15); goto L03841; /* 015b:225f jmp 0x3841 */
L03811:
    TR(0x03811); CYC(36); /* 015b:2261 cmp byte ptr [0x75e], 3 */
    TR(0x03816); if (RB(DS_, 0x75e) != 0x3) goto L0385c; /* 015b:2266 jne 0x385c */
    TR(0x03818); CYC(46); DX = CX; /* 015b:2268 mov dx, cx */
    TR(0x0381a); CX = RW(DS_, BX); /* 015b:226a mov cx, word ptr [bx] */
    TR(0x0381c); { uint16_t a_ = DX, b_ = CX; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:226c sub dx, cx */
    TR(0x0381e); if (!CF) goto L03822; /* 015b:226e jae 0x3822 */
    TR(0x03820); CYC(8); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2270 add cx, dx */
L03822:
    TR(0x03822); CYC(23); PUSH(0x2275); goto L04df4; /* 015b:2272 call 0x4df4 */
L03825:
    TR(0x03825); CYC(23); PUSH(0x2278); goto L0460f; /* 015b:2275 call 0x460f */
L03828:
    TR(0x03828); CYC(28); CX = DX; /* 015b:2278 mov cx, dx */
    TR(0x0382a); CX |= CX; /* 015b:227a or cx, cx */
    TR(0x0382c); if ((int16_t)CX <= 0) goto L03841; /* 015b:227c jle 0x3841 */
    TR(0x0382e); CYC(8); AL = 0x20; /* 015b:227e mov al, 0x20 */
L03830:
    TR(0x03830); CYC(23); PUSH(0x2283); goto L048cd; /* 015b:2280 call 0x48cd */
L03833:
    TR(0x03833); CYC(17); if (--CX) goto L03830; /* 015b:2283 loop 0x3830 */
    TR(0x03835); CYC(15); goto L03841; /* 015b:2285 jmp 0x3841 */

/* ---- f_015b_2287 */
L03837:
    TR(0x03837); CYC(56); AX = RW(DS_, 0x622); /* 015b:2287 mov ax, word ptr [0x622] */
    TR(0x0383a); WW(DS_, 0x66c, AX); /* 015b:228a mov word ptr [0x66c], ax */
    TR(0x0383d); AX |= AX; /* 015b:228d or ax, ax */
    TR(0x0383f); if ((uint16_t)AX == 0) goto L03859; /* 015b:228f je 0x3859 */
L03841:
    TR(0x03841); CYC(104); WB(DS_, 0x671, 0x0); /* 015b:2291 mov byte ptr [0x671], 0 */
    TR(0x03846); SI = RW(DS_, 0x624); /* 015b:2296 mov si, word ptr [0x624] */
    TR(0x0384a); AX = RW(DS_, 0x622); /* 015b:229a mov ax, word ptr [0x622] */
    TR(0x0384d); CX = RW(DS_, 0x66c); /* 015b:229d mov cx, word ptr [0x66c] */
    TR(0x03851); AX -= CX; /* 015b:22a1 sub ax, cx */
    TR(0x03853); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:22a3 add si, ax */
    TR(0x03855); if (CX == 0) goto L03873; /* 015b:22a5 jcxz 0x3873 */
L03857:
    TR(0x03857); CYC(15); goto L038b1; /* 015b:22a7 jmp 0x38b1 */
L03859:
    TR(0x03859); CYC(15); goto L02635; /* 015b:22a9 jmp 0x2635 */
L0385c:
    TR(0x0385c); CYC(15); goto L02644; /* 015b:22ac jmp 0x2644 */
L0385f:
    TR(0x0385f); CYC(23); PUSH(0x22b2); goto L03984; /* 015b:22af call 0x3984 */
L03862:
    TR(0x03862); CYC(23); PUSH(0x22b5); goto L048cd; /* 015b:22b2 call 0x48cd */
L03865:
    TR(0x03865); CYC(62); WW(DS_, 0x66c, CX); /* 015b:22b5 mov word ptr [0x66c], cx */
    TR(0x03869); WB(DS_, 0x671, CL); /* 015b:22b9 mov byte ptr [0x671], cl */
    TR(0x0386d); { uint8_t a_ = CL, b_ = RB(DS_, 0x670); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:22bd cmp cl, byte ptr [0x670] */
    TR(0x03871); if (ZF) goto L03859; /* 015b:22c1 je 0x3859 */
L03873:
    TR(0x03873); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:22c3 ret  */
L03874:
    TR(0x03874); CYC(23); PUSH(0x22c7); goto L03984; /* 015b:22c4 call 0x3984 */
L03877:
    TR(0x03877); CYC(35); LODSB(DS_); /* 015b:22c7 lodsb al, byte ptr [si] */
    TR(0x03878); PUSH(0x22cb); goto L048cd; /* 015b:22c8 call 0x48cd */
L0387b:
    TR(0x0387b); CYC(17); if (--CX) goto L038b1; /* 015b:22cb loop 0x38b1 */
    TR(0x0387d); CYC(15); goto L03865; /* 015b:22cd jmp 0x3865 */
L0387f:
    TR(0x0387f); CYC(12); BX = 0xffff; /* 015b:22cf mov bx, 0xffff */
L03882:
    TR(0x03882); CYC(27); CX--; /* 015b:22d2 dec cx */
    TR(0x03883); PUSH(0x22d6); goto L03984; /* 015b:22d3 call 0x3984 */
L03886:
    TR(0x03886); CYC(76); WW(DS_, 0x66c, CX); /* 015b:22d6 mov word ptr [0x66c], cx */
    TR(0x0388a); WW(DS_, 0x66e, BX); /* 015b:22da mov word ptr [0x66e], bx */
    TR(0x0388e); WB(DS_, 0x671, 0x2); /* 015b:22de mov byte ptr [0x671], 2 */
    TR(0x03893); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:22e3 ret  */
L03894:
    TR(0x03894); CYC(28); BP = CX; /* 015b:22e4 mov bp, cx */
    TR(0x03896); DI = SI; /* 015b:22e6 mov di, si */
    TR(0x03898); BX = 0x2; /* 015b:22e8 mov bx, 2 */
L0389b:
    TR(0x0389b); CYC(32); LODSB(DS_); /* 015b:22eb lodsb al, byte ptr [si] */
    TR(0x0389c); /* 015b:22ec cmp al, 0x5c */
    TR(0x0389e); if (AL == 0x5c) goto L03882; /* 015b:22ee je 0x3882 */
    TR(0x038a0); CYC(29); BX++; /* 015b:22f0 inc bx */
    TR(0x038a1); /* 015b:22f1 cmp al, 0x20 */
    TR(0x038a3); if (--CX && ZF) goto L0389b; /* 015b:22f3 loope 0x389b */
    TR(0x038a5); CYC(24); SI = DI; /* 015b:22f5 mov si, di */
    TR(0x038a7); CX = BP; /* 015b:22f7 mov cx, bp */
    TR(0x038a9); AL = 0x5c; /* 015b:22f9 mov al, 0x5c */
L038ab:
    TR(0x038ab); CYC(23); PUSH(0x22fe); goto L03984; /* 015b:22fb call 0x3984 */
L038ae:
    TR(0x038ae); CYC(23); PUSH(0x2301); goto L048cd; /* 015b:22fe call 0x48cd */
L038b1:
    TR(0x038b1); CYC(16); AL = 0; /* 015b:2301 xor al, al */
    TR(0x038b3); DH = AL; /* 015b:2303 mov dh, al */
L038b5:
    TR(0x038b5); CYC(23); PUSH(0x2308); goto L03984; /* 015b:2305 call 0x3984 */
L038b8:
    TR(0x038b8); CYC(52); DH = AL; /* 015b:2308 mov dh, al */
    TR(0x038ba); LODSB(DS_); /* 015b:230a lodsb al, byte ptr [si] */
    TR(0x038bb); { uint8_t a_ = AL, b_ = 0x21; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:230b cmp al, 0x21 */
    TR(0x038bd); BX = 0x1; /* 015b:230d mov bx, 1 */
    TR(0x038c0); if (ZF) goto L03882; /* 015b:2310 je 0x3882 */
L038c2:
    TR(0x038c2); CYC(20); /* 015b:2312 cmp al, 0x23 */
    TR(0x038c4); if (AL == 0x23) goto L03906; /* 015b:2314 je 0x3906 */
    TR(0x038c6); CYC(20); /* 015b:2316 cmp al, 0x26 */
    TR(0x038c8); if (AL == 0x26) goto L0387f; /* 015b:2318 je 0x387f */
    TR(0x038ca); CYC(16); CX--; /* 015b:231a dec cx */
    TR(0x038cb); if ((uint16_t)CX == 0) goto L0385f; /* 015b:231b je 0x385f */
    TR(0x038cd); CYC(28); { uint8_t a_ = AL, b_ = 0x2b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:231d cmp al, 0x2b */
    TR(0x038cf); AL = 0x8; /* 015b:231f mov al, 8 */
    TR(0x038d1); if (ZF) goto L038b5; /* 015b:2321 je 0x38b5 */
    TR(0x038d3); CYC(34); AL = RB(DS_, (uint16_t)(SI + 0xffff)); /* 015b:2323 mov al, byte ptr [si - 1] */
    TR(0x038d6); /* 015b:2326 cmp al, 0x2e */
    TR(0x038d8); if (AL == 0x2e) goto L0391f; /* 015b:2328 je 0x391f */
    TR(0x038da); CYC(20); /* 015b:232a cmp al, 0x5f */
    TR(0x038dc); if (AL == 0x5f) goto L03874; /* 015b:232c je 0x3874 */
    TR(0x038de); CYC(20); /* 015b:232e cmp al, 0x5c */
    TR(0x038e0); if (AL == 0x5c) goto L03894; /* 015b:2330 je 0x3894 */
    TR(0x038e2); CYC(25); /* 015b:2332 cmp al, byte ptr [si] */
    TR(0x038e4); if (AL != RB(DS_, SI)) goto L038ab; /* 015b:2334 jne 0x38ab */
    TR(0x038e6); CYC(20); /* 015b:2336 cmp al, 0x24 */
    TR(0x038e8); if (AL == 0x24) goto L03900; /* 015b:2338 je 0x3900 */
    TR(0x038ea); CYC(20); /* 015b:233a cmp al, 0x2a */
    TR(0x038ec); if (AL != 0x2a) goto L038ab; /* 015b:233c jne 0x38ab */
    TR(0x038ee); CYC(40); DH |= 0x20; /* 015b:233e or dh, 0x20 */
    TR(0x038f1); SI++; /* 015b:2341 inc si */
    TR(0x038f2); /* 015b:2342 cmp cx, 2 */
    TR(0x038f5); if (CX < 0x2) goto L03904; /* 015b:2345 jb 0x3904 */
    TR(0x038f7); CYC(34); AL = RB(DS_, SI); /* 015b:2347 mov al, byte ptr [si] */
    TR(0x038f9); /* 015b:2349 cmp al, 0x24 */
    TR(0x038fb); if (AL != 0x24) goto L03904; /* 015b:234b jne 0x3904 */
    TR(0x038fd); CYC(12); CX--; /* 015b:234d dec cx */
    TR(0x038fe); BH++; /* 015b:234e inc bh */
L03900:
    TR(0x03900); CYC(16); DH |= 0x10; /* 015b:2350 or dh, 0x10 */
    TR(0x03903); SI++; /* 015b:2353 inc si */
L03904:
    TR(0x03904); CYC(8); BH++; /* 015b:2354 inc bh */
L03906:
    TR(0x03906); CYC(32); BH++; /* 015b:2356 inc bh */
    TR(0x03908); BL = 0x0; /* 015b:2358 mov bl, 0 */
    TR(0x0390a); CX--; /* 015b:235a dec cx */
    TR(0x0390b); if ((uint16_t)CX == 0) goto L0394f; /* 015b:235b je 0x394f */
L0390d:
    TR(0x0390d); CYC(32); LODSB(DS_); /* 015b:235d lodsb al, byte ptr [si] */
    TR(0x0390e); /* 015b:235e cmp al, 0x2e */
    TR(0x03910); if (AL == 0x2e) goto L0392a; /* 015b:2360 je 0x392a */
L03912:
    TR(0x03912); CYC(20); /* 015b:2362 cmp al, 0x23 */
    TR(0x03914); if (AL == 0x23) goto L03906; /* 015b:2364 je 0x3906 */
    TR(0x03916); CYC(20); /* 015b:2366 cmp al, 0x2c */
    TR(0x03918); if (AL != 0x2c) goto L03934; /* 015b:2368 jne 0x3934 */
    TR(0x0391a); CYC(27); DH |= 0x40; /* 015b:236a or dh, 0x40 */
    TR(0x0391d); goto L03906; /* 015b:236d jmp 0x3906 */
L0391f:
    TR(0x0391f); CYC(42); AL = RB(DS_, SI); /* 015b:236f mov al, byte ptr [si] */
    TR(0x03921); { uint8_t a_ = AL, b_ = 0x23; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:2371 cmp al, 0x23 */
    TR(0x03923); AL = 0x2e; /* 015b:2373 mov al, 0x2e */
    TR(0x03925); if (!ZF) goto L038ab; /* 015b:2375 jne 0x38ab */
    TR(0x03927); CYC(12); BL = 0x1; /* 015b:2377 mov bl, 1 */
    TR(0x03929); SI++; /* 015b:2379 inc si */
L0392a:
    TR(0x0392a); CYC(24); BL++; /* 015b:237a inc bl */
    TR(0x0392c); CX--; /* 015b:237c dec cx */
    TR(0x0392d); if ((uint16_t)CX == 0) goto L0394f; /* 015b:237d je 0x394f */
    TR(0x0392f); CYC(32); LODSB(DS_); /* 015b:237f lodsb al, byte ptr [si] */
    TR(0x03930); /* 015b:2380 cmp al, 0x23 */
    TR(0x03932); if (AL == 0x23) goto L0392a; /* 015b:2382 je 0x392a */
L03934:
    TR(0x03934); CYC(44); SI--; /* 015b:2384 dec si */
    TR(0x03935); /* 015b:2385 cmp word ptr [si], 0x5e5e */
    TR(0x03939); if (RW(DS_, SI) != 0x5e5e) goto L0394f; /* 015b:2389 jne 0x394f */
    TR(0x0393b); CYC(40); /* 015b:238b cmp word ptr [si + 2], 0x5e5e */
    TR(0x03940); if (RW(DS_, (uint16_t)(SI + 0x2)) != 0x5e5e) goto L0394f; /* 015b:2390 jne 0x394f */
    TR(0x03942); CYC(24); { uint16_t a_ = CX, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2392 cmp cx, 4 */
    TR(0x03945); if (CF) goto L0398f; /* 015b:2395 jb 0x398f */
    TR(0x03947); CYC(32); CX -= 0x4; /* 015b:2397 sub cx, 4 */
    TR(0x0394a); SI += 0x4; /* 015b:239a add si, 4 */
    TR(0x0394d); DH++; /* 015b:239d inc dh */
L0394f:
    TR(0x0394f); CYC(32); BH++; /* 015b:239f inc bh */
    TR(0x03951); /* 015b:23a1 test dh, 8 */
    TR(0x03954); if ((uint8_t)(DH & 0x8) != 0) goto L0396a; /* 015b:23a4 jne 0x396a */
L03956:
    TR(0x03956); CYC(22); BH--; /* 015b:23a6 dec bh */
    TR(0x03958); if (CX == 0) goto L0396a; /* 015b:23a8 jcxz 0x396a */
    TR(0x0395a); CYC(32); LODSB(DS_); /* 015b:23aa lodsb al, byte ptr [si] */
    TR(0x0395b); /* 015b:23ab cmp al, 0x2d */
    TR(0x0395d); if (AL == 0x2d) goto L03966; /* 015b:23ad je 0x3966 */
    TR(0x0395f); CYC(20); /* 015b:23af cmp al, 0x2b */
    TR(0x03961); if (AL != 0x2b) goto L0396a; /* 015b:23b1 jne 0x396a */
    TR(0x03963); CYC(12); DH |= 0x8; /* 015b:23b3 or dh, 8 */
L03966:
    TR(0x03966); CYC(16); DH |= 0x4; /* 015b:23b6 or dh, 4 */
    TR(0x03969); CX--; /* 015b:23b9 dec cx */
L0396a:
    TR(0x0396a); CYC(68); WW(DS_, 0x66c, CX); /* 015b:23ba mov word ptr [0x66c], cx */
    TR(0x0396e); WW(DS_, 0x66e, BX); /* 015b:23be mov word ptr [0x66e], bx */
    TR(0x03972); BH += BL; /* 015b:23c2 add bh, bl */
    TR(0x03974); /* 015b:23c4 cmp bh, 0x19 */
    TR(0x03977); if (BH >= 0x19) goto L03981; /* 015b:23c7 jae 0x3981 */
L03979:
    TR(0x03979); CYC(48); { uint8_t a_ = DH, b_ = 0x80; unsigned r_ = (unsigned)(a_ | b_);   DH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:23c9 or dh, 0x80 */
    TR(0x0397c); WB(DS_, 0x671, DH); /* 015b:23cc mov byte ptr [0x671], dh */
    TR(0x03980); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:23d0 ret  */
L03981:
    TR(0x03981); CYC(15); goto L02635; /* 015b:23d1 jmp 0x2635 */

/* ---- f_015b_23d4 */
L03984:
    TR(0x03984); CYC(20); { uint8_t a_ = DH, b_ = DH; unsigned r_ = (unsigned)(a_ | b_);   DH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:23d4 or dh, dh */
    TR(0x03986); if (ZF) goto L0398f; /* 015b:23d6 je 0x398f */
    TR(0x03988); CYC(46); PUSH(AX); /* 015b:23d8 push ax */
    TR(0x03989); AL = 0x2b; /* 015b:23d9 mov al, 0x2b */
    TR(0x0398b); PUSH(0x23de); goto L048cd; /* 015b:23db call 0x48cd */
L0398e:
    TR(0x0398e); CYC(12); AX = POP(); /* 015b:23de pop ax */
L0398f:
    TR(0x0398f); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:23df ret  */
L0399a:
    TR(0x0399a); CYC(82); WW(DS_, 0xa6, 0x0); /* 015b:23ea mov word ptr [0xa6], 0 */
    TR(0x039a0); WW(DS_, 0xa8, 0x0); /* 015b:23f0 mov word ptr [0xa8], 0 */
    TR(0x039a6); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:23f6 retf  */

/* ---- f_015b_23f7 */
L039a7:
    TR(0x039a7); CYC(77); PUSH(BX); /* 015b:23f7 push bx */
    TR(0x039a8); PUSH(DX); /* 015b:23f8 push dx */
    TR(0x039a9); PUSH(AX); /* 015b:23f9 push ax */
    TR(0x039aa); AX = 0x9000; /* 015b:23fa mov ax, 0x9000 */
    TR(0x039ad); AL |= BH; /* 015b:23fd or al, bh */
    TR(0x039af); if ((int8_t)AL >= 0) goto L039b3; /* 015b:23ff jns 0x39b3 */
    TR(0x039b1); CYC(8); BX = (uint16_t)(0u - BX); /* 015b:2401 neg bx */
L039b3:
    TR(0x039b3); CYC(31); DX = 0; /* 015b:2403 xor dx, dx */
    TR(0x039b5); PUSH(0x2408); goto L02924; /* 015b:2405 call 0x2924 */
L039b8:
    TR(0x039b8); CYC(51); AX = POP(); /* 015b:2408 pop ax */
    TR(0x039b9); DX = POP(); /* 015b:2409 pop dx */
    TR(0x039ba); BX = POP(); /* 015b:240a pop bx */
    TR(0x039bb); goto L0399a; /* 015b:240b jmp 0x399a */

/* ---- f_015b_2419 */
L039c9:
    TR(0x039c9); CYC(147); PUSH(BX); /* 015b:2419 push bx */
    TR(0x039ca); PUSH(DX); /* 015b:241a push dx */
    TR(0x039cb); PUSH(AX); /* 015b:241b push ax */
    TR(0x039cc); BX = RW(DS_, 0xab); /* 015b:241c mov bx, word ptr [0xab] */
    TR(0x039d0); BH |= 0x80; /* 015b:2420 or bh, 0x80 */
    TR(0x039d3); DX = RW(DS_, 0xa9); /* 015b:2423 mov dx, word ptr [0xa9] */
    TR(0x039d7); AX = RW(DS_, 0xa6); /* 015b:2427 mov ax, word ptr [0xa6] */
    TR(0x039da); AL |= AH; /* 015b:242a or al, ah */
    TR(0x039dc); AL |= RB(DS_, 0xa8); /* 015b:242c or al, byte ptr [0xa8] */
    TR(0x039e0); if ((uint8_t)AL == 0) goto L039e5; /* 015b:2430 je 0x39e5 */
    TR(0x039e2); CYC(12); DL |= 0x1; /* 015b:2432 or dl, 1 */
L039e5:
    TR(0x039e5); CYC(41); AX = RW(DS_, 0xac); /* 015b:2435 mov ax, word ptr [0xac] */
    TR(0x039e8); PUSH(0x243b); goto L02952; /* 015b:2438 call 0x2952 */
L039eb:
    TR(0x039eb); CYC(70); AX = POP(); /* 015b:243b pop ax */
    TR(0x039ec); DX = POP(); /* 015b:243c pop dx */
    TR(0x039ed); BX = POP(); /* 015b:243d pop bx */
    TR(0x039ee); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:243e retf  */

/* ---- f_015b_2443 */
L039f3:
    TR(0x039f3); CYC(81); PUSH(AX); /* 015b:2443 push ax */
    TR(0x039f4); PUSH(CX); /* 015b:2444 push cx */
    TR(0x039f5); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:2445 mov ax, word ptr [si + 2] */
    TR(0x039f8); CX = RW(DS_, SI); /* 015b:2448 mov cx, word ptr [si] */
    TR(0x039fa); goto L03a47; /* 015b:244a jmp 0x3a47 */

/* ---- f_015b_2450 */
L03a00:
    TR(0x03a00); CYC(53); PUSH(AX); /* 015b:2450 push ax */
    TR(0x03a01); PUSH(CX); /* 015b:2451 push cx */
    TR(0x03a02); PUSH(0x2455); goto L03ae5; /* 015b:2452 call 0x3ae5 */
L03a05:
    TR(0x03a05); CYC(15); goto L03a47; /* 015b:2455 jmp 0x3a47 */
L03a17:
    TR(0x03a17); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2467 or ah, ah */
    TR(0x03a19); if (!SF) goto L03a27; /* 015b:2469 jns 0x3a27 */
    TR(0x03a1b); CYC(55); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:246b sub al, 1 */
    TR(0x03a1d); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_ - CF;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:246d sbb bx, 0 */
    TR(0x03a20); { uint16_t a_ = BX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 015b:2470 shr bx, cl */
    TR(0x03a22); BX = (uint16_t)~BX; /* 015b:2472 not bx */
    TR(0x03a24); goto L03a7e; /* 015b:2474 jmp 0x3a7e */
L03a27:
    TR(0x03a27); CYC(27); { uint16_t a_ = BX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 015b:2477 shr bx, cl */
    TR(0x03a29); goto L03a7e; /* 015b:2479 jmp 0x3a7e */
L03a2c:
    TR(0x03a2c); CYC(20); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:247c or al, al */
    TR(0x03a2e); if (!SF) goto L03a7e; /* 015b:247e jns 0x3a7e */
    TR(0x03a30); CYC(36); { uint8_t a_ = RB(DS_, 0xb0), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2480 cmp byte ptr [0xb0], 4 */
    TR(0x03a35); if (!ZF) goto L03a7e; /* 015b:2485 jne 0x3a7e */
    TR(0x03a37); CYC(19); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2487 dec bx */
    TR(0x03a38); goto L03a7e; /* 015b:2488 jmp 0x3a7e */

/* ---- f_015b_248a */
L03a3a:
    TR(0x03a3a); CYC(18); WW(DS_, 0x61a, SP); /* 015b:248a mov word ptr [0x61a], sp */

/* ---- f_015b_248e */
L03a3e:
    TR(0x03a3e); CYC(30); PUSH(AX); /* 015b:248e push ax */
    TR(0x03a3f); PUSH(CX); /* 015b:248f push cx */
L03a40:
    TR(0x03a40); CYC(36); AX = RW(DS_, 0xac); /* 015b:2490 mov ax, word ptr [0xac] */
    TR(0x03a43); CX = RW(DS_, 0xaa); /* 015b:2493 mov cx, word ptr [0xaa] */
L03a47:
    TR(0x03a47); CYC(28); BX = 0; /* 015b:2497 xor bx, bx */
    TR(0x03a49); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2499 or ah, ah */
    TR(0x03a4b); if (ZF) goto L03a7e; /* 015b:249b je 0x3a7e */
L03a4d:
    TR(0x03a4d); CYC(24); { uint8_t a_ = AH, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:249d sub ah, 0x80 */
    TR(0x03a50); if (CF) goto L03a2c; /* 015b:24a0 jb 0x3a2c */
L03a52:
    TR(0x03a52); CYC(56); BH = AL; /* 015b:24a2 mov bh, al */
    TR(0x03a54); BL = CH; /* 015b:24a4 mov bl, ch */
    TR(0x03a56); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:24a6 xchg cx, ax */
    TR(0x03a57); CL = 0x10; /* 015b:24a7 mov cl, 0x10 */
    TR(0x03a59); { uint8_t a_ = CL, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:24a9 sub cl, ch */
    TR(0x03a5b); AH = BH; /* 015b:24ab mov ah, bh */
    TR(0x03a5d); if (CF) goto L03a9a; /* 015b:24ad jb 0x3a9a */
L03a5f:
    TR(0x03a5f); CYC(12); if (ZF) goto L03a85; /* 015b:24af je 0x3a85 */
L03a61:
    TR(0x03a61); CYC(48); BH |= 0x80; /* 015b:24b1 or bh, 0x80 */
    TR(0x03a64); { uint8_t a_ = RB(DS_, 0xb0), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:24b4 cmp byte ptr [0xb0], 4 */
    TR(0x03a69); if (ZF) goto L03a17; /* 015b:24b9 je 0x3a17 */
L03a6b:
    TR(0x03a6b); CYC(36); { uint16_t a_ = BX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:24bb shr bx, cl */
    TR(0x03a6d); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:24bd adc bx, 0 */
    TR(0x03a70); if (OF) goto L03a9d; /* 015b:24c0 jo 0x3a9d */
L03a72:
    TR(0x03a72); CYC(8); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   SF = ((r_ >> 7) & 1); } /* 015b:24c2 or ah, ah */
L03a74:
    TR(0x03a74); CYC(12); if (!SF) goto L03a78; /* 015b:24c4 jns 0x3a78 */
L03a76:
    TR(0x03a76); CYC(8); BX = (uint16_t)(0u - BX); /* 015b:24c6 neg bx */
L03a78:
    TR(0x03a78); CYC(8); AH = (uint8_t)~AH; /* 015b:24c8 not ah */
L03a7a:
    TR(0x03a7a); CYC(20); { uint8_t a_ = AH, b_ = BH; unsigned r_ = (unsigned)(a_ & b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:24ca and ah, bh */
    TR(0x03a7c); if (SF) goto L03a9a; /* 015b:24cc js 0x3a9a */
L03a7e:
    TR(0x03a7e); CYC(76); CX = POP(); /* 015b:24ce pop cx */
    TR(0x03a7f); AX = POP(); /* 015b:24cf pop ax */
    TR(0x03a80); WW(DS_, 0xaa, BX); /* 015b:24d0 mov word ptr [0xaa], bx */
    TR(0x03a84); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:24d4 retf  */
L03a85:
    TR(0x03a85); CYC(28); /* 015b:24d5 cmp bx, 0x8000 */
    TR(0x03a89); if (BX != 0x8000) goto L03a9a; /* 015b:24d9 jne 0x3a9a */
L03a8b:
    TR(0x03a8b); CYC(20); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:24db or al, al */
    TR(0x03a8d); if (ZF) goto L03a7e; /* 015b:24dd je 0x3a7e */
    TR(0x03a8f); CYC(36); /* 015b:24df cmp byte ptr [0xb0], 4 */
    TR(0x03a94); if (RB(DS_, 0xb0) == 0x4) goto L03a9a; /* 015b:24e4 je 0x3a9a */
    TR(0x03a96); CYC(20); { uint8_t a_ = AL, b_ = 0x80; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:24e6 test al, 0x80 */
    TR(0x03a98); if (ZF) goto L03a7e; /* 015b:24e8 je 0x3a7e */
L03a9a:
    TR(0x03a9a); CYC(15); goto L02638; /* 015b:24ea jmp 0x2638 */
L03a9d:
    TR(0x03a9d); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:24ed or ah, ah */
    TR(0x03a9f); if (SF) goto L03a7e; /* 015b:24ef js 0x3a7e */
    TR(0x03aa1); CYC(15); goto L03a9a; /* 015b:24f1 jmp 0x3a9a */

/* ---- f_015b_2535 */
L03ae5:
    TR(0x03ae5); CYC(65); AX = RW(DS_, (uint16_t)(SI + 0x6)); /* 015b:2535 mov ax, word ptr [si + 6] */
    TR(0x03ae8); CX = RW(DS_, SI); /* 015b:2538 mov cx, word ptr [si] */
    TR(0x03aea); CX |= RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:253a or cx, word ptr [si + 2] */
    TR(0x03aed); if ((uint16_t)CX == 0) goto L03af2; /* 015b:253d je 0x3af2 */
    TR(0x03aef); CYC(12); CX = 0x1; /* 015b:253f mov cx, 1 */
L03af2:
    TR(0x03af2); CYC(37); { uint16_t a_ = CX, b_ = RW(DS_, (uint16_t)(SI + 0x4)); unsigned r_ = (unsigned)(a_ | b_);   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:2542 or cx, word ptr [si + 4] */
    TR(0x03af5); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2545 ret  */

/* ---- f_015b_2576 */
L03b26:
    TR(0x03b26); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2576 ret  */
L03b7a:
    TR(0x03b7a); CYC(28); AH = 0; /* 015b:25ca xor ah, ah */
    TR(0x03b7c); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:25cc cmp al, 0xd */
    TR(0x03b7e); if (ZF) goto L03bc9; /* 015b:25ce je 0x3bc9 */
L03b80:
    TR(0x03b80); CYC(20); { uint8_t a_ = AL, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:25d0 cmp al, 8 */
    TR(0x03b82); if (!ZF) goto L03b92; /* 015b:25d2 jne 0x3b92 */
    TR(0x03b84); CYC(23); PUSH(0x25d7); goto L0191d; /* 015b:25d4 call 0x191d */
L03b87:
    TR(0x03b87); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:25d7 or ah, ah */
    TR(0x03b89); if (ZF) goto L03b8d; /* 015b:25d9 je 0x3b8d */
    TR(0x03b8b); CYC(8); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:25db dec ah */
L03b8d:
    TR(0x03b8d); CYC(23); PUSH(0x25e0); goto L01923; /* 015b:25dd call 0x1923 */
L03b90:
    TR(0x03b90); CYC(15); goto L03bcc; /* 015b:25e0 jmp 0x3bcc */
L03b92:
    TR(0x03b92); CYC(20); /* 015b:25e2 cmp al, 9 */
    TR(0x03b94); if (AL != 0x9) goto L03bab; /* 015b:25e4 jne 0x3bab */
L03b96:
    TR(0x03b96); CYC(31); AL = 0x20; /* 015b:25e6 mov al, 0x20 */
    TR(0x03b98); PUSH(0x25eb); goto L048cd; /* 015b:25e8 call 0x48cd */
L03b9b:
    TR(0x03b9b); CYC(23); PUSH(0x25ee); goto L0191d; /* 015b:25eb call 0x191d */
L03b9e:
    TR(0x03b9e); CYC(24); { uint8_t a_ = AH, b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:25ee cmp ah, 0xff */
    TR(0x03ba1); if (ZF) goto L03ba8; /* 015b:25f1 je 0x3ba8 */
    TR(0x03ba3); CYC(24); { uint8_t a_ = AH, b_ = 0x7; unsigned r_ = (unsigned)(a_ & b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:25f3 and ah, 7 */
    TR(0x03ba6); if (!ZF) goto L03b96; /* 015b:25f6 jne 0x3b96 */
L03ba8:
    TR(0x03ba8); CYC(28); AL = 0x9; /* 015b:25f8 mov al, 9 */
    TR(0x03baa); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:25fa ret  */
L03bab:
    TR(0x03bab); CYC(20); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:25fb cmp al, 0x20 */
    TR(0x03bad); if (CF) goto L03bcc; /* 015b:25fd jb 0x3bcc */
L03baf:
    TR(0x03baf); CYC(23); PUSH(0x2602); goto L0191d; /* 015b:25ff call 0x191d */
L03bb2:
    TR(0x03bb2); CYC(36); /* 015b:2602 cmp byte ptr [0x602], 0xff */
    TR(0x03bb7); if (RB(DS_, 0x602) == 0xff) goto L03bc2; /* 015b:2607 je 0x3bc2 */
L03bb9:
    TR(0x03bb9); CYC(28); /* 015b:2609 cmp ah, byte ptr [0x602] */
    TR(0x03bbd); if (AH != RB(DS_, 0x602)) goto L03bc2; /* 015b:260d jne 0x3bc2 */
    TR(0x03bbf); CYC(23); PUSH(0x2612); goto L04d54; /* 015b:260f call 0x4d54 */
L03bc2:
    TR(0x03bc2); CYC(24); { uint8_t a_ = AH, b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:2612 cmp ah, 0xff */
    TR(0x03bc5); if (ZF) goto L03bcc; /* 015b:2615 je 0x3bcc */
L03bc7:
    TR(0x03bc7); CYC(8); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:2617 inc ah */
L03bc9:
    TR(0x03bc9); CYC(23); PUSH(0x261c); goto L01923; /* 015b:2619 call 0x1923 */
L03bcc:
    TR(0x03bcc); CYC(15); goto L01afc; /* 015b:261c jmp 0x1afc */
L03bcf:
    TR(0x03bcf); CYC(15); goto L0191d; /* 015b:261f jmp 0x191d */
L03bd2:
    TR(0x03bd2); CYC(36); AH = RB(DS_, 0x602); /* 015b:2622 mov ah, byte ptr [0x602] */
    TR(0x03bd6); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2626 ret  */

/* ---- f_015b_262b */
L03bdb:
    TR(0x03bdb); CYC(23); PUSH(0x262e); goto L02141; /* 015b:262b call 0x2141 */
L03bde:
    TR(0x03bde); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:262e retf  */

/* ---- f_015b_2641 */
L03bf1:
    TR(0x03bf1); CYC(98); WB(DS_, 0x668, 0x0); /* 015b:2641 mov byte ptr [0x668], 0 */
    TR(0x03bf6); WW(DS_, 0x62c, 0x0); /* 015b:2646 mov word ptr [0x62c], 0 */
    TR(0x03bfc); WB(DS_, 0x669, 0x0); /* 015b:264c mov byte ptr [0x669], 0 */
    TR(0x03c01); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:2651 retf  */
L03c46:
    TR(0x03c46); CYC(212); PUSH(BX); /* 015b:2696 push bx */
    TR(0x03c47); PUSH(CX); /* 015b:2697 push cx */
    TR(0x03c48); PUSH(DX); /* 015b:2698 push dx */
    TR(0x03c49); PUSH(SI); /* 015b:2699 push si */
    TR(0x03c4a); PUSH(DI); /* 015b:269a push di */
    TR(0x03c4b); PUSH(BP); /* 015b:269b push bp */
    TR(0x03c4c); WW(DS_, 0x672, AX); /* 015b:269c mov word ptr [0x672], ax */
    TR(0x03c4f); AX = 0; /* 015b:269f xor ax, ax */
    TR(0x03c51); PUSH(AX); /* 015b:26a1 push ax */
    TR(0x03c52); PUSH(AX); /* 015b:26a2 push ax */
    TR(0x03c53); AX = RW(DS_, BX); /* 015b:26a3 mov ax, word ptr [bx] */
    TR(0x03c55); BX = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:26a5 mov bx, word ptr [bx + 2] */
    TR(0x03c58); PUSH(BX); /* 015b:26a8 push bx */
    TR(0x03c59); PUSH(AX); /* 015b:26a9 push ax */
L03c5a:
    TR(0x03c5a); CYC(80); AX = POP(); /* 015b:26aa pop ax */
    TR(0x03c5b); WW(DS_, 0x674, AX); /* 015b:26ab mov word ptr [0x674], ax */
    TR(0x03c5e); BX = POP(); /* 015b:26ae pop bx */
    TR(0x03c5f); WW(DS_, 0x676, BX); /* 015b:26af mov word ptr [0x676], bx */
    TR(0x03c63); BX |= BX; /* 015b:26b3 or bx, bx */
    TR(0x03c65); if ((uint16_t)BX != 0) goto L03c72; /* 015b:26b5 jne 0x3c72 */
L03c67:
    TR(0x03c67); CYC(95); BP = POP(); /* 015b:26b7 pop bp */
    TR(0x03c68); DI = POP(); /* 015b:26b8 pop di */
    TR(0x03c69); SI = POP(); /* 015b:26b9 pop si */
    TR(0x03c6a); DX = POP(); /* 015b:26ba pop dx */
    TR(0x03c6b); CX = POP(); /* 015b:26bb pop cx */
    TR(0x03c6c); BX = POP(); /* 015b:26bc pop bx */
    TR(0x03c6d); PUSH(0x26c0); goto L0460f; /* 015b:26bd call 0x460f */
L03c70:
    TR(0x03c70); CYC(46); AX = POP(); /* 015b:26c0 pop ax */
    TR(0x03c71); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:26c1 retf  */
L03c72:
    TR(0x03c72); CYC(23); PUSH(0x26c5); goto L03cc8; /* 015b:26c2 call 0x3cc8 */
L03c75:
    TR(0x03c75); CYC(12); if (ZF) goto L03c5a; /* 015b:26c5 je 0x3c5a */
L03c77:
    TR(0x03c77); CYC(34); AL += AL; /* 015b:26c7 add al, al */
    TR(0x03c79); CL = AL; /* 015b:26c9 mov cl, al */
    TR(0x03c7b); BX = RW(DS_, 0x672); /* 015b:26cb mov bx, word ptr [0x672] */
L03c7f:
    TR(0x03c7f); CYC(34); AL = RB(CS_, BX); /* 015b:26cf mov al, byte ptr cs:[bx] */
    TR(0x03c82); AL += AL; /* 015b:26d2 add al, al */
    TR(0x03c84); if ((uint8_t)AL == 0) goto L03cf7; /* 015b:26d4 je 0x3cf7 */
L03c86:
    TR(0x03c86); CYC(20); /* 015b:26d6 cmp cl, al */
    TR(0x03c88); if (CL == AL) goto L03c8f; /* 015b:26d8 je 0x3c8f */
L03c8a:
    TR(0x03c8a); CYC(27); BX += 0x3; /* 015b:26da add bx, 3 */
    TR(0x03c8d); goto L03c7f; /* 015b:26dd jmp 0x3c7f */
L03c8f:
    TR(0x03c8f); CYC(69); CX = 0x26c2; /* 015b:26df mov cx, 0x26c2 */
    TR(0x03c92); PUSH(CX); /* 015b:26e2 push cx */
    TR(0x03c93); AL = RB(CS_, BX); /* 015b:26e3 mov al, byte ptr cs:[bx] */
    TR(0x03c96); CL = AL; /* 015b:26e6 mov cl, al */
    TR(0x03c98); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:26e8 add al, al */
    TR(0x03c9a); if (!CF) goto L03cbe; /* 015b:26ea jae 0x3cbe */
L03c9c:
    TR(0x03c9c); CYC(77); AL |= AL; /* 015b:26ec or al, al */
    TR(0x03c9e); AL >>= 1; /* 015b:26ee shr al, 1 */
    TR(0x03ca0); CL = AL; /* 015b:26f0 mov cl, al */
    TR(0x03ca2); PUSH(CX); /* 015b:26f2 push cx */
    TR(0x03ca3); PUSH(BX); /* 015b:26f3 push bx */
    TR(0x03ca4); PUSH(0x26f7); goto L03cc8; /* 015b:26f4 call 0x3cc8 */
L03ca7:
    TR(0x03ca7); CYC(24); DX = 0x1; /* 015b:26f7 mov dx, 1 */
    TR(0x03caa); if (ZF) goto L03cba; /* 015b:26fa je 0x3cba */
L03cac:
    TR(0x03cac); CYC(23); PUSH(0x26ff); goto L03d40; /* 015b:26fc call 0x3d40 */
L03caf:
    TR(0x03caf); CYC(12); if (!CF) goto L03cb7; /* 015b:26ff jae 0x3cb7 */
L03cb1:
    TR(0x03cb1); CYC(23); PUSH(0x2704); goto L03cfd; /* 015b:2701 call 0x3cfd */
L03cb4:
    TR(0x03cb4); CYC(19); CF = 1; /* 015b:2704 stc  */
    TR(0x03cb5); goto L03cbc; /* 015b:2705 jmp 0x3cbc */
L03cb7:
    TR(0x03cb7); CYC(23); PUSH(0x270a); goto L03cee; /* 015b:2707 call 0x3cee */
L03cba:
    TR(0x03cba); CYC(8); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:270a or al, al */
L03cbc:
    TR(0x03cbc); CYC(24); BX = POP(); /* 015b:270c pop bx */
    TR(0x03cbd); CX = POP(); /* 015b:270d pop cx */
L03cbe:
    TR(0x03cbe); CYC(16); jkey = 0x015b0 + RW(CS_, (uint16_t)(BX + 0x1)); goto dispatch; /* 015b:270e jmp word ptr cs:[bx + 1] */

/* ---- f_015b_2712 */
L03cc2:
    TR(0x03cc2); CYC(23); PUSH(0x2715); goto L03cc8; /* 015b:2712 call 0x3cc8 */
L03cc5:
    TR(0x03cc5); CYC(12); if (ZF) goto L03cf7; /* 015b:2715 je 0x3cf7 */
L03cc7:
    TR(0x03cc7); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2717 ret  */

/* ---- f_015b_2718 */
L03cc8:
    TR(0x03cc8); CYC(15); PUSH(BX); /* 015b:2718 push bx */
L03cc9:
    TR(0x03cc9); CYC(40); { uint16_t a_ = RW(DS_, 0x674), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2719 cmp word ptr [0x674], 0 */
    TR(0x03cce); if (ZF) goto L03cec; /* 015b:271e je 0x3cec */
L03cd0:
    TR(0x03cd0); CYC(106); WW(DS_, 0x674, (uint16_t)(RW(DS_, 0x674) - 1)); /* 015b:2720 dec word ptr [0x674] */
    TR(0x03cd4); BX = RW(DS_, 0x676); /* 015b:2724 mov bx, word ptr [0x676] */
    TR(0x03cd8); AL = RB(DS_, BX); /* 015b:2728 mov al, byte ptr [bx] */
    TR(0x03cda); WW(DS_, 0x676, (uint16_t)(RW(DS_, 0x676) + 1)); /* 015b:272a inc word ptr [0x676] */
    TR(0x03cde); /* 015b:272e cmp al, 0x20 */
    TR(0x03ce0); if (AL == 0x20) goto L03cc9; /* 015b:2730 je 0x3cc9 */
L03ce2:
    TR(0x03ce2); CYC(20); /* 015b:2732 cmp al, 0x3b */
    TR(0x03ce4); if (AL == 0x3b) goto L03cc9; /* 015b:2734 je 0x3cc9 */
L03ce6:
    TR(0x03ce6); CYC(20); { uint8_t a_ = AL, b_ = 0x61; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2736 cmp al, 0x61 */
    TR(0x03ce8); if (CF) goto L03cec; /* 015b:2738 jb 0x3cec */
    TR(0x03cea); CYC(8); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:273a sub al, 0x20 */
L03cec:
    TR(0x03cec); CYC(32); BX = POP(); /* 015b:273c pop bx */
    TR(0x03ced); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:273d ret  */

/* ---- f_015b_273e */
L03cee:
    TR(0x03cee); CYC(54); WW(DS_, 0x674, (uint16_t)(RW(DS_, 0x674) + 1)); /* 015b:273e inc word ptr [0x674] */
    TR(0x03cf2); { uint16_t a_ = RW(DS_, 0x676), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x676, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2742 dec word ptr [0x676] */
L03cf6:
    TR(0x03cf6); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2746 ret  */
L03cf7:
    TR(0x03cf7); CYC(15); goto L02635; /* 015b:2747 jmp 0x2635 */

/* ---- f_015b_274a */
L03cfa:
    TR(0x03cfa); CYC(23); PUSH(0x274d); goto L03cc2; /* 015b:274a call 0x3cc2 */

/* ---- f_015b_274d */
L03cfd:
    TR(0x03cfd); CYC(20); /* 015b:274d cmp al, 0x3d */
    TR(0x03cff); if (AL == 0x3d) goto L03d79; /* 015b:274f je 0x3d79 */
L03d01:
    TR(0x03d01); CYC(20); /* 015b:2751 cmp al, 0x2b */
    TR(0x03d03); if (AL == 0x2b) goto L03cfa; /* 015b:2753 je 0x3cfa */
L03d05:
    TR(0x03d05); CYC(20); /* 015b:2755 cmp al, 0x2d */
    TR(0x03d07); if (AL != 0x2d) goto L03d0f; /* 015b:2757 jne 0x3d0f */
    TR(0x03d09); CYC(23); PUSH(0x275c); goto L03cfa; /* 015b:2759 call 0x3cfa */
L03d0c:
    TR(0x03d0c); CYC(28); { uint16_t a_ = DX, b_ = 1; unsigned r_ = 0u - a_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (a_ != 0);   OF = (a_ == 0x8000); } /* 015b:275c neg dx */
    TR(0x03d0e); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:275e ret  */

/* ---- f_015b_275f */
L03d0f:
    TR(0x03d0f); CYC(24); DX = 0x0; /* 015b:275f mov dx, 0 */
    TR(0x03d12); CX = 0x5; /* 015b:2762 mov cx, 5 */
L03d15:
    TR(0x03d15); CYC(20); { uint8_t a_ = AL, b_ = 0x2c; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:2765 cmp al, 0x2c */
    TR(0x03d17); if (ZF) goto L03cee; /* 015b:2767 je 0x3cee */
L03d19:
    TR(0x03d19); CYC(20); { uint8_t a_ = AL, b_ = 0x3b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2769 cmp al, 0x3b */
    TR(0x03d1b); if (ZF) goto L03cf6; /* 015b:276b je 0x3cf6 */
L03d1d:
    TR(0x03d1d); CYC(20); { uint8_t a_ = AL, b_ = 0x3a; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:276d cmp al, 0x3a */
    TR(0x03d1f); if (!CF) goto L03cee; /* 015b:276f jae 0x3cee */
L03d21:
    TR(0x03d21); CYC(20); { uint8_t a_ = AL, b_ = 0x30; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:2771 cmp al, 0x30 */
    TR(0x03d23); if (CF) goto L03cee; /* 015b:2773 jb 0x3cee */
L03d25:
    TR(0x03d25); CYC(56); BX = DX; /* 015b:2775 mov bx, dx */
    TR(0x03d27); BX += BX; /* 015b:2777 add bx, bx */
    TR(0x03d29); BX += BX; /* 015b:2779 add bx, bx */
    TR(0x03d2b); BX += DX; /* 015b:277b add bx, dx */
    TR(0x03d2d); BX += BX; /* 015b:277d add bx, bx */
    TR(0x03d2f); AL -= 0x30; /* 015b:277f sub al, 0x30 */
    TR(0x03d31); AH = 0x0; /* 015b:2781 mov ah, 0 */
L03d33:
    TR(0x03d33); CYC(39); BX += AX; /* 015b:2783 add bx, ax */
    TR(0x03d35); { uint16_t t_ = BX; BX = DX; DX = t_; } /* 015b:2785 xchg bx, dx */
    TR(0x03d37); PUSH(0x278a); goto L03cc8; /* 015b:2787 call 0x3cc8 */
L03d3a:
    TR(0x03d3a); CYC(12); if (ZF) goto L03cf6; /* 015b:278a je 0x3cf6 */
L03d3c:
    TR(0x03d3c); CYC(17); if (--CX) goto L03d15; /* 015b:278c loop 0x3d15 */
    TR(0x03d3e); CYC(15); goto L03cf7; /* 015b:278e jmp 0x3cf7 */

/* ---- f_015b_2790 */
L03d40:
    TR(0x03d40); CYC(20); { uint8_t a_ = AL, b_ = 0x41; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2790 cmp al, 0x41 */
    TR(0x03d42); if (CF) goto L03d47; /* 015b:2792 jb 0x3d47 */
    TR(0x03d44); CYC(12); { uint8_t a_ = AL, b_ = 0x5b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2794 cmp al, 0x5b */
    TR(0x03d46); CF = !CF; /* 015b:2796 cmc  */
L03d47:
    TR(0x03d47); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2797 ret  */

/* ---- f_015b_2798 */
L03d48:
    TR(0x03d48); CYC(40); /* 015b:2798 cmp word ptr [0x674], 3 */
    TR(0x03d4d); if (RW(DS_, 0x674) < 0x3) goto L03cf7; /* 015b:279d jb 0x3cf7 */
    TR(0x03d4f); CYC(134); BX = RW(DS_, 0x676); /* 015b:279f mov bx, word ptr [0x676] */
    TR(0x03d53); AH = RB(DS_, BX); /* 015b:27a3 mov ah, byte ptr [bx] */
    TR(0x03d55); BX = RW(DS_, (uint16_t)(BX + 0x1)); /* 015b:27a5 mov bx, word ptr [bx + 1] */
    TR(0x03d58); SI = BX; /* 015b:27a8 mov si, bx */
    TR(0x03d5a); WW(DS_, 0x676, (uint16_t)(RW(DS_, 0x676) + 0x3)); /* 015b:27aa add word ptr [0x676], 3 */
    TR(0x03d5f); { uint16_t a_ = RW(DS_, 0x674), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   WW(DS_, 0x674, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:27af sub word ptr [0x674], 3 */
    TR(0x03d64); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:27b4 ret  */
L03d79:
    TR(0x03d79); CYC(23); PUSH(0x27cc); goto L03d48; /* 015b:27c9 call 0x3d48 */
L03d7c:
    TR(0x03d7c); CYC(24); { uint8_t a_ = AH, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:27cc cmp ah, 2 */
    TR(0x03d7f); if (!ZF) goto L03d84; /* 015b:27cf jne 0x3d84 */
    TR(0x03d81); CYC(38); DX = RW(DS_, BX); /* 015b:27d1 mov dx, word ptr [bx] */
    TR(0x03d83); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:27d3 ret  */
L03d84:
    TR(0x03d84); CYC(40); PUSH(RW(DS_, 0xaa)); /* 015b:27d4 push word ptr [0xaa] */
    TR(0x03d88); /* 015b:27d8 cmp ah, 4 */
    TR(0x03d8b); if (AH == 0x4) goto L03d99; /* 015b:27db je 0x3d99 */
    TR(0x03d8d); CYC(24); /* 015b:27dd cmp ah, 8 */
    TR(0x03d90); if (AH != 0x8) goto L03da5; /* 015b:27e0 jne 0x3da5 */
    TR(0x03d92); CYC(20); PUSH(CS_); PUSH(0x27e7); CS_ = SEG(0x15b); goto L03a00; /* 015b:27e2 lcall 0x15b, 0x2450 */
L03d97:
    TR(0x03d97); CYC(15); goto L03d9e; /* 015b:27e7 jmp 0x3d9e */
L03d99:
    TR(0x03d99); CYC(20); PUSH(CS_); PUSH(0x27ee); CS_ = SEG(0x15b); goto L039f3; /* 015b:27e9 lcall 0x15b, 0x2443 */
L03d9e:
    TR(0x03d9e); CYC(44); { uint16_t t_ = POP(); WW(DS_, 0xaa, t_); } /* 015b:27ee pop word ptr [0xaa] */
    TR(0x03da2); DX = BX; /* 015b:27f2 mov dx, bx */
    TR(0x03da4); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:27f4 ret  */
L03da5:
    TR(0x03da5); CYC(15); goto L02644; /* 015b:27f5 jmp 0x2644 */

/* ---- f_015b_27f8 */
L03da8:
    TR(0x03da8); CYC(42); AX = RW(DS_, 0x685); /* 015b:27f8 mov ax, word ptr [0x685] */
    TR(0x03dab); { uint16_t a_ = AX, b_ = 0x50; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:27fb cmp ax, 0x50 */
    TR(0x03dae); if (!CF) goto L03db6; /* 015b:27fe jae 0x3db6 */
    TR(0x03db0); CYC(19); CF = 1; /* 015b:2800 stc  */
    TR(0x03db1); goto L03dc8; /* 015b:2801 jmp 0x3dc8 */
L03db3:
    TR(0x03db3); CYC(18); AX = RW(DS_, 0x685); /* 015b:2803 mov ax, word ptr [0x685] */
L03db6:
    TR(0x03db6); CYC(24); /* 015b:2806 cmp ah, 0x20 */
    TR(0x03db9); if (AH < 0x20) goto L03dc2; /* 015b:2809 jb 0x3dc2 */
L03dbb:
    TR(0x03dbb); CYC(50); { uint8_t a_ = AH, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:280b sub ah, 0x20 */
    TR(0x03dbe); WW(DS_, 0x685, AX); /* 015b:280e mov word ptr [0x685], ax */
    TR(0x03dc1); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2811 ret  */
L03dc2:
    TR(0x03dc2); CYC(30); { uint16_t a_ = AX, b_ = 0x1fb0; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2812 add ax, 0x1fb0 */
    TR(0x03dc5); WW(DS_, 0x685, AX); /* 015b:2815 mov word ptr [0x685], ax */
L03dc8:
    TR(0x03dc8); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2818 ret  */

/* ---- f_015b_2819 */
L03dc9:
    TR(0x03dc9); CYC(42); AX = RW(DS_, 0x685); /* 015b:2819 mov ax, word ptr [0x685] */
    TR(0x03dcc); { uint16_t a_ = AX, b_ = 0x3ef0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:281c cmp ax, 0x3ef0 */
    TR(0x03dcf); if (CF) goto L03dd7; /* 015b:281f jb 0x3dd7 */
    TR(0x03dd1); CYC(19); CF = 1; /* 015b:2821 stc  */
    TR(0x03dd2); goto L03de9; /* 015b:2822 jmp 0x3de9 */

/* ---- f_015b_2824 */
L03dd4:
    TR(0x03dd4); CYC(18); AX = RW(DS_, 0x685); /* 015b:2824 mov ax, word ptr [0x685] */
L03dd7:
    TR(0x03dd7); CYC(12); { uint8_t a_ = AH, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 015b:2827 cmp ah, 0x20 */
L03dda:
    TR(0x03dda); CYC(12); if (CF) goto L03de3; /* 015b:282a jb 0x3de3 */
L03ddc:
    TR(0x03ddc); CYC(12); { uint16_t a_ = AX, b_ = 0x1fb0; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:282c sub ax, 0x1fb0 */
L03ddf:
    TR(0x03ddf); CYC(18); WW(DS_, 0x685, AX); /* 015b:282f mov word ptr [0x685], ax */
L03de2:
    TR(0x03de2); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2832 ret  */
L03de3:
    TR(0x03de3); CYC(12); { uint8_t a_ = AH, b_ = 0x20; unsigned r_ = (unsigned)a_ + b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:2833 add ah, 0x20 */
L03de6:
    TR(0x03de6); CYC(18); WW(DS_, 0x685, AX); /* 015b:2836 mov word ptr [0x685], ax */
L03de9:
    TR(0x03de9); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2839 ret  */
L03dea:
    TR(0x03dea); CYC(60); AL = CL; /* 015b:283a mov al, cl */
    TR(0x03dec); CL = RB(DS_, 0x87); /* 015b:283c mov cl, byte ptr [0x87] */
    TR(0x03df0); { uint8_t a_ = RB(DS_, 0x683); unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     WB(DS_, 0x683, r_);     CF = (r_ >> 7) & 1;     OF = ((r_ >> 7) ^ (r_ >> 6)) & 1;   } } /* 015b:2840 ror byte ptr [0x683], cl */
    TR(0x03df4); CL = AL; /* 015b:2844 mov cl, al */
    TR(0x03df6); if (CF) goto L03df9; /* 015b:2846 jb 0x3df9 */
L03df8:
    TR(0x03df8); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2848 ret  */
L03df9:
    TR(0x03df9); CYC(47); { uint16_t a_ = RW(DS_, 0x685), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WW(DS_, 0x685, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2849 inc word ptr [0x685] */
    TR(0x03dfd); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:284d ret  */

/* ---- f_015b_284e */
L03dfe:
    TR(0x03dfe); CYC(24); AL = CL; /* 015b:284e mov al, cl */
    TR(0x03e00); CL = RB(DS_, 0x87); /* 015b:2850 mov cl, byte ptr [0x87] */
L03e04:
    TR(0x03e04); CYC(36); { uint8_t a_ = RB(DS_, 0x683); unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ << k_) | (a_ >> (8 - k_))) : a_;     WB(DS_, 0x683, r_);     CF = r_ & 1;     OF = ((r_ >> 7) & 1) ^ CF;   } } /* 015b:2854 rol byte ptr [0x683], cl */
    TR(0x03e08); CL = AL; /* 015b:2858 mov cl, al */
    TR(0x03e0a); if (CF) goto L03e0d; /* 015b:285a jb 0x3e0d */
L03e0c:
    TR(0x03e0c); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:285c ret  */
L03e0d:
    TR(0x03e0d); CYC(47); { uint16_t a_ = RW(DS_, 0x685), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x685, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:285d dec word ptr [0x685] */
    TR(0x03e11); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2861 ret  */

/* ---- f_015b_2885 */
L03e35:
    TR(0x03e35); CYC(60); SI = ES_; /* 015b:2885 mov si, es */
    TR(0x03e37); AX = 0xb800; /* 015b:2887 mov ax, 0xb800 */
    TR(0x03e3a); ES_ = AX; /* 015b:288a mov es, ax */
    TR(0x03e3c); BX = RW(DS_, 0x685); /* 015b:288c mov bx, word ptr [0x685] */
    TR(0x03e40); AL = RB(ES_, BX); /* 015b:2890 mov al, byte ptr es:[bx] */
L03e43:
    TR(0x03e43); CYC(84); AL ^= RB(DS_, 0x678); /* 015b:2893 xor al, byte ptr [0x678] */
    TR(0x03e47); AL &= RB(DS_, 0x683); /* 015b:2897 and al, byte ptr [0x683] */
    TR(0x03e4b); { uint8_t a_ = RB(ES_, BX), b_ = AL; unsigned r_ = (unsigned)(a_ ^ b_);   WB(ES_, BX, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:289b xor byte ptr es:[bx], al */
    TR(0x03e4e); ES_ = SI; /* 015b:289e mov es, si */
    TR(0x03e50); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:28a0 ret  */

/* ---- f_015b_28a1 */
L03e51:
    TR(0x03e51); CYC(23); PUSH(CX); /* 015b:28a1 push cx */
    TR(0x03e52); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;   } } /* 015b:28a2 shr dx, 1 */
L03e54:
    TR(0x03e54); CYC(12); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 015b:28a4 lahf  */
    TR(0x03e55); BX = DX; /* 015b:28a5 mov bx, dx */
L03e57:
    TR(0x03e57); CYC(8); CL = 0x2; /* 015b:28a7 mov cl, 2 */
L03e59:
    TR(0x03e59); CYC(28); DX <<= (CL & 0x1f); /* 015b:28a9 shl dx, cl */
    TR(0x03e5b); DX += BX; /* 015b:28ab add dx, bx */
    TR(0x03e5d); CL = 0x4; /* 015b:28ad mov cl, 4 */
L03e5f:
    TR(0x03e5f); CYC(12); DX <<= (CL & 0x1f); /* 015b:28af shl dx, cl */
L03e61:
    TR(0x03e61); CYC(16); CF = AH & 1; ZF = (AH >> 6) & 1; SF = (AH >> 7) & 1; /* 015b:28b1 sahf  */
    TR(0x03e62); if (!CF) goto L03e68; /* 015b:28b2 jae 0x3e68 */
L03e64:
    TR(0x03e64); CYC(16); DX += 0x2000; /* 015b:28b4 add dx, 0x2000 */
L03e68:
    TR(0x03e68); CYC(30); WW(DS_, 0x685, DX); /* 015b:28b8 mov word ptr [0x685], dx */
    TR(0x03e6c); DX = POP(); /* 015b:28bc pop dx */
L03e6d:
    TR(0x03e6d); CYC(44); CL = DL; /* 015b:28bd mov cl, dl */
    TR(0x03e6f); /* 015b:28bf test byte ptr [0x87], 1 */
    TR(0x03e74); if ((uint8_t)(RB(DS_, 0x87) & 0x1) == 0) goto L03e89; /* 015b:28c4 je 0x3e89 */
    TR(0x03e76); CYC(114); CL &= 0x7; /* 015b:28c6 and cl, 7 */
    TR(0x03e79); AL = 0x80; /* 015b:28c9 mov al, 0x80 */
    TR(0x03e7b); AL >>= (CL & 0x1f); /* 015b:28cb shr al, cl */
    TR(0x03e7d); WB(DS_, 0x683, AL); /* 015b:28cd mov byte ptr [0x683], al */
    TR(0x03e80); CL = 0x3; /* 015b:28d0 mov cl, 3 */
    TR(0x03e82); DX >>= (CL & 0x1f); /* 015b:28d2 shr dx, cl */
    TR(0x03e84); { uint16_t a_ = RW(DS_, 0x685), b_ = DX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0x685, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:28d4 add word ptr [0x685], dx */
    TR(0x03e88); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:28d8 ret  */
L03e89:
    TR(0x03e89); CYC(12); CL &= 0x3; /* 015b:28d9 and cl, 3 */
L03e8c:
    TR(0x03e8c); CYC(28); CL += CL; /* 015b:28dc add cl, cl */
    TR(0x03e8e); AL = 0xc0; /* 015b:28de mov al, 0xc0 */
    TR(0x03e90); AL >>= (CL & 0x1f); /* 015b:28e0 shr al, cl */
L03e92:
    TR(0x03e92); CYC(82); WB(DS_, 0x683, AL); /* 015b:28e2 mov byte ptr [0x683], al */
    TR(0x03e95); CL = 0x2; /* 015b:28e5 mov cl, 2 */
    TR(0x03e97); DX >>= (CL & 0x1f); /* 015b:28e7 shr dx, cl */
    TR(0x03e99); { uint16_t a_ = RW(DS_, 0x685), b_ = DX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0x685, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:28e9 add word ptr [0x685], dx */
    TR(0x03e9d); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:28ed ret  */

/* ---- f_015b_28ee */
L03e9e:
    TR(0x03e9e); CYC(20); { uint8_t a_ = AL, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:28ee cmp al, 4 */
    TR(0x03ea0); if (!CF) goto L03eba; /* 015b:28f0 jae 0x3eba */
L03ea2:
    TR(0x03ea2); CYC(36); { uint8_t a_ = RB(DS_, 0x87), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1); } /* 015b:28f2 test byte ptr [0x87], 1 */
    TR(0x03ea7); if (ZF) goto L03eb2; /* 015b:28f7 je 0x3eb2 */
    TR(0x03ea9); CYC(54); AL &= 0x1; /* 015b:28f9 and al, 1 */
    TR(0x03eab); { uint8_t a_ = AL, b_ = 1; unsigned r_ = 0u - a_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (a_ == 0x80); } /* 015b:28fb neg al */
    TR(0x03ead); WB(DS_, 0x678, AL); /* 015b:28fd mov byte ptr [0x678], al */
    TR(0x03eb0); CF = 0; /* 015b:2900 clc  */
    TR(0x03eb1); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2901 ret  */
L03eb2:
    TR(0x03eb2); CYC(103); CL = 0x55; /* 015b:2902 mov cl, 0x55 */
    TR(0x03eb4); AX = (uint16_t)(AL * CL); CF = OF = (AH != 0); /* 015b:2904 mul cl */
    TR(0x03eb6); WB(DS_, 0x678, AL); /* 015b:2906 mov byte ptr [0x678], al */
    TR(0x03eb9); CF = 0; /* 015b:2909 clc  */
L03eba:
    TR(0x03eba); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:290a ret  */

/* ---- f_015b_290b */
L03ebb:
    TR(0x03ebb); CYC(14); AL = RB(DS_, 0x87); /* 015b:290b mov al, byte ptr [0x87] */
L03ebe:
    TR(0x03ebe); CYC(8); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:290e or al, al */
L03ec0:
    TR(0x03ec0); CYC(12); if (ZF) goto L03eef; /* 015b:2910 je 0x3eef */
L03ec2:
    TR(0x03ec2); CYC(20); CH |= CH; /* 015b:2912 or ch, ch */
    TR(0x03ec4); if ((int8_t)CH < 0) goto L03eea; /* 015b:2914 js 0x3eea */
L03ec6:
    TR(0x03ec6); CYC(12); BX = 0x280; /* 015b:2916 mov bx, 0x280 */
L03ec9:
    TR(0x03ec9); CYC(8); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 015b:2919 test al, 1 */
L03ecb:
    TR(0x03ecb); CYC(12); if (!ZF) goto L03ecf; /* 015b:291b jne 0x3ecf */
L03ecd:
    TR(0x03ecd); CYC(8); BX >>= 1; /* 015b:291d shr bx, 1 */
L03ecf:
    TR(0x03ecf); CYC(24); { uint16_t a_ = CX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1); } /* 015b:291f cmp cx, bx */
    TR(0x03ed1); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 015b:2921 lahf  */
    TR(0x03ed2); if (CF) goto L03ed7; /* 015b:2922 jb 0x3ed7 */
L03ed4:
    TR(0x03ed4); CYC(12); BX--; /* 015b:2924 dec bx */
    TR(0x03ed5); CX = BX; /* 015b:2925 mov cx, bx */
L03ed7:
    TR(0x03ed7); CYC(8); { uint8_t a_ = DH, b_ = DH; unsigned r_ = (unsigned)(a_ | b_);   DH = (uint8_t)r_;   SF = ((r_ >> 7) & 1); } /* 015b:2927 or dh, dh */
L03ed9:
    TR(0x03ed9); CYC(12); if (SF) goto L03ee7; /* 015b:2929 js 0x3ee7 */
L03edb:
    TR(0x03edb); CYC(28); { uint16_t a_ = DX, b_ = 0xc8; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:292b cmp dx, 0xc8 */
    TR(0x03edf); if (CF) goto L03ee5; /* 015b:292f jb 0x3ee5 */
    TR(0x03ee1); CYC(32); DX = 0xc7; /* 015b:2931 mov dx, 0xc7 */
    TR(0x03ee4); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2934 ret  */
L03ee5:
    TR(0x03ee5); CYC(4); CF = AH & 1; ZF = (AH >> 6) & 1; SF = (AH >> 7) & 1; /* 015b:2935 sahf  */
L03ee6:
    TR(0x03ee6); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2936 ret  */
L03ee7:
    TR(0x03ee7); CYC(28); DX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:2937 xor dx, dx */
    TR(0x03ee9); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2939 ret  */
L03eea:
    TR(0x03eea); CYC(27); CX = 0; CF = 0; ZF = 1; SF = 0; /* 015b:293a xor cx, cx */
    TR(0x03eec); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 015b:293c lahf  */
    TR(0x03eed); goto L03ed7; /* 015b:293d jmp 0x3ed7 */
L03eef:
    TR(0x03eef); CYC(15); goto L02635; /* 015b:293f jmp 0x2635 */

/* ---- f_015b_2942 */
L03ef2:
    TR(0x03ef2); CYC(60); BX = 0xd5; /* 015b:2942 mov bx, 0xd5 */
    TR(0x03ef5); DX = 0x133; /* 015b:2945 mov dx, 0x133 */
    TR(0x03ef8); { uint8_t a_ = RB(DS_, 0x87), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2948 test byte ptr [0x87], 1 */
    TR(0x03efd); if (ZF) goto L03f04; /* 015b:294d je 0x3f04 */
    TR(0x03eff); CYC(20); BX >>= 1; /* 015b:294f shr bx, 1 */
    TR(0x03f01); BX++; /* 015b:2951 inc bx */
    TR(0x03f02); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2952 add dx, dx */
L03f04:
    TR(0x03f04); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2954 ret  */

/* ---- f_015b_29d0 */
L03f80:
    TR(0x03f80); CYC(34); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 015b:29d0 lahf  */
    TR(0x03f81); BX += 0x4; /* 015b:29d1 add bx, 4 */
    TR(0x03f84); WW(DS_, 0x67d, BX); /* 015b:29d4 mov word ptr [0x67d], bx */
L03f88:
    TR(0x03f88); CYC(40); WW(DS_, 0x67a, CX); /* 015b:29d8 mov word ptr [0x67a], cx */
    TR(0x03f8c); BL = AL; /* 015b:29dc mov bl, al */
    TR(0x03f8e); AL = RB(DS_, 0x683); /* 015b:29de mov al, byte ptr [0x683] */
L03f91:
    TR(0x03f91); CYC(8); BH = 0; /* 015b:29e1 xor bh, bh */
L03f93:
    TR(0x03f93); CYC(8); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     AL = r_;     CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;     OF = ((r_ >> 7) & 1) ^ CF;   } } /* 015b:29e3 shl al, 1 */
L03f95:
    TR(0x03f95); CYC(12); if (CF) goto L03f9b; /* 015b:29e5 jb 0x3f9b */
L03f97:
    TR(0x03f97); CYC(8); BH++; /* 015b:29e7 inc bh */
L03f99:
    TR(0x03f99); CYC(15); goto L03f93; /* 015b:29e9 jmp 0x3f93 */
L03f9b:
    TR(0x03f9b); CYC(20); WB(DS_, 0x67c, BH); /* 015b:29eb mov byte ptr [0x67c], bh */
    TR(0x03f9f); CF = AH & 1; ZF = (AH >> 6) & 1; SF = (AH >> 7) & 1; /* 015b:29ef sahf  */
L03fa0:
    TR(0x03fa0); CYC(12); if (!CF) goto L03fad; /* 015b:29f0 jae 0x3fad */
L03fa2:
    TR(0x03fa2); CYC(34); BH = 0; /* 015b:29f2 xor bh, bh */
    TR(0x03fa4); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:29f4 add bx, bx */
    TR(0x03fa6); AX = RW(DS_, (uint16_t)(BX + 0xfe)); /* 015b:29f6 mov ax, word ptr [bx + 0xfe] */
L03faa:
    TR(0x03faa); CYC(18); WW(DS_, 0x681, AX); /* 015b:29fa mov word ptr [0x681], ax */
L03fad:
    TR(0x03fad); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:29fd ret  */
L03fcc:
    TR(0x03fcc); CYC(8); AL &= CH; /* 015b:2a1c and al, ch */
L03fce:
    TR(0x03fce); CYC(24); { uint8_t a_ = RB(ES_, DI), b_ = AL; unsigned r_ = (unsigned)(a_ ^ b_);   WB(ES_, DI, (uint8_t)r_);   CF = 0; } /* 015b:2a1e xor byte ptr es:[di], al */
L03fd1:
    TR(0x03fd1); CYC(4); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2a21 inc di */
L03fd2:
    TR(0x03fd2); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2a22 ret  */

/* ---- f_015b_2a23 */
L03fd3:
    TR(0x03fd3); CYC(38); PUSH(ES_); /* 015b:2a23 push es */
    TR(0x03fd4); PUSH(0x2a27); goto L040af; /* 015b:2a24 call 0x40af */
L03fd7:
    TR(0x03fd7); CYC(40); CL = (uint8_t)(0u - CL); /* 015b:2a27 neg cl */
    TR(0x03fd9); { uint8_t a_ = CL, b_ = 0x7; unsigned r_ = (unsigned)(a_ & b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:2a29 and cl, 7 */
    TR(0x03fdc); CH = CL; /* 015b:2a2c mov ch, cl */
    TR(0x03fde); if (ZF) goto L03ff6; /* 015b:2a2e je 0x3ff6 */
    TR(0x03fe0); CYC(26); AH = 0; /* 015b:2a30 xor ah, ah */
    TR(0x03fe2); AL = RB(ES_, DI); /* 015b:2a32 mov al, byte ptr es:[di] */
    TR(0x03fe5); DI++; /* 015b:2a35 inc di */
L03fe6:
    TR(0x03fe6); CYC(16); DX--; /* 015b:2a36 dec dx */
    TR(0x03fe7); if ((int16_t)DX < 0) goto L0401a; /* 015b:2a37 js 0x401a */
    TR(0x03fe9); CYC(32); CF = 1; /* 015b:2a39 stc  */
    TR(0x03fea); { uint8_t a_ = AH; unsigned c_ = CF; CF = a_ & 1; AH = (uint8_t)((a_ >> 1) | (c_ << 7)); } /* 015b:2a3a rcr ah, 1 */
    TR(0x03fec); CH--; /* 015b:2a3c dec ch */
    TR(0x03fee); if ((uint8_t)CH != 0) goto L03fe6; /* 015b:2a3e jne 0x3fe6 */
    TR(0x03ff0); CYC(28); { uint8_t a_ = AL; unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 015b:2a40 ror al, cl */
    TR(0x03ff2); AH &= AL; /* 015b:2a42 and ah, al */
    TR(0x03ff4); BL = AH; /* 015b:2a44 mov bl, ah */
L03ff6:
    TR(0x03ff6); CYC(48); BP = DX; /* 015b:2a46 mov bp, dx */
    TR(0x03ff8); DX &= 0x7; /* 015b:2a48 and dx, 7 */
    TR(0x03ffc); BP >>= 1; /* 015b:2a4c shr bp, 1 */
    TR(0x03ffe); BP >>= 1; /* 015b:2a4e shr bp, 1 */
    TR(0x04000); BP >>= 1; /* 015b:2a50 shr bp, 1 */
L04002:
    TR(0x04002); CYC(34); AL = RB(ES_, DI); /* 015b:2a52 mov al, byte ptr es:[di] */
    TR(0x04005); DI++; /* 015b:2a55 inc di */
    TR(0x04006); BP--; /* 015b:2a56 dec bp */
    TR(0x04007); if ((int16_t)BP < 0) goto L04022; /* 015b:2a57 js 0x4022 */
L04009:
    TR(0x04009); CYC(23); PUSH(0x2a5c); goto L0400e; /* 015b:2a59 call 0x400e */
L0400c:
    TR(0x0400c); CYC(15); goto L04002; /* 015b:2a5c jmp 0x4002 */

/* ---- f_015b_2a5e */
L0400e:
    TR(0x0400e); CYC(74); AH = 0; /* 015b:2a5e xor ah, ah */
    TR(0x04010); { uint16_t a_ = AX; unsigned n_ = CL & 0x1f, k_ = n_ % 16;   if (n_) { uint16_t r_ = k_ ? (uint16_t)((a_ >> k_) | (a_ << (16 - k_))) : a_;     AX = r_;   } } /* 015b:2a60 ror ax, cl */
    TR(0x04012); { uint8_t a_ = AL, b_ = BL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   CF = 0; } /* 015b:2a62 or al, bl */
    TR(0x04014); WB(DS_, SI, AL); /* 015b:2a64 mov byte ptr [si], al */
    TR(0x04016); BL = AH; /* 015b:2a66 mov bl, ah */
    TR(0x04018); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2a68 inc si */
    TR(0x04019); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2a69 ret  */
L0401a:
    TR(0x0401a); CYC(43); { uint8_t a_ = AL; unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 015b:2a6a ror al, cl */
    TR(0x0401c); { uint8_t a_ = AL, b_ = AH; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   CF = 0; } /* 015b:2a6c and al, ah */
    TR(0x0401e); BL = AL; /* 015b:2a6e mov bl, al */
    TR(0x04020); goto L04046; /* 015b:2a70 jmp 0x4046 */
L04022:
    TR(0x04022); CYC(60); { uint8_t t_ = CL; CL = DL; DL = t_; } /* 015b:2a72 xchg cl, dl */
    TR(0x04024); AH = 0xff; /* 015b:2a74 mov ah, 0xff */
    TR(0x04026); AH >>= (CL & 0x1f); /* 015b:2a76 shr ah, cl */
    TR(0x04028); { uint8_t a_ = AH, b_ = 0xff; unsigned r_ = (unsigned)(a_ ^ b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:2a78 xor ah, 0xff */
    TR(0x0402b); CL = DL; /* 015b:2a7b mov cl, dl */
    TR(0x0402d); if (ZF) goto L04042; /* 015b:2a7d je 0x4042 */
    TR(0x0402f); CYC(75); AL &= AH; /* 015b:2a7f and al, ah */
    TR(0x04031); DH = AL; /* 015b:2a81 mov dh, al */
    TR(0x04033); AL = 0; /* 015b:2a83 xor al, al */
    TR(0x04035); AX >>= (CL & 0x1f); /* 015b:2a85 shr ax, cl */
    TR(0x04037); BH = AL; /* 015b:2a87 mov bh, al */
    TR(0x04039); AL = DH; /* 015b:2a89 mov al, dh */
    TR(0x0403b); PUSH(0x2a8e); goto L0400e; /* 015b:2a8b call 0x400e */
L0403e:
    TR(0x0403e); CYC(20); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2a8e or bh, bh */
    TR(0x04040); if (ZF) goto L04093; /* 015b:2a90 je 0x4093 */
L04042:
    TR(0x04042); CYC(20); { uint8_t a_ = CL, b_ = CL; unsigned r_ = (unsigned)(a_ | b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2a92 or cl, cl */
    TR(0x04044); if (ZF) goto L04093; /* 015b:2a94 je 0x4093 */
L04046:
    TR(0x04046); CYC(33); WB(DS_, SI, BL); /* 015b:2a96 mov byte ptr [si], bl */
    TR(0x04048); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2a98 inc si */
    TR(0x04049); goto L04093; /* 015b:2a99 jmp 0x4093 */

/* ---- f_015b_2a9c */
L0404c:
    TR(0x0404c); CYC(15); PUSH(ES_); /* 015b:2a9c push es */
L0404d:
    TR(0x0404d); CYC(23); PUSH(0x2aa0); goto L040af; /* 015b:2a9d call 0x40af */
L04050:
    TR(0x04050); CYC(8); CH = 0xff; /* 015b:2aa0 mov ch, 0xff */
L04052:
    TR(0x04052); CYC(12); CH >>= (CL & 0x1f); /* 015b:2aa2 shr ch, cl */
L04054:
    TR(0x04054); CYC(8); BP = DX; /* 015b:2aa4 mov bp, dx */
L04056:
    TR(0x04056); CYC(8); DH = 0xff; /* 015b:2aa6 mov dh, 0xff */
L04058:
    TR(0x04058); CYC(8); BP >>= 1; /* 015b:2aa8 shr bp, 1 */
L0405a:
    TR(0x0405a); CYC(8); BP >>= 1; /* 015b:2aaa shr bp, 1 */
L0405c:
    TR(0x0405c); CYC(8); { uint16_t a_ = BP; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BP = r_;     ZF = (r_ == 0);   } } /* 015b:2aac shr bp, 1 */
L0405e:
    TR(0x0405e); CYC(12); if (ZF) goto L0406f; /* 015b:2aae je 0x406f */
L04060:
    TR(0x04060); CYC(8); DH = CH; /* 015b:2ab0 mov dh, ch */
L04062:
    TR(0x04062); CYC(23); PUSH(0x2ab5); goto L040a2; /* 015b:2ab2 call 0x40a2 */
L04065:
    TR(0x04065); CYC(8); CH = 0xff; /* 015b:2ab5 mov ch, 0xff */
L04067:
    TR(0x04067); CYC(4); { uint16_t a_ = BP, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:2ab7 dec bp */
L04068:
    TR(0x04068); CYC(12); if (!ZF) goto L04062; /* 015b:2ab8 jne 0x4062 */
L0406a:
    TR(0x0406a); CYC(12); { uint8_t a_ = DL, b_ = 0x7; unsigned r_ = (unsigned)(a_ & b_);   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 015b:2aba and dl, 7 */
L0406d:
    TR(0x0406d); CYC(12); if (ZF) goto L04099; /* 015b:2abd je 0x4099 */
L0406f:
    TR(0x0406f); CYC(115); { uint8_t t_ = DL; DL = CL; CL = t_; } /* 015b:2abf xchg dl, cl */
    TR(0x04071); AX = 0xff00; /* 015b:2ac1 mov ax, 0xff00 */
    TR(0x04074); AH >>= (CL & 0x1f); /* 015b:2ac4 shr ah, cl */
    TR(0x04076); AH = (uint8_t)~AH; /* 015b:2ac6 not ah */
    TR(0x04078); CL = DL; /* 015b:2ac8 mov cl, dl */
    TR(0x0407a); AX >>= (CL & 0x1f); /* 015b:2aca shr ax, cl */
    TR(0x0407c); BH = AL; /* 015b:2acc mov bh, al */
    TR(0x0407e); CH &= AH; /* 015b:2ace and ch, ah */
    TR(0x04080); DH = (uint8_t)~DH; /* 015b:2ad0 not dh */
    TR(0x04082); CH |= DH; /* 015b:2ad2 or ch, dh */
    TR(0x04084); PUSH(0x2ad7); goto L040a2; /* 015b:2ad4 call 0x40a2 */
L04087:
    TR(0x04087); CYC(20); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2ad7 or bh, bh */
    TR(0x04089); if (ZF) goto L04093; /* 015b:2ad9 je 0x4093 */
    TR(0x0408b); CYC(8); CH = BH; /* 015b:2adb mov ch, bh */
L0408d:
    TR(0x0408d); CYC(8); AL = BL; /* 015b:2add mov al, bl */
L0408f:
    TR(0x0408f); CYC(23); { uint16_t o_ = RW(DS_, 0x681); PUSH(0x2ae3); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2adf call word ptr [0x681] */
L04093:
    TR(0x04093); CYC(18); WW(DS_, 0x67d, SI); /* 015b:2ae3 mov word ptr [0x67d], si */
L04097:
    TR(0x04097); CYC(12); ES_ = POP(); /* 015b:2ae7 pop es */
L04098:
    TR(0x04098); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2ae8 ret  */
L04099:
    TR(0x04099); CYC(12); { uint8_t a_ = DH, b_ = 0xff; unsigned r_ = (unsigned)(a_ ^ b_);   DH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2ae9 xor dh, 0xff */
L0409c:
    TR(0x0409c); CYC(8); CH = DH; /* 015b:2aec mov ch, dh */
L0409e:
    TR(0x0409e); CYC(12); if (ZF) goto L04093; /* 015b:2aee je 0x4093 */
L040a0:
    TR(0x040a0); CYC(15); goto L0408d; /* 015b:2af0 jmp 0x408d */

/* ---- f_015b_2af2 */
L040a2:
    TR(0x040a2); CYC(12); LODSB(DS_); /* 015b:2af2 lodsb al, byte ptr [si] */
L040a3:
    TR(0x040a3); CYC(8); AH = 0; /* 015b:2af3 xor ah, ah */
L040a5:
    TR(0x040a5); CYC(12); { uint16_t a_ = AX; unsigned n_ = CL & 0x1f, k_ = n_ % 16;   if (n_) { uint16_t r_ = k_ ? (uint16_t)((a_ >> k_) | (a_ << (16 - k_))) : a_;     AX = r_;   } } /* 015b:2af5 ror ax, cl */
L040a7:
    TR(0x040a7); CYC(8); { uint8_t a_ = AL, b_ = BL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2af7 or al, bl */
L040a9:
    TR(0x040a9); CYC(8); BL = AH; /* 015b:2af9 mov bl, ah */
L040ab:
    TR(0x040ab); CYC(16); jkey = 0x015b0 + RW(DS_, 0x681); goto dispatch; /* 015b:2afb jmp word ptr [0x681] */

/* ---- f_015b_2aff */
L040af:
    TR(0x040af); CYC(18); DX = RW(DS_, 0x67a); /* 015b:2aff mov dx, word ptr [0x67a] */
L040b3:
    TR(0x040b3); CYC(12); AX = 0xb800; /* 015b:2b03 mov ax, 0xb800 */
L040b6:
    TR(0x040b6); CYC(8); ES_ = AX; /* 015b:2b06 mov es, ax */
L040b8:
    TR(0x040b8); CYC(18); DI = RW(DS_, 0x685); /* 015b:2b08 mov di, word ptr [0x685] */
L040bc:
    TR(0x040bc); CYC(18); SI = RW(DS_, 0x67d); /* 015b:2b0c mov si, word ptr [0x67d] */
L040c0:
    TR(0x040c0); CYC(16); CL = RB(DS_, 0x67c); /* 015b:2b10 mov cl, byte ptr [0x67c] */
L040c4:
    TR(0x040c4); CYC(8); BX = 0; /* 015b:2b14 xor bx, bx */
L040c6:
    TR(0x040c6); CYC(8); CH = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:2b16 xor ch, ch */
L040c8:
    TR(0x040c8); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2b18 ret  */

/* ---- f_015b_2b19 */
L040c9:
    TR(0x040c9); CYC(36); CH = RB(DS_, 0x678); /* 015b:2b19 mov ch, byte ptr [0x678] */
    TR(0x040cd); AL |= AL; /* 015b:2b1d or al, al */
    TR(0x040cf); if ((int8_t)AL >= 0) goto L040d3; /* 015b:2b1f jns 0x40d3 */
    TR(0x040d1); CYC(8); AL = CH; /* 015b:2b21 mov al, ch */
L040d3:
    TR(0x040d3); CYC(23); PUSH(0x2b26); goto L03e9e; /* 015b:2b23 call 0x3e9e */
L040d6:
    TR(0x040d6); CYC(50); WB(DS_, 0x679, AL); /* 015b:2b26 mov byte ptr [0x679], al */
    TR(0x040d9); WB(DS_, 0x678, CH); /* 015b:2b29 mov byte ptr [0x678], ch */
    TR(0x040dd); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2b2d ret  */

/* ---- f_015b_2b2e */
L040de:
    TR(0x040de); CYC(8); AL = BH; /* 015b:2b2e mov al, bh */
L040e0:
    TR(0x040e0); CYC(28); AL ^= DL; /* 015b:2b30 xor al, dl */
    TR(0x040e2); { uint8_t a_ = AL, b_ = CH; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:2b32 and al, ch */
    TR(0x040e4); if (ZF) goto L040f1; /* 015b:2b34 je 0x40f1 */
L040e6:
    TR(0x040e6); CYC(40); AL = BH; /* 015b:2b36 mov al, bh */
    TR(0x040e8); AL ^= DH; /* 015b:2b38 xor al, dh */
    TR(0x040ea); AL &= CH; /* 015b:2b3a and al, ch */
    TR(0x040ec); BL |= AL; /* 015b:2b3c or bl, al */
    TR(0x040ee); { uint8_t a_ = BH, b_ = AL; unsigned r_ = (unsigned)(a_ ^ b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 015b:2b3e xor bh, al */
L040f0:
    TR(0x040f0); CYC(4); CF = 1; /* 015b:2b40 stc  */
L040f1:
    TR(0x040f1); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2b41 ret  */

/* ---- f_015b_2b42 */
L040f2:
    TR(0x040f2); CYC(40); CL = RB(DS_, 0x87); /* 015b:2b42 mov cl, byte ptr [0x87] */
    TR(0x040f6); { uint8_t a_ = CH; unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ << k_) | (a_ >> (8 - k_))) : a_;     CH = r_;     CF = r_ & 1;     OF = ((r_ >> 7) & 1) ^ CF;   } } /* 015b:2b46 rol ch, cl */
    TR(0x040f8); if (!CF) goto L04141; /* 015b:2b48 jae 0x4141 */
L040fa:
    TR(0x040fa); CYC(37); WB(ES_, DI, BH); /* 015b:2b4a mov byte ptr es:[di], bh */
    TR(0x040fd); PUSH(0x2b50); goto L04116; /* 015b:2b4d call 0x4116 */
L04100:
    TR(0x04100); CYC(46); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 015b:2b50 lahf  */
    TR(0x04101); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2b51 dec di */
    TR(0x04102); BH = RB(ES_, DI); /* 015b:2b52 mov bh, byte ptr es:[di] */
    TR(0x04105); CF = AH & 1; ZF = (AH >> 6) & 1; SF = (AH >> 7) & 1; /* 015b:2b55 sahf  */
    TR(0x04106); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2b56 ret  */

/* ---- f_015b_2b57 */
L04107:
    TR(0x04107); CYC(40); CL = RB(DS_, 0x87); /* 015b:2b57 mov cl, byte ptr [0x87] */
    TR(0x0410b); { uint8_t a_ = CH; unsigned n_ = CL & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     CH = r_;     CF = (r_ >> 7) & 1;     OF = ((r_ >> 7) ^ (r_ >> 6)) & 1;   } } /* 015b:2b5b ror ch, cl */
    TR(0x0410d); if (!CF) goto L04141; /* 015b:2b5d jae 0x4141 */
L0410f:
    TR(0x0410f); CYC(32); WB(ES_, DI, BH); /* 015b:2b5f mov byte ptr es:[di], bh */
    TR(0x04112); DI++; /* 015b:2b62 inc di */
    TR(0x04113); BH = RB(ES_, DI); /* 015b:2b63 mov bh, byte ptr es:[di] */

/* ---- f_015b_2b66 */
L04116:
    TR(0x04116); CYC(28); { uint16_t a_ = DI, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:2b66 test di, 0xf */
    TR(0x0411a); if (!ZF) goto L04141; /* 015b:2b6a jne 0x4141 */
L0411c:
    TR(0x0411c); CYC(16); AX = DI; /* 015b:2b6c mov ax, di */
    TR(0x0411e); CL = 0x4; /* 015b:2b6e mov cl, 4 */
L04120:
    TR(0x04120); CYC(104); SI = BX; /* 015b:2b70 mov si, bx */
    TR(0x04122); BH = AH; /* 015b:2b72 mov bh, ah */
    TR(0x04124); AX >>= (CL & 0x1f); /* 015b:2b74 shr ax, cl */
    TR(0x04126); AL &= 0xf; /* 015b:2b76 and al, 0xf */
    TR(0x04128); BH &= 0xf; /* 015b:2b78 and bh, 0xf */
    TR(0x0412b); { uint8_t a_ = AH; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     AH = r_;     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:2b7b shr ah, 1 */
    TR(0x0412d); { uint8_t a_ = AL, b_ = BH; unsigned r_ = (unsigned)a_ + b_ + CF;   AL = (uint8_t)r_; } /* 015b:2b7d adc al, bh */
    TR(0x0412f); BX = SI; /* 015b:2b7f mov bx, si */
    TR(0x04131); CX++; /* 015b:2b81 inc cx */
    TR(0x04132); AL += CL; /* 015b:2b82 add al, cl */
    TR(0x04134); { uint8_t a_ = AL, b_ = 0x19; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2b84 cmp al, 0x19 */
    TR(0x04136); if (CF) goto L0413a; /* 015b:2b86 jb 0x413a */
L04138:
    TR(0x04138); CYC(8); { uint8_t a_ = AL, b_ = 0x19; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2b88 sub al, 0x19 */
L0413a:
    TR(0x0413a); CYC(12); if (ZF) goto L04140; /* 015b:2b8a je 0x4140 */
L0413c:
    TR(0x0413c); CYC(20); { uint8_t a_ = AL, b_ = CL; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:2b8c sub al, cl */
    TR(0x0413e); if (!CF) goto L0413a; /* 015b:2b8e jae 0x413a */
L04140:
    TR(0x04140); CYC(4); CF = !CF; /* 015b:2b90 cmc  */
L04141:
    TR(0x04141); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2b91 ret  */

/* ---- f_015b_2b92 */
L04142:
    TR(0x04142); CYC(128); AX = 0xb800; /* 015b:2b92 mov ax, 0xb800 */
    TR(0x04145); ES_ = AX; /* 015b:2b95 mov es, ax */
    TR(0x04147); DI = RW(DS_, 0x685); /* 015b:2b97 mov di, word ptr [0x685] */
    TR(0x0414b); CH = RB(DS_, 0x683); /* 015b:2b9b mov ch, byte ptr [0x683] */
    TR(0x0414f); DL = RB(DS_, 0x679); /* 015b:2b9f mov dl, byte ptr [0x679] */
    TR(0x04153); DH = RB(DS_, 0x678); /* 015b:2ba3 mov dh, byte ptr [0x678] */
    TR(0x04157); BL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:2ba7 xor bl, bl */
    TR(0x04159); BH = RB(ES_, DI); /* 015b:2ba9 mov bh, byte ptr es:[di] */
    TR(0x0415c); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2bac ret  */

/* ---- f_015b_2bad */
L0415d:
    TR(0x0415d); CYC(50); PUSH(ES_); /* 015b:2bad push es */
    TR(0x0415e); BP = 0xffff; /* 015b:2bae mov bp, 0xffff */
    TR(0x04161); PUSH(0x2bb4); goto L04142; /* 015b:2bb1 call 0x4142 */
L04164:
    TR(0x04164); CYC(27); { uint16_t a_ = BP, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2bb4 inc bp */
    TR(0x04165); PUSH(0x2bb8); goto L040f2; /* 015b:2bb5 call 0x40f2 */
L04168:
    TR(0x04168); CYC(12); if (CF) goto L0416f; /* 015b:2bb8 jb 0x416f */
L0416a:
    TR(0x0416a); CYC(23); PUSH(0x2bbd); goto L040de; /* 015b:2bba call 0x40de */
L0416d:
    TR(0x0416d); CYC(12); if (CF) goto L04164; /* 015b:2bbd jb 0x4164 */
L0416f:
    TR(0x0416f); CYC(23); PUSH(0x2bc2); goto L04107; /* 015b:2bbf call 0x4107 */
L04172:
    TR(0x04172); CYC(96); WB(ES_, DI, BH); /* 015b:2bc2 mov byte ptr es:[di], bh */
    TR(0x04175); WW(DS_, 0x685, DI); /* 015b:2bc5 mov word ptr [0x685], di */
    TR(0x04179); WB(DS_, 0x683, CH); /* 015b:2bc9 mov byte ptr [0x683], ch */
    TR(0x0417d); CL = BL; /* 015b:2bcd mov cl, bl */
    TR(0x0417f); BX = BP; /* 015b:2bcf mov bx, bp */
    TR(0x04181); ES_ = POP(); /* 015b:2bd1 pop es */
    TR(0x04182); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2bd2 ret  */

/* ---- f_015b_2bd3 */
L04183:
    TR(0x04183); CYC(46); PUSH(ES_); /* 015b:2bd3 push es */
    TR(0x04184); BP = DX; /* 015b:2bd4 mov bp, dx */
    TR(0x04186); PUSH(0x2bd9); goto L04142; /* 015b:2bd6 call 0x4142 */
L04189:
    TR(0x04189); CYC(23); PUSH(0x2bdc); goto L040de; /* 015b:2bd9 call 0x40de */
L0418c:
    TR(0x0418c); CYC(12); if (CF) goto L0419b; /* 015b:2bdc jb 0x419b */
L0418e:
    TR(0x0418e); CYC(16); { uint16_t a_ = BP, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2bde dec bp */
    TR(0x0418f); if (ZF) goto L04198; /* 015b:2bdf je 0x4198 */
L04191:
    TR(0x04191); CYC(23); PUSH(0x2be4); goto L04107; /* 015b:2be1 call 0x4107 */
L04194:
    TR(0x04194); CYC(12); if (!CF) goto L04189; /* 015b:2be4 jae 0x4189 */
    TR(0x04196); CYC(8); BP = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:2be6 xor bp, bp */
L04198:
    TR(0x04198); CYC(30); PUSH(BP); /* 015b:2be8 push bp */
    TR(0x04199); goto L041be; /* 015b:2be9 jmp 0x41be */
L0419b:
    TR(0x0419b); CYC(72); WW(DS_, 0x687, DI); /* 015b:2beb mov word ptr [0x687], di */
    TR(0x0419f); WB(DS_, 0x684, CH); /* 015b:2bef mov byte ptr [0x684], ch */
    TR(0x041a3); PUSH(BP); /* 015b:2bf3 push bp */
    TR(0x041a4); BP = 0; CF = 0; /* 015b:2bf4 xor bp, bp */
    TR(0x041a6); goto L041ad; /* 015b:2bf6 jmp 0x41ad */
L041a8:
    TR(0x041a8); CYC(23); PUSH(0x2bfb); goto L040de; /* 015b:2bf8 call 0x40de */
L041ab:
    TR(0x041ab); CYC(12); if (!CF) goto L041b6; /* 015b:2bfb jae 0x41b6 */
L041ad:
    TR(0x041ad); CYC(27); { uint16_t a_ = BP, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2bfd inc bp */
    TR(0x041ae); PUSH(0x2c01); goto L04107; /* 015b:2bfe call 0x4107 */
L041b1:
    TR(0x041b1); CYC(12); if (!CF) goto L041a8; /* 015b:2c01 jae 0x41a8 */
L041b3:
    TR(0x041b3); CYC(23); PUSH(0x2c06); goto L040f2; /* 015b:2c03 call 0x40f2 */
L041b6:
    TR(0x041b6); CYC(34); WW(DS_, 0x685, DI); /* 015b:2c06 mov word ptr [0x685], di */
    TR(0x041ba); WB(DS_, 0x683, CH); /* 015b:2c0a mov byte ptr [0x683], ch */
L041be:
    TR(0x041be); CYC(12); DX = POP(); /* 015b:2c0e pop dx */
L041bf:
    TR(0x041bf); CYC(62); WB(ES_, DI, BH); /* 015b:2c0f mov byte ptr es:[di], bh */
    TR(0x041c2); CL = BL; /* 015b:2c12 mov cl, bl */
    TR(0x041c4); BX = BP; /* 015b:2c14 mov bx, bp */
    TR(0x041c6); ES_ = POP(); /* 015b:2c16 pop es */
    TR(0x041c7); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2c17 ret  */

/* ---- f_015b_2c18 */
L041c8:
    TR(0x041c8); CYC(23); PUSH(0x2c1b); goto L04d13; /* 015b:2c18 call 0x4d13 */
L041cb:
    TR(0x041cb); CYC(24); SI = 0x283a; /* 015b:2c1b mov si, 0x283a */
    TR(0x041ce); if (!CF) goto L041d3; /* 015b:2c1e jae 0x41d3 */
L041d0:
    TR(0x041d0); CYC(12); SI = 0x284e; /* 015b:2c20 mov si, 0x284e */
L041d3:
    TR(0x041d3); CYC(27); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2c23 xchg bx, ax */
    TR(0x041d4); PUSH(0x2c27); goto L04d1e; /* 015b:2c24 call 0x4d1e */
L041d7:
    TR(0x041d7); CYC(24); DI = 0x2824; /* 015b:2c27 mov di, 0x2824 */
    TR(0x041da); if (!CF) goto L041df; /* 015b:2c2a jae 0x41df */
L041dc:
    TR(0x041dc); CYC(12); DI = 0x2803; /* 015b:2c2c mov di, 0x2803 */
L041df:
    TR(0x041df); CYC(20); /* 015b:2c2f cmp ax, bx */
    TR(0x041e1); if (AX < BX) goto L041e6; /* 015b:2c31 jb 0x41e6 */
L041e3:
    TR(0x041e3); CYC(12); { uint16_t t_ = DI; DI = SI; SI = t_; } /* 015b:2c33 xchg di, si */
    TR(0x041e5); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2c35 xchg bx, ax */
L041e6:
    TR(0x041e6); CYC(97); BP = SI; /* 015b:2c36 mov bp, si */
    TR(0x041e8); WW(DS_, 0x67f, DI); /* 015b:2c38 mov word ptr [0x67f], di */
    TR(0x041ec); SI = BX; /* 015b:2c3c mov si, bx */
    TR(0x041ee); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:2c3e xchg di, ax */
    TR(0x041ef); CX = RW(DS_, 0x5fe); /* 015b:2c3f mov cx, word ptr [0x5fe] */
    TR(0x041f3); DX = RW(DS_, 0x600); /* 015b:2c43 mov dx, word ptr [0x600] */
    TR(0x041f7); PUSH(0x2c4a); goto L03e51; /* 015b:2c47 call 0x3e51 */
L041fa:
    TR(0x041fa); CYC(63); DX = SI; /* 015b:2c4a mov dx, si */
    TR(0x041fc); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f; DX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:2c4c sar dx, 1 */
    TR(0x041fe); CX = SI; /* 015b:2c4e mov cx, si */
    TR(0x04200); CX++; /* 015b:2c50 inc cx */
    TR(0x04201); PUSH(ES_); /* 015b:2c51 push es */
    TR(0x04202); AX = 0xb800; /* 015b:2c52 mov ax, 0xb800 */
    TR(0x04205); ES_ = AX; /* 015b:2c55 mov es, ax */
L04207:
    TR(0x04207); CYC(104); BX = RW(DS_, 0x685); /* 015b:2c57 mov bx, word ptr [0x685] */
    TR(0x0420b); AL = RB(ES_, BX); /* 015b:2c5b mov al, byte ptr es:[bx] */
    TR(0x0420e); AL ^= RB(DS_, 0x678); /* 015b:2c5e xor al, byte ptr [0x678] */
    TR(0x04212); AL &= RB(DS_, 0x683); /* 015b:2c62 and al, byte ptr [0x683] */
    TR(0x04216); WB(ES_, BX, (uint8_t)(RB(ES_, BX) ^ AL)); /* 015b:2c66 xor byte ptr es:[bx], al */
    TR(0x04219); DX += DI; /* 015b:2c69 add dx, di */
    TR(0x0421b); { uint16_t a_ = DX, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2c6b cmp dx, si */
L0421d:
    TR(0x0421d); CYC(12); if (CF) goto L04225; /* 015b:2c6d jb 0x4225 */
    TR(0x0421f); CYC(31); { uint16_t a_ = DX, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2c6f sub dx, si */
    TR(0x04221); { uint16_t o_ = RW(DS_, 0x67f); PUSH(0x2c75); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2c71 call word ptr [0x67f] */
L04225:
    TR(0x04225); CYC(23); { uint16_t o_ = BP; PUSH(0x2c77); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2c75 call bp */
L04227:
    TR(0x04227); CYC(17); if (--CX) goto L04207; /* 015b:2c77 loop 0x4207 */
L04229:
    TR(0x04229); CYC(32); ES_ = POP(); /* 015b:2c79 pop es */
    TR(0x0422a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2c7a ret  */

/* ---- f_015b_2eba */
L0446a:
    TR(0x0446a); CYC(15); PUSH(AX); /* 015b:2eba push ax */
L0446b:
    TR(0x0446b); CYC(15); PUSH(SI); /* 015b:2ebb push si */
L0446c:
    TR(0x0446c); CYC(4); BX++; /* 015b:2ebc inc bx */
L0446d:
    TR(0x0446d); CYC(12); BL &= 0xfe; /* 015b:2ebd and bl, 0xfe */
L04470:
    TR(0x04470); CYC(12); SI = 0x6d2; /* 015b:2ec0 mov si, 0x6d2 */
L04473:
    TR(0x04473); CYC(23); { uint8_t a_ = RB(DS_, SI), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, SI, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 015b:2ec3 inc byte ptr [si] */
L04475:
    TR(0x04475); CYC(12); if (!ZF) goto L0447a; /* 015b:2ec5 jne 0x447a */
L04477:
    TR(0x04477); CYC(14); WB(DS_, SI, 0xff); /* 015b:2ec7 mov byte ptr [si], 0xff */
L0447a:
    TR(0x0447a); CYC(18); SI = RW(DS_, 0x692); /* 015b:2eca mov si, word ptr [0x692] */
L0447e:
    TR(0x0447e); CYC(8); AX = 0; /* 015b:2ece xor ax, ax */
L04480:
    TR(0x04480); CYC(8); SI += AX; /* 015b:2ed0 add si, ax */
L04482:
    TR(0x04482); CYC(16); LODSW(DS_); /* 015b:2ed2 lodsw ax, word ptr [si] */
L04483:
    TR(0x04483); CYC(8); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 015b:2ed3 test al, 1 */
L04485:
    TR(0x04485); CYC(12); if (ZF) goto L044a5; /* 015b:2ed5 je 0x44a5 */
L04487:
    TR(0x04487); CYC(12); { uint16_t a_ = AX, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:2ed7 cmp ax, 0xffff */
L0448a:
    TR(0x0448a); CYC(12); if (ZF) goto L044c1; /* 015b:2eda je 0x44c1 */
L0448c:
    TR(0x0448c); CYC(4); AX--; /* 015b:2edc dec ax */
L0448d:
    TR(0x0448d); CYC(8); { uint16_t a_ = AX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 16) & 1); } /* 015b:2edd cmp ax, bx */
L0448f:
    TR(0x0448f); CYC(12); if (CF) goto L04480; /* 015b:2edf jb 0x4480 */
L04491:
    TR(0x04491); CYC(8); SI += BX; /* 015b:2ee1 add si, bx */
L04493:
    TR(0x04493); CYC(18); WW(DS_, 0x692, SI); /* 015b:2ee3 mov word ptr [0x692], si */
L04497:
    TR(0x04497); CYC(8); { uint16_t a_ = AX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:2ee7 sub ax, bx */
L04499:
    TR(0x04499); CYC(12); if (ZF) goto L0449e; /* 015b:2ee9 je 0x449e */
L0449b:
    TR(0x0449b); CYC(4); AX--; /* 015b:2eeb dec ax */
L0449c:
    TR(0x0449c); CYC(18); WW(DS_, SI, AX); /* 015b:2eec mov word ptr [si], ax */
L0449e:
    TR(0x0449e); CYC(8); { uint16_t a_ = SI, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2eee sub si, bx */
L044a0:
    TR(0x044a0); CYC(8); BX = SI; /* 015b:2ef0 mov bx, si */
L044a2:
    TR(0x044a2); CYC(12); SI = POP(); /* 015b:2ef2 pop si */
L044a3:
    TR(0x044a3); CYC(12); AX = POP(); /* 015b:2ef3 pop ax */
L044a4:
    TR(0x044a4); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2ef4 ret  */
L044a5:
    TR(0x044a5); CYC(60); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2ef5 xchg bx, ax */
    TR(0x044a6); SI += RW(DS_, BX); /* 015b:2ef6 add si, word ptr [bx] */
    TR(0x044a8); SI++; /* 015b:2ef8 inc si */
    TR(0x044a9); SI &= 0xfffe; /* 015b:2ef9 and si, 0xfffe */
    TR(0x044ad); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2efd xchg bx, ax */
    TR(0x044ae); goto L04482; /* 015b:2efe jmp 0x4482 */
L044b0:
    TR(0x044b0); CYC(23); PUSH(0x2f03); goto L044ff; /* 015b:2f00 call 0x44ff */
L044b3:
    TR(0x044b3); CYC(47); SI = RW(DS_, 0x692); /* 015b:2f03 mov si, word ptr [0x692] */
    TR(0x044b7); /* 015b:2f07 cmp bx, word ptr [si] */
    TR(0x044b9); if (BX <= RW(DS_, SI)) goto L04482; /* 015b:2f09 jbe 0x4482 */
    TR(0x044bb); CYC(15); goto L02647; /* 015b:2f0b jmp 0x2647 */
L044be:
    TR(0x044be); CYC(27); BX = POP(); /* 015b:2f0e pop bx */
    TR(0x044bf); goto L0447a; /* 015b:2f0f jmp 0x447a */
L044c1:
    TR(0x044c1); CYC(44); AL = 0x0; /* 015b:2f11 mov al, 0 */
    TR(0x044c3); { uint8_t t_ = RB(DS_, 0x6d2); WB(DS_, 0x6d2, AL); AL = t_; } /* 015b:2f13 xchg byte ptr [0x6d2], al */
    TR(0x044c7); /* 015b:2f17 cmp al, 6 */
    TR(0x044c9); if (AL < 0x6) goto L044b0; /* 015b:2f19 jb 0x44b0 */
L044cb:
    TR(0x044cb); CYC(51); PUSH(BX); /* 015b:2f1b push bx */
    TR(0x044cc); SI = RW(DS_, 0x608); /* 015b:2f1c mov si, word ptr [0x608] */
    TR(0x044d0); WW(DS_, 0x692, SI); /* 015b:2f20 mov word ptr [0x692], si */
L044d4:
    TR(0x044d4); CYC(8); BL = 0xff; /* 015b:2f24 mov bl, 0xff */
L044d6:
    TR(0x044d6); CYC(16); LODSW(DS_); /* 015b:2f26 lodsw ax, word ptr [si] */
L044d7:
    TR(0x044d7); CYC(12); { uint16_t a_ = AX, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:2f27 cmp ax, 0xffff */
L044da:
    TR(0x044da); CYC(12); if (ZF) goto L044be; /* 015b:2f2a je 0x44be */
L044dc:
    TR(0x044dc); CYC(8); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 015b:2f2c test al, 1 */
L044de:
    TR(0x044de); CYC(12); if (ZF) goto L044f5; /* 015b:2f2e je 0x44f5 */
L044e0:
    TR(0x044e0); CYC(12); { uint8_t a_ = BL, b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:2f30 cmp bl, 0xff */
L044e3:
    TR(0x044e3); CYC(12); if (!ZF) goto L044ec; /* 015b:2f33 jne 0x44ec */
L044e5:
    TR(0x044e5); CYC(35); BX = SI; /* 015b:2f35 mov bx, si */
    TR(0x044e7); SI += AX; /* 015b:2f37 add si, ax */
    TR(0x044e9); SI--; /* 015b:2f39 dec si */
    TR(0x044ea); goto L044d6; /* 015b:2f3a jmp 0x44d6 */
L044ec:
    TR(0x044ec); CYC(8); SI += AX; /* 015b:2f3c add si, ax */
L044ee:
    TR(0x044ee); CYC(4); SI--; /* 015b:2f3e dec si */
L044ef:
    TR(0x044ef); CYC(4); AX++; /* 015b:2f3f inc ax */
L044f0:
    TR(0x044f0); CYC(28); WW(DS_, (uint16_t)(BX + 0xfffe), (uint16_t)(RW(DS_, (uint16_t)(BX + 0xfffe)) + AX)); /* 015b:2f40 add word ptr [bx - 2], ax */
L044f3:
    TR(0x044f3); CYC(15); goto L044d6; /* 015b:2f43 jmp 0x44d6 */
L044f5:
    TR(0x044f5); CYC(56); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2f45 xchg bx, ax */
    TR(0x044f6); SI += RW(DS_, BX); /* 015b:2f46 add si, word ptr [bx] */
    TR(0x044f8); SI++; /* 015b:2f48 inc si */
    TR(0x044f9); SI &= 0xfffe; /* 015b:2f49 and si, 0xfffe */
    TR(0x044fd); goto L044d4; /* 015b:2f4d jmp 0x44d4 */

/* ---- f_015b_2f4f */
L044ff:
    TR(0x044ff); CYC(98); PUSH(AX); /* 015b:2f4f push ax */
    TR(0x04500); PUSH(BX); /* 015b:2f50 push bx */
    TR(0x04501); PUSH(SI); /* 015b:2f51 push si */
    TR(0x04502); PUSH(DI); /* 015b:2f52 push di */
    TR(0x04503); AX = 0x1; /* 015b:2f53 mov ax, 1 */
    TR(0x04506); SI = RW(DS_, 0x608); /* 015b:2f56 mov si, word ptr [0x608] */
    TR(0x0450a); DI = SI; /* 015b:2f5a mov di, si */
L0450c:
    TR(0x0450c); CYC(4); AX--; /* 015b:2f5c dec ax */
L0450d:
    TR(0x0450d); CYC(8); SI += AX; /* 015b:2f5d add si, ax */
L0450f:
    TR(0x0450f); CYC(40); LODSW(DS_); /* 015b:2f5f lodsw ax, word ptr [si] */
    TR(0x04510); /* 015b:2f60 cmp ax, 0xffff */
    TR(0x04513); if (AX == 0xffff) goto L04538; /* 015b:2f63 je 0x4538 */
L04515:
    TR(0x04515); CYC(20); /* 015b:2f65 test al, 1 */
    TR(0x04517); if ((uint8_t)(AL & 0x1) != 0) goto L0450c; /* 015b:2f67 jne 0x450c */
L04519:
    TR(0x04519); CYC(66); STOSW(); /* 015b:2f69 stosw word ptr es:[di], ax */
    TR(0x0451a); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:2f6a xchg bx, ax */
    TR(0x0451b); AX = RW(DS_, BX); /* 015b:2f6b mov ax, word ptr [bx] */
    TR(0x0451d); /* 015b:2f6d cmp si, word ptr [bx + 2] */
    TR(0x04520); if (SI != RW(DS_, (uint16_t)(BX + 0x2))) goto L0454b; /* 015b:2f70 jne 0x454b */
L04522:
    TR(0x04522); CYC(24); AX++; /* 015b:2f72 inc ax */
    TR(0x04523); /* 015b:2f73 cmp si, di */
    TR(0x04525); if (SI == DI) goto L04532; /* 015b:2f75 je 0x4532 */
L04527:
    TR(0x04527); CYC(30); WW(DS_, (uint16_t)(BX + 0x2), DI); /* 015b:2f77 mov word ptr [bx + 2], di */
    TR(0x0452a); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:2f7a xchg cx, ax */
    TR(0x0452b); CX >>= 1; /* 015b:2f7b shr cx, 1 */
L0452d:
    TR(0x0452d); CYC(9); while (CX) { MOVSW(DS_); CX--; } /* 015b:2f7d rep movsw word ptr es:[di], word ptr [si] */
L0452f:
    TR(0x0452f); CYC(19); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:2f7f xchg cx, ax */
    TR(0x04530); goto L0450f; /* 015b:2f80 jmp 0x450f */
L04532:
    TR(0x04532); CYC(31); AL &= 0xfe; /* 015b:2f82 and al, 0xfe */
    TR(0x04534); DI += AX; /* 015b:2f84 add di, ax */
    TR(0x04536); goto L0450d; /* 015b:2f86 jmp 0x450d */
L04538:
    TR(0x04538); CYC(32); SI -= DI; /* 015b:2f88 sub si, di */
    TR(0x0453a); { uint16_t a_ = SI, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:2f8a sub si, 4 */
    TR(0x0453d); if (CF) goto L04542; /* 015b:2f8d jb 0x4542 */
L0453f:
    TR(0x0453f); CYC(22); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:2f8f inc si */
    TR(0x04540); WW(DS_, DI, SI); /* 015b:2f90 mov word ptr [di], si */
L04542:
    TR(0x04542); CYC(86); WW(DS_, 0x692, DI); /* 015b:2f92 mov word ptr [0x692], di */
    TR(0x04546); DI = POP(); /* 015b:2f96 pop di */
    TR(0x04547); SI = POP(); /* 015b:2f97 pop si */
    TR(0x04548); BX = POP(); /* 015b:2f98 pop bx */
    TR(0x04549); AX = POP(); /* 015b:2f99 pop ax */
    TR(0x0454a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2f9a ret  */
L0454b:
    TR(0x0454b); CYC(23); PUSH(0x2f9e); goto L04563; /* 015b:2f9b call 0x4563 */
L0454e:
    TR(0x0454e); CYC(23); PUSH(0x2fa1); goto L04de6; /* 015b:2f9e call 0x4de6 */
    bb_fault(0x04551, 3);
L0455d:
    TR(0x0455d); CYC(23); PUSH(0x2fb0); goto L04d9b; /* 015b:2fad call 0x4d9b */
L04560:
    TR(0x04560); CYC(15); goto L0172b; /* 015b:2fb0 jmp 0x172b */

/* ---- f_015b_2fb3 */
L04563:
    TR(0x04563); CYC(23); PUSH(0x2fb6); goto L04d9b; /* 015b:2fb3 call 0x4d9b */
L04566:
    TR(0x04566); CYC(23); PUSH(0x2fb9); goto L04de6; /* 015b:2fb6 call 0x4de6 */
    bb_fault(0x04569, 3);
L0458e:
    TR(0x0458e); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:2fde ret  */

/* ---- f_015b_2fdf */
L0458f:
    TR(0x0458f); CYC(8); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:2fdf or bx, bx */
L04591:
    TR(0x04591); CYC(12); if (ZF) goto L045b7; /* 015b:2fe1 je 0x45b7 */
L04593:
    TR(0x04593); CYC(28); { uint16_t a_ = RW(DS_, 0x694), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:2fe3 cmp word ptr [0x694], 0 */
L04598:
    TR(0x04598); CYC(12); if (ZF) goto L045be; /* 015b:2fe8 je 0x45be */
L0459a:
    TR(0x0459a); CYC(15); PUSH(SI); /* 015b:2fea push si */
L0459b:
    TR(0x0459b); CYC(15); PUSH(BX); /* 015b:2feb push bx */
L0459c:
    TR(0x0459c); CYC(23); PUSH(0x2fef); goto L0446a; /* 015b:2fec call 0x446a */
L0459f:
    TR(0x0459f); CYC(18); SI = RW(DS_, 0x694); /* 015b:2fef mov si, word ptr [0x694] */
L045a3:
    TR(0x045a3); CYC(18); DX = RW(DS_, SI); /* 015b:2ff3 mov dx, word ptr [si] */
L045a5:
    TR(0x045a5); CYC(18); WW(DS_, 0x694, DX); /* 015b:2ff5 mov word ptr [0x694], dx */
L045a9:
    TR(0x045a9); CYC(12); { uint16_t t_ = POP(); WW(DS_, SI, t_); } /* 015b:2ff9 pop word ptr [si] */
L045ab:
    TR(0x045ab); CYC(18); WW(DS_, (uint16_t)(BX + 0xfffe), SI); /* 015b:2ffb mov word ptr [bx - 2], si */
L045ae:
    TR(0x045ae); CYC(18); WW(DS_, (uint16_t)(SI + 0x2), BX); /* 015b:2ffe mov word ptr [si + 2], bx */
L045b1:
    TR(0x045b1); CYC(8); DX = BX; /* 015b:3001 mov dx, bx */
L045b3:
    TR(0x045b3); CYC(8); BX = SI; /* 015b:3003 mov bx, si */
L045b5:
    TR(0x045b5); CYC(12); SI = POP(); /* 015b:3005 pop si */
L045b6:
    TR(0x045b6); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3006 ret  */
L045b7:
    TR(0x045b7); CYC(12); DX = 0x10a; /* 015b:3007 mov dx, 0x10a */
L045ba:
    TR(0x045ba); CYC(12); BX = 0x10c; /* 015b:300a mov bx, 0x10c */
L045bd:
    TR(0x045bd); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:300d ret  */
L045be:
    TR(0x045be); CYC(15); goto L0264a; /* 015b:300e jmp 0x264a */

/* ---- f_015b_3011 */
L045c1:
    TR(0x045c1); CYC(16); { uint16_t a_ = BX, b_ = 0x6d2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3011 cmp bx, 0x6d2 */
L045c5:
    TR(0x045c5); CYC(12); if (!CF) goto L0460e; /* 015b:3015 jae 0x460e */
L045c7:
    TR(0x045c7); CYC(16); { uint16_t a_ = BX, b_ = 0x696; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3017 cmp bx, 0x696 */
L045cb:
    TR(0x045cb); CYC(4); CF = !CF; /* 015b:301b cmc  */
L045cc:
    TR(0x045cc); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:301c ret  */

/* ---- f_015b_3030 */
L045e0:
    TR(0x045e0); CYC(69); PUSH(CX); /* 015b:3030 push cx */
    TR(0x045e1); CX = BX; /* 015b:3031 mov cx, bx */
    TR(0x045e3); PUSH(SI); /* 015b:3033 push si */
    TR(0x045e4); SI = DX; /* 015b:3034 mov si, dx */
    TR(0x045e6); PUSH(0x3039); goto L0458f; /* 015b:3036 call 0x458f */
L045e9:
    TR(0x045e9); CYC(43); PUSH(DI); /* 015b:3039 push di */
    TR(0x045ea); DI = DX; /* 015b:303a mov di, dx */
    TR(0x045ec); DX = SI; /* 015b:303c mov dx, si */
    TR(0x045ee); CX++; /* 015b:303e inc cx */
    TR(0x045ef); { uint16_t a_ = CX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     CX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 015b:303f shr cx, 1 */
L045f1:
    TR(0x045f1); CYC(9); while (CX) { MOVSW(DS_); CX--; } /* 015b:3041 rep movsw word ptr es:[di], word ptr [si] */
L045f3:
    TR(0x045f3); CYC(56); DI = POP(); /* 015b:3043 pop di */
    TR(0x045f4); SI = POP(); /* 015b:3044 pop si */
    TR(0x045f5); CX = POP(); /* 015b:3045 pop cx */
    TR(0x045f6); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3046 ret  */

/* ---- f_015b_3047 */
L045f7:
    TR(0x045f7); CYC(27); PUSH(BX); /* 015b:3047 push bx */
    TR(0x045f8); BX = 0x696; /* 015b:3048 mov bx, 0x696 */
L045fb:
    TR(0x045fb); CYC(40); /* 015b:304b cmp word ptr [bx + 2], -1 */
    TR(0x045ff); if (RW(DS_, (uint16_t)(BX + 0x2)) == 0xffff) goto L04604; /* 015b:304f je 0x4604 */
    TR(0x04601); CYC(23); PUSH(0x3054); goto L04614; /* 015b:3051 call 0x4614 */
L04604:
    TR(0x04604); CYC(40); BX += 0x4; /* 015b:3054 add bx, 4 */
    TR(0x04607); { uint16_t a_ = BX, b_ = 0x6d2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3057 cmp bx, 0x6d2 */
    TR(0x0460b); if (CF) goto L045fb; /* 015b:305b jb 0x45fb */
    TR(0x0460d); CYC(12); BX = POP(); /* 015b:305d pop bx */
L0460e:
    TR(0x0460e); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:305e ret  */

/* ---- f_015b_305f */
L0460f:
    TR(0x0460f); CYC(23); PUSH(0x3062); goto L045c1; /* 015b:305f call 0x45c1 */
L04612:
    TR(0x04612); CYC(12); if (!CF) goto L0460e; /* 015b:3062 jae 0x460e */

/* ---- f_015b_3064 */
L04614:
    TR(0x04614); CYC(23); PUSH(0x3067); goto L04674; /* 015b:3064 call 0x4674 */

/* ---- f_015b_3067 */
L04617:
    TR(0x04617); CYC(15); PUSH(AX); /* 015b:3067 push ax */
L04618:
    TR(0x04618); CYC(8); AX = BX; /* 015b:3068 mov ax, bx */
L0461a:
    TR(0x0461a); CYC(16); { uint16_t t_ = RW(DS_, 0x694); WW(DS_, 0x694, AX); AX = t_; } /* 015b:306a xchg word ptr [0x694], ax */
L0461e:
    TR(0x0461e); CYC(18); WW(DS_, BX, AX); /* 015b:306e mov word ptr [bx], ax */
L04620:
    TR(0x04620); CYC(20); WW(DS_, (uint16_t)(BX + 0x2), 0xffff); /* 015b:3070 mov word ptr [bx + 2], 0xffff */
L04625:
    TR(0x04625); CYC(12); AX = POP(); /* 015b:3075 pop ax */
L04626:
    TR(0x04626); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3076 ret  */

/* ---- f_015b_3077 */
L04627:
    TR(0x04627); CYC(23); PUSH(0x307a); goto L044ff; /* 015b:3077 call 0x44ff */
L0462a:
    TR(0x0462a); CYC(106); PUSH(AX); /* 015b:307a push ax */
    TR(0x0462b); PUSH(DX); /* 015b:307b push dx */
    TR(0x0462c); BX++; /* 015b:307c inc bx */
    TR(0x0462d); BL &= 0xfe; /* 015b:307d and bl, 0xfe */
    TR(0x04630); AX = RW(DS_, 0x692); /* 015b:3080 mov ax, word ptr [0x692] */
    TR(0x04633); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3083 xchg bx, ax */
    TR(0x04634); DX = RW(DS_, BX); /* 015b:3084 mov dx, word ptr [bx] */
    TR(0x04636); { uint16_t a_ = DX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:3086 sub dx, ax */
    TR(0x04638); if (CF) goto L0464c; /* 015b:3088 jb 0x464c */
L0463a:
    TR(0x0463a); CYC(118); WW(DS_, BX, DX); /* 015b:308a mov word ptr [bx], dx */
    TR(0x0463c); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:308c add bx, dx */
    TR(0x0463e); BX++; /* 015b:308e inc bx */
    TR(0x0463f); WW(DS_, BX, 0xffff); /* 015b:308f mov word ptr [bx], 0xffff */
    TR(0x04643); BX++; /* 015b:3093 inc bx */
    TR(0x04644); WW(DS_, 0x60a, BX); /* 015b:3094 mov word ptr [0x60a], bx */
    TR(0x04648); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3098 inc bx */
    TR(0x04649); DX = POP(); /* 015b:3099 pop dx */
    TR(0x0464a); AX = POP(); /* 015b:309a pop ax */
    TR(0x0464b); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:309b ret  */
L0464c:
    TR(0x0464c); CYC(15); goto L0263b; /* 015b:309c jmp 0x263b */

/* ---- f_015b_309f */
L0464f:
    TR(0x0464f); CYC(15); PUSH(AX); /* 015b:309f push ax */
L04650:
    TR(0x04650); CYC(15); PUSH(CX); /* 015b:30a0 push cx */
L04651:
    TR(0x04651); CYC(15); PUSH(DX); /* 015b:30a1 push dx */
L04652:
    TR(0x04652); CYC(15); PUSH(SI); /* 015b:30a2 push si */
L04653:
    TR(0x04653); CYC(15); PUSH(DI); /* 015b:30a3 push di */
L04654:
    TR(0x04654); CYC(15); PUSH(CX); /* 015b:30a4 push cx */
L04655:
    TR(0x04655); CYC(15); PUSH(BX); /* 015b:30a5 push bx */
L04656:
    TR(0x04656); CYC(8); CX = DX; /* 015b:30a6 mov cx, dx */
L04658:
    TR(0x04658); CYC(8); BX = DX; /* 015b:30a8 mov bx, dx */
L0465a:
    TR(0x0465a); CYC(23); PUSH(0x30ad); goto L0458f; /* 015b:30aa call 0x458f */
L0465d:
    TR(0x0465d); CYC(8); DI = DX; /* 015b:30ad mov di, dx */
L0465f:
    TR(0x0465f); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:30af xchg bx, ax */
L04660:
    TR(0x04660); CYC(12); BX = POP(); /* 015b:30b0 pop bx */
L04661:
    TR(0x04661); CYC(12); SI = POP(); /* 015b:30b1 pop si */
L04662:
    TR(0x04662); CYC(17); SI += RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:30b2 add si, word ptr [bx + 2] */
L04665:
    TR(0x04665); CYC(23); PUSH(0x30b8); goto L0460f; /* 015b:30b5 call 0x460f */
L04668:
    TR(0x04668); CYC(4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:30b8 xchg bx, ax */
L04669:
    TR(0x04669); CYC(4); CX++; /* 015b:30b9 inc cx */
L0466a:
    TR(0x0466a); CYC(8); { uint16_t a_ = CX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     CX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 015b:30ba shr cx, 1 */
L0466c:
    TR(0x0466c); CYC(9); while (CX) { MOVSW(DS_); CX--; } /* 015b:30bc rep movsw word ptr es:[di], word ptr [si] */
L0466e:
    TR(0x0466e); CYC(12); DI = POP(); /* 015b:30be pop di */
L0466f:
    TR(0x0466f); CYC(12); SI = POP(); /* 015b:30bf pop si */
L04670:
    TR(0x04670); CYC(12); DX = POP(); /* 015b:30c0 pop dx */
L04671:
    TR(0x04671); CYC(12); CX = POP(); /* 015b:30c1 pop cx */
L04672:
    TR(0x04672); CYC(12); AX = POP(); /* 015b:30c2 pop ax */
L04673:
    TR(0x04673); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:30c3 ret  */

/* ---- f_015b_30c4 */
L04674:
    TR(0x04674); CYC(15); PUSH(AX); /* 015b:30c4 push ax */
L04675:
    TR(0x04675); CYC(15); PUSH(BX); /* 015b:30c5 push bx */
L04676:
    TR(0x04676); CYC(18); AX = RW(DS_, BX); /* 015b:30c6 mov ax, word ptr [bx] */
L04678:
    TR(0x04678); CYC(18); BX = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:30c8 mov bx, word ptr [bx + 2] */
L0467b:
    TR(0x0467b); CYC(17); { uint16_t a_ = BX, b_ = RW(DS_, 0x608); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:30cb cmp bx, word ptr [0x608] */
L0467f:
    TR(0x0467f); CYC(12); if (CF) goto L04694; /* 015b:30cf jb 0x4694 */
L04681:
    TR(0x04681); CYC(17); { uint16_t a_ = BX, b_ = RW(DS_, 0x60a); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:30d1 cmp bx, word ptr [0x60a] */
L04685:
    TR(0x04685); CYC(12); if (!CF && !ZF) goto L04694; /* 015b:30d5 ja 0x4694 */
L04687:
    TR(0x04687); CYC(4); AX++; /* 015b:30d7 inc ax */
L04688:
    TR(0x04688); CYC(8); AL |= 0x1; /* 015b:30d8 or al, 1 */
L0468a:
    TR(0x0468a); CYC(12); { uint16_t t_ = RW(DS_, (uint16_t)(BX + 0xfffe)); WW(DS_, (uint16_t)(BX + 0xfffe), AX); AX = t_; } /* 015b:30da xchg word ptr [bx - 2], ax */
L0468d:
    TR(0x0468d); CYC(12); BX = POP(); /* 015b:30dd pop bx */
L0468e:
    TR(0x0468e); CYC(8); { uint16_t a_ = AX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:30de cmp ax, bx */
L04690:
    TR(0x04690); CYC(12); if (!ZF) goto L04697; /* 015b:30e0 jne 0x4697 */
L04692:
    TR(0x04692); CYC(12); AX = POP(); /* 015b:30e2 pop ax */
L04693:
    TR(0x04693); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:30e3 ret  */
L04694:
    TR(0x04694); CYC(12); BX = POP(); /* 015b:30e4 pop bx */
L04695:
    TR(0x04695); CYC(12); AX = POP(); /* 015b:30e5 pop ax */
L04696:
    TR(0x04696); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:30e6 ret  */
L04697:
    TR(0x04697); CYC(23); PUSH(0x30ea); goto L04563; /* 015b:30e7 call 0x4563 */
L0469a:
    TR(0x0469a); CYC(23); PUSH(0x30ed); goto L04d9b; /* 015b:30ea call 0x4d9b */
L0469d:
    TR(0x0469d); CYC(15); goto L0172b; /* 015b:30ed jmp 0x172b */

/* ---- f_015b_3108 */
L046b8:
    TR(0x046b8); CYC(195); DI = RW(DS_, 0x608); /* 015b:3108 mov di, word ptr [0x608] */
    TR(0x046bc); WW(DS_, 0x692, DI); /* 015b:310c mov word ptr [0x692], di */
    TR(0x046c0); AX = RW(DS_, 0x60a); /* 015b:3110 mov ax, word ptr [0x60a] */
    TR(0x046c3); AX++; /* 015b:3113 inc ax */
    TR(0x046c4); AL &= 0xfe; /* 015b:3114 and al, 0xfe */
    TR(0x046c6); AX -= DI; /* 015b:3116 sub ax, di */
    TR(0x046c8); AX -= 0x3; /* 015b:3118 sub ax, 3 */
    TR(0x046cb); STOSW(); /* 015b:311b stosw word ptr es:[di], ax */
    TR(0x046cc); DI += AX; /* 015b:311c add di, ax */
    TR(0x046ce); WW(DS_, (uint16_t)(DI + 0xffff), 0xffff); /* 015b:311e mov word ptr [di - 1], 0xffff */
    TR(0x046d3); CX = 0xf; /* 015b:3123 mov cx, 0xf */
    TR(0x046d6); DI = 0x696; /* 015b:3126 mov di, 0x696 */
    TR(0x046d9); WW(DS_, 0x694, DI); /* 015b:3129 mov word ptr [0x694], di */
    TR(0x046dd); BX = 0xffff; /* 015b:312d mov bx, 0xffff */
    TR(0x046e0); AX = 0x69a; /* 015b:3130 mov ax, 0x69a */
L046e3:
    TR(0x046e3); CYC(67); STOSW(); /* 015b:3133 stosw word ptr es:[di], ax */
    TR(0x046e4); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3134 xchg bx, ax */
    TR(0x046e5); STOSW(); /* 015b:3135 stosw word ptr es:[di], ax */
    TR(0x046e6); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3136 xchg bx, ax */
    TR(0x046e7); { uint16_t a_ = AX, b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3137 add ax, 4 */
    TR(0x046ea); if (--CX) goto L046e3; /* 015b:313a loop 0x46e3 */
L046ec:
    TR(0x046ec); CYC(60); WW(DS_, (uint16_t)(DI + 0xfffc), 0x0); /* 015b:313c mov word ptr [di - 4], 0 */
    TR(0x046f1); WB(DS_, 0x6d2, 0x0); /* 015b:3141 mov byte ptr [0x6d2], 0 */
    TR(0x046f6); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3146 ret  */
L047ac:
    TR(0x047ac); CYC(23); PUSH(0x31ff); goto L04900; /* 015b:31fc call 0x4900 */
L047af:
    TR(0x047af); CYC(46); AX = POP(); /* 015b:31ff pop ax */
    TR(0x047b0); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:3200 retf  */

/* ---- f_015b_320f */
L047bf:
    TR(0x047bf); CYC(38); PUSH(SI); /* 015b:320f push si */
    TR(0x047c0); PUSH(0x3213); goto L04c6c; /* 015b:3210 call 0x4c6c */
L047c3:
    TR(0x047c3); CYC(24); SI = POP(); /* 015b:3213 pop si */
    TR(0x047c4); if (ZF) goto L047d2; /* 015b:3214 je 0x47d2 */
    TR(0x047c6); CYC(38); PUSH(AX); /* 015b:3216 push ax */
    TR(0x047c7); AH = 0x6; /* 015b:3217 mov ah, 6 */
    TR(0x047c9); goto L047ac; /* 015b:3219 jmp 0x47ac */
L047d2:
    TR(0x047d2); CYC(34); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:3222 retf  */
L0488e:
    TR(0x0488e); CYC(15); goto L0265f; /* 015b:32de jmp 0x265f */

/* ---- f_015b_32e1 */
L04891:
    TR(0x04891); CYC(12); BX = 0x3182; /* 015b:32e1 mov bx, 0x3182 */
L04894:
    TR(0x04894); CYC(12); DI = 0x10; /* 015b:32e4 mov di, 0x10 */
L04897:
    TR(0x04897); CYC(53); PUSH(BX); /* 015b:32e7 push bx */
    TR(0x04898); PUSH(DI); /* 015b:32e8 push di */
    TR(0x04899); { uint16_t o_ = RW(CS_, (uint16_t)(BX + DI)); PUSH(0x32ec); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:32e9 call word ptr cs:[bx + di] */
L0489c:
    TR(0x0489c); CYC(44); DI = POP(); /* 015b:32ec pop di */
    TR(0x0489d); BX = POP(); /* 015b:32ed pop bx */
    TR(0x0489e); DI--; /* 015b:32ee dec di */
    TR(0x0489f); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:32ef dec di */
    TR(0x048a0); if (!ZF) goto L04897; /* 015b:32f0 jne 0x4897 */
L048a2:
    TR(0x048a2); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:32f2 ret  */

/* ---- f_015b_32f3 */
L048a3:
    TR(0x048a3); CYC(27); BX = 0x3192; /* 015b:32f3 mov bx, 0x3192 */
    TR(0x048a6); goto L04894; /* 015b:32f6 jmp 0x4894 */
L048b7:
    TR(0x048b7); CYC(23); PUSH(0x330a); goto L04910; /* 015b:3307 call 0x4910 */
L048ba:
    TR(0x048ba); CYC(32); SI = POP(); /* 015b:330a pop si */
    TR(0x048bb); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:330b ret  */

/* ---- f_015b_331d */
L048cd:
    TR(0x048cd); CYC(53); PUSH(SI); /* 015b:331d push si */
    TR(0x048ce); SI = RW(DS_, 0x62c); /* 015b:331e mov si, word ptr [0x62c] */
    TR(0x048d2); SI |= SI; /* 015b:3322 or si, si */
    TR(0x048d4); if ((uint16_t)SI != 0) goto L048da; /* 015b:3324 jne 0x48da */
L048d6:
    TR(0x048d6); CYC(27); SI = POP(); /* 015b:3326 pop si */
    TR(0x048d7); goto L03b7a; /* 015b:3327 jmp 0x3b7a */
L048da:
    TR(0x048da); CYC(23); AH = 0x12; /* 015b:332a mov ah, 0x12 */
    TR(0x048dc); goto L048b7; /* 015b:332c jmp 0x48b7 */

/* ---- f_015b_332e */
L048de:
    TR(0x048de); CYC(53); PUSH(SI); /* 015b:332e push si */
    TR(0x048df); SI = RW(DS_, 0x62c); /* 015b:332f mov si, word ptr [0x62c] */
    TR(0x048e3); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 015b:3333 or si, si */
    TR(0x048e5); if (!ZF) goto L048eb; /* 015b:3335 jne 0x48eb */
L048e7:
    TR(0x048e7); CYC(27); SI = POP(); /* 015b:3337 pop si */
    TR(0x048e8); goto L03bcf; /* 015b:3338 jmp 0x3bcf */
L048eb:
    TR(0x048eb); CYC(23); AH = 0x14; /* 015b:333b mov ah, 0x14 */
    TR(0x048ed); goto L048b7; /* 015b:333d jmp 0x48b7 */

/* ---- f_015b_333f */
L048ef:
    TR(0x048ef); CYC(53); PUSH(SI); /* 015b:333f push si */
    TR(0x048f0); SI = RW(DS_, 0x62c); /* 015b:3340 mov si, word ptr [0x62c] */
    TR(0x048f4); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:3344 or si, si */
    TR(0x048f6); if (!ZF) goto L048fc; /* 015b:3346 jne 0x48fc */
L048f8:
    TR(0x048f8); CYC(27); SI = POP(); /* 015b:3348 pop si */
    TR(0x048f9); goto L03bd2; /* 015b:3349 jmp 0x3bd2 */
L048fc:
    TR(0x048fc); CYC(23); AH = 0x16; /* 015b:334c mov ah, 0x16 */
    TR(0x048fe); goto L048b7; /* 015b:334e jmp 0x48b7 */

/* ---- f_015b_3350 */
L04900:
    TR(0x04900); CYC(38); PUSH(SI); /* 015b:3350 push si */
    TR(0x04901); PUSH(0x3354); goto L04c6c; /* 015b:3351 call 0x4c6c */
L04904:
    TR(0x04904); CYC(12); if (ZF) goto L0488e; /* 015b:3354 je 0x488e */
    TR(0x04906); CYC(23); PUSH(0x3359); goto L04910; /* 015b:3356 call 0x4910 */
L04909:
    TR(0x04909); CYC(32); SI = POP(); /* 015b:3359 pop si */
    TR(0x0490a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:335a ret  */

/* ---- f_015b_3360 */
L04910:
    TR(0x04910); CYC(79); PUSH(DI); /* 015b:3360 push di */
    TR(0x04911); PUSH(BX); /* 015b:3361 push bx */
    TR(0x04912); PUSH(AX); /* 015b:3362 push ax */
    TR(0x04913); AL = RB(DS_, (uint16_t)(SI + 0x2e)); /* 015b:3363 mov al, byte ptr [si + 0x2e] */
    TR(0x04916); AL |= AL; /* 015b:3366 or al, al */
    TR(0x04918); if ((int8_t)AL < 0) goto L0491e; /* 015b:3368 js 0x491e */
    TR(0x0491a); CYC(23); AL = 0; /* 015b:336a xor al, al */
    TR(0x0491c); goto L04920; /* 015b:336c jmp 0x4920 */
L0491e:
    TR(0x0491e); CYC(8); AL = (uint8_t)(0u - AL); /* 015b:336e neg al */
L04920:
    TR(0x04920); CYC(60); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3370 cwde  */
    TR(0x04921); AX <<= 1; /* 015b:3371 shl ax, 1 */
    TR(0x04923); DI = AX; /* 015b:3373 mov di, ax */
    TR(0x04925); BX = RW(CS_, (uint16_t)(DI + 0x3172)); /* 015b:3375 mov bx, word ptr cs:[di + 0x3172] */
    TR(0x0492a); BX |= BX; /* 015b:337a or bx, bx */
    TR(0x0492c); if ((uint16_t)BX == 0) goto L04944; /* 015b:337c je 0x4944 */
    TR(0x0492e); CYC(130); AX = POP(); /* 015b:337e pop ax */
    TR(0x0492f); PUSH(AX); /* 015b:337f push ax */
    TR(0x04930); { uint8_t t_ = AL; AL = AH; AH = t_; } /* 015b:3380 xchg al, ah */
    TR(0x04932); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3382 cwde  */
    TR(0x04933); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3383 add bx, ax */
    TR(0x04935); BX = RW(CS_, BX); /* 015b:3385 mov bx, word ptr cs:[bx] */
    TR(0x04938); WW(DS_, 0x6d4, BX); /* 015b:3388 mov word ptr [0x6d4], bx */
    TR(0x0493c); AX = POP(); /* 015b:338c pop ax */
    TR(0x0493d); BX = POP(); /* 015b:338d pop bx */
    TR(0x0493e); { uint16_t o_ = RW(DS_, 0x6d4); PUSH(0x3392); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:338e call word ptr [0x6d4] */
L04942:
    TR(0x04942); CYC(32); DI = POP(); /* 015b:3392 pop di */
    TR(0x04943); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3393 ret  */
L04944:
    TR(0x04944); CYC(15); goto L0268c; /* 015b:3394 jmp 0x268c */

/* ---- f_015b_3397 */
L04947:
    TR(0x04947); CYC(30); PUSH(BX); /* 015b:3397 push bx */
    TR(0x04948); PUSH(SI); /* 015b:3398 push si */
L04949:
    TR(0x04949); CYC(38); SI = RW(DS_, 0x616); /* 015b:3399 mov si, word ptr [0x616] */
    TR(0x0494d); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:339d or si, si */
    TR(0x0494f); if (ZF) goto L0495d; /* 015b:339f je 0x495d */
    TR(0x04951); CYC(42); BL = RB(DS_, (uint16_t)(SI + 0xfffb)); /* 015b:33a1 mov bl, byte ptr [si - 5] */
    TR(0x04954); BH = 0; /* 015b:33a4 xor bh, bh */
    TR(0x04956); PUSH(CS_); PUSH(0x33ab); CS_ = SEG(0x15b); goto L047bf; /* 015b:33a6 lcall 0x15b, 0x320f */
L0495b:
    TR(0x0495b); CYC(15); goto L04949; /* 015b:33ab jmp 0x4949 */
L0495d:
    TR(0x0495d); CYC(44); SI = POP(); /* 015b:33ad pop si */
    TR(0x0495e); BX = POP(); /* 015b:33ae pop bx */
    TR(0x0495f); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:33af ret  */
L04a8e:
    TR(0x04a8e); CYC(58); DI = 0x74a; /* 015b:34de mov di, 0x74a */
    TR(0x04a91); AX = RW(DS_, 0xaa); /* 015b:34e1 mov ax, word ptr [0xaa] */
    TR(0x04a94); DL = 0x20; /* 015b:34e4 mov dl, 0x20 */
    TR(0x04a96); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:34e6 or ax, ax */
    TR(0x04a98); if (ZF) goto L04aac; /* 015b:34e8 je 0x4aac */
L04a9a:
    TR(0x04a9a); CYC(12); if (!SF) goto L04aa0; /* 015b:34ea jns 0x4aa0 */
    TR(0x04a9c); CYC(16); AX = (uint16_t)(0u - AX); /* 015b:34ec neg ax */
    TR(0x04a9e); DL = 0x2d; /* 015b:34ee mov dl, 0x2d */
L04aa0:
    TR(0x04aa0); CYC(39); WB(DS_, 0x726, DL); /* 015b:34f0 mov byte ptr [0x726], dl */
    TR(0x04aa4); PUSH(0x34f7); goto L04bf1; /* 015b:34f4 call 0x4bf1 */
L04aa7:
    TR(0x04aa7); CYC(23); DL = 0x0; /* 015b:34f7 mov dl, 0 */
    TR(0x04aa9); goto L04b65; /* 015b:34f9 jmp 0x4b65 */
L04aac:
    TR(0x04aac); CYC(86); WB(DS_, 0x726, 0x20); /* 015b:34fc mov byte ptr [0x726], 0x20 */
    TR(0x04ab1); CX = 0x1; /* 015b:3501 mov cx, 1 */
    TR(0x04ab4); DL = 0x0; /* 015b:3504 mov dl, 0 */
    TR(0x04ab6); SI = 0x74a; /* 015b:3506 mov si, 0x74a */
    TR(0x04ab9); WB(DS_, SI, 0x30); /* 015b:3509 mov byte ptr [si], 0x30 */
    TR(0x04abc); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:350c ret  */

/* ---- f_015b_350d */
L04abd:
    TR(0x04abd); CYC(36); { uint8_t a_ = RB(DS_, 0x75e), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:350d cmp byte ptr [0x75e], 4 */
    TR(0x04ac2); if (CF) goto L04a8e; /* 015b:3512 jb 0x4a8e */
    TR(0x04ac4); CYC(24); BX = 0x99; /* 015b:3514 mov bx, 0x99 */
    TR(0x04ac7); if (ZF) goto L04acc; /* 015b:3517 je 0x4acc */
    TR(0x04ac9); CYC(12); BX += 0x20; /* 015b:3519 add bx, 0x20 */
L04acc:
    TR(0x04acc); CYC(36); DL = RB(DS_, 0xad); /* 015b:351c mov dl, byte ptr [0xad] */
    TR(0x04ad0); { uint8_t a_ = DL, b_ = DL; unsigned r_ = (unsigned)(a_ | b_);   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:3520 or dl, dl */
    TR(0x04ad2); if (ZF) goto L04aac; /* 015b:3522 je 0x4aac */
    TR(0x04ad4); CYC(60); DH = 0x0; /* 015b:3524 mov dh, 0 */
    TR(0x04ad6); BX -= DX; /* 015b:3526 sub bx, dx */
    TR(0x04ad8); AL = 0x20; /* 015b:3528 mov al, 0x20 */
    TR(0x04ada); /* 015b:352a test byte ptr [0xac], 0x80 */
    TR(0x04adf); if ((uint8_t)(RB(DS_, 0xac) & 0x80) == 0) goto L04ae3; /* 015b:352f je 0x4ae3 */
    TR(0x04ae1); CYC(8); AL = 0x2d; /* 015b:3531 mov al, 0x2d */
L04ae3:
    TR(0x04ae3); CYC(163); WB(DS_, 0x726, AL); /* 015b:3533 mov byte ptr [0x726], al */
    TR(0x04ae6); AL = RB(DS_, (uint16_t)(BX + 0x1ce)); /* 015b:3536 mov al, byte ptr [bx + 0x1ce] */
    TR(0x04aea); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:353a cwde  */
    TR(0x04aeb); SI = AX; /* 015b:353b mov si, ax */
    TR(0x04aed); SI <<= 1; /* 015b:353d shl si, 1 */
    TR(0x04aef); SI <<= 1; /* 015b:353f shl si, 1 */
    TR(0x04af1); SI <<= 1; /* 015b:3541 shl si, 1 */
    TR(0x04af3); SI += 0x378; /* 015b:3543 add si, 0x378 */
    TR(0x04af7); AH = RB(DS_, (uint16_t)(SI + 0x7)); /* 015b:3547 mov ah, byte ptr [si + 7] */
    TR(0x04afa); AH += DL; /* 015b:354a add ah, dl */
    TR(0x04afc); AL = (uint8_t)(0u - AL); /* 015b:354c neg al */
    TR(0x04afe); PUSH(AX); /* 015b:354e push ax */
    TR(0x04aff); /* 015b:354f cmp byte ptr [0x75e], 4 */
    TR(0x04b04); if (RB(DS_, 0x75e) != 0x4) goto L04b75; /* 015b:3554 jne 0x4b75 */
    TR(0x04b06); CYC(207); DI = RW(DS_, 0xaa); /* 015b:3556 mov di, word ptr [0xaa] */
    TR(0x04b0a); CL = RB(DS_, 0xac); /* 015b:355a mov cl, byte ptr [0xac] */
    TR(0x04b0e); BL = RB(DS_, (uint16_t)(SI + 0x6)); /* 015b:355e mov bl, byte ptr [si + 6] */
    TR(0x04b11); AL = RB(DS_, (uint16_t)(SI + 0x3)); /* 015b:3561 mov al, byte ptr [si + 3] */
    TR(0x04b14); CL |= 0x80; /* 015b:3564 or cl, 0x80 */
    TR(0x04b17); AX = (uint16_t)(AL * CL); /* 015b:3567 mul cl */
    TR(0x04b19); SI = RW(DS_, (uint16_t)(SI + 0x4)); /* 015b:3569 mov si, word ptr [si + 4] */
    TR(0x04b1c); PUSH(AX); /* 015b:356c push ax */
    TR(0x04b1d); PUSH(0x3570); goto L029d4; /* 015b:356d call 0x29d4 */
L04b20:
    TR(0x04b20); CYC(139); DX = POP(); /* 015b:3570 pop dx */
    TR(0x04b21); { uint8_t a_ = BL, b_ = DH; unsigned r_ = (unsigned)a_ + b_;   BL = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:3571 add bl, dh */
    TR(0x04b23); { uint8_t a_ = BH, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BH = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:3573 adc bh, 0 */
    TR(0x04b26); { uint16_t a_ = AX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   AX = (uint16_t)r_; } /* 015b:3576 adc ax, 0 */
    TR(0x04b29); DH = 0x0; /* 015b:3579 mov dh, 0 */
    TR(0x04b2b); DL = AH; /* 015b:357b mov dl, ah */
    TR(0x04b2d); AH = AL; /* 015b:357d mov ah, al */
    TR(0x04b2f); AL = BH; /* 015b:357f mov al, bh */
    TR(0x04b31); CX = POP(); /* 015b:3581 pop cx */
    TR(0x04b32); PUSH(CX); /* 015b:3582 push cx */
    TR(0x04b33); { uint8_t t_ = CH; CH = CL; CL = t_; } /* 015b:3583 xchg ch, cl */
    TR(0x04b35); CX &= 0x7; /* 015b:3585 and cx, 7 */
    TR(0x04b39); if ((uint16_t)CX == 0) goto L04b43; /* 015b:3589 je 0x4b43 */
L04b3b:
    TR(0x04b3b); CYC(41); { uint8_t a_ = BL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     BL = r_;     CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;   } } /* 015b:358b shl bl, 1 */
    TR(0x04b3d); { uint16_t a_ = AX; unsigned c_ = CF; CF = (a_ >> 15) & 1; AX = (uint16_t)((a_ << 1) | c_); } /* 015b:358d rcl ax, 1 */
    TR(0x04b3f); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 015b:358f rcl dx, 1 */
    TR(0x04b41); if (--CX) goto L04b3b; /* 015b:3591 loop 0x4b3b */
L04b43:
    TR(0x04b43); CYC(36); DI = 0x74a; /* 015b:3593 mov di, 0x74a */
    TR(0x04b46); { uint8_t a_ = BL, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:3596 cmp bl, 0x80 */
    TR(0x04b49); if (!CF && !ZF) goto L04b51; /* 015b:3599 ja 0x4b51 */
    TR(0x04b4b); CYC(12); if (CF) goto L04b57; /* 015b:359b jb 0x4b57 */
    TR(0x04b4d); CYC(20); /* 015b:359d test al, 1 */
    TR(0x04b4f); if ((uint8_t)(AL & 0x1) == 0) goto L04b57; /* 015b:359f je 0x4b57 */
L04b51:
    TR(0x04b51); CYC(24); { uint16_t a_ = AX, b_ = 0x1; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:35a1 add ax, 1 */
    TR(0x04b54); { uint16_t a_ = DX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_; } /* 015b:35a4 adc dx, 0 */
L04b57:
    TR(0x04b57); CYC(210); BX = 0x2710; /* 015b:35a7 mov bx, 0x2710 */
    TR(0x04b5a); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x04b5a, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:35aa div bx */
    TR(0x04b5c); PUSH(DX); /* 015b:35ac push dx */
    TR(0x04b5d); PUSH(0x35b0); goto L04bf1; /* 015b:35ad call 0x4bf1 */
L04b60:
    TR(0x04b60); CYC(35); DX = POP(); /* 015b:35b0 pop dx */
    TR(0x04b61); PUSH(0x35b4); goto L04c01; /* 015b:35b1 call 0x4c01 */
L04b64:
    TR(0x04b64); CYC(12); DX = POP(); /* 015b:35b4 pop dx */

/* ---- f_015b_35b5 */
L04b65:
    TR(0x04b65); CYC(36); CX = DI; /* 015b:35b5 mov cx, di */
    TR(0x04b67); DI = 0x74a; /* 015b:35b7 mov di, 0x74a */
    TR(0x04b6a); { uint16_t a_ = CX, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   CX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:35ba sub cx, di */
    TR(0x04b6c); AL = 0x30; /* 015b:35bc mov al, 0x30 */
L04b6e:
    TR(0x04b6e); CYC(9); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(ZF)) break; } /* 015b:35be repe scasb al, byte ptr es:[di] */
L04b70:
    TR(0x04b70); CYC(36); CX++; /* 015b:35c0 inc cx */
    TR(0x04b71); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:35c1 dec di */
    TR(0x04b72); SI = DI; /* 015b:35c2 mov si, di */
    TR(0x04b74); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:35c4 ret  */
L04b75:
    TR(0x04b75); CYC(35); DI = 0xa6; /* 015b:35c5 mov di, 0xa6 */
    TR(0x04b78); PUSH(0x35cb); goto L05949; /* 015b:35c8 call 0x5949 */
L04b7b:
    TR(0x04b7b); CYC(135); AL = CH; /* 015b:35cb mov al, ch */
    TR(0x04b7d); AH = BL; /* 015b:35cd mov ah, bl */
    TR(0x04b7f); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:35cf xchg di, ax */
    TR(0x04b80); BL = AH; /* 015b:35d0 mov bl, ah */
    TR(0x04b82); AH = AL; /* 015b:35d2 mov ah, al */
    TR(0x04b84); AL = BH; /* 015b:35d4 mov al, bh */
    TR(0x04b86); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:35d6 xchg bp, ax */
    TR(0x04b87); BH = 0x0; /* 015b:35d7 mov bh, 0 */
    TR(0x04b89); AL = DH; /* 015b:35d9 mov al, dh */
    TR(0x04b8b); AH = CL; /* 015b:35db mov ah, cl */
    TR(0x04b8d); CX = POP(); /* 015b:35dd pop cx */
    TR(0x04b8e); PUSH(CX); /* 015b:35de push cx */
    TR(0x04b8f); { uint8_t t_ = CH; CH = CL; CL = t_; } /* 015b:35df xchg ch, cl */
    TR(0x04b91); CX &= 0x7; /* 015b:35e1 and cx, 7 */
    TR(0x04b95); if ((uint16_t)CX == 0) goto L04ba3; /* 015b:35e5 je 0x4ba3 */
L04b97:
    TR(0x04b97); CYC(57); { uint8_t a_ = DL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     DL = r_;     CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;   } } /* 015b:35e7 shl dl, 1 */
    TR(0x04b99); { uint16_t a_ = AX; unsigned c_ = CF; CF = (a_ >> 15) & 1; AX = (uint16_t)((a_ << 1) | c_); } /* 015b:35e9 rcl ax, 1 */
    TR(0x04b9b); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_); } /* 015b:35eb rcl di, 1 */
    TR(0x04b9d); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:35ed rcl bp, 1 */
    TR(0x04b9f); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:35ef rcl bx, 1 */
    TR(0x04ba1); if (--CX) goto L04b97; /* 015b:35f1 loop 0x4b97 */
L04ba3:
    TR(0x04ba3); CYC(24); { uint8_t a_ = DL, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:35f3 cmp dl, 0x80 */
    TR(0x04ba6); if (!CF && !ZF) goto L04bae; /* 015b:35f6 ja 0x4bae */
    TR(0x04ba8); CYC(12); if (CF) goto L04bba; /* 015b:35f8 jb 0x4bba */
    TR(0x04baa); CYC(20); /* 015b:35fa test al, 1 */
    TR(0x04bac); if ((uint8_t)(AL & 0x1) == 0) goto L04bba; /* 015b:35fc je 0x4bba */
L04bae:
    TR(0x04bae); CYC(48); { uint16_t a_ = AX, b_ = 0x1; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:35fe add ax, 1 */
    TR(0x04bb1); { uint16_t a_ = DI, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3601 adc di, 0 */
    TR(0x04bb4); { uint16_t a_ = BP, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3604 adc bp, 0 */
    TR(0x04bb7); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:3607 adc bx, 0 */
L04bba:
    TR(0x04bba); CYC(44); DX = DI; /* 015b:360a mov dx, di */
    TR(0x04bbc); DI = 0x74a; /* 015b:360c mov di, 0x74a */
    TR(0x04bbf); CX = 0xb; /* 015b:360f mov cx, 0xb */
    TR(0x04bc2); SI = 0x110; /* 015b:3612 mov si, 0x110 */
L04bc5:
    TR(0x04bc5); CYC(88); { uint16_t a_ = AX, b_ = RW(DS_, SI); unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:3615 sub ax, word ptr [si] */
    TR(0x04bc7); { uint16_t a_ = DX, b_ = RW(DS_, (uint16_t)(SI + 0x2)); unsigned r_ = (unsigned)a_ - b_ - CF;   DX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:3617 sbb dx, word ptr [si + 2] */
    TR(0x04bca); { uint16_t a_ = BP, b_ = RW(DS_, (uint16_t)(SI + 0x4)); unsigned r_ = (unsigned)a_ - b_ - CF;   BP = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:361a sbb bp, word ptr [si + 4] */
    TR(0x04bcd); { uint16_t a_ = BX, b_ = RW(DS_, (uint16_t)(SI + 0x6)); unsigned r_ = (unsigned)a_ - b_ - CF;   BX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:361d sbb bx, word ptr [si + 6] */
    TR(0x04bd0); CH++; /* 015b:3620 inc ch */
    TR(0x04bd2); if (!CF) goto L04bc5; /* 015b:3622 jae 0x4bc5 */
    TR(0x04bd4); CYC(143); { uint16_t a_ = AX, b_ = RW(DS_, SI); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3624 add ax, word ptr [si] */
    TR(0x04bd6); { uint16_t a_ = DX, b_ = RW(DS_, (uint16_t)(SI + 0x2)); unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3626 adc dx, word ptr [si + 2] */
    TR(0x04bd9); { uint16_t a_ = BP, b_ = RW(DS_, (uint16_t)(SI + 0x4)); unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3629 adc bp, word ptr [si + 4] */
    TR(0x04bdc); { uint16_t a_ = BX, b_ = RW(DS_, (uint16_t)(SI + 0x6)); unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:362c adc bx, word ptr [si + 6] */
    TR(0x04bdf); CH--; /* 015b:362f dec ch */
    TR(0x04be1); SI += 0x8; /* 015b:3631 add si, 8 */
    TR(0x04be4); CH |= 0x30; /* 015b:3634 or ch, 0x30 */
    TR(0x04be7); WB(DS_, DI, CH); /* 015b:3637 mov byte ptr [di], ch */
    TR(0x04be9); DI++; /* 015b:3639 inc di */
    TR(0x04bea); CH = 0x0; /* 015b:363a mov ch, 0 */
    TR(0x04bec); if (--CX) goto L04bc5; /* 015b:363c loop 0x4bc5 */
    TR(0x04bee); CYC(15); goto L04b57; /* 015b:363e jmp 0x4b57 */

/* ---- f_015b_3641 */
L04bf1:
    TR(0x04bf1); CYC(44); DX = 0; /* 015b:3641 xor dx, dx */
    TR(0x04bf3); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:3643 xchg dx, ax */
    TR(0x04bf4); BX = 0x2710; /* 015b:3644 mov bx, 0x2710 */
    TR(0x04bf7); /* 015b:3647 cmp dx, bx */
    TR(0x04bf9); if (DX < BX) goto L04c01; /* 015b:3649 jb 0x4c01 */
    TR(0x04bfb); CYC(183); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:364b xchg dx, ax */
    TR(0x04bfc); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x04bfc, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:364c div bx */
    TR(0x04bfe); AL += 0x30; /* 015b:364e add al, 0x30 */
    TR(0x04c00); STOSB(); /* 015b:3650 stosb byte ptr es:[di], al */

/* ---- f_015b_3651 */
L04c01:
    TR(0x04c01); CYC(44); AX = 0; /* 015b:3651 xor ax, ax */
    TR(0x04c03); BX = 0xa64; /* 015b:3653 mov bx, 0xa64 */
    TR(0x04c06); /* 015b:3656 cmp dx, 0x64 */
    TR(0x04c09); if (DX < 0x64) goto L04c12; /* 015b:3659 jb 0x4c12 */
    TR(0x04c0b); CYC(192); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:365b xchg dx, ax */
    TR(0x04c0c); { uint8_t d_ = BL; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x04c0c, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 015b:365c div bl */
    TR(0x04c0e); { uint8_t t_ = DL; DL = AH; AH = t_; } /* 015b:365e xchg dl, ah */
    TR(0x04c10); { uint8_t d_ = BH; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x04c10, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 015b:3660 div bh */
L04c12:
    TR(0x04c12); CYC(168); AX |= 0x3030; /* 015b:3662 or ax, 0x3030 */
    TR(0x04c15); STOSW(); /* 015b:3665 stosw word ptr es:[di], ax */
    TR(0x04c16); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:3666 xchg dx, ax */
    TR(0x04c17); { uint8_t d_ = BH; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x04c17, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 015b:3667 div bh */
    TR(0x04c19); { uint16_t a_ = AX, b_ = 0x3030; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:3669 or ax, 0x3030 */
    TR(0x04c1c); STOSW(); /* 015b:366c stosw word ptr es:[di], ax */
    TR(0x04c1d); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:366d ret  */

/* ---- f_015b_366e */
L04c1e:
    TR(0x04c1e); CYC(35); DI = 0x74a; /* 015b:366e mov di, 0x74a */
    TR(0x04c21); PUSH(0x3674); goto L04bf1; /* 015b:3671 call 0x4bf1 */
L04c24:
    TR(0x04c24); CYC(23); PUSH(0x3677); goto L04b65; /* 015b:3674 call 0x4b65 */
L04c27:
    TR(0x04c27); CYC(35); LODSB(DS_); /* 015b:3677 lodsb al, byte ptr [si] */
    TR(0x04c28); PUSH(0x367b); goto L04daf; /* 015b:3678 call 0x4daf */
L04c2b:
    TR(0x04c2b); CYC(17); if (--CX) goto L04c27; /* 015b:367b loop 0x4c27 */
    TR(0x04c2d); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:367d ret  */

/* ---- f_015b_367e */
L04c2e:
    TR(0x04c2e); CYC(40); DI = SI; /* 015b:367e mov di, si */
    TR(0x04c30); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3680 cwde  */
    TR(0x04c31); DI += CX; /* 015b:3681 add di, cx */
    TR(0x04c33); /* 015b:3683 cmp ax, cx */
    TR(0x04c35); if (AX >= CX) goto L04c59; /* 015b:3685 jae 0x4c59 */
    TR(0x04c37); CYC(64); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:3687 xchg cx, ax */
    TR(0x04c38); AX -= CX; /* 015b:3688 sub ax, cx */
    TR(0x04c3a); DL += AL; /* 015b:368a add dl, al */
    TR(0x04c3c); DI -= AX; /* 015b:368c sub di, ax */
    TR(0x04c3e); AL = 0x30; /* 015b:368e mov al, 0x30 */
    TR(0x04c40); { uint8_t t_ = RB(DS_, DI); WB(DS_, DI, AL); AL = t_; } /* 015b:3690 xchg byte ptr [di], al */
    TR(0x04c42); /* 015b:3692 cmp al, 0x35 */
    TR(0x04c44); if (AL < 0x35) goto L04c59; /* 015b:3694 jb 0x4c59 */
    TR(0x04c46); CYC(14); if (CX == 0) goto L04c55; /* 015b:3696 jcxz 0x4c55 */
L04c48:
    TR(0x04c48); CYC(46); DI--; /* 015b:3698 dec di */
    TR(0x04c49); AL = RB(DS_, DI); /* 015b:3699 mov al, byte ptr [di] */
    TR(0x04c4b); AL++; /* 015b:369b inc al */
    TR(0x04c4d); /* 015b:369d cmp al, 0x3a */
    TR(0x04c4f); if (AL < 0x3a) goto L04c58; /* 015b:369f jb 0x4c58 */
    TR(0x04c51); CYC(25); DL++; /* 015b:36a1 inc dl */
    TR(0x04c53); if (--CX) goto L04c48; /* 015b:36a3 loop 0x4c48 */
L04c55:
    TR(0x04c55); CYC(12); CX++; /* 015b:36a5 inc cx */
    TR(0x04c56); AL = 0x31; /* 015b:36a6 mov al, 0x31 */
L04c58:
    TR(0x04c58); CYC(11); STOSB(); /* 015b:36a8 stosb byte ptr es:[di], al */
L04c59:
    TR(0x04c59); CYC(33); DI--; /* 015b:36a9 dec di */
    TR(0x04c5a); AH = CL; /* 015b:36aa mov ah, cl */
    TR(0x04c5c); AL = 0x30; /* 015b:36ac mov al, 0x30 */
    TR(0x04c5e); DF = 1; /* 015b:36ae std  */
    TR(0x04c5f); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(ZF)) break; } /* 015b:36af repe scasb al, byte ptr es:[di] */
L04c61:
    TR(0x04c61); CYC(56); DF = 0; /* 015b:36b1 cld  */
    TR(0x04c62); CX++; /* 015b:36b2 inc cx */
    TR(0x04c63); AH -= CL; /* 015b:36b3 sub ah, cl */
    TR(0x04c65); { uint8_t a_ = DL, b_ = AH; unsigned r_ = (unsigned)a_ + b_;   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:36b5 add dl, ah */
    TR(0x04c67); DI = 0x727; /* 015b:36b7 mov di, 0x727 */
    TR(0x04c6a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:36ba ret  */

/* ---- f_015b_36bc */
L04c6c:
    TR(0x04c6c); CYC(20); BH |= BH; /* 015b:36bc or bh, bh */
    TR(0x04c6e); if ((uint8_t)BH != 0) goto L04c87; /* 015b:36be jne 0x4c87 */
    TR(0x04c70); CYC(12); SI = 0x618; /* 015b:36c0 mov si, 0x618 */
L04c73:
    TR(0x04c73); CYC(38); SI = RW(DS_, (uint16_t)(SI + 0xfffe)); /* 015b:36c3 mov si, word ptr [si - 2] */
    TR(0x04c76); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:36c6 or si, si */
    TR(0x04c78); if (ZF) goto L04c89; /* 015b:36c8 je 0x4c89 */
    TR(0x04c7a); CYC(36); /* 015b:36ca cmp byte ptr [si - 5], bl */
    TR(0x04c7d); if (RB(DS_, (uint16_t)(SI + 0xfffb)) != BL) goto L04c73; /* 015b:36cd jne 0x4c73 */
    TR(0x04c7f); CYC(36); { uint8_t a_ = RB(DS_, SI), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:36cf cmp byte ptr [si], 0 */
    TR(0x04c82); if (!ZF) goto L04c89; /* 015b:36d2 jne 0x4c89 */
    TR(0x04c84); CYC(23); PUSH(0x36d7); goto L04ccd; /* 015b:36d4 call 0x4ccd */
L04c87:
    TR(0x04c87); CYC(8); SI = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:36d7 xor si, si */
L04c89:
    TR(0x04c89); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:36d9 ret  */

/* ---- f_015b_36da */
L04c8a:
    TR(0x04c8a); CYC(87); PUSH(AX); /* 015b:36da push ax */
    TR(0x04c8b); PUSH(CX); /* 015b:36db push cx */
    TR(0x04c8c); PUSH(DX); /* 015b:36dc push dx */
    TR(0x04c8d); PUSH(DI); /* 015b:36dd push di */
    TR(0x04c8e); PUSH(BX); /* 015b:36de push bx */
    TR(0x04c8f); SI = 0x616; /* 015b:36df mov si, 0x616 */
L04c92:
    TR(0x04c92); CYC(46); DI = SI; /* 015b:36e2 mov di, si */
    TR(0x04c94); SI = RW(DS_, (uint16_t)(SI + 0xfffe)); /* 015b:36e4 mov si, word ptr [si - 2] */
    TR(0x04c97); SI |= SI; /* 015b:36e7 or si, si */
    TR(0x04c99); if ((uint16_t)SI == 0) goto L04cab; /* 015b:36e9 je 0x4cab */
    TR(0x04c9b); CYC(40); /* 015b:36eb cmp word ptr [si - 4], bx */
    TR(0x04c9e); if (RW(DS_, (uint16_t)(SI + 0xfffc)) < BX) goto L04c92; /* 015b:36ee jb 0x4c92 */
    TR(0x04ca0); CYC(69); AX = RW(DS_, (uint16_t)(SI + 0xfffe)); /* 015b:36f0 mov ax, word ptr [si - 2] */
    TR(0x04ca3); WW(DS_, (uint16_t)(DI + 0xfffe), AX); /* 015b:36f3 mov word ptr [di - 2], ax */
    TR(0x04ca6); CX = RW(DS_, (uint16_t)(SI + 0xfffc)); /* 015b:36f6 mov cx, word ptr [si - 4] */
    TR(0x04ca9); goto L04cb9; /* 015b:36f9 jmp 0x4cb9 */
L04cab:
    TR(0x04cab); CYC(43); CX = BX; /* 015b:36fb mov cx, bx */
    TR(0x04cad); BX += 0x6; /* 015b:36fd add bx, 6 */
    TR(0x04cb0); PUSH(0x3703); goto L04627; /* 015b:3700 call 0x4627 */
L04cb3:
    TR(0x04cb3); CYC(36); SI = (uint16_t)(BX + 0x6); /* 015b:3703 lea si, [bx + 6] */
    TR(0x04cb6); WW(DS_, (uint16_t)(SI + 0xfffc), CX); /* 015b:3706 mov word ptr [si - 4], cx */
L04cb9:
    TR(0x04cb9); CYC(24); DI = SI; /* 015b:3709 mov di, si */
    TR(0x04cbb); AX = 0; /* 015b:370b xor ax, ax */
    TR(0x04cbd); { uint16_t a_ = CX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     CX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 015b:370d shr cx, 1 */
L04cbf:
    TR(0x04cbf); CYC(9); while (CX) { STOSW(); CX--; } /* 015b:370f rep stosw word ptr es:[di], ax */
L04cc1:
    TR(0x04cc1); CYC(12); if (!CF) goto L04cc4; /* 015b:3711 jae 0x4cc4 */
    TR(0x04cc3); CYC(11); STOSB(); /* 015b:3713 stosb byte ptr es:[di], al */
L04cc4:
    TR(0x04cc4); CYC(80); BX = POP(); /* 015b:3714 pop bx */
    TR(0x04cc5); DI = POP(); /* 015b:3715 pop di */
    TR(0x04cc6); DX = POP(); /* 015b:3716 pop dx */
    TR(0x04cc7); CX = POP(); /* 015b:3717 pop cx */
    TR(0x04cc8); AX = POP(); /* 015b:3718 pop ax */
    TR(0x04cc9); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3719 ret  */

/* ---- f_015b_371a */
L04cca:
    TR(0x04cca); CYC(30); PUSH(DI); /* 015b:371a push di */
    TR(0x04ccb); goto L04ce6; /* 015b:371b jmp 0x4ce6 */

/* ---- f_015b_371d */
L04ccd:
    TR(0x04ccd); CYC(42); PUSH(DI); /* 015b:371d push di */
    TR(0x04cce); PUSH(BX); /* 015b:371e push bx */
    TR(0x04ccf); DI = 0x618; /* 015b:371f mov di, 0x618 */
L04cd2:
    TR(0x04cd2); CYC(46); BX = DI; /* 015b:3722 mov bx, di */
    TR(0x04cd4); DI = RW(DS_, (uint16_t)(DI + 0xfffe)); /* 015b:3724 mov di, word ptr [di - 2] */
    TR(0x04cd7); DI |= DI; /* 015b:3727 or di, di */
    TR(0x04cd9); if ((uint16_t)DI == 0) goto L04cf3; /* 015b:3729 je 0x4cf3 */
    TR(0x04cdb); CYC(20); { uint16_t a_ = DI, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:372b cmp di, si */
    TR(0x04cdd); if (!ZF) goto L04cd2; /* 015b:372d jne 0x4cd2 */
    TR(0x04cdf); CYC(48); DI = RW(DS_, (uint16_t)(SI + 0xfffe)); /* 015b:372f mov di, word ptr [si - 2] */
    TR(0x04ce2); WW(DS_, (uint16_t)(BX + 0xfffe), DI); /* 015b:3732 mov word ptr [bx - 2], di */
    TR(0x04ce5); BX = POP(); /* 015b:3735 pop bx */
L04ce6:
    TR(0x04ce6); CYC(86); DI = RW(DS_, 0x614); /* 015b:3736 mov di, word ptr [0x614] */
    TR(0x04cea); WW(DS_, 0x614, SI); /* 015b:373a mov word ptr [0x614], si */
    TR(0x04cee); WW(DS_, (uint16_t)(SI + 0xfffe), DI); /* 015b:373e mov word ptr [si - 2], di */
    TR(0x04cf1); DI = POP(); /* 015b:3741 pop di */
    TR(0x04cf2); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3742 ret  */
L04cf3:
    TR(0x04cf3); CYC(15); goto L0266b; /* 015b:3743 jmp 0x266b */

/* ---- f_015b_3746 */
L04cf6:
    TR(0x04cf6); CYC(25); CX = BX; /* 015b:3746 mov cx, bx */
    TR(0x04cf8); CX += RW(DS_, 0x760); /* 015b:3748 add cx, word ptr [0x760] */
L04cfc:
    TR(0x04cfc); CYC(35); DX += RW(DS_, 0x762); /* 015b:374c add dx, word ptr [0x762] */
    TR(0x04d00); WW(DS_, 0x5fa, CX); /* 015b:3750 mov word ptr [0x5fa], cx */
L04d04:
    TR(0x04d04); CYC(44); WW(DS_, 0x5fc, DX); /* 015b:3754 mov word ptr [0x5fc], dx */
    TR(0x04d08); AX = 0; /* 015b:3758 xor ax, ax */
    TR(0x04d0a); WW(DS_, 0x760, AX); /* 015b:375a mov word ptr [0x760], ax */
L04d0d:
    TR(0x04d0d); CYC(33); WW(DS_, 0x762, AX); /* 015b:375d mov word ptr [0x762], ax */
    TR(0x04d10); goto L03ebb; /* 015b:3760 jmp 0x3ebb */

/* ---- f_015b_3763 */
L04d13:
    TR(0x04d13); CYC(37); AX = CX; /* 015b:3763 mov ax, cx */
    TR(0x04d15); { uint16_t a_ = AX, b_ = RW(DS_, 0x5fe); unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3765 sub ax, word ptr [0x5fe] */
    TR(0x04d19); if (!CF) goto L04d1d; /* 015b:3769 jae 0x4d1d */
L04d1b:
    TR(0x04d1b); CYC(8); { uint16_t a_ = AX, b_ = 1; unsigned r_ = 0u - a_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (a_ != 0);   OF = (a_ == 0x8000); } /* 015b:376b neg ax */
L04d1d:
    TR(0x04d1d); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:376d ret  */

/* ---- f_015b_376e */
L04d1e:
    TR(0x04d1e); CYC(37); AX = DX; /* 015b:376e mov ax, dx */
    TR(0x04d20); { uint16_t a_ = AX, b_ = RW(DS_, 0x600); unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3770 sub ax, word ptr [0x600] */
    TR(0x04d24); if (!CF) goto L04d28; /* 015b:3774 jae 0x4d28 */
L04d26:
    TR(0x04d26); CYC(8); { uint16_t a_ = AX, b_ = 1; unsigned r_ = 0u - a_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (a_ != 0);   OF = (a_ == 0x8000); } /* 015b:3776 neg ax */
L04d28:
    TR(0x04d28); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3778 ret  */

/* ---- f_015b_3779 */
L04d29:
    TR(0x04d29); CYC(24); /* 015b:3779 cmp cx, -1 */
    TR(0x04d2c); if (CX != 0xffff) goto L04d31; /* 015b:377c jne 0x4d31 */
L04d2e:
    TR(0x04d2e); CYC(12); CX = 0x3; /* 015b:377e mov cx, 3 */
L04d31:
    TR(0x04d31); CYC(31); { uint8_t t_ = CL; CL = AL; AL = t_; } /* 015b:3781 xchg cl, al */
    TR(0x04d33); PUSH(0x3786); goto L03e9e; /* 015b:3783 call 0x3e9e */
L04d36:
    TR(0x04d36); CYC(12); if (CF) goto L04d51; /* 015b:3786 jb 0x4d51 */
L04d38:
    TR(0x04d38); CYC(89); PUSH(BX); /* 015b:3788 push bx */
    TR(0x04d39); PUSH(DX); /* 015b:3789 push dx */
    TR(0x04d3a); CX = RW(DS_, 0x5fa); /* 015b:378a mov cx, word ptr [0x5fa] */
    TR(0x04d3e); DX = RW(DS_, 0x5fc); /* 015b:378e mov dx, word ptr [0x5fc] */
    TR(0x04d42); PUSH(0x3795); goto L03ebb; /* 015b:3792 call 0x3ebb */
L04d45:
    TR(0x04d45); CYC(75); WW(DS_, 0x5fe, CX); /* 015b:3795 mov word ptr [0x5fe], cx */
    TR(0x04d49); WW(DS_, 0x600, DX); /* 015b:3799 mov word ptr [0x600], dx */
    TR(0x04d4d); DX = POP(); /* 015b:379d pop dx */
    TR(0x04d4e); BX = POP(); /* 015b:379e pop bx */
    TR(0x04d4f); goto L04cf6; /* 015b:379f jmp 0x4cf6 */
L04d51:
    TR(0x04d51); CYC(15); goto L02635; /* 015b:37a1 jmp 0x2635 */

/* ---- f_015b_37a4 */
L04d54:
    TR(0x04d54); CYC(83); PUSH(AX); /* 015b:37a4 push ax */
    TR(0x04d55); PUSH(BX); /* 015b:37a5 push bx */
    TR(0x04d56); PUSH(SI); /* 015b:37a6 push si */
    TR(0x04d57); SI = RW(DS_, 0x62c); /* 015b:37a7 mov si, word ptr [0x62c] */
    TR(0x04d5b); SI |= SI; /* 015b:37ab or si, si */
    TR(0x04d5d); if ((uint16_t)SI == 0) goto L04d92; /* 015b:37ad je 0x4d92 */
    TR(0x04d5f); CYC(36); /* 015b:37af test byte ptr [si + 0x2e], 0x80 */
    TR(0x04d63); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x2e)) & 0x80) != 0) goto L04d92; /* 015b:37b3 jne 0x4d92 */
    TR(0x04d65); CYC(36); /* 015b:37b5 cmp byte ptr [si], 4 */
    TR(0x04d68); if (RB(DS_, SI) != 0x4) goto L04d86; /* 015b:37b8 jne 0x4d86 */
    TR(0x04d6a); CYC(36); /* 015b:37ba cmp byte ptr [0x668], 0 */
    TR(0x04d6f); if (RB(DS_, 0x668) == 0x0) goto L04d86; /* 015b:37bf je 0x4d86 */
    TR(0x04d71); CYC(55); BX = RW(DS_, (uint16_t)(SI + 0xb3)); /* 015b:37c1 mov bx, word ptr [si + 0xb3] */
    TR(0x04d75); BX -= RW(DS_, (uint16_t)(SI + 0xba)); /* 015b:37c5 sub bx, word ptr [si + 0xba] */
    TR(0x04d79); { uint16_t a_ = BX, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:37c9 sub bx, 2 */
    TR(0x04d7c); AL = 0x20; /* 015b:37cc mov al, 0x20 */
L04d7e:
    TR(0x04d7e); CYC(12); if (ZF) goto L04d86; /* 015b:37ce je 0x4d86 */
    TR(0x04d80); CYC(23); PUSH(0x37d3); goto L048cd; /* 015b:37d0 call 0x48cd */
L04d83:
    TR(0x04d83); CYC(19); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:37d3 dec bx */
    TR(0x04d84); goto L04d7e; /* 015b:37d4 jmp 0x4d7e */
L04d86:
    TR(0x04d86); CYC(31); AL = 0xd; /* 015b:37d6 mov al, 0xd */
    TR(0x04d88); PUSH(0x37db); goto L048cd; /* 015b:37d8 call 0x48cd */
L04d8b:
    TR(0x04d8b); CYC(31); AL = 0xa; /* 015b:37db mov al, 0xa */
    TR(0x04d8d); PUSH(0x37e0); goto L048cd; /* 015b:37dd call 0x48cd */
L04d90:
    TR(0x04d90); CYC(15); goto L04d97; /* 015b:37e0 jmp 0x4d97 */
L04d92:
    TR(0x04d92); CYC(31); AL = 0xd; /* 015b:37e2 mov al, 0xd */
    TR(0x04d94); PUSH(0x37e7); goto L048cd; /* 015b:37e4 call 0x48cd */
L04d97:
    TR(0x04d97); CYC(56); SI = POP(); /* 015b:37e7 pop si */
    TR(0x04d98); BX = POP(); /* 015b:37e8 pop bx */
    TR(0x04d99); AX = POP(); /* 015b:37e9 pop ax */
    TR(0x04d9a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:37ea ret  */

/* ---- f_015b_37eb */
L04d9b:
    TR(0x04d9b); CYC(78); PUSH(AX); /* 015b:37eb push ax */
    TR(0x04d9c); PUSH(RW(DS_, 0x62c)); /* 015b:37ec push word ptr [0x62c] */
    TR(0x04da0); WW(DS_, 0x62c, 0x0); /* 015b:37f0 mov word ptr [0x62c], 0 */
    TR(0x04da6); PUSH(0x37f9); goto L04d54; /* 015b:37f6 call 0x4d54 */
L04da9:
    TR(0x04da9); CYC(48); { uint16_t t_ = POP(); WW(DS_, 0x62c, t_); } /* 015b:37f9 pop word ptr [0x62c] */
    TR(0x04dad); AX = POP(); /* 015b:37fd pop ax */
    TR(0x04dae); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:37fe ret  */

/* ---- f_015b_37ff */
L04daf:
    TR(0x04daf); CYC(63); PUSH(RW(DS_, 0x62c)); /* 015b:37ff push word ptr [0x62c] */
    TR(0x04db3); WW(DS_, 0x62c, 0x0); /* 015b:3803 mov word ptr [0x62c], 0 */
    TR(0x04db9); PUSH(0x380c); goto L048cd; /* 015b:3809 call 0x48cd */
L04dbc:
    TR(0x04dbc); CYC(16); { uint16_t t_ = POP(); WW(DS_, 0x62c, t_); } /* 015b:380c pop word ptr [0x62c] */
L04dc0:
    TR(0x04dc0); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3810 ret  */

/* ---- f_015b_3811 */
L04dc1:
    TR(0x04dc1); CYC(70); PUSH(AX); /* 015b:3811 push ax */
    TR(0x04dc2); AL >>= 1; /* 015b:3812 shr al, 1 */
    TR(0x04dc4); AL >>= 1; /* 015b:3814 shr al, 1 */
    TR(0x04dc6); AL >>= 1; /* 015b:3816 shr al, 1 */
    TR(0x04dc8); AL >>= 1; /* 015b:3818 shr al, 1 */
    TR(0x04dca); PUSH(0x381d); goto L04dce; /* 015b:381a call 0x4dce */
L04dcd:
    TR(0x04dcd); CYC(12); AX = POP(); /* 015b:381d pop ax */

/* ---- f_015b_381e */
L04dce:
    TR(0x04dce); CYC(47); AL &= 0xf; /* 015b:381e and al, 0xf */
    TR(0x04dd0); AF_ = ((AL & 0xf) + (0x90 & 0xf)) > 0xf; { uint8_t a_ = AL, b_ = 0x90; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:3820 add al, 0x90 */
    TR(0x04dd2); { uint8_t o_ = AL; int c_ = CF; if ((AL & 0xf) > 9 || AF_) AL += 6; if (o_ > 0x99 || c_) { AL += 0x60; CF = 1; } else CF = 0; ZF = (AL == 0); SF = AL >> 7; } /* 015b:3822 daa  */
    TR(0x04dd3); AF_ = ((AL & 0xf) + (0x40 & 0xf) + CF) > 0xf; { uint8_t a_ = AL, b_ = 0x40; unsigned r_ = (unsigned)a_ + b_ + CF;   AL = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:3823 adc al, 0x40 */
    TR(0x04dd5); { uint8_t o_ = AL; int c_ = CF; if ((AL & 0xf) > 9 || AF_) AL += 6; if (o_ > 0x99 || c_) { AL += 0x60; CF = 1; } else CF = 0; ZF = (AL == 0); SF = AL >> 7; } /* 015b:3825 daa  */
    TR(0x04dd6); goto L04daf; /* 015b:3826 jmp 0x4daf */

/* ---- f_015b_3828 */
L04dd8:
    TR(0x04dd8); CYC(58); LODSB(CS_); /* 015b:3828 lodsb al, byte ptr cs:[si] */
    TR(0x04dda); PUSH(AX); /* 015b:382a push ax */
    TR(0x04ddb); AL &= 0x7f; /* 015b:382b and al, 0x7f */
    TR(0x04ddd); PUSH(0x3830); goto L04daf; /* 015b:382d call 0x4daf */
L04de0:
    TR(0x04de0); CYC(32); AX = POP(); /* 015b:3830 pop ax */
    TR(0x04de1); { uint8_t a_ = AL, b_ = 0x80; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:3831 test al, 0x80 */
    TR(0x04de3); if (ZF) goto L04dd8; /* 015b:3833 je 0x4dd8 */
    TR(0x04de5); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3835 ret  */

/* ---- f_015b_3836 */
L04de6:
    TR(0x04de6); CYC(58); AX = POP(); /* 015b:3836 pop ax */
    TR(0x04de7); PUSH(SI); /* 015b:3837 push si */
    TR(0x04de8); SI = AX; /* 015b:3838 mov si, ax */
    TR(0x04dea); PUSH(0x383d); goto L04dd8; /* 015b:383a call 0x4dd8 */
L04ded:
    TR(0x04ded); CYC(35); AX = SI; /* 015b:383d mov ax, si */
    TR(0x04def); SI = POP(); /* 015b:383f pop si */
    TR(0x04df0); jkey = 0x015b0 + AX; goto dispatch; /* 015b:3840 jmp ax */

/* ---- f_015b_3842 */
L04df2:
    TR(0x04df2); CYC(18); CX = RW(DS_, BX); /* 015b:3842 mov cx, word ptr [bx] */

/* ---- f_015b_3844 */
L04df4:
    TR(0x04df4); CYC(14); if (CX == 0) goto L04dc0; /* 015b:3844 jcxz 0x4dc0 */
L04df6:
    TR(0x04df6); CYC(18); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 015b:3846 mov si, word ptr [bx + 2] */

/* ---- f_015b_3849 */
L04df9:
    TR(0x04df9); CYC(35); LODSB(DS_); /* 015b:3849 lodsb al, byte ptr [si] */
    TR(0x04dfa); PUSH(0x384d); goto L048cd; /* 015b:384a call 0x48cd */
L04dfd:
    TR(0x04dfd); CYC(17); if (--CX) goto L04df9; /* 015b:384d loop 0x4df9 */
L04dff:
    TR(0x04dff); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:384f ret  */

/* ---- f_015b_38d2 */
L04e82:
    TR(0x04e82); CYC(16); { uint16_t t_ = POP(); WW(DS_, 0x768, t_); } /* 015b:38d2 pop word ptr [0x768] */
L04e86:
    TR(0x04e86); CYC(18); WW(DS_, 0x61a, SP); /* 015b:38d6 mov word ptr [0x61a], sp */
L04e8a:
    TR(0x04e8a); CYC(15); PUSH(BP); /* 015b:38da push bp */
L04e8b:
    TR(0x04e8b); CYC(15); PUSH(SI); /* 015b:38db push si */
L04e8c:
    TR(0x04e8c); CYC(15); PUSH(DI); /* 015b:38dc push di */
L04e8d:
    TR(0x04e8d); CYC(30); PUSH(AX); /* 015b:38dd push ax */
    TR(0x04e8e); PUSH(CX); /* 015b:38de push cx */
L04e8f:
    TR(0x04e8f); CYC(15); PUSH(DX); /* 015b:38df push dx */
L04e90:
    TR(0x04e90); CYC(15); PUSH(BX); /* 015b:38e0 push bx */
L04e91:
    TR(0x04e91); CYC(23); { uint16_t o_ = RW(DS_, 0x768); PUSH(0x38e5); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:38e1 call word ptr [0x768] */
L04e95:
    TR(0x04e95); CYC(12); BX = POP(); /* 015b:38e5 pop bx */
L04e96:
    TR(0x04e96); CYC(12); DX = POP(); /* 015b:38e6 pop dx */
L04e97:
    TR(0x04e97); CYC(12); CX = POP(); /* 015b:38e7 pop cx */
L04e98:
    TR(0x04e98); CYC(12); AX = POP(); /* 015b:38e8 pop ax */
L04e99:
    TR(0x04e99); CYC(12); DI = POP(); /* 015b:38e9 pop di */
L04e9a:
    TR(0x04e9a); CYC(58); SI = POP(); /* 015b:38ea pop si */
    TR(0x04e9b); BP = POP(); /* 015b:38eb pop bp */
    TR(0x04e9c); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 015b:38ec retf  */

/* ---- f_015b_3914 */
L04ec4:
    TR(0x04ec4); CYC(84); CX = 0x2; /* 015b:3914 mov cx, 2 */
    TR(0x04ec7); SI += CX; /* 015b:3917 add si, cx */
    TR(0x04ec9); DI += CX; /* 015b:3919 add di, cx */
    TR(0x04ecb); AX = RW(DS_, SI); /* 015b:391b mov ax, word ptr [si] */
    TR(0x04ecd); BX = RW(DS_, DI); /* 015b:391d mov bx, word ptr [di] */
    TR(0x04ecf); BH |= BH; /* 015b:391f or bh, bh */
    TR(0x04ed1); if ((uint8_t)BH == 0) goto L04eec; /* 015b:3921 je 0x4eec */
L04ed3:
    TR(0x04ed3); CYC(20); AH |= AH; /* 015b:3923 or ah, ah */
    TR(0x04ed5); if ((uint8_t)AH == 0) goto L04ee6; /* 015b:3925 je 0x4ee6 */
L04ed7:
    TR(0x04ed7); CYC(28); { uint8_t a_ = BL, b_ = AL; unsigned r_ = (unsigned)(a_ ^ b_);   BL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0; } /* 015b:3927 xor bl, al */
    TR(0x04ed9); { uint8_t a_ = AL; unsigned c_ = CF; CF = (a_ >> 7) & 1; AL = (uint8_t)((a_ << 1) | c_);   OF = ((a_ >> 6) & 1) ^ CF; } /* 015b:3929 rcl al, 1 */
    TR(0x04edb); if (SF) goto L04ef2; /* 015b:392b js 0x4ef2 */
L04edd:
    TR(0x04edd); CYC(12); if (!CF) goto L04ee1; /* 015b:392d jae 0x4ee1 */
    TR(0x04edf); CYC(8); { uint16_t t_ = DI; DI = SI; SI = t_; } /* 015b:392f xchg di, si */
L04ee1:
    TR(0x04ee1); CYC(13); DF = 1; /* 015b:3931 std  */
    TR(0x04ee2); while (CX) { uint16_t a_ = RW(DS_, SI), b_ = RW(ES_, DI); SI += DF ? -2 : 2; DI += DF ? -2 : 2; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint16_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 15) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; CX--; if (!(ZF)) break; } /* 015b:3932 repe cmpsw word ptr [si], word ptr es:[di] */
L04ee4:
    TR(0x04ee4); CYC(24); DF = 0; /* 015b:3934 cld  */
    TR(0x04ee5); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3935 ret  */
L04ee6:
    TR(0x04ee6); CYC(40); { uint8_t a_ = BH, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0; } /* 015b:3936 or bh, bh */
    TR(0x04ee8); { uint8_t a_ = BL; unsigned c_ = CF; CF = (a_ >> 7) & 1; BL = (uint8_t)((a_ << 1) | c_);   OF = ((a_ >> 6) & 1) ^ CF; } /* 015b:3938 rcl bl, 1 */
    TR(0x04eea); CF = !CF; /* 015b:393a cmc  */
    TR(0x04eeb); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:393b ret  */
L04eec:
    TR(0x04eec); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:393c or ah, ah */
    TR(0x04eee); if (ZF) goto L04ef2; /* 015b:393e je 0x4ef2 */
    TR(0x04ef0); CYC(8); { uint8_t a_ = AL; unsigned c_ = CF; CF = (a_ >> 7) & 1; AL = (uint8_t)((a_ << 1) | c_);   OF = ((a_ >> 6) & 1) ^ CF; } /* 015b:3940 rcl al, 1 */
L04ef2:
    TR(0x04ef2); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3942 ret  */
L04f09:
    TR(0x04f09); CYC(23); PUSH(0x395c); goto L05175; /* 015b:3959 call 0x5175 */
L04f0c:
    TR(0x04f0c); CYC(8); AH = AL; /* 015b:395c mov ah, al */
L04f0e:
    TR(0x04f0e); CYC(20); /* 015b:395e cmp al, 0x22 */
    TR(0x04f10); if (AL == 0x22) goto L04f15; /* 015b:3960 je 0x4f15 */
    TR(0x04f12); CYC(12); AH = 0x2c; /* 015b:3962 mov ah, 0x2c */
    TR(0x04f14); SI--; /* 015b:3964 dec si */
L04f15:
    TR(0x04f15); CYC(16); DX = SI; /* 015b:3965 mov dx, si */
    TR(0x04f17); CX = 0; /* 015b:3967 xor cx, cx */
L04f19:
    TR(0x04f19); CYC(32); LODSB(DS_); /* 015b:3969 lodsb al, byte ptr [si] */
    TR(0x04f1a); /* 015b:396a cmp al, ah */
    TR(0x04f1c); if (AL == AH) goto L04f29; /* 015b:396c je 0x4f29 */
L04f1e:
    TR(0x04f1e); CYC(25); AL |= AL; /* 015b:396e or al, al */
    TR(0x04f20); if (--CX && !ZF) goto L04f19; /* 015b:3970 loopne 0x4f19 */
    TR(0x04f22); CYC(28); CX++; /* 015b:3972 inc cx */
    TR(0x04f23); /* 015b:3973 cmp ah, 0x2c */
    TR(0x04f26); if (AH == 0x2c) goto L04f29; /* 015b:3976 je 0x4f29 */
    TR(0x04f28); CYC(4); SI--; /* 015b:3978 dec si */
L04f29:
    TR(0x04f29); CYC(32); CX = (uint16_t)(0u - CX); /* 015b:3979 neg cx */
    TR(0x04f2b); /* 015b:397b cmp ah, 0x2c */
    TR(0x04f2e); if (AH != 0x2c) goto L04f3f; /* 015b:397e jne 0x4f3f */
    TR(0x04f30); CYC(61); SI--; /* 015b:3980 dec si */
    TR(0x04f31); DI = SI; /* 015b:3981 mov di, si */
    TR(0x04f33); DI--; /* 015b:3983 dec di */
    TR(0x04f34); AL = 0x20; /* 015b:3984 mov al, 0x20 */
    TR(0x04f36); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 015b:3986 cmp al, al */
    TR(0x04f38); DF = 1; /* 015b:3988 std  */
    TR(0x04f39); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(ZF)) break; } /* 015b:3989 repe scasb al, byte ptr es:[di] */
    TR(0x04f3b); DF = 0; /* 015b:398b cld  */
    TR(0x04f3c); if (ZF) goto L04f3f; /* 015b:398c je 0x4f3f */
    TR(0x04f3e); CYC(4); CX++; /* 015b:398e inc cx */
L04f3f:
    TR(0x04f3f); CYC(31); BX = CX; /* 015b:398f mov bx, cx */
    TR(0x04f41); PUSH(0x3994); goto L045e0; /* 015b:3991 call 0x45e0 */
L04f44:
    TR(0x04f44); CYC(38); WW(DS_, 0xaa, BX); /* 015b:3994 mov word ptr [0xaa], bx */
    TR(0x04f48); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3998 ret  */
L04f49:
    TR(0x04f49); CYC(15); goto L04f09; /* 015b:3999 jmp 0x4f09 */
L04f4b:
    TR(0x04f4b); CYC(23); PUSH(0x399e); goto L05175; /* 015b:399b call 0x5175 */
L04f4e:
    TR(0x04f4e); CYC(32); CX = 0xf04; /* 015b:399e mov cx, 0xf04 */
    TR(0x04f51); /* 015b:39a1 cmp al, 0x48 */
    TR(0x04f53); if (AL == 0x48) goto L04f5c; /* 015b:39a3 je 0x4f5c */
    TR(0x04f55); CYC(32); CX = 0x703; /* 015b:39a5 mov cx, 0x703 */
    TR(0x04f58); /* 015b:39a8 cmp al, 0x4f */
    TR(0x04f5a); if (AL != 0x4f) goto L04f5f; /* 015b:39aa jne 0x4f5f */
L04f5c:
    TR(0x04f5c); CYC(23); PUSH(0x39af); goto L05175; /* 015b:39ac call 0x5175 */
L04f5f:
    TR(0x04f5f); CYC(20); { uint8_t a_ = AL, b_ = 0x30; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:39af sub al, 0x30 */
    TR(0x04f61); if (CF) goto L04f7e; /* 015b:39b1 jb 0x4f7e */
    TR(0x04f63); CYC(20); /* 015b:39b3 cmp al, 9 */
    TR(0x04f65); if (AL <= 0x9) goto L04f6d; /* 015b:39b5 jbe 0x4f6d */
    TR(0x04f67); CYC(28); AL -= 0x7; /* 015b:39b7 sub al, 7 */
    TR(0x04f69); /* 015b:39b9 cmp al, 0xa */
    TR(0x04f6b); if (AL < 0xa) goto L04f7e; /* 015b:39bb jb 0x4f7e */
L04f6d:
    TR(0x04f6d); CYC(20); /* 015b:39bd cmp al, ch */
    TR(0x04f6f); if (AL > CH) goto L04f7e; /* 015b:39bf ja 0x4f7e */
    TR(0x04f71); CYC(24); { uint8_t a_ = DH, b_ = 0xe0; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 015b:39c1 test dh, 0xe0 */
    TR(0x04f74); if (!ZF) goto L04fe1; /* 015b:39c4 jne 0x4fe1 */
    TR(0x04f76); CYC(24); { uint16_t a_ = DX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:39c6 shl dx, cl */
    TR(0x04f78); if (CF) goto L04fe1; /* 015b:39c8 jb 0x4fe1 */
    TR(0x04f7a); CYC(23); DL |= AL; /* 015b:39ca or dl, al */
    TR(0x04f7c); goto L04f5c; /* 015b:39cc jmp 0x4f5c */
L04f7e:
    TR(0x04f7e); CYC(40); SI--; /* 015b:39ce dec si */
    TR(0x04f7f); CX = 0; /* 015b:39cf xor cx, cx */
    TR(0x04f81); AL = 0xff; /* 015b:39d1 mov al, 0xff */
    TR(0x04f83); DX |= DX; /* 015b:39d3 or dx, dx */
    TR(0x04f85); if ((int16_t)DX >= 0) goto L04f8b; /* 015b:39d5 jns 0x4f8b */
    TR(0x04f87); CYC(16); DX = (uint16_t)(0u - DX); /* 015b:39d7 neg dx */
    TR(0x04f89); AL = 0; /* 015b:39d9 xor al, al */
L04f8b:
    TR(0x04f8b); CYC(27); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:39db or al, al */
    TR(0x04f8d); PUSH(GETFLAGS()); /* 015b:39dd pushf  */
    TR(0x04f8e); goto L04fb9; /* 015b:39de jmp 0x4fb9 */

/* ---- f_015b_39e0 */
L04f90:
    TR(0x04f90); CYC(36); /* 015b:39e0 cmp byte ptr [0x75e], 3 */
    TR(0x04f95); if (RB(DS_, 0x75e) == 0x3) goto L04f49; /* 015b:39e5 je 0x4f49 */
L04f97:
    TR(0x04f97); CYC(101); BX = 0; /* 015b:39e7 xor bx, bx */
    TR(0x04f99); DX = BX; /* 015b:39e9 mov dx, bx */
    TR(0x04f9b); BP = BX; /* 015b:39eb mov bp, bx */
    TR(0x04f9d); WW(DS_, 0x76a, BX); /* 015b:39ed mov word ptr [0x76a], bx */
    TR(0x04fa1); WB(DS_, 0x75f, 0x4); /* 015b:39f1 mov byte ptr [0x75f], 4 */
    TR(0x04fa6); WB(DS_, 0x76c, BL); /* 015b:39f6 mov byte ptr [0x76c], bl */
    TR(0x04faa); PUSH(0x39fd); goto L05175; /* 015b:39fa call 0x5175 */
L04fad:
    TR(0x04fad); CYC(20); /* 015b:39fd cmp al, 0x26 */
    TR(0x04faf); if (AL == 0x26) goto L04f4b; /* 015b:39ff je 0x4f4b */
L04fb1:
    TR(0x04fb1); CYC(27); SI--; /* 015b:3a01 dec si */
    TR(0x04fb2); PUSH(0x3a05); goto L050ac; /* 015b:3a02 call 0x50ac */
L04fb5:
    TR(0x04fb5); CYC(27); PUSH(GETFLAGS()); /* 015b:3a05 pushf  */
    TR(0x04fb6); PUSH(0x3a09); goto L050d4; /* 015b:3a06 call 0x50d4 */
L04fb9:
    TR(0x04fb9); CYC(42); AX = RW(DS_, 0x75e); /* 015b:3a09 mov ax, word ptr [0x75e] */
    TR(0x04fbc); /* 015b:3a0c cmp ah, 4 */
    TR(0x04fbf); if (AH > 0x4) goto L04fcc; /* 015b:3a0f ja 0x4fcc */
L04fc1:
    TR(0x04fc1); CYC(20); /* 015b:3a11 cmp al, ah */
    TR(0x04fc3); if (AL <= AH) goto L04fe4; /* 015b:3a13 jbe 0x4fe4 */
    TR(0x04fc5); CYC(28); WB(DS_, 0x75f, 0x8); /* 015b:3a15 mov byte ptr [0x75f], 8 */
    TR(0x04fca); DI = 0; /* 015b:3a1a xor di, di */
L04fcc:
    TR(0x04fcc); CYC(59); SETFLAGS(POP()); /* 015b:3a1c popf  */
    TR(0x04fcd); PUSH(CX); /* 015b:3a1d push cx */
    TR(0x04fce); CX = BX; /* 015b:3a1e mov cx, bx */
    TR(0x04fd0); BX = BP; /* 015b:3a20 mov bx, bp */
    TR(0x04fd2); AX = 0xc000; /* 015b:3a22 mov ax, 0xc000 */
    TR(0x04fd5); if (!ZF) goto L04fd9; /* 015b:3a25 jne 0x4fd9 */
    TR(0x04fd7); CYC(8); AL = 0x80; /* 015b:3a27 mov al, 0x80 */
L04fd9:
    TR(0x04fd9); CYC(38); PUSH(SI); /* 015b:3a29 push si */
    TR(0x04fda); PUSH(0x3a2d); goto L0576a; /* 015b:3a2a call 0x576a */
L04fdd:
    TR(0x04fdd); CYC(39); SI = POP(); /* 015b:3a2d pop si */
    TR(0x04fde); CX = POP(); /* 015b:3a2e pop cx */
    TR(0x04fdf); goto L04fef; /* 015b:3a2f jmp 0x4fef */
L04fe1:
    TR(0x04fe1); CYC(15); goto L02638; /* 015b:3a31 jmp 0x2638 */
L04fe4:
    TR(0x04fe4); CYC(4); SETFLAGS(POP()); /* 015b:3a34 popf  */
L04fe5:
    TR(0x04fe5); CYC(24); AX = 0xa000; /* 015b:3a35 mov ax, 0xa000 */
    TR(0x04fe8); if (!ZF) goto L04fec; /* 015b:3a38 jne 0x4fec */
L04fea:
    TR(0x04fea); CYC(8); AL = 0x80; /* 015b:3a3a mov al, 0x80 */
L04fec:
    TR(0x04fec); CYC(23); PUSH(0x3a3f); goto L02924; /* 015b:3a3c call 0x2924 */
L04fef:
    TR(0x04fef); CYC(23); PUSH(0x3a42); goto L05175; /* 015b:3a3f call 0x5175 */
L04ff2:
    TR(0x04ff2); CYC(20); /* 015b:3a42 cmp al, 0x25 */
    TR(0x04ff4); if (AL == 0x25) goto L05022; /* 015b:3a44 je 0x5022 */
L04ff6:
    TR(0x04ff6); CYC(20); /* 015b:3a46 cmp al, 0x23 */
    TR(0x04ff8); if (AL == 0x23) goto L05022; /* 015b:3a48 je 0x5022 */
L04ffa:
    TR(0x04ffa); CYC(20); /* 015b:3a4a cmp al, 0x21 */
    TR(0x04ffc); if (AL == 0x21) goto L05022; /* 015b:3a4c je 0x5022 */
L04ffe:
    TR(0x04ffe); CYC(20); /* 015b:3a4e cmp al, 0x44 */
    TR(0x05000); if (AL == 0x44) goto L05009; /* 015b:3a50 je 0x5009 */
L05002:
    TR(0x05002); CYC(20); /* 015b:3a52 cmp al, 0x45 */
    TR(0x05004); if (AL == 0x45) goto L05009; /* 015b:3a54 je 0x5009 */
L05006:
    TR(0x05006); CYC(19); SI--; /* 015b:3a56 dec si */
    TR(0x05007); goto L05022; /* 015b:3a57 jmp 0x5022 */
L05009:
    TR(0x05009); CYC(23); PUSH(0x3a5c); goto L050ac; /* 015b:3a59 call 0x50ac */
L0500c:
    TR(0x0500c); CYC(73); PUSH(GETFLAGS()); /* 015b:3a5c pushf  */
    TR(0x0500d); BX = 0; /* 015b:3a5d xor bx, bx */
    TR(0x0500f); WB(DS_, 0x76c, 0x1); /* 015b:3a5f mov byte ptr [0x76c], 1 */
    TR(0x05014); WW(DS_, 0x76a, BX); /* 015b:3a64 mov word ptr [0x76a], bx */
    TR(0x05018); PUSH(0x3a6b); goto L050bd; /* 015b:3a68 call 0x50bd */
L0501b:
    TR(0x0501b); CYC(16); SETFLAGS(POP()); /* 015b:3a6b popf  */
    TR(0x0501c); if (!ZF) goto L05020; /* 015b:3a6c jne 0x5020 */
    TR(0x0501e); CYC(8); BX = (uint16_t)(0u - BX); /* 015b:3a6e neg bx */
L05020:
    TR(0x05020); CYC(8); CX += BX; /* 015b:3a70 add cx, bx */
L05022:
    TR(0x05022); CYC(14); if (CX == 0) goto L0508c; /* 015b:3a72 jcxz 0x508c */
    TR(0x05024); CYC(24); /* 015b:3a74 cmp cx, 0x26 */
    TR(0x05027); if ((int16_t)CX > (int16_t)0x26) goto L04fe1; /* 015b:3a77 jg 0x4fe1 */
    TR(0x05029); CYC(24); /* 015b:3a79 cmp cx, -0x37 */
    TR(0x0502c); if ((int16_t)CX < (int16_t)0xffc9) goto L0509d; /* 015b:3a7c jl 0x509d */
    TR(0x0502e); CYC(43); PUSH(SI); /* 015b:3a7e push si */
    TR(0x0502f); DI = CX; /* 015b:3a7f mov di, cx */
    TR(0x05031); DI |= DI; /* 015b:3a81 or di, di */
    TR(0x05033); if ((int16_t)DI >= 0) goto L05037; /* 015b:3a83 jns 0x5037 */
    TR(0x05035); CYC(8); DI = (uint16_t)(0u - DI); /* 015b:3a85 neg di */
L05037:
    TR(0x05037); CYC(24); /* 015b:3a87 cmp di, 0x26 */
    TR(0x0503a); if ((int16_t)DI <= (int16_t)0x26) goto L05041; /* 015b:3a8a jle 0x5041 */
    TR(0x0503c); CYC(24); WB(DS_, 0xad, (uint8_t)(RB(DS_, 0xad) - 0x80)); /* 015b:3a8c sub byte ptr [0xad], 0x80 */
L05041:
    TR(0x05041); CYC(60); DI <<= 1; /* 015b:3a91 shl di, 1 */
    TR(0x05043); DI <<= 1; /* 015b:3a93 shl di, 1 */
    TR(0x05045); DI <<= 1; /* 015b:3a95 shl di, 1 */
    TR(0x05047); /* 015b:3a97 cmp byte ptr [0x75f], 8 */
    TR(0x0504c); if (RB(DS_, 0x75f) == 0x8) goto L05078; /* 015b:3a9c je 0x5078 */
    TR(0x0504e); CYC(68); DI += 0x37c; /* 015b:3a9e add di, 0x37c */
    TR(0x05052); SI = 0xaa; /* 015b:3aa2 mov si, 0xaa */
    TR(0x05055); /* 015b:3aa5 cmp word ptr [di - 2], 0x8000 */
    TR(0x0505a); if (RW(DS_, (uint16_t)(DI + 0xfffe)) < 0x8000) goto L0506a; /* 015b:3aaa jb 0x506a */
    TR(0x0505c); CYC(119); SI -= 0x4; /* 015b:3aac sub si, 4 */
    TR(0x0505f); { uint16_t t_ = DI; DI = SI; SI = t_; } /* 015b:3aaf xchg di, si */
    TR(0x05061); MOVSW(DS_); /* 015b:3ab1 movsw word ptr es:[di], word ptr [si] */
    TR(0x05062); MOVSW(DS_); /* 015b:3ab2 movsw word ptr es:[di], word ptr [si] */
    TR(0x05063); SI = DI; /* 015b:3ab3 mov si, di */
    TR(0x05065); DI = 0xa6; /* 015b:3ab5 mov di, 0xa6 */
    TR(0x05068); WW(DS_, DI, (uint16_t)(RW(DS_, DI) + 1)); /* 015b:3ab8 inc word ptr [di] */
L0506a:
    TR(0x0506a); CYC(20); CX |= CX; /* 015b:3aba or cx, cx */
    TR(0x0506c); if ((int16_t)CX >= 0) goto L05073; /* 015b:3abc jns 0x5073 */
    TR(0x0506e); CYC(23); PUSH(0x3ac1); goto L02a15; /* 015b:3abe call 0x2a15 */
L05071:
    TR(0x05071); CYC(15); goto L0508b; /* 015b:3ac1 jmp 0x508b */
L05073:
    TR(0x05073); CYC(23); PUSH(0x3ac6); goto L02995; /* 015b:3ac3 call 0x2995 */
L05076:
    TR(0x05076); CYC(15); goto L0508b; /* 015b:3ac6 jmp 0x508b */
L05078:
    TR(0x05078); CYC(48); DI += 0x378; /* 015b:3ac8 add di, 0x378 */
    TR(0x0507c); SI = 0xa6; /* 015b:3acc mov si, 0xa6 */
    TR(0x0507f); CX |= CX; /* 015b:3acf or cx, cx */
    TR(0x05081); if ((int16_t)CX >= 0) goto L05088; /* 015b:3ad1 jns 0x5088 */
    TR(0x05083); CYC(23); PUSH(0x3ad6); goto L05854; /* 015b:3ad3 call 0x5854 */
L05086:
    TR(0x05086); CYC(15); goto L0508b; /* 015b:3ad6 jmp 0x508b */
L05088:
    TR(0x05088); CYC(23); PUSH(0x3adb); goto L05806; /* 015b:3ad8 call 0x5806 */
L0508b:
    TR(0x0508b); CYC(12); SI = POP(); /* 015b:3adb pop si */
L0508c:
    TR(0x0508c); CYC(38); AX = RW(DS_, 0x75e); /* 015b:3adc mov ax, word ptr [0x75e] */
    TR(0x0508f); { uint8_t a_ = AL, b_ = AH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:3adf cmp al, ah */
    TR(0x05091); if (ZF) goto L050b9; /* 015b:3ae1 je 0x50b9 */
L05093:
    TR(0x05093); CYC(20); /* 015b:3ae3 cmp al, 2 */
    TR(0x05095); if (AL == 0x2) goto L050a6; /* 015b:3ae5 je 0x50a6 */
    TR(0x05097); CYC(20); PUSH(CS_); PUSH(0x3aec); CS_ = SEG(0x15b); goto L039c9; /* 015b:3ae7 lcall 0x15b, 0x2419 */
L0509c:
    TR(0x0509c); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3aec ret  */
L0509d:
    TR(0x0509d); CYC(60); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:3aed xor ax, ax */
    TR(0x0509f); WW(DS_, 0xaa, AX); /* 015b:3aef mov word ptr [0xaa], ax */
    TR(0x050a2); WB(DS_, 0xad, AL); /* 015b:3af2 mov byte ptr [0xad], al */
    TR(0x050a5); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3af5 ret  */
L050a6:
    TR(0x050a6); CYC(20); PUSH(CS_); PUSH(0x3afb); CS_ = SEG(0x15b); goto L03a3e; /* 015b:3af6 lcall 0x15b, 0x248e */
L050ab:
    TR(0x050ab); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3afb ret  */

/* ---- f_015b_3afc */
L050ac:
    TR(0x050ac); CYC(23); PUSH(0x3aff); goto L05175; /* 015b:3afc call 0x5175 */
L050af:
    TR(0x050af); CYC(20); { uint8_t a_ = AL, b_ = 0x2d; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:3aff cmp al, 0x2d */
    TR(0x050b1); if (ZF) goto L050b9; /* 015b:3b01 je 0x50b9 */
L050b3:
    TR(0x050b3); CYC(20); { uint8_t a_ = AL, b_ = 0x2b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:3b03 cmp al, 0x2b */
    TR(0x050b5); if (!ZF) goto L050b8; /* 015b:3b05 jne 0x50b8 */
    TR(0x050b7); CYC(4); SI++; /* 015b:3b07 inc si */
L050b8:
    TR(0x050b8); CYC(4); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3b08 dec si */
L050b9:
    TR(0x050b9); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3b09 ret  */
L050ba:
    TR(0x050ba); CYC(12); BX = 0x7fff; /* 015b:3b0a mov bx, 0x7fff */

/* ---- f_015b_3b0d */
L050bd:
    TR(0x050bd); CYC(23); PUSH(0x3b10); goto L05149; /* 015b:3b0d call 0x5149 */
L050c0:
    TR(0x050c0); CYC(28); /* 015b:3b10 cmp bx, 0xccc */
    TR(0x050c4); if (BX > 0xccc) goto L050ba; /* 015b:3b14 ja 0x50ba */
    TR(0x050c6); CYC(52); BX <<= 1; /* 015b:3b16 shl bx, 1 */
    TR(0x050c8); AX += BX; /* 015b:3b18 add ax, bx */
    TR(0x050ca); BX <<= 1; /* 015b:3b1a shl bx, 1 */
    TR(0x050cc); BX <<= 1; /* 015b:3b1c shl bx, 1 */
    TR(0x050ce); BX += AX; /* 015b:3b1e add bx, ax */
    TR(0x050d0); if ((int16_t)BX < 0) goto L050ba; /* 015b:3b20 js 0x50ba */
    TR(0x050d2); CYC(15); goto L050bd; /* 015b:3b22 jmp 0x50bd */

/* ---- f_015b_3b24 */
L050d4:
    TR(0x050d4); CYC(8); CX = 0; /* 015b:3b24 xor cx, cx */
L050d6:
    TR(0x050d6); CYC(23); PUSH(0x3b29); goto L05149; /* 015b:3b26 call 0x5149 */
L050d9:
    TR(0x050d9); CYC(52); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b29 shl dx, 1 */
    TR(0x050db); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b2b rcl bx, 1 */
    TR(0x050dd); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b2d add ax, dx */
    TR(0x050df); DI = BX; /* 015b:3b2f mov di, bx */
    TR(0x050e1); { uint16_t a_ = DI, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_; } /* 015b:3b31 adc di, 0 */
    TR(0x050e4); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b34 shl dx, 1 */
L050e6:
    TR(0x050e6); CYC(60); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b36 rcl bx, 1 */
    TR(0x050e8); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b38 shl dx, 1 */
    TR(0x050ea); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b3a rcl bx, 1 */
    TR(0x050ec); { uint16_t a_ = DX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b3c add dx, ax */
    TR(0x050ee); { uint16_t a_ = BX, b_ = DI; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:3b3e adc bx, di */
    TR(0x050f0); BH |= BH; /* 015b:3b40 or bh, bh */
    TR(0x050f2); if ((uint8_t)BH == 0) goto L050d6; /* 015b:3b42 je 0x50d6 */
    TR(0x050f4); CYC(28); WB(DS_, 0x75f, 0x8); /* 015b:3b44 mov byte ptr [0x75f], 8 */
    TR(0x050f9); DI = 0; /* 015b:3b49 xor di, di */
L050fb:
    TR(0x050fb); CYC(23); PUSH(0x3b4e); goto L05149; /* 015b:3b4b call 0x5149 */
L050fe:
    TR(0x050fe); CYC(335); PUSH(AX); /* 015b:3b4e push ax */
    TR(0x050ff); PUSH(DI); /* 015b:3b4f push di */
    TR(0x05100); PUSH(BP); /* 015b:3b50 push bp */
    TR(0x05101); PUSH(BX); /* 015b:3b51 push bx */
    TR(0x05102); PUSH(DX); /* 015b:3b52 push dx */
    TR(0x05103); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b53 shl dx, 1 */
    TR(0x05105); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b55 rcl bx, 1 */
    TR(0x05107); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:3b57 rcl bp, 1 */
    TR(0x05109); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_); } /* 015b:3b59 rcl di, 1 */
    TR(0x0510b); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b5b shl dx, 1 */
    TR(0x0510d); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b5d rcl bx, 1 */
    TR(0x0510f); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:3b5f rcl bp, 1 */
    TR(0x05111); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_); } /* 015b:3b61 rcl di, 1 */
    TR(0x05113); AX = POP(); /* 015b:3b63 pop ax */
    TR(0x05114); { uint16_t a_ = DX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b64 add dx, ax */
    TR(0x05116); AX = POP(); /* 015b:3b66 pop ax */
    TR(0x05117); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b67 adc bx, ax */
    TR(0x05119); AX = POP(); /* 015b:3b69 pop ax */
    TR(0x0511a); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b6a adc bp, ax */
    TR(0x0511c); AX = POP(); /* 015b:3b6c pop ax */
    TR(0x0511d); { uint16_t a_ = DI, b_ = AX; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_; } /* 015b:3b6d adc di, ax */
    TR(0x0511f); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:3b6f shl dx, 1 */
    TR(0x05121); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:3b71 rcl bx, 1 */
    TR(0x05123); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:3b73 rcl bp, 1 */
    TR(0x05125); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_); } /* 015b:3b75 rcl di, 1 */
    TR(0x05127); AX = POP(); /* 015b:3b77 pop ax */
    TR(0x05128); { uint16_t a_ = DX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b78 add dx, ax */
    TR(0x0512a); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b7a adc bx, 0 */
    TR(0x0512d); { uint16_t a_ = BP, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:3b7d adc bp, 0 */
    TR(0x05130); { uint16_t a_ = DI, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_; } /* 015b:3b80 adc di, 0 */
    TR(0x05133); /* 015b:3b83 cmp di, 0x1999 */
    TR(0x05137); if (DI < 0x1999) goto L050fb; /* 015b:3b87 jb 0x50fb */
    TR(0x05139); CYC(27); WW(DS_, 0x76a, (uint16_t)(RW(DS_, 0x76a) + 1)); /* 015b:3b89 inc word ptr [0x76a] */
L0513d:
    TR(0x0513d); CYC(23); PUSH(0x3b90); goto L05149; /* 015b:3b8d call 0x5149 */
L05140:
    TR(0x05140); CYC(20); AL |= AL; /* 015b:3b90 or al, al */
    TR(0x05142); if ((uint8_t)AL == 0) goto L05147; /* 015b:3b92 je 0x5147 */
    TR(0x05144); CYC(12); DL |= 0x1; /* 015b:3b94 or dl, 1 */
L05147:
    TR(0x05147); CYC(15); goto L0513d; /* 015b:3b97 jmp 0x513d */

/* ---- f_015b_3b99 */
L05149:
    TR(0x05149); CYC(23); PUSH(0x3b9c); goto L05175; /* 015b:3b99 call 0x5175 */
L0514c:
    TR(0x0514c); CYC(20); { uint8_t a_ = AL, b_ = 0x30; unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   CF = ((r_ >> 8) & 1); } /* 015b:3b9c sub al, 0x30 */
    TR(0x0514e); if (CF) goto L0515a; /* 015b:3b9e jb 0x515a */
L05150:
    TR(0x05150); CYC(20); /* 015b:3ba0 cmp al, 9 */
    TR(0x05152); if (AL > 0x9) goto L0515a; /* 015b:3ba2 ja 0x515a */
L05154:
    TR(0x05154); CYC(4); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3ba4 cwde  */
L05155:
    TR(0x05155); CYC(17); { uint16_t a_ = CX, b_ = RW(DS_, 0x76a); unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3ba5 add cx, word ptr [0x76a] */
L05159:
    TR(0x05159); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3ba9 ret  */
L0515a:
    TR(0x0515a); CYC(20); /* 015b:3baa cmp al, 0xfe */
    TR(0x0515c); if (AL != 0xfe) goto L05170; /* 015b:3bac jne 0x5170 */
    TR(0x0515e); CYC(36); /* 015b:3bae cmp byte ptr [0x76c], 0 */
    TR(0x05163); if (RB(DS_, 0x76c) != 0x0) goto L05170; /* 015b:3bb3 jne 0x5170 */
    TR(0x05165); CYC(62); WB(DS_, 0x76c, 0x1); /* 015b:3bb5 mov byte ptr [0x76c], 1 */
    TR(0x0516a); WW(DS_, 0x76a, (uint16_t)(RW(DS_, 0x76a) - 1)); /* 015b:3bba dec word ptr [0x76a] */
    TR(0x0516e); goto L05149; /* 015b:3bbe jmp 0x5149 */
L05170:
    TR(0x05170); CYC(36); SI--; /* 015b:3bc0 dec si */
    TR(0x05171); { uint16_t a_ = SP, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   SP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3bc1 add sp, 2 */
    TR(0x05174); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3bc4 ret  */

/* ---- f_015b_3bc5 */
L05175:
    TR(0x05175); CYC(32); LODSB(DS_); /* 015b:3bc5 lodsb al, byte ptr [si] */
    TR(0x05176); /* 015b:3bc6 cmp al, 0x20 */
    TR(0x05178); if (AL == 0x20) goto L05175; /* 015b:3bc8 je 0x5175 */
L0517a:
    TR(0x0517a); CYC(20); /* 015b:3bca cmp al, 9 */
    TR(0x0517c); if (AL == 0x9) goto L05175; /* 015b:3bcc je 0x5175 */
L0517e:
    TR(0x0517e); CYC(20); /* 015b:3bce cmp al, 0xa */
    TR(0x05180); if (AL == 0xa) goto L05175; /* 015b:3bd0 je 0x5175 */
L05182:
    TR(0x05182); CYC(20); { uint8_t a_ = AL, b_ = 0x61; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:3bd2 cmp al, 0x61 */
    TR(0x05184); if (CF) goto L0518c; /* 015b:3bd4 jb 0x518c */
    TR(0x05186); CYC(20); { uint8_t a_ = AL, b_ = 0x7a; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:3bd6 cmp al, 0x7a */
    TR(0x05188); if (!CF && !ZF) goto L0518c; /* 015b:3bd8 ja 0x518c */
    TR(0x0518a); CYC(8); { uint8_t a_ = AL, b_ = 0x5f; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:3bda and al, 0x5f */
L0518c:
    TR(0x0518c); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3bdc ret  */

/* ---- f_015b_3d58 */
L05308:
    TR(0x05308); CYC(23); PUSH(0x3d5b); goto L04abd; /* 015b:3d58 call 0x4abd */
L0530b:
    TR(0x0530b); CYC(42); BX = 0; /* 015b:3d5b xor bx, bx */
    TR(0x0530d); AL = RB(DS_, 0x671); /* 015b:3d5d mov al, byte ptr [0x671] */
    TR(0x05310); /* 015b:3d60 test al, 0x10 */
    TR(0x05312); if ((uint8_t)(AL & 0x10) == 0) goto L05315; /* 015b:3d62 je 0x5315 */
    TR(0x05314); CYC(4); BX++; /* 015b:3d64 inc bx */
L05315:
    TR(0x05315); CYC(36); /* 015b:3d65 cmp byte ptr [0x726], 0x2d */
    TR(0x0531a); if (RB(DS_, 0x726) == 0x2d) goto L05325; /* 015b:3d6a je 0x5325 */
L0531c:
    TR(0x0531c); CYC(20); /* 015b:3d6c test al, 8 */
    TR(0x0531e); if ((uint8_t)(AL & 0x8) == 0) goto L0532b; /* 015b:3d6e je 0x532b */
    TR(0x05320); CYC(20); WB(DS_, 0x726, 0x2b); /* 015b:3d70 mov byte ptr [0x726], 0x2b */
L05325:
    TR(0x05325); CYC(20); /* 015b:3d75 test al, 4 */
    TR(0x05327); if ((uint8_t)(AL & 0x4) != 0) goto L0532b; /* 015b:3d77 jne 0x532b */
    TR(0x05329); CYC(8); BH++; /* 015b:3d79 inc bh */
L0532b:
    TR(0x0532b); CYC(20); /* 015b:3d7b test al, 1 */
    TR(0x0532d); if ((uint8_t)(AL & 0x1) != 0) goto L0535e; /* 015b:3d7d jne 0x535e */
L0532f:
    TR(0x0532f); CYC(60); BL += BH; /* 015b:3d7f add bl, bh */
    TR(0x05331); AL = DL; /* 015b:3d81 mov al, dl */
    TR(0x05333); AL += CL; /* 015b:3d83 add al, cl */
    TR(0x05335); AH = RB(DS_, 0x66e); /* 015b:3d85 mov ah, byte ptr [0x66e] */
    TR(0x05339); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:3d89 dec ah */
    TR(0x0533b); if (SF != OF) goto L0533f; /* 015b:3d8b jl 0x533f */
    TR(0x0533d); CYC(8); AL += AH; /* 015b:3d8d add al, ah */
L0533f:
    TR(0x0533f); CYC(32); DI = 0x727; /* 015b:3d8f mov di, 0x727 */
    TR(0x05342); AL |= AL; /* 015b:3d92 or al, al */
    TR(0x05344); if ((int8_t)AL < 0) goto L05349; /* 015b:3d94 jl 0x5349 */
L05346:
    TR(0x05346); CYC(23); PUSH(0x3d99); goto L04c2e; /* 015b:3d96 call 0x4c2e */
L05349:
    TR(0x05349); CYC(36); /* 015b:3d99 cmp byte ptr [si], 0x30 */
    TR(0x0534c); if (RB(DS_, SI) != 0x30) goto L05350; /* 015b:3d9c jne 0x5350 */
    TR(0x0534e); CYC(8); DL = 0xff; /* 015b:3d9e mov dl, 0xff */
L05350:
    TR(0x05350); CYC(44); AX = CX; /* 015b:3da0 mov ax, cx */
    TR(0x05352); { uint8_t a_ = AL, b_ = DL; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:3da2 add al, dl */
    TR(0x05354); DH = AL; /* 015b:3da4 mov dh, al */
    TR(0x05356); AH = 0x0; /* 015b:3da6 mov ah, 0 */
    TR(0x05358); if (!ZF && SF == OF) goto L0539c; /* 015b:3da8 jg 0x539c */
    TR(0x0535a); CYC(23); AL = 0x0; /* 015b:3daa mov al, 0 */
    TR(0x0535c); goto L053ac; /* 015b:3dac jmp 0x53ac */
L0535e:
    TR(0x0535e); CYC(50); AL = RB(DS_, 0x66f); /* 015b:3dae mov al, byte ptr [0x66f] */
    TR(0x05361); AL -= BL; /* 015b:3db1 sub al, bl */
    TR(0x05363); BL += BH; /* 015b:3db3 add bl, bh */
    TR(0x05365); AL--; /* 015b:3db5 dec al */
    TR(0x05367); if ((int8_t)AL >= 0) goto L0536b; /* 015b:3db7 jns 0x536b */
    TR(0x05369); CYC(8); AL = 0; /* 015b:3db9 xor al, al */
L0536b:
    TR(0x0536b); CYC(42); BH = AL; /* 015b:3dbb mov bh, al */
    TR(0x0536d); AL = RB(DS_, 0x66e); /* 015b:3dbd mov al, byte ptr [0x66e] */
    TR(0x05370); AL--; /* 015b:3dc0 dec al */
    TR(0x05372); if ((int8_t)AL >= 0) goto L05376; /* 015b:3dc2 jns 0x5376 */
    TR(0x05374); CYC(8); AL = 0; /* 015b:3dc4 xor al, al */
L05376:
    TR(0x05376); CYC(20); { uint8_t a_ = AL, b_ = BH; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:3dc6 add al, bh */
    TR(0x05378); if (!ZF && SF == OF) goto L0537d; /* 015b:3dc8 jg 0x537d */
    TR(0x0537a); CYC(12); AX++; /* 015b:3dca inc ax */
    TR(0x0537b); BH++; /* 015b:3dcb inc bh */
L0537d:
    TR(0x0537d); CYC(23); PUSH(0x3dd0); goto L04c2e; /* 015b:3dcd call 0x4c2e */
L05380:
    TR(0x05380); CYC(36); /* 015b:3dd0 cmp byte ptr [si], 0x30 */
    TR(0x05383); if (RB(DS_, SI) != 0x30) goto L0538d; /* 015b:3dd3 jne 0x538d */
    TR(0x05385); CYC(28); AL = 0; /* 015b:3dd5 xor al, al */
    TR(0x05387); BH |= BH; /* 015b:3dd7 or bh, bh */
    TR(0x05389); if ((uint8_t)BH == 0) goto L05393; /* 015b:3dd9 je 0x5393 */
    TR(0x0538b); CYC(8); BH = 0x1; /* 015b:3ddb mov bh, 1 */
L0538d:
    TR(0x0538d); CYC(24); AX = CX; /* 015b:3ddd mov ax, cx */
    TR(0x0538f); AL += DL; /* 015b:3ddf add al, dl */
    TR(0x05391); AL -= BH; /* 015b:3de1 sub al, bh */
L05393:
    TR(0x05393); CYC(45); WB(DS_, 0x89a, AL); /* 015b:3de3 mov byte ptr [0x89a], al */
    TR(0x05396); AL = BH; /* 015b:3de6 mov al, bh */
    TR(0x05398); DH = BH; /* 015b:3de8 mov dh, bh */
    TR(0x0539a); goto L053ac; /* 015b:3dea jmp 0x53ac */
L0539c:
    TR(0x0539c); CYC(36); /* 015b:3dec test byte ptr [0x671], 0x40 */
    TR(0x053a1); if ((uint8_t)(RB(DS_, 0x671) & 0x40) == 0) goto L053ac; /* 015b:3df1 je 0x53ac */
    TR(0x053a3); CYC(118); AX--; /* 015b:3df3 dec ax */
    TR(0x053a4); BH = 0x3; /* 015b:3df4 mov bh, 3 */
    TR(0x053a6); { uint8_t d_ = BH; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x053a6, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 015b:3df6 div bh */
    TR(0x053a8); AL += DH; /* 015b:3df8 add al, dh */
    TR(0x053aa); AH++; /* 015b:3dfa inc ah */
L053ac:
    TR(0x053ac); CYC(36); /* 015b:3dfc test byte ptr [0x671], 2 */
    TR(0x053b1); if ((uint8_t)(RB(DS_, 0x671) & 0x2) == 0) goto L053b7; /* 015b:3e01 je 0x53b7 */
    TR(0x053b3); CYC(18); WB(DS_, DI, 0x25); /* 015b:3e03 mov byte ptr [di], 0x25 */
    TR(0x053b6); DI++; /* 015b:3e06 inc di */
L053b7:
    TR(0x053b7); CYC(36); AL += BL; /* 015b:3e07 add al, bl */
    TR(0x053b9); { uint8_t a_ = AL, b_ = RB(DS_, 0x66f); unsigned r_ = (unsigned)a_ - b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:3e09 sub al, byte ptr [0x66f] */
    TR(0x053bd); if (CF || ZF) goto L053d0; /* 015b:3e0d jbe 0x53d0 */
    TR(0x053bf); CYC(20); /* 015b:3e0f cmp al, 4 */
    TR(0x053c1); if (AL <= 0x4) goto L053cb; /* 015b:3e11 jbe 0x53cb */
    TR(0x053c3); CYC(39); WB(DS_, 0x671, (uint8_t)(RB(DS_, 0x671) | 0x3)); /* 015b:3e13 or byte ptr [0x671], 3 */
    TR(0x053c8); goto L0530b; /* 015b:3e18 jmp 0x530b */
L053cb:
    TR(0x053cb); CYC(27); AL = 0x25; /* 015b:3e1b mov al, 0x25 */
    TR(0x053cd); STOSB(); /* 015b:3e1d stosb byte ptr es:[di], al */
    TR(0x053ce); AL = 0; ZF = 1; /* 015b:3e1e xor al, al */
L053d0:
    TR(0x053d0); CYC(20); DL = AH; /* 015b:3e20 mov dl, ah */
    TR(0x053d2); if (ZF) goto L053dc; /* 015b:3e22 je 0x53dc */
L053d4:
    TR(0x053d4); CYC(20); DH |= DH; /* 015b:3e24 or dh, dh */
    TR(0x053d6); if ((int8_t)DH > 0) goto L053dc; /* 015b:3e26 jg 0x53dc */
    TR(0x053d8); CYC(16); AL++; /* 015b:3e28 inc al */
    TR(0x053da); CH++; /* 015b:3e2a inc ch */
L053dc:
    TR(0x053dc); CYC(68); AL = (uint8_t)(0u - AL); /* 015b:3e2c neg al */
    TR(0x053de); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3e2e cwde  */
    TR(0x053df); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:3e2f xchg cx, ax */
    TR(0x053e0); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3e30 xchg bx, ax */
    TR(0x053e1); AL = 0x20; /* 015b:3e31 mov al, 0x20 */
    TR(0x053e3); AH = RB(DS_, 0x671); /* 015b:3e33 mov ah, byte ptr [0x671] */
    TR(0x053e7); /* 015b:3e37 test ah, 0x20 */
    TR(0x053ea); if ((uint8_t)(AH & 0x20) == 0) goto L053ee; /* 015b:3e3a je 0x53ee */
    TR(0x053ec); CYC(8); AL = 0x2a; /* 015b:3e3c mov al, 0x2a */
L053ee:
    TR(0x053ee); CYC(9); while (CX) { STOSB(); CX--; } /* 015b:3e3e rep stosb byte ptr es:[di], al */
L053f0:
    TR(0x053f0); CYC(24); /* 015b:3e40 test ah, 4 */
    TR(0x053f3); if ((uint8_t)(AH & 0x4) != 0) goto L053fd; /* 015b:3e43 jne 0x53fd */
L053f5:
    TR(0x053f5); CYC(34); AL = RB(DS_, 0x726); /* 015b:3e45 mov al, byte ptr [0x726] */
    TR(0x053f8); /* 015b:3e48 cmp al, 0x20 */
    TR(0x053fa); if (AL == 0x20) goto L053fd; /* 015b:3e4a je 0x53fd */
    TR(0x053fc); CYC(11); STOSB(); /* 015b:3e4c stosb byte ptr es:[di], al */
L053fd:
    TR(0x053fd); CYC(24); /* 015b:3e4d test ah, 0x10 */
    TR(0x05400); if ((uint8_t)(AH & 0x10) == 0) goto L05405; /* 015b:3e50 je 0x5405 */
    TR(0x05402); CYC(19); AL = 0x24; /* 015b:3e52 mov al, 0x24 */
    TR(0x05404); STOSB(); /* 015b:3e54 stosb byte ptr es:[di], al */
L05405:
    TR(0x05405); CYC(28); CL = DH; /* 015b:3e55 mov cl, dh */
    TR(0x05407); { uint8_t a_ = DH, b_ = 1; unsigned r_ = 0u - a_;   DH = (uint8_t)r_;   SF = ((r_ >> 7) & 1);   OF = (a_ == 0x80); } /* 015b:3e57 neg dh */
    TR(0x05409); if (SF != OF) goto L0541d; /* 015b:3e59 jl 0x541d */
    TR(0x0540b); CYC(20); BH--; /* 015b:3e5b dec bh */
    TR(0x0540d); if ((uint8_t)BH != 0) goto L05427; /* 015b:3e5d jne 0x5427 */
    TR(0x0540f); CYC(34); AL = 0x30; /* 015b:3e5f mov al, 0x30 */
    TR(0x05411); STOSB(); /* 015b:3e61 stosb byte ptr es:[di], al */
    TR(0x05412); goto L05427; /* 015b:3e62 jmp 0x5427 */
L05414:
    TR(0x05414); CYC(20); DL--; /* 015b:3e64 dec dl */
    TR(0x05416); if ((uint8_t)DL != 0) goto L0541d; /* 015b:3e66 jne 0x541d */
    TR(0x05418); CYC(27); AL = 0x2c; /* 015b:3e68 mov al, 0x2c */
    TR(0x0541a); STOSB(); /* 015b:3e6a stosb byte ptr es:[di], al */
    TR(0x0541b); DL = 0x3; /* 015b:3e6b mov dl, 3 */
L0541d:
    TR(0x0541d); CYC(28); AL = 0x30; /* 015b:3e6d mov al, 0x30 */
    TR(0x0541f); BL--; /* 015b:3e6f dec bl */
    TR(0x05421); if ((int8_t)BL < 0) goto L05424; /* 015b:3e71 js 0x5424 */
L05423:
    TR(0x05423); CYC(12); LODSB(DS_); /* 015b:3e73 lodsb al, byte ptr [si] */
L05424:
    TR(0x05424); CYC(28); STOSB(); /* 015b:3e74 stosb byte ptr es:[di], al */
    TR(0x05425); if (--CX) goto L05414; /* 015b:3e75 loop 0x5414 */
L05427:
    TR(0x05427); CYC(32); CL = RB(DS_, 0x66e); /* 015b:3e77 mov cl, byte ptr [0x66e] */
    TR(0x0542b); { uint16_t a_ = CX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1); } /* 015b:3e7b dec cx */
    TR(0x0542c); if (SF) goto L0544d; /* 015b:3e7c js 0x544d */
    TR(0x0542e); CYC(31); AL = 0x2e; /* 015b:3e7e mov al, 0x2e */
    TR(0x05430); STOSB(); /* 015b:3e80 stosb byte ptr es:[di], al */
    TR(0x05431); if (ZF) goto L0544d; /* 015b:3e81 je 0x544d */
    TR(0x05433); CYC(20); DH |= DH; /* 015b:3e83 or dh, dh */
    TR(0x05435); if ((int8_t)DH <= 0) goto L0543e; /* 015b:3e85 jle 0x543e */
    TR(0x05437); CYC(8); AL = 0x30; /* 015b:3e87 mov al, 0x30 */
L05439:
    TR(0x05439); CYC(36); STOSB(); /* 015b:3e89 stosb byte ptr es:[di], al */
    TR(0x0543a); DH--; /* 015b:3e8a dec dh */
    TR(0x0543c); if (--CX && !ZF) goto L05439; /* 015b:3e8c loopne 0x5439 */
L0543e:
    TR(0x0543e); CYC(14); if (CX == 0) goto L0544d; /* 015b:3e8e jcxz 0x544d */
    TR(0x05440); CYC(20); BL |= BL; /* 015b:3e90 or bl, bl */
    TR(0x05442); if ((int8_t)BL <= 0) goto L05449; /* 015b:3e92 jle 0x5449 */
L05444:
    TR(0x05444); CYC(43); MOVSB(DS_); /* 015b:3e94 movsb byte ptr es:[di], byte ptr [si] */
    TR(0x05445); BL--; /* 015b:3e95 dec bl */
    TR(0x05447); if (--CX && !ZF) goto L05444; /* 015b:3e97 loopne 0x5444 */
L05449:
    TR(0x05449); CYC(17); AL = 0x30; /* 015b:3e99 mov al, 0x30 */
    TR(0x0544b); while (CX) { STOSB(); CX--; } /* 015b:3e9b rep stosb byte ptr es:[di], al */
L0544d:
    TR(0x0544d); CYC(24); /* 015b:3e9d test ah, 1 */
    TR(0x05450); if ((uint8_t)(AH & 0x1) == 0) goto L05475; /* 015b:3ea0 je 0x5475 */
    TR(0x05452); CYC(63); PUSH(AX); /* 015b:3ea2 push ax */
    TR(0x05453); AX = 0x2b45; /* 015b:3ea3 mov ax, 0x2b45 */
    TR(0x05456); /* 015b:3ea6 cmp byte ptr [0x75e], 8 */
    TR(0x0545b); if (RB(DS_, 0x75e) != 0x8) goto L0545e; /* 015b:3eab jne 0x545e */
    TR(0x0545d); CYC(4); AX--; /* 015b:3ead dec ax */
L0545e:
    TR(0x0545e); CYC(36); BL = RB(DS_, 0x89a); /* 015b:3eae mov bl, byte ptr [0x89a] */
    TR(0x05462); BL |= BL; /* 015b:3eb2 or bl, bl */
    TR(0x05464); if ((int8_t)BL >= 0) goto L0546a; /* 015b:3eb4 jns 0x546a */
    TR(0x05466); CYC(16); BL = (uint8_t)(0u - BL); /* 015b:3eb6 neg bl */
    TR(0x05468); AH = 0x2d; /* 015b:3eb8 mov ah, 0x2d */
L0546a:
    TR(0x0546a); CYC(74); STOSW(); /* 015b:3eba stosw word ptr es:[di], ax */
    TR(0x0546b); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3ebb xchg bx, ax */
    TR(0x0546c); AH = (uint8_t)(AL / 10); AL = (uint8_t)(AL % 10); ZF = (AL == 0); SF = AL >> 7; /* 015b:3ebc aam 0xa */
    TR(0x0546e); AX |= 0x3030; /* 015b:3ebe or ax, 0x3030 */
    TR(0x05471); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:3ec1 xchg ah, al */
    TR(0x05473); STOSW(); /* 015b:3ec3 stosw word ptr es:[di], ax */
    TR(0x05474); AX = POP(); /* 015b:3ec4 pop ax */
L05475:
    TR(0x05475); CYC(24); /* 015b:3ec5 test ah, 4 */
    TR(0x05478); if ((uint8_t)(AH & 0x4) == 0) goto L0547e; /* 015b:3ec8 je 0x547e */
    TR(0x0547a); CYC(25); AL = RB(DS_, 0x726); /* 015b:3eca mov al, byte ptr [0x726] */
    TR(0x0547d); STOSB(); /* 015b:3ecd stosb byte ptr es:[di], al */
L0547e:
    TR(0x0547e); CYC(58); WB(DS_, DI, 0x0); /* 015b:3ece mov byte ptr [di], 0 */
    TR(0x05481); SI = 0x727; /* 015b:3ed1 mov si, 0x727 */
    TR(0x05484); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:3ed4 xchg di, ax */
    TR(0x05485); { uint16_t a_ = AX, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3ed5 sub ax, si */
    TR(0x05487); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3ed7 ret  */

/* ---- f_015b_3f3f */
L054ef:
    TR(0x054ef); CYC(23); PUSH(0x3f42); goto L04abd; /* 015b:3f3f call 0x4abd */
L054f2:
    TR(0x054f2); CYC(48); BX = 0xf907; /* 015b:3f42 mov bx, 0xf907 */
    TR(0x054f5); /* 015b:3f45 cmp byte ptr [0x75e], 4 */
    TR(0x054fa); if (RB(DS_, 0x75e) <= 0x4) goto L054ff; /* 015b:3f4a jbe 0x54ff */
    TR(0x054fc); CYC(12); BX = 0xf010; /* 015b:3f4c mov bx, 0xf010 */
L054ff:
    TR(0x054ff); CYC(31); AL = BL; /* 015b:3f4f mov al, bl */
    TR(0x05501); PUSH(0x3f54); goto L04c2e; /* 015b:3f51 call 0x4c2e */
L05504:
    TR(0x05504); CYC(20); /* 015b:3f54 cmp dl, bh */
    TR(0x05506); if ((int8_t)DL < (int8_t)BH) goto L0553b; /* 015b:3f56 jl 0x553b */
    TR(0x05508); CYC(36); AL = DL; /* 015b:3f58 mov al, dl */
    TR(0x0550a); AL += CL; /* 015b:3f5a add al, cl */
    TR(0x0550c); /* 015b:3f5c cmp al, bl */
    TR(0x0550e); if ((int8_t)AL > (int8_t)BL) goto L0553b; /* 015b:3f5e jg 0x553b */
    TR(0x05510); CYC(32); AX = (uint16_t)(int16_t)(int8_t)AL; /* 015b:3f60 cwde  */
    TR(0x05511); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:3f61 xchg cx, ax */
    TR(0x05512); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:3f62 xchg bx, ax */
    TR(0x05513); CX |= CX; /* 015b:3f63 or cx, cx */
    TR(0x05515); if ((int16_t)CX <= 0) goto L05537; /* 015b:3f65 jle 0x5537 */
L05517:
    TR(0x05517); CYC(39); MOVSB(DS_); /* 015b:3f67 movsb byte ptr es:[di], byte ptr [si] */
    TR(0x05518); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:3f68 dec bx */
    TR(0x05519); if (--CX && !ZF) goto L05517; /* 015b:3f69 loopne 0x5517 */
    TR(0x0551b); CYC(29); AL = 0x30; /* 015b:3f6b mov al, 0x30 */
    TR(0x0551d); while (CX) { STOSB(); CX--; } /* 015b:3f6d rep stosb byte ptr es:[di], al */
    TR(0x0551f); if (ZF) goto L0552c; /* 015b:3f6f je 0x552c */
L05521:
    TR(0x05521); CYC(53); AL = 0x2e; /* 015b:3f71 mov al, 0x2e */
    TR(0x05523); STOSB(); /* 015b:3f73 stosb byte ptr es:[di], al */
    TR(0x05524); AL = 0x30; /* 015b:3f74 mov al, 0x30 */
    TR(0x05526); while (CX) { STOSB(); CX--; } /* 015b:3f76 rep stosb byte ptr es:[di], al */
    TR(0x05528); CX = BX; /* 015b:3f78 mov cx, bx */
    TR(0x0552a); REP_MOVSB(DS_); /* 015b:3f7a rep movsb byte ptr es:[di], byte ptr [si] */
L0552c:
    TR(0x0552c); CYC(62); SI = 0x726; /* 015b:3f7c mov si, 0x726 */
    TR(0x0552f); AX = DI; /* 015b:3f7f mov ax, di */
    TR(0x05531); { uint16_t a_ = AX, b_ = SI; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3f81 sub ax, si */
    TR(0x05533); WB(DS_, DI, 0x0); /* 015b:3f83 mov byte ptr [di], 0 */
    TR(0x05536); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:3f86 ret  */
L05537:
    TR(0x05537); CYC(23); CX = (uint16_t)(0u - CX); /* 015b:3f87 neg cx */
    TR(0x05539); goto L05521; /* 015b:3f89 jmp 0x5521 */
L0553b:
    TR(0x0553b); CYC(34); MOVSB(DS_); /* 015b:3f8b movsb byte ptr es:[di], byte ptr [si] */
    TR(0x0553c); CX--; /* 015b:3f8c dec cx */
    TR(0x0553d); if ((uint16_t)CX == 0) goto L05546; /* 015b:3f8d je 0x5546 */
    TR(0x0553f); CYC(36); AL = 0x2e; /* 015b:3f8f mov al, 0x2e */
    TR(0x05541); STOSB(); /* 015b:3f91 stosb byte ptr es:[di], al */
    TR(0x05542); DL += CL; /* 015b:3f92 add dl, cl */
    TR(0x05544); REP_MOVSB(DS_); /* 015b:3f94 rep movsb byte ptr es:[di], byte ptr [si] */
L05546:
    TR(0x05546); CYC(32); AX = 0x2b45; /* 015b:3f96 mov ax, 0x2b45 */
    TR(0x05549); DL |= DL; /* 015b:3f99 or dl, dl */
    TR(0x0554b); if ((int8_t)DL >= 0) goto L05551; /* 015b:3f9b jns 0x5551 */
    TR(0x0554d); CYC(16); DL = (uint8_t)(0u - DL); /* 015b:3f9d neg dl */
    TR(0x0554f); AH = 0x2d; /* 015b:3f9f mov ah, 0x2d */
L05551:
    TR(0x05551); CYC(36); /* 015b:3fa1 cmp byte ptr [0x75e], 8 */
    TR(0x05556); if (RB(DS_, 0x75e) != 0x8) goto L05559; /* 015b:3fa6 jne 0x5559 */
    TR(0x05558); CYC(4); AX--; /* 015b:3fa8 dec ax */
L05559:
    TR(0x05559); CYC(77); STOSW(); /* 015b:3fa9 stosw word ptr es:[di], ax */
    TR(0x0555a); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:3faa xchg dx, ax */
    TR(0x0555b); AH = (uint8_t)(AL / 10); AL = (uint8_t)(AL % 10); ZF = (AL == 0); SF = AL >> 7; /* 015b:3fab aam 0xa */
    TR(0x0555d); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 015b:3fad xchg ah, al */
    TR(0x0555f); AX |= 0x3030; /* 015b:3faf or ax, 0x3030 */
    TR(0x05562); STOSW(); /* 015b:3fb2 stosw word ptr es:[di], ax */
    TR(0x05563); goto L0552c; /* 015b:3fb3 jmp 0x552c */

/* ---- f_015b_3fcd */
L0557d:
    TR(0x0557d); CYC(60); WB(DS_, 0x5aa, 0x2); /* 015b:3fcd mov byte ptr [0x5aa], 2 */
    TR(0x05582); WB(DS_, 0x5d8, 0xfa); /* 015b:3fd2 mov byte ptr [0x5d8], 0xfa */
    TR(0x05587); WB(DS_, 0x5d9, 0x50); /* 015b:3fd7 mov byte ptr [0x5d9], 0x50 */

/* ---- f_015b_3fdc */
L0558c:
    TR(0x0558c); CYC(71); PUSH(DS_); /* 015b:3fdc push ds */
    TR(0x0558d); AX = 0; /* 015b:3fdd xor ax, ax */
    TR(0x0558f); DS_ = AX; /* 015b:3fdf mov ds, ax */
    TR(0x05591); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x3fc)), b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:3fe1 cmp word ptr [di + 0x3fc], ax */
    TR(0x05595); if (!ZF) goto L0559e; /* 015b:3fe5 jne 0x559e */
L05597:
    TR(0x05597); CYC(35); WW(CS_, (uint16_t)(DI + 0x3172), AX); /* 015b:3fe7 mov word ptr cs:[di + 0x3172], ax */
    TR(0x0559c); goto L055af; /* 015b:3fec jmp 0x55af */
L0559e:
    TR(0x0559e); CYC(152); DX = DI; /* 015b:3fee mov dx, di */
    TR(0x055a0); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f; DX = (uint16_t)((int16_t)a_ >> n_); } /* 015b:3ff0 sar dx, 1 */
    TR(0x055a2); { uint16_t a_ = DX, b_ = 0xfffa; unsigned r_ = (unsigned)a_ + b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:3ff2 add dx, -6 */
    TR(0x055a5); PUSH(BP); /* 015b:3ff5 push bp */
    TR(0x055a6); PUSH(SI); /* 015b:3ff6 push si */
    TR(0x055a7); PUSH(DI); /* 015b:3ff7 push di */
    TR(0x055a8); AH = 0x1; /* 015b:3ff8 mov ah, 1 */
    TR(0x055aa); jkey = bb_int(0x17, 0x3ffc); goto dispatch; /* 015b:3ffa int 0x17 */
L055ac:
    TR(0x055ac); CYC(36); DI = POP(); /* 015b:3ffc pop di */
    TR(0x055ad); SI = POP(); /* 015b:3ffd pop si */
    TR(0x055ae); BP = POP(); /* 015b:3ffe pop bp */
L055af:
    TR(0x055af); CYC(32); DS_ = POP(); /* 015b:3fff pop ds */
    TR(0x055b0); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:4000 ret  */

/* ---- f_015b_4001 */
L055b1:
    TR(0x055b1); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:4001 ret  */

/* ---- f_015b_4082 */
L05632:
    TR(0x05632); CYC(28); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:4082 xor ax, ax */
    TR(0x05634); WW(CS_, (uint16_t)(DI + 0x3172), AX); /* 015b:4084 mov word ptr cs:[di + 0x3172], ax */

/* ---- f_015b_4089 */
L05639:
    TR(0x05639); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:4089 ret  */

/* ---- f_015b_41ba */
L0576a:
    TR(0x0576a); CYC(12); SI = 0x4; /* 015b:41ba mov si, 4 */
L0576d:
    TR(0x0576d); CYC(20); DI |= DI; /* 015b:41bd or di, di */
    TR(0x0576f); if ((uint16_t)DI != 0) goto L05783; /* 015b:41bf jne 0x5783 */
    TR(0x05771); CYC(24); { uint8_t a_ = AH, b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:41c1 sub ah, 0x10 */
    TR(0x05774); if (CF || ZF) goto L057f2; /* 015b:41c4 jbe 0x57f2 */
    TR(0x05776); CYC(16); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:41c6 dec si */
    TR(0x05777); if (ZF) goto L057f2; /* 015b:41c7 je 0x57f2 */
    TR(0x05779); CYC(47); DI = BX; /* 015b:41c9 mov di, bx */
    TR(0x0577b); BX = CX; /* 015b:41cb mov bx, cx */
    TR(0x0577d); CX = DX; /* 015b:41cd mov cx, dx */
    TR(0x0577f); DX = 0; /* 015b:41cf xor dx, dx */
    TR(0x05781); goto L0576d; /* 015b:41d1 jmp 0x576d */
L05783:
    TR(0x05783); CYC(28); { uint16_t a_ = DI, b_ = 0xff00; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0; } /* 015b:41d3 test di, 0xff00 */
    TR(0x05787); if (!ZF) goto L057a2; /* 015b:41d7 jne 0x57a2 */
    TR(0x05789); CYC(24); { uint8_t a_ = AH, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:41d9 sub ah, 8 */
    TR(0x0578c); if (CF || ZF) goto L057f2; /* 015b:41dc jbe 0x57f2 */
    TR(0x0578e); CYC(80); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:41de xchg di, ax */
    TR(0x0578f); AH = AL; /* 015b:41df mov ah, al */
    TR(0x05791); AL = BH; /* 015b:41e1 mov al, bh */
    TR(0x05793); BH = BL; /* 015b:41e3 mov bh, bl */
    TR(0x05795); BL = CH; /* 015b:41e5 mov bl, ch */
    TR(0x05797); CH = CL; /* 015b:41e7 mov ch, cl */
    TR(0x05799); CL = DH; /* 015b:41e9 mov cl, dh */
    TR(0x0579b); DH = DL; /* 015b:41eb mov dh, dl */
    TR(0x0579d); DL = 0x0; /* 015b:41ed mov dl, 0 */
    TR(0x0579f); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   SF = ((r_ >> 7) & 1);   CF = 0; } /* 015b:41ef or ah, ah */
    TR(0x057a1); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:41f1 xchg di, ax */
L057a2:
    TR(0x057a2); CYC(12); if (SF) goto L057b2; /* 015b:41f2 js 0x57b2 */
L057a4:
    TR(0x057a4); CYC(20); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:41f4 dec ah */
    TR(0x057a6); if (ZF) goto L057f2; /* 015b:41f6 je 0x57f2 */
    TR(0x057a8); CYC(44); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:41f8 shl dx, 1 */
    TR(0x057aa); { uint16_t a_ = CX; unsigned c_ = CF; CF = (a_ >> 15) & 1; CX = (uint16_t)((a_ << 1) | c_); } /* 015b:41fa rcl cx, 1 */
    TR(0x057ac); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:41fc rcl bx, 1 */
    TR(0x057ae); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_);   OF = ((a_ >> 14) & 1) ^ CF; } /* 015b:41fe rcl di, 1 */
    TR(0x057b0); if (!OF) goto L057a4; /* 015b:4200 jno 0x57a4 */
L057b2:
    TR(0x057b2); CYC(24); { uint8_t a_ = DL, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 015b:4202 cmp dl, 0x80 */
    TR(0x057b5); if (!CF && !ZF) goto L057be; /* 015b:4205 ja 0x57be */
    TR(0x057b7); CYC(12); if (CF) goto L057d0; /* 015b:4207 jb 0x57d0 */
    TR(0x057b9); CYC(24); /* 015b:4209 test dh, 1 */
    TR(0x057bc); if ((uint8_t)(DH & 0x1) == 0) goto L057d0; /* 015b:420c je 0x57d0 */
L057be:
    TR(0x057be); CYC(60); { uint8_t a_ = DH, b_ = 0x1; unsigned r_ = (unsigned)a_ + b_;   DH = (uint8_t)r_;   CF = (r_ > 0xff); } /* 015b:420e add dh, 1 */
    TR(0x057c1); { uint16_t a_ = CX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4211 adc cx, 0 */
    TR(0x057c4); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4214 adc bx, 0 */
    TR(0x057c7); { uint16_t a_ = DI, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4217 adc di, 0 */
    TR(0x057ca); if (!CF) goto L057d0; /* 015b:421a jae 0x57d0 */
    TR(0x057cc); CYC(20); AH++; /* 015b:421c inc ah */
    TR(0x057ce); if ((uint8_t)AH == 0) goto L057ef; /* 015b:421e je 0x57ef */
L057d0:
    TR(0x057d0); CYC(167); AL &= 0x80; /* 015b:4220 and al, 0x80 */
    TR(0x057d2); { uint16_t t_ = DI; DI = BX; BX = t_; } /* 015b:4222 xchg di, bx */
    TR(0x057d4); BH &= 0x7f; /* 015b:4224 and bh, 0x7f */
    TR(0x057d7); { uint8_t a_ = AL, b_ = BH; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:4227 or al, bh */
    TR(0x057d9); WW(DS_, 0xac, AX); /* 015b:4229 mov word ptr [0xac], ax */
    TR(0x057dc); WB(DS_, 0xab, BL); /* 015b:422c mov byte ptr [0xab], bl */
    TR(0x057e0); BX = DI; /* 015b:4230 mov bx, di */
    TR(0x057e2); DI = 0xa6; /* 015b:4232 mov di, 0xa6 */
    TR(0x057e5); AL = DH; /* 015b:4235 mov al, dh */
    TR(0x057e7); STOSB(); /* 015b:4237 stosb byte ptr es:[di], al */
    TR(0x057e8); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:4238 xchg cx, ax */
    TR(0x057e9); STOSW(); /* 015b:4239 stosw word ptr es:[di], ax */
    TR(0x057ea); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:423a xchg bx, ax */
    TR(0x057eb); STOSW(); /* 015b:423b stosw word ptr es:[di], ax */
    TR(0x057ec); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:423c ret  */
L057ed:
    TR(0x057ed); CYC(12); if (!SF) goto L057f2; /* 015b:423d jns 0x57f2 */
L057ef:
    TR(0x057ef); CYC(15); goto L02638; /* 015b:423f jmp 0x2638 */
L057f2:
    TR(0x057f2); CYC(40); WB(DS_, 0xad, 0x0); /* 015b:4242 mov byte ptr [0xad], 0 */
    TR(0x057f7); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:4247 ret  */

/* ---- f_015b_4256 */
L05806:
    TR(0x05806); CYC(38); AX = RW(DS_, (uint16_t)(SI + 0x6)); /* 015b:4256 mov ax, word ptr [si + 6] */
    TR(0x05809); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:4259 or ah, ah */
    TR(0x0580b); if (ZF) goto L057f2; /* 015b:425b je 0x57f2 */
    TR(0x0580d); CYC(38); CX = RW(DS_, (uint16_t)(DI + 0x6)); /* 015b:425d mov cx, word ptr [di + 6] */
    TR(0x05810); { uint8_t a_ = CH, b_ = CH; unsigned r_ = (unsigned)(a_ | b_);   CH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:4260 or ch, ch */
    TR(0x05812); if (ZF) goto L057f2; /* 015b:4262 je 0x57f2 */
    TR(0x05814); CYC(40); AL ^= CL; /* 015b:4264 xor al, cl */
    TR(0x05816); AH -= 0x81; /* 015b:4266 sub ah, 0x81 */
    TR(0x05819); CH -= 0x80; /* 015b:4269 sub ch, 0x80 */
    TR(0x0581c); { uint8_t a_ = AH, b_ = CH; unsigned r_ = (unsigned)a_ + b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 015b:426c add ah, ch */
L0581e:
    TR(0x0581e); CYC(12); if (OF) goto L057ed; /* 015b:426e jo 0x57ed */
    TR(0x05820); CYC(50); AH += 0x80; /* 015b:4270 add ah, 0x80 */
    TR(0x05823); PUSH(AX); /* 015b:4273 push ax */
    TR(0x05824); PUSH(0x4277); goto L05949; /* 015b:4274 call 0x5949 */
L05827:
    TR(0x05827); CYC(12); if (ZF) goto L0582c; /* 015b:4277 je 0x582c */
    TR(0x05829); CYC(12); DL |= 0x1; /* 015b:4279 or dl, 1 */
L0582c:
    TR(0x0582c); CYC(32); AX = POP(); /* 015b:427c pop ax */
    TR(0x0582d); DI |= DI; /* 015b:427d or di, di */
    TR(0x0582f); if ((int16_t)DI < 0) goto L0583f; /* 015b:427f js 0x583f */
    TR(0x05831); CYC(52); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 015b:4281 shl dx, 1 */
    TR(0x05833); { uint16_t a_ = CX; unsigned c_ = CF; CF = (a_ >> 15) & 1; CX = (uint16_t)((a_ << 1) | c_); } /* 015b:4283 rcl cx, 1 */
    TR(0x05835); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:4285 rcl bx, 1 */
    TR(0x05837); { uint16_t a_ = DI; unsigned c_ = CF; CF = (a_ >> 15) & 1; DI = (uint16_t)((a_ << 1) | c_); } /* 015b:4287 rcl di, 1 */
    TR(0x05839); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:4289 or ah, ah */
    TR(0x0583b); if (!ZF) goto L05843; /* 015b:428b jne 0x5843 */
    TR(0x0583d); CYC(15); goto L057f2; /* 015b:428d jmp 0x57f2 */
L0583f:
    TR(0x0583f); CYC(20); AH++; /* 015b:428f inc ah */
    TR(0x05841); if ((uint8_t)AH == 0) goto L057ef; /* 015b:4291 je 0x57ef */
L05843:
    TR(0x05843); CYC(15); goto L057b2; /* 015b:4293 jmp 0x57b2 */

/* ---- f_015b_42a4 */
L05854:
    TR(0x05854); CYC(64); AX = RW(DS_, (uint16_t)(SI + 0x6)); /* 015b:42a4 mov ax, word ptr [si + 6] */
    TR(0x05857); CX = RW(DS_, (uint16_t)(DI + 0x6)); /* 015b:42a7 mov cx, word ptr [di + 6] */
    TR(0x0585a); AL ^= CL; /* 015b:42aa xor al, cl */
    TR(0x0585c); CH |= CH; /* 015b:42ac or ch, ch */
    TR(0x0585e); if ((uint8_t)CH == 0) goto L058c2; /* 015b:42ae je 0x58c2 */
    TR(0x05860); CYC(20); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 015b:42b0 or ah, ah */
    TR(0x05862); if (ZF) goto L057f2; /* 015b:42b2 je 0x57f2 */
    TR(0x05864); CYC(44); AH -= 0x80; /* 015b:42b4 sub ah, 0x80 */
    TR(0x05867); CH -= 0x80; /* 015b:42b7 sub ch, 0x80 */
    TR(0x0586a); { uint8_t a_ = AH, b_ = CH; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 015b:42ba sub ah, ch */
    TR(0x0586c); if (OF) goto L0581e; /* 015b:42bc jo 0x581e */
    TR(0x0586e); CYC(364); AH += 0x80; /* 015b:42be add ah, 0x80 */
    TR(0x05871); PUSH(AX); /* 015b:42c1 push ax */
    TR(0x05872); LODSB(DS_); /* 015b:42c2 lodsb al, byte ptr [si] */
    TR(0x05873); CH = AL; /* 015b:42c3 mov ch, al */
    TR(0x05875); CL = 0; /* 015b:42c5 xor cl, cl */
    TR(0x05877); LODSW(DS_); /* 015b:42c7 lodsw ax, word ptr [si] */
    TR(0x05878); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:42c8 xchg bx, ax */
    TR(0x05879); LODSW(DS_); /* 015b:42c9 lodsw ax, word ptr [si] */
    TR(0x0587a); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:42ca xchg dx, ax */
    TR(0x0587b); LODSW(DS_); /* 015b:42cb lodsw ax, word ptr [si] */
    TR(0x0587c); AH |= 0x80; /* 015b:42cc or ah, 0x80 */
    TR(0x0587f); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:42cf xchg dx, ax */
    TR(0x05880); SI = DI; /* 015b:42d0 mov si, di */
    TR(0x05882); SI += 0x5; /* 015b:42d2 add si, 5 */
    TR(0x05885); DI = 0xac; /* 015b:42d5 mov di, 0xac */
    TR(0x05888); DF = 1; /* 015b:42d8 std  */
    TR(0x05889); MOVSW(DS_); /* 015b:42d9 movsw word ptr es:[di], word ptr [si] */
    TR(0x0588a); MOVSW(DS_); /* 015b:42da movsw word ptr es:[di], word ptr [si] */
    TR(0x0588b); MOVSW(DS_); /* 015b:42db movsw word ptr es:[di], word ptr [si] */
    TR(0x0588c); SI++; /* 015b:42dc inc si */
    TR(0x0588d); DI++; /* 015b:42dd inc di */
    TR(0x0588e); MOVSB(DS_); /* 015b:42de movsb byte ptr es:[di], byte ptr [si] */
    TR(0x0588f); DF = 0; /* 015b:42df cld  */
    TR(0x05890); WB(DS_, DI, 0x0); /* 015b:42e0 mov byte ptr [di], 0 */
    TR(0x05893); WB(DS_, 0xad, (uint8_t)(RB(DS_, 0xad) | 0x80)); /* 015b:42e3 or byte ptr [0xad], 0x80 */
    TR(0x05898); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 015b:42e8 shr dx, 1 */
    TR(0x0589a); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:42ea rcr ax, 1 */
    TR(0x0589c); { uint16_t a_ = BX; unsigned c_ = CF; CF = a_ & 1; BX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:42ec rcr bx, 1 */
    TR(0x0589e); { uint16_t a_ = CX; unsigned c_ = CF; CF = a_ & 1; CX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 015b:42ee rcr cx, 1 */
    TR(0x058a0); PUSH(0x42f3); goto L058c5; /* 015b:42f0 call 0x58c5 */
L058a3:
    TR(0x058a3); CYC(38); PUSH(DI); /* 015b:42f3 push di */
    TR(0x058a4); PUSH(0x42f7); goto L058c5; /* 015b:42f4 call 0x58c5 */
L058a7:
    TR(0x058a7); CYC(38); PUSH(DI); /* 015b:42f7 push di */
    TR(0x058a8); PUSH(0x42fb); goto L058c5; /* 015b:42f8 call 0x58c5 */
L058ab:
    TR(0x058ab); CYC(38); PUSH(DI); /* 015b:42fb push di */
    TR(0x058ac); PUSH(0x42ff); goto L058c5; /* 015b:42fc call 0x58c5 */
L058af:
    TR(0x058af); CYC(44); AX |= BX; /* 015b:42ff or ax, bx */
    TR(0x058b1); AX |= CX; /* 015b:4301 or ax, cx */
    TR(0x058b3); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 015b:4303 or ax, dx */
    TR(0x058b5); DX = DI; /* 015b:4305 mov dx, di */
    TR(0x058b7); if (ZF) goto L058bc; /* 015b:4307 je 0x58bc */
    TR(0x058b9); CYC(12); DL |= 0x1; /* 015b:4309 or dl, 1 */
L058bc:
    TR(0x058bc); CYC(51); CX = POP(); /* 015b:430c pop cx */
    TR(0x058bd); BX = POP(); /* 015b:430d pop bx */
    TR(0x058be); DI = POP(); /* 015b:430e pop di */
    TR(0x058bf); goto L0582c; /* 015b:430f jmp 0x582c */
L058c2:
    TR(0x058c2); CYC(15); goto L02641; /* 015b:4312 jmp 0x2641 */

/* ---- f_015b_4315 */
L058c5:
    TR(0x058c5); CYC(46); SI = RW(DS_, 0xac); /* 015b:4315 mov si, word ptr [0xac] */
    TR(0x058c9); DI = 0; /* 015b:4319 xor di, di */
    TR(0x058cb); /* 015b:431b cmp dx, si */
    TR(0x058cd); if (DX >= SI) goto L0592b; /* 015b:431d jae 0x592b */
    TR(0x058cf); CYC(20); DX |= DX; /* 015b:431f or dx, dx */
    TR(0x058d1); if ((uint16_t)DX != 0) goto L058d7; /* 015b:4321 jne 0x58d7 */
    TR(0x058d3); CYC(20); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:4323 cmp si, ax */
    TR(0x058d5); if (!CF && !ZF) goto L05912; /* 015b:4325 ja 0x5912 */
L058d7:
    TR(0x058d7); CYC(233); { uint16_t d_ = SI; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x058d7, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 015b:4327 div si */
    TR(0x058d9); PUSH(DX); /* 015b:4329 push dx */
    TR(0x058da); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:432a xchg di, ax */
    TR(0x058db); BP = 0; /* 015b:432b xor bp, bp */
    TR(0x058dd); SI = BP; /* 015b:432d mov si, bp */
    TR(0x058df); AX = RW(DS_, 0xa6); /* 015b:432f mov ax, word ptr [0xa6] */
    TR(0x058e2); AX |= AX; /* 015b:4332 or ax, ax */
    TR(0x058e4); if ((uint16_t)AX == 0) goto L058ea; /* 015b:4334 je 0x58ea */
    TR(0x058e6); CYC(141); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4336 mul di */
    TR(0x058e8); SI = DX; /* 015b:4338 mov si, dx */
L058ea:
    TR(0x058ea); CYC(53); PUSH(AX); /* 015b:433a push ax */
    TR(0x058eb); AX = RW(DS_, 0xa8); /* 015b:433b mov ax, word ptr [0xa8] */
    TR(0x058ee); AX |= AX; /* 015b:433e or ax, ax */
    TR(0x058f0); if ((uint16_t)AX == 0) goto L058f8; /* 015b:4340 je 0x58f8 */
    TR(0x058f2); CYC(149); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4342 mul di */
    TR(0x058f4); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4344 add si, ax */
    TR(0x058f6); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_; } /* 015b:4346 adc bp, dx */
L058f8:
    TR(0x058f8); CYC(38); AX = RW(DS_, 0xaa); /* 015b:4348 mov ax, word ptr [0xaa] */
    TR(0x058fb); AX |= AX; /* 015b:434b or ax, ax */
    TR(0x058fd); if ((uint16_t)AX == 0) goto L05907; /* 015b:434d je 0x5907 */
    TR(0x058ff); CYC(157); { uint32_t p_ = (uint32_t)AX * DI; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:434f mul di */
    TR(0x05901); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4351 add bp, ax */
    TR(0x05903); { uint16_t a_ = DX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_; } /* 015b:4353 adc dx, 0 */
    TR(0x05906); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:4356 xchg dx, ax */
L05907:
    TR(0x05907); CYC(60); DX = POP(); /* 015b:4357 pop dx */
    TR(0x05908); { uint16_t a_ = DX, b_ = 1; unsigned r_ = 0u - a_;   DX = (uint16_t)r_;   CF = (a_ != 0); } /* 015b:4358 neg dx */
    TR(0x0590a); { uint16_t a_ = CX, b_ = SI; unsigned r_ = (unsigned)a_ - b_ - CF;   CX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:435a sbb cx, si */
    TR(0x0590c); { uint16_t a_ = BX, b_ = BP; unsigned r_ = (unsigned)a_ - b_ - CF;   BX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:435c sbb bx, bp */
    TR(0x0590e); BP = POP(); /* 015b:435e pop bp */
    TR(0x0590f); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ - b_ - CF;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 015b:435f sbb bp, ax */
    TR(0x05911); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 015b:4361 xchg bp, ax */
L05912:
    TR(0x05912); CYC(24); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 015b:4362 xchg dx, ax */
    TR(0x05913); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:4363 xchg cx, ax */
    TR(0x05914); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 015b:4364 xchg bx, ax */
    TR(0x05915); if (!CF) goto L0592a; /* 015b:4365 jae 0x592a */
L05917:
    TR(0x05917); CYC(84); DI--; /* 015b:4367 dec di */
    TR(0x05918); { uint16_t a_ = CX, b_ = RW(DS_, 0xa6); unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4368 add cx, word ptr [0xa6] */
    TR(0x0591c); { uint16_t a_ = BX, b_ = RW(DS_, 0xa8); unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:436c adc bx, word ptr [0xa8] */
    TR(0x05920); { uint16_t a_ = AX, b_ = RW(DS_, 0xaa); unsigned r_ = (unsigned)a_ + b_ + CF;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4370 adc ax, word ptr [0xaa] */
    TR(0x05924); { uint16_t a_ = DX, b_ = RW(DS_, 0xac); unsigned r_ = (unsigned)a_ + b_ + CF;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:4374 adc dx, word ptr [0xac] */
    TR(0x05928); if (!CF) goto L05917; /* 015b:4378 jae 0x5917 */
L0592a:
    TR(0x0592a); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:437a ret  */
L0592b:
    TR(0x0592b); CYC(134); DI--; /* 015b:437b dec di */
    TR(0x0592c); { uint16_t a_ = CX, b_ = RW(DS_, 0xa6); unsigned r_ = (unsigned)a_ - b_;   CX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:437c sub cx, word ptr [0xa6] */
    TR(0x05930); { uint16_t a_ = BX, b_ = RW(DS_, 0xa8); unsigned r_ = (unsigned)a_ - b_ - CF;   BX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 015b:4380 sbb bx, word ptr [0xa8] */
    TR(0x05934); { uint16_t a_ = AX, b_ = RW(DS_, 0xaa); unsigned r_ = (unsigned)a_ - b_ - CF;   AX = (uint16_t)r_; } /* 015b:4384 sbb ax, word ptr [0xaa] */
    TR(0x05938); { uint16_t a_ = CX, b_ = RW(DS_, 0xa8); unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4388 add cx, word ptr [0xa8] */
    TR(0x0593c); { uint16_t a_ = BX, b_ = RW(DS_, 0xaa); unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:438c adc bx, word ptr [0xaa] */
    TR(0x05940); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 015b:4390 adc ax, dx */
    TR(0x05942); DX = RW(DS_, 0xa6); /* 015b:4392 mov dx, word ptr [0xa6] */
    TR(0x05946); CF = !CF; /* 015b:4396 cmc  */
    TR(0x05947); goto L05912; /* 015b:4397 jmp 0x5912 */

/* ---- f_015b_4399 */
L05949:
    TR(0x05949); CYC(144); AL = RB(DS_, (uint16_t)(SI + 0x6)); /* 015b:4399 mov al, byte ptr [si + 6] */
    TR(0x0594c); AH = 0x0; /* 015b:439c mov ah, 0 */
    TR(0x0594e); AL |= 0x80; /* 015b:439e or al, 0x80 */
    TR(0x05950); WW(DS_, 0x89c, AX); /* 015b:43a0 mov word ptr [0x89c], ax */
    TR(0x05953); AL = RB(DS_, (uint16_t)(DI + 0x6)); /* 015b:43a3 mov al, byte ptr [di + 6] */
    TR(0x05956); AH = 0x0; /* 015b:43a6 mov ah, 0 */
    TR(0x05958); AL |= 0x80; /* 015b:43a8 or al, 0x80 */
    TR(0x0595a); WW(DS_, 0x89e, AX); /* 015b:43aa mov word ptr [0x89e], ax */
    TR(0x0595d); BX = 0; /* 015b:43ad xor bx, bx */
    TR(0x0595f); BP = BX; /* 015b:43af mov bp, bx */
    TR(0x05961); CX = RW(DS_, SI); /* 015b:43b1 mov cx, word ptr [si] */
    TR(0x05963); if (CX == 0) goto L0597f; /* 015b:43b3 jcxz 0x597f */
    TR(0x05965); CYC(36); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 015b:43b5 xchg cx, ax */
    TR(0x05966); CX = RW(DS_, DI); /* 015b:43b6 mov cx, word ptr [di] */
    TR(0x05968); if (CX == 0) goto L05972; /* 015b:43b8 jcxz 0x5972 */
    TR(0x0596a); CYC(167); { uint32_t p_ = (uint32_t)AX * CX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:43ba mul cx */
    TR(0x0596c); BP = AX; /* 015b:43bc mov bp, ax */
    TR(0x0596e); CX = DX; /* 015b:43be mov cx, dx */
    TR(0x05970); AX = RW(DS_, SI); /* 015b:43c0 mov ax, word ptr [si] */
L05972:
    TR(0x05972); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:43c2 mov dx, word ptr [di + 2] */
    TR(0x05975); DX |= DX; /* 015b:43c5 or dx, dx */
    TR(0x05977); if ((uint16_t)DX == 0) goto L0597f; /* 015b:43c7 je 0x597f */
    TR(0x05979); CYC(149); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:43c9 mul dx */
    TR(0x0597b); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:43cb add cx, ax */
    TR(0x0597d); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:43cd adc bx, dx */
L0597f:
    TR(0x0597f); CYC(61); PUSH(BP); /* 015b:43cf push bp */
    TR(0x05980); BP = 0; /* 015b:43d0 xor bp, bp */
    TR(0x05982); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:43d2 mov ax, word ptr [si + 2] */
    TR(0x05985); AX |= AX; /* 015b:43d5 or ax, ax */
    TR(0x05987); if ((uint16_t)AX == 0) goto L05997; /* 015b:43d7 je 0x5997 */
    TR(0x05989); CYC(38); DX = RW(DS_, DI); /* 015b:43d9 mov dx, word ptr [di] */
    TR(0x0598b); DX |= DX; /* 015b:43db or dx, dx */
    TR(0x0598d); if ((uint16_t)DX == 0) goto L05997; /* 015b:43dd je 0x5997 */
    TR(0x0598f); CYC(157); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:43df mul dx */
    TR(0x05991); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:43e1 add cx, ax */
    TR(0x05993); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:43e3 adc bx, dx */
    TR(0x05995); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:43e5 rcl bp, 1 */
L05997:
    TR(0x05997); CYC(73); AX = POP(); /* 015b:43e7 pop ax */
    TR(0x05998); AX |= CX; /* 015b:43e8 or ax, cx */
    TR(0x0599a); PUSH(AX); /* 015b:43ea push ax */
    TR(0x0599b); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:43eb mov ax, word ptr [si + 2] */
    TR(0x0599e); AX |= AX; /* 015b:43ee or ax, ax */
    TR(0x059a0); if ((uint16_t)AX == 0) goto L059af; /* 015b:43f0 je 0x59af */
    TR(0x059a2); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:43f2 mov dx, word ptr [di + 2] */
    TR(0x059a5); DX |= DX; /* 015b:43f5 or dx, dx */
    TR(0x059a7); if ((uint16_t)DX == 0) goto L059af; /* 015b:43f7 je 0x59af */
    TR(0x059a9); CYC(149); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:43f9 mul dx */
    TR(0x059ab); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:43fb add bx, ax */
    TR(0x059ad); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_; } /* 015b:43fd adc bp, dx */
L059af:
    TR(0x059af); CYC(46); CX = 0; /* 015b:43ff xor cx, cx */
    TR(0x059b1); AX = RW(DS_, SI); /* 015b:4401 mov ax, word ptr [si] */
    TR(0x059b3); AX |= AX; /* 015b:4403 or ax, ax */
    TR(0x059b5); if ((uint16_t)AX == 0) goto L059c6; /* 015b:4405 je 0x59c6 */
    TR(0x059b7); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x4)); /* 015b:4407 mov dx, word ptr [di + 4] */
    TR(0x059ba); DX |= DX; /* 015b:440a or dx, dx */
    TR(0x059bc); if ((uint16_t)DX == 0) goto L059c6; /* 015b:440c je 0x59c6 */
    TR(0x059be); CYC(157); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:440e mul dx */
    TR(0x059c0); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4410 add bx, ax */
    TR(0x059c2); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4412 adc bp, dx */
    TR(0x059c4); { uint16_t a_ = CX; unsigned c_ = CF; CF = (a_ >> 15) & 1; CX = (uint16_t)((a_ << 1) | c_); } /* 015b:4414 rcl cx, 1 */
L059c6:
    TR(0x059c6); CYC(38); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 015b:4416 mov ax, word ptr [si + 4] */
    TR(0x059c9); AX |= AX; /* 015b:4419 or ax, ax */
    TR(0x059cb); if ((uint16_t)AX == 0) goto L059dc; /* 015b:441b je 0x59dc */
    TR(0x059cd); CYC(38); DX = RW(DS_, DI); /* 015b:441d mov dx, word ptr [di] */
    TR(0x059cf); DX |= DX; /* 015b:441f or dx, dx */
    TR(0x059d1); if ((uint16_t)DX == 0) goto L059dc; /* 015b:4421 je 0x59dc */
    TR(0x059d3); CYC(161); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4423 mul dx */
    TR(0x059d5); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4425 add bx, ax */
    TR(0x059d7); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4427 adc bp, dx */
    TR(0x059d9); { uint16_t a_ = CX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_; } /* 015b:4429 adc cx, 0 */
L059dc:
    TR(0x059dc); CYC(73); AX = POP(); /* 015b:442c pop ax */
    TR(0x059dd); AX |= BX; /* 015b:442d or ax, bx */
    TR(0x059df); PUSH(AX); /* 015b:442f push ax */
    TR(0x059e0); AX = RW(DS_, SI); /* 015b:4430 mov ax, word ptr [si] */
    TR(0x059e2); AX |= AX; /* 015b:4432 or ax, ax */
    TR(0x059e4); if ((uint16_t)AX == 0) goto L059ee; /* 015b:4434 je 0x59ee */
    TR(0x059e6); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89e); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4436 mul word ptr [0x89e] */
    TR(0x059ea); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:443a add bp, ax */
    TR(0x059ec); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_; } /* 015b:443c adc cx, dx */
L059ee:
    TR(0x059ee); CYC(38); AX = RW(DS_, DI); /* 015b:443e mov ax, word ptr [di] */
    TR(0x059f0); AX |= AX; /* 015b:4440 or ax, ax */
    TR(0x059f2); if ((uint16_t)AX == 0) goto L059fc; /* 015b:4442 je 0x59fc */
    TR(0x059f4); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89c); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4444 mul word ptr [0x89c] */
    TR(0x059f8); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4448 add bp, ax */
    TR(0x059fa); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_; } /* 015b:444a adc cx, dx */
L059fc:
    TR(0x059fc); CYC(46); BX = 0; /* 015b:444c xor bx, bx */
    TR(0x059fe); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:444e mov ax, word ptr [si + 2] */
    TR(0x05a01); AX |= AX; /* 015b:4451 or ax, ax */
    TR(0x05a03); if ((uint16_t)AX == 0) goto L05a14; /* 015b:4453 je 0x5a14 */
    TR(0x05a05); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x4)); /* 015b:4455 mov dx, word ptr [di + 4] */
    TR(0x05a08); DX |= DX; /* 015b:4458 or dx, dx */
    TR(0x05a0a); if ((uint16_t)DX == 0) goto L05a14; /* 015b:445a je 0x5a14 */
    TR(0x05a0c); CYC(157); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:445c mul dx */
    TR(0x05a0e); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:445e add bp, ax */
    TR(0x05a10); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4460 adc cx, dx */
    TR(0x05a12); { uint16_t a_ = BX; unsigned c_ = CF; CF = (a_ >> 15) & 1; BX = (uint16_t)((a_ << 1) | c_); } /* 015b:4462 rcl bx, 1 */
L05a14:
    TR(0x05a14); CYC(38); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 015b:4464 mov ax, word ptr [si + 4] */
    TR(0x05a17); AX |= AX; /* 015b:4467 or ax, ax */
    TR(0x05a19); if ((uint16_t)AX == 0) goto L05a2b; /* 015b:4469 je 0x5a2b */
    TR(0x05a1b); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:446b mov dx, word ptr [di + 2] */
    TR(0x05a1e); DX |= DX; /* 015b:446e or dx, dx */
    TR(0x05a20); if ((uint16_t)DX == 0) goto L05a2b; /* 015b:4470 je 0x5a2b */
    TR(0x05a22); CYC(161); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4472 mul dx */
    TR(0x05a24); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4474 add bp, ax */
    TR(0x05a26); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4476 adc cx, dx */
    TR(0x05a28); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:4478 adc bx, 0 */
L05a2b:
    TR(0x05a2b); CYC(61); PUSH(BP); /* 015b:447b push bp */
    TR(0x05a2c); BP = 0; /* 015b:447c xor bp, bp */
    TR(0x05a2e); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 015b:447e mov ax, word ptr [di + 2] */
    TR(0x05a31); AX |= AX; /* 015b:4481 or ax, ax */
    TR(0x05a33); if ((uint16_t)AX == 0) goto L05a3d; /* 015b:4483 je 0x5a3d */
    TR(0x05a35); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89c); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4485 mul word ptr [0x89c] */
    TR(0x05a39); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4489 add cx, ax */
    TR(0x05a3b); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:448b adc bx, dx */
L05a3d:
    TR(0x05a3d); CYC(38); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 015b:448d mov ax, word ptr [si + 2] */
    TR(0x05a40); AX |= AX; /* 015b:4490 or ax, ax */
    TR(0x05a42); if ((uint16_t)AX == 0) goto L05a4c; /* 015b:4492 je 0x5a4c */
    TR(0x05a44); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89e); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:4494 mul word ptr [0x89e] */
    TR(0x05a48); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:4498 add cx, ax */
    TR(0x05a4a); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 015b:449a adc bx, dx */
L05a4c:
    TR(0x05a4c); CYC(38); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 015b:449c mov ax, word ptr [si + 4] */
    TR(0x05a4f); AX |= AX; /* 015b:449f or ax, ax */
    TR(0x05a51); if ((uint16_t)AX == 0) goto L05a6d; /* 015b:44a1 je 0x5a6d */
    TR(0x05a53); CYC(38); DX = RW(DS_, (uint16_t)(DI + 0x4)); /* 015b:44a3 mov dx, word ptr [di + 4] */
    TR(0x05a56); DX |= DX; /* 015b:44a6 or dx, dx */
    TR(0x05a58); if ((uint16_t)DX == 0) goto L05a65; /* 015b:44a8 je 0x5a65 */
    TR(0x05a5a); CYC(175); { uint32_t p_ = (uint32_t)AX * DX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:44aa mul dx */
    TR(0x05a5c); { uint16_t a_ = CX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:44ac add cx, ax */
    TR(0x05a5e); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:44ae adc bx, dx */
    TR(0x05a60); { uint16_t a_ = BP; unsigned c_ = CF; CF = (a_ >> 15) & 1; BP = (uint16_t)((a_ << 1) | c_); } /* 015b:44b0 rcl bp, 1 */
    TR(0x05a62); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 015b:44b2 mov ax, word ptr [si + 4] */
L05a65:
    TR(0x05a65); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89e); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:44b5 mul word ptr [0x89e] */
    TR(0x05a69); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:44b9 add bx, ax */
    TR(0x05a6b); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_; } /* 015b:44bb adc bp, dx */
L05a6d:
    TR(0x05a6d); CYC(38); AX = RW(DS_, (uint16_t)(DI + 0x4)); /* 015b:44bd mov ax, word ptr [di + 4] */
    TR(0x05a70); AX |= AX; /* 015b:44c0 or ax, ax */
    TR(0x05a72); if ((uint16_t)AX == 0) goto L05a7c; /* 015b:44c2 je 0x5a7c */
    TR(0x05a74); CYC(165); { uint32_t p_ = (uint32_t)AX * RW(DS_, 0x89c); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 015b:44c4 mul word ptr [0x89c] */
    TR(0x05a78); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 015b:44c8 add bx, ax */
    TR(0x05a7a); { uint16_t a_ = BP, b_ = DX; unsigned r_ = (unsigned)a_ + b_ + CF;   BP = (uint16_t)r_; } /* 015b:44ca adc bp, dx */
L05a7c:
    TR(0x05a7c); CYC(171); AL = RB(DS_, 0x89c); /* 015b:44cc mov al, byte ptr [0x89c] */
    TR(0x05a7f); AX = (uint16_t)(AL * RB(DS_, 0x89e)); /* 015b:44cf mul byte ptr [0x89e] */
    TR(0x05a83); AX += BP; /* 015b:44d3 add ax, bp */
    TR(0x05a85); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 015b:44d5 xchg di, ax */
    TR(0x05a86); DX = POP(); /* 015b:44d6 pop dx */
    TR(0x05a87); SI = POP(); /* 015b:44d7 pop si */
    TR(0x05a88); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 015b:44d8 or si, si */
    TR(0x05a8a); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:44da ret  */

/* ---- f_015b_44db */
L05a8b:
    TR(0x05a8b); CYC(28); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 015b:44db xor ax, ax */
    TR(0x05a8d); WW(CS_, (uint16_t)(DI + 0x3172), AX); /* 015b:44dd mov word ptr cs:[di + 0x3172], ax */

/* ---- f_015b_44e2 */
L05a92:
    TR(0x05a92); CYC(20); { uint16_t o_ = POP(); jkey = 0x015b0 + o_; goto dispatch; } /* 015b:44e2 ret  */

/* ---- f_0826_0000 */
L08260:
    TR(0x08260); CYC(283); PUSH(ES_); /* 0826:0000 push es */
    TR(0x08261); DX = SEG(0x82c); /* 0826:0001 mov dx, 0x82c */
    TR(0x08264); DS_ = DX; /* 0826:0004 mov ds, dx */
    TR(0x08266); DI = RW(ES_, 0x2); /* 0826:0006 mov di, word ptr es:[2] */
    TR(0x0826b); ES_ = DX; /* 0826:000b mov es, dx */
    TR(0x0826d); BX = POP(); /* 0826:000d pop bx */
    TR(0x0826e); BP = DI; /* 0826:000e mov bp, di */
    TR(0x08270); BP -= 0x10; /* 0826:0010 sub bp, 0x10 */
    TR(0x08273); PUSH(DS_); /* 0826:0013 push ds */
    TR(0x08274); AX = SEG(0x5fa); /* 0826:0014 mov ax, 0x5fa */
    TR(0x08277); DS_ = AX; /* 0826:0017 mov ds, ax */
    TR(0x08279); CX = SEG(0x826); /* 0826:0019 mov cx, 0x826 */
    TR(0x0827c); CX -= AX; /* 0826:001c sub cx, ax */
    TR(0x0827e); CX <<= 1; /* 0826:001e shl cx, 1 */
    TR(0x08280); CX <<= 1; /* 0826:0020 shl cx, 1 */
    TR(0x08282); CX <<= 1; /* 0826:0022 shl cx, 1 */
    TR(0x08284); AX = SEG(0x998); /* 0826:0024 mov ax, 0x998 */
    TR(0x08287); ES_ = AX; /* 0826:0027 mov es, ax */
    TR(0x08289); SI = 0; /* 0826:0029 xor si, si */
    TR(0x0828b); DI = 0; /* 0826:002b xor di, di */
    TR(0x0828d); while (CX) { MOVSW(DS_); CX--; } /* 0826:002d rep movsw word ptr es:[di], word ptr [si] */
    TR(0x0828f); DS_ = POP(); /* 0826:002f pop ds */
    TR(0x08290); CX = SS_; /* 0826:0030 mov cx, ss */
    TR(0x08292); AX = DS_; /* 0826:0032 mov ax, ds */
    TR(0x08294); CX -= AX; /* 0826:0034 sub cx, ax */
    TR(0x08296); /* 0826:0036 cmp cx, 0x1000 */
    TR(0x0829a); if (CX <= 0x1000) goto L0829f; /* 0826:003a jbe 0x829f */
    TR(0x0829c); CYC(12); CX = 0x1000; /* 0826:003c mov cx, 0x1000 */
L0829f:
    TR(0x0829f); CYC(80); CX <<= 1; /* 0826:003f shl cx, 1 */
    TR(0x082a1); CX <<= 1; /* 0826:0041 shl cx, 1 */
    TR(0x082a3); CX <<= 1; /* 0826:0043 shl cx, 1 */
    TR(0x082a5); DX = SEG(0x5fa); /* 0826:0045 mov dx, 0x5fa */
    TR(0x082a8); ES_ = DX; /* 0826:0048 mov es, dx */
    TR(0x082aa); SI = 0; /* 0826:004a xor si, si */
    TR(0x082ac); DI = SI; /* 0826:004c mov di, si */
    TR(0x082ae); CS_ = SEG(0x15b); goto L02c52; /* 0826:004e ljmp 0x15b:0x16a2 */

dispatch:
    {
        static void *const dtab[0x5fa0] = {
            [0x1a] = &&L0001a,
            [0x1f] = &&L0001f,
            [0x2b] = &&L0002b,
            [0x30] = &&L00030,
            [0x38] = &&L00038,
            [0x3b] = &&L0003b,
            [0x46] = &&L00046,
            [0x51] = &&L00051,
            [0x59] = &&L00059,
            [0x61] = &&L00061,
            [0x66] = &&L00066,
            [0x6e] = &&L0006e,
            [0x76] = &&L00076,
            [0x7e] = &&L0007e,
            [0x83] = &&L00083,
            [0x8b] = &&L0008b,
            [0x90] = &&L00090,
            [0x98] = &&L00098,
            [0x9d] = &&L0009d,
            [0xa5] = &&L000a5,
            [0xad] = &&L000ad,
            [0xb5] = &&L000b5,
            [0xba] = &&L000ba,
            [0xc2] = &&L000c2,
            [0xca] = &&L000ca,
            [0xd2] = &&L000d2,
            [0xd7] = &&L000d7,
            [0xdf] = &&L000df,
            [0x108] = &&L00108,
            [0x113] = &&L00113,
            [0x116] = &&L00116,
            [0x11c] = &&L0011c,
            [0x127] = &&L00127,
            [0x134] = &&L00134,
            [0x138] = &&L00138,
            [0x142] = &&L00142,
            [0x15c] = &&L0015c,
            [0x164] = &&L00164,
            [0x169] = &&L00169,
            [0x171] = &&L00171,
            [0x179] = &&L00179,
            [0x183] = &&L00183,
            [0x19d] = &&L0019d,
            [0x1a7] = &&L001a7,
            [0x1ac] = &&L001ac,
            [0x1b6] = &&L001b6,
            [0x1cf] = &&L001cf,
            [0x1da] = &&L001da,
            [0x1e0] = &&L001e0,
            [0x1e6] = &&L001e6,
            [0x1ea] = &&L001ea,
            [0x1ec] = &&L001ec,
            [0x1ee] = &&L001ee,
            [0x1f1] = &&L001f1,
            [0x1f8] = &&L001f8,
            [0x1fb] = &&L001fb,
            [0x208] = &&L00208,
            [0x20b] = &&L0020b,
            [0x212] = &&L00212,
            [0x215] = &&L00215,
            [0x21d] = &&L0021d,
            [0x220] = &&L00220,
            [0x227] = &&L00227,
            [0x22a] = &&L0022a,
            [0x237] = &&L00237,
            [0x23a] = &&L0023a,
            [0x241] = &&L00241,
            [0x24c] = &&L0024c,
            [0x24f] = &&L0024f,
            [0x256] = &&L00256,
            [0x259] = &&L00259,
            [0x266] = &&L00266,
            [0x27b] = &&L0027b,
            [0x27e] = &&L0027e,
            [0x2a0] = &&L002a0,
            [0x2b0] = &&L002b0,
            [0x2bb] = &&L002bb,
            [0x2c2] = &&L002c2,
            [0x2d2] = &&L002d2,
            [0x2dd] = &&L002dd,
            [0x2e4] = &&L002e4,
            [0x2f4] = &&L002f4,
            [0x2ff] = &&L002ff,
            [0x309] = &&L00309,
            [0x316] = &&L00316,
            [0x321] = &&L00321,
            [0x328] = &&L00328,
            [0x32b] = &&L0032b,
            [0x336] = &&L00336,
            [0x341] = &&L00341,
            [0x348] = &&L00348,
            [0x34b] = &&L0034b,
            [0x356] = &&L00356,
            [0x361] = &&L00361,
            [0x368] = &&L00368,
            [0x376] = &&L00376,
            [0x381] = &&L00381,
            [0x389] = &&L00389,
            [0x390] = &&L00390,
            [0x393] = &&L00393,
            [0x39e] = &&L0039e,
            [0x3a9] = &&L003a9,
            [0x3b0] = &&L003b0,
            [0x3b3] = &&L003b3,
            [0x3be] = &&L003be,
            [0x3c9] = &&L003c9,
            [0x3d0] = &&L003d0,
            [0x3de] = &&L003de,
            [0x3e9] = &&L003e9,
            [0x403] = &&L00403,
            [0x406] = &&L00406,
            [0x410] = &&L00410,
            [0x41b] = &&L0041b,
            [0x41e] = &&L0041e,
            [0x425] = &&L00425,
            [0x428] = &&L00428,
            [0x432] = &&L00432,
            [0x43d] = &&L0043d,
            [0x440] = &&L00440,
            [0x447] = &&L00447,
            [0x44a] = &&L0044a,
            [0x454] = &&L00454,
            [0x45f] = &&L0045f,
            [0x462] = &&L00462,
            [0x469] = &&L00469,
            [0x46c] = &&L0046c,
            [0x476] = &&L00476,
            [0x481] = &&L00481,
            [0x484] = &&L00484,
            [0x48e] = &&L0048e,
            [0x498] = &&L00498,
            [0x4a3] = &&L004a3,
            [0x4a6] = &&L004a6,
            [0x4aa] = &&L004aa,
            [0x4ac] = &&L004ac,
            [0x4b1] = &&L004b1,
            [0x4b4] = &&L004b4,
            [0x4b6] = &&L004b6,
            [0x4b7] = &&L004b7,
            [0x4bc] = &&L004bc,
            [0x4c1] = &&L004c1,
            [0x4c2] = &&L004c2,
            [0x4c4] = &&L004c4,
            [0x4c8] = &&L004c8,
            [0x4cb] = &&L004cb,
            [0x4d6] = &&L004d6,
            [0x4db] = &&L004db,
            [0x4dc] = &&L004dc,
            [0x4e4] = &&L004e4,
            [0x4e6] = &&L004e6,
            [0x4e7] = &&L004e7,
            [0x4ed] = &&L004ed,
            [0x4ff] = &&L004ff,
            [0x50a] = &&L0050a,
            [0x50d] = &&L0050d,
            [0x50f] = &&L0050f,
            [0x510] = &&L00510,
            [0x51a] = &&L0051a,
            [0x51b] = &&L0051b,
            [0x521] = &&L00521,
            [0x524] = &&L00524,
            [0x52d] = &&L0052d,
            [0x538] = &&L00538,
            [0x53d] = &&L0053d,
            [0x543] = &&L00543,
            [0x548] = &&L00548,
            [0x552] = &&L00552,
            [0x569] = &&L00569,
            [0x58b] = &&L0058b,
            [0x58e] = &&L0058e,
            [0x59b] = &&L0059b,
            [0x5a6] = &&L005a6,
            [0x5ad] = &&L005ad,
            [0x5b0] = &&L005b0,
            [0x5bd] = &&L005bd,
            [0x5c8] = &&L005c8,
            [0x5cd] = &&L005cd,
            [0x5cf] = &&L005cf,
            [0x5d2] = &&L005d2,
            [0x5df] = &&L005df,
            [0x5ea] = &&L005ea,
            [0x5ef] = &&L005ef,
            [0x5f1] = &&L005f1,
            [0x5f4] = &&L005f4,
            [0x601] = &&L00601,
            [0x607] = &&L00607,
            [0x60c] = &&L0060c,
            [0x617] = &&L00617,
            [0x62b] = &&L0062b,
            [0x639] = &&L00639,
            [0x63c] = &&L0063c,
            [0x649] = &&L00649,
            [0x654] = &&L00654,
            [0x65b] = &&L0065b,
            [0x65e] = &&L0065e,
            [0x666] = &&L00666,
            [0x66b] = &&L0066b,
            [0x676] = &&L00676,
            [0x67d] = &&L0067d,
            [0x680] = &&L00680,
            [0x68d] = &&L0068d,
            [0x698] = &&L00698,
            [0x69f] = &&L0069f,
            [0x6a2] = &&L006a2,
            [0x6af] = &&L006af,
            [0x6ba] = &&L006ba,
            [0x6be] = &&L006be,
            [0x6c2] = &&L006c2,
            [0x6c5] = &&L006c5,
            [0x6ca] = &&L006ca,
            [0x6d2] = &&L006d2,
            [0x6d9] = &&L006d9,
            [0x6de] = &&L006de,
            [0x6e5] = &&L006e5,
            [0x6f0] = &&L006f0,
            [0x6f3] = &&L006f3,
            [0x6f6] = &&L006f6,
            [0x6fe] = &&L006fe,
            [0x704] = &&L00704,
            [0x70a] = &&L0070a,
            [0x713] = &&L00713,
            [0x71e] = &&L0071e,
            [0x724] = &&L00724,
            [0x727] = &&L00727,
            [0x72c] = &&L0072c,
            [0x732] = &&L00732,
            [0x736] = &&L00736,
            [0x738] = &&L00738,
            [0x741] = &&L00741,
            [0x74c] = &&L0074c,
            [0x752] = &&L00752,
            [0x75a] = &&L0075a,
            [0x760] = &&L00760,
            [0x766] = &&L00766,
            [0x76f] = &&L0076f,
            [0x775] = &&L00775,
            [0x77a] = &&L0077a,
            [0x77d] = &&L0077d,
            [0x780] = &&L00780,
            [0x788] = &&L00788,
            [0x78e] = &&L0078e,
            [0x792] = &&L00792,
            [0x794] = &&L00794,
            [0x7ae] = &&L007ae,
            [0x7b4] = &&L007b4,
            [0x7b9] = &&L007b9,
            [0x7bf] = &&L007bf,
            [0x7c7] = &&L007c7,
            [0x7cc] = &&L007cc,
            [0x7cd] = &&L007cd,
            [0x7d3] = &&L007d3,
            [0x7d6] = &&L007d6,
            [0x7e4] = &&L007e4,
            [0x7ed] = &&L007ed,
            [0x7f5] = &&L007f5,
            [0x7f9] = &&L007f9,
            [0x7fe] = &&L007fe,
            [0x803] = &&L00803,
            [0x806] = &&L00806,
            [0x80a] = &&L0080a,
            [0x80c] = &&L0080c,
            [0x80f] = &&L0080f,
            [0x816] = &&L00816,
            [0x819] = &&L00819,
            [0x824] = &&L00824,
            [0x82f] = &&L0082f,
            [0x836] = &&L00836,
            [0x839] = &&L00839,
            [0x844] = &&L00844,
            [0x84f] = &&L0084f,
            [0x856] = &&L00856,
            [0x859] = &&L00859,
            [0x864] = &&L00864,
            [0x86f] = &&L0086f,
            [0x876] = &&L00876,
            [0x879] = &&L00879,
            [0x884] = &&L00884,
            [0x88f] = &&L0088f,
            [0x896] = &&L00896,
            [0x899] = &&L00899,
            [0x8a4] = &&L008a4,
            [0x8af] = &&L008af,
            [0x8b6] = &&L008b6,
            [0x8b9] = &&L008b9,
            [0x8c4] = &&L008c4,
            [0x8cf] = &&L008cf,
            [0x8d2] = &&L008d2,
            [0x8d5] = &&L008d5,
            [0x8d8] = &&L008d8,
            [0x8d9] = &&L008d9,
            [0x8dc] = &&L008dc,
            [0x8e1] = &&L008e1,
            [0x8e3] = &&L008e3,
            [0x8e6] = &&L008e6,
            [0x8f6] = &&L008f6,
            [0x8f9] = &&L008f9,
            [0x901] = &&L00901,
            [0x904] = &&L00904,
            [0x907] = &&L00907,
            [0x90f] = &&L0090f,
            [0x912] = &&L00912,
            [0x917] = &&L00917,
            [0x91f] = &&L0091f,
            [0x927] = &&L00927,
            [0x92f] = &&L0092f,
            [0x934] = &&L00934,
            [0x93b] = &&L0093b,
            [0x944] = &&L00944,
            [0x94a] = &&L0094a,
            [0x954] = &&L00954,
            [0x96e] = &&L0096e,
            [0x986] = &&L00986,
            [0x98e] = &&L0098e,
            [0x993] = &&L00993,
            [0x99b] = &&L0099b,
            [0x9a3] = &&L009a3,
            [0x9ad] = &&L009ad,
            [0x9c0] = &&L009c0,
            [0x9cb] = &&L009cb,
            [0x9d9] = &&L009d9,
            [0x9dc] = &&L009dc,
            [0x9e3] = &&L009e3,
            [0x9f5] = &&L009f5,
            [0x9fd] = &&L009fd,
            [0xa02] = &&L00a02,
            [0xa0a] = &&L00a0a,
            [0xa12] = &&L00a12,
            [0xa1b] = &&L00a1b,
            [0xa20] = &&L00a20,
            [0xa28] = &&L00a28,
            [0xa30] = &&L00a30,
            [0xa38] = &&L00a38,
            [0xa3d] = &&L00a3d,
            [0xa54] = &&L00a54,
            [0xa5f] = &&L00a5f,
            [0xa62] = &&L00a62,
            [0xa67] = &&L00a67,
            [0xa6f] = &&L00a6f,
            [0xa77] = &&L00a77,
            [0xa7f] = &&L00a7f,
            [0xa84] = &&L00a84,
            [0xacc] = &&L00acc,
            [0xad2] = &&L00ad2,
            [0xad7] = &&L00ad7,
            [0xada] = &&L00ada,
            [0xadf] = &&L00adf,
            [0xae0] = &&L00ae0,
            [0xae3] = &&L00ae3,
            [0xae8] = &&L00ae8,
            [0xaea] = &&L00aea,
            [0xaed] = &&L00aed,
            [0xaf0] = &&L00af0,
            [0xaf5] = &&L00af5,
            [0xaf6] = &&L00af6,
            [0xaf9] = &&L00af9,
            [0xafe] = &&L00afe,
            [0xb03] = &&L00b03,
            [0xb06] = &&L00b06,
            [0xb07] = &&L00b07,
            [0xb0a] = &&L00b0a,
            [0xb0f] = &&L00b0f,
            [0xb11] = &&L00b11,
            [0xb16] = &&L00b16,
            [0xb1b] = &&L00b1b,
            [0xb1c] = &&L00b1c,
            [0xb20] = &&L00b20,
            [0xb22] = &&L00b22,
            [0xb27] = &&L00b27,
            [0xb2a] = &&L00b2a,
            [0xb2c] = &&L00b2c,
            [0xb2d] = &&L00b2d,
            [0xb31] = &&L00b31,
            [0xb33] = &&L00b33,
            [0xb36] = &&L00b36,
            [0xb3f] = &&L00b3f,
            [0xb47] = &&L00b47,
            [0xb49] = &&L00b49,
            [0xb4a] = &&L00b4a,
            [0xb4e] = &&L00b4e,
            [0xb50] = &&L00b50,
            [0xb55] = &&L00b55,
            [0xb58] = &&L00b58,
            [0xb5a] = &&L00b5a,
            [0xb5b] = &&L00b5b,
            [0xb5d] = &&L00b5d,
            [0xb5f] = &&L00b5f,
            [0xb61] = &&L00b61,
            [0xb64] = &&L00b64,
            [0xb6d] = &&L00b6d,
            [0xb72] = &&L00b72,
            [0xb77] = &&L00b77,
            [0xb78] = &&L00b78,
            [0xb7c] = &&L00b7c,
            [0xb7e] = &&L00b7e,
            [0xb83] = &&L00b83,
            [0xb86] = &&L00b86,
            [0xb88] = &&L00b88,
            [0xb89] = &&L00b89,
            [0xb8b] = &&L00b8b,
            [0xb8d] = &&L00b8d,
            [0xb8f] = &&L00b8f,
            [0xb92] = &&L00b92,
            [0xb9b] = &&L00b9b,
            [0xb9e] = &&L00b9e,
            [0xba4] = &&L00ba4,
            [0xbb1] = &&L00bb1,
            [0xbb4] = &&L00bb4,
            [0xbd6] = &&L00bd6,
            [0xbd9] = &&L00bd9,
            [0xbe6] = &&L00be6,
            [0xbf1] = &&L00bf1,
            [0xbf8] = &&L00bf8,
            [0xc08] = &&L00c08,
            [0xc13] = &&L00c13,
            [0xc1a] = &&L00c1a,
            [0xc1d] = &&L00c1d,
            [0xc2a] = &&L00c2a,
            [0xc35] = &&L00c35,
            [0xc3c] = &&L00c3c,
            [0xc3f] = &&L00c3f,
            [0xc4c] = &&L00c4c,
            [0xc57] = &&L00c57,
            [0xc67] = &&L00c67,
            [0xc71] = &&L00c71,
            [0xc74] = &&L00c74,
            [0xc7e] = &&L00c7e,
            [0xc89] = &&L00c89,
            [0xc94] = &&L00c94,
            [0xc9b] = &&L00c9b,
            [0xca9] = &&L00ca9,
            [0xcb4] = &&L00cb4,
            [0xcbb] = &&L00cbb,
            [0xcc9] = &&L00cc9,
            [0xcd4] = &&L00cd4,
            [0xcdf] = &&L00cdf,
            [0xcea] = &&L00cea,
            [0xcf2] = &&L00cf2,
            [0xcfa] = &&L00cfa,
            [0xcff] = &&L00cff,
            [0xd07] = &&L00d07,
            [0xd0f] = &&L00d0f,
            [0xd17] = &&L00d17,
            [0xd1c] = &&L00d1c,
            [0xd24] = &&L00d24,
            [0xd2c] = &&L00d2c,
            [0xd34] = &&L00d34,
            [0xd39] = &&L00d39,
            [0xd41] = &&L00d41,
            [0xd49] = &&L00d49,
            [0xd51] = &&L00d51,
            [0xd56] = &&L00d56,
            [0xd5e] = &&L00d5e,
            [0xd61] = &&L00d61,
            [0xd67] = &&L00d67,
            [0xd74] = &&L00d74,
            [0xda9] = &&L00da9,
            [0xdb4] = &&L00db4,
            [0xdcb] = &&L00dcb,
            [0xdd6] = &&L00dd6,
            [0xded] = &&L00ded,
            [0xdf8] = &&L00df8,
            [0xe0f] = &&L00e0f,
            [0xe1a] = &&L00e1a,
            [0xe2a] = &&L00e2a,
            [0xe34] = &&L00e34,
            [0xe37] = &&L00e37,
            [0xe3e] = &&L00e3e,
            [0xe4c] = &&L00e4c,
            [0xe57] = &&L00e57,
            [0xe5e] = &&L00e5e,
            [0xe6c] = &&L00e6c,
            [0xe77] = &&L00e77,
            [0xe81] = &&L00e81,
            [0xe8c] = &&L00e8c,
            [0xe97] = &&L00e97,
            [0xe9a] = &&L00e9a,
            [0xe9f] = &&L00e9f,
            [0xea7] = &&L00ea7,
            [0xec2] = &&L00ec2,
            [0xeca] = &&L00eca,
            [0xed2] = &&L00ed2,
            [0xedc] = &&L00edc,
            [0xeeb] = &&L00eeb,
            [0xef0] = &&L00ef0,
            [0xefe] = &&L00efe,
            [0xf01] = &&L00f01,
            [0xf07] = &&L00f07,
            [0xf1c] = &&L00f1c,
            [0xf26] = &&L00f26,
            [0xf2a] = &&L00f2a,
            [0xf36] = &&L00f36,
            [0xf3a] = &&L00f3a,
            [0xf44] = &&L00f44,
            [0xf47] = &&L00f47,
            [0xf50] = &&L00f50,
            [0xf5b] = &&L00f5b,
            [0xf66] = &&L00f66,
            [0xf6b] = &&L00f6b,
            [0xf81] = &&L00f81,
            [0xf89] = &&L00f89,
            [0xf91] = &&L00f91,
            [0xf9b] = &&L00f9b,
            [0xfaa] = &&L00faa,
            [0xfaf] = &&L00faf,
            [0xfbd] = &&L00fbd,
            [0xfc0] = &&L00fc0,
            [0xfc6] = &&L00fc6,
            [0xfce] = &&L00fce,
            [0xfd9] = &&L00fd9,
            [0xfee] = &&L00fee,
            [0x1005] = &&L01005,
            [0x101a] = &&L0101a,
            [0x101e] = &&L0101e,
            [0x102a] = &&L0102a,
            [0x102d] = &&L0102d,
            [0x1031] = &&L01031,
            [0x103b] = &&L0103b,
            [0x103e] = &&L0103e,
            [0x1047] = &&L01047,
            [0x1051] = &&L01051,
            [0x105c] = &&L0105c,
            [0x1066] = &&L01066,
            [0x1071] = &&L01071,
            [0x107c] = &&L0107c,
            [0x1086] = &&L01086,
            [0x1091] = &&L01091,
            [0x109c] = &&L0109c,
            [0x10a6] = &&L010a6,
            [0x10b1] = &&L010b1,
            [0x10bc] = &&L010bc,
            [0x10c1] = &&L010c1,
            [0x10d7] = &&L010d7,
            [0x10df] = &&L010df,
            [0x10e7] = &&L010e7,
            [0x10f1] = &&L010f1,
            [0x1100] = &&L01100,
            [0x1105] = &&L01105,
            [0x1113] = &&L01113,
            [0x1116] = &&L01116,
            [0x111c] = &&L0111c,
            [0x112f] = &&L0112f,
            [0x1133] = &&L01133,
            [0x113f] = &&L0113f,
            [0x1143] = &&L01143,
            [0x114d] = &&L0114d,
            [0x1156] = &&L01156,
            [0x1160] = &&L01160,
            [0x116b] = &&L0116b,
            [0x116e] = &&L0116e,
            [0x1173] = &&L01173,
            [0x1179] = &&L01179,
            [0x1184] = &&L01184,
            [0x118f] = &&L0118f,
            [0x1193] = &&L01193,
            [0x119e] = &&L0119e,
            [0x11a9] = &&L011a9,
            [0x11b3] = &&L011b3,
            [0x11bd] = &&L011bd,
            [0x11c7] = &&L011c7,
            [0x11cd] = &&L011cd,
            [0x11d8] = &&L011d8,
            [0x11e5] = &&L011e5,
            [0x11ec] = &&L011ec,
            [0x11f2] = &&L011f2,
            [0x11f8] = &&L011f8,
            [0x1203] = &&L01203,
            [0x1213] = &&L01213,
            [0x121e] = &&L0121e,
            [0x1229] = &&L01229,
            [0x1234] = &&L01234,
            [0x123f] = &&L0123f,
            [0x124d] = &&L0124d,
            [0x125e] = &&L0125e,
            [0x126f] = &&L0126f,
            [0x127f] = &&L0127f,
            [0x1290] = &&L01290,
            [0x12a1] = &&L012a1,
            [0x12a9] = &&L012a9,
            [0x12b1] = &&L012b1,
            [0x12c2] = &&L012c2,
            [0x12d2] = &&L012d2,
            [0x12dd] = &&L012dd,
            [0x12e8] = &&L012e8,
            [0x12f3] = &&L012f3,
            [0x12fe] = &&L012fe,
            [0x1309] = &&L01309,
            [0x1314] = &&L01314,
            [0x131f] = &&L0131f,
            [0x132a] = &&L0132a,
            [0x1335] = &&L01335,
            [0x1340] = &&L01340,
            [0x134b] = &&L0134b,
            [0x1356] = &&L01356,
            [0x1363] = &&L01363,
            [0x1369] = &&L01369,
            [0x137c] = &&L0137c,
            [0x138b] = &&L0138b,
            [0x1394] = &&L01394,
            [0x1396] = &&L01396,
            [0x13a0] = &&L013a0,
            [0x13a8] = &&L013a8,
            [0x13b9] = &&L013b9,
            [0x13c4] = &&L013c4,
            [0x13c8] = &&L013c8,
            [0x13d2] = &&L013d2,
            [0x1451] = &&L01451,
            [0x1459] = &&L01459,
            [0x145e] = &&L0145e,
            [0x146f] = &&L0146f,
            [0x1471] = &&L01471,
            [0x147c] = &&L0147c,
            [0x1487] = &&L01487,
            [0x148e] = &&L0148e,
            [0x1496] = &&L01496,
            [0x149e] = &&L0149e,
            [0x14a3] = &&L014a3,
            [0x14ab] = &&L014ab,
            [0x14b0] = &&L014b0,
            [0x14b8] = &&L014b8,
            [0x14bd] = &&L014bd,
            [0x14c5] = &&L014c5,
            [0x14ca] = &&L014ca,
            [0x14d2] = &&L014d2,
            [0x14d7] = &&L014d7,
            [0x14df] = &&L014df,
            [0x14e4] = &&L014e4,
            [0x14ec] = &&L014ec,
            [0x14f1] = &&L014f1,
            [0x14f9] = &&L014f9,
            [0x14fe] = &&L014fe,
            [0x1506] = &&L01506,
            [0x150b] = &&L0150b,
            [0x1513] = &&L01513,
            [0x1518] = &&L01518,
            [0x1520] = &&L01520,
            [0x1525] = &&L01525,
            [0x152d] = &&L0152d,
            [0x1532] = &&L01532,
            [0x153a] = &&L0153a,
            [0x153f] = &&L0153f,
            [0x1547] = &&L01547,
            [0x154c] = &&L0154c,
            [0x1554] = &&L01554,
            [0x1559] = &&L01559,
            [0x1561] = &&L01561,
            [0x1569] = &&L01569,
            [0x1571] = &&L01571,
            [0x1576] = &&L01576,
            [0x157e] = &&L0157e,
            [0x1583] = &&L01583,
            [0x158d] = &&L0158d,
            [0x1593] = &&L01593,
            [0x159a] = &&L0159a,
            [0x15a1] = &&L015a1,
            [0x15a9] = &&L015a9,
            [0x15ae] = &&L015ae,
            [0x15df] = &&L015df,
            [0x15e4] = &&L015e4,
            [0x15e6] = &&L015e6,
            [0x15ea] = &&L015ea,
            [0x162a] = &&L0162a,
            [0x162f] = &&L0162f,
            [0x1639] = &&L01639,
            [0x1646] = &&L01646,
            [0x1653] = &&L01653,
            [0x165a] = &&L0165a,
            [0x16fd] = &&L016fd,
            [0x1700] = &&L01700,
            [0x1712] = &&L01712,
            [0x171c] = &&L0171c,
            [0x1735] = &&L01735,
            [0x173a] = &&L0173a,
            [0x1756] = &&L01756,
            [0x176d] = &&L0176d,
            [0x1770] = &&L01770,
            [0x1780] = &&L01780,
            [0x1794] = &&L01794,
            [0x181a] = &&L0181a,
            [0x182e] = &&L0182e,
            [0x1831] = &&L01831,
            [0x1843] = &&L01843,
            [0x1849] = &&L01849,
            [0x184e] = &&L0184e,
            [0x1859] = &&L01859,
            [0x185e] = &&L0185e,
            [0x185f] = &&L0185f,
            [0x1867] = &&L01867,
            [0x1874] = &&L01874,
            [0x1877] = &&L01877,
            [0x188a] = &&L0188a,
            [0x1892] = &&L01892,
            [0x1899] = &&L01899,
            [0x18a5] = &&L018a5,
            [0x18a8] = &&L018a8,
            [0x18b2] = &&L018b2,
            [0x18d9] = &&L018d9,
            [0x18da] = &&L018da,
            [0x18dd] = &&L018dd,
            [0x18f4] = &&L018f4,
            [0x18ff] = &&L018ff,
            [0x191d] = &&L0191d,
            [0x1923] = &&L01923,
            [0x1924] = &&L01924,
            [0x1929] = &&L01929,
            [0x192d] = &&L0192d,
            [0x1934] = &&L01934,
            [0x1935] = &&L01935,
            [0x193d] = &&L0193d,
            [0x193f] = &&L0193f,
            [0x194a] = &&L0194a,
            [0x194d] = &&L0194d,
            [0x1952] = &&L01952,
            [0x1957] = &&L01957,
            [0x1966] = &&L01966,
            [0x1969] = &&L01969,
            [0x196c] = &&L0196c,
            [0x1983] = &&L01983,
            [0x1988] = &&L01988,
            [0x198b] = &&L0198b,
            [0x198e] = &&L0198e,
            [0x1990] = &&L01990,
            [0x1999] = &&L01999,
            [0x19a2] = &&L019a2,
            [0x19b0] = &&L019b0,
            [0x19b1] = &&L019b1,
            [0x19b9] = &&L019b9,
            [0x19bd] = &&L019bd,
            [0x19bf] = &&L019bf,
            [0x19c3] = &&L019c3,
            [0x19c8] = &&L019c8,
            [0x19d1] = &&L019d1,
            [0x19e2] = &&L019e2,
            [0x19e9] = &&L019e9,
            [0x1a44] = &&L01a44,
            [0x1a48] = &&L01a48,
            [0x1a4f] = &&L01a4f,
            [0x1a53] = &&L01a53,
            [0x1a5f] = &&L01a5f,
            [0x1a65] = &&L01a65,
            [0x1a69] = &&L01a69,
            [0x1a79] = &&L01a79,
            [0x1a7e] = &&L01a7e,
            [0x1a80] = &&L01a80,
            [0x1a85] = &&L01a85,
            [0x1a87] = &&L01a87,
            [0x1a88] = &&L01a88,
            [0x1a89] = &&L01a89,
            [0x1a8a] = &&L01a8a,
            [0x1a8c] = &&L01a8c,
            [0x1a8e] = &&L01a8e,
            [0x1a8f] = &&L01a8f,
            [0x1a90] = &&L01a90,
            [0x1a91] = &&L01a91,
            [0x1a92] = &&L01a92,
            [0x1a95] = &&L01a95,
            [0x1a97] = &&L01a97,
            [0x1aa6] = &&L01aa6,
            [0x1aad] = &&L01aad,
            [0x1ab2] = &&L01ab2,
            [0x1ab4] = &&L01ab4,
            [0x1abb] = &&L01abb,
            [0x1ac0] = &&L01ac0,
            [0x1ac5] = &&L01ac5,
            [0x1afc] = &&L01afc,
            [0x1b0a] = &&L01b0a,
            [0x1b0e] = &&L01b0e,
            [0x1b12] = &&L01b12,
            [0x1b16] = &&L01b16,
            [0x1b1a] = &&L01b1a,
            [0x1b1e] = &&L01b1e,
            [0x1b21] = &&L01b21,
            [0x1b29] = &&L01b29,
            [0x1b2b] = &&L01b2b,
            [0x1b38] = &&L01b38,
            [0x1b4b] = &&L01b4b,
            [0x1b4d] = &&L01b4d,
            [0x1b50] = &&L01b50,
            [0x1b5a] = &&L01b5a,
            [0x1b73] = &&L01b73,
            [0x1b7a] = &&L01b7a,
            [0x1b7c] = &&L01b7c,
            [0x1b80] = &&L01b80,
            [0x1b8d] = &&L01b8d,
            [0x1bd7] = &&L01bd7,
            [0x1bda] = &&L01bda,
            [0x1c18] = &&L01c18,
            [0x1c19] = &&L01c19,
            [0x1c1c] = &&L01c1c,
            [0x1c23] = &&L01c23,
            [0x1c27] = &&L01c27,
            [0x1c33] = &&L01c33,
            [0x1c3e] = &&L01c3e,
            [0x1c43] = &&L01c43,
            [0x1c48] = &&L01c48,
            [0x1c4e] = &&L01c4e,
            [0x1c53] = &&L01c53,
            [0x1c58] = &&L01c58,
            [0x1c5d] = &&L01c5d,
            [0x1c64] = &&L01c64,
            [0x1c69] = &&L01c69,
            [0x1c6b] = &&L01c6b,
            [0x1c8e] = &&L01c8e,
            [0x1c98] = &&L01c98,
            [0x1c9b] = &&L01c9b,
            [0x1caa] = &&L01caa,
            [0x1cab] = &&L01cab,
            [0x1cac] = &&L01cac,
            [0x1cb7] = &&L01cb7,
            [0x1cbb] = &&L01cbb,
            [0x1cbd] = &&L01cbd,
            [0x1cc2] = &&L01cc2,
            [0x1cc4] = &&L01cc4,
            [0x1cc9] = &&L01cc9,
            [0x1ccb] = &&L01ccb,
            [0x1cd1] = &&L01cd1,
            [0x1cd8] = &&L01cd8,
            [0x1cee] = &&L01cee,
            [0x1cf5] = &&L01cf5,
            [0x1cf6] = &&L01cf6,
            [0x1cf9] = &&L01cf9,
            [0x1cfe] = &&L01cfe,
            [0x1d03] = &&L01d03,
            [0x1d05] = &&L01d05,
            [0x1d12] = &&L01d12,
            [0x1d19] = &&L01d19,
            [0x1d26] = &&L01d26,
            [0x1d2d] = &&L01d2d,
            [0x1d39] = &&L01d39,
            [0x1d44] = &&L01d44,
            [0x1d4d] = &&L01d4d,
            [0x1d4f] = &&L01d4f,
            [0x1d5f] = &&L01d5f,
            [0x1d61] = &&L01d61,
            [0x1d74] = &&L01d74,
            [0x1d77] = &&L01d77,
            [0x1d7a] = &&L01d7a,
            [0x1d7d] = &&L01d7d,
            [0x1d80] = &&L01d80,
            [0x1d85] = &&L01d85,
            [0x1d92] = &&L01d92,
            [0x1d94] = &&L01d94,
            [0x1d98] = &&L01d98,
            [0x1db0] = &&L01db0,
            [0x1dd0] = &&L01dd0,
            [0x1ddf] = &&L01ddf,
            [0x1df0] = &&L01df0,
            [0x1e0d] = &&L01e0d,
            [0x1e2a] = &&L01e2a,
            [0x1e7c] = &&L01e7c,
            [0x1e7f] = &&L01e7f,
            [0x1e92] = &&L01e92,
            [0x1ea5] = &&L01ea5,
            [0x1eb4] = &&L01eb4,
            [0x1f3a] = &&L01f3a,
            [0x1f4d] = &&L01f4d,
            [0x1f54] = &&L01f54,
            [0x1f63] = &&L01f63,
            [0x1f66] = &&L01f66,
            [0x1f72] = &&L01f72,
            [0x1f96] = &&L01f96,
            [0x1fae] = &&L01fae,
            [0x1fbe] = &&L01fbe,
            [0x1fd3] = &&L01fd3,
            [0x1fd9] = &&L01fd9,
            [0x1fe4] = &&L01fe4,
            [0x1feb] = &&L01feb,
            [0x2009] = &&L02009,
            [0x2018] = &&L02018,
            [0x201d] = &&L0201d,
            [0x2027] = &&L02027,
            [0x206c] = &&L0206c,
            [0x2071] = &&L02071,
            [0x2078] = &&L02078,
            [0x2081] = &&L02081,
            [0x2089] = &&L02089,
            [0x208d] = &&L0208d,
            [0x20ac] = &&L020ac,
            [0x20be] = &&L020be,
            [0x20c0] = &&L020c0,
            [0x20c8] = &&L020c8,
            [0x20d0] = &&L020d0,
            [0x20d3] = &&L020d3,
            [0x20d7] = &&L020d7,
            [0x2141] = &&L02141,
            [0x2176] = &&L02176,
            [0x217c] = &&L0217c,
            [0x2180] = &&L02180,
            [0x2181] = &&L02181,
            [0x2184] = &&L02184,
            [0x2186] = &&L02186,
            [0x2187] = &&L02187,
            [0x2188] = &&L02188,
            [0x218a] = &&L0218a,
            [0x218c] = &&L0218c,
            [0x218f] = &&L0218f,
            [0x2190] = &&L02190,
            [0x2191] = &&L02191,
            [0x2193] = &&L02193,
            [0x2196] = &&L02196,
            [0x2197] = &&L02197,
            [0x2198] = &&L02198,
            [0x219a] = &&L0219a,
            [0x219c] = &&L0219c,
            [0x219d] = &&L0219d,
            [0x219e] = &&L0219e,
            [0x21a0] = &&L021a0,
            [0x21a3] = &&L021a3,
            [0x21a5] = &&L021a5,
            [0x21ae] = &&L021ae,
            [0x21af] = &&L021af,
            [0x21b0] = &&L021b0,
            [0x21b1] = &&L021b1,
            [0x21ec] = &&L021ec,
            [0x21ed] = &&L021ed,
            [0x21ee] = &&L021ee,
            [0x21ef] = &&L021ef,
            [0x21f2] = &&L021f2,
            [0x21f4] = &&L021f4,
            [0x21f5] = &&L021f5,
            [0x21f8] = &&L021f8,
            [0x21fa] = &&L021fa,
            [0x21fc] = &&L021fc,
            [0x21fe] = &&L021fe,
            [0x2200] = &&L02200,
            [0x2202] = &&L02202,
            [0x2203] = &&L02203,
            [0x2204] = &&L02204,
            [0x2206] = &&L02206,
            [0x2208] = &&L02208,
            [0x2209] = &&L02209,
            [0x220b] = &&L0220b,
            [0x220c] = &&L0220c,
            [0x220d] = &&L0220d,
            [0x2210] = &&L02210,
            [0x2211] = &&L02211,
            [0x2214] = &&L02214,
            [0x2215] = &&L02215,
            [0x2216] = &&L02216,
            [0x2217] = &&L02217,
            [0x2222] = &&L02222,
            [0x2231] = &&L02231,
            [0x2240] = &&L02240,
            [0x2245] = &&L02245,
            [0x224d] = &&L0224d,
            [0x2252] = &&L02252,
            [0x225e] = &&L0225e,
            [0x2262] = &&L02262,
            [0x2268] = &&L02268,
            [0x2272] = &&L02272,
            [0x227e] = &&L0227e,
            [0x2283] = &&L02283,
            [0x2297] = &&L02297,
            [0x229c] = &&L0229c,
            [0x22a0] = &&L022a0,
            [0x22ac] = &&L022ac,
            [0x22b0] = &&L022b0,
            [0x2505] = &&L02505,
            [0x253b] = &&L0253b,
            [0x253e] = &&L0253e,
            [0x2541] = &&L02541,
            [0x25bb] = &&L025bb,
            [0x25bf] = &&L025bf,
            [0x25c7] = &&L025c7,
            [0x25d2] = &&L025d2,
            [0x25d8] = &&L025d8,
            [0x25db] = &&L025db,
            [0x25e1] = &&L025e1,
            [0x25e5] = &&L025e5,
            [0x25ef] = &&L025ef,
            [0x25f4] = &&L025f4,
            [0x25f9] = &&L025f9,
            [0x25fb] = &&L025fb,
            [0x2601] = &&L02601,
            [0x2603] = &&L02603,
            [0x260a] = &&L0260a,
            [0x260c] = &&L0260c,
            [0x260d] = &&L0260d,
            [0x26fe] = &&L026fe,
            [0x2749] = &&L02749,
            [0x2758] = &&L02758,
            [0x275b] = &&L0275b,
            [0x2764] = &&L02764,
            [0x2769] = &&L02769,
            [0x276c] = &&L0276c,
            [0x276f] = &&L0276f,
            [0x2773] = &&L02773,
            [0x2777] = &&L02777,
            [0x2787] = &&L02787,
            [0x278e] = &&L0278e,
            [0x2791] = &&L02791,
            [0x27a3] = &&L027a3,
            [0x27aa] = &&L027aa,
            [0x27af] = &&L027af,
            [0x27b4] = &&L027b4,
            [0x27b7] = &&L027b7,
            [0x27bc] = &&L027bc,
            [0x27c1] = &&L027c1,
            [0x27c4] = &&L027c4,
            [0x27e7] = &&L027e7,
            [0x27ec] = &&L027ec,
            [0x2833] = &&L02833,
            [0x2836] = &&L02836,
            [0x284f] = &&L0284f,
            [0x2852] = &&L02852,
            [0x285a] = &&L0285a,
            [0x285d] = &&L0285d,
            [0x286a] = &&L0286a,
            [0x287f] = &&L0287f,
            [0x2881] = &&L02881,
            [0x2883] = &&L02883,
            [0x2887] = &&L02887,
            [0x288c] = &&L0288c,
            [0x2895] = &&L02895,
            [0x28a0] = &&L028a0,
            [0x28b7] = &&L028b7,
            [0x28e2] = &&L028e2,
            [0x28e5] = &&L028e5,
            [0x28ed] = &&L028ed,
            [0x28f3] = &&L028f3,
            [0x28fb] = &&L028fb,
            [0x28ff] = &&L028ff,
            [0x2905] = &&L02905,
            [0x2924] = &&L02924,
            [0x2928] = &&L02928,
            [0x292d] = &&L0292d,
            [0x2933] = &&L02933,
            [0x2937] = &&L02937,
            [0x293c] = &&L0293c,
            [0x2946] = &&L02946,
            [0x2948] = &&L02948,
            [0x294c] = &&L0294c,
            [0x2952] = &&L02952,
            [0x2957] = &&L02957,
            [0x2959] = &&L02959,
            [0x295e] = &&L0295e,
            [0x296a] = &&L0296a,
            [0x2971] = &&L02971,
            [0x2974] = &&L02974,
            [0x2981] = &&L02981,
            [0x2987] = &&L02987,
            [0x2992] = &&L02992,
            [0x2995] = &&L02995,
            [0x299b] = &&L0299b,
            [0x299d] = &&L0299d,
            [0x29a4] = &&L029a4,
            [0x29b4] = &&L029b4,
            [0x29bb] = &&L029bb,
            [0x29c3] = &&L029c3,
            [0x29cd] = &&L029cd,
            [0x29d1] = &&L029d1,
            [0x29d4] = &&L029d4,
            [0x29f9] = &&L029f9,
            [0x29fc] = &&L029fc,
            [0x29fe] = &&L029fe,
            [0x2a01] = &&L02a01,
            [0x2a06] = &&L02a06,
            [0x2a15] = &&L02a15,
            [0x2a51] = &&L02a51,
            [0x2a55] = &&L02a55,
            [0x2a65] = &&L02a65,
            [0x2a69] = &&L02a69,
            [0x2a92] = &&L02a92,
            [0x2a97] = &&L02a97,
            [0x2a99] = &&L02a99,
            [0x2a9e] = &&L02a9e,
            [0x2a9f] = &&L02a9f,
            [0x2aa7] = &&L02aa7,
            [0x2aad] = &&L02aad,
            [0x2aae] = &&L02aae,
            [0x2ab1] = &&L02ab1,
            [0x2ab3] = &&L02ab3,
            [0x2ab6] = &&L02ab6,
            [0x2ab8] = &&L02ab8,
            [0x2ac5] = &&L02ac5,
            [0x2aca] = &&L02aca,
            [0x2ace] = &&L02ace,
            [0x2ad0] = &&L02ad0,
            [0x2ad2] = &&L02ad2,
            [0x2ad3] = &&L02ad3,
            [0x2ad4] = &&L02ad4,
            [0x2ad7] = &&L02ad7,
            [0x2ada] = &&L02ada,
            [0x2adc] = &&L02adc,
            [0x2ade] = &&L02ade,
            [0x2ae0] = &&L02ae0,
            [0x2ae1] = &&L02ae1,
            [0x2ae2] = &&L02ae2,
            [0x2ae3] = &&L02ae3,
            [0x2ae6] = &&L02ae6,
            [0x2b84] = &&L02b84,
            [0x2b90] = &&L02b90,
            [0x2b92] = &&L02b92,
            [0x2b9b] = &&L02b9b,
            [0x2b9d] = &&L02b9d,
            [0x2ba5] = &&L02ba5,
            [0x2bab] = &&L02bab,
            [0x2bae] = &&L02bae,
            [0x2bb0] = &&L02bb0,
            [0x2bb4] = &&L02bb4,
            [0x2bb7] = &&L02bb7,
            [0x2bbc] = &&L02bbc,
            [0x2c36] = &&L02c36,
            [0x2c3a] = &&L02c3a,
            [0x2c3c] = &&L02c3c,
            [0x2c41] = &&L02c41,
            [0x2c47] = &&L02c47,
            [0x2c49] = &&L02c49,
            [0x2c4c] = &&L02c4c,
            [0x2c52] = &&L02c52,
            [0x2c54] = &&L02c54,
            [0x2c5f] = &&L02c5f,
            [0x2c6e] = &&L02c6e,
            [0x2c70] = &&L02c70,
            [0x2c7f] = &&L02c7f,
            [0x2c81] = &&L02c81,
            [0x2c8e] = &&L02c8e,
            [0x2ca8] = &&L02ca8,
            [0x2cae] = &&L02cae,
            [0x2cb9] = &&L02cb9,
            [0x2cbe] = &&L02cbe,
            [0x2cce] = &&L02cce,
            [0x2cd3] = &&L02cd3,
            [0x2cd6] = &&L02cd6,
            [0x2cd8] = &&L02cd8,
            [0x2cda] = &&L02cda,
            [0x2cf1] = &&L02cf1,
            [0x2cf8] = &&L02cf8,
            [0x2cfd] = &&L02cfd,
            [0x2d00] = &&L02d00,
            [0x2d08] = &&L02d08,
            [0x2d0d] = &&L02d0d,
            [0x2d14] = &&L02d14,
            [0x2d18] = &&L02d18,
            [0x2d1c] = &&L02d1c,
            [0x2d1f] = &&L02d1f,
            [0x2d23] = &&L02d23,
            [0x2d27] = &&L02d27,
            [0x2d29] = &&L02d29,
            [0x2d2e] = &&L02d2e,
            [0x2d35] = &&L02d35,
            [0x2d3c] = &&L02d3c,
            [0x2d44] = &&L02d44,
            [0x2d46] = &&L02d46,
            [0x2d47] = &&L02d47,
            [0x2d52] = &&L02d52,
            [0x2e12] = &&L02e12,
            [0x2e15] = &&L02e15,
            [0x2e27] = &&L02e27,
            [0x2e2c] = &&L02e2c,
            [0x2e39] = &&L02e39,
            [0x2e44] = &&L02e44,
            [0x2e49] = &&L02e49,
            [0x2e54] = &&L02e54,
            [0x2e88] = &&L02e88,
            [0x2e8e] = &&L02e8e,
            [0x2e92] = &&L02e92,
            [0x2e97] = &&L02e97,
            [0x2ea4] = &&L02ea4,
            [0x2eb1] = &&L02eb1,
            [0x2eb3] = &&L02eb3,
            [0x2eb4] = &&L02eb4,
            [0x2eb8] = &&L02eb8,
            [0x2ebf] = &&L02ebf,
            [0x2eda] = &&L02eda,
            [0x2ef2] = &&L02ef2,
            [0x2ef5] = &&L02ef5,
            [0x2ef8] = &&L02ef8,
            [0x2efb] = &&L02efb,
            [0x2efe] = &&L02efe,
            [0x2f01] = &&L02f01,
            [0x2f0e] = &&L02f0e,
            [0x2f10] = &&L02f10,
            [0x2f19] = &&L02f19,
            [0x2f1b] = &&L02f1b,
            [0x2f24] = &&L02f24,
            [0x2f39] = &&L02f39,
            [0x2f41] = &&L02f41,
            [0x2f4d] = &&L02f4d,
            [0x2f51] = &&L02f51,
            [0x2f54] = &&L02f54,
            [0x2f58] = &&L02f58,
            [0x2f5c] = &&L02f5c,
            [0x2f5f] = &&L02f5f,
            [0x2f62] = &&L02f62,
            [0x2f65] = &&L02f65,
            [0x2f68] = &&L02f68,
            [0x2f6e] = &&L02f6e,
            [0x2f71] = &&L02f71,
            [0x2f78] = &&L02f78,
            [0x2f7a] = &&L02f7a,
            [0x2f7c] = &&L02f7c,
            [0x2f8a] = &&L02f8a,
            [0x2f8c] = &&L02f8c,
            [0x2f8d] = &&L02f8d,
            [0x2f8e] = &&L02f8e,
            [0x2f90] = &&L02f90,
            [0x2f95] = &&L02f95,
            [0x2f96] = &&L02f96,
            [0x2f99] = &&L02f99,
            [0x2f9c] = &&L02f9c,
            [0x2f9d] = &&L02f9d,
            [0x2f9e] = &&L02f9e,
            [0x2fa0] = &&L02fa0,
            [0x2fb3] = &&L02fb3,
            [0x2fb6] = &&L02fb6,
            [0x2fb9] = &&L02fb9,
            [0x2fbc] = &&L02fbc,
            [0x2fbf] = &&L02fbf,
            [0x3041] = &&L03041,
            [0x3044] = &&L03044,
            [0x304c] = &&L0304c,
            [0x304d] = &&L0304d,
            [0x3050] = &&L03050,
            [0x3052] = &&L03052,
            [0x3055] = &&L03055,
            [0x3057] = &&L03057,
            [0x305a] = &&L0305a,
            [0x305d] = &&L0305d,
            [0x3080] = &&L03080,
            [0x3083] = &&L03083,
            [0x3094] = &&L03094,
            [0x30c0] = &&L030c0,
            [0x310c] = &&L0310c,
            [0x3142] = &&L03142,
            [0x3144] = &&L03144,
            [0x3149] = &&L03149,
            [0x314d] = &&L0314d,
            [0x3152] = &&L03152,
            [0x3157] = &&L03157,
            [0x316c] = &&L0316c,
            [0x316e] = &&L0316e,
            [0x3173] = &&L03173,
            [0x3197] = &&L03197,
            [0x319f] = &&L0319f,
            [0x31a1] = &&L031a1,
            [0x31a5] = &&L031a5,
            [0x31a9] = &&L031a9,
            [0x31ad] = &&L031ad,
            [0x31b0] = &&L031b0,
            [0x31b4] = &&L031b4,
            [0x31c1] = &&L031c1,
            [0x31d0] = &&L031d0,
            [0x31d2] = &&L031d2,
            [0x31d5] = &&L031d5,
            [0x31da] = &&L031da,
            [0x31de] = &&L031de,
            [0x31e2] = &&L031e2,
            [0x31eb] = &&L031eb,
            [0x3214] = &&L03214,
            [0x3219] = &&L03219,
            [0x321b] = &&L0321b,
            [0x3230] = &&L03230,
            [0x3233] = &&L03233,
            [0x3239] = &&L03239,
            [0x3240] = &&L03240,
            [0x324e] = &&L0324e,
            [0x325a] = &&L0325a,
            [0x325e] = &&L0325e,
            [0x326c] = &&L0326c,
            [0x3274] = &&L03274,
            [0x3277] = &&L03277,
            [0x327d] = &&L0327d,
            [0x3283] = &&L03283,
            [0x3289] = &&L03289,
            [0x328f] = &&L0328f,
            [0x3295] = &&L03295,
            [0x32c6] = &&L032c6,
            [0x32c9] = &&L032c9,
            [0x32cd] = &&L032cd,
            [0x32d3] = &&L032d3,
            [0x32d5] = &&L032d5,
            [0x32da] = &&L032da,
            [0x32e7] = &&L032e7,
            [0x32ec] = &&L032ec,
            [0x330c] = &&L0330c,
            [0x330e] = &&L0330e,
            [0x3312] = &&L03312,
            [0x331a] = &&L0331a,
            [0x331e] = &&L0331e,
            [0x3322] = &&L03322,
            [0x3325] = &&L03325,
            [0x332d] = &&L0332d,
            [0x3334] = &&L03334,
            [0x3336] = &&L03336,
            [0x3339] = &&L03339,
            [0x333b] = &&L0333b,
            [0x333e] = &&L0333e,
            [0x3340] = &&L03340,
            [0x3343] = &&L03343,
            [0x3345] = &&L03345,
            [0x3348] = &&L03348,
            [0x334e] = &&L0334e,
            [0x3353] = &&L03353,
            [0x335b] = &&L0335b,
            [0x3368] = &&L03368,
            [0x336e] = &&L0336e,
            [0x337a] = &&L0337a,
            [0x3383] = &&L03383,
            [0x3385] = &&L03385,
            [0x3389] = &&L03389,
            [0x338b] = &&L0338b,
            [0x338f] = &&L0338f,
            [0x339f] = &&L0339f,
            [0x33af] = &&L033af,
            [0x33b9] = &&L033b9,
            [0x33bc] = &&L033bc,
            [0x33c5] = &&L033c5,
            [0x33dd] = &&L033dd,
            [0x33e1] = &&L033e1,
            [0x33e2] = &&L033e2,
            [0x33ea] = &&L033ea,
            [0x33f8] = &&L033f8,
            [0x3414] = &&L03414,
            [0x341c] = &&L0341c,
            [0x3433] = &&L03433,
            [0x343b] = &&L0343b,
            [0x343e] = &&L0343e,
            [0x344e] = &&L0344e,
            [0x3457] = &&L03457,
            [0x3467] = &&L03467,
            [0x3474] = &&L03474,
            [0x3477] = &&L03477,
            [0x3486] = &&L03486,
            [0x348d] = &&L0348d,
            [0x3496] = &&L03496,
            [0x349b] = &&L0349b,
            [0x34a8] = &&L034a8,
            [0x34b0] = &&L034b0,
            [0x34bb] = &&L034bb,
            [0x34c3] = &&L034c3,
            [0x34e1] = &&L034e1,
            [0x34ef] = &&L034ef,
            [0x34f2] = &&L034f2,
            [0x3511] = &&L03511,
            [0x351b] = &&L0351b,
            [0x3525] = &&L03525,
            [0x352a] = &&L0352a,
            [0x3535] = &&L03535,
            [0x3543] = &&L03543,
            [0x3551] = &&L03551,
            [0x3567] = &&L03567,
            [0x356d] = &&L0356d,
            [0x357b] = &&L0357b,
            [0x3583] = &&L03583,
            [0x358a] = &&L0358a,
            [0x3593] = &&L03593,
            [0x35a2] = &&L035a2,
            [0x35b2] = &&L035b2,
            [0x35ba] = &&L035ba,
            [0x35c2] = &&L035c2,
            [0x35c4] = &&L035c4,
            [0x35da] = &&L035da,
            [0x35e2] = &&L035e2,
            [0x35e7] = &&L035e7,
            [0x35eb] = &&L035eb,
            [0x35ee] = &&L035ee,
            [0x3614] = &&L03614,
            [0x3616] = &&L03616,
            [0x361f] = &&L0361f,
            [0x3621] = &&L03621,
            [0x3628] = &&L03628,
            [0x362a] = &&L0362a,
            [0x3635] = &&L03635,
            [0x3642] = &&L03642,
            [0x3649] = &&L03649,
            [0x364d] = &&L0364d,
            [0x3650] = &&L03650,
            [0x3652] = &&L03652,
            [0x3655] = &&L03655,
            [0x3658] = &&L03658,
            [0x365a] = &&L0365a,
            [0x365e] = &&L0365e,
            [0x3662] = &&L03662,
            [0x3671] = &&L03671,
            [0x3672] = &&L03672,
            [0x367c] = &&L0367c,
            [0x368d] = &&L0368d,
            [0x36ac] = &&L036ac,
            [0x36af] = &&L036af,
            [0x36b1] = &&L036b1,
            [0x36b4] = &&L036b4,
            [0x36b9] = &&L036b9,
            [0x36be] = &&L036be,
            [0x36c3] = &&L036c3,
            [0x36c5] = &&L036c5,
            [0x36c8] = &&L036c8,
            [0x36ca] = &&L036ca,
            [0x36d1] = &&L036d1,
            [0x36de] = &&L036de,
            [0x36f2] = &&L036f2,
            [0x3700] = &&L03700,
            [0x370d] = &&L0370d,
            [0x3710] = &&L03710,
            [0x3715] = &&L03715,
            [0x371c] = &&L0371c,
            [0x371e] = &&L0371e,
            [0x3722] = &&L03722,
            [0x3726] = &&L03726,
            [0x3728] = &&L03728,
            [0x372f] = &&L0372f,
            [0x3736] = &&L03736,
            [0x373d] = &&L0373d,
            [0x3740] = &&L03740,
            [0x3743] = &&L03743,
            [0x374a] = &&L0374a,
            [0x374d] = &&L0374d,
            [0x3750] = &&L03750,
            [0x3755] = &&L03755,
            [0x3760] = &&L03760,
            [0x376e] = &&L0376e,
            [0x3781] = &&L03781,
            [0x378c] = &&L0378c,
            [0x378f] = &&L0378f,
            [0x3793] = &&L03793,
            [0x379b] = &&L0379b,
            [0x379f] = &&L0379f,
            [0x37a3] = &&L037a3,
            [0x37a8] = &&L037a8,
            [0x37af] = &&L037af,
            [0x37b6] = &&L037b6,
            [0x37b8] = &&L037b8,
            [0x37b9] = &&L037b9,
            [0x37c1] = &&L037c1,
            [0x37c3] = &&L037c3,
            [0x37d1] = &&L037d1,
            [0x37e7] = &&L037e7,
            [0x37ee] = &&L037ee,
            [0x37f2] = &&L037f2,
            [0x3801] = &&L03801,
            [0x3808] = &&L03808,
            [0x380b] = &&L0380b,
            [0x380f] = &&L0380f,
            [0x3825] = &&L03825,
            [0x3828] = &&L03828,
            [0x3833] = &&L03833,
            [0x3837] = &&L03837,
            [0x3841] = &&L03841,
            [0x3857] = &&L03857,
            [0x3862] = &&L03862,
            [0x3865] = &&L03865,
            [0x3873] = &&L03873,
            [0x3877] = &&L03877,
            [0x387b] = &&L0387b,
            [0x3886] = &&L03886,
            [0x38ae] = &&L038ae,
            [0x38b1] = &&L038b1,
            [0x38b8] = &&L038b8,
            [0x38c2] = &&L038c2,
            [0x3906] = &&L03906,
            [0x390d] = &&L0390d,
            [0x3912] = &&L03912,
            [0x394f] = &&L0394f,
            [0x3956] = &&L03956,
            [0x396a] = &&L0396a,
            [0x3979] = &&L03979,
            [0x3984] = &&L03984,
            [0x398e] = &&L0398e,
            [0x398f] = &&L0398f,
            [0x399a] = &&L0399a,
            [0x39a7] = &&L039a7,
            [0x39b3] = &&L039b3,
            [0x39b8] = &&L039b8,
            [0x39c9] = &&L039c9,
            [0x39eb] = &&L039eb,
            [0x39f3] = &&L039f3,
            [0x3a00] = &&L03a00,
            [0x3a05] = &&L03a05,
            [0x3a3a] = &&L03a3a,
            [0x3a3e] = &&L03a3e,
            [0x3a40] = &&L03a40,
            [0x3a4d] = &&L03a4d,
            [0x3a52] = &&L03a52,
            [0x3a5f] = &&L03a5f,
            [0x3a61] = &&L03a61,
            [0x3a6b] = &&L03a6b,
            [0x3a72] = &&L03a72,
            [0x3a74] = &&L03a74,
            [0x3a76] = &&L03a76,
            [0x3a78] = &&L03a78,
            [0x3a7a] = &&L03a7a,
            [0x3a7e] = &&L03a7e,
            [0x3a85] = &&L03a85,
            [0x3a8b] = &&L03a8b,
            [0x3ae5] = &&L03ae5,
            [0x3b26] = &&L03b26,
            [0x3b7a] = &&L03b7a,
            [0x3b80] = &&L03b80,
            [0x3b87] = &&L03b87,
            [0x3b90] = &&L03b90,
            [0x3b92] = &&L03b92,
            [0x3b9b] = &&L03b9b,
            [0x3b9e] = &&L03b9e,
            [0x3bab] = &&L03bab,
            [0x3baf] = &&L03baf,
            [0x3bb2] = &&L03bb2,
            [0x3bb9] = &&L03bb9,
            [0x3bc2] = &&L03bc2,
            [0x3bc7] = &&L03bc7,
            [0x3bcc] = &&L03bcc,
            [0x3bcf] = &&L03bcf,
            [0x3bd2] = &&L03bd2,
            [0x3bdb] = &&L03bdb,
            [0x3bde] = &&L03bde,
            [0x3bf1] = &&L03bf1,
            [0x3c46] = &&L03c46,
            [0x3c5a] = &&L03c5a,
            [0x3c67] = &&L03c67,
            [0x3c70] = &&L03c70,
            [0x3c72] = &&L03c72,
            [0x3c75] = &&L03c75,
            [0x3c77] = &&L03c77,
            [0x3c7f] = &&L03c7f,
            [0x3c86] = &&L03c86,
            [0x3c8a] = &&L03c8a,
            [0x3c8f] = &&L03c8f,
            [0x3c9c] = &&L03c9c,
            [0x3ca7] = &&L03ca7,
            [0x3cac] = &&L03cac,
            [0x3caf] = &&L03caf,
            [0x3cb1] = &&L03cb1,
            [0x3cb4] = &&L03cb4,
            [0x3cba] = &&L03cba,
            [0x3cbc] = &&L03cbc,
            [0x3cbe] = &&L03cbe,
            [0x3cc2] = &&L03cc2,
            [0x3cc5] = &&L03cc5,
            [0x3cc7] = &&L03cc7,
            [0x3cc8] = &&L03cc8,
            [0x3cd0] = &&L03cd0,
            [0x3ce2] = &&L03ce2,
            [0x3ce6] = &&L03ce6,
            [0x3cec] = &&L03cec,
            [0x3cee] = &&L03cee,
            [0x3cf6] = &&L03cf6,
            [0x3cfa] = &&L03cfa,
            [0x3cfd] = &&L03cfd,
            [0x3d01] = &&L03d01,
            [0x3d05] = &&L03d05,
            [0x3d0c] = &&L03d0c,
            [0x3d0f] = &&L03d0f,
            [0x3d15] = &&L03d15,
            [0x3d19] = &&L03d19,
            [0x3d1d] = &&L03d1d,
            [0x3d21] = &&L03d21,
            [0x3d25] = &&L03d25,
            [0x3d33] = &&L03d33,
            [0x3d3a] = &&L03d3a,
            [0x3d3c] = &&L03d3c,
            [0x3d40] = &&L03d40,
            [0x3d47] = &&L03d47,
            [0x3d48] = &&L03d48,
            [0x3d7c] = &&L03d7c,
            [0x3d97] = &&L03d97,
            [0x3d9e] = &&L03d9e,
            [0x3da8] = &&L03da8,
            [0x3db3] = &&L03db3,
            [0x3db6] = &&L03db6,
            [0x3dbb] = &&L03dbb,
            [0x3dc2] = &&L03dc2,
            [0x3dc9] = &&L03dc9,
            [0x3dd4] = &&L03dd4,
            [0x3dd7] = &&L03dd7,
            [0x3dda] = &&L03dda,
            [0x3ddc] = &&L03ddc,
            [0x3ddf] = &&L03ddf,
            [0x3de2] = &&L03de2,
            [0x3de3] = &&L03de3,
            [0x3de6] = &&L03de6,
            [0x3de9] = &&L03de9,
            [0x3dea] = &&L03dea,
            [0x3df8] = &&L03df8,
            [0x3df9] = &&L03df9,
            [0x3dfe] = &&L03dfe,
            [0x3e04] = &&L03e04,
            [0x3e0c] = &&L03e0c,
            [0x3e0d] = &&L03e0d,
            [0x3e35] = &&L03e35,
            [0x3e43] = &&L03e43,
            [0x3e51] = &&L03e51,
            [0x3e54] = &&L03e54,
            [0x3e57] = &&L03e57,
            [0x3e59] = &&L03e59,
            [0x3e5f] = &&L03e5f,
            [0x3e61] = &&L03e61,
            [0x3e64] = &&L03e64,
            [0x3e68] = &&L03e68,
            [0x3e6d] = &&L03e6d,
            [0x3e89] = &&L03e89,
            [0x3e8c] = &&L03e8c,
            [0x3e92] = &&L03e92,
            [0x3e9e] = &&L03e9e,
            [0x3ea2] = &&L03ea2,
            [0x3eb2] = &&L03eb2,
            [0x3ebb] = &&L03ebb,
            [0x3ebe] = &&L03ebe,
            [0x3ec0] = &&L03ec0,
            [0x3ec2] = &&L03ec2,
            [0x3ec6] = &&L03ec6,
            [0x3ec9] = &&L03ec9,
            [0x3ecb] = &&L03ecb,
            [0x3ecd] = &&L03ecd,
            [0x3ecf] = &&L03ecf,
            [0x3ed4] = &&L03ed4,
            [0x3ed7] = &&L03ed7,
            [0x3ed9] = &&L03ed9,
            [0x3edb] = &&L03edb,
            [0x3ee5] = &&L03ee5,
            [0x3ee6] = &&L03ee6,
            [0x3ef2] = &&L03ef2,
            [0x3f04] = &&L03f04,
            [0x3f80] = &&L03f80,
            [0x3f88] = &&L03f88,
            [0x3f91] = &&L03f91,
            [0x3f93] = &&L03f93,
            [0x3f95] = &&L03f95,
            [0x3f97] = &&L03f97,
            [0x3f99] = &&L03f99,
            [0x3f9b] = &&L03f9b,
            [0x3fa0] = &&L03fa0,
            [0x3fa2] = &&L03fa2,
            [0x3faa] = &&L03faa,
            [0x3fad] = &&L03fad,
            [0x3fcc] = &&L03fcc,
            [0x3fce] = &&L03fce,
            [0x3fd1] = &&L03fd1,
            [0x3fd2] = &&L03fd2,
            [0x3fd3] = &&L03fd3,
            [0x3fd7] = &&L03fd7,
            [0x3ff6] = &&L03ff6,
            [0x4002] = &&L04002,
            [0x4009] = &&L04009,
            [0x400c] = &&L0400c,
            [0x400e] = &&L0400e,
            [0x4022] = &&L04022,
            [0x403e] = &&L0403e,
            [0x4042] = &&L04042,
            [0x404c] = &&L0404c,
            [0x404d] = &&L0404d,
            [0x4050] = &&L04050,
            [0x4052] = &&L04052,
            [0x4054] = &&L04054,
            [0x4056] = &&L04056,
            [0x4058] = &&L04058,
            [0x405a] = &&L0405a,
            [0x405c] = &&L0405c,
            [0x405e] = &&L0405e,
            [0x4060] = &&L04060,
            [0x4062] = &&L04062,
            [0x4065] = &&L04065,
            [0x4067] = &&L04067,
            [0x4068] = &&L04068,
            [0x406a] = &&L0406a,
            [0x406d] = &&L0406d,
            [0x4087] = &&L04087,
            [0x408d] = &&L0408d,
            [0x408f] = &&L0408f,
            [0x4093] = &&L04093,
            [0x4097] = &&L04097,
            [0x4098] = &&L04098,
            [0x4099] = &&L04099,
            [0x409c] = &&L0409c,
            [0x409e] = &&L0409e,
            [0x40a0] = &&L040a0,
            [0x40a2] = &&L040a2,
            [0x40a3] = &&L040a3,
            [0x40a5] = &&L040a5,
            [0x40a7] = &&L040a7,
            [0x40a9] = &&L040a9,
            [0x40ab] = &&L040ab,
            [0x40af] = &&L040af,
            [0x40b3] = &&L040b3,
            [0x40b6] = &&L040b6,
            [0x40b8] = &&L040b8,
            [0x40bc] = &&L040bc,
            [0x40c0] = &&L040c0,
            [0x40c4] = &&L040c4,
            [0x40c6] = &&L040c6,
            [0x40c8] = &&L040c8,
            [0x40c9] = &&L040c9,
            [0x40d3] = &&L040d3,
            [0x40d6] = &&L040d6,
            [0x40de] = &&L040de,
            [0x40e0] = &&L040e0,
            [0x40e6] = &&L040e6,
            [0x40f0] = &&L040f0,
            [0x40f1] = &&L040f1,
            [0x40f2] = &&L040f2,
            [0x40fa] = &&L040fa,
            [0x4100] = &&L04100,
            [0x4107] = &&L04107,
            [0x410f] = &&L0410f,
            [0x4116] = &&L04116,
            [0x411c] = &&L0411c,
            [0x4120] = &&L04120,
            [0x4138] = &&L04138,
            [0x413a] = &&L0413a,
            [0x413c] = &&L0413c,
            [0x4140] = &&L04140,
            [0x4141] = &&L04141,
            [0x4142] = &&L04142,
            [0x415d] = &&L0415d,
            [0x4164] = &&L04164,
            [0x4168] = &&L04168,
            [0x416a] = &&L0416a,
            [0x416d] = &&L0416d,
            [0x416f] = &&L0416f,
            [0x4172] = &&L04172,
            [0x4183] = &&L04183,
            [0x4189] = &&L04189,
            [0x418c] = &&L0418c,
            [0x418e] = &&L0418e,
            [0x4191] = &&L04191,
            [0x4194] = &&L04194,
            [0x4198] = &&L04198,
            [0x419b] = &&L0419b,
            [0x41a8] = &&L041a8,
            [0x41ab] = &&L041ab,
            [0x41ad] = &&L041ad,
            [0x41b1] = &&L041b1,
            [0x41b3] = &&L041b3,
            [0x41b6] = &&L041b6,
            [0x41be] = &&L041be,
            [0x41bf] = &&L041bf,
            [0x41c8] = &&L041c8,
            [0x41cb] = &&L041cb,
            [0x41d0] = &&L041d0,
            [0x41d3] = &&L041d3,
            [0x41d7] = &&L041d7,
            [0x41dc] = &&L041dc,
            [0x41df] = &&L041df,
            [0x41e3] = &&L041e3,
            [0x41e6] = &&L041e6,
            [0x41fa] = &&L041fa,
            [0x4207] = &&L04207,
            [0x421d] = &&L0421d,
            [0x4225] = &&L04225,
            [0x4227] = &&L04227,
            [0x4229] = &&L04229,
            [0x446a] = &&L0446a,
            [0x446b] = &&L0446b,
            [0x446c] = &&L0446c,
            [0x446d] = &&L0446d,
            [0x4470] = &&L04470,
            [0x4473] = &&L04473,
            [0x4475] = &&L04475,
            [0x4477] = &&L04477,
            [0x447a] = &&L0447a,
            [0x447e] = &&L0447e,
            [0x4480] = &&L04480,
            [0x4482] = &&L04482,
            [0x4483] = &&L04483,
            [0x4485] = &&L04485,
            [0x4487] = &&L04487,
            [0x448a] = &&L0448a,
            [0x448c] = &&L0448c,
            [0x448d] = &&L0448d,
            [0x448f] = &&L0448f,
            [0x4491] = &&L04491,
            [0x4493] = &&L04493,
            [0x4497] = &&L04497,
            [0x4499] = &&L04499,
            [0x449b] = &&L0449b,
            [0x449c] = &&L0449c,
            [0x449e] = &&L0449e,
            [0x44a0] = &&L044a0,
            [0x44a2] = &&L044a2,
            [0x44a3] = &&L044a3,
            [0x44a4] = &&L044a4,
            [0x44a5] = &&L044a5,
            [0x44b3] = &&L044b3,
            [0x44be] = &&L044be,
            [0x44c1] = &&L044c1,
            [0x44cb] = &&L044cb,
            [0x44d4] = &&L044d4,
            [0x44d6] = &&L044d6,
            [0x44d7] = &&L044d7,
            [0x44da] = &&L044da,
            [0x44dc] = &&L044dc,
            [0x44de] = &&L044de,
            [0x44e0] = &&L044e0,
            [0x44e3] = &&L044e3,
            [0x44e5] = &&L044e5,
            [0x44ec] = &&L044ec,
            [0x44ee] = &&L044ee,
            [0x44ef] = &&L044ef,
            [0x44f0] = &&L044f0,
            [0x44f3] = &&L044f3,
            [0x44f5] = &&L044f5,
            [0x44ff] = &&L044ff,
            [0x450c] = &&L0450c,
            [0x450f] = &&L0450f,
            [0x4515] = &&L04515,
            [0x4519] = &&L04519,
            [0x4522] = &&L04522,
            [0x4527] = &&L04527,
            [0x452d] = &&L0452d,
            [0x452f] = &&L0452f,
            [0x4538] = &&L04538,
            [0x453f] = &&L0453f,
            [0x454e] = &&L0454e,
            [0x455d] = &&L0455d,
            [0x4560] = &&L04560,
            [0x4563] = &&L04563,
            [0x4566] = &&L04566,
            [0x458e] = &&L0458e,
            [0x458f] = &&L0458f,
            [0x4591] = &&L04591,
            [0x4593] = &&L04593,
            [0x4598] = &&L04598,
            [0x459a] = &&L0459a,
            [0x459b] = &&L0459b,
            [0x459c] = &&L0459c,
            [0x459f] = &&L0459f,
            [0x45a3] = &&L045a3,
            [0x45a5] = &&L045a5,
            [0x45a9] = &&L045a9,
            [0x45ab] = &&L045ab,
            [0x45ae] = &&L045ae,
            [0x45b1] = &&L045b1,
            [0x45b3] = &&L045b3,
            [0x45b5] = &&L045b5,
            [0x45b6] = &&L045b6,
            [0x45b7] = &&L045b7,
            [0x45ba] = &&L045ba,
            [0x45bd] = &&L045bd,
            [0x45c1] = &&L045c1,
            [0x45c5] = &&L045c5,
            [0x45c7] = &&L045c7,
            [0x45cb] = &&L045cb,
            [0x45cc] = &&L045cc,
            [0x45e0] = &&L045e0,
            [0x45e9] = &&L045e9,
            [0x45f1] = &&L045f1,
            [0x45f3] = &&L045f3,
            [0x45f7] = &&L045f7,
            [0x4604] = &&L04604,
            [0x460e] = &&L0460e,
            [0x460f] = &&L0460f,
            [0x4612] = &&L04612,
            [0x4614] = &&L04614,
            [0x4617] = &&L04617,
            [0x4618] = &&L04618,
            [0x461a] = &&L0461a,
            [0x461e] = &&L0461e,
            [0x4620] = &&L04620,
            [0x4625] = &&L04625,
            [0x4626] = &&L04626,
            [0x4627] = &&L04627,
            [0x462a] = &&L0462a,
            [0x463a] = &&L0463a,
            [0x464f] = &&L0464f,
            [0x4650] = &&L04650,
            [0x4651] = &&L04651,
            [0x4652] = &&L04652,
            [0x4653] = &&L04653,
            [0x4654] = &&L04654,
            [0x4655] = &&L04655,
            [0x4656] = &&L04656,
            [0x4658] = &&L04658,
            [0x465a] = &&L0465a,
            [0x465d] = &&L0465d,
            [0x465f] = &&L0465f,
            [0x4660] = &&L04660,
            [0x4661] = &&L04661,
            [0x4662] = &&L04662,
            [0x4665] = &&L04665,
            [0x4668] = &&L04668,
            [0x4669] = &&L04669,
            [0x466a] = &&L0466a,
            [0x466c] = &&L0466c,
            [0x466e] = &&L0466e,
            [0x466f] = &&L0466f,
            [0x4670] = &&L04670,
            [0x4671] = &&L04671,
            [0x4672] = &&L04672,
            [0x4673] = &&L04673,
            [0x4674] = &&L04674,
            [0x4675] = &&L04675,
            [0x4676] = &&L04676,
            [0x4678] = &&L04678,
            [0x467b] = &&L0467b,
            [0x467f] = &&L0467f,
            [0x4681] = &&L04681,
            [0x4685] = &&L04685,
            [0x4687] = &&L04687,
            [0x4688] = &&L04688,
            [0x468a] = &&L0468a,
            [0x468d] = &&L0468d,
            [0x468e] = &&L0468e,
            [0x4690] = &&L04690,
            [0x4692] = &&L04692,
            [0x4693] = &&L04693,
            [0x4694] = &&L04694,
            [0x4695] = &&L04695,
            [0x4696] = &&L04696,
            [0x469a] = &&L0469a,
            [0x469d] = &&L0469d,
            [0x46b8] = &&L046b8,
            [0x46e3] = &&L046e3,
            [0x46ec] = &&L046ec,
            [0x47af] = &&L047af,
            [0x47bf] = &&L047bf,
            [0x47c3] = &&L047c3,
            [0x4891] = &&L04891,
            [0x4897] = &&L04897,
            [0x489c] = &&L0489c,
            [0x48a2] = &&L048a2,
            [0x48a3] = &&L048a3,
            [0x48ba] = &&L048ba,
            [0x48cd] = &&L048cd,
            [0x48d6] = &&L048d6,
            [0x48de] = &&L048de,
            [0x48e7] = &&L048e7,
            [0x48ef] = &&L048ef,
            [0x48f8] = &&L048f8,
            [0x4900] = &&L04900,
            [0x4904] = &&L04904,
            [0x4909] = &&L04909,
            [0x4910] = &&L04910,
            [0x4942] = &&L04942,
            [0x4947] = &&L04947,
            [0x495b] = &&L0495b,
            [0x4a8e] = &&L04a8e,
            [0x4a9a] = &&L04a9a,
            [0x4aa0] = &&L04aa0,
            [0x4aa7] = &&L04aa7,
            [0x4abd] = &&L04abd,
            [0x4b20] = &&L04b20,
            [0x4b60] = &&L04b60,
            [0x4b64] = &&L04b64,
            [0x4b65] = &&L04b65,
            [0x4b6e] = &&L04b6e,
            [0x4b70] = &&L04b70,
            [0x4b7b] = &&L04b7b,
            [0x4bf1] = &&L04bf1,
            [0x4c01] = &&L04c01,
            [0x4c12] = &&L04c12,
            [0x4c1e] = &&L04c1e,
            [0x4c24] = &&L04c24,
            [0x4c27] = &&L04c27,
            [0x4c2b] = &&L04c2b,
            [0x4c2e] = &&L04c2e,
            [0x4c59] = &&L04c59,
            [0x4c61] = &&L04c61,
            [0x4c6c] = &&L04c6c,
            [0x4c87] = &&L04c87,
            [0x4c8a] = &&L04c8a,
            [0x4cab] = &&L04cab,
            [0x4cb3] = &&L04cb3,
            [0x4cbf] = &&L04cbf,
            [0x4cc1] = &&L04cc1,
            [0x4cc4] = &&L04cc4,
            [0x4cca] = &&L04cca,
            [0x4ccd] = &&L04ccd,
            [0x4ce6] = &&L04ce6,
            [0x4cf6] = &&L04cf6,
            [0x4cfc] = &&L04cfc,
            [0x4d04] = &&L04d04,
            [0x4d0d] = &&L04d0d,
            [0x4d13] = &&L04d13,
            [0x4d1b] = &&L04d1b,
            [0x4d1d] = &&L04d1d,
            [0x4d1e] = &&L04d1e,
            [0x4d26] = &&L04d26,
            [0x4d28] = &&L04d28,
            [0x4d29] = &&L04d29,
            [0x4d2e] = &&L04d2e,
            [0x4d31] = &&L04d31,
            [0x4d36] = &&L04d36,
            [0x4d38] = &&L04d38,
            [0x4d45] = &&L04d45,
            [0x4d54] = &&L04d54,
            [0x4d83] = &&L04d83,
            [0x4d8b] = &&L04d8b,
            [0x4d90] = &&L04d90,
            [0x4d97] = &&L04d97,
            [0x4d9b] = &&L04d9b,
            [0x4da9] = &&L04da9,
            [0x4daf] = &&L04daf,
            [0x4dbc] = &&L04dbc,
            [0x4dc1] = &&L04dc1,
            [0x4dcd] = &&L04dcd,
            [0x4dce] = &&L04dce,
            [0x4dd8] = &&L04dd8,
            [0x4de0] = &&L04de0,
            [0x4de6] = &&L04de6,
            [0x4ded] = &&L04ded,
            [0x4df2] = &&L04df2,
            [0x4df4] = &&L04df4,
            [0x4df6] = &&L04df6,
            [0x4df9] = &&L04df9,
            [0x4dfd] = &&L04dfd,
            [0x4dff] = &&L04dff,
            [0x4e82] = &&L04e82,
            [0x4e86] = &&L04e86,
            [0x4e8a] = &&L04e8a,
            [0x4e8b] = &&L04e8b,
            [0x4e8c] = &&L04e8c,
            [0x4e8d] = &&L04e8d,
            [0x4e8f] = &&L04e8f,
            [0x4e90] = &&L04e90,
            [0x4e91] = &&L04e91,
            [0x4e95] = &&L04e95,
            [0x4e96] = &&L04e96,
            [0x4e97] = &&L04e97,
            [0x4e98] = &&L04e98,
            [0x4e99] = &&L04e99,
            [0x4e9a] = &&L04e9a,
            [0x4ec4] = &&L04ec4,
            [0x4ed3] = &&L04ed3,
            [0x4ed7] = &&L04ed7,
            [0x4edd] = &&L04edd,
            [0x4ee1] = &&L04ee1,
            [0x4ee4] = &&L04ee4,
            [0x4f09] = &&L04f09,
            [0x4f0c] = &&L04f0c,
            [0x4f0e] = &&L04f0e,
            [0x4f15] = &&L04f15,
            [0x4f19] = &&L04f19,
            [0x4f1e] = &&L04f1e,
            [0x4f29] = &&L04f29,
            [0x4f3f] = &&L04f3f,
            [0x4f44] = &&L04f44,
            [0x4f49] = &&L04f49,
            [0x4f4e] = &&L04f4e,
            [0x4f5f] = &&L04f5f,
            [0x4f90] = &&L04f90,
            [0x4f97] = &&L04f97,
            [0x4fad] = &&L04fad,
            [0x4fb1] = &&L04fb1,
            [0x4fb5] = &&L04fb5,
            [0x4fb9] = &&L04fb9,
            [0x4fc1] = &&L04fc1,
            [0x4fdd] = &&L04fdd,
            [0x4fe4] = &&L04fe4,
            [0x4fe5] = &&L04fe5,
            [0x4fea] = &&L04fea,
            [0x4fec] = &&L04fec,
            [0x4fef] = &&L04fef,
            [0x4ff2] = &&L04ff2,
            [0x4ff6] = &&L04ff6,
            [0x4ffa] = &&L04ffa,
            [0x4ffe] = &&L04ffe,
            [0x5002] = &&L05002,
            [0x5006] = &&L05006,
            [0x500c] = &&L0500c,
            [0x501b] = &&L0501b,
            [0x5022] = &&L05022,
            [0x5071] = &&L05071,
            [0x5076] = &&L05076,
            [0x5086] = &&L05086,
            [0x508b] = &&L0508b,
            [0x508c] = &&L0508c,
            [0x5093] = &&L05093,
            [0x509c] = &&L0509c,
            [0x50a6] = &&L050a6,
            [0x50ab] = &&L050ab,
            [0x50ac] = &&L050ac,
            [0x50af] = &&L050af,
            [0x50b3] = &&L050b3,
            [0x50b8] = &&L050b8,
            [0x50b9] = &&L050b9,
            [0x50bd] = &&L050bd,
            [0x50c0] = &&L050c0,
            [0x50d4] = &&L050d4,
            [0x50d6] = &&L050d6,
            [0x50d9] = &&L050d9,
            [0x50e6] = &&L050e6,
            [0x50fe] = &&L050fe,
            [0x5140] = &&L05140,
            [0x5149] = &&L05149,
            [0x514c] = &&L0514c,
            [0x5150] = &&L05150,
            [0x5154] = &&L05154,
            [0x5155] = &&L05155,
            [0x5159] = &&L05159,
            [0x515a] = &&L0515a,
            [0x5170] = &&L05170,
            [0x5175] = &&L05175,
            [0x517a] = &&L0517a,
            [0x517e] = &&L0517e,
            [0x5182] = &&L05182,
            [0x518c] = &&L0518c,
            [0x5308] = &&L05308,
            [0x530b] = &&L0530b,
            [0x5315] = &&L05315,
            [0x531c] = &&L0531c,
            [0x532b] = &&L0532b,
            [0x532f] = &&L0532f,
            [0x533f] = &&L0533f,
            [0x5346] = &&L05346,
            [0x5349] = &&L05349,
            [0x5350] = &&L05350,
            [0x5380] = &&L05380,
            [0x539c] = &&L0539c,
            [0x53ac] = &&L053ac,
            [0x53b7] = &&L053b7,
            [0x53d0] = &&L053d0,
            [0x53d4] = &&L053d4,
            [0x53dc] = &&L053dc,
            [0x53ee] = &&L053ee,
            [0x53f0] = &&L053f0,
            [0x53f5] = &&L053f5,
            [0x53fd] = &&L053fd,
            [0x5405] = &&L05405,
            [0x541d] = &&L0541d,
            [0x5423] = &&L05423,
            [0x5427] = &&L05427,
            [0x544d] = &&L0544d,
            [0x5475] = &&L05475,
            [0x547e] = &&L0547e,
            [0x54ef] = &&L054ef,
            [0x54f2] = &&L054f2,
            [0x5504] = &&L05504,
            [0x557d] = &&L0557d,
            [0x558c] = &&L0558c,
            [0x5597] = &&L05597,
            [0x55ac] = &&L055ac,
            [0x55af] = &&L055af,
            [0x55b1] = &&L055b1,
            [0x5632] = &&L05632,
            [0x5639] = &&L05639,
            [0x576a] = &&L0576a,
            [0x5806] = &&L05806,
            [0x5827] = &&L05827,
            [0x5854] = &&L05854,
            [0x58a3] = &&L058a3,
            [0x58a7] = &&L058a7,
            [0x58ab] = &&L058ab,
            [0x58af] = &&L058af,
            [0x58c5] = &&L058c5,
            [0x5949] = &&L05949,
            [0x5a8b] = &&L05a8b,
            [0x5a92] = &&L05a92,
        };
        uint32_t i_ = jkey - 0x0u;
        if (i_ < 0x5fa0u && dtab[i_])
            goto *dtab[i_];
    }
    switch (jkey) {
    case 0x0001a: goto L0001a;
    case 0x0001f: goto L0001f;
    case 0x0002b: goto L0002b;
    case 0x00030: goto L00030;
    case 0x00038: goto L00038;
    case 0x0003b: goto L0003b;
    case 0x00046: goto L00046;
    case 0x00051: goto L00051;
    case 0x00059: goto L00059;
    case 0x00061: goto L00061;
    case 0x00066: goto L00066;
    case 0x0006e: goto L0006e;
    case 0x00076: goto L00076;
    case 0x0007e: goto L0007e;
    case 0x00083: goto L00083;
    case 0x0008b: goto L0008b;
    case 0x00090: goto L00090;
    case 0x00098: goto L00098;
    case 0x0009d: goto L0009d;
    case 0x000a5: goto L000a5;
    case 0x000ad: goto L000ad;
    case 0x000b5: goto L000b5;
    case 0x000ba: goto L000ba;
    case 0x000c2: goto L000c2;
    case 0x000ca: goto L000ca;
    case 0x000d2: goto L000d2;
    case 0x000d7: goto L000d7;
    case 0x000df: goto L000df;
    case 0x00108: goto L00108;
    case 0x00113: goto L00113;
    case 0x00116: goto L00116;
    case 0x0011c: goto L0011c;
    case 0x00127: goto L00127;
    case 0x00134: goto L00134;
    case 0x00138: goto L00138;
    case 0x00142: goto L00142;
    case 0x0015c: goto L0015c;
    case 0x00164: goto L00164;
    case 0x00169: goto L00169;
    case 0x00171: goto L00171;
    case 0x00179: goto L00179;
    case 0x00183: goto L00183;
    case 0x0019d: goto L0019d;
    case 0x001a7: goto L001a7;
    case 0x001ac: goto L001ac;
    case 0x001b6: goto L001b6;
    case 0x001cf: goto L001cf;
    case 0x001da: goto L001da;
    case 0x001e0: goto L001e0;
    case 0x001e6: goto L001e6;
    case 0x001ea: goto L001ea;
    case 0x001ec: goto L001ec;
    case 0x001ee: goto L001ee;
    case 0x001f1: goto L001f1;
    case 0x001f8: goto L001f8;
    case 0x001fb: goto L001fb;
    case 0x00208: goto L00208;
    case 0x0020b: goto L0020b;
    case 0x00212: goto L00212;
    case 0x00215: goto L00215;
    case 0x0021d: goto L0021d;
    case 0x00220: goto L00220;
    case 0x00227: goto L00227;
    case 0x0022a: goto L0022a;
    case 0x00237: goto L00237;
    case 0x0023a: goto L0023a;
    case 0x00241: goto L00241;
    case 0x0024c: goto L0024c;
    case 0x0024f: goto L0024f;
    case 0x00256: goto L00256;
    case 0x00259: goto L00259;
    case 0x00266: goto L00266;
    case 0x0027b: goto L0027b;
    case 0x0027e: goto L0027e;
    case 0x002a0: goto L002a0;
    case 0x002b0: goto L002b0;
    case 0x002bb: goto L002bb;
    case 0x002c2: goto L002c2;
    case 0x002d2: goto L002d2;
    case 0x002dd: goto L002dd;
    case 0x002e4: goto L002e4;
    case 0x002f4: goto L002f4;
    case 0x002ff: goto L002ff;
    case 0x00309: goto L00309;
    case 0x00316: goto L00316;
    case 0x00321: goto L00321;
    case 0x00328: goto L00328;
    case 0x0032b: goto L0032b;
    case 0x00336: goto L00336;
    case 0x00341: goto L00341;
    case 0x00348: goto L00348;
    case 0x0034b: goto L0034b;
    case 0x00356: goto L00356;
    case 0x00361: goto L00361;
    case 0x00368: goto L00368;
    case 0x00376: goto L00376;
    case 0x00381: goto L00381;
    case 0x00389: goto L00389;
    case 0x00390: goto L00390;
    case 0x00393: goto L00393;
    case 0x0039e: goto L0039e;
    case 0x003a9: goto L003a9;
    case 0x003b0: goto L003b0;
    case 0x003b3: goto L003b3;
    case 0x003be: goto L003be;
    case 0x003c9: goto L003c9;
    case 0x003d0: goto L003d0;
    case 0x003de: goto L003de;
    case 0x003e9: goto L003e9;
    case 0x00403: goto L00403;
    case 0x00406: goto L00406;
    case 0x00410: goto L00410;
    case 0x0041b: goto L0041b;
    case 0x0041e: goto L0041e;
    case 0x00425: goto L00425;
    case 0x00428: goto L00428;
    case 0x00432: goto L00432;
    case 0x0043d: goto L0043d;
    case 0x00440: goto L00440;
    case 0x00447: goto L00447;
    case 0x0044a: goto L0044a;
    case 0x00454: goto L00454;
    case 0x0045f: goto L0045f;
    case 0x00462: goto L00462;
    case 0x00469: goto L00469;
    case 0x0046c: goto L0046c;
    case 0x00476: goto L00476;
    case 0x00481: goto L00481;
    case 0x00484: goto L00484;
    case 0x0048e: goto L0048e;
    case 0x00498: goto L00498;
    case 0x004a3: goto L004a3;
    case 0x004a6: goto L004a6;
    case 0x004aa: goto L004aa;
    case 0x004ac: goto L004ac;
    case 0x004b1: goto L004b1;
    case 0x004b4: goto L004b4;
    case 0x004b6: goto L004b6;
    case 0x004b7: goto L004b7;
    case 0x004bc: goto L004bc;
    case 0x004c1: goto L004c1;
    case 0x004c2: goto L004c2;
    case 0x004c4: goto L004c4;
    case 0x004c8: goto L004c8;
    case 0x004cb: goto L004cb;
    case 0x004d6: goto L004d6;
    case 0x004db: goto L004db;
    case 0x004dc: goto L004dc;
    case 0x004e4: goto L004e4;
    case 0x004e6: goto L004e6;
    case 0x004e7: goto L004e7;
    case 0x004ed: goto L004ed;
    case 0x004ff: goto L004ff;
    case 0x0050a: goto L0050a;
    case 0x0050d: goto L0050d;
    case 0x0050f: goto L0050f;
    case 0x00510: goto L00510;
    case 0x0051a: goto L0051a;
    case 0x0051b: goto L0051b;
    case 0x00521: goto L00521;
    case 0x00524: goto L00524;
    case 0x0052d: goto L0052d;
    case 0x00538: goto L00538;
    case 0x0053d: goto L0053d;
    case 0x00543: goto L00543;
    case 0x00548: goto L00548;
    case 0x00552: goto L00552;
    case 0x00569: goto L00569;
    case 0x0058b: goto L0058b;
    case 0x0058e: goto L0058e;
    case 0x0059b: goto L0059b;
    case 0x005a6: goto L005a6;
    case 0x005ad: goto L005ad;
    case 0x005b0: goto L005b0;
    case 0x005bd: goto L005bd;
    case 0x005c8: goto L005c8;
    case 0x005cd: goto L005cd;
    case 0x005cf: goto L005cf;
    case 0x005d2: goto L005d2;
    case 0x005df: goto L005df;
    case 0x005ea: goto L005ea;
    case 0x005ef: goto L005ef;
    case 0x005f1: goto L005f1;
    case 0x005f4: goto L005f4;
    case 0x00601: goto L00601;
    case 0x00607: goto L00607;
    case 0x0060c: goto L0060c;
    case 0x00617: goto L00617;
    case 0x0062b: goto L0062b;
    case 0x00639: goto L00639;
    case 0x0063c: goto L0063c;
    case 0x00649: goto L00649;
    case 0x00654: goto L00654;
    case 0x0065b: goto L0065b;
    case 0x0065e: goto L0065e;
    case 0x00666: goto L00666;
    case 0x0066b: goto L0066b;
    case 0x00676: goto L00676;
    case 0x0067d: goto L0067d;
    case 0x00680: goto L00680;
    case 0x0068d: goto L0068d;
    case 0x00698: goto L00698;
    case 0x0069f: goto L0069f;
    case 0x006a2: goto L006a2;
    case 0x006af: goto L006af;
    case 0x006ba: goto L006ba;
    case 0x006be: goto L006be;
    case 0x006c2: goto L006c2;
    case 0x006c5: goto L006c5;
    case 0x006ca: goto L006ca;
    case 0x006d2: goto L006d2;
    case 0x006d9: goto L006d9;
    case 0x006de: goto L006de;
    case 0x006e5: goto L006e5;
    case 0x006f0: goto L006f0;
    case 0x006f3: goto L006f3;
    case 0x006f6: goto L006f6;
    case 0x006fe: goto L006fe;
    case 0x00704: goto L00704;
    case 0x0070a: goto L0070a;
    case 0x00713: goto L00713;
    case 0x0071e: goto L0071e;
    case 0x00724: goto L00724;
    case 0x00727: goto L00727;
    case 0x0072c: goto L0072c;
    case 0x00732: goto L00732;
    case 0x00736: goto L00736;
    case 0x00738: goto L00738;
    case 0x00741: goto L00741;
    case 0x0074c: goto L0074c;
    case 0x00752: goto L00752;
    case 0x0075a: goto L0075a;
    case 0x00760: goto L00760;
    case 0x00766: goto L00766;
    case 0x0076f: goto L0076f;
    case 0x00775: goto L00775;
    case 0x0077a: goto L0077a;
    case 0x0077d: goto L0077d;
    case 0x00780: goto L00780;
    case 0x00788: goto L00788;
    case 0x0078e: goto L0078e;
    case 0x00792: goto L00792;
    case 0x00794: goto L00794;
    case 0x007ae: goto L007ae;
    case 0x007b4: goto L007b4;
    case 0x007b9: goto L007b9;
    case 0x007bf: goto L007bf;
    case 0x007c7: goto L007c7;
    case 0x007cc: goto L007cc;
    case 0x007cd: goto L007cd;
    case 0x007d3: goto L007d3;
    case 0x007d6: goto L007d6;
    case 0x007e4: goto L007e4;
    case 0x007ed: goto L007ed;
    case 0x007f5: goto L007f5;
    case 0x007f9: goto L007f9;
    case 0x007fe: goto L007fe;
    case 0x00803: goto L00803;
    case 0x00806: goto L00806;
    case 0x0080a: goto L0080a;
    case 0x0080c: goto L0080c;
    case 0x0080f: goto L0080f;
    case 0x00816: goto L00816;
    case 0x00819: goto L00819;
    case 0x00824: goto L00824;
    case 0x0082f: goto L0082f;
    case 0x00836: goto L00836;
    case 0x00839: goto L00839;
    case 0x00844: goto L00844;
    case 0x0084f: goto L0084f;
    case 0x00856: goto L00856;
    case 0x00859: goto L00859;
    case 0x00864: goto L00864;
    case 0x0086f: goto L0086f;
    case 0x00876: goto L00876;
    case 0x00879: goto L00879;
    case 0x00884: goto L00884;
    case 0x0088f: goto L0088f;
    case 0x00896: goto L00896;
    case 0x00899: goto L00899;
    case 0x008a4: goto L008a4;
    case 0x008af: goto L008af;
    case 0x008b6: goto L008b6;
    case 0x008b9: goto L008b9;
    case 0x008c4: goto L008c4;
    case 0x008cf: goto L008cf;
    case 0x008d2: goto L008d2;
    case 0x008d5: goto L008d5;
    case 0x008d8: goto L008d8;
    case 0x008d9: goto L008d9;
    case 0x008dc: goto L008dc;
    case 0x008e1: goto L008e1;
    case 0x008e3: goto L008e3;
    case 0x008e6: goto L008e6;
    case 0x008f6: goto L008f6;
    case 0x008f9: goto L008f9;
    case 0x00901: goto L00901;
    case 0x00904: goto L00904;
    case 0x00907: goto L00907;
    case 0x0090f: goto L0090f;
    case 0x00912: goto L00912;
    case 0x00917: goto L00917;
    case 0x0091f: goto L0091f;
    case 0x00927: goto L00927;
    case 0x0092f: goto L0092f;
    case 0x00934: goto L00934;
    case 0x0093b: goto L0093b;
    case 0x00944: goto L00944;
    case 0x0094a: goto L0094a;
    case 0x00954: goto L00954;
    case 0x0096e: goto L0096e;
    case 0x00986: goto L00986;
    case 0x0098e: goto L0098e;
    case 0x00993: goto L00993;
    case 0x0099b: goto L0099b;
    case 0x009a3: goto L009a3;
    case 0x009ad: goto L009ad;
    case 0x009c0: goto L009c0;
    case 0x009cb: goto L009cb;
    case 0x009d9: goto L009d9;
    case 0x009dc: goto L009dc;
    case 0x009e3: goto L009e3;
    case 0x009f5: goto L009f5;
    case 0x009fd: goto L009fd;
    case 0x00a02: goto L00a02;
    case 0x00a0a: goto L00a0a;
    case 0x00a12: goto L00a12;
    case 0x00a1b: goto L00a1b;
    case 0x00a20: goto L00a20;
    case 0x00a28: goto L00a28;
    case 0x00a30: goto L00a30;
    case 0x00a38: goto L00a38;
    case 0x00a3d: goto L00a3d;
    case 0x00a54: goto L00a54;
    case 0x00a5f: goto L00a5f;
    case 0x00a62: goto L00a62;
    case 0x00a67: goto L00a67;
    case 0x00a6f: goto L00a6f;
    case 0x00a77: goto L00a77;
    case 0x00a7f: goto L00a7f;
    case 0x00a84: goto L00a84;
    case 0x00acc: goto L00acc;
    case 0x00ad2: goto L00ad2;
    case 0x00ad7: goto L00ad7;
    case 0x00ada: goto L00ada;
    case 0x00adf: goto L00adf;
    case 0x00ae0: goto L00ae0;
    case 0x00ae3: goto L00ae3;
    case 0x00ae8: goto L00ae8;
    case 0x00aea: goto L00aea;
    case 0x00aed: goto L00aed;
    case 0x00af0: goto L00af0;
    case 0x00af5: goto L00af5;
    case 0x00af6: goto L00af6;
    case 0x00af9: goto L00af9;
    case 0x00afe: goto L00afe;
    case 0x00b03: goto L00b03;
    case 0x00b06: goto L00b06;
    case 0x00b07: goto L00b07;
    case 0x00b0a: goto L00b0a;
    case 0x00b0f: goto L00b0f;
    case 0x00b11: goto L00b11;
    case 0x00b16: goto L00b16;
    case 0x00b1b: goto L00b1b;
    case 0x00b1c: goto L00b1c;
    case 0x00b20: goto L00b20;
    case 0x00b22: goto L00b22;
    case 0x00b27: goto L00b27;
    case 0x00b2a: goto L00b2a;
    case 0x00b2c: goto L00b2c;
    case 0x00b2d: goto L00b2d;
    case 0x00b31: goto L00b31;
    case 0x00b33: goto L00b33;
    case 0x00b36: goto L00b36;
    case 0x00b3f: goto L00b3f;
    case 0x00b47: goto L00b47;
    case 0x00b49: goto L00b49;
    case 0x00b4a: goto L00b4a;
    case 0x00b4e: goto L00b4e;
    case 0x00b50: goto L00b50;
    case 0x00b55: goto L00b55;
    case 0x00b58: goto L00b58;
    case 0x00b5a: goto L00b5a;
    case 0x00b5b: goto L00b5b;
    case 0x00b5d: goto L00b5d;
    case 0x00b5f: goto L00b5f;
    case 0x00b61: goto L00b61;
    case 0x00b64: goto L00b64;
    case 0x00b6d: goto L00b6d;
    case 0x00b72: goto L00b72;
    case 0x00b77: goto L00b77;
    case 0x00b78: goto L00b78;
    case 0x00b7c: goto L00b7c;
    case 0x00b7e: goto L00b7e;
    case 0x00b83: goto L00b83;
    case 0x00b86: goto L00b86;
    case 0x00b88: goto L00b88;
    case 0x00b89: goto L00b89;
    case 0x00b8b: goto L00b8b;
    case 0x00b8d: goto L00b8d;
    case 0x00b8f: goto L00b8f;
    case 0x00b92: goto L00b92;
    case 0x00b9b: goto L00b9b;
    case 0x00b9e: goto L00b9e;
    case 0x00ba4: goto L00ba4;
    case 0x00bb1: goto L00bb1;
    case 0x00bb4: goto L00bb4;
    case 0x00bd6: goto L00bd6;
    case 0x00bd9: goto L00bd9;
    case 0x00be6: goto L00be6;
    case 0x00bf1: goto L00bf1;
    case 0x00bf8: goto L00bf8;
    case 0x00c08: goto L00c08;
    case 0x00c13: goto L00c13;
    case 0x00c1a: goto L00c1a;
    case 0x00c1d: goto L00c1d;
    case 0x00c2a: goto L00c2a;
    case 0x00c35: goto L00c35;
    case 0x00c3c: goto L00c3c;
    case 0x00c3f: goto L00c3f;
    case 0x00c4c: goto L00c4c;
    case 0x00c57: goto L00c57;
    case 0x00c67: goto L00c67;
    case 0x00c71: goto L00c71;
    case 0x00c74: goto L00c74;
    case 0x00c7e: goto L00c7e;
    case 0x00c89: goto L00c89;
    case 0x00c94: goto L00c94;
    case 0x00c9b: goto L00c9b;
    case 0x00ca9: goto L00ca9;
    case 0x00cb4: goto L00cb4;
    case 0x00cbb: goto L00cbb;
    case 0x00cc9: goto L00cc9;
    case 0x00cd4: goto L00cd4;
    case 0x00cdf: goto L00cdf;
    case 0x00cea: goto L00cea;
    case 0x00cf2: goto L00cf2;
    case 0x00cfa: goto L00cfa;
    case 0x00cff: goto L00cff;
    case 0x00d07: goto L00d07;
    case 0x00d0f: goto L00d0f;
    case 0x00d17: goto L00d17;
    case 0x00d1c: goto L00d1c;
    case 0x00d24: goto L00d24;
    case 0x00d2c: goto L00d2c;
    case 0x00d34: goto L00d34;
    case 0x00d39: goto L00d39;
    case 0x00d41: goto L00d41;
    case 0x00d49: goto L00d49;
    case 0x00d51: goto L00d51;
    case 0x00d56: goto L00d56;
    case 0x00d5e: goto L00d5e;
    case 0x00d61: goto L00d61;
    case 0x00d67: goto L00d67;
    case 0x00d74: goto L00d74;
    case 0x00da9: goto L00da9;
    case 0x00db4: goto L00db4;
    case 0x00dcb: goto L00dcb;
    case 0x00dd6: goto L00dd6;
    case 0x00ded: goto L00ded;
    case 0x00df8: goto L00df8;
    case 0x00e0f: goto L00e0f;
    case 0x00e1a: goto L00e1a;
    case 0x00e2a: goto L00e2a;
    case 0x00e34: goto L00e34;
    case 0x00e37: goto L00e37;
    case 0x00e3e: goto L00e3e;
    case 0x00e4c: goto L00e4c;
    case 0x00e57: goto L00e57;
    case 0x00e5e: goto L00e5e;
    case 0x00e6c: goto L00e6c;
    case 0x00e77: goto L00e77;
    case 0x00e81: goto L00e81;
    case 0x00e8c: goto L00e8c;
    case 0x00e97: goto L00e97;
    case 0x00e9a: goto L00e9a;
    case 0x00e9f: goto L00e9f;
    case 0x00ea7: goto L00ea7;
    case 0x00ec2: goto L00ec2;
    case 0x00eca: goto L00eca;
    case 0x00ed2: goto L00ed2;
    case 0x00edc: goto L00edc;
    case 0x00eeb: goto L00eeb;
    case 0x00ef0: goto L00ef0;
    case 0x00efe: goto L00efe;
    case 0x00f01: goto L00f01;
    case 0x00f07: goto L00f07;
    case 0x00f1c: goto L00f1c;
    case 0x00f26: goto L00f26;
    case 0x00f2a: goto L00f2a;
    case 0x00f36: goto L00f36;
    case 0x00f3a: goto L00f3a;
    case 0x00f44: goto L00f44;
    case 0x00f47: goto L00f47;
    case 0x00f50: goto L00f50;
    case 0x00f5b: goto L00f5b;
    case 0x00f66: goto L00f66;
    case 0x00f6b: goto L00f6b;
    case 0x00f81: goto L00f81;
    case 0x00f89: goto L00f89;
    case 0x00f91: goto L00f91;
    case 0x00f9b: goto L00f9b;
    case 0x00faa: goto L00faa;
    case 0x00faf: goto L00faf;
    case 0x00fbd: goto L00fbd;
    case 0x00fc0: goto L00fc0;
    case 0x00fc6: goto L00fc6;
    case 0x00fce: goto L00fce;
    case 0x00fd9: goto L00fd9;
    case 0x00fee: goto L00fee;
    case 0x01005: goto L01005;
    case 0x0101a: goto L0101a;
    case 0x0101e: goto L0101e;
    case 0x0102a: goto L0102a;
    case 0x0102d: goto L0102d;
    case 0x01031: goto L01031;
    case 0x0103b: goto L0103b;
    case 0x0103e: goto L0103e;
    case 0x01047: goto L01047;
    case 0x01051: goto L01051;
    case 0x0105c: goto L0105c;
    case 0x01066: goto L01066;
    case 0x01071: goto L01071;
    case 0x0107c: goto L0107c;
    case 0x01086: goto L01086;
    case 0x01091: goto L01091;
    case 0x0109c: goto L0109c;
    case 0x010a6: goto L010a6;
    case 0x010b1: goto L010b1;
    case 0x010bc: goto L010bc;
    case 0x010c1: goto L010c1;
    case 0x010d7: goto L010d7;
    case 0x010df: goto L010df;
    case 0x010e7: goto L010e7;
    case 0x010f1: goto L010f1;
    case 0x01100: goto L01100;
    case 0x01105: goto L01105;
    case 0x01113: goto L01113;
    case 0x01116: goto L01116;
    case 0x0111c: goto L0111c;
    case 0x0112f: goto L0112f;
    case 0x01133: goto L01133;
    case 0x0113f: goto L0113f;
    case 0x01143: goto L01143;
    case 0x0114d: goto L0114d;
    case 0x01156: goto L01156;
    case 0x01160: goto L01160;
    case 0x0116b: goto L0116b;
    case 0x0116e: goto L0116e;
    case 0x01173: goto L01173;
    case 0x01179: goto L01179;
    case 0x01184: goto L01184;
    case 0x0118f: goto L0118f;
    case 0x01193: goto L01193;
    case 0x0119e: goto L0119e;
    case 0x011a9: goto L011a9;
    case 0x011b3: goto L011b3;
    case 0x011bd: goto L011bd;
    case 0x011c7: goto L011c7;
    case 0x011cd: goto L011cd;
    case 0x011d8: goto L011d8;
    case 0x011e5: goto L011e5;
    case 0x011ec: goto L011ec;
    case 0x011f2: goto L011f2;
    case 0x011f8: goto L011f8;
    case 0x01203: goto L01203;
    case 0x01213: goto L01213;
    case 0x0121e: goto L0121e;
    case 0x01229: goto L01229;
    case 0x01234: goto L01234;
    case 0x0123f: goto L0123f;
    case 0x0124d: goto L0124d;
    case 0x0125e: goto L0125e;
    case 0x0126f: goto L0126f;
    case 0x0127f: goto L0127f;
    case 0x01290: goto L01290;
    case 0x012a1: goto L012a1;
    case 0x012a9: goto L012a9;
    case 0x012b1: goto L012b1;
    case 0x012c2: goto L012c2;
    case 0x012d2: goto L012d2;
    case 0x012dd: goto L012dd;
    case 0x012e8: goto L012e8;
    case 0x012f3: goto L012f3;
    case 0x012fe: goto L012fe;
    case 0x01309: goto L01309;
    case 0x01314: goto L01314;
    case 0x0131f: goto L0131f;
    case 0x0132a: goto L0132a;
    case 0x01335: goto L01335;
    case 0x01340: goto L01340;
    case 0x0134b: goto L0134b;
    case 0x01356: goto L01356;
    case 0x01363: goto L01363;
    case 0x01369: goto L01369;
    case 0x0137c: goto L0137c;
    case 0x0138b: goto L0138b;
    case 0x01394: goto L01394;
    case 0x01396: goto L01396;
    case 0x013a0: goto L013a0;
    case 0x013a8: goto L013a8;
    case 0x013b9: goto L013b9;
    case 0x013c4: goto L013c4;
    case 0x013c8: goto L013c8;
    case 0x013d2: goto L013d2;
    case 0x01451: goto L01451;
    case 0x01459: goto L01459;
    case 0x0145e: goto L0145e;
    case 0x0146f: goto L0146f;
    case 0x01471: goto L01471;
    case 0x0147c: goto L0147c;
    case 0x01487: goto L01487;
    case 0x0148e: goto L0148e;
    case 0x01496: goto L01496;
    case 0x0149e: goto L0149e;
    case 0x014a3: goto L014a3;
    case 0x014ab: goto L014ab;
    case 0x014b0: goto L014b0;
    case 0x014b8: goto L014b8;
    case 0x014bd: goto L014bd;
    case 0x014c5: goto L014c5;
    case 0x014ca: goto L014ca;
    case 0x014d2: goto L014d2;
    case 0x014d7: goto L014d7;
    case 0x014df: goto L014df;
    case 0x014e4: goto L014e4;
    case 0x014ec: goto L014ec;
    case 0x014f1: goto L014f1;
    case 0x014f9: goto L014f9;
    case 0x014fe: goto L014fe;
    case 0x01506: goto L01506;
    case 0x0150b: goto L0150b;
    case 0x01513: goto L01513;
    case 0x01518: goto L01518;
    case 0x01520: goto L01520;
    case 0x01525: goto L01525;
    case 0x0152d: goto L0152d;
    case 0x01532: goto L01532;
    case 0x0153a: goto L0153a;
    case 0x0153f: goto L0153f;
    case 0x01547: goto L01547;
    case 0x0154c: goto L0154c;
    case 0x01554: goto L01554;
    case 0x01559: goto L01559;
    case 0x01561: goto L01561;
    case 0x01569: goto L01569;
    case 0x01571: goto L01571;
    case 0x01576: goto L01576;
    case 0x0157e: goto L0157e;
    case 0x01583: goto L01583;
    case 0x0158d: goto L0158d;
    case 0x01593: goto L01593;
    case 0x0159a: goto L0159a;
    case 0x015a1: goto L015a1;
    case 0x015a9: goto L015a9;
    case 0x015ae: goto L015ae;
    case 0x015df: goto L015df;
    case 0x015e4: goto L015e4;
    case 0x015e6: goto L015e6;
    case 0x015ea: goto L015ea;
    case 0x0162a: goto L0162a;
    case 0x0162f: goto L0162f;
    case 0x01639: goto L01639;
    case 0x01646: goto L01646;
    case 0x01653: goto L01653;
    case 0x0165a: goto L0165a;
    case 0x016fd: goto L016fd;
    case 0x01700: goto L01700;
    case 0x01712: goto L01712;
    case 0x0171c: goto L0171c;
    case 0x01735: goto L01735;
    case 0x0173a: goto L0173a;
    case 0x01756: goto L01756;
    case 0x0176d: goto L0176d;
    case 0x01770: goto L01770;
    case 0x01780: goto L01780;
    case 0x01794: goto L01794;
    case 0x0181a: goto L0181a;
    case 0x0182e: goto L0182e;
    case 0x01831: goto L01831;
    case 0x01843: goto L01843;
    case 0x01849: goto L01849;
    case 0x0184e: goto L0184e;
    case 0x01859: goto L01859;
    case 0x0185e: goto L0185e;
    case 0x0185f: goto L0185f;
    case 0x01867: goto L01867;
    case 0x01874: goto L01874;
    case 0x01877: goto L01877;
    case 0x0188a: goto L0188a;
    case 0x01892: goto L01892;
    case 0x01899: goto L01899;
    case 0x018a5: goto L018a5;
    case 0x018a8: goto L018a8;
    case 0x018b2: goto L018b2;
    case 0x018d9: goto L018d9;
    case 0x018da: goto L018da;
    case 0x018dd: goto L018dd;
    case 0x018f4: goto L018f4;
    case 0x018ff: goto L018ff;
    case 0x0191d: goto L0191d;
    case 0x01923: goto L01923;
    case 0x01924: goto L01924;
    case 0x01929: goto L01929;
    case 0x0192d: goto L0192d;
    case 0x01934: goto L01934;
    case 0x01935: goto L01935;
    case 0x0193d: goto L0193d;
    case 0x0193f: goto L0193f;
    case 0x0194a: goto L0194a;
    case 0x0194d: goto L0194d;
    case 0x01952: goto L01952;
    case 0x01957: goto L01957;
    case 0x01966: goto L01966;
    case 0x01969: goto L01969;
    case 0x0196c: goto L0196c;
    case 0x01983: goto L01983;
    case 0x01988: goto L01988;
    case 0x0198b: goto L0198b;
    case 0x0198e: goto L0198e;
    case 0x01990: goto L01990;
    case 0x01999: goto L01999;
    case 0x019a2: goto L019a2;
    case 0x019b0: goto L019b0;
    case 0x019b1: goto L019b1;
    case 0x019b9: goto L019b9;
    case 0x019bd: goto L019bd;
    case 0x019bf: goto L019bf;
    case 0x019c3: goto L019c3;
    case 0x019c8: goto L019c8;
    case 0x019d1: goto L019d1;
    case 0x019e2: goto L019e2;
    case 0x019e9: goto L019e9;
    case 0x01a44: goto L01a44;
    case 0x01a48: goto L01a48;
    case 0x01a4f: goto L01a4f;
    case 0x01a53: goto L01a53;
    case 0x01a5f: goto L01a5f;
    case 0x01a65: goto L01a65;
    case 0x01a69: goto L01a69;
    case 0x01a79: goto L01a79;
    case 0x01a7e: goto L01a7e;
    case 0x01a80: goto L01a80;
    case 0x01a85: goto L01a85;
    case 0x01a87: goto L01a87;
    case 0x01a88: goto L01a88;
    case 0x01a89: goto L01a89;
    case 0x01a8a: goto L01a8a;
    case 0x01a8c: goto L01a8c;
    case 0x01a8e: goto L01a8e;
    case 0x01a8f: goto L01a8f;
    case 0x01a90: goto L01a90;
    case 0x01a91: goto L01a91;
    case 0x01a92: goto L01a92;
    case 0x01a95: goto L01a95;
    case 0x01a97: goto L01a97;
    case 0x01aa6: goto L01aa6;
    case 0x01aad: goto L01aad;
    case 0x01ab2: goto L01ab2;
    case 0x01ab4: goto L01ab4;
    case 0x01abb: goto L01abb;
    case 0x01ac0: goto L01ac0;
    case 0x01ac5: goto L01ac5;
    case 0x01afc: goto L01afc;
    case 0x01b0a: goto L01b0a;
    case 0x01b0e: goto L01b0e;
    case 0x01b12: goto L01b12;
    case 0x01b16: goto L01b16;
    case 0x01b1a: goto L01b1a;
    case 0x01b1e: goto L01b1e;
    case 0x01b21: goto L01b21;
    case 0x01b29: goto L01b29;
    case 0x01b2b: goto L01b2b;
    case 0x01b38: goto L01b38;
    case 0x01b4b: goto L01b4b;
    case 0x01b4d: goto L01b4d;
    case 0x01b50: goto L01b50;
    case 0x01b5a: goto L01b5a;
    case 0x01b73: goto L01b73;
    case 0x01b7a: goto L01b7a;
    case 0x01b7c: goto L01b7c;
    case 0x01b80: goto L01b80;
    case 0x01b8d: goto L01b8d;
    case 0x01bd7: goto L01bd7;
    case 0x01bda: goto L01bda;
    case 0x01c18: goto L01c18;
    case 0x01c19: goto L01c19;
    case 0x01c1c: goto L01c1c;
    case 0x01c23: goto L01c23;
    case 0x01c27: goto L01c27;
    case 0x01c33: goto L01c33;
    case 0x01c3e: goto L01c3e;
    case 0x01c43: goto L01c43;
    case 0x01c48: goto L01c48;
    case 0x01c4e: goto L01c4e;
    case 0x01c53: goto L01c53;
    case 0x01c58: goto L01c58;
    case 0x01c5d: goto L01c5d;
    case 0x01c64: goto L01c64;
    case 0x01c69: goto L01c69;
    case 0x01c6b: goto L01c6b;
    case 0x01c8e: goto L01c8e;
    case 0x01c98: goto L01c98;
    case 0x01c9b: goto L01c9b;
    case 0x01caa: goto L01caa;
    case 0x01cab: goto L01cab;
    case 0x01cac: goto L01cac;
    case 0x01cb7: goto L01cb7;
    case 0x01cbb: goto L01cbb;
    case 0x01cbd: goto L01cbd;
    case 0x01cc2: goto L01cc2;
    case 0x01cc4: goto L01cc4;
    case 0x01cc9: goto L01cc9;
    case 0x01ccb: goto L01ccb;
    case 0x01cd1: goto L01cd1;
    case 0x01cd8: goto L01cd8;
    case 0x01cee: goto L01cee;
    case 0x01cf5: goto L01cf5;
    case 0x01cf6: goto L01cf6;
    case 0x01cf9: goto L01cf9;
    case 0x01cfe: goto L01cfe;
    case 0x01d03: goto L01d03;
    case 0x01d05: goto L01d05;
    case 0x01d12: goto L01d12;
    case 0x01d19: goto L01d19;
    case 0x01d26: goto L01d26;
    case 0x01d2d: goto L01d2d;
    case 0x01d39: goto L01d39;
    case 0x01d44: goto L01d44;
    case 0x01d4d: goto L01d4d;
    case 0x01d4f: goto L01d4f;
    case 0x01d5f: goto L01d5f;
    case 0x01d61: goto L01d61;
    case 0x01d74: goto L01d74;
    case 0x01d77: goto L01d77;
    case 0x01d7a: goto L01d7a;
    case 0x01d7d: goto L01d7d;
    case 0x01d80: goto L01d80;
    case 0x01d85: goto L01d85;
    case 0x01d92: goto L01d92;
    case 0x01d94: goto L01d94;
    case 0x01d98: goto L01d98;
    case 0x01db0: goto L01db0;
    case 0x01dd0: goto L01dd0;
    case 0x01ddf: goto L01ddf;
    case 0x01df0: goto L01df0;
    case 0x01e0d: goto L01e0d;
    case 0x01e2a: goto L01e2a;
    case 0x01e7c: goto L01e7c;
    case 0x01e7f: goto L01e7f;
    case 0x01e92: goto L01e92;
    case 0x01ea5: goto L01ea5;
    case 0x01eb4: goto L01eb4;
    case 0x01f3a: goto L01f3a;
    case 0x01f4d: goto L01f4d;
    case 0x01f54: goto L01f54;
    case 0x01f63: goto L01f63;
    case 0x01f66: goto L01f66;
    case 0x01f72: goto L01f72;
    case 0x01f96: goto L01f96;
    case 0x01fae: goto L01fae;
    case 0x01fbe: goto L01fbe;
    case 0x01fd3: goto L01fd3;
    case 0x01fd9: goto L01fd9;
    case 0x01fe4: goto L01fe4;
    case 0x01feb: goto L01feb;
    case 0x02009: goto L02009;
    case 0x02018: goto L02018;
    case 0x0201d: goto L0201d;
    case 0x02027: goto L02027;
    case 0x0206c: goto L0206c;
    case 0x02071: goto L02071;
    case 0x02078: goto L02078;
    case 0x02081: goto L02081;
    case 0x02089: goto L02089;
    case 0x0208d: goto L0208d;
    case 0x020ac: goto L020ac;
    case 0x020be: goto L020be;
    case 0x020c0: goto L020c0;
    case 0x020c8: goto L020c8;
    case 0x020d0: goto L020d0;
    case 0x020d3: goto L020d3;
    case 0x020d7: goto L020d7;
    case 0x02141: goto L02141;
    case 0x02176: goto L02176;
    case 0x0217c: goto L0217c;
    case 0x02180: goto L02180;
    case 0x02181: goto L02181;
    case 0x02184: goto L02184;
    case 0x02186: goto L02186;
    case 0x02187: goto L02187;
    case 0x02188: goto L02188;
    case 0x0218a: goto L0218a;
    case 0x0218c: goto L0218c;
    case 0x0218f: goto L0218f;
    case 0x02190: goto L02190;
    case 0x02191: goto L02191;
    case 0x02193: goto L02193;
    case 0x02196: goto L02196;
    case 0x02197: goto L02197;
    case 0x02198: goto L02198;
    case 0x0219a: goto L0219a;
    case 0x0219c: goto L0219c;
    case 0x0219d: goto L0219d;
    case 0x0219e: goto L0219e;
    case 0x021a0: goto L021a0;
    case 0x021a3: goto L021a3;
    case 0x021a5: goto L021a5;
    case 0x021ae: goto L021ae;
    case 0x021af: goto L021af;
    case 0x021b0: goto L021b0;
    case 0x021b1: goto L021b1;
    case 0x021ec: goto L021ec;
    case 0x021ed: goto L021ed;
    case 0x021ee: goto L021ee;
    case 0x021ef: goto L021ef;
    case 0x021f2: goto L021f2;
    case 0x021f4: goto L021f4;
    case 0x021f5: goto L021f5;
    case 0x021f8: goto L021f8;
    case 0x021fa: goto L021fa;
    case 0x021fc: goto L021fc;
    case 0x021fe: goto L021fe;
    case 0x02200: goto L02200;
    case 0x02202: goto L02202;
    case 0x02203: goto L02203;
    case 0x02204: goto L02204;
    case 0x02206: goto L02206;
    case 0x02208: goto L02208;
    case 0x02209: goto L02209;
    case 0x0220b: goto L0220b;
    case 0x0220c: goto L0220c;
    case 0x0220d: goto L0220d;
    case 0x02210: goto L02210;
    case 0x02211: goto L02211;
    case 0x02214: goto L02214;
    case 0x02215: goto L02215;
    case 0x02216: goto L02216;
    case 0x02217: goto L02217;
    case 0x02222: goto L02222;
    case 0x02231: goto L02231;
    case 0x02240: goto L02240;
    case 0x02245: goto L02245;
    case 0x0224d: goto L0224d;
    case 0x02252: goto L02252;
    case 0x0225e: goto L0225e;
    case 0x02262: goto L02262;
    case 0x02268: goto L02268;
    case 0x02272: goto L02272;
    case 0x0227e: goto L0227e;
    case 0x02283: goto L02283;
    case 0x02297: goto L02297;
    case 0x0229c: goto L0229c;
    case 0x022a0: goto L022a0;
    case 0x022ac: goto L022ac;
    case 0x022b0: goto L022b0;
    case 0x02505: goto L02505;
    case 0x0253b: goto L0253b;
    case 0x0253e: goto L0253e;
    case 0x02541: goto L02541;
    case 0x025bb: goto L025bb;
    case 0x025bf: goto L025bf;
    case 0x025c7: goto L025c7;
    case 0x025d2: goto L025d2;
    case 0x025d8: goto L025d8;
    case 0x025db: goto L025db;
    case 0x025e1: goto L025e1;
    case 0x025e5: goto L025e5;
    case 0x025ef: goto L025ef;
    case 0x025f4: goto L025f4;
    case 0x025f9: goto L025f9;
    case 0x025fb: goto L025fb;
    case 0x02601: goto L02601;
    case 0x02603: goto L02603;
    case 0x0260a: goto L0260a;
    case 0x0260c: goto L0260c;
    case 0x0260d: goto L0260d;
    case 0x026fe: goto L026fe;
    case 0x02749: goto L02749;
    case 0x02758: goto L02758;
    case 0x0275b: goto L0275b;
    case 0x02764: goto L02764;
    case 0x02769: goto L02769;
    case 0x0276c: goto L0276c;
    case 0x0276f: goto L0276f;
    case 0x02773: goto L02773;
    case 0x02777: goto L02777;
    case 0x02787: goto L02787;
    case 0x0278e: goto L0278e;
    case 0x02791: goto L02791;
    case 0x027a3: goto L027a3;
    case 0x027aa: goto L027aa;
    case 0x027af: goto L027af;
    case 0x027b4: goto L027b4;
    case 0x027b7: goto L027b7;
    case 0x027bc: goto L027bc;
    case 0x027c1: goto L027c1;
    case 0x027c4: goto L027c4;
    case 0x027e7: goto L027e7;
    case 0x027ec: goto L027ec;
    case 0x02833: goto L02833;
    case 0x02836: goto L02836;
    case 0x0284f: goto L0284f;
    case 0x02852: goto L02852;
    case 0x0285a: goto L0285a;
    case 0x0285d: goto L0285d;
    case 0x0286a: goto L0286a;
    case 0x0287f: goto L0287f;
    case 0x02881: goto L02881;
    case 0x02883: goto L02883;
    case 0x02887: goto L02887;
    case 0x0288c: goto L0288c;
    case 0x02895: goto L02895;
    case 0x028a0: goto L028a0;
    case 0x028b7: goto L028b7;
    case 0x028e2: goto L028e2;
    case 0x028e5: goto L028e5;
    case 0x028ed: goto L028ed;
    case 0x028f3: goto L028f3;
    case 0x028fb: goto L028fb;
    case 0x028ff: goto L028ff;
    case 0x02905: goto L02905;
    case 0x02924: goto L02924;
    case 0x02928: goto L02928;
    case 0x0292d: goto L0292d;
    case 0x02933: goto L02933;
    case 0x02937: goto L02937;
    case 0x0293c: goto L0293c;
    case 0x02946: goto L02946;
    case 0x02948: goto L02948;
    case 0x0294c: goto L0294c;
    case 0x02952: goto L02952;
    case 0x02957: goto L02957;
    case 0x02959: goto L02959;
    case 0x0295e: goto L0295e;
    case 0x0296a: goto L0296a;
    case 0x02971: goto L02971;
    case 0x02974: goto L02974;
    case 0x02981: goto L02981;
    case 0x02987: goto L02987;
    case 0x02992: goto L02992;
    case 0x02995: goto L02995;
    case 0x0299b: goto L0299b;
    case 0x0299d: goto L0299d;
    case 0x029a4: goto L029a4;
    case 0x029b4: goto L029b4;
    case 0x029bb: goto L029bb;
    case 0x029c3: goto L029c3;
    case 0x029cd: goto L029cd;
    case 0x029d1: goto L029d1;
    case 0x029d4: goto L029d4;
    case 0x029f9: goto L029f9;
    case 0x029fc: goto L029fc;
    case 0x029fe: goto L029fe;
    case 0x02a01: goto L02a01;
    case 0x02a06: goto L02a06;
    case 0x02a15: goto L02a15;
    case 0x02a51: goto L02a51;
    case 0x02a55: goto L02a55;
    case 0x02a65: goto L02a65;
    case 0x02a69: goto L02a69;
    case 0x02a92: goto L02a92;
    case 0x02a97: goto L02a97;
    case 0x02a99: goto L02a99;
    case 0x02a9e: goto L02a9e;
    case 0x02a9f: goto L02a9f;
    case 0x02aa7: goto L02aa7;
    case 0x02aad: goto L02aad;
    case 0x02aae: goto L02aae;
    case 0x02ab1: goto L02ab1;
    case 0x02ab3: goto L02ab3;
    case 0x02ab6: goto L02ab6;
    case 0x02ab8: goto L02ab8;
    case 0x02ac5: goto L02ac5;
    case 0x02aca: goto L02aca;
    case 0x02ace: goto L02ace;
    case 0x02ad0: goto L02ad0;
    case 0x02ad2: goto L02ad2;
    case 0x02ad3: goto L02ad3;
    case 0x02ad4: goto L02ad4;
    case 0x02ad7: goto L02ad7;
    case 0x02ada: goto L02ada;
    case 0x02adc: goto L02adc;
    case 0x02ade: goto L02ade;
    case 0x02ae0: goto L02ae0;
    case 0x02ae1: goto L02ae1;
    case 0x02ae2: goto L02ae2;
    case 0x02ae3: goto L02ae3;
    case 0x02ae6: goto L02ae6;
    case 0x02b84: goto L02b84;
    case 0x02b90: goto L02b90;
    case 0x02b92: goto L02b92;
    case 0x02b9b: goto L02b9b;
    case 0x02b9d: goto L02b9d;
    case 0x02ba5: goto L02ba5;
    case 0x02bab: goto L02bab;
    case 0x02bae: goto L02bae;
    case 0x02bb0: goto L02bb0;
    case 0x02bb4: goto L02bb4;
    case 0x02bb7: goto L02bb7;
    case 0x02bbc: goto L02bbc;
    case 0x02c36: goto L02c36;
    case 0x02c3a: goto L02c3a;
    case 0x02c3c: goto L02c3c;
    case 0x02c41: goto L02c41;
    case 0x02c47: goto L02c47;
    case 0x02c49: goto L02c49;
    case 0x02c4c: goto L02c4c;
    case 0x02c52: goto L02c52;
    case 0x02c54: goto L02c54;
    case 0x02c5f: goto L02c5f;
    case 0x02c6e: goto L02c6e;
    case 0x02c70: goto L02c70;
    case 0x02c7f: goto L02c7f;
    case 0x02c81: goto L02c81;
    case 0x02c8e: goto L02c8e;
    case 0x02ca8: goto L02ca8;
    case 0x02cae: goto L02cae;
    case 0x02cb9: goto L02cb9;
    case 0x02cbe: goto L02cbe;
    case 0x02cce: goto L02cce;
    case 0x02cd3: goto L02cd3;
    case 0x02cd6: goto L02cd6;
    case 0x02cd8: goto L02cd8;
    case 0x02cda: goto L02cda;
    case 0x02cf1: goto L02cf1;
    case 0x02cf8: goto L02cf8;
    case 0x02cfd: goto L02cfd;
    case 0x02d00: goto L02d00;
    case 0x02d08: goto L02d08;
    case 0x02d0d: goto L02d0d;
    case 0x02d14: goto L02d14;
    case 0x02d18: goto L02d18;
    case 0x02d1c: goto L02d1c;
    case 0x02d1f: goto L02d1f;
    case 0x02d23: goto L02d23;
    case 0x02d27: goto L02d27;
    case 0x02d29: goto L02d29;
    case 0x02d2e: goto L02d2e;
    case 0x02d35: goto L02d35;
    case 0x02d3c: goto L02d3c;
    case 0x02d44: goto L02d44;
    case 0x02d46: goto L02d46;
    case 0x02d47: goto L02d47;
    case 0x02d52: goto L02d52;
    case 0x02e12: goto L02e12;
    case 0x02e15: goto L02e15;
    case 0x02e27: goto L02e27;
    case 0x02e2c: goto L02e2c;
    case 0x02e39: goto L02e39;
    case 0x02e44: goto L02e44;
    case 0x02e49: goto L02e49;
    case 0x02e54: goto L02e54;
    case 0x02e88: goto L02e88;
    case 0x02e8e: goto L02e8e;
    case 0x02e92: goto L02e92;
    case 0x02e97: goto L02e97;
    case 0x02ea4: goto L02ea4;
    case 0x02eb1: goto L02eb1;
    case 0x02eb3: goto L02eb3;
    case 0x02eb4: goto L02eb4;
    case 0x02eb8: goto L02eb8;
    case 0x02ebf: goto L02ebf;
    case 0x02eda: goto L02eda;
    case 0x02ef2: goto L02ef2;
    case 0x02ef5: goto L02ef5;
    case 0x02ef8: goto L02ef8;
    case 0x02efb: goto L02efb;
    case 0x02efe: goto L02efe;
    case 0x02f01: goto L02f01;
    case 0x02f0e: goto L02f0e;
    case 0x02f10: goto L02f10;
    case 0x02f19: goto L02f19;
    case 0x02f1b: goto L02f1b;
    case 0x02f24: goto L02f24;
    case 0x02f39: goto L02f39;
    case 0x02f41: goto L02f41;
    case 0x02f4d: goto L02f4d;
    case 0x02f51: goto L02f51;
    case 0x02f54: goto L02f54;
    case 0x02f58: goto L02f58;
    case 0x02f5c: goto L02f5c;
    case 0x02f5f: goto L02f5f;
    case 0x02f62: goto L02f62;
    case 0x02f65: goto L02f65;
    case 0x02f68: goto L02f68;
    case 0x02f6e: goto L02f6e;
    case 0x02f71: goto L02f71;
    case 0x02f78: goto L02f78;
    case 0x02f7a: goto L02f7a;
    case 0x02f7c: goto L02f7c;
    case 0x02f8a: goto L02f8a;
    case 0x02f8c: goto L02f8c;
    case 0x02f8d: goto L02f8d;
    case 0x02f8e: goto L02f8e;
    case 0x02f90: goto L02f90;
    case 0x02f95: goto L02f95;
    case 0x02f96: goto L02f96;
    case 0x02f99: goto L02f99;
    case 0x02f9c: goto L02f9c;
    case 0x02f9d: goto L02f9d;
    case 0x02f9e: goto L02f9e;
    case 0x02fa0: goto L02fa0;
    case 0x02fb3: goto L02fb3;
    case 0x02fb6: goto L02fb6;
    case 0x02fb9: goto L02fb9;
    case 0x02fbc: goto L02fbc;
    case 0x02fbf: goto L02fbf;
    case 0x03041: goto L03041;
    case 0x03044: goto L03044;
    case 0x0304c: goto L0304c;
    case 0x0304d: goto L0304d;
    case 0x03050: goto L03050;
    case 0x03052: goto L03052;
    case 0x03055: goto L03055;
    case 0x03057: goto L03057;
    case 0x0305a: goto L0305a;
    case 0x0305d: goto L0305d;
    case 0x03080: goto L03080;
    case 0x03083: goto L03083;
    case 0x03094: goto L03094;
    case 0x030c0: goto L030c0;
    case 0x0310c: goto L0310c;
    case 0x03142: goto L03142;
    case 0x03144: goto L03144;
    case 0x03149: goto L03149;
    case 0x0314d: goto L0314d;
    case 0x03152: goto L03152;
    case 0x03157: goto L03157;
    case 0x0316c: goto L0316c;
    case 0x0316e: goto L0316e;
    case 0x03173: goto L03173;
    case 0x03197: goto L03197;
    case 0x0319f: goto L0319f;
    case 0x031a1: goto L031a1;
    case 0x031a5: goto L031a5;
    case 0x031a9: goto L031a9;
    case 0x031ad: goto L031ad;
    case 0x031b0: goto L031b0;
    case 0x031b4: goto L031b4;
    case 0x031c1: goto L031c1;
    case 0x031d0: goto L031d0;
    case 0x031d2: goto L031d2;
    case 0x031d5: goto L031d5;
    case 0x031da: goto L031da;
    case 0x031de: goto L031de;
    case 0x031e2: goto L031e2;
    case 0x031eb: goto L031eb;
    case 0x03214: goto L03214;
    case 0x03219: goto L03219;
    case 0x0321b: goto L0321b;
    case 0x03230: goto L03230;
    case 0x03233: goto L03233;
    case 0x03239: goto L03239;
    case 0x03240: goto L03240;
    case 0x0324e: goto L0324e;
    case 0x0325a: goto L0325a;
    case 0x0325e: goto L0325e;
    case 0x0326c: goto L0326c;
    case 0x03274: goto L03274;
    case 0x03277: goto L03277;
    case 0x0327d: goto L0327d;
    case 0x03283: goto L03283;
    case 0x03289: goto L03289;
    case 0x0328f: goto L0328f;
    case 0x03295: goto L03295;
    case 0x032c6: goto L032c6;
    case 0x032c9: goto L032c9;
    case 0x032cd: goto L032cd;
    case 0x032d3: goto L032d3;
    case 0x032d5: goto L032d5;
    case 0x032da: goto L032da;
    case 0x032e7: goto L032e7;
    case 0x032ec: goto L032ec;
    case 0x0330c: goto L0330c;
    case 0x0330e: goto L0330e;
    case 0x03312: goto L03312;
    case 0x0331a: goto L0331a;
    case 0x0331e: goto L0331e;
    case 0x03322: goto L03322;
    case 0x03325: goto L03325;
    case 0x0332d: goto L0332d;
    case 0x03334: goto L03334;
    case 0x03336: goto L03336;
    case 0x03339: goto L03339;
    case 0x0333b: goto L0333b;
    case 0x0333e: goto L0333e;
    case 0x03340: goto L03340;
    case 0x03343: goto L03343;
    case 0x03345: goto L03345;
    case 0x03348: goto L03348;
    case 0x0334e: goto L0334e;
    case 0x03353: goto L03353;
    case 0x0335b: goto L0335b;
    case 0x03368: goto L03368;
    case 0x0336e: goto L0336e;
    case 0x0337a: goto L0337a;
    case 0x03383: goto L03383;
    case 0x03385: goto L03385;
    case 0x03389: goto L03389;
    case 0x0338b: goto L0338b;
    case 0x0338f: goto L0338f;
    case 0x0339f: goto L0339f;
    case 0x033af: goto L033af;
    case 0x033b9: goto L033b9;
    case 0x033bc: goto L033bc;
    case 0x033c5: goto L033c5;
    case 0x033dd: goto L033dd;
    case 0x033e1: goto L033e1;
    case 0x033e2: goto L033e2;
    case 0x033ea: goto L033ea;
    case 0x033f8: goto L033f8;
    case 0x03414: goto L03414;
    case 0x0341c: goto L0341c;
    case 0x03433: goto L03433;
    case 0x0343b: goto L0343b;
    case 0x0343e: goto L0343e;
    case 0x0344e: goto L0344e;
    case 0x03457: goto L03457;
    case 0x03467: goto L03467;
    case 0x03474: goto L03474;
    case 0x03477: goto L03477;
    case 0x03486: goto L03486;
    case 0x0348d: goto L0348d;
    case 0x03496: goto L03496;
    case 0x0349b: goto L0349b;
    case 0x034a8: goto L034a8;
    case 0x034b0: goto L034b0;
    case 0x034bb: goto L034bb;
    case 0x034c3: goto L034c3;
    case 0x034e1: goto L034e1;
    case 0x034ef: goto L034ef;
    case 0x034f2: goto L034f2;
    case 0x03511: goto L03511;
    case 0x0351b: goto L0351b;
    case 0x03525: goto L03525;
    case 0x0352a: goto L0352a;
    case 0x03535: goto L03535;
    case 0x03543: goto L03543;
    case 0x03551: goto L03551;
    case 0x03567: goto L03567;
    case 0x0356d: goto L0356d;
    case 0x0357b: goto L0357b;
    case 0x03583: goto L03583;
    case 0x0358a: goto L0358a;
    case 0x03593: goto L03593;
    case 0x035a2: goto L035a2;
    case 0x035b2: goto L035b2;
    case 0x035ba: goto L035ba;
    case 0x035c2: goto L035c2;
    case 0x035c4: goto L035c4;
    case 0x035da: goto L035da;
    case 0x035e2: goto L035e2;
    case 0x035e7: goto L035e7;
    case 0x035eb: goto L035eb;
    case 0x035ee: goto L035ee;
    case 0x03614: goto L03614;
    case 0x03616: goto L03616;
    case 0x0361f: goto L0361f;
    case 0x03621: goto L03621;
    case 0x03628: goto L03628;
    case 0x0362a: goto L0362a;
    case 0x03635: goto L03635;
    case 0x03642: goto L03642;
    case 0x03649: goto L03649;
    case 0x0364d: goto L0364d;
    case 0x03650: goto L03650;
    case 0x03652: goto L03652;
    case 0x03655: goto L03655;
    case 0x03658: goto L03658;
    case 0x0365a: goto L0365a;
    case 0x0365e: goto L0365e;
    case 0x03662: goto L03662;
    case 0x03671: goto L03671;
    case 0x03672: goto L03672;
    case 0x0367c: goto L0367c;
    case 0x0368d: goto L0368d;
    case 0x036ac: goto L036ac;
    case 0x036af: goto L036af;
    case 0x036b1: goto L036b1;
    case 0x036b4: goto L036b4;
    case 0x036b9: goto L036b9;
    case 0x036be: goto L036be;
    case 0x036c3: goto L036c3;
    case 0x036c5: goto L036c5;
    case 0x036c8: goto L036c8;
    case 0x036ca: goto L036ca;
    case 0x036d1: goto L036d1;
    case 0x036de: goto L036de;
    case 0x036f2: goto L036f2;
    case 0x03700: goto L03700;
    case 0x0370d: goto L0370d;
    case 0x03710: goto L03710;
    case 0x03715: goto L03715;
    case 0x0371c: goto L0371c;
    case 0x0371e: goto L0371e;
    case 0x03722: goto L03722;
    case 0x03726: goto L03726;
    case 0x03728: goto L03728;
    case 0x0372f: goto L0372f;
    case 0x03736: goto L03736;
    case 0x0373d: goto L0373d;
    case 0x03740: goto L03740;
    case 0x03743: goto L03743;
    case 0x0374a: goto L0374a;
    case 0x0374d: goto L0374d;
    case 0x03750: goto L03750;
    case 0x03755: goto L03755;
    case 0x03760: goto L03760;
    case 0x0376e: goto L0376e;
    case 0x03781: goto L03781;
    case 0x0378c: goto L0378c;
    case 0x0378f: goto L0378f;
    case 0x03793: goto L03793;
    case 0x0379b: goto L0379b;
    case 0x0379f: goto L0379f;
    case 0x037a3: goto L037a3;
    case 0x037a8: goto L037a8;
    case 0x037af: goto L037af;
    case 0x037b6: goto L037b6;
    case 0x037b8: goto L037b8;
    case 0x037b9: goto L037b9;
    case 0x037c1: goto L037c1;
    case 0x037c3: goto L037c3;
    case 0x037d1: goto L037d1;
    case 0x037e7: goto L037e7;
    case 0x037ee: goto L037ee;
    case 0x037f2: goto L037f2;
    case 0x03801: goto L03801;
    case 0x03808: goto L03808;
    case 0x0380b: goto L0380b;
    case 0x0380f: goto L0380f;
    case 0x03825: goto L03825;
    case 0x03828: goto L03828;
    case 0x03833: goto L03833;
    case 0x03837: goto L03837;
    case 0x03841: goto L03841;
    case 0x03857: goto L03857;
    case 0x03862: goto L03862;
    case 0x03865: goto L03865;
    case 0x03873: goto L03873;
    case 0x03877: goto L03877;
    case 0x0387b: goto L0387b;
    case 0x03886: goto L03886;
    case 0x038ae: goto L038ae;
    case 0x038b1: goto L038b1;
    case 0x038b8: goto L038b8;
    case 0x038c2: goto L038c2;
    case 0x03906: goto L03906;
    case 0x0390d: goto L0390d;
    case 0x03912: goto L03912;
    case 0x0394f: goto L0394f;
    case 0x03956: goto L03956;
    case 0x0396a: goto L0396a;
    case 0x03979: goto L03979;
    case 0x03984: goto L03984;
    case 0x0398e: goto L0398e;
    case 0x0398f: goto L0398f;
    case 0x0399a: goto L0399a;
    case 0x039a7: goto L039a7;
    case 0x039b3: goto L039b3;
    case 0x039b8: goto L039b8;
    case 0x039c9: goto L039c9;
    case 0x039eb: goto L039eb;
    case 0x039f3: goto L039f3;
    case 0x03a00: goto L03a00;
    case 0x03a05: goto L03a05;
    case 0x03a3a: goto L03a3a;
    case 0x03a3e: goto L03a3e;
    case 0x03a40: goto L03a40;
    case 0x03a4d: goto L03a4d;
    case 0x03a52: goto L03a52;
    case 0x03a5f: goto L03a5f;
    case 0x03a61: goto L03a61;
    case 0x03a6b: goto L03a6b;
    case 0x03a72: goto L03a72;
    case 0x03a74: goto L03a74;
    case 0x03a76: goto L03a76;
    case 0x03a78: goto L03a78;
    case 0x03a7a: goto L03a7a;
    case 0x03a7e: goto L03a7e;
    case 0x03a85: goto L03a85;
    case 0x03a8b: goto L03a8b;
    case 0x03ae5: goto L03ae5;
    case 0x03b26: goto L03b26;
    case 0x03b7a: goto L03b7a;
    case 0x03b80: goto L03b80;
    case 0x03b87: goto L03b87;
    case 0x03b90: goto L03b90;
    case 0x03b92: goto L03b92;
    case 0x03b9b: goto L03b9b;
    case 0x03b9e: goto L03b9e;
    case 0x03bab: goto L03bab;
    case 0x03baf: goto L03baf;
    case 0x03bb2: goto L03bb2;
    case 0x03bb9: goto L03bb9;
    case 0x03bc2: goto L03bc2;
    case 0x03bc7: goto L03bc7;
    case 0x03bcc: goto L03bcc;
    case 0x03bcf: goto L03bcf;
    case 0x03bd2: goto L03bd2;
    case 0x03bdb: goto L03bdb;
    case 0x03bde: goto L03bde;
    case 0x03bf1: goto L03bf1;
    case 0x03c46: goto L03c46;
    case 0x03c5a: goto L03c5a;
    case 0x03c67: goto L03c67;
    case 0x03c70: goto L03c70;
    case 0x03c72: goto L03c72;
    case 0x03c75: goto L03c75;
    case 0x03c77: goto L03c77;
    case 0x03c7f: goto L03c7f;
    case 0x03c86: goto L03c86;
    case 0x03c8a: goto L03c8a;
    case 0x03c8f: goto L03c8f;
    case 0x03c9c: goto L03c9c;
    case 0x03ca7: goto L03ca7;
    case 0x03cac: goto L03cac;
    case 0x03caf: goto L03caf;
    case 0x03cb1: goto L03cb1;
    case 0x03cb4: goto L03cb4;
    case 0x03cba: goto L03cba;
    case 0x03cbc: goto L03cbc;
    case 0x03cbe: goto L03cbe;
    case 0x03cc2: goto L03cc2;
    case 0x03cc5: goto L03cc5;
    case 0x03cc7: goto L03cc7;
    case 0x03cc8: goto L03cc8;
    case 0x03cd0: goto L03cd0;
    case 0x03ce2: goto L03ce2;
    case 0x03ce6: goto L03ce6;
    case 0x03cec: goto L03cec;
    case 0x03cee: goto L03cee;
    case 0x03cf6: goto L03cf6;
    case 0x03cfa: goto L03cfa;
    case 0x03cfd: goto L03cfd;
    case 0x03d01: goto L03d01;
    case 0x03d05: goto L03d05;
    case 0x03d0c: goto L03d0c;
    case 0x03d0f: goto L03d0f;
    case 0x03d15: goto L03d15;
    case 0x03d19: goto L03d19;
    case 0x03d1d: goto L03d1d;
    case 0x03d21: goto L03d21;
    case 0x03d25: goto L03d25;
    case 0x03d33: goto L03d33;
    case 0x03d3a: goto L03d3a;
    case 0x03d3c: goto L03d3c;
    case 0x03d40: goto L03d40;
    case 0x03d47: goto L03d47;
    case 0x03d48: goto L03d48;
    case 0x03d7c: goto L03d7c;
    case 0x03d97: goto L03d97;
    case 0x03d9e: goto L03d9e;
    case 0x03da8: goto L03da8;
    case 0x03db3: goto L03db3;
    case 0x03db6: goto L03db6;
    case 0x03dbb: goto L03dbb;
    case 0x03dc2: goto L03dc2;
    case 0x03dc9: goto L03dc9;
    case 0x03dd4: goto L03dd4;
    case 0x03dd7: goto L03dd7;
    case 0x03dda: goto L03dda;
    case 0x03ddc: goto L03ddc;
    case 0x03ddf: goto L03ddf;
    case 0x03de2: goto L03de2;
    case 0x03de3: goto L03de3;
    case 0x03de6: goto L03de6;
    case 0x03de9: goto L03de9;
    case 0x03dea: goto L03dea;
    case 0x03df8: goto L03df8;
    case 0x03df9: goto L03df9;
    case 0x03dfe: goto L03dfe;
    case 0x03e04: goto L03e04;
    case 0x03e0c: goto L03e0c;
    case 0x03e0d: goto L03e0d;
    case 0x03e35: goto L03e35;
    case 0x03e43: goto L03e43;
    case 0x03e51: goto L03e51;
    case 0x03e54: goto L03e54;
    case 0x03e57: goto L03e57;
    case 0x03e59: goto L03e59;
    case 0x03e5f: goto L03e5f;
    case 0x03e61: goto L03e61;
    case 0x03e64: goto L03e64;
    case 0x03e68: goto L03e68;
    case 0x03e6d: goto L03e6d;
    case 0x03e89: goto L03e89;
    case 0x03e8c: goto L03e8c;
    case 0x03e92: goto L03e92;
    case 0x03e9e: goto L03e9e;
    case 0x03ea2: goto L03ea2;
    case 0x03eb2: goto L03eb2;
    case 0x03ebb: goto L03ebb;
    case 0x03ebe: goto L03ebe;
    case 0x03ec0: goto L03ec0;
    case 0x03ec2: goto L03ec2;
    case 0x03ec6: goto L03ec6;
    case 0x03ec9: goto L03ec9;
    case 0x03ecb: goto L03ecb;
    case 0x03ecd: goto L03ecd;
    case 0x03ecf: goto L03ecf;
    case 0x03ed4: goto L03ed4;
    case 0x03ed7: goto L03ed7;
    case 0x03ed9: goto L03ed9;
    case 0x03edb: goto L03edb;
    case 0x03ee5: goto L03ee5;
    case 0x03ee6: goto L03ee6;
    case 0x03ef2: goto L03ef2;
    case 0x03f04: goto L03f04;
    case 0x03f80: goto L03f80;
    case 0x03f88: goto L03f88;
    case 0x03f91: goto L03f91;
    case 0x03f93: goto L03f93;
    case 0x03f95: goto L03f95;
    case 0x03f97: goto L03f97;
    case 0x03f99: goto L03f99;
    case 0x03f9b: goto L03f9b;
    case 0x03fa0: goto L03fa0;
    case 0x03fa2: goto L03fa2;
    case 0x03faa: goto L03faa;
    case 0x03fad: goto L03fad;
    case 0x03fcc: goto L03fcc;
    case 0x03fce: goto L03fce;
    case 0x03fd1: goto L03fd1;
    case 0x03fd2: goto L03fd2;
    case 0x03fd3: goto L03fd3;
    case 0x03fd7: goto L03fd7;
    case 0x03ff6: goto L03ff6;
    case 0x04002: goto L04002;
    case 0x04009: goto L04009;
    case 0x0400c: goto L0400c;
    case 0x0400e: goto L0400e;
    case 0x04022: goto L04022;
    case 0x0403e: goto L0403e;
    case 0x04042: goto L04042;
    case 0x0404c: goto L0404c;
    case 0x0404d: goto L0404d;
    case 0x04050: goto L04050;
    case 0x04052: goto L04052;
    case 0x04054: goto L04054;
    case 0x04056: goto L04056;
    case 0x04058: goto L04058;
    case 0x0405a: goto L0405a;
    case 0x0405c: goto L0405c;
    case 0x0405e: goto L0405e;
    case 0x04060: goto L04060;
    case 0x04062: goto L04062;
    case 0x04065: goto L04065;
    case 0x04067: goto L04067;
    case 0x04068: goto L04068;
    case 0x0406a: goto L0406a;
    case 0x0406d: goto L0406d;
    case 0x04087: goto L04087;
    case 0x0408d: goto L0408d;
    case 0x0408f: goto L0408f;
    case 0x04093: goto L04093;
    case 0x04097: goto L04097;
    case 0x04098: goto L04098;
    case 0x04099: goto L04099;
    case 0x0409c: goto L0409c;
    case 0x0409e: goto L0409e;
    case 0x040a0: goto L040a0;
    case 0x040a2: goto L040a2;
    case 0x040a3: goto L040a3;
    case 0x040a5: goto L040a5;
    case 0x040a7: goto L040a7;
    case 0x040a9: goto L040a9;
    case 0x040ab: goto L040ab;
    case 0x040af: goto L040af;
    case 0x040b3: goto L040b3;
    case 0x040b6: goto L040b6;
    case 0x040b8: goto L040b8;
    case 0x040bc: goto L040bc;
    case 0x040c0: goto L040c0;
    case 0x040c4: goto L040c4;
    case 0x040c6: goto L040c6;
    case 0x040c8: goto L040c8;
    case 0x040c9: goto L040c9;
    case 0x040d3: goto L040d3;
    case 0x040d6: goto L040d6;
    case 0x040de: goto L040de;
    case 0x040e0: goto L040e0;
    case 0x040e6: goto L040e6;
    case 0x040f0: goto L040f0;
    case 0x040f1: goto L040f1;
    case 0x040f2: goto L040f2;
    case 0x040fa: goto L040fa;
    case 0x04100: goto L04100;
    case 0x04107: goto L04107;
    case 0x0410f: goto L0410f;
    case 0x04116: goto L04116;
    case 0x0411c: goto L0411c;
    case 0x04120: goto L04120;
    case 0x04138: goto L04138;
    case 0x0413a: goto L0413a;
    case 0x0413c: goto L0413c;
    case 0x04140: goto L04140;
    case 0x04141: goto L04141;
    case 0x04142: goto L04142;
    case 0x0415d: goto L0415d;
    case 0x04164: goto L04164;
    case 0x04168: goto L04168;
    case 0x0416a: goto L0416a;
    case 0x0416d: goto L0416d;
    case 0x0416f: goto L0416f;
    case 0x04172: goto L04172;
    case 0x04183: goto L04183;
    case 0x04189: goto L04189;
    case 0x0418c: goto L0418c;
    case 0x0418e: goto L0418e;
    case 0x04191: goto L04191;
    case 0x04194: goto L04194;
    case 0x04198: goto L04198;
    case 0x0419b: goto L0419b;
    case 0x041a8: goto L041a8;
    case 0x041ab: goto L041ab;
    case 0x041ad: goto L041ad;
    case 0x041b1: goto L041b1;
    case 0x041b3: goto L041b3;
    case 0x041b6: goto L041b6;
    case 0x041be: goto L041be;
    case 0x041bf: goto L041bf;
    case 0x041c8: goto L041c8;
    case 0x041cb: goto L041cb;
    case 0x041d0: goto L041d0;
    case 0x041d3: goto L041d3;
    case 0x041d7: goto L041d7;
    case 0x041dc: goto L041dc;
    case 0x041df: goto L041df;
    case 0x041e3: goto L041e3;
    case 0x041e6: goto L041e6;
    case 0x041fa: goto L041fa;
    case 0x04207: goto L04207;
    case 0x0421d: goto L0421d;
    case 0x04225: goto L04225;
    case 0x04227: goto L04227;
    case 0x04229: goto L04229;
    case 0x0446a: goto L0446a;
    case 0x0446b: goto L0446b;
    case 0x0446c: goto L0446c;
    case 0x0446d: goto L0446d;
    case 0x04470: goto L04470;
    case 0x04473: goto L04473;
    case 0x04475: goto L04475;
    case 0x04477: goto L04477;
    case 0x0447a: goto L0447a;
    case 0x0447e: goto L0447e;
    case 0x04480: goto L04480;
    case 0x04482: goto L04482;
    case 0x04483: goto L04483;
    case 0x04485: goto L04485;
    case 0x04487: goto L04487;
    case 0x0448a: goto L0448a;
    case 0x0448c: goto L0448c;
    case 0x0448d: goto L0448d;
    case 0x0448f: goto L0448f;
    case 0x04491: goto L04491;
    case 0x04493: goto L04493;
    case 0x04497: goto L04497;
    case 0x04499: goto L04499;
    case 0x0449b: goto L0449b;
    case 0x0449c: goto L0449c;
    case 0x0449e: goto L0449e;
    case 0x044a0: goto L044a0;
    case 0x044a2: goto L044a2;
    case 0x044a3: goto L044a3;
    case 0x044a4: goto L044a4;
    case 0x044a5: goto L044a5;
    case 0x044b3: goto L044b3;
    case 0x044be: goto L044be;
    case 0x044c1: goto L044c1;
    case 0x044cb: goto L044cb;
    case 0x044d4: goto L044d4;
    case 0x044d6: goto L044d6;
    case 0x044d7: goto L044d7;
    case 0x044da: goto L044da;
    case 0x044dc: goto L044dc;
    case 0x044de: goto L044de;
    case 0x044e0: goto L044e0;
    case 0x044e3: goto L044e3;
    case 0x044e5: goto L044e5;
    case 0x044ec: goto L044ec;
    case 0x044ee: goto L044ee;
    case 0x044ef: goto L044ef;
    case 0x044f0: goto L044f0;
    case 0x044f3: goto L044f3;
    case 0x044f5: goto L044f5;
    case 0x044ff: goto L044ff;
    case 0x0450c: goto L0450c;
    case 0x0450f: goto L0450f;
    case 0x04515: goto L04515;
    case 0x04519: goto L04519;
    case 0x04522: goto L04522;
    case 0x04527: goto L04527;
    case 0x0452d: goto L0452d;
    case 0x0452f: goto L0452f;
    case 0x04538: goto L04538;
    case 0x0453f: goto L0453f;
    case 0x0454e: goto L0454e;
    case 0x0455d: goto L0455d;
    case 0x04560: goto L04560;
    case 0x04563: goto L04563;
    case 0x04566: goto L04566;
    case 0x0458e: goto L0458e;
    case 0x0458f: goto L0458f;
    case 0x04591: goto L04591;
    case 0x04593: goto L04593;
    case 0x04598: goto L04598;
    case 0x0459a: goto L0459a;
    case 0x0459b: goto L0459b;
    case 0x0459c: goto L0459c;
    case 0x0459f: goto L0459f;
    case 0x045a3: goto L045a3;
    case 0x045a5: goto L045a5;
    case 0x045a9: goto L045a9;
    case 0x045ab: goto L045ab;
    case 0x045ae: goto L045ae;
    case 0x045b1: goto L045b1;
    case 0x045b3: goto L045b3;
    case 0x045b5: goto L045b5;
    case 0x045b6: goto L045b6;
    case 0x045b7: goto L045b7;
    case 0x045ba: goto L045ba;
    case 0x045bd: goto L045bd;
    case 0x045c1: goto L045c1;
    case 0x045c5: goto L045c5;
    case 0x045c7: goto L045c7;
    case 0x045cb: goto L045cb;
    case 0x045cc: goto L045cc;
    case 0x045e0: goto L045e0;
    case 0x045e9: goto L045e9;
    case 0x045f1: goto L045f1;
    case 0x045f3: goto L045f3;
    case 0x045f7: goto L045f7;
    case 0x04604: goto L04604;
    case 0x0460e: goto L0460e;
    case 0x0460f: goto L0460f;
    case 0x04612: goto L04612;
    case 0x04614: goto L04614;
    case 0x04617: goto L04617;
    case 0x04618: goto L04618;
    case 0x0461a: goto L0461a;
    case 0x0461e: goto L0461e;
    case 0x04620: goto L04620;
    case 0x04625: goto L04625;
    case 0x04626: goto L04626;
    case 0x04627: goto L04627;
    case 0x0462a: goto L0462a;
    case 0x0463a: goto L0463a;
    case 0x0464f: goto L0464f;
    case 0x04650: goto L04650;
    case 0x04651: goto L04651;
    case 0x04652: goto L04652;
    case 0x04653: goto L04653;
    case 0x04654: goto L04654;
    case 0x04655: goto L04655;
    case 0x04656: goto L04656;
    case 0x04658: goto L04658;
    case 0x0465a: goto L0465a;
    case 0x0465d: goto L0465d;
    case 0x0465f: goto L0465f;
    case 0x04660: goto L04660;
    case 0x04661: goto L04661;
    case 0x04662: goto L04662;
    case 0x04665: goto L04665;
    case 0x04668: goto L04668;
    case 0x04669: goto L04669;
    case 0x0466a: goto L0466a;
    case 0x0466c: goto L0466c;
    case 0x0466e: goto L0466e;
    case 0x0466f: goto L0466f;
    case 0x04670: goto L04670;
    case 0x04671: goto L04671;
    case 0x04672: goto L04672;
    case 0x04673: goto L04673;
    case 0x04674: goto L04674;
    case 0x04675: goto L04675;
    case 0x04676: goto L04676;
    case 0x04678: goto L04678;
    case 0x0467b: goto L0467b;
    case 0x0467f: goto L0467f;
    case 0x04681: goto L04681;
    case 0x04685: goto L04685;
    case 0x04687: goto L04687;
    case 0x04688: goto L04688;
    case 0x0468a: goto L0468a;
    case 0x0468d: goto L0468d;
    case 0x0468e: goto L0468e;
    case 0x04690: goto L04690;
    case 0x04692: goto L04692;
    case 0x04693: goto L04693;
    case 0x04694: goto L04694;
    case 0x04695: goto L04695;
    case 0x04696: goto L04696;
    case 0x0469a: goto L0469a;
    case 0x0469d: goto L0469d;
    case 0x046b8: goto L046b8;
    case 0x046e3: goto L046e3;
    case 0x046ec: goto L046ec;
    case 0x047af: goto L047af;
    case 0x047bf: goto L047bf;
    case 0x047c3: goto L047c3;
    case 0x04891: goto L04891;
    case 0x04897: goto L04897;
    case 0x0489c: goto L0489c;
    case 0x048a2: goto L048a2;
    case 0x048a3: goto L048a3;
    case 0x048ba: goto L048ba;
    case 0x048cd: goto L048cd;
    case 0x048d6: goto L048d6;
    case 0x048de: goto L048de;
    case 0x048e7: goto L048e7;
    case 0x048ef: goto L048ef;
    case 0x048f8: goto L048f8;
    case 0x04900: goto L04900;
    case 0x04904: goto L04904;
    case 0x04909: goto L04909;
    case 0x04910: goto L04910;
    case 0x04942: goto L04942;
    case 0x04947: goto L04947;
    case 0x0495b: goto L0495b;
    case 0x04a8e: goto L04a8e;
    case 0x04a9a: goto L04a9a;
    case 0x04aa0: goto L04aa0;
    case 0x04aa7: goto L04aa7;
    case 0x04abd: goto L04abd;
    case 0x04b20: goto L04b20;
    case 0x04b60: goto L04b60;
    case 0x04b64: goto L04b64;
    case 0x04b65: goto L04b65;
    case 0x04b6e: goto L04b6e;
    case 0x04b70: goto L04b70;
    case 0x04b7b: goto L04b7b;
    case 0x04bf1: goto L04bf1;
    case 0x04c01: goto L04c01;
    case 0x04c12: goto L04c12;
    case 0x04c1e: goto L04c1e;
    case 0x04c24: goto L04c24;
    case 0x04c27: goto L04c27;
    case 0x04c2b: goto L04c2b;
    case 0x04c2e: goto L04c2e;
    case 0x04c59: goto L04c59;
    case 0x04c61: goto L04c61;
    case 0x04c6c: goto L04c6c;
    case 0x04c87: goto L04c87;
    case 0x04c8a: goto L04c8a;
    case 0x04cab: goto L04cab;
    case 0x04cb3: goto L04cb3;
    case 0x04cbf: goto L04cbf;
    case 0x04cc1: goto L04cc1;
    case 0x04cc4: goto L04cc4;
    case 0x04cca: goto L04cca;
    case 0x04ccd: goto L04ccd;
    case 0x04ce6: goto L04ce6;
    case 0x04cf6: goto L04cf6;
    case 0x04cfc: goto L04cfc;
    case 0x04d04: goto L04d04;
    case 0x04d0d: goto L04d0d;
    case 0x04d13: goto L04d13;
    case 0x04d1b: goto L04d1b;
    case 0x04d1d: goto L04d1d;
    case 0x04d1e: goto L04d1e;
    case 0x04d26: goto L04d26;
    case 0x04d28: goto L04d28;
    case 0x04d29: goto L04d29;
    case 0x04d2e: goto L04d2e;
    case 0x04d31: goto L04d31;
    case 0x04d36: goto L04d36;
    case 0x04d38: goto L04d38;
    case 0x04d45: goto L04d45;
    case 0x04d54: goto L04d54;
    case 0x04d83: goto L04d83;
    case 0x04d8b: goto L04d8b;
    case 0x04d90: goto L04d90;
    case 0x04d97: goto L04d97;
    case 0x04d9b: goto L04d9b;
    case 0x04da9: goto L04da9;
    case 0x04daf: goto L04daf;
    case 0x04dbc: goto L04dbc;
    case 0x04dc1: goto L04dc1;
    case 0x04dcd: goto L04dcd;
    case 0x04dce: goto L04dce;
    case 0x04dd8: goto L04dd8;
    case 0x04de0: goto L04de0;
    case 0x04de6: goto L04de6;
    case 0x04ded: goto L04ded;
    case 0x04df2: goto L04df2;
    case 0x04df4: goto L04df4;
    case 0x04df6: goto L04df6;
    case 0x04df9: goto L04df9;
    case 0x04dfd: goto L04dfd;
    case 0x04dff: goto L04dff;
    case 0x04e82: goto L04e82;
    case 0x04e86: goto L04e86;
    case 0x04e8a: goto L04e8a;
    case 0x04e8b: goto L04e8b;
    case 0x04e8c: goto L04e8c;
    case 0x04e8d: goto L04e8d;
    case 0x04e8f: goto L04e8f;
    case 0x04e90: goto L04e90;
    case 0x04e91: goto L04e91;
    case 0x04e95: goto L04e95;
    case 0x04e96: goto L04e96;
    case 0x04e97: goto L04e97;
    case 0x04e98: goto L04e98;
    case 0x04e99: goto L04e99;
    case 0x04e9a: goto L04e9a;
    case 0x04ec4: goto L04ec4;
    case 0x04ed3: goto L04ed3;
    case 0x04ed7: goto L04ed7;
    case 0x04edd: goto L04edd;
    case 0x04ee1: goto L04ee1;
    case 0x04ee4: goto L04ee4;
    case 0x04f09: goto L04f09;
    case 0x04f0c: goto L04f0c;
    case 0x04f0e: goto L04f0e;
    case 0x04f15: goto L04f15;
    case 0x04f19: goto L04f19;
    case 0x04f1e: goto L04f1e;
    case 0x04f29: goto L04f29;
    case 0x04f3f: goto L04f3f;
    case 0x04f44: goto L04f44;
    case 0x04f49: goto L04f49;
    case 0x04f4e: goto L04f4e;
    case 0x04f5f: goto L04f5f;
    case 0x04f90: goto L04f90;
    case 0x04f97: goto L04f97;
    case 0x04fad: goto L04fad;
    case 0x04fb1: goto L04fb1;
    case 0x04fb5: goto L04fb5;
    case 0x04fb9: goto L04fb9;
    case 0x04fc1: goto L04fc1;
    case 0x04fdd: goto L04fdd;
    case 0x04fe4: goto L04fe4;
    case 0x04fe5: goto L04fe5;
    case 0x04fea: goto L04fea;
    case 0x04fec: goto L04fec;
    case 0x04fef: goto L04fef;
    case 0x04ff2: goto L04ff2;
    case 0x04ff6: goto L04ff6;
    case 0x04ffa: goto L04ffa;
    case 0x04ffe: goto L04ffe;
    case 0x05002: goto L05002;
    case 0x05006: goto L05006;
    case 0x0500c: goto L0500c;
    case 0x0501b: goto L0501b;
    case 0x05022: goto L05022;
    case 0x05071: goto L05071;
    case 0x05076: goto L05076;
    case 0x05086: goto L05086;
    case 0x0508b: goto L0508b;
    case 0x0508c: goto L0508c;
    case 0x05093: goto L05093;
    case 0x0509c: goto L0509c;
    case 0x050a6: goto L050a6;
    case 0x050ab: goto L050ab;
    case 0x050ac: goto L050ac;
    case 0x050af: goto L050af;
    case 0x050b3: goto L050b3;
    case 0x050b8: goto L050b8;
    case 0x050b9: goto L050b9;
    case 0x050bd: goto L050bd;
    case 0x050c0: goto L050c0;
    case 0x050d4: goto L050d4;
    case 0x050d6: goto L050d6;
    case 0x050d9: goto L050d9;
    case 0x050e6: goto L050e6;
    case 0x050fe: goto L050fe;
    case 0x05140: goto L05140;
    case 0x05149: goto L05149;
    case 0x0514c: goto L0514c;
    case 0x05150: goto L05150;
    case 0x05154: goto L05154;
    case 0x05155: goto L05155;
    case 0x05159: goto L05159;
    case 0x0515a: goto L0515a;
    case 0x05170: goto L05170;
    case 0x05175: goto L05175;
    case 0x0517a: goto L0517a;
    case 0x0517e: goto L0517e;
    case 0x05182: goto L05182;
    case 0x0518c: goto L0518c;
    case 0x05308: goto L05308;
    case 0x0530b: goto L0530b;
    case 0x05315: goto L05315;
    case 0x0531c: goto L0531c;
    case 0x0532b: goto L0532b;
    case 0x0532f: goto L0532f;
    case 0x0533f: goto L0533f;
    case 0x05346: goto L05346;
    case 0x05349: goto L05349;
    case 0x05350: goto L05350;
    case 0x05380: goto L05380;
    case 0x0539c: goto L0539c;
    case 0x053ac: goto L053ac;
    case 0x053b7: goto L053b7;
    case 0x053d0: goto L053d0;
    case 0x053d4: goto L053d4;
    case 0x053dc: goto L053dc;
    case 0x053ee: goto L053ee;
    case 0x053f0: goto L053f0;
    case 0x053f5: goto L053f5;
    case 0x053fd: goto L053fd;
    case 0x05405: goto L05405;
    case 0x0541d: goto L0541d;
    case 0x05423: goto L05423;
    case 0x05427: goto L05427;
    case 0x0544d: goto L0544d;
    case 0x05475: goto L05475;
    case 0x0547e: goto L0547e;
    case 0x054ef: goto L054ef;
    case 0x054f2: goto L054f2;
    case 0x05504: goto L05504;
    case 0x0557d: goto L0557d;
    case 0x0558c: goto L0558c;
    case 0x05597: goto L05597;
    case 0x055ac: goto L055ac;
    case 0x055af: goto L055af;
    case 0x055b1: goto L055b1;
    case 0x05632: goto L05632;
    case 0x05639: goto L05639;
    case 0x0576a: goto L0576a;
    case 0x05806: goto L05806;
    case 0x05827: goto L05827;
    case 0x05854: goto L05854;
    case 0x058a3: goto L058a3;
    case 0x058a7: goto L058a7;
    case 0x058ab: goto L058ab;
    case 0x058af: goto L058af;
    case 0x058c5: goto L058c5;
    case 0x05949: goto L05949;
    case 0x05a8b: goto L05a8b;
    case 0x05a92: goto L05a92;
    case 0x08260: goto L08260;
    }
    if (jkey == KEY(PSPSEG, 0)) return;          /* retf to PSP:0000 (int 20h) */
    jkey = bb_unknown(jkey);
    goto dispatch;
}
