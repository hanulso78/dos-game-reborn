/* bb_ball.c - Street Sports Baseball (BALL.EXE) translated by tools/asm2c.py.  Do not edit. */
#include "cpu.h"
#include "bbvga.h"

void bb_run_ball(void)
{
    uint32_t jkey;
    CS_ = SEG(0x114e);
    goto L114e0;

/* ---- f_114e_0000 */
L114e0:
    TR(0x114e0); goto L114f2; /* 114e:0000 jmp 0x114f2 */
L114f2:
    TR(0x114f2); AX = SEG(0x20); /* 114e:0012 mov ax, 0x20 */
    TR(0x114f5); DS_ = AX; /* 114e:0015 mov ds, ax */
    TR(0x114f7); ES_ = AX; /* 114e:0017 mov es, ax */
    TR(0x114f9); AX = SEG(0x1803); /* 114e:0019 mov ax, 0x1803 */
    TR(0x114fc); WW(CS_, 0x6, AX); /* 114e:001c mov word ptr cs:[6], ax */
    TR(0x11500); DF = 0; /* 114e:0020 cld  */
    TR(0x11501); AL = 0x0; /* 114e:0021 mov al, 0 */
    TR(0x11503); DX = 0xac0b; /* 114e:0023 mov dx, 0xac0b */
    TR(0x11506); PUSH(0x0029); goto L17ef0; /* 114e:0026 call 0x17ef0 */
L11509:
    TR(0x11509); WW(DS_, 0xac14, AX); /* 114e:0029 mov word ptr [0xac14], ax */
    TR(0x1150c); if (!CF) goto L11511; /* 114e:002c jae 0x11511 */
    TR(0x1150e); goto L17f7f; /* 114e:002e jmp 0x17f7f */
L11511:
    TR(0x11511); BX = AX; /* 114e:0031 mov bx, ax */
    TR(0x11513); CX = 0x3d; /* 114e:0033 mov cx, 0x3d */
    TR(0x11516); DX = 0xabc6; /* 114e:0036 mov dx, 0xabc6 */
    TR(0x11519); PUSH(0x003c); goto L17f14; /* 114e:0039 call 0x17f14 */
L1151c:
    TR(0x1151c); if (CF) goto L11523; /* 114e:003c jb 0x11523 */
L1151e:
    TR(0x1151e); { uint16_t a_ = AX, b_ = 0x3d; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:003e cmp ax, 0x3d */
    TR(0x11521); if (ZF) goto L11526; /* 114e:0041 je 0x11526 */
L11523:
    TR(0x11523); goto L17f7f; /* 114e:0043 jmp 0x17f7f */
L11526:
    TR(0x11526); BX = RW(DS_, 0xac14); /* 114e:0046 mov bx, word ptr [0xac14] */
    TR(0x1152a); DX = 0xac0b; /* 114e:004a mov dx, 0xac0b */
    TR(0x1152d); PUSH(0x0050); goto L17f1c; /* 114e:004d call 0x17f1c */
L11530:
    TR(0x11530); if (!CF) goto L11535; /* 114e:0050 jae 0x11535 */
    TR(0x11532); goto L17f7f; /* 114e:0052 jmp 0x17f7f */
L11535:
    TR(0x11535); SI = 0xabc6; /* 114e:0055 mov si, 0xabc6 */
    TR(0x11538); DI = 0xa18a; /* 114e:0058 mov di, 0xa18a */
    TR(0x1153b); CX = 0x9; /* 114e:005b mov cx, 9 */
L1153e:
    TR(0x1153e); REP_MOVSB(DS_); /* 114e:005e rep movsb byte ptr es:[di], byte ptr [si] */
L11540:
    TR(0x11540); DI = 0xa195; /* 114e:0060 mov di, 0xa195 */
    TR(0x11543); CX = 0x9; /* 114e:0063 mov cx, 9 */
L11546:
    TR(0x11546); REP_MOVSB(DS_); /* 114e:0066 rep movsb byte ptr es:[di], byte ptr [si] */
L11548:
    TR(0x11548); AH = 0x35; /* 114e:0068 mov ah, 0x35 */
    TR(0x1154a); AL = 0x1c; /* 114e:006a mov al, 0x1c */
    TR(0x1154c); do_int(0x21); /* 114e:006c int 0x21 */
L1154e:
    TR(0x1154e); WW(CS_, 0x2, BX); /* 114e:006e mov word ptr cs:[2], bx */
    TR(0x11553); WW(CS_, 0x4, ES_); /* 114e:0073 mov word ptr cs:[4], es */
    TR(0x11558); AH = 0x25; /* 114e:0078 mov ah, 0x25 */
    TR(0x1155a); AL = 0x1c; /* 114e:007a mov al, 0x1c */
    TR(0x1155c); DX = 0x316; /* 114e:007c mov dx, 0x316 */
    TR(0x1155f); PUSH(DS_); /* 114e:007f push ds */
    TR(0x11560); PUSH(CS_); /* 114e:0080 push cs */
    TR(0x11561); DS_ = POP(); /* 114e:0081 pop ds */
    TR(0x11562); do_int(0x21); /* 114e:0082 int 0x21 */
L11564:
    TR(0x11564); DS_ = POP(); /* 114e:0084 pop ds */
    TR(0x11565); PUSH(ES_); /* 114e:0085 push es */
    TR(0x11566); AH = 0x35; /* 114e:0086 mov ah, 0x35 */
    TR(0x11568); AL = 0x9; /* 114e:0088 mov al, 9 */
    TR(0x1156a); do_int(0x21); /* 114e:008a int 0x21 */
L1156c:
    TR(0x1156c); WW(DS_, 0x9fe4, BX); /* 114e:008c mov word ptr [0x9fe4], bx */
    TR(0x11570); WW(DS_, 0x9fe6, ES_); /* 114e:0090 mov word ptr [0x9fe6], es */
    TR(0x11574); ES_ = POP(); /* 114e:0094 pop es */
    TR(0x11575); AH = 0x25; /* 114e:0095 mov ah, 0x25 */
    TR(0x11577); AL = 0x9; /* 114e:0097 mov al, 9 */
    TR(0x11579); DX = 0x2aa; /* 114e:0099 mov dx, 0x2aa */
    TR(0x1157c); PUSH(DS_); /* 114e:009c push ds */
    TR(0x1157d); PUSH(CS_); /* 114e:009d push cs */
    TR(0x1157e); DS_ = POP(); /* 114e:009e pop ds */
    TR(0x1157f); do_int(0x21); /* 114e:009f int 0x21 */
L11581:
    TR(0x11581); DS_ = POP(); /* 114e:00a1 pop ds */
    TR(0x11582); AX = 0x40; /* 114e:00a2 mov ax, 0x40 */
    TR(0x11585); ES_ = AX; /* 114e:00a5 mov es, ax */
    TR(0x11587); AH = 0xf; /* 114e:00a7 mov ah, 0xf */
    TR(0x11589); do_int(0x10); /* 114e:00a9 int 0x10 */
L1158b:
    TR(0x1158b); WB(DS_, 0x9fae, AL); /* 114e:00ab mov byte ptr [0x9fae], al */
    TR(0x1158e); WB(DS_, 0x9faf, BH); /* 114e:00ae mov byte ptr [0x9faf], bh */
    TR(0x11592); AX = RW(ES_, 0x10); /* 114e:00b2 mov ax, word ptr es:[0x10] */
    TR(0x11596); WW(DS_, 0x9fb0, AX); /* 114e:00b6 mov word ptr [0x9fb0], ax */
    TR(0x11599); AL &= 0xcf; /* 114e:00b9 and al, 0xcf */
    TR(0x1159b); AL |= 0x20; /* 114e:00bb or al, 0x20 */
    TR(0x1159d); WW(ES_, 0x10, AX); /* 114e:00bd mov word ptr es:[0x10], ax */
    TR(0x115a1); AH = 0x0; /* 114e:00c1 mov ah, 0 */
    TR(0x115a3); AL = 0x4; /* 114e:00c3 mov al, 4 */
    TR(0x115a5); do_int(0x10); /* 114e:00c5 int 0x10 */
L115a7:
    TR(0x115a7); PUSH(DS_); /* 114e:00c7 push ds */
    TR(0x115a8); ES_ = POP(); /* 114e:00c8 pop es */
    TR(0x115a9); /* 114e:00c9 cmp byte ptr [0xabf8], 0 */
    TR(0x115ae); if (RB(DS_, 0xabf8) != 0x0) goto L115cd; /* 114e:00ce jne 0x115cd */
L115b0:
    TR(0x115b0); AX = 0xad20; /* 114e:00d0 mov ax, 0xad20 */
    TR(0x115b3); WW(DS_, 0x9d28, AX); /* 114e:00d3 mov word ptr [0x9d28], ax */
    TR(0x115b6); AX = 0xad48; /* 114e:00d6 mov ax, 0xad48 */
    TR(0x115b9); WW(DS_, 0x9d2a, AX); /* 114e:00d9 mov word ptr [0x9d2a], ax */
    TR(0x115bc); AX = 0xbac2; /* 114e:00dc mov ax, 0xbac2 */
    TR(0x115bf); WW(DS_, 0x9d2c, AX); /* 114e:00df mov word ptr [0x9d2c], ax */
    TR(0x115c2); AX = 0xadc0; /* 114e:00e2 mov ax, 0xadc0 */
    TR(0x115c5); WW(DS_, 0x9d2e, AX); /* 114e:00e5 mov word ptr [0x9d2e], ax */
    TR(0x115c8); BL = 0x0; /* 114e:00e8 mov bl, 0 */
    TR(0x115ca); goto L115e7; /* 114e:00ea jmp 0x115e7 */
L115cd:
    TR(0x115cd); AX = 0xad34; /* 114e:00ed mov ax, 0xad34 */
    TR(0x115d0); WW(DS_, 0x9d28, AX); /* 114e:00f0 mov word ptr [0x9d28], ax */
    TR(0x115d3); AX = 0xad5c; /* 114e:00f3 mov ax, 0xad5c */
    TR(0x115d6); WW(DS_, 0x9d2a, AX); /* 114e:00f6 mov word ptr [0x9d2a], ax */
    TR(0x115d9); AX = 0xbf12; /* 114e:00f9 mov ax, 0xbf12 */
    TR(0x115dc); WW(DS_, 0x9d2c, AX); /* 114e:00fc mov word ptr [0x9d2c], ax */
    TR(0x115df); AX = 0xb374; /* 114e:00ff mov ax, 0xb374 */
    TR(0x115e2); WW(DS_, 0x9d2e, AX); /* 114e:0102 mov word ptr [0x9d2e], ax */
    TR(0x115e5); BL = 0x33; /* 114e:0105 mov bl, 0x33 */
L115e7:
    TR(0x115e7); AH = 0xb; /* 114e:0107 mov ah, 0xb */
    TR(0x115e9); BH = 0x1; /* 114e:0109 mov bh, 1 */
    TR(0x115eb); do_int(0x10); /* 114e:010b int 0x10 */
L115ed:
    TR(0x115ed); /* 114e:010d cmp byte ptr [0xabf9], 0x50 */
    TR(0x115f2); if (RB(DS_, 0xabf9) != 0x50) goto L115fa; /* 114e:0112 jne 0x115fa */
L115f4:
    TR(0x115f4); WW(DS_, 0xa0a8, 0x0); /* 114e:0114 mov word ptr [0xa0a8], 0 */
L115fa:
    TR(0x115fa); PUSH(0x011d); goto L15e8d; /* 114e:011a call 0x15e8d */
L115fd:
    TR(0x115fd); SI = 0x70; /* 114e:011d mov si, 0x70 */
    TR(0x11600); DI = 0xa70a; /* 114e:0120 mov di, 0xa70a */
    TR(0x11603); /* 114e:0123 cmp byte ptr [0xa737], 1 */
    TR(0x11608); if (RB(DS_, 0xa737) == 0x1) goto L1160d; /* 114e:0128 je 0x1160d */
L1160a:
    TR(0x1160a); DI = 0xa720; /* 114e:012a mov di, 0xa720 */
L1160d:
    TR(0x1160d); WW(DS_, (uint16_t)(SI + 0x9d52), DI); /* 114e:012d mov word ptr [si - 0x62ae], di */
    TR(0x11611); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:0131 mov word ptr [si - 0x62a8], 1 */
    TR(0x11617); PUSH(ES_); /* 114e:0137 push es */
    TR(0x11618); ES_ = RW(CS_, 0x6); /* 114e:0138 mov es, word ptr cs:[6] */
    TR(0x1161d); DI = RW(DS_, DI); /* 114e:013d mov di, word ptr [di] */
    TR(0x1161f); DI <<= 1; /* 114e:013f shl di, 1 */
    TR(0x11621); DI = RW(ES_, DI); /* 114e:0141 mov di, word ptr es:[di] */
    TR(0x11624); WW(DS_, (uint16_t)(SI + 0x9d54), DI); /* 114e:0144 mov word ptr [si - 0x62ac], di */
    TR(0x11628); AX = RW(ES_, DI); /* 114e:0148 mov ax, word ptr es:[di] */
    TR(0x1162b); WB(DS_, (uint16_t)(SI + 0x9d6e), AL); /* 114e:014b mov byte ptr [si - 0x6292], al */
    TR(0x1162f); WB(DS_, (uint16_t)(SI + 0x9d6f), AH); /* 114e:014f mov byte ptr [si - 0x6291], ah */
    TR(0x11633); AX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:0153 mov ax, word ptr es:[di + 2] */
    TR(0x11637); WB(DS_, (uint16_t)(SI + 0x9d60), AL); /* 114e:0157 mov byte ptr [si - 0x62a0], al */
    TR(0x1163b); WB(DS_, (uint16_t)(SI + 0x9d61), AH); /* 114e:015b mov byte ptr [si - 0x629f], ah */
    TR(0x1163f); ES_ = POP(); /* 114e:015f pop es */
    TR(0x11640); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x2); /* 114e:0160 mov byte ptr [si - 0x62a6], 2 */
    TR(0x11645); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x2); /* 114e:0165 mov byte ptr [si - 0x62a5], 2 */
    TR(0x1164a); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:016a mov byte ptr [si - 0x629c], 1 */
    TR(0x1164f); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x104); /* 114e:016f mov word ptr [si - 0x62a4], 0x104 */
    TR(0x11655); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x46); /* 114e:0175 mov word ptr [si - 0x62a2], 0x46 */
    TR(0x1165b); WB(DS_, 0xad17, 0x0); /* 114e:017b mov byte ptr [0xad17], 0 */
    TR(0x11660); WB(DS_, 0xad16, 0x0); /* 114e:0180 mov byte ptr [0xad16], 0 */
    TR(0x11665); WW(DS_, 0xa0a4, 0x0); /* 114e:0185 mov word ptr [0xa0a4], 0 */
    TR(0x1166b); WW(DS_, 0xa0a6, 0x2); /* 114e:018b mov word ptr [0xa0a6], 2 */
    TR(0x11671); WB(DS_, 0xa1a3, 0x0); /* 114e:0191 mov byte ptr [0xa1a3], 0 */
    TR(0x11676); PUSH(0x0199); goto L121d7; /* 114e:0196 call 0x121d7 */
L11679:
    TR(0x11679); PUSH(0x019c); goto L11bf8; /* 114e:0199 call 0x11bf8 */
L1167c:
    TR(0x1167c); WW(DS_, 0xa0ae, 0x3030); /* 114e:019c mov word ptr [0xa0ae], 0x3030 */
    TR(0x11682); WW(DS_, 0xa0ac, 0x3030); /* 114e:01a2 mov word ptr [0xa0ac], 0x3030 */
    TR(0x11688); WB(DS_, 0xa0cf, 0x0); /* 114e:01a8 mov byte ptr [0xa0cf], 0 */
    TR(0x1168d); WB(DS_, 0xa0d0, 0x0); /* 114e:01ad mov byte ptr [0xa0d0], 0 */
    TR(0x11692); WB(DS_, 0x9fc9, 0x1); /* 114e:01b2 mov byte ptr [0x9fc9], 1 */
    TR(0x11697); WB(DS_, 0xa07e, 0x0); /* 114e:01b7 mov byte ptr [0xa07e], 0 */
    TR(0x1169c); WB(DS_, 0xa079, 0x0); /* 114e:01bc mov byte ptr [0xa079], 0 */
    TR(0x116a1); WB(DS_, 0xa074, 0x0); /* 114e:01c1 mov byte ptr [0xa074], 0 */
    TR(0x116a6); WB(DS_, 0xa073, 0x0); /* 114e:01c6 mov byte ptr [0xa073], 0 */
    TR(0x116ab); WB(DS_, 0xabc4, 0x0); /* 114e:01cb mov byte ptr [0xabc4], 0 */
    TR(0x116b0); WB(DS_, 0xa0c9, 0x1); /* 114e:01d0 mov byte ptr [0xa0c9], 1 */
    TR(0x116b5); WB(DS_, 0xa07f, 0x0); /* 114e:01d5 mov byte ptr [0xa07f], 0 */
    TR(0x116ba); WW(DS_, 0xa080, 0x0); /* 114e:01da mov word ptr [0xa080], 0 */
    TR(0x116c0); WB(DS_, 0xa084, 0x0); /* 114e:01e0 mov byte ptr [0xa084], 0 */
    TR(0x116c5); WB(DS_, 0xa0c3, 0x0); /* 114e:01e5 mov byte ptr [0xa0c3], 0 */
    TR(0x116ca); WB(DS_, 0xa0c4, 0x0); /* 114e:01ea mov byte ptr [0xa0c4], 0 */
    TR(0x116cf); WB(DS_, 0x9fdf, 0x0); /* 114e:01ef mov byte ptr [0x9fdf], 0 */
    TR(0x116d4); WB(DS_, 0x9fcb, 0x0); /* 114e:01f4 mov byte ptr [0x9fcb], 0 */
    TR(0x116d9); WB(DS_, 0xa0cc, 0x0); /* 114e:01f9 mov byte ptr [0xa0cc], 0 */
    TR(0x116de); WB(DS_, 0xa0a0, 0x0); /* 114e:01fe mov byte ptr [0xa0a0], 0 */
L116e3:
    TR(0x116e3); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0203 test byte ptr [0xabc4], 1 */
    TR(0x116e8); if (ZF) { POLL_POINT(0x0203); goto L116e3; } /* 114e:0208 je 0x116e3 */
L116ea:
    TR(0x116ea); WB(DS_, 0xabc4, 0x0); /* 114e:020a mov byte ptr [0xabc4], 0 */
    TR(0x116ef); PUSH(0x0212); goto L1553e; /* 114e:020f call 0x1553e */
L116f2:
    TR(0x116f2); /* 114e:0212 cmp byte ptr [0xa0c9], 0 */
    TR(0x116f7); if (RB(DS_, 0xa0c9) == 0x0) goto L11702; /* 114e:0217 je 0x11702 */
L116f9:
    TR(0x116f9); PUSH(0x021c); goto L137d6; /* 114e:0219 call 0x137d6 */
L116fc:
    TR(0x116fc); PUSH(0x021f); goto L13dba; /* 114e:021c call 0x13dba */
L116ff:
    TR(0x116ff); goto L11715; /* 114e:021f jmp 0x11715 */
L11702:
    TR(0x11702); PUSH(0x0225); goto L14769; /* 114e:0222 call 0x14769 */
L11705:
    TR(0x11705); /* 114e:0225 cmp byte ptr [0xa0ca], 1 */
    TR(0x1170a); if (RB(DS_, 0xa0ca) == 0x1) goto L11712; /* 114e:022a je 0x11712 */
L1170c:
    TR(0x1170c); PUSH(0x022f); goto L14c91; /* 114e:022c call 0x14c91 */
L1170f:
    TR(0x1170f); goto L11715; /* 114e:022f jmp 0x11715 */
L11712:
    TR(0x11712); PUSH(0x0235); goto L13335; /* 114e:0232 call 0x13335 */
L11715:
    TR(0x11715); PUSH(0x0238); goto L11e47; /* 114e:0235 call 0x11e47 */
L11718:
    TR(0x11718); PUSH(0x023b); goto L11d50; /* 114e:0238 call 0x11d50 */
L1171b:
    TR(0x1171b); PUSH(0x023e); goto L16656; /* 114e:023b call 0x16656 */
L1171e:
    TR(0x1171e); PUSH(0x0241); goto L15f36; /* 114e:023e call 0x15f36 */
L11721:
    TR(0x11721); /* 114e:0241 cmp byte ptr [0xa9ad], 1 */
    TR(0x11726); if (RB(DS_, 0xa9ad) == 0x1) goto L1172a; /* 114e:0246 je 0x1172a */
L11728:
    TR(0x11728); goto L116e3; /* 114e:0248 jmp 0x116e3 */
L1172a:
    TR(0x1172a); /* 114e:024a cmp byte ptr [0xa9ae], 0 */
    TR(0x1172f); if (RB(DS_, 0xa9ae) == 0x0) goto L1173e; /* 114e:024f je 0x1173e */
    TR(0x11731); WB(DS_, 0xa9ad, 0x0); /* 114e:0251 mov byte ptr [0xa9ad], 0 */
    TR(0x11736); WB(DS_, 0xa9ae, 0x0); /* 114e:0256 mov byte ptr [0xa9ae], 0 */
    TR(0x1173b); goto L115fa; /* 114e:025b jmp 0x115fa */
L1173e:
    TR(0x1173e); AH = 0x25; /* 114e:025e mov ah, 0x25 */
    TR(0x11740); AL = 0x1c; /* 114e:0260 mov al, 0x1c */
    TR(0x11742); DX = RW(CS_, 0x2); /* 114e:0262 mov dx, word ptr cs:[2] */
    TR(0x11747); PUSH(DS_); /* 114e:0267 push ds */
    TR(0x11748); DS_ = RW(CS_, 0x4); /* 114e:0268 mov ds, word ptr cs:[4] */
    TR(0x1174d); do_int(0x21); /* 114e:026d int 0x21 */
    TR(0x1174f); DS_ = POP(); /* 114e:026f pop ds */
    TR(0x11750); AX = 0x40; /* 114e:0270 mov ax, 0x40 */
    TR(0x11753); ES_ = AX; /* 114e:0273 mov es, ax */
    TR(0x11755); AX = RW(DS_, 0x9fb0); /* 114e:0275 mov ax, word ptr [0x9fb0] */
    TR(0x11758); WW(ES_, 0x10, AX); /* 114e:0278 mov word ptr es:[0x10], ax */
    TR(0x1175c); AL = RB(DS_, 0x9fae); /* 114e:027c mov al, byte ptr [0x9fae] */
    TR(0x1175f); AH = 0x0; /* 114e:027f mov ah, 0 */
    TR(0x11761); do_int(0x10); /* 114e:0281 int 0x10 */
    TR(0x11763); AH = 0x2; /* 114e:0283 mov ah, 2 */
    TR(0x11765); DX = 0x0; /* 114e:0285 mov dx, 0 */
    TR(0x11768); BH = RB(DS_, 0x9faf); /* 114e:0288 mov bh, byte ptr [0x9faf] */
    TR(0x1176c); do_int(0x10); /* 114e:028c int 0x10 */
    TR(0x1176e); AH = 0x1; /* 114e:028e mov ah, 1 */
    TR(0x11770); CX = 0x809; /* 114e:0290 mov cx, 0x809 */
    TR(0x11773); do_int(0x10); /* 114e:0293 int 0x10 */
    TR(0x11775); AH = 0x25; /* 114e:0295 mov ah, 0x25 */
    TR(0x11777); AL = 0x9; /* 114e:0297 mov al, 9 */
    TR(0x11779); DX = RW(DS_, 0x9fe4); /* 114e:0299 mov dx, word ptr [0x9fe4] */
    TR(0x1177d); PUSH(DS_); /* 114e:029d push ds */
    TR(0x1177e); DS_ = RW(DS_, 0x9fe6); /* 114e:029e mov ds, word ptr [0x9fe6] */
    TR(0x11782); do_int(0x21); /* 114e:02a2 int 0x21 */
    TR(0x11784); DS_ = POP(); /* 114e:02a4 pop ds */
    TR(0x11785); AX = 0x4c00; /* 114e:02a5 mov ax, 0x4c00 */
    TR(0x11788); do_int(0x21); /* 114e:02a8 int 0x21 */

/* ---- f_114e_02aa */
L1178a:
    TR(0x1178a); IF_ = 1; /* 114e:02aa sti  */
L1178b:
    TR(0x1178b); PUSH(AX); /* 114e:02ab push ax */
L1178c:
    TR(0x1178c); PUSH(BX); /* 114e:02ac push bx */
    TR(0x1178d); PUSH(CX); /* 114e:02ad push cx */
    TR(0x1178e); PUSH(DX); /* 114e:02ae push dx */
    TR(0x1178f); PUSH(SI); /* 114e:02af push si */
    TR(0x11790); PUSH(DI); /* 114e:02b0 push di */
    TR(0x11791); PUSH(DS_); /* 114e:02b1 push ds */
    TR(0x11792); PUSH(ES_); /* 114e:02b2 push es */
    TR(0x11793); AH = 0; /* 114e:02b3 xor ah, ah */
    TR(0x11795); AL = io_in(0x60); /* 114e:02b5 in al, 0x60 */
    TR(0x11797); BX = AX; /* 114e:02b7 mov bx, ax */
    TR(0x11799); AL = io_in(0x61); /* 114e:02b9 in al, 0x61 */
    TR(0x1179b); AL |= 0x80; /* 114e:02bb or al, 0x80 */
    TR(0x1179d); io_out(0x61, AL); /* 114e:02bd out 0x61, al */
    TR(0x1179f); AL &= 0x7f; /* 114e:02bf and al, 0x7f */
    TR(0x117a1); io_out(0x61, AL); /* 114e:02c1 out 0x61, al */
    TR(0x117a3); /* 114e:02c3 cmp bx, 0xf0 */
    TR(0x117a7); if (BX != 0xf0) goto L117b9; /* 114e:02c7 jne 0x117b9 */
    TR(0x117a9); AL = io_in(0x60); /* 114e:02c9 in al, 0x60 */
    TR(0x117ab); AL |= 0x80; /* 114e:02cb or al, 0x80 */
    TR(0x117ad); BX = AX; /* 114e:02cd mov bx, ax */
    TR(0x117af); AL = io_in(0x61); /* 114e:02cf in al, 0x61 */
    TR(0x117b1); AL |= 0x80; /* 114e:02d1 or al, 0x80 */
    TR(0x117b3); io_out(0x61, AL); /* 114e:02d3 out 0x61, al */
    TR(0x117b5); AL &= 0x7f; /* 114e:02d5 and al, 0x7f */
    TR(0x117b7); io_out(0x61, AL); /* 114e:02d7 out 0x61, al */
L117b9:
    TR(0x117b9); AX = SEG(0x20); /* 114e:02d9 mov ax, 0x20 */
    TR(0x117bc); DS_ = AX; /* 114e:02dc mov ds, ax */
    TR(0x117be); SI = 0x9fe8; /* 114e:02de mov si, 0x9fe8 */
    TR(0x117c1); /* 114e:02e1 test bl, 0x80 */
    TR(0x117c4); if ((uint8_t)(BL & 0x80) == 0) goto L117cf; /* 114e:02e4 je 0x117cf */
L117c6:
    TR(0x117c6); BL &= 0x7f; /* 114e:02e6 and bl, 0x7f */
    TR(0x117c9); WB(DS_, (uint16_t)(BX + SI), 0x0); /* 114e:02e9 mov byte ptr [bx + si], 0 */
    TR(0x117cc); goto L117e9; /* 114e:02ec jmp 0x117e9 */
L117cf:
    TR(0x117cf); WB(DS_, (uint16_t)(BX + SI), 0x1); /* 114e:02ef mov byte ptr [bx + si], 1 */
    TR(0x117d2); /* 114e:02f2 cmp byte ptr [si + 0x1d], 1 */
    TR(0x117d6); if (RB(DS_, (uint16_t)(SI + 0x1d)) != 0x1) goto L117e9; /* 114e:02f6 jne 0x117e9 */
    TR(0x117d8); /* 114e:02f8 cmp byte ptr [si + 0x38], 1 */
    TR(0x117dc); if (RB(DS_, (uint16_t)(SI + 0x38)) != 0x1) goto L117e9; /* 114e:02fc jne 0x117e9 */
    TR(0x117de); /* 114e:02fe cmp byte ptr [si + 0x53], 1 */
    TR(0x117e2); if (RB(DS_, (uint16_t)(SI + 0x53)) != 0x1) goto L117e9; /* 114e:0302 jne 0x117e9 */
    TR(0x117e4); CS_ = 0xffff; jkey = KEY(CS_, 0x0); goto dispatch; /* 114e:0304 ljmp 0xffff:0 */
L117e9:
    TR(0x117e9); AL = 0x20; /* 114e:0309 mov al, 0x20 */
    TR(0x117eb); io_out(0x20, AL); /* 114e:030b out 0x20, al */
    TR(0x117ed); ES_ = POP(); /* 114e:030d pop es */
    TR(0x117ee); DS_ = POP(); /* 114e:030e pop ds */
    TR(0x117ef); DI = POP(); /* 114e:030f pop di */
    TR(0x117f0); SI = POP(); /* 114e:0310 pop si */
    TR(0x117f1); DX = POP(); /* 114e:0311 pop dx */
    TR(0x117f2); CX = POP(); /* 114e:0312 pop cx */
    TR(0x117f3); BX = POP(); /* 114e:0313 pop bx */
    TR(0x117f4); AX = POP(); /* 114e:0314 pop ax */
    TR(0x117f5); { uint16_t o_ = POP(); CS_ = POP(); SETFLAGS(POP()); irq_leave(); jkey = KEY(CS_, o_); goto dispatch; } /* 114e:0315 iret  */

/* ---- f_114e_0316 */
L117f6:
    TR(0x117f6); IF_ = 1; /* 114e:0316 sti  */
L117f7:
    TR(0x117f7); PUSH(DS_); /* 114e:0317 push ds */
L117f8:
    TR(0x117f8); PUSH(AX); /* 114e:0318 push ax */
    TR(0x117f9); AX = SEG(0x20); /* 114e:0319 mov ax, 0x20 */
    TR(0x117fc); DS_ = AX; /* 114e:031c mov ds, ax */
    TR(0x117fe); WB(DS_, 0xabc4, 0x1); /* 114e:031e mov byte ptr [0xabc4], 1 */
    TR(0x11803); { uint8_t a_ = RB(DS_, 0x9bd1), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, 0x9bd1, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 114e:0323 inc byte ptr [0x9bd1] */
    TR(0x11807); AX = POP(); /* 114e:0327 pop ax */
    TR(0x11808); DS_ = POP(); /* 114e:0328 pop ds */
    TR(0x11809); { uint16_t o_ = RW(CS_, 0x2), s_ = RW(CS_, (uint16_t)(0x2 + 2)); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 114e:0329 ljmp cs:[2] */
L1180e:
    TR(0x1180e); PUSH(AX); /* 114e:032e push ax */
    TR(0x1180f); PUSH(BX); /* 114e:032f push bx */
    TR(0x11810); PUSH(DX); /* 114e:0330 push dx */
    TR(0x11811); PUSH(SI); /* 114e:0331 push si */
    TR(0x11812); DH = 0x17; /* 114e:0332 mov dh, 0x17 */
    TR(0x11814); DL = 0x3; /* 114e:0334 mov dl, 3 */
    TR(0x11816); SI = 0xa16b; /* 114e:0336 lea si, [0xa16b] */
    TR(0x1181a); BL = 0x3; /* 114e:033a mov bl, 3 */
    TR(0x1181c); PUSH(0x033f); goto L17ec0; /* 114e:033c call 0x17ec0 */
L1181f:
    TR(0x1181f); SI = POP(); /* 114e:033f pop si */
    TR(0x11820); DX = POP(); /* 114e:0340 pop dx */
    TR(0x11821); BX = POP(); /* 114e:0341 pop bx */
    TR(0x11822); AX = POP(); /* 114e:0342 pop ax */
L11823:
    TR(0x11823); { uint8_t a_ = RB(DS_, 0xa019), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0343 test byte ptr [0xa019], 1 */
    TR(0x11828); if (!ZF) goto L11833; /* 114e:0348 jne 0x11833 */
    TR(0x1182a); { uint8_t a_ = RB(DS_, 0x9ffd), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:034a test byte ptr [0x9ffd], 1 */
    TR(0x1182f); if (!ZF) goto L1183e; /* 114e:034f jne 0x1183e */
    TR(0x11831); POLL_POINT(0x0343); goto L11823; /* 114e:0351 jmp 0x11823 */
L11833:
    TR(0x11833); WB(DS_, 0xa9ad, 0x1); /* 114e:0353 mov byte ptr [0xa9ad], 1 */
    TR(0x11838); WB(DS_, 0xa9ae, 0x0); /* 114e:0358 mov byte ptr [0xa9ae], 0 */
    TR(0x1183d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:035d ret  */
L1183e:
    TR(0x1183e); WB(DS_, 0xa9ad, 0x1); /* 114e:035e mov byte ptr [0xa9ad], 1 */
    TR(0x11843); WB(DS_, 0xa9ae, 0x1); /* 114e:0363 mov byte ptr [0xa9ae], 1 */
    TR(0x11848); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0368 ret  */
L11849:
    TR(0x11849); PUSH(AX); /* 114e:0369 push ax */
    TR(0x1184a); PUSH(BX); /* 114e:036a push bx */
    TR(0x1184b); PUSH(DX); /* 114e:036b push dx */
    TR(0x1184c); PUSH(SI); /* 114e:036c push si */
    TR(0x1184d); DH = 0x17; /* 114e:036d mov dh, 0x17 */
    TR(0x1184f); DL = 0x3; /* 114e:036f mov dl, 3 */
    TR(0x11851); SI = 0xa15f; /* 114e:0371 lea si, [0xa15f] */
    TR(0x11855); BL = 0x3; /* 114e:0375 mov bl, 3 */
    TR(0x11857); PUSH(0x037a); goto L17ec0; /* 114e:0377 call 0x17ec0 */
L1185a:
    TR(0x1185a); SI = POP(); /* 114e:037a pop si */
    TR(0x1185b); DX = POP(); /* 114e:037b pop dx */
    TR(0x1185c); BX = POP(); /* 114e:037c pop bx */
    TR(0x1185d); AX = POP(); /* 114e:037d pop ax */
L1185e:
    TR(0x1185e); /* 114e:037e test byte ptr [0xa019], 1 */
    TR(0x11863); if ((uint8_t)(RB(DS_, 0xa019) & 0x1) != 0) goto L11879; /* 114e:0383 jne 0x11879 */
    TR(0x11865); { uint8_t a_ = RB(DS_, 0x9ffd), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0385 test byte ptr [0x9ffd], 1 */
    TR(0x1186a); if (!ZF) goto L1186e; /* 114e:038a jne 0x1186e */
    TR(0x1186c); POLL_POINT(0x037e); goto L1185e; /* 114e:038c jmp 0x1185e */
L1186e:
    TR(0x1186e); WB(DS_, 0xa9ad, 0x1); /* 114e:038e mov byte ptr [0xa9ad], 1 */
    TR(0x11873); WB(DS_, 0xa9ae, 0x0); /* 114e:0393 mov byte ptr [0xa9ae], 0 */
    TR(0x11878); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0398 ret  */
L11879:
    TR(0x11879); PUSH(AX); /* 114e:0399 push ax */
    TR(0x1187a); PUSH(BX); /* 114e:039a push bx */
    TR(0x1187b); PUSH(DX); /* 114e:039b push dx */
    TR(0x1187c); PUSH(SI); /* 114e:039c push si */
    TR(0x1187d); DH = 0x17; /* 114e:039d mov dh, 0x17 */
    TR(0x1187f); DL = 0x3; /* 114e:039f mov dl, 3 */
    TR(0x11881); SI = 0xa153; /* 114e:03a1 lea si, [0xa153] */
    TR(0x11885); BL = 0x3; /* 114e:03a5 mov bl, 3 */
    TR(0x11887); PUSH(0x03aa); goto L17ec0; /* 114e:03a7 call 0x17ec0 */
L1188a:
    TR(0x1188a); SI = POP(); /* 114e:03aa pop si */
    TR(0x1188b); DX = POP(); /* 114e:03ab pop dx */
    TR(0x1188c); BX = POP(); /* 114e:03ac pop bx */
    TR(0x1188d); AX = POP(); /* 114e:03ad pop ax */
    TR(0x1188e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:03ae ret  */

/* ---- f_114e_03af */
L1188f:
    TR(0x1188f); SI = AX; /* 114e:03af mov si, ax */
    TR(0x11891); DI = BX; /* 114e:03b1 mov di, bx */
    TR(0x11893); AX = RW(DS_, 0xa962); /* 114e:03b3 mov ax, word ptr [0xa962] */
    TR(0x11896); AX <<= 1; /* 114e:03b6 shl ax, 1 */
    TR(0x11898); AX <<= 1; /* 114e:03b8 shl ax, 1 */
    TR(0x1189a); AX <<= 1; /* 114e:03ba shl ax, 1 */
    TR(0x1189c); AX = (uint16_t)(0u - AX); /* 114e:03bc neg ax */
    TR(0x1189e); WW(DS_, 0xa98a, AX); /* 114e:03be mov word ptr [0xa98a], ax */
    TR(0x118a1); AX = RW(DS_, 0xa964); /* 114e:03c1 mov ax, word ptr [0xa964] */
    TR(0x118a4); AX <<= 1; /* 114e:03c4 shl ax, 1 */
    TR(0x118a6); AX <<= 1; /* 114e:03c6 shl ax, 1 */
    TR(0x118a8); AX = (uint16_t)(0u - AX); /* 114e:03c8 neg ax */
    TR(0x118aa); WW(DS_, 0xa98c, AX); /* 114e:03ca mov word ptr [0xa98c], ax */
    TR(0x118ad); WW(DS_, 0xa980, 0x0); /* 114e:03cd mov word ptr [0xa980], 0 */
    TR(0x118b3); WW(DS_, 0xa996, 0x0); /* 114e:03d3 mov word ptr [0xa996], 0 */
    TR(0x118b9); /* 114e:03d9 cmp word ptr [0xa97a], 0 */
    TR(0x118be); if (RW(DS_, 0xa97a) == 0x0) goto L11931; /* 114e:03de je 0x11931 */
L118c0:
    TR(0x118c0); /* 114e:03e0 cmp byte ptr [0xa99c], 0 */
    TR(0x118c5); if (RB(DS_, 0xa99c) != 0x0) goto L118fc; /* 114e:03e5 jne 0x118fc */
L118c7:
    TR(0x118c7); WW(DS_, 0xa996, (uint16_t)(RW(DS_, 0xa996) + 1)); /* 114e:03e7 inc word ptr [0xa996] */
    TR(0x118cb); WW(DS_, 0xa992, SI); /* 114e:03eb mov word ptr [0xa992], si */
    TR(0x118cf); WW(DS_, 0xa994, DI); /* 114e:03ef mov word ptr [0xa994], di */
    TR(0x118d3); DI += RW(DS_, 0xa98c); /* 114e:03f3 add di, word ptr [0xa98c] */
    TR(0x118d7); AX = RW(DS_, 0xa97a); /* 114e:03f7 mov ax, word ptr [0xa97a] */
    TR(0x118da); { uint16_t a_ = RW(DS_, 0xa980), b_ = AX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa980, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:03fa add word ptr [0xa980], ax */
    TR(0x118de); if (!CF) goto L118e4; /* 114e:03fe jae 0x118e4 */
L118e0:
    TR(0x118e0); SI += RW(DS_, 0xa98a); /* 114e:0400 add si, word ptr [0xa98a] */
L118e4:
    TR(0x118e4); /* 114e:0404 cmp di, 0x38 */
    TR(0x118e7); if ((int16_t)DI < (int16_t)0x38) goto L1195f; /* 114e:0407 jl 0x1195f */
L118e9:
    TR(0x118e9); /* 114e:0409 cmp di, 0xb4 */
    TR(0x118ed); if ((int16_t)DI > (int16_t)0xb4) goto L1195f; /* 114e:040d jg 0x1195f */
L118ef:
    TR(0x118ef); /* 114e:040f cmp si, 0x10 */
    TR(0x118f2); if ((int16_t)SI < (int16_t)0x10) goto L1195f; /* 114e:0412 jl 0x1195f */
L118f4:
    TR(0x118f4); /* 114e:0414 cmp si, 0xca */
    TR(0x118f8); if ((int16_t)SI <= (int16_t)0xca) goto L118c7; /* 114e:0418 jle 0x118c7 */
    TR(0x118fa); goto L1195f; /* 114e:041a jmp 0x1195f */
L118fc:
    TR(0x118fc); WW(DS_, 0xa996, (uint16_t)(RW(DS_, 0xa996) + 1)); /* 114e:041c inc word ptr [0xa996] */
    TR(0x11900); WW(DS_, 0xa992, SI); /* 114e:0420 mov word ptr [0xa992], si */
    TR(0x11904); WW(DS_, 0xa994, DI); /* 114e:0424 mov word ptr [0xa994], di */
    TR(0x11908); SI += RW(DS_, 0xa98a); /* 114e:0428 add si, word ptr [0xa98a] */
    TR(0x1190c); AX = RW(DS_, 0xa97a); /* 114e:042c mov ax, word ptr [0xa97a] */
    TR(0x1190f); { uint16_t a_ = RW(DS_, 0xa980), b_ = AX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa980, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:042f add word ptr [0xa980], ax */
    TR(0x11913); if (!CF) goto L11919; /* 114e:0433 jae 0x11919 */
L11915:
    TR(0x11915); DI += RW(DS_, 0xa98c); /* 114e:0435 add di, word ptr [0xa98c] */
L11919:
    TR(0x11919); /* 114e:0439 cmp di, 0x38 */
    TR(0x1191c); if ((int16_t)DI < (int16_t)0x38) goto L1195f; /* 114e:043c jl 0x1195f */
L1191e:
    TR(0x1191e); /* 114e:043e cmp di, 0xb4 */
    TR(0x11922); if ((int16_t)DI > (int16_t)0xb4) goto L1195f; /* 114e:0442 jg 0x1195f */
L11924:
    TR(0x11924); /* 114e:0444 cmp si, 0x10 */
    TR(0x11927); if ((int16_t)SI < (int16_t)0x10) goto L1195f; /* 114e:0447 jl 0x1195f */
L11929:
    TR(0x11929); /* 114e:0449 cmp si, 0xca */
    TR(0x1192d); if ((int16_t)SI <= (int16_t)0xca) goto L118fc; /* 114e:044d jle 0x118fc */
L1192f:
    TR(0x1192f); goto L1195f; /* 114e:044f jmp 0x1195f */
L11931:
    TR(0x11931); { uint16_t a_ = RW(DS_, 0xa98a); unsigned n_ = 1 & 0x1f; WW(DS_, 0xa98a, (uint16_t)((unsigned)a_ << n_)); } /* 114e:0451 shl word ptr [0xa98a], 1 */
L11935:
    TR(0x11935); WW(DS_, 0xa996, (uint16_t)(RW(DS_, 0xa996) + 1)); /* 114e:0455 inc word ptr [0xa996] */
    TR(0x11939); WW(DS_, 0xa992, SI); /* 114e:0459 mov word ptr [0xa992], si */
    TR(0x1193d); WW(DS_, 0xa994, DI); /* 114e:045d mov word ptr [0xa994], di */
    TR(0x11941); SI += RW(DS_, 0xa98a); /* 114e:0461 add si, word ptr [0xa98a] */
    TR(0x11945); DI += RW(DS_, 0xa98c); /* 114e:0465 add di, word ptr [0xa98c] */
    TR(0x11949); /* 114e:0469 cmp di, 0x38 */
    TR(0x1194c); if ((int16_t)DI < (int16_t)0x38) goto L1195f; /* 114e:046c jl 0x1195f */
    TR(0x1194e); /* 114e:046e cmp di, 0xb4 */
    TR(0x11952); if ((int16_t)DI > (int16_t)0xb4) goto L1195f; /* 114e:0472 jg 0x1195f */
    TR(0x11954); /* 114e:0474 cmp si, 0x10 */
    TR(0x11957); if ((int16_t)SI < (int16_t)0x10) goto L1195f; /* 114e:0477 jl 0x1195f */
    TR(0x11959); /* 114e:0479 cmp si, 0xca */
    TR(0x1195d); if ((int16_t)SI <= (int16_t)0xca) goto L11935; /* 114e:047d jle 0x11935 */
L1195f:
    TR(0x1195f); AX = RW(DS_, 0xa95a); /* 114e:047f mov ax, word ptr [0xa95a] */
    TR(0x11962); /* 114e:0482 cmp word ptr [0xa97a], 0 */
    TR(0x11967); if (RW(DS_, 0xa97a) == 0x0) goto L11973; /* 114e:0487 je 0x11973 */
L11969:
    TR(0x11969); /* 114e:0489 test byte ptr [0xa99c], 1 */
    TR(0x1196e); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) == 0) goto L11973; /* 114e:048e je 0x11973 */
L11970:
    TR(0x11970); AX = RW(DS_, 0xa95c); /* 114e:0490 mov ax, word ptr [0xa95c] */
L11973:
    TR(0x11973); AX -= RW(DS_, 0xa996); /* 114e:0493 sub ax, word ptr [0xa996] */
    TR(0x11977); AX += 0x3; /* 114e:0497 add ax, 3 */
    TR(0x1197a); if ((int16_t)AX >= 0) goto L11996; /* 114e:049a jns 0x11996 */
    TR(0x1197c); AX = RW(DS_, 0xa95a); /* 114e:049c mov ax, word ptr [0xa95a] */
    TR(0x1197f); /* 114e:049f cmp word ptr [0xa97a], 0 */
    TR(0x11984); if (RW(DS_, 0xa97a) == 0x0) goto L11990; /* 114e:04a4 je 0x11990 */
    TR(0x11986); /* 114e:04a6 test byte ptr [0xa99c], 1 */
    TR(0x1198b); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) == 0) goto L11990; /* 114e:04ab je 0x11990 */
    TR(0x1198d); AX = RW(DS_, 0xa95c); /* 114e:04ad mov ax, word ptr [0xa95c] */
L11990:
    TR(0x11990); PUSH(0x04b3); goto L119ba; /* 114e:04b0 call 0x119ba */
L11993:
    TR(0x11993); AX = 0x3; /* 114e:04b3 mov ax, 3 */
L11996:
    TR(0x11996); WW(DS_, 0xa998, AX); /* 114e:04b6 mov word ptr [0xa998], ax */
    TR(0x11999); WW(DS_, 0x9fd8, 0x0); /* 114e:04b9 mov word ptr [0x9fd8], 0 */
    TR(0x1199f); WW(DS_, 0x9fda, 0x0); /* 114e:04bf mov word ptr [0x9fda], 0 */
    TR(0x119a5); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 114e:04c5 or ax, ax */
    TR(0x119a7); if (!ZF) goto L119b5; /* 114e:04c7 jne 0x119b5 */
    TR(0x119a9); AX = RW(DS_, 0xa992); /* 114e:04c9 mov ax, word ptr [0xa992] */
    TR(0x119ac); WW(DS_, 0x9fd8, AX); /* 114e:04cc mov word ptr [0x9fd8], ax */
    TR(0x119af); AX = RW(DS_, 0xa994); /* 114e:04cf mov ax, word ptr [0xa994] */
    TR(0x119b2); WW(DS_, 0x9fda, AX); /* 114e:04d2 mov word ptr [0x9fda], ax */
L119b5:
    TR(0x119b5); { uint16_t a_ = RW(DS_, 0xa996), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0xa996, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:04d5 dec word ptr [0xa996] */
    TR(0x119b9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:04d9 ret  */

/* ---- f_114e_04da */
L119ba:
    TR(0x119ba); PUSH(SI); /* 114e:04da push si */
    TR(0x119bb); CX = AX; /* 114e:04db mov cx, ax */
    TR(0x119bd); SI = 0x0; /* 114e:04dd mov si, 0 */
    TR(0x119c0); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:04e0 mov ax, word ptr [si - 0x62a4] */
    TR(0x119c4); BX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:04e4 mov bx, word ptr [si - 0x62a2] */
    TR(0x119c8); AL += RB(DS_, (uint16_t)(SI + 0x9d7f)); /* 114e:04e8 add al, byte ptr [si - 0x6281] */
    TR(0x119cc); BL -= RB(DS_, (uint16_t)(SI + 0x9d80)); /* 114e:04ec sub bl, byte ptr [si - 0x6280] */
    TR(0x119d0); SI = AX; /* 114e:04f0 mov si, ax */
    TR(0x119d2); DI = BX; /* 114e:04f2 mov di, bx */
    TR(0x119d4); WW(DS_, 0xa980, 0x0); /* 114e:04f4 mov word ptr [0xa980], 0 */
    TR(0x119da); /* 114e:04fa cmp word ptr [0xa97a], 0 */
    TR(0x119df); if (RW(DS_, 0xa97a) == 0x0) goto L11a22; /* 114e:04ff je 0x11a22 */
    TR(0x119e1); /* 114e:0501 cmp byte ptr [0xa99c], 0 */
    TR(0x119e6); if (RB(DS_, 0xa99c) != 0x0) goto L11a05; /* 114e:0506 jne 0x11a05 */
L119e8:
    TR(0x119e8); WW(DS_, 0xa992, SI); /* 114e:0508 mov word ptr [0xa992], si */
    TR(0x119ec); WW(DS_, 0xa994, DI); /* 114e:050c mov word ptr [0xa994], di */
    TR(0x119f0); DI += RW(DS_, 0xa98c); /* 114e:0510 add di, word ptr [0xa98c] */
    TR(0x119f4); AX = RW(DS_, 0xa97a); /* 114e:0514 mov ax, word ptr [0xa97a] */
    TR(0x119f7); { uint16_t a_ = RW(DS_, 0xa980), b_ = AX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa980, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:0517 add word ptr [0xa980], ax */
    TR(0x119fb); if (!CF) goto L11a01; /* 114e:051b jae 0x11a01 */
    TR(0x119fd); { uint16_t a_ = SI, b_ = RW(DS_, 0xa98a); unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:051d add si, word ptr [0xa98a] */
L11a01:
    TR(0x11a01); if (--CX) goto L119e8; /* 114e:0521 loop 0x119e8 */
    TR(0x11a03); goto L11a34; /* 114e:0523 jmp 0x11a34 */
L11a05:
    TR(0x11a05); WW(DS_, 0xa992, SI); /* 114e:0525 mov word ptr [0xa992], si */
    TR(0x11a09); WW(DS_, 0xa994, DI); /* 114e:0529 mov word ptr [0xa994], di */
    TR(0x11a0d); SI += RW(DS_, 0xa98a); /* 114e:052d add si, word ptr [0xa98a] */
    TR(0x11a11); AX = RW(DS_, 0xa97a); /* 114e:0531 mov ax, word ptr [0xa97a] */
    TR(0x11a14); { uint16_t a_ = RW(DS_, 0xa980), b_ = AX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa980, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:0534 add word ptr [0xa980], ax */
    TR(0x11a18); if (!CF) goto L11a1e; /* 114e:0538 jae 0x11a1e */
    TR(0x11a1a); { uint16_t a_ = DI, b_ = RW(DS_, 0xa98c); unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:053a add di, word ptr [0xa98c] */
L11a1e:
    TR(0x11a1e); if (--CX) goto L11a05; /* 114e:053e loop 0x11a05 */
    TR(0x11a20); goto L11a34; /* 114e:0540 jmp 0x11a34 */
L11a22:
    TR(0x11a22); WW(DS_, 0xa992, SI); /* 114e:0542 mov word ptr [0xa992], si */
    TR(0x11a26); WW(DS_, 0xa994, DI); /* 114e:0546 mov word ptr [0xa994], di */
    TR(0x11a2a); SI += RW(DS_, 0xa98a); /* 114e:054a add si, word ptr [0xa98a] */
    TR(0x11a2e); { uint16_t a_ = DI, b_ = RW(DS_, 0xa98c); unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:054e add di, word ptr [0xa98c] */
    TR(0x11a32); if (--CX) goto L11a22; /* 114e:0552 loop 0x11a22 */
L11a34:
    TR(0x11a34); SI = POP(); /* 114e:0554 pop si */
    TR(0x11a35); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0555 ret  */

/* ---- f_114e_0556 */
L11a36:
    TR(0x11a36); DI = RW(DS_, (uint16_t)(SI + 0x9d54)); /* 114e:0556 mov di, word ptr [si - 0x62ac] */
    TR(0x11a3a); { uint16_t a_ = DI, b_ = DI; unsigned r_ = (unsigned)(a_ | b_);   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 114e:055a or di, di */
    TR(0x11a3c); if (ZF) goto L11a48; /* 114e:055c je 0x11a48 */
L11a3e:
    TR(0x11a3e); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:055e mov ax, word ptr [si - 0x62a4] */
    TR(0x11a42); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 114e:0562 or ax, word ptr [si - 0x62a2] */
    TR(0x11a46); if (!ZF) goto L11a4c; /* 114e:0566 jne 0x11a4c */
L11a48:
    TR(0x11a48); CF = 1; /* 114e:0568 stc  */
    TR(0x11a49); goto L11b42; /* 114e:0569 jmp 0x11b42 */
L11a4c:
    TR(0x11a4c); PUSH(ES_); /* 114e:056c push es */
    TR(0x11a4d); ES_ = RW(CS_, 0x6); /* 114e:056d mov es, word ptr cs:[6] */
    TR(0x11a52); AX = RW(ES_, DI); /* 114e:0572 mov ax, word ptr es:[di] */
    TR(0x11a55); WB(DS_, (uint16_t)(SI + 0x9d6e), AL); /* 114e:0575 mov byte ptr [si - 0x6292], al */
    TR(0x11a59); WB(DS_, (uint16_t)(SI + 0x9d6f), AH); /* 114e:0579 mov byte ptr [si - 0x6291], ah */
    TR(0x11a5d); BX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:057d mov bx, word ptr es:[di + 2] */
    TR(0x11a61); WB(DS_, (uint16_t)(SI + 0x9d60), BL); /* 114e:0581 mov byte ptr [si - 0x62a0], bl */
    TR(0x11a65); WB(DS_, (uint16_t)(SI + 0x9d61), BH); /* 114e:0585 mov byte ptr [si - 0x629f], bh */
    TR(0x11a69); BX = RW(ES_, (uint16_t)(DI + 0x4)); /* 114e:0589 mov bx, word ptr es:[di + 4] */
    TR(0x11a6d); WB(DS_, (uint16_t)(SI + 0x9d7f), BL); /* 114e:058d mov byte ptr [si - 0x6281], bl */
    TR(0x11a71); WB(DS_, (uint16_t)(SI + 0x9d80), BH); /* 114e:0591 mov byte ptr [si - 0x6280], bh */
    TR(0x11a75); BX = RW(ES_, (uint16_t)(DI + 0x6)); /* 114e:0595 mov bx, word ptr es:[di + 6] */
    TR(0x11a79); WB(DS_, 0x9fd2, BL); /* 114e:0599 mov byte ptr [0x9fd2], bl */
    TR(0x11a7d); WB(DS_, 0x9fd3, BH); /* 114e:059d mov byte ptr [0x9fd3], bh */
    TR(0x11a81); BX = RW(ES_, (uint16_t)(DI + 0x8)); /* 114e:05a1 mov bx, word ptr es:[di + 8] */
    TR(0x11a85); WB(DS_, (uint16_t)(SI + 0x9d70), BL); /* 114e:05a5 mov byte ptr [si - 0x6290], bl */
    TR(0x11a89); WB(DS_, (uint16_t)(SI + 0x9d71), BH); /* 114e:05a9 mov byte ptr [si - 0x628f], bh */
    TR(0x11a8d); DL = RB(DS_, 0x9fd2); /* 114e:05ad mov dl, byte ptr [0x9fd2] */
    TR(0x11a91); /* 114e:05b1 cmp byte ptr [si - 0x627f], 1 */
    TR(0x11a96); if (RB(DS_, (uint16_t)(SI + 0x9d81)) == 0x1) goto L11a9c; /* 114e:05b6 je 0x11a9c */
L11a98:
    TR(0x11a98); DL = RB(DS_, 0x9fd3); /* 114e:05b8 mov dl, byte ptr [0x9fd3] */
L11a9c:
    TR(0x11a9c); WB(DS_, (uint16_t)(SI + 0x9d7a), DL); /* 114e:05bc mov byte ptr [si - 0x6286], dl */
    TR(0x11aa0); DH = 0; /* 114e:05c0 xor dh, dh */
    TR(0x11aa2); DI = DX; /* 114e:05c2 mov di, dx */
    TR(0x11aa4); DI <<= 1; /* 114e:05c4 shl di, 1 */
    TR(0x11aa6); BL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:05c6 mov bl, byte ptr [si - 0x6277] */
    TR(0x11aaa); BH = 0; /* 114e:05ca xor bh, bh */
    TR(0x11aac); BX <<= 1; /* 114e:05cc shl bx, 1 */
    TR(0x11aae); BX = RW(DS_, (uint16_t)(BX + 0xa69a)); /* 114e:05ce mov bx, word ptr [bx - 0x5966] */
    TR(0x11ab2); DI = RW(DS_, (uint16_t)(BX + DI)); /* 114e:05d2 mov di, word ptr [bx + di] */
    TR(0x11ab4); DI <<= 1; /* 114e:05d4 shl di, 1 */
    TR(0x11ab6); DI = RW(ES_, DI); /* 114e:05d6 mov di, word ptr es:[di] */
    TR(0x11ab9); AX = RW(ES_, DI); /* 114e:05d9 mov ax, word ptr es:[di] */
    TR(0x11abc); WB(DS_, (uint16_t)(SI + 0x9d76), AL); /* 114e:05dc mov byte ptr [si - 0x628a], al */
    TR(0x11ac0); WB(DS_, (uint16_t)(SI + 0x9d77), AH); /* 114e:05e0 mov byte ptr [si - 0x6289], ah */
    TR(0x11ac4); CX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:05e4 mov cx, word ptr es:[di + 2] */
    TR(0x11ac8); WB(DS_, (uint16_t)(SI + 0x9d7d), CL); /* 114e:05e8 mov byte ptr [si - 0x6283], cl */
    TR(0x11acc); WB(DS_, (uint16_t)(SI + 0x9d7e), CH); /* 114e:05ec mov byte ptr [si - 0x6282], ch */
    TR(0x11ad0); ES_ = POP(); /* 114e:05f0 pop es */
    TR(0x11ad1); WW(DS_, (uint16_t)(SI + 0x9d7b), DI); /* 114e:05f1 mov word ptr [si - 0x6285], di */
    TR(0x11ad5); BX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:05f5 mov bx, word ptr [si - 0x62a4] */
    TR(0x11ad9); DL = RB(DS_, (uint16_t)(SI + 0x9d70)); /* 114e:05f9 mov dl, byte ptr [si - 0x6290] */
    TR(0x11add); BL += DL; /* 114e:05fd add bl, dl */
    TR(0x11adf); BL -= RB(DS_, (uint16_t)(SI + 0x9d60)); /* 114e:05ff sub bl, byte ptr [si - 0x62a0] */
    TR(0x11ae3); BL += CL; /* 114e:0603 add bl, cl */
    TR(0x11ae5); WW(DS_, (uint16_t)(SI + 0x9d78), BX); /* 114e:0605 mov word ptr [si - 0x6288], bx */
    TR(0x11ae9); BX >>= 1; /* 114e:0609 shr bx, 1 */
    TR(0x11aeb); BX >>= 1; /* 114e:060b shr bx, 1 */
    TR(0x11aed); WW(DS_, (uint16_t)(SI + 0x9d72), BX); /* 114e:060d mov word ptr [si - 0x628e], bx */
    TR(0x11af1); CL = CH; /* 114e:0611 mov cl, ch */
    TR(0x11af3); CH = 0; /* 114e:0613 xor ch, ch */
    TR(0x11af5); DX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:0615 mov dx, word ptr [si - 0x62a2] */
    TR(0x11af9); BL = RB(DS_, (uint16_t)(SI + 0x9d71)); /* 114e:0619 mov bl, byte ptr [si - 0x628f] */
    TR(0x11afd); BH = 0; /* 114e:061d xor bh, bh */
    TR(0x11aff); DX -= BX; /* 114e:061f sub dx, bx */
    TR(0x11b01); BL = AH; /* 114e:0621 mov bl, ah */
    TR(0x11b03); DX -= BX; /* 114e:0623 sub dx, bx */
    TR(0x11b05); DX += CX; /* 114e:0625 add dx, cx */
    TR(0x11b07); WW(DS_, (uint16_t)(SI + 0x9d74), DX); /* 114e:0627 mov word ptr [si - 0x628c], dx */
    TR(0x11b0b); AL = RB(DS_, (uint16_t)(SI + 0x9d6f)); /* 114e:062b mov al, byte ptr [si - 0x6291] */
    TR(0x11b0f); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:062f cwde  */
    TR(0x11b10); BX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:0630 mov bx, word ptr [si - 0x62a2] */
    TR(0x11b14); BX -= AX; /* 114e:0634 sub bx, ax */
    TR(0x11b16); AL = RB(DS_, (uint16_t)(SI + 0x9d61)); /* 114e:0636 mov al, byte ptr [si - 0x629f] */
    TR(0x11b1a); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:063a cwde  */
    TR(0x11b1b); AL -= RB(DS_, (uint16_t)(SI + 0x9d77)); /* 114e:063b sub al, byte ptr [si - 0x6289] */
    TR(0x11b1f); /* 114e:063f cmp al, 0 */
    TR(0x11b21); if ((int8_t)AL <= (int8_t)0x0) goto L11b25; /* 114e:0641 jle 0x11b25 */
    TR(0x11b23); BX += AX; /* 114e:0643 add bx, ax */
L11b25:
    TR(0x11b25); /* 114e:0645 cmp bx, 0x38 */
    TR(0x11b28); if (BX > 0x38) goto L11b2d; /* 114e:0648 ja 0x11b2d */
L11b2a:
    TR(0x11b2a); BX = 0x38; /* 114e:064a mov bx, 0x38 */
L11b2d:
    TR(0x11b2d); WW(DS_, (uint16_t)(SI + 0x9d6c), BX); /* 114e:064d mov word ptr [si - 0x6294], bx */
    TR(0x11b31); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:0651 mov ax, word ptr [si - 0x62a4] */
    TR(0x11b35); AL -= RB(DS_, (uint16_t)(SI + 0x9d60)); /* 114e:0655 sub al, byte ptr [si - 0x62a0] */
    TR(0x11b39); AX >>= 1; /* 114e:0659 shr ax, 1 */
    TR(0x11b3b); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     AX = r_;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = (a_ >> 15) & 1;   } } /* 114e:065b shr ax, 1 */
    TR(0x11b3d); WW(DS_, (uint16_t)(SI + 0x9d6a), AX); /* 114e:065d mov word ptr [si - 0x6296], ax */
    TR(0x11b41); CF = 0; /* 114e:0661 clc  */
L11b42:
    TR(0x11b42); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0662 ret  */

/* ---- f_114e_0663 */
L11b43:
    TR(0x11b43); PUSH(DI); /* 114e:0663 push di */
    TR(0x11b44); WB(DS_, (uint16_t)(SI + 0x9d89), AL); /* 114e:0664 mov byte ptr [si - 0x6277], al */
    TR(0x11b48); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:0668 cwde  */
    TR(0x11b49); AX <<= 1; /* 114e:0669 shl ax, 1 */
    TR(0x11b4b); DI = AX; /* 114e:066b mov di, ax */
    TR(0x11b4d); DI = RW(DS_, (uint16_t)(DI + 0xacf6)); /* 114e:066d mov di, word ptr [di - 0x530a] */
    TR(0x11b51); AL = RB(DS_, DI); /* 114e:0671 mov al, byte ptr [di] */
    TR(0x11b53); WB(DS_, (uint16_t)(SI + 0x9d81), AL); /* 114e:0673 mov byte ptr [si - 0x627f], al */
    TR(0x11b57); AL = RB(DS_, (uint16_t)(DI + 0x1)); /* 114e:0677 mov al, byte ptr [di + 1] */
    TR(0x11b5a); WB(DS_, (uint16_t)(SI + 0x9d82), AL); /* 114e:067a mov byte ptr [si - 0x627e], al */
    TR(0x11b5e); AL = RB(DS_, (uint16_t)(DI + 0x2)); /* 114e:067e mov al, byte ptr [di + 2] */
    TR(0x11b61); WB(DS_, (uint16_t)(SI + 0x9d83), AL); /* 114e:0681 mov byte ptr [si - 0x627d], al */
    TR(0x11b65); AL = RB(DS_, (uint16_t)(DI + 0x3)); /* 114e:0685 mov al, byte ptr [di + 3] */
    TR(0x11b68); WB(DS_, (uint16_t)(SI + 0x9d84), AL); /* 114e:0688 mov byte ptr [si - 0x627c], al */
    TR(0x11b6c); AL = RB(DS_, (uint16_t)(DI + 0x4)); /* 114e:068c mov al, byte ptr [di + 4] */
    TR(0x11b6f); WB(DS_, (uint16_t)(SI + 0x9d85), AL); /* 114e:068f mov byte ptr [si - 0x627b], al */
    TR(0x11b73); AL = RB(DS_, (uint16_t)(DI + 0x5)); /* 114e:0693 mov al, byte ptr [di + 5] */
    TR(0x11b76); WB(DS_, (uint16_t)(SI + 0x9d86), AL); /* 114e:0696 mov byte ptr [si - 0x627a], al */
    TR(0x11b7a); DI += 0x6; /* 114e:069a add di, 6 */
    TR(0x11b7d); WW(DS_, (uint16_t)(SI + 0x9d87), DI); /* 114e:069d mov word ptr [si - 0x6279], di */
    TR(0x11b81); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:06a1 mov word ptr [si - 0x62a8], 1 */
    TR(0x11b87); BL = RB(DS_, (uint16_t)(SI + 0x9d82)); /* 114e:06a7 mov bl, byte ptr [si - 0x627e] */
    TR(0x11b8b); BH = RB(DS_, (uint16_t)(SI + 0x9d81)); /* 114e:06ab mov bh, byte ptr [si - 0x627f] */
    TR(0x11b8f); DX = BX; /* 114e:06af mov dx, bx */
    TR(0x11b91); BL <<= 1; /* 114e:06b1 shl bl, 1 */
    TR(0x11b93); BH <<= 1; /* 114e:06b3 shl bh, 1 */
    TR(0x11b95); BH <<= 1; /* 114e:06b5 shl bh, 1 */
    TR(0x11b97); BL += BH; /* 114e:06b7 add bl, bh */
    TR(0x11b99); BH = 0; /* 114e:06b9 xor bh, bh */
    TR(0x11b9b); DI = POP(); /* 114e:06bb pop di */
    TR(0x11b9c); DI = RW(DS_, (uint16_t)(BX + DI)); /* 114e:06bc mov di, word ptr [bx + di] */
    TR(0x11b9e); WW(DS_, (uint16_t)(SI + 0x9d52), DI); /* 114e:06be mov word ptr [si - 0x62ae], di */
    TR(0x11ba2); PUSH(ES_); /* 114e:06c2 push es */
    TR(0x11ba3); ES_ = RW(CS_, 0x6); /* 114e:06c3 mov es, word ptr cs:[6] */
    TR(0x11ba8); DI = RW(DS_, DI); /* 114e:06c8 mov di, word ptr [di] */
    TR(0x11baa); { uint16_t a_ = DI; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DI = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:06ca shl di, 1 */
    TR(0x11bac); DI = RW(ES_, DI); /* 114e:06cc mov di, word ptr es:[di] */
    TR(0x11baf); WW(DS_, (uint16_t)(SI + 0x9d54), DI); /* 114e:06cf mov word ptr [si - 0x62ac], di */
    TR(0x11bb3); AX = RW(ES_, DI); /* 114e:06d3 mov ax, word ptr es:[di] */
    TR(0x11bb6); WB(DS_, (uint16_t)(SI + 0x9d6e), AL); /* 114e:06d6 mov byte ptr [si - 0x6292], al */
    TR(0x11bba); WB(DS_, (uint16_t)(SI + 0x9d6f), AH); /* 114e:06da mov byte ptr [si - 0x6291], ah */
    TR(0x11bbe); AX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:06de mov ax, word ptr es:[di + 2] */
    TR(0x11bc2); WB(DS_, (uint16_t)(SI + 0x9d60), AL); /* 114e:06e2 mov byte ptr [si - 0x62a0], al */
    TR(0x11bc6); WB(DS_, (uint16_t)(SI + 0x9d61), AH); /* 114e:06e6 mov byte ptr [si - 0x629f], ah */
    TR(0x11bca); AX = RW(ES_, (uint16_t)(DI + 0x4)); /* 114e:06ea mov ax, word ptr es:[di + 4] */
    TR(0x11bce); WB(DS_, (uint16_t)(SI + 0x9d7f), AL); /* 114e:06ee mov byte ptr [si - 0x6281], al */
    TR(0x11bd2); WB(DS_, (uint16_t)(SI + 0x9d80), AH); /* 114e:06f2 mov byte ptr [si - 0x6280], ah */
    TR(0x11bd6); AX = RW(ES_, (uint16_t)(DI + 0x8)); /* 114e:06f6 mov ax, word ptr es:[di + 8] */
    TR(0x11bda); WB(DS_, (uint16_t)(SI + 0x9d70), AL); /* 114e:06fa mov byte ptr [si - 0x6290], al */
    TR(0x11bde); WB(DS_, (uint16_t)(SI + 0x9d70), AH); /* 114e:06fe mov byte ptr [si - 0x6290], ah */
    TR(0x11be2); ES_ = POP(); /* 114e:0702 pop es */
    TR(0x11be3); AX = DX; /* 114e:0703 mov ax, dx */
    TR(0x11be5); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0705 ret  */

/* ---- f_114e_0706 */
L11be6:
    TR(0x11be6); PUSH(DI); /* 114e:0706 push di */
    TR(0x11be7); DI = RW(DS_, 0xa0a4); /* 114e:0707 mov di, word ptr [0xa0a4] */
    TR(0x11beb); DI >>= 1; /* 114e:070b shr di, 1 */
    TR(0x11bed); WB(DS_, (uint16_t)(DI + 0xad16), (uint8_t)(RB(DS_, (uint16_t)(DI + 0xad16)) + 1)); /* 114e:070d inc byte ptr [di - 0x52ea] */
    TR(0x11bf1); { uint8_t a_ = RB(DS_, (uint16_t)(DI + 0xad16)), b_ = 0x7; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, (uint16_t)(DI + 0xad16), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0711 and byte ptr [di - 0x52ea], 7 */
    TR(0x11bf6); DI = POP(); /* 114e:0716 pop di */
    TR(0x11bf7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0717 ret  */

/* ---- f_114e_0718 */
L11bf8:
    TR(0x11bf8); PUSH(DI); /* 114e:0718 push di */
    TR(0x11bf9); DI = RW(DS_, 0xa0a4); /* 114e:0719 mov di, word ptr [0xa0a4] */
    TR(0x11bfd); DI >>= 1; /* 114e:071d shr di, 1 */
    TR(0x11bff); BL = RB(DS_, (uint16_t)(DI + 0xad16)); /* 114e:071f mov bl, byte ptr [di - 0x52ea] */
    TR(0x11c03); BH = 0; /* 114e:0723 xor bh, bh */
    TR(0x11c05); DI <<= 1; /* 114e:0725 shl di, 1 */
    TR(0x11c07); DI = RW(DS_, (uint16_t)(DI + 0xac03)); /* 114e:0727 mov di, word ptr [di - 0x53fd] */
    TR(0x11c0b); AL = RB(DS_, (uint16_t)(BX + DI)); /* 114e:072b mov al, byte ptr [bx + di] */
    TR(0x11c0d); SI = 0x38; /* 114e:072d mov si, 0x38 */
    TR(0x11c10); DI = 0xa73a; /* 114e:0730 mov di, 0xa73a */
    TR(0x11c13); PUSH(0x0736); goto L11b43; /* 114e:0733 call 0x11b43 */
L11c16:
    TR(0x11c16); WB(DS_, 0xa738, AL); /* 114e:0736 mov byte ptr [0xa738], al */
    TR(0x11c19); WB(DS_, 0xa739, AH); /* 114e:0739 mov byte ptr [0xa739], ah */
    TR(0x11c1d); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:073d mov byte ptr [si - 0x62a6], 1 */
    TR(0x11c22); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:0742 mov byte ptr [si - 0x62a5], 1 */
    TR(0x11c27); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:0747 mov byte ptr [si - 0x629c], 1 */
    TR(0x11c2c); SI = 0x38; /* 114e:074c mov si, 0x38 */
    TR(0x11c2f); WW(DS_, (uint16_t)(SI + 0x9d5e), 0xb2); /* 114e:074f mov word ptr [si - 0x62a2], 0xb2 */
    TR(0x11c35); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x48); /* 114e:0755 mov word ptr [si - 0x62a4], 0x48 */
    TR(0x11c3b); SI = 0xa8; /* 114e:075b mov si, 0xa8 */
    TR(0x11c3e); WW(DS_, (uint16_t)(SI + 0x9d5c), 0xf8); /* 114e:075e mov word ptr [si - 0x62a4], 0xf8 */
    TR(0x11c44); /* 114e:0764 cmp ah, 1 */
    TR(0x11c47); if (AH == 0x1) goto L11c59; /* 114e:0767 je 0x11c59 */
L11c49:
    TR(0x11c49); SI = 0x38; /* 114e:0769 mov si, 0x38 */
    TR(0x11c4c); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) + 0x2a)); /* 114e:076c add word ptr [si - 0x62a4], 0x2a */
    TR(0x11c51); SI = 0xa8; /* 114e:0771 mov si, 0xa8 */
    TR(0x11c54); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) + 0x1c)); /* 114e:0774 add word ptr [si - 0x62a4], 0x1c */
L11c59:
    TR(0x11c59); SI = 0xa8; /* 114e:0779 mov si, 0xa8 */
    TR(0x11c5c); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:077c mov byte ptr [si - 0x62a6], 1 */
    TR(0x11c61); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:0781 mov byte ptr [si - 0x62a5], 1 */
    TR(0x11c66); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:0786 mov byte ptr [si - 0x629c], 1 */
    TR(0x11c6b); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x9c); /* 114e:078b mov word ptr [si - 0x62a2], 0x9c */
    TR(0x11c71); BL = RB(DS_, 0xa739); /* 114e:0791 mov bl, byte ptr [0xa739] */
    TR(0x11c75); BH = 0; /* 114e:0795 xor bh, bh */
    TR(0x11c77); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:0797 shl bx, 1 */
    TR(0x11c79); DI = RW(DS_, (uint16_t)(BX + 0xa812)); /* 114e:0799 mov di, word ptr [bx - 0x57ee] */
    TR(0x11c7d); WW(DS_, (uint16_t)(SI + 0x9d52), DI); /* 114e:079d mov word ptr [si - 0x62ae], di */
    TR(0x11c81); WW(DS_, (uint16_t)(SI + 0x9d58), 0x0); /* 114e:07a1 mov word ptr [si - 0x62a8], 0 */
    TR(0x11c87); WW(DS_, 0xa0b8, 0x0); /* 114e:07a7 mov word ptr [0xa0b8], 0 */
    TR(0x11c8d); SI = 0x38; /* 114e:07ad mov si, 0x38 */
    TR(0x11c90); AL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:07b0 mov al, byte ptr [si - 0x6277] */
    TR(0x11c94); AH = RB(DS_, (uint16_t)(SI + 0x9d83)); /* 114e:07b4 mov ah, byte ptr [si - 0x627d] */
    TR(0x11c98); SI = RW(DS_, 0x9e82); /* 114e:07b8 mov si, word ptr [0x9e82] */
    TR(0x11c9c); WB(DS_, (uint16_t)(SI + 0x9e42), AL); /* 114e:07bc mov byte ptr [si - 0x61be], al */
    TR(0x11ca0); WB(DS_, (uint16_t)(SI + 0x9e44), AH); /* 114e:07c0 mov byte ptr [si - 0x61bc], ah */
    TR(0x11ca4); WW(DS_, (uint16_t)(SI + 0x9e32), 0x0); /* 114e:07c4 mov word ptr [si - 0x61ce], 0 */
    TR(0x11caa); WB(DS_, (uint16_t)(SI + 0x9e34), 0xff); /* 114e:07ca mov byte ptr [si - 0x61cc], 0xff */
    TR(0x11caf); WW(DS_, (uint16_t)(SI + 0x9e35), 0x0); /* 114e:07cf mov word ptr [si - 0x61cb], 0 */
    TR(0x11cb5); WB(DS_, (uint16_t)(SI + 0x9e37), 0x0); /* 114e:07d5 mov byte ptr [si - 0x61c9], 0 */
    TR(0x11cba); WW(DS_, (uint16_t)(SI + 0x9e38), 0x10c); /* 114e:07da mov word ptr [si - 0x61c8], 0x10c */
    TR(0x11cc0); WW(DS_, (uint16_t)(SI + 0x9e3a), 0xa2); /* 114e:07e0 mov word ptr [si - 0x61c6], 0xa2 */
    TR(0x11cc6); WW(DS_, (uint16_t)(SI + 0x9e3c), 0x10c); /* 114e:07e6 mov word ptr [si - 0x61c4], 0x10c */
    TR(0x11ccc); WW(DS_, (uint16_t)(SI + 0x9e3e), 0xa2); /* 114e:07ec mov word ptr [si - 0x61c2], 0xa2 */
    TR(0x11cd2); WB(DS_, (uint16_t)(SI + 0x9e40), 0x0); /* 114e:07f2 mov byte ptr [si - 0x61c0], 0 */
    TR(0x11cd7); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:07f7 mov ax, word ptr [si - 0x61c4] */
    TR(0x11cdb); WW(DS_, 0x9fc3, AX); /* 114e:07fb mov word ptr [0x9fc3], ax */
    TR(0x11cde); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:07fe mov ax, word ptr [si - 0x61c2] */
    TR(0x11ce2); WW(DS_, 0x9fc5, AX); /* 114e:0802 mov word ptr [0x9fc5], ax */
    TR(0x11ce5); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:0805 mov bx, word ptr [si - 0x61ce] */
    TR(0x11ce9); CF = 1; /* 114e:0809 stc  */
    TR(0x11cea); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:080a mov al, byte ptr [si - 0x61bf] */
    TR(0x11cee); PUSH(0x0811); goto L153f0; /* 114e:080e call 0x153f0 */
L11cf1:
    TR(0x11cf1); WB(DS_, 0xa084, 0x0); /* 114e:0811 mov byte ptr [0xa084], 0 */
    TR(0x11cf6); WB(DS_, 0xa0c2, 0x0); /* 114e:0816 mov byte ptr [0xa0c2], 0 */
    TR(0x11cfb); DI = POP(); /* 114e:081b pop di */
    TR(0x11cfc); PUSH(0x081f); goto L11d0a; /* 114e:081c call 0x11d0a */
L11cff:
    TR(0x11cff); WB(DS_, 0xa0a2, 0x0); /* 114e:081f mov byte ptr [0xa0a2], 0 */
    TR(0x11d04); WB(DS_, 0xa0a1, 0x0); /* 114e:0824 mov byte ptr [0xa0a1], 0 */
    TR(0x11d09); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0829 ret  */

/* ---- f_114e_082a */
L11d0a:
    TR(0x11d0a); BX = RW(DS_, 0xa0a4); /* 114e:082a mov bx, word ptr [0xa0a4] */
    TR(0x11d0e); BX >>= 1; /* 114e:082e shr bx, 1 */
    TR(0x11d10); AL = RB(DS_, (uint16_t)(BX + 0xad16)); /* 114e:0830 mov al, byte ptr [bx - 0x52ea] */
    TR(0x11d14); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:0834 cwde  */
    TR(0x11d15); BX = AX; /* 114e:0835 mov bx, ax */
    TR(0x11d17); AL = RB(DS_, (uint16_t)(BX + 0xabd8)); /* 114e:0837 mov al, byte ptr [bx - 0x5428] */
    TR(0x11d1b); /* 114e:083b cmp word ptr [0xa0a4], 2 */
    TR(0x11d20); if (RW(DS_, 0xa0a4) == 0x2) goto L11d26; /* 114e:0840 je 0x11d26 */
L11d22:
    TR(0x11d22); AL = RB(DS_, (uint16_t)(BX + 0xabe0)); /* 114e:0842 mov al, byte ptr [bx - 0x5420] */
L11d26:
    TR(0x11d26); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:0846 cwde  */
    TR(0x11d27); BX = AX; /* 114e:0847 mov bx, ax */
    TR(0x11d29); BX <<= 1; /* 114e:0849 shl bx, 1 */
    TR(0x11d2b); SI = RW(DS_, (uint16_t)(BX + 0xacf6)); /* 114e:084b mov si, word ptr [bx - 0x530a] */
    TR(0x11d2f); SI += 0x6; /* 114e:084f add si, 6 */
    TR(0x11d32); PUSH(AX); /* 114e:0852 push ax */
    TR(0x11d33); PUSH(BX); /* 114e:0853 push bx */
    TR(0x11d34); PUSH(DX); /* 114e:0854 push dx */
    TR(0x11d35); PUSH(SI); /* 114e:0855 push si */
    TR(0x11d36); DH = 0x2; /* 114e:0856 mov dh, 2 */
    TR(0x11d38); DL = 0x10; /* 114e:0858 mov dl, 0x10 */
    TR(0x11d3a); SI = SI; /* 114e:085a lea si, [si] */
    TR(0x11d3c); BL = 0x3; /* 114e:085c mov bl, 3 */
    TR(0x11d3e); PUSH(0x0861); goto L17ec0; /* 114e:085e call 0x17ec0 */
L11d41:
    TR(0x11d41); SI = POP(); /* 114e:0861 pop si */
    TR(0x11d42); DX = POP(); /* 114e:0862 pop dx */
    TR(0x11d43); BX = POP(); /* 114e:0863 pop bx */
    TR(0x11d44); AX = POP(); /* 114e:0864 pop ax */
    TR(0x11d45); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0865 ret  */

/* ---- f_114e_0870 */
L11d50:
    TR(0x11d50); /* 114e:0870 cmp byte ptr [0xa0c9], 0 */
    TR(0x11d55); if (RB(DS_, 0xa0c9) != 0x0) goto L11d5a; /* 114e:0875 jne 0x11d5a */
L11d57:
    TR(0x11d57); goto L11dc4; /* 114e:0877 jmp 0x11dc4 */
L11d5a:
    TR(0x11d5a); /* 114e:087a cmp word ptr [0xa080], 0 */
    TR(0x11d5f); if (RW(DS_, 0xa080) != 0x0) goto L11d6a; /* 114e:087f jne 0x11d6a */
L11d61:
    TR(0x11d61); WW(DS_, 0x9fd8, 0x0); /* 114e:0881 mov word ptr [0x9fd8], 0 */
    TR(0x11d67); goto L11db3; /* 114e:0887 jmp 0x11db3 */
L11d6a:
    TR(0x11d6a); /* 114e:088a cmp byte ptr [0xa0a0], 0 */
    TR(0x11d6f); if (RB(DS_, 0xa0a0) == 0x0) goto L11d7f; /* 114e:088f je 0x11d7f */
L11d71:
    TR(0x11d71); /* 114e:0891 cmp byte ptr [0x9bd2], 0 */
    TR(0x11d76); if (RB(DS_, 0x9bd2) == 0x0) goto L11da4; /* 114e:0896 je 0x11da4 */
L11d78:
    TR(0x11d78); WW(DS_, 0x9fdc, (uint16_t)(RW(DS_, 0x9fdc) + 1)); /* 114e:0898 inc word ptr [0x9fdc] */
    TR(0x11d7c); goto L11da4; /* 114e:089c jmp 0x11da4 */
L11d7f:
    TR(0x11d7f); AX = RW(DS_, 0x9fd8); /* 114e:089f mov ax, word ptr [0x9fd8] */
    TR(0x11d82); BX = RW(DS_, 0x9fd6); /* 114e:08a2 mov bx, word ptr [0x9fd6] */
    TR(0x11d86); AX += RW(DS_, 0x9fe0); /* 114e:08a6 add ax, word ptr [0x9fe0] */
    TR(0x11d8a); /* 114e:08aa cmp ax, 0x48 */
    TR(0x11d8d); if (AX > 0x48) goto L11d95; /* 114e:08ad ja 0x11d95 */
    TR(0x11d8f); AX = 0x48; /* 114e:08af mov ax, 0x48 */
    TR(0x11d92); goto L11d9d; /* 114e:08b2 jmp 0x11d9d */
L11d95:
    TR(0x11d95); /* 114e:08b5 cmp ax, 0x78 */
    TR(0x11d98); if (AX < 0x78) goto L11d9d; /* 114e:08b8 jb 0x11d9d */
    TR(0x11d9a); AX = 0x78; /* 114e:08ba mov ax, 0x78 */
L11d9d:
    TR(0x11d9d); WW(DS_, 0x9fd8, AX); /* 114e:08bd mov word ptr [0x9fd8], ax */
    TR(0x11da0); WW(DS_, 0x9fda, BX); /* 114e:08c0 mov word ptr [0x9fda], bx */
L11da4:
    TR(0x11da4); AX = RW(DS_, 0x9fd8); /* 114e:08c4 mov ax, word ptr [0x9fd8] */
    TR(0x11da7); /* 114e:08c7 cmp ax, 0 */
    TR(0x11daa); if (AX == 0x0) goto L11db3; /* 114e:08ca je 0x11db3 */
L11dac:
    TR(0x11dac); AX = RW(DS_, 0x9fd4); /* 114e:08cc mov ax, word ptr [0x9fd4] */
    TR(0x11daf); BX = RW(DS_, 0x9fd6); /* 114e:08cf mov bx, word ptr [0x9fd6] */
L11db3:
    TR(0x11db3); DI = 0xc226; /* 114e:08d3 mov di, 0xc226 */
    TR(0x11db6); CF = 1; /* 114e:08d6 stc  */
    TR(0x11db7); PUSH(0x08da); goto L154bf; /* 114e:08d7 call 0x154bf */
L11dba:
    TR(0x11dba); /* 114e:08da cmp byte ptr [0x9fc9], 1 */
    TR(0x11dbf); if (RB(DS_, 0x9fc9) == 0x1) goto L11dd2; /* 114e:08df je 0x11dd2 */
L11dc1:
    TR(0x11dc1); goto L11e1c; /* 114e:08e1 jmp 0x11e1c */
L11dc4:
    TR(0x11dc4); /* 114e:08e4 cmp byte ptr [0x9fdf], 0 */
    TR(0x11dc9); if (RB(DS_, 0x9fdf) != 0x0) goto L11e1c; /* 114e:08e9 jne 0x11e1c */
L11dcb:
    TR(0x11dcb); /* 114e:08eb cmp byte ptr [0x9fc9], 0 */
    TR(0x11dd0); if (RB(DS_, 0x9fc9) == 0x0) goto L11e02; /* 114e:08f0 je 0x11e02 */
L11dd2:
    TR(0x11dd2); SI = 0x0; /* 114e:08f2 mov si, 0 */
    TR(0x11dd5); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d7f)), b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:08f5 cmp byte ptr [si - 0x6281], 0x80 */
    TR(0x11dda); if (!ZF) goto L11ddd; /* 114e:08fa jne 0x11ddd */
L11ddc:
    TR(0x11ddc); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:08fc ret  */
L11ddd:
    TR(0x11ddd); BX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:08fd mov bx, word ptr [si - 0x62a4] */
    TR(0x11de1); AL = RB(DS_, (uint16_t)(SI + 0x9d7f)); /* 114e:0901 mov al, byte ptr [si - 0x6281] */
    TR(0x11de5); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:0905 cwde  */
    TR(0x11de6); BX += AX; /* 114e:0906 add bx, ax */
    TR(0x11de8); AL = RB(DS_, (uint16_t)(SI + 0x9d60)); /* 114e:0908 mov al, byte ptr [si - 0x62a0] */
    TR(0x11dec); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:090c cwde  */
    TR(0x11ded); BX -= AX; /* 114e:090d sub bx, ax */
    TR(0x11def); WW(DS_, 0x9fd8, BX); /* 114e:090f mov word ptr [0x9fd8], bx */
    TR(0x11df3); BX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:0913 mov bx, word ptr [si - 0x62a2] */
    TR(0x11df7); AL = RB(DS_, (uint16_t)(SI + 0x9d80)); /* 114e:0917 mov al, byte ptr [si - 0x6280] */
    TR(0x11dfb); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:091b cwde  */
    TR(0x11dfc); BX -= AX; /* 114e:091c sub bx, ax */
    TR(0x11dfe); WW(DS_, 0x9fda, BX); /* 114e:091e mov word ptr [0x9fda], bx */
L11e02:
    TR(0x11e02); WW(DS_, 0x9fdc, 0x1); /* 114e:0922 mov word ptr [0x9fdc], 1 */
    TR(0x11e08); /* 114e:0928 cmp byte ptr [0x9fc9], 1 */
    TR(0x11e0d); if (RB(DS_, 0x9fc9) == 0x1) goto L11e1c; /* 114e:092d je 0x11e1c */
L11e0f:
    TR(0x11e0f); /* 114e:092f cmp byte ptr [0xa0ca], 0 */
    TR(0x11e14); if (RB(DS_, 0xa0ca) == 0x0) goto L11e1c; /* 114e:0934 je 0x11e1c */
L11e16:
    TR(0x11e16); WW(DS_, 0x9fdc, 0x10); /* 114e:0936 mov word ptr [0x9fdc], 0x10 */
L11e1c:
    TR(0x11e1c); AX = RW(DS_, 0x9fd8); /* 114e:093c mov ax, word ptr [0x9fd8] */
    TR(0x11e1f); BX = RW(DS_, 0x9fda); /* 114e:093f mov bx, word ptr [0x9fda] */
    TR(0x11e23); /* 114e:0943 cmp ax, 0 */
    TR(0x11e26); if (AX != 0x0) goto L11e2e; /* 114e:0946 jne 0x11e2e */
L11e28:
    TR(0x11e28); WW(DS_, 0x9fdc, 0x0); /* 114e:0948 mov word ptr [0x9fdc], 0 */
L11e2e:
    TR(0x11e2e); BX += RW(DS_, 0x9fdc); /* 114e:094e add bx, word ptr [0x9fdc] */
    TR(0x11e32); CF = 0; /* 114e:0952 clc  */
    TR(0x11e33); DI = 0xc22a; /* 114e:0953 mov di, 0xc22a */
    TR(0x11e36); PUSH(0x0959); goto L154bf; /* 114e:0956 call 0x154bf */
L11e39:
    TR(0x11e39); AX = RW(DS_, 0x9fd8); /* 114e:0959 mov ax, word ptr [0x9fd8] */
    TR(0x11e3c); BX = RW(DS_, 0x9fda); /* 114e:095c mov bx, word ptr [0x9fda] */
    TR(0x11e40); CF = 0; /* 114e:0960 clc  */
    TR(0x11e41); DI = 0xc226; /* 114e:0961 mov di, 0xc226 */
    TR(0x11e44); goto L154bf; /* 114e:0964 jmp 0x154bf */

/* ---- f_114e_0967 */
L11e47:
    TR(0x11e47); WB(DS_, 0x9fcd, 0x0); /* 114e:0967 mov byte ptr [0x9fcd], 0 */
    TR(0x11e4c); /* 114e:096c cmp byte ptr [0x9fc9], 1 */
    TR(0x11e51); if (RB(DS_, 0x9fc9) == 0x1) goto L11e89; /* 114e:0971 je 0x11e89 */
L11e53:
    TR(0x11e53); /* 114e:0973 cmp word ptr [0xa080], 0 */
    TR(0x11e58); if (RW(DS_, 0xa080) != 0x0) goto L11e89; /* 114e:0978 jne 0x11e89 */
L11e5a:
    TR(0x11e5a); SI = 0x0; /* 114e:097a mov si, 0 */
    TR(0x11e5d); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:097d mov ax, word ptr [si - 0x62a2] */
    TR(0x11e61); /* 114e:0981 cmp ax, 0 */
    TR(0x11e64); if (AX == 0x0) goto L11e71; /* 114e:0984 je 0x11e71 */
L11e66:
    TR(0x11e66); /* 114e:0986 cmp ax, word ptr [0x9fda] */
    TR(0x11e6a); if (AX > RW(DS_, 0x9fda)) goto L11e71; /* 114e:098a ja 0x11e71 */
L11e6c:
    TR(0x11e6c); WB(DS_, 0x9fcd, (uint8_t)(RB(DS_, 0x9fcd) | 0x1)); /* 114e:098c or byte ptr [0x9fcd], 1 */
L11e71:
    TR(0x11e71); SI = 0x38; /* 114e:0991 mov si, 0x38 */
    TR(0x11e74); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:0994 mov ax, word ptr [si - 0x62a2] */
    TR(0x11e78); { uint16_t a_ = AX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0998 cmp ax, 0 */
    TR(0x11e7b); if (ZF) goto L11e88; /* 114e:099b je 0x11e88 */
L11e7d:
    TR(0x11e7d); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fda); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:099d cmp ax, word ptr [0x9fda] */
    TR(0x11e81); if (!CF && !ZF) goto L11e88; /* 114e:09a1 ja 0x11e88 */
L11e83:
    TR(0x11e83); { uint8_t a_ = RB(DS_, 0x9fcd), b_ = 0x2; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0x9fcd, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:09a3 or byte ptr [0x9fcd], 2 */
L11e88:
    TR(0x11e88); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:09a8 ret  */
L11e89:
    TR(0x11e89); WB(DS_, 0x9fcd, 0x3); /* 114e:09a9 mov byte ptr [0x9fcd], 3 */
    TR(0x11e8e); SI = 0x38; /* 114e:09ae mov si, 0x38 */
    TR(0x11e91); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:09b1 mov ax, word ptr [si - 0x62a2] */
    TR(0x11e95); { uint16_t a_ = AX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:09b5 cmp ax, 0 */
    TR(0x11e98); if (ZF) goto L11e88; /* 114e:09b8 je 0x11e88 */
L11e9a:
    TR(0x11e9a); SI = 0x0; /* 114e:09ba mov si, 0 */
    TR(0x11e9d); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:09bd cmp ax, word ptr [si - 0x62a2] */
    TR(0x11ea1); if (CF || ZF) goto L11e88; /* 114e:09c1 jbe 0x11e88 */
L11ea3:
    TR(0x11ea3); { uint8_t a_ = RB(DS_, 0x9fcd), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x9fcd, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:09c3 dec byte ptr [0x9fcd] */
    TR(0x11ea7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:09c7 ret  */

/* ---- f_114e_09c8 */
L11ea8:
    TR(0x11ea8); AX = 0x0; /* 114e:09c8 mov ax, 0 */
    TR(0x11eab); BX = 0x0; /* 114e:09cb mov bx, 0 */
    TR(0x11eae); CF = 0; /* 114e:09ce clc  */
    TR(0x11eaf); DI = 0xc226; /* 114e:09cf mov di, 0xc226 */
    TR(0x11eb2); PUSH(0x09d5); goto L154bf; /* 114e:09d2 call 0x154bf */
L11eb5:
    TR(0x11eb5); goto L16656; /* 114e:09d5 jmp 0x16656 */

/* ---- f_114e_09d8 */
L11eb8:
    TR(0x11eb8); PUSH(SI); /* 114e:09d8 push si */
    TR(0x11eb9); PUSH(0x09dc); goto L12291; /* 114e:09d9 call 0x12291 */
L11ebc:
    TR(0x11ebc); PUSH(AX); /* 114e:09dc push ax */
    TR(0x11ebd); PUSH(BX); /* 114e:09dd push bx */
    TR(0x11ebe); PUSH(DX); /* 114e:09de push dx */
    TR(0x11ebf); PUSH(SI); /* 114e:09df push si */
    TR(0x11ec0); DH = 0x17; /* 114e:09e0 mov dh, 0x17 */
    TR(0x11ec2); DL = 0x3; /* 114e:09e2 mov dl, 3 */
    TR(0x11ec4); SI = 0xa13d; /* 114e:09e4 lea si, [0xa13d] */
    TR(0x11ec8); BL = 0x3; /* 114e:09e8 mov bl, 3 */
    TR(0x11eca); PUSH(0x09ed); goto L17ec0; /* 114e:09ea call 0x17ec0 */
L11ecd:
    TR(0x11ecd); SI = POP(); /* 114e:09ed pop si */
    TR(0x11ece); DX = POP(); /* 114e:09ee pop dx */
    TR(0x11ecf); BX = POP(); /* 114e:09ef pop bx */
    TR(0x11ed0); AX = POP(); /* 114e:09f0 pop ax */
    TR(0x11ed1); PUSH(CX); /* 114e:09f1 push cx */
    TR(0x11ed2); CX = 0x24; /* 114e:09f2 mov cx, 0x24 */
L11ed5:
    TR(0x11ed5); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:09f5 test byte ptr [0xabc4], 1 */
    TR(0x11eda); if (ZF) { POLL_POINT(0x09f5); goto L11ed5; } /* 114e:09fa je 0x11ed5 */
L11edc:
    TR(0x11edc); WB(DS_, 0xabc4, 0x0); /* 114e:09fc mov byte ptr [0xabc4], 0 */
    TR(0x11ee1); if (--CX) goto L11ed5; /* 114e:0a01 loop 0x11ed5 */
L11ee3:
    TR(0x11ee3); CX = POP(); /* 114e:0a03 pop cx */
    TR(0x11ee4); SI = RW(DS_, 0x9e82); /* 114e:0a04 mov si, word ptr [0x9e82] */
    TR(0x11ee8); WW(DS_, (uint16_t)(SI + 0x9e32), 0xffff); /* 114e:0a08 mov word ptr [si - 0x61ce], 0xffff */
    TR(0x11eee); PUSH(0x0a11); goto L11be6; /* 114e:0a0e call 0x11be6 */
L11ef1:
    TR(0x11ef1); PUSH(0x0a14); goto L142bc; /* 114e:0a11 call 0x142bc */
L11ef4:
    TR(0x11ef4); PUSH(0x0a17); goto L1366c; /* 114e:0a14 call 0x1366c */
L11ef7:
    TR(0x11ef7); SI = POP(); /* 114e:0a17 pop si */
    TR(0x11ef8); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0a18 ret  */

/* ---- f_114e_0a19 */
L11ef9:
    TR(0x11ef9); PUSH(SI); /* 114e:0a19 push si */
    TR(0x11efa); SI = 0x38; /* 114e:0a1a mov si, 0x38 */
    TR(0x11efd); WW(DS_, (uint16_t)(SI + 0x9d54), 0x0); /* 114e:0a1d mov word ptr [si - 0x62ac], 0 */
    TR(0x11f03); SI = 0x2; /* 114e:0a23 mov si, 2 */
    TR(0x11f06); CF = 0; /* 114e:0a26 clc  */
    TR(0x11f07); PUSH(0x0a2a); goto L15dd2; /* 114e:0a27 call 0x15dd2 */
L11f0a:
    TR(0x11f0a); SI = 0x0; /* 114e:0a2a mov si, 0 */
    TR(0x11f0d); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:0a2d mov byte ptr [si - 0x62a6], 1 */
    TR(0x11f12); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:0a32 mov byte ptr [si - 0x62a5], 1 */
    TR(0x11f17); WW(DS_, (uint16_t)(SI + 0x9d5c), 0xa8); /* 114e:0a37 mov word ptr [si - 0x62a4], 0xa8 */
    TR(0x11f1d); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x9a); /* 114e:0a3d mov word ptr [si - 0x62a2], 0x9a */
    TR(0x11f23); PUSH(0x0a46); goto L16656; /* 114e:0a43 call 0x16656 */
L11f26:
    TR(0x11f26); PUSH(AX); /* 114e:0a46 push ax */
    TR(0x11f27); PUSH(BX); /* 114e:0a47 push bx */
    TR(0x11f28); PUSH(DX); /* 114e:0a48 push dx */
    TR(0x11f29); PUSH(SI); /* 114e:0a49 push si */
    TR(0x11f2a); DH = 0x17; /* 114e:0a4a mov dh, 0x17 */
    TR(0x11f2c); DL = 0x3; /* 114e:0a4c mov dl, 3 */
    TR(0x11f2e); SI = 0xa132; /* 114e:0a4e lea si, [0xa132] */
    TR(0x11f32); BL = 0x3; /* 114e:0a52 mov bl, 3 */
    TR(0x11f34); PUSH(0x0a57); goto L17ec0; /* 114e:0a54 call 0x17ec0 */
L11f37:
    TR(0x11f37); SI = POP(); /* 114e:0a57 pop si */
    TR(0x11f38); DX = POP(); /* 114e:0a58 pop dx */
    TR(0x11f39); BX = POP(); /* 114e:0a59 pop bx */
    TR(0x11f3a); AX = POP(); /* 114e:0a5a pop ax */
    TR(0x11f3b); PUSH(0x0a5e); goto L12291; /* 114e:0a5b call 0x12291 */
L11f3e:
    TR(0x11f3e); SI = RW(DS_, 0x9e82); /* 114e:0a5e mov si, word ptr [0x9e82] */
    TR(0x11f42); WB(DS_, (uint16_t)(SI + 0x9e40), 0x1); /* 114e:0a62 mov byte ptr [si - 0x61c0], 1 */
    TR(0x11f47); CX = 0x90; /* 114e:0a67 mov cx, 0x90 */
L11f4a:
    TR(0x11f4a); PUSH(CX); /* 114e:0a6a push cx */
L11f4b:
    TR(0x11f4b); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0a6b test byte ptr [0xabc4], 1 */
    TR(0x11f50); if (ZF) { POLL_POINT(0x0a6b); goto L11f4b; } /* 114e:0a70 je 0x11f4b */
    TR(0x11f52); WB(DS_, 0xabc4, 0x0); /* 114e:0a72 mov byte ptr [0xabc4], 0 */
    TR(0x11f57); PUSH(0x0a7a); goto L144e5; /* 114e:0a77 call 0x144e5 */
L11f5a:
    TR(0x11f5a); PUSH(0x0a7d); goto L1457a; /* 114e:0a7a call 0x1457a */
L11f5d:
    TR(0x11f5d); PUSH(0x0a80); goto L12374; /* 114e:0a7d call 0x12374 */
L11f60:
    TR(0x11f60); PUSH(0x0a83); goto L12892; /* 114e:0a80 call 0x12892 */
L11f63:
    TR(0x11f63); PUSH(0x0a86); goto L16656; /* 114e:0a83 call 0x16656 */
L11f66:
    TR(0x11f66); CX = POP(); /* 114e:0a86 pop cx */
    TR(0x11f67); if (--CX) goto L11f4a; /* 114e:0a87 loop 0x11f4a */
    TR(0x11f69); PUSH(0x0a8c); goto L11be6; /* 114e:0a89 call 0x11be6 */
L11f6c:
    TR(0x11f6c); PUSH(0x0a8f); goto L1366c; /* 114e:0a8c call 0x1366c */
L11f6f:
    TR(0x11f6f); SI = POP(); /* 114e:0a8f pop si */
    TR(0x11f70); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0a90 ret  */

/* ---- f_114e_0a91 */
L11f71:
    TR(0x11f71); PUSH(AX); /* 114e:0a91 push ax */
    TR(0x11f72); PUSH(BX); /* 114e:0a92 push bx */
    TR(0x11f73); PUSH(DX); /* 114e:0a93 push dx */
    TR(0x11f74); PUSH(SI); /* 114e:0a94 push si */
    TR(0x11f75); DH = 0x17; /* 114e:0a95 mov dh, 0x17 */
    TR(0x11f77); DL = 0x3; /* 114e:0a97 mov dl, 3 */
    TR(0x11f79); SI = 0xa127; /* 114e:0a99 lea si, [0xa127] */
    TR(0x11f7d); BL = 0x3; /* 114e:0a9d mov bl, 3 */
    TR(0x11f7f); PUSH(0x0aa2); goto L17ec0; /* 114e:0a9f call 0x17ec0 */
L11f82:
    TR(0x11f82); SI = POP(); /* 114e:0aa2 pop si */
    TR(0x11f83); DX = POP(); /* 114e:0aa3 pop dx */
    TR(0x11f84); BX = POP(); /* 114e:0aa4 pop bx */
    TR(0x11f85); AX = POP(); /* 114e:0aa5 pop ax */
    TR(0x11f86); SI = 0x38; /* 114e:0aa6 mov si, 0x38 */
    TR(0x11f89); DI = 0xa762; /* 114e:0aa9 mov di, 0xa762 */
    TR(0x11f8c); AL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:0aac mov al, byte ptr [si - 0x6277] */
    TR(0x11f90); PUSH(0x0ab3); goto L11b43; /* 114e:0ab0 call 0x11b43 */
L11f93:
    TR(0x11f93); WB(DS_, 0xa738, AL); /* 114e:0ab3 mov byte ptr [0xa738], al */
    TR(0x11f96); WB(DS_, 0xa739, AH); /* 114e:0ab6 mov byte ptr [0xa739], ah */
    TR(0x11f9a); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:0aba mov byte ptr [si - 0x62a6], 1 */
    TR(0x11f9f); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:0abf mov byte ptr [si - 0x62a5], 1 */
    TR(0x11fa4); CX = 0xa; /* 114e:0ac4 mov cx, 0xa */
L11fa7:
    TR(0x11fa7); PUSH(CX); /* 114e:0ac7 push cx */
    TR(0x11fa8); PUSH(CX); /* 114e:0ac8 push cx */
    TR(0x11fa9); CX = 0x3; /* 114e:0ac9 mov cx, 3 */
L11fac:
    TR(0x11fac); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:0acc test byte ptr [0xabc4], 1 */
    TR(0x11fb1); if (ZF) { POLL_POINT(0x0acc); goto L11fac; } /* 114e:0ad1 je 0x11fac */
    TR(0x11fb3); WB(DS_, 0xabc4, 0x0); /* 114e:0ad3 mov byte ptr [0xabc4], 0 */
    TR(0x11fb8); if (--CX) goto L11fac; /* 114e:0ad8 loop 0x11fac */
    TR(0x11fba); CX = POP(); /* 114e:0ada pop cx */
    TR(0x11fbb); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:0adb mov byte ptr [si - 0x62a6], 1 */
    TR(0x11fc0); PUSH(0x0ae3); goto L143ca; /* 114e:0ae0 call 0x143ca */
L11fc3:
    TR(0x11fc3); PUSH(0x0ae6); goto L16656; /* 114e:0ae3 call 0x16656 */
L11fc6:
    TR(0x11fc6); CX = POP(); /* 114e:0ae6 pop cx */
    TR(0x11fc7); if (--CX) goto L11fa7; /* 114e:0ae7 loop 0x11fa7 */
    TR(0x11fc9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0ae9 ret  */

/* ---- f_114e_0aea */
L11fca:
    TR(0x11fca); SI = RW(DS_, 0x9e82); /* 114e:0aea mov si, word ptr [0x9e82] */
    TR(0x11fce); WB(DS_, (uint16_t)(SI + 0x9e40), 0x1); /* 114e:0aee mov byte ptr [si - 0x61c0], 1 */
    TR(0x11fd3); WB(DS_, 0xa0a0, 0x1); /* 114e:0af3 mov byte ptr [0xa0a0], 1 */
    TR(0x11fd8); BL = RB(DS_, 0x9bd1); /* 114e:0af8 mov bl, byte ptr [0x9bd1] */
    TR(0x11fdc); BL &= 0x1f; /* 114e:0afc and bl, 0x1f */
    TR(0x11fdf); BH = 0; /* 114e:0aff xor bh, bh */
    TR(0x11fe1); BX <<= 1; /* 114e:0b01 shl bx, 1 */
    TR(0x11fe3); BX <<= 1; /* 114e:0b03 shl bx, 1 */
    TR(0x11fe5); BX <<= 1; /* 114e:0b05 shl bx, 1 */
    TR(0x11fe7); BX += 0x9aa5; /* 114e:0b07 add bx, 0x9aa5 */
    TR(0x11feb); AL = RB(DS_, BX); /* 114e:0b0b mov al, byte ptr [bx] */
    TR(0x11fed); /* 114e:0b0d cmp al, 0xff */
    TR(0x11fef); if (AL != 0xff) goto L12006; /* 114e:0b0f jne 0x12006 */
L11ff1:
    TR(0x11ff1); AL = RB(DS_, (uint16_t)(BX + 0x1)); /* 114e:0b11 mov al, byte ptr [bx + 1] */
    TR(0x11ff4); WB(DS_, 0x9bd2, AL); /* 114e:0b14 mov byte ptr [0x9bd2], al */
    TR(0x11ff7); AL = RB(DS_, (uint16_t)(BX + 0x2)); /* 114e:0b17 mov al, byte ptr [bx + 2] */
    TR(0x11ffa); WB(DS_, 0x9bd3, AL); /* 114e:0b1a mov byte ptr [0x9bd3], al */
    TR(0x11ffd); AX = RW(DS_, (uint16_t)(BX + 0x5)); /* 114e:0b1d mov ax, word ptr [bx + 5] */
    TR(0x12000); WW(DS_, 0x9d26, AX); /* 114e:0b20 mov word ptr [0x9d26], ax */
    TR(0x12003); goto L120eb; /* 114e:0b23 jmp 0x120eb */
L12006:
    TR(0x12006); AH = 0; /* 114e:0b26 xor ah, ah */
    TR(0x12008); WW(DS_, 0x9bd4, AX); /* 114e:0b28 mov word ptr [0x9bd4], ax */
    TR(0x1200b); WW(DS_, 0xa085, AX); /* 114e:0b2b mov word ptr [0xa085], ax */
    TR(0x1200e); AL = RB(DS_, (uint16_t)(BX + 0x1)); /* 114e:0b2e mov al, byte ptr [bx + 1] */
    TR(0x12011); WB(DS_, 0x9bd2, AL); /* 114e:0b31 mov byte ptr [0x9bd2], al */
    TR(0x12014); AL = RB(DS_, (uint16_t)(BX + 0x2)); /* 114e:0b34 mov al, byte ptr [bx + 2] */
    TR(0x12017); WB(DS_, 0x9bd3, AL); /* 114e:0b37 mov byte ptr [0x9bd3], al */
    TR(0x1201a); AX = RW(DS_, (uint16_t)(BX + 0x3)); /* 114e:0b3a mov ax, word ptr [bx + 3] */
    TR(0x1201d); BL = AH; /* 114e:0b3d mov bl, ah */
    TR(0x1201f); AH = 0x0; /* 114e:0b3f mov ah, 0 */
    TR(0x12021); BH = 0x0; /* 114e:0b41 mov bh, 0 */
    TR(0x12023); WW(DS_, 0x9bd6, AX); /* 114e:0b43 mov word ptr [0x9bd6], ax */
    TR(0x12026); WW(DS_, 0x9bd8, BX); /* 114e:0b46 mov word ptr [0x9bd8], bx */
    TR(0x1202a); AX = RW(DS_, (uint16_t)(BX + 0x5)); /* 114e:0b4a mov ax, word ptr [bx + 5] */
    TR(0x1202d); WW(DS_, 0x9d26, AX); /* 114e:0b4d mov word ptr [0x9d26], ax */
    TR(0x12030); BX = RW(DS_, 0xa085); /* 114e:0b50 mov bx, word ptr [0xa085] */
    TR(0x12034); BX <<= 1; /* 114e:0b54 shl bx, 1 */
    TR(0x12036); BX <<= 1; /* 114e:0b56 shl bx, 1 */
    TR(0x12038); AX = RW(DS_, (uint16_t)(BX + 0x9ba5)); /* 114e:0b58 mov ax, word ptr [bx - 0x645b] */
    TR(0x1203c); WW(DS_, 0xa96e, AX); /* 114e:0b5c mov word ptr [0xa96e], ax */
    TR(0x1203f); AX = RW(DS_, (uint16_t)(BX + 0x9ba7)); /* 114e:0b5f mov ax, word ptr [bx - 0x6459] */
    TR(0x12043); WW(DS_, 0xa970, AX); /* 114e:0b63 mov word ptr [0xa970], ax */
    TR(0x12046); WW(DS_, 0xa96a, 0x10c); /* 114e:0b66 mov word ptr [0xa96a], 0x10c */
    TR(0x1204c); WW(DS_, 0xa96c, 0xa2); /* 114e:0b6c mov word ptr [0xa96c], 0xa2 */
    TR(0x12052); WW(DS_, 0x9e90, 0x10c); /* 114e:0b72 mov word ptr [0x9e90], 0x10c */
    TR(0x12058); WW(DS_, 0x9e92, 0xa2); /* 114e:0b78 mov word ptr [0x9e92], 0xa2 */
    TR(0x1205e); AX = 0x5; /* 114e:0b7e mov ax, 5 */
    TR(0x12061); PUSH(0x0b84); goto L16066; /* 114e:0b81 call 0x16066 */
L12064:
    TR(0x12064); WW(DS_, 0xa970, (uint16_t)(RW(DS_, 0xa970) - AX)); /* 114e:0b84 sub word ptr [0xa970], ax */
    TR(0x12068); AX <<= 1; /* 114e:0b88 shl ax, 1 */
    TR(0x1206a); AX <<= 1; /* 114e:0b8a shl ax, 1 */
    TR(0x1206c); AX <<= 1; /* 114e:0b8c shl ax, 1 */
    TR(0x1206e); WW(DS_, 0xa978, AX); /* 114e:0b8e mov word ptr [0xa978], ax */
    TR(0x12071); AX = 0x8; /* 114e:0b91 mov ax, 8 */
    TR(0x12074); PUSH(0x0b97); goto L16066; /* 114e:0b94 call 0x16066 */
L12077:
    TR(0x12077); AX = (uint16_t)(0u - AX); /* 114e:0b97 neg ax */
    TR(0x12079); WW(DS_, 0xa96e, (uint16_t)(RW(DS_, 0xa96e) + AX)); /* 114e:0b99 add word ptr [0xa96e], ax */
    TR(0x1207d); AX <<= 1; /* 114e:0b9d shl ax, 1 */
    TR(0x1207f); AX <<= 1; /* 114e:0b9f shl ax, 1 */
    TR(0x12081); AX <<= 1; /* 114e:0ba1 shl ax, 1 */
    TR(0x12083); WW(DS_, 0xa976, AX); /* 114e:0ba3 mov word ptr [0xa976], ax */
    TR(0x12086); AX = 0x8; /* 114e:0ba6 mov ax, 8 */
    TR(0x12089); PUSH(0x0bac); goto L16066; /* 114e:0ba9 call 0x16066 */
L1208c:
    TR(0x1208c); WW(DS_, 0xa96e, (uint16_t)(RW(DS_, 0xa96e) + AX)); /* 114e:0bac add word ptr [0xa96e], ax */
    TR(0x12090); AX <<= 1; /* 114e:0bb0 shl ax, 1 */
    TR(0x12092); AX <<= 1; /* 114e:0bb2 shl ax, 1 */
    TR(0x12094); AX <<= 1; /* 114e:0bb4 shl ax, 1 */
    TR(0x12096); WW(DS_, 0xa976, (uint16_t)(RW(DS_, 0xa976) + AX)); /* 114e:0bb6 add word ptr [0xa976], ax */
    TR(0x1209a); PUSH(0x0bbd); goto L12628; /* 114e:0bba call 0x12628 */
L1209d:
    TR(0x1209d); WW(DS_, 0xa99e, 0x0); /* 114e:0bbd mov word ptr [0xa99e], 0 */
    TR(0x120a3); WW(DS_, 0xa9a0, 0x0); /* 114e:0bc3 mov word ptr [0xa9a0], 0 */
    TR(0x120a9); WW(DS_, 0xa9a2, 0x0); /* 114e:0bc9 mov word ptr [0xa9a2], 0 */
    TR(0x120af); WW(DS_, 0xa9a4, 0x0); /* 114e:0bcf mov word ptr [0xa9a4], 0 */
    TR(0x120b5); PUSH(0x0bd8); goto L11be6; /* 114e:0bd5 call 0x11be6 */
L120b8:
    TR(0x120b8); /* 114e:0bd8 cmp byte ptr [0x9bd2], 0 */
    TR(0x120bd); if (RB(DS_, 0x9bd2) == 0x0) goto L120d5; /* 114e:0bdd je 0x120d5 */
L120bf:
    TR(0x120bf); PUSH(AX); /* 114e:0bdf push ax */
    TR(0x120c0); PUSH(BX); /* 114e:0be0 push bx */
    TR(0x120c1); PUSH(DX); /* 114e:0be1 push dx */
    TR(0x120c2); PUSH(SI); /* 114e:0be2 push si */
    TR(0x120c3); DH = 0x17; /* 114e:0be3 mov dh, 0x17 */
    TR(0x120c5); DL = 0x3; /* 114e:0be5 mov dl, 3 */
    TR(0x120c7); SI = 0xa106; /* 114e:0be7 lea si, [0xa106] */
    TR(0x120cb); BL = 0x3; /* 114e:0beb mov bl, 3 */
    TR(0x120cd); PUSH(0x0bf0); goto L17ec0; /* 114e:0bed call 0x17ec0 */
L120d0:
    TR(0x120d0); SI = POP(); /* 114e:0bf0 pop si */
    TR(0x120d1); DX = POP(); /* 114e:0bf1 pop dx */
    TR(0x120d2); BX = POP(); /* 114e:0bf2 pop bx */
    TR(0x120d3); AX = POP(); /* 114e:0bf3 pop ax */
    TR(0x120d4); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0bf4 ret  */
L120d5:
    TR(0x120d5); PUSH(AX); /* 114e:0bf5 push ax */
    TR(0x120d6); PUSH(BX); /* 114e:0bf6 push bx */
    TR(0x120d7); PUSH(DX); /* 114e:0bf7 push dx */
    TR(0x120d8); PUSH(SI); /* 114e:0bf8 push si */
    TR(0x120d9); DH = 0x17; /* 114e:0bf9 mov dh, 0x17 */
    TR(0x120db); DL = 0x3; /* 114e:0bfb mov dl, 3 */
    TR(0x120dd); SI = 0xa111; /* 114e:0bfd lea si, [0xa111] */
    TR(0x120e1); BL = 0x3; /* 114e:0c01 mov bl, 3 */
    TR(0x120e3); PUSH(0x0c06); goto L17ec0; /* 114e:0c03 call 0x17ec0 */
L120e6:
    TR(0x120e6); SI = POP(); /* 114e:0c06 pop si */
    TR(0x120e7); DX = POP(); /* 114e:0c07 pop dx */
    TR(0x120e8); BX = POP(); /* 114e:0c08 pop bx */
    TR(0x120e9); AX = POP(); /* 114e:0c09 pop ax */
    TR(0x120ea); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0c0a ret  */
L120eb:
    TR(0x120eb); WB(DS_, 0xa0c7, 0x0); /* 114e:0c0b mov byte ptr [0xa0c7], 0 */
    TR(0x120f0); WB(DS_, 0xa0c8, 0x1); /* 114e:0c10 mov byte ptr [0xa0c8], 1 */
    TR(0x120f5); PUSH(AX); /* 114e:0c15 push ax */
    TR(0x120f6); PUSH(BX); /* 114e:0c16 push bx */
    TR(0x120f7); PUSH(DX); /* 114e:0c17 push dx */
    TR(0x120f8); PUSH(SI); /* 114e:0c18 push si */
    TR(0x120f9); DH = 0x17; /* 114e:0c19 mov dh, 0x17 */
    TR(0x120fb); DL = 0x3; /* 114e:0c1b mov dl, 3 */
    TR(0x120fd); SI = 0xa11c; /* 114e:0c1d lea si, [0xa11c] */
    TR(0x12101); BL = 0x3; /* 114e:0c21 mov bl, 3 */
    TR(0x12103); PUSH(0x0c26); goto L17ec0; /* 114e:0c23 call 0x17ec0 */
L12106:
    TR(0x12106); SI = POP(); /* 114e:0c26 pop si */
    TR(0x12107); DX = POP(); /* 114e:0c27 pop dx */
    TR(0x12108); BX = POP(); /* 114e:0c28 pop bx */
    TR(0x12109); AX = POP(); /* 114e:0c29 pop ax */
    TR(0x1210a); WB(DS_, 0xa0a2, (uint8_t)(RB(DS_, 0xa0a2) + 1)); /* 114e:0c2a inc byte ptr [0xa0a2] */
    TR(0x1210e); { uint8_t a_ = RB(DS_, 0xa0a2), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:0c2e cmp byte ptr [0xa0a2], 3 */
    TR(0x12113); if (!ZF) goto L12119; /* 114e:0c33 jne 0x12119 */
    TR(0x12115); { uint8_t a_ = RB(DS_, 0xa0a2), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0xa0a2, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:0c35 dec byte ptr [0xa0a2] */
L12119:
    TR(0x12119); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0c39 ret  */

/* ---- f_114e_0c3a */
L1211a:
    TR(0x1211a); PUSH(SI); /* 114e:0c3a push si */
    TR(0x1211b); SI = 0x38; /* 114e:0c3b mov si, 0x38 */
    TR(0x1211e); AL = RB(DS_, (uint16_t)(SI + 0x9d81)); /* 114e:0c3e mov al, byte ptr [si - 0x627f] */
    TR(0x12122); /* 114e:0c42 cmp al, 1 */
    TR(0x12124); if (AL != 0x1) goto L1213a; /* 114e:0c44 jne 0x1213a */
L12126:
    TR(0x12126); AX = RW(DS_, 0x9fd8); /* 114e:0c46 mov ax, word ptr [0x9fd8] */
    TR(0x12129); { uint16_t a_ = AX, b_ = 0x54; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c49 cmp ax, 0x54 */
    TR(0x1212c); if (!ZF && SF == OF) goto L1214c; /* 114e:0c4c jg 0x1214c */
    TR(0x1212e); { uint16_t a_ = AX, b_ = 0x48; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c4e cmp ax, 0x48 */
    TR(0x12131); if (SF != OF) goto L1214c; /* 114e:0c51 jl 0x1214c */
    TR(0x12133); WB(DS_, 0xa0c5, 0x1); /* 114e:0c53 mov byte ptr [0xa0c5], 1 */
    TR(0x12138); goto L1214c; /* 114e:0c58 jmp 0x1214c */
L1213a:
    TR(0x1213a); AX = RW(DS_, 0x9fd8); /* 114e:0c5a mov ax, word ptr [0x9fd8] */
    TR(0x1213d); { uint16_t a_ = AX, b_ = 0x80; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c5d cmp ax, 0x80 */
    TR(0x12140); if (!ZF && SF == OF) goto L1214c; /* 114e:0c60 jg 0x1214c */
L12142:
    TR(0x12142); { uint16_t a_ = AX, b_ = 0x74; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c62 cmp ax, 0x74 */
    TR(0x12145); if (SF != OF) goto L1214c; /* 114e:0c65 jl 0x1214c */
    TR(0x12147); WB(DS_, 0xa0c5, 0x1); /* 114e:0c67 mov byte ptr [0xa0c5], 1 */
L1214c:
    TR(0x1214c); SI = POP(); /* 114e:0c6c pop si */
    TR(0x1214d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0c6d ret  */

/* ---- f_114e_0c6e */
L1214e:
    TR(0x1214e); WB(DS_, 0xa0c6, 0x1); /* 114e:0c6e mov byte ptr [0xa0c6], 1 */
    TR(0x12153); { uint16_t a_ = RW(DS_, 0x9fd4), b_ = 0x100; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c73 cmp word ptr [0x9fd4], 0x100 */
    TR(0x12159); if (CF || ZF) goto L12168; /* 114e:0c79 jbe 0x12168 */
L1215b:
    TR(0x1215b); { uint16_t a_ = RW(DS_, 0x9fd4), b_ = 0x118; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0c7b cmp word ptr [0x9fd4], 0x118 */
    TR(0x12161); if (!CF) goto L12168; /* 114e:0c81 jae 0x12168 */
L12163:
    TR(0x12163); WB(DS_, 0xa0c6, 0x0); /* 114e:0c83 mov byte ptr [0xa0c6], 0 */
L12168:
    TR(0x12168); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0c88 ret  */

/* ---- f_114e_0c89 */
L12169:
    TR(0x12169); PUSH(AX); /* 114e:0c89 push ax */
    TR(0x1216a); PUSH(BX); /* 114e:0c8a push bx */
    TR(0x1216b); PUSH(DX); /* 114e:0c8b push dx */
    TR(0x1216c); PUSH(SI); /* 114e:0c8c push si */
    TR(0x1216d); DH = 0x17; /* 114e:0c8d mov dh, 0x17 */
    TR(0x1216f); DL = 0x3; /* 114e:0c8f mov dl, 3 */
    TR(0x12171); SI = 0xa0e5; /* 114e:0c91 lea si, [0xa0e5] */
    TR(0x12175); BL = 0x3; /* 114e:0c95 mov bl, 3 */
    TR(0x12177); PUSH(0x0c9a); goto L17ec0; /* 114e:0c97 call 0x17ec0 */
L1217a:
    TR(0x1217a); SI = POP(); /* 114e:0c9a pop si */
    TR(0x1217b); DX = POP(); /* 114e:0c9b pop dx */
    TR(0x1217c); BX = POP(); /* 114e:0c9c pop bx */
    TR(0x1217d); AX = POP(); /* 114e:0c9d pop ax */
    TR(0x1217e); WB(DS_, 0xa0a2, (uint8_t)(RB(DS_, 0xa0a2) + 1)); /* 114e:0c9e inc byte ptr [0xa0a2] */
    TR(0x12182); AL = RB(DS_, 0xa0a2); /* 114e:0ca2 mov al, byte ptr [0xa0a2] */
    TR(0x12185); AL += 0x30; /* 114e:0ca5 add al, 0x30 */
    TR(0x12187); WB(DS_, 0xa9a6, AL); /* 114e:0ca7 mov byte ptr [0xa9a6], al */
    TR(0x1218a); PUSH(AX); /* 114e:0caa push ax */
    TR(0x1218b); PUSH(BX); /* 114e:0cab push bx */
    TR(0x1218c); PUSH(DX); /* 114e:0cac push dx */
    TR(0x1218d); PUSH(SI); /* 114e:0cad push si */
    TR(0x1218e); DH = 0x4; /* 114e:0cae mov dh, 4 */
    TR(0x12190); DL = 0x21; /* 114e:0cb0 mov dl, 0x21 */
    TR(0x12192); SI = 0xa9a6; /* 114e:0cb2 lea si, [0xa9a6] */
    TR(0x12196); BL = 0x3; /* 114e:0cb6 mov bl, 3 */
    TR(0x12198); PUSH(0x0cbb); goto L17ec0; /* 114e:0cb8 call 0x17ec0 */
L1219b:
    TR(0x1219b); SI = POP(); /* 114e:0cbb pop si */
    TR(0x1219c); DX = POP(); /* 114e:0cbc pop dx */
    TR(0x1219d); BX = POP(); /* 114e:0cbd pop bx */
    TR(0x1219e); AX = POP(); /* 114e:0cbe pop ax */
    TR(0x1219f); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0cbf ret  */

/* ---- f_114e_0cc0 */
L121a0:
    TR(0x121a0); PUSH(AX); /* 114e:0cc0 push ax */
    TR(0x121a1); PUSH(BX); /* 114e:0cc1 push bx */
    TR(0x121a2); PUSH(DX); /* 114e:0cc2 push dx */
    TR(0x121a3); PUSH(SI); /* 114e:0cc3 push si */
    TR(0x121a4); DH = 0x17; /* 114e:0cc4 mov dh, 0x17 */
    TR(0x121a6); DL = 0x3; /* 114e:0cc6 mov dl, 3 */
    TR(0x121a8); SI = 0xa0f0; /* 114e:0cc8 lea si, [0xa0f0] */
    TR(0x121ac); BL = 0x3; /* 114e:0ccc mov bl, 3 */
    TR(0x121ae); PUSH(0x0cd1); goto L17ec0; /* 114e:0cce call 0x17ec0 */
L121b1:
    TR(0x121b1); SI = POP(); /* 114e:0cd1 pop si */
    TR(0x121b2); DX = POP(); /* 114e:0cd2 pop dx */
    TR(0x121b3); BX = POP(); /* 114e:0cd3 pop bx */
    TR(0x121b4); AX = POP(); /* 114e:0cd4 pop ax */
    TR(0x121b5); WB(DS_, 0xa0a1, (uint8_t)(RB(DS_, 0xa0a1) + 1)); /* 114e:0cd5 inc byte ptr [0xa0a1] */
    TR(0x121b9); AL = RB(DS_, 0xa0a1); /* 114e:0cd9 mov al, byte ptr [0xa0a1] */
    TR(0x121bc); AL += 0x30; /* 114e:0cdc add al, 0x30 */
    TR(0x121be); WB(DS_, 0xa9a6, AL); /* 114e:0cde mov byte ptr [0xa9a6], al */
    TR(0x121c1); PUSH(AX); /* 114e:0ce1 push ax */
    TR(0x121c2); PUSH(BX); /* 114e:0ce2 push bx */
    TR(0x121c3); PUSH(DX); /* 114e:0ce3 push dx */
    TR(0x121c4); PUSH(SI); /* 114e:0ce4 push si */
    TR(0x121c5); DH = 0x4; /* 114e:0ce5 mov dh, 4 */
    TR(0x121c7); DL = 0x1d; /* 114e:0ce7 mov dl, 0x1d */
    TR(0x121c9); SI = 0xa9a6; /* 114e:0ce9 lea si, [0xa9a6] */
    TR(0x121cd); BL = 0x3; /* 114e:0ced mov bl, 3 */
    TR(0x121cf); PUSH(0x0cf2); goto L17ec0; /* 114e:0cef call 0x17ec0 */
L121d2:
    TR(0x121d2); SI = POP(); /* 114e:0cf2 pop si */
    TR(0x121d3); DX = POP(); /* 114e:0cf3 pop dx */
    TR(0x121d4); BX = POP(); /* 114e:0cf4 pop bx */
    TR(0x121d5); AX = POP(); /* 114e:0cf5 pop ax */
    TR(0x121d6); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0cf6 ret  */

/* ---- f_114e_0cf7 */
L121d7:
    TR(0x121d7); WB(DS_, 0xa0a3, 0x0); /* 114e:0cf7 mov byte ptr [0xa0a3], 0 */
    TR(0x121dc); WB(DS_, 0xa0c3, 0x0); /* 114e:0cfc mov byte ptr [0xa0c3], 0 */
    TR(0x121e1); WW(DS_, 0xa0a4, (uint16_t)(RW(DS_, 0xa0a4) ^ 0x2)); /* 114e:0d01 xor word ptr [0xa0a4], 2 */
    TR(0x121e6); WW(DS_, 0xa0a6, (uint16_t)(RW(DS_, 0xa0a6) ^ 0x2)); /* 114e:0d06 xor word ptr [0xa0a6], 2 */
    TR(0x121eb); WB(DS_, 0xa194, 0x20); /* 114e:0d0b mov byte ptr [0xa194], 0x20 */
    TR(0x121f0); WB(DS_, 0xa189, 0x20); /* 114e:0d10 mov byte ptr [0xa189], 0x20 */
    TR(0x121f5); BX = RW(DS_, 0xa0a4); /* 114e:0d15 mov bx, word ptr [0xa0a4] */
    TR(0x121f9); DI = RW(DS_, (uint16_t)(BX + 0xa19f)); /* 114e:0d19 mov di, word ptr [bx - 0x5e61] */
    TR(0x121fd); WB(DS_, DI, 0x2a); /* 114e:0d1d mov byte ptr [di], 0x2a */
    TR(0x12200); SI = 0x1; /* 114e:0d20 mov si, 1 */
    TR(0x12203); WW(DS_, 0x9bd4, SI); /* 114e:0d23 mov word ptr [0x9bd4], si */
    TR(0x12207); CF = 0; /* 114e:0d27 clc  */
    TR(0x12208); PUSH(0x0d2b); goto L15dd2; /* 114e:0d28 call 0x15dd2 */
L1220b:
    TR(0x1220b); PUSH(0x0d2e); goto L12260; /* 114e:0d2b call 0x12260 */
L1220e:
    TR(0x1220e); PUSH(0x0d31); goto L12291; /* 114e:0d2e call 0x12291 */
L12211:
    TR(0x12211); /* 114e:0d31 cmp word ptr [0xa0a4], 2 */
    TR(0x12216); if (RW(DS_, 0xa0a4) == 0x2) goto L1222b; /* 114e:0d36 je 0x1222b */
L12218:
    TR(0x12218); { uint8_t a_ = RB(DS_, 0xa1a3), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:0d38 cmp byte ptr [0xa1a3], 9 */
    TR(0x1221d); if (!ZF) goto L12245; /* 114e:0d3d jne 0x12245 */
    TR(0x1221f); AX = RW(DS_, 0xa0ae); /* 114e:0d3f mov ax, word ptr [0xa0ae] */
    TR(0x12222); { uint16_t a_ = AX, b_ = RW(DS_, 0xa0ac); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0d42 cmp ax, word ptr [0xa0ac] */
    TR(0x12226); if (!CF) goto L12245; /* 114e:0d46 jae 0x12245 */
    TR(0x12228); goto L1180e; /* 114e:0d48 jmp 0x1180e */
L1222b:
    TR(0x1222b); /* 114e:0d4b cmp byte ptr [0xa1a3], 9 */
    TR(0x12230); if (RB(DS_, 0xa1a3) < 0x9) goto L1223e; /* 114e:0d50 jb 0x1223e */
    TR(0x12232); AX = RW(DS_, 0xa0ae); /* 114e:0d52 mov ax, word ptr [0xa0ae] */
    TR(0x12235); /* 114e:0d55 cmp ax, word ptr [0xa0ac] */
    TR(0x12239); if (AX == RW(DS_, 0xa0ac)) goto L1223e; /* 114e:0d59 je 0x1223e */
    TR(0x1223b); goto L1180e; /* 114e:0d5b jmp 0x1180e */
L1223e:
    TR(0x1223e); WB(DS_, 0xa1a3, (uint8_t)(RB(DS_, 0xa1a3) + 1)); /* 114e:0d5e inc byte ptr [0xa1a3] */
    TR(0x12242); PUSH(0x0d65); goto L1600d; /* 114e:0d62 call 0x1600d */
L12245:
    TR(0x12245); BX = RW(DS_, 0xa0a6); /* 114e:0d65 mov bx, word ptr [0xa0a6] */
    TR(0x12249); DI = RW(DS_, (uint16_t)(BX + 0xac07)); /* 114e:0d69 mov di, word ptr [bx - 0x53f9] */
    TR(0x1224d); AL = RB(DS_, (uint16_t)(DI + 0x5)); /* 114e:0d6d mov al, byte ptr [di + 5] */
    TR(0x12250); WB(DS_, 0x9eae, AL); /* 114e:0d70 mov byte ptr [0x9eae], al */
    TR(0x12253); AL = RB(DS_, (uint16_t)(DI + 0x6)); /* 114e:0d73 mov al, byte ptr [di + 6] */
    TR(0x12256); WB(DS_, 0x9ec2, AL); /* 114e:0d76 mov byte ptr [0x9ec2], al */
    TR(0x12259); AL = RB(DS_, (uint16_t)(DI + 0x7)); /* 114e:0d79 mov al, byte ptr [di + 7] */
    TR(0x1225c); WB(DS_, 0x9ed6, AL); /* 114e:0d7c mov byte ptr [0x9ed6], al */
    TR(0x1225f); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0d7f ret  */

/* ---- f_114e_0d80 */
L12260:
    TR(0x12260); WW(DS_, 0x9e32, 0xffff); /* 114e:0d80 mov word ptr [0x9e32], 0xffff */
    TR(0x12266); WW(DS_, 0x9e46, 0xffff); /* 114e:0d86 mov word ptr [0x9e46], 0xffff */
    TR(0x1226c); WW(DS_, 0x9e5a, 0xffff); /* 114e:0d8c mov word ptr [0x9e5a], 0xffff */
    TR(0x12272); WW(DS_, 0x9e6e, 0xffff); /* 114e:0d92 mov word ptr [0x9e6e], 0xffff */
    TR(0x12278); WW(DS_, 0x9e82, 0x0); /* 114e:0d98 mov word ptr [0x9e82], 0 */
    TR(0x1227e); WW(DS_, 0x9e84, 0xffff); /* 114e:0d9e mov word ptr [0x9e84], 0xffff */
    TR(0x12284); WW(DS_, 0x9e86, 0xffff); /* 114e:0da4 mov word ptr [0x9e86], 0xffff */
    TR(0x1228a); WW(DS_, 0x9e88, 0xffff); /* 114e:0daa mov word ptr [0x9e88], 0xffff */
    TR(0x12290); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0db0 ret  */

/* ---- f_114e_0db1 */
L12291:
    TR(0x12291); SI = 0x0; /* 114e:0db1 mov si, 0 */
    TR(0x12294); CF = 1; /* 114e:0db4 stc  */
    TR(0x12295); PUSH(0x0db8); goto L15dd2; /* 114e:0db5 call 0x15dd2 */
L12298:
    TR(0x12298); WW(DS_, 0x9ea4, 0xe8); /* 114e:0db8 mov word ptr [0x9ea4], 0xe8 */
    TR(0x1229e); WW(DS_, 0x9ea6, 0x64); /* 114e:0dbe mov word ptr [0x9ea6], 0x64 */
    TR(0x122a4); WW(DS_, 0x9ea8, 0xe8); /* 114e:0dc4 mov word ptr [0x9ea8], 0xe8 */
    TR(0x122aa); WW(DS_, 0x9eaa, 0x64); /* 114e:0dca mov word ptr [0x9eaa], 0x64 */
    TR(0x122b0); WW(DS_, 0x9e9e, 0x4); /* 114e:0dd0 mov word ptr [0x9e9e], 4 */
    TR(0x122b6); WW(DS_, 0x9eb8, 0x10a); /* 114e:0dd6 mov word ptr [0x9eb8], 0x10a */
    TR(0x122bc); WW(DS_, 0x9eba, 0x5d); /* 114e:0ddc mov word ptr [0x9eba], 0x5d */
    TR(0x122c2); WW(DS_, 0x9ebc, 0x10a); /* 114e:0de2 mov word ptr [0x9ebc], 0x10a */
    TR(0x122c8); WW(DS_, 0x9ebe, 0x5d); /* 114e:0de8 mov word ptr [0x9ebe], 0x5d */
    TR(0x122ce); WW(DS_, 0x9eb2, 0x4); /* 114e:0dee mov word ptr [0x9eb2], 4 */
    TR(0x122d4); WW(DS_, 0x9ecc, 0x12c); /* 114e:0df4 mov word ptr [0x9ecc], 0x12c */
    TR(0x122da); WW(DS_, 0x9ece, 0x64); /* 114e:0dfa mov word ptr [0x9ece], 0x64 */
    TR(0x122e0); WW(DS_, 0x9ed0, 0x12c); /* 114e:0e00 mov word ptr [0x9ed0], 0x12c */
    TR(0x122e6); WW(DS_, 0x9ed2, 0x64); /* 114e:0e06 mov word ptr [0x9ed2], 0x64 */
    TR(0x122ec); WW(DS_, 0x9ec6, 0x4); /* 114e:0e0c mov word ptr [0x9ec6], 4 */
    TR(0x122f2); AX = RW(DS_, 0x9e90); /* 114e:0e12 mov ax, word ptr [0x9e90] */
    TR(0x122f5); WW(DS_, 0x9fc3, AX); /* 114e:0e15 mov word ptr [0x9fc3], ax */
    TR(0x122f8); AX = RW(DS_, 0x9e92); /* 114e:0e18 mov ax, word ptr [0x9e92] */
    TR(0x122fb); WW(DS_, 0x9fc5, AX); /* 114e:0e1b mov word ptr [0x9fc5], ax */
    TR(0x122fe); BX = RW(DS_, 0x9e8a); /* 114e:0e1e mov bx, word ptr [0x9e8a] */
    TR(0x12302); AL = RB(DS_, 0x9e99); /* 114e:0e22 mov al, byte ptr [0x9e99] */
    TR(0x12305); CF = 1; /* 114e:0e25 stc  */
    TR(0x12306); PUSH(0x0e29); goto L153f0; /* 114e:0e26 call 0x153f0 */
L12309:
    TR(0x12309); SI = RW(DS_, 0x9e82); /* 114e:0e29 mov si, word ptr [0x9e82] */
    TR(0x1230d); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0e2d cmp word ptr [si - 0x61ce], -1 */
    TR(0x12312); if (ZF) goto L1232e; /* 114e:0e32 je 0x1232e */
L12314:
    TR(0x12314); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:0e34 mov ax, word ptr [si - 0x61c4] */
    TR(0x12318); WW(DS_, 0x9fc3, AX); /* 114e:0e38 mov word ptr [0x9fc3], ax */
    TR(0x1231b); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:0e3b mov ax, word ptr [si - 0x61c2] */
    TR(0x1231f); WW(DS_, 0x9fc5, AX); /* 114e:0e3f mov word ptr [0x9fc5], ax */
    TR(0x12322); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:0e42 mov bx, word ptr [si - 0x61ce] */
    TR(0x12326); CF = 1; /* 114e:0e46 stc  */
    TR(0x12327); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:0e47 mov al, byte ptr [si - 0x61bf] */
    TR(0x1232b); PUSH(0x0e4e); goto L153f0; /* 114e:0e4b call 0x153f0 */
L1232e:
    TR(0x1232e); AX = RW(DS_, 0x9ea8); /* 114e:0e4e mov ax, word ptr [0x9ea8] */
    TR(0x12331); WW(DS_, 0x9fc3, AX); /* 114e:0e51 mov word ptr [0x9fc3], ax */
    TR(0x12334); AX = RW(DS_, 0x9eaa); /* 114e:0e54 mov ax, word ptr [0x9eaa] */
    TR(0x12337); WW(DS_, 0x9fc5, AX); /* 114e:0e57 mov word ptr [0x9fc5], ax */
    TR(0x1233a); BX = RW(DS_, 0x9e9e); /* 114e:0e5a mov bx, word ptr [0x9e9e] */
    TR(0x1233e); CF = 1; /* 114e:0e5e stc  */
    TR(0x1233f); AL = RB(DS_, 0x9ead); /* 114e:0e5f mov al, byte ptr [0x9ead] */
    TR(0x12342); PUSH(0x0e65); goto L153f0; /* 114e:0e62 call 0x153f0 */
L12345:
    TR(0x12345); AX = RW(DS_, 0x9ebc); /* 114e:0e65 mov ax, word ptr [0x9ebc] */
    TR(0x12348); WW(DS_, 0x9fc3, AX); /* 114e:0e68 mov word ptr [0x9fc3], ax */
    TR(0x1234b); AX = RW(DS_, 0x9ebe); /* 114e:0e6b mov ax, word ptr [0x9ebe] */
    TR(0x1234e); WW(DS_, 0x9fc5, AX); /* 114e:0e6e mov word ptr [0x9fc5], ax */
    TR(0x12351); BX = RW(DS_, 0x9eb2); /* 114e:0e71 mov bx, word ptr [0x9eb2] */
    TR(0x12355); CF = 1; /* 114e:0e75 stc  */
    TR(0x12356); AL = RB(DS_, 0x9ec1); /* 114e:0e76 mov al, byte ptr [0x9ec1] */
    TR(0x12359); PUSH(0x0e7c); goto L153f0; /* 114e:0e79 call 0x153f0 */
L1235c:
    TR(0x1235c); AX = RW(DS_, 0x9ed0); /* 114e:0e7c mov ax, word ptr [0x9ed0] */
    TR(0x1235f); WW(DS_, 0x9fc3, AX); /* 114e:0e7f mov word ptr [0x9fc3], ax */
    TR(0x12362); AX = RW(DS_, 0x9ed2); /* 114e:0e82 mov ax, word ptr [0x9ed2] */
    TR(0x12365); WW(DS_, 0x9fc5, AX); /* 114e:0e85 mov word ptr [0x9fc5], ax */
    TR(0x12368); BX = RW(DS_, 0x9ec6); /* 114e:0e88 mov bx, word ptr [0x9ec6] */
    TR(0x1236c); CF = 1; /* 114e:0e8c stc  */
    TR(0x1236d); AL = RB(DS_, 0x9ed5); /* 114e:0e8d mov al, byte ptr [0x9ed5] */
    TR(0x12370); PUSH(0x0e93); goto L153f0; /* 114e:0e90 call 0x153f0 */
L12373:
    TR(0x12373); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:0e93 ret  */

/* ---- f_114e_0e94 */
L12374:
    TR(0x12374); SI = RW(DS_, 0x9e82); /* 114e:0e94 mov si, word ptr [0x9e82] */
    TR(0x12378); /* 114e:0e98 cmp si, -1 */
    TR(0x1237b); if (SI == 0xffff) goto L12389; /* 114e:0e9b je 0x12389 */
L1237d:
    TR(0x1237d); /* 114e:0e9d cmp word ptr [si - 0x61ce], -1 */
    TR(0x12382); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12389; /* 114e:0ea2 je 0x12389 */
L12384:
    TR(0x12384); WW(DS_, (uint16_t)(SI + 0x9e32), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9e32)) ^ 0x6)); /* 114e:0ea4 xor word ptr [si - 0x61ce], 6 */
L12389:
    TR(0x12389); SI = RW(DS_, 0x9e84); /* 114e:0ea9 mov si, word ptr [0x9e84] */
    TR(0x1238d); /* 114e:0ead cmp si, -1 */
    TR(0x12390); if (SI == 0xffff) goto L1239e; /* 114e:0eb0 je 0x1239e */
L12392:
    TR(0x12392); /* 114e:0eb2 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12397); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L1239e; /* 114e:0eb7 je 0x1239e */
L12399:
    TR(0x12399); WW(DS_, (uint16_t)(SI + 0x9e32), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9e32)) ^ 0x6)); /* 114e:0eb9 xor word ptr [si - 0x61ce], 6 */
L1239e:
    TR(0x1239e); SI = RW(DS_, 0x9e86); /* 114e:0ebe mov si, word ptr [0x9e86] */
    TR(0x123a2); /* 114e:0ec2 cmp si, -1 */
    TR(0x123a5); if (SI == 0xffff) goto L123b3; /* 114e:0ec5 je 0x123b3 */
L123a7:
    TR(0x123a7); /* 114e:0ec7 cmp word ptr [si - 0x61ce], -1 */
    TR(0x123ac); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L123b3; /* 114e:0ecc je 0x123b3 */
L123ae:
    TR(0x123ae); WW(DS_, (uint16_t)(SI + 0x9e32), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9e32)) ^ 0x6)); /* 114e:0ece xor word ptr [si - 0x61ce], 6 */
L123b3:
    TR(0x123b3); SI = RW(DS_, 0x9e88); /* 114e:0ed3 mov si, word ptr [0x9e88] */
    TR(0x123b7); /* 114e:0ed7 cmp si, -1 */
    TR(0x123ba); if (SI == 0xffff) goto L123c8; /* 114e:0eda je 0x123c8 */
L123bc:
    TR(0x123bc); /* 114e:0edc cmp word ptr [si - 0x61ce], -1 */
    TR(0x123c1); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L123c8; /* 114e:0ee1 je 0x123c8 */
L123c3:
    TR(0x123c3); WW(DS_, (uint16_t)(SI + 0x9e32), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9e32)) ^ 0x6)); /* 114e:0ee3 xor word ptr [si - 0x61ce], 6 */
L123c8:
    TR(0x123c8); SI = RW(DS_, 0x9e88); /* 114e:0ee8 mov si, word ptr [0x9e88] */
    TR(0x123cc); /* 114e:0eec cmp si, -1 */
    TR(0x123cf); if (SI == 0xffff) goto L123ee; /* 114e:0eef je 0x123ee */
L123d1:
    TR(0x123d1); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0ef1 cmp word ptr [si - 0x61ce], -1 */
    TR(0x123d6); if (ZF) goto L123ee; /* 114e:0ef6 je 0x123ee */
L123d8:
    TR(0x123d8); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:0ef8 mov ax, word ptr [si - 0x61c4] */
    TR(0x123dc); WW(DS_, 0x9fc3, AX); /* 114e:0efc mov word ptr [0x9fc3], ax */
    TR(0x123df); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:0eff mov ax, word ptr [si - 0x61c2] */
    TR(0x123e3); WW(DS_, 0x9fc5, AX); /* 114e:0f03 mov word ptr [0x9fc5], ax */
    TR(0x123e6); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:0f06 mov al, byte ptr [si - 0x61bf] */
    TR(0x123ea); CF = 0; /* 114e:0f0a clc  */
    TR(0x123eb); PUSH(0x0f0e); goto L153f0; /* 114e:0f0b call 0x153f0 */
L123ee:
    TR(0x123ee); SI = RW(DS_, 0x9e86); /* 114e:0f0e mov si, word ptr [0x9e86] */
    TR(0x123f2); /* 114e:0f12 cmp si, -1 */
    TR(0x123f5); if (SI == 0xffff) goto L12414; /* 114e:0f15 je 0x12414 */
L123f7:
    TR(0x123f7); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0f17 cmp word ptr [si - 0x61ce], -1 */
    TR(0x123fc); if (ZF) goto L12414; /* 114e:0f1c je 0x12414 */
L123fe:
    TR(0x123fe); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:0f1e mov ax, word ptr [si - 0x61c4] */
    TR(0x12402); WW(DS_, 0x9fc3, AX); /* 114e:0f22 mov word ptr [0x9fc3], ax */
    TR(0x12405); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:0f25 mov ax, word ptr [si - 0x61c2] */
    TR(0x12409); WW(DS_, 0x9fc5, AX); /* 114e:0f29 mov word ptr [0x9fc5], ax */
    TR(0x1240c); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:0f2c mov al, byte ptr [si - 0x61bf] */
    TR(0x12410); CF = 0; /* 114e:0f30 clc  */
    TR(0x12411); PUSH(0x0f34); goto L153f0; /* 114e:0f31 call 0x153f0 */
L12414:
    TR(0x12414); SI = RW(DS_, 0x9e84); /* 114e:0f34 mov si, word ptr [0x9e84] */
    TR(0x12418); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0f38 cmp si, -1 */
    TR(0x1241b); if (ZF) goto L1243a; /* 114e:0f3b je 0x1243a */
L1241d:
    TR(0x1241d); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0f3d cmp word ptr [si - 0x61ce], -1 */
    TR(0x12422); if (ZF) goto L1243a; /* 114e:0f42 je 0x1243a */
L12424:
    TR(0x12424); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:0f44 mov ax, word ptr [si - 0x61c4] */
    TR(0x12428); WW(DS_, 0x9fc3, AX); /* 114e:0f48 mov word ptr [0x9fc3], ax */
    TR(0x1242b); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:0f4b mov ax, word ptr [si - 0x61c2] */
    TR(0x1242f); WW(DS_, 0x9fc5, AX); /* 114e:0f4f mov word ptr [0x9fc5], ax */
    TR(0x12432); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:0f52 mov al, byte ptr [si - 0x61bf] */
    TR(0x12436); CF = 0; /* 114e:0f56 clc  */
    TR(0x12437); PUSH(0x0f5a); goto L153f0; /* 114e:0f57 call 0x153f0 */
L1243a:
    TR(0x1243a); AX = RW(DS_, 0x9ed0); /* 114e:0f5a mov ax, word ptr [0x9ed0] */
    TR(0x1243d); WW(DS_, 0x9fc3, AX); /* 114e:0f5d mov word ptr [0x9fc3], ax */
    TR(0x12440); AX = RW(DS_, 0x9ed2); /* 114e:0f60 mov ax, word ptr [0x9ed2] */
    TR(0x12443); WW(DS_, 0x9fc5, AX); /* 114e:0f63 mov word ptr [0x9fc5], ax */
    TR(0x12446); AL = RB(DS_, 0x9ed5); /* 114e:0f66 mov al, byte ptr [0x9ed5] */
    TR(0x12449); CF = 0; /* 114e:0f69 clc  */
    TR(0x1244a); PUSH(0x0f6d); goto L153f0; /* 114e:0f6a call 0x153f0 */
L1244d:
    TR(0x1244d); AX = RW(DS_, 0x9ebc); /* 114e:0f6d mov ax, word ptr [0x9ebc] */
    TR(0x12450); WW(DS_, 0x9fc3, AX); /* 114e:0f70 mov word ptr [0x9fc3], ax */
    TR(0x12453); AX = RW(DS_, 0x9ebe); /* 114e:0f73 mov ax, word ptr [0x9ebe] */
    TR(0x12456); WW(DS_, 0x9fc5, AX); /* 114e:0f76 mov word ptr [0x9fc5], ax */
    TR(0x12459); AL = RB(DS_, 0x9ec1); /* 114e:0f79 mov al, byte ptr [0x9ec1] */
    TR(0x1245c); CF = 0; /* 114e:0f7c clc  */
    TR(0x1245d); PUSH(0x0f80); goto L153f0; /* 114e:0f7d call 0x153f0 */
L12460:
    TR(0x12460); AX = RW(DS_, 0x9ea8); /* 114e:0f80 mov ax, word ptr [0x9ea8] */
    TR(0x12463); WW(DS_, 0x9fc3, AX); /* 114e:0f83 mov word ptr [0x9fc3], ax */
    TR(0x12466); AX = RW(DS_, 0x9eaa); /* 114e:0f86 mov ax, word ptr [0x9eaa] */
    TR(0x12469); WW(DS_, 0x9fc5, AX); /* 114e:0f89 mov word ptr [0x9fc5], ax */
    TR(0x1246c); AL = RB(DS_, 0x9ead); /* 114e:0f8c mov al, byte ptr [0x9ead] */
    TR(0x1246f); CF = 0; /* 114e:0f8f clc  */
    TR(0x12470); PUSH(0x0f93); goto L153f0; /* 114e:0f90 call 0x153f0 */
L12473:
    TR(0x12473); SI = RW(DS_, 0x9e82); /* 114e:0f93 mov si, word ptr [0x9e82] */
    TR(0x12477); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0f97 cmp si, -1 */
    TR(0x1247a); if (ZF) goto L12499; /* 114e:0f9a je 0x12499 */
L1247c:
    TR(0x1247c); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0f9c cmp word ptr [si - 0x61ce], -1 */
    TR(0x12481); if (ZF) goto L12499; /* 114e:0fa1 je 0x12499 */
L12483:
    TR(0x12483); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:0fa3 mov ax, word ptr [si - 0x61c4] */
    TR(0x12487); WW(DS_, 0x9fc3, AX); /* 114e:0fa7 mov word ptr [0x9fc3], ax */
    TR(0x1248a); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:0faa mov ax, word ptr [si - 0x61c2] */
    TR(0x1248e); WW(DS_, 0x9fc5, AX); /* 114e:0fae mov word ptr [0x9fc5], ax */
    TR(0x12491); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:0fb1 mov al, byte ptr [si - 0x61bf] */
    TR(0x12495); CF = 0; /* 114e:0fb5 clc  */
    TR(0x12496); PUSH(0x0fb9); goto L153f0; /* 114e:0fb6 call 0x153f0 */
L12499:
    TR(0x12499); AX = RW(DS_, 0x9e94); /* 114e:0fb9 mov ax, word ptr [0x9e94] */
    TR(0x1249c); WW(DS_, 0x9fc3, AX); /* 114e:0fbc mov word ptr [0x9fc3], ax */
    TR(0x1249f); AX = RW(DS_, 0x9e96); /* 114e:0fbf mov ax, word ptr [0x9e96] */
    TR(0x124a2); WW(DS_, 0x9fc5, AX); /* 114e:0fc2 mov word ptr [0x9fc5], ax */
    TR(0x124a5); AL = RB(DS_, 0x9e99); /* 114e:0fc5 mov al, byte ptr [0x9e99] */
    TR(0x124a8); CF = 0; /* 114e:0fc8 clc  */
    TR(0x124a9); PUSH(0x0fcc); goto L153f0; /* 114e:0fc9 call 0x153f0 */
L124ac:
    TR(0x124ac); { uint16_t a_ = RW(DS_, 0x9e8a), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0fcc cmp word ptr [0x9e8a], -1 */
    TR(0x124b1); if (ZF) goto L124d6; /* 114e:0fd1 je 0x124d6 */
L124b3:
    TR(0x124b3); AX = RW(DS_, 0x9e90); /* 114e:0fd3 mov ax, word ptr [0x9e90] */
    TR(0x124b6); WW(DS_, 0x9fc3, AX); /* 114e:0fd6 mov word ptr [0x9fc3], ax */
    TR(0x124b9); AX = RW(DS_, 0x9e92); /* 114e:0fd9 mov ax, word ptr [0x9e92] */
    TR(0x124bc); WW(DS_, 0x9fc5, AX); /* 114e:0fdc mov word ptr [0x9fc5], ax */
    TR(0x124bf); BX = RW(DS_, 0x9e8a); /* 114e:0fdf mov bx, word ptr [0x9e8a] */
    TR(0x124c3); AL = RB(DS_, 0x9e99); /* 114e:0fe3 mov al, byte ptr [0x9e99] */
    TR(0x124c6); CF = 1; /* 114e:0fe6 stc  */
    TR(0x124c7); PUSH(0x0fea); goto L153f0; /* 114e:0fe7 call 0x153f0 */
L124ca:
    TR(0x124ca); AX = RW(DS_, 0x9e90); /* 114e:0fea mov ax, word ptr [0x9e90] */
    TR(0x124cd); WW(DS_, 0x9e94, AX); /* 114e:0fed mov word ptr [0x9e94], ax */
    TR(0x124d0); AX = RW(DS_, 0x9e92); /* 114e:0ff0 mov ax, word ptr [0x9e92] */
    TR(0x124d3); WW(DS_, 0x9e96, AX); /* 114e:0ff3 mov word ptr [0x9e96], ax */
L124d6:
    TR(0x124d6); SI = RW(DS_, 0x9e82); /* 114e:0ff6 mov si, word ptr [0x9e82] */
    TR(0x124da); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0ffa cmp si, -1 */
    TR(0x124dd); if (ZF) goto L12510; /* 114e:0ffd je 0x12510 */
L124df:
    TR(0x124df); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:0fff cmp word ptr [si - 0x61ce], -1 */
    TR(0x124e4); if (ZF) goto L12510; /* 114e:1004 je 0x12510 */
L124e6:
    TR(0x124e6); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:1006 mov ax, word ptr [si - 0x61c8] */
    TR(0x124ea); WW(DS_, 0x9fc3, AX); /* 114e:100a mov word ptr [0x9fc3], ax */
    TR(0x124ed); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:100d mov ax, word ptr [si - 0x61c6] */
    TR(0x124f1); WW(DS_, 0x9fc5, AX); /* 114e:1011 mov word ptr [0x9fc5], ax */
    TR(0x124f4); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:1014 mov bx, word ptr [si - 0x61ce] */
    TR(0x124f8); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:1018 mov al, byte ptr [si - 0x61bf] */
    TR(0x124fc); CF = 1; /* 114e:101c stc  */
    TR(0x124fd); PUSH(0x1020); goto L153f0; /* 114e:101d call 0x153f0 */
L12500:
    TR(0x12500); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:1020 mov ax, word ptr [si - 0x61c8] */
    TR(0x12504); WW(DS_, (uint16_t)(SI + 0x9e3c), AX); /* 114e:1024 mov word ptr [si - 0x61c4], ax */
    TR(0x12508); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:1028 mov ax, word ptr [si - 0x61c6] */
    TR(0x1250c); WW(DS_, (uint16_t)(SI + 0x9e3e), AX); /* 114e:102c mov word ptr [si - 0x61c2], ax */
L12510:
    TR(0x12510); AX = RW(DS_, 0x9ea4); /* 114e:1030 mov ax, word ptr [0x9ea4] */
    TR(0x12513); WW(DS_, 0x9fc3, AX); /* 114e:1033 mov word ptr [0x9fc3], ax */
    TR(0x12516); AX = RW(DS_, 0x9ea6); /* 114e:1036 mov ax, word ptr [0x9ea6] */
    TR(0x12519); WW(DS_, 0x9fc5, AX); /* 114e:1039 mov word ptr [0x9fc5], ax */
    TR(0x1251c); BX = RW(DS_, 0x9e9e); /* 114e:103c mov bx, word ptr [0x9e9e] */
    TR(0x12520); AL = RB(DS_, 0x9ead); /* 114e:1040 mov al, byte ptr [0x9ead] */
    TR(0x12523); CF = 1; /* 114e:1043 stc  */
    TR(0x12524); PUSH(0x1047); goto L153f0; /* 114e:1044 call 0x153f0 */
L12527:
    TR(0x12527); AX = RW(DS_, 0x9ea4); /* 114e:1047 mov ax, word ptr [0x9ea4] */
    TR(0x1252a); WW(DS_, 0x9ea8, AX); /* 114e:104a mov word ptr [0x9ea8], ax */
    TR(0x1252d); AX = RW(DS_, 0x9ea6); /* 114e:104d mov ax, word ptr [0x9ea6] */
    TR(0x12530); WW(DS_, 0x9eaa, AX); /* 114e:1050 mov word ptr [0x9eaa], ax */
    TR(0x12533); AX = RW(DS_, 0x9eb8); /* 114e:1053 mov ax, word ptr [0x9eb8] */
    TR(0x12536); WW(DS_, 0x9fc3, AX); /* 114e:1056 mov word ptr [0x9fc3], ax */
    TR(0x12539); AX = RW(DS_, 0x9eba); /* 114e:1059 mov ax, word ptr [0x9eba] */
    TR(0x1253c); WW(DS_, 0x9fc5, AX); /* 114e:105c mov word ptr [0x9fc5], ax */
    TR(0x1253f); BX = RW(DS_, 0x9eb2); /* 114e:105f mov bx, word ptr [0x9eb2] */
    TR(0x12543); AL = RB(DS_, 0x9ec1); /* 114e:1063 mov al, byte ptr [0x9ec1] */
    TR(0x12546); CF = 1; /* 114e:1066 stc  */
    TR(0x12547); PUSH(0x106a); goto L153f0; /* 114e:1067 call 0x153f0 */
L1254a:
    TR(0x1254a); AX = RW(DS_, 0x9eb8); /* 114e:106a mov ax, word ptr [0x9eb8] */
    TR(0x1254d); WW(DS_, 0x9ebc, AX); /* 114e:106d mov word ptr [0x9ebc], ax */
    TR(0x12550); AX = RW(DS_, 0x9eba); /* 114e:1070 mov ax, word ptr [0x9eba] */
    TR(0x12553); WW(DS_, 0x9ebe, AX); /* 114e:1073 mov word ptr [0x9ebe], ax */
    TR(0x12556); AX = RW(DS_, 0x9ecc); /* 114e:1076 mov ax, word ptr [0x9ecc] */
    TR(0x12559); WW(DS_, 0x9fc3, AX); /* 114e:1079 mov word ptr [0x9fc3], ax */
    TR(0x1255c); AX = RW(DS_, 0x9ece); /* 114e:107c mov ax, word ptr [0x9ece] */
    TR(0x1255f); WW(DS_, 0x9fc5, AX); /* 114e:107f mov word ptr [0x9fc5], ax */
    TR(0x12562); BX = RW(DS_, 0x9ec6); /* 114e:1082 mov bx, word ptr [0x9ec6] */
    TR(0x12566); AL = RB(DS_, 0x9ed5); /* 114e:1086 mov al, byte ptr [0x9ed5] */
    TR(0x12569); CF = 1; /* 114e:1089 stc  */
    TR(0x1256a); PUSH(0x108d); goto L153f0; /* 114e:108a call 0x153f0 */
L1256d:
    TR(0x1256d); AX = RW(DS_, 0x9ecc); /* 114e:108d mov ax, word ptr [0x9ecc] */
    TR(0x12570); WW(DS_, 0x9ed0, AX); /* 114e:1090 mov word ptr [0x9ed0], ax */
    TR(0x12573); AX = RW(DS_, 0x9ece); /* 114e:1093 mov ax, word ptr [0x9ece] */
    TR(0x12576); WW(DS_, 0x9ed2, AX); /* 114e:1096 mov word ptr [0x9ed2], ax */
    TR(0x12579); SI = RW(DS_, 0x9e84); /* 114e:1099 mov si, word ptr [0x9e84] */
    TR(0x1257d); /* 114e:109d cmp si, -1 */
    TR(0x12580); if (SI == 0xffff) goto L125b3; /* 114e:10a0 je 0x125b3 */
L12582:
    TR(0x12582); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:10a2 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12587); if (ZF) goto L125b3; /* 114e:10a7 je 0x125b3 */
L12589:
    TR(0x12589); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:10a9 mov ax, word ptr [si - 0x61c8] */
    TR(0x1258d); WW(DS_, 0x9fc3, AX); /* 114e:10ad mov word ptr [0x9fc3], ax */
    TR(0x12590); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:10b0 mov ax, word ptr [si - 0x61c6] */
    TR(0x12594); WW(DS_, 0x9fc5, AX); /* 114e:10b4 mov word ptr [0x9fc5], ax */
    TR(0x12597); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:10b7 mov bx, word ptr [si - 0x61ce] */
    TR(0x1259b); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:10bb mov al, byte ptr [si - 0x61bf] */
    TR(0x1259f); CF = 1; /* 114e:10bf stc  */
    TR(0x125a0); PUSH(0x10c3); goto L153f0; /* 114e:10c0 call 0x153f0 */
L125a3:
    TR(0x125a3); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:10c3 mov ax, word ptr [si - 0x61c8] */
    TR(0x125a7); WW(DS_, (uint16_t)(SI + 0x9e3c), AX); /* 114e:10c7 mov word ptr [si - 0x61c4], ax */
    TR(0x125ab); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:10cb mov ax, word ptr [si - 0x61c6] */
    TR(0x125af); WW(DS_, (uint16_t)(SI + 0x9e3e), AX); /* 114e:10cf mov word ptr [si - 0x61c2], ax */
L125b3:
    TR(0x125b3); SI = RW(DS_, 0x9e86); /* 114e:10d3 mov si, word ptr [0x9e86] */
    TR(0x125b7); /* 114e:10d7 cmp si, -1 */
    TR(0x125ba); if (SI == 0xffff) goto L125ed; /* 114e:10da je 0x125ed */
L125bc:
    TR(0x125bc); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:10dc cmp word ptr [si - 0x61ce], -1 */
    TR(0x125c1); if (ZF) goto L125ed; /* 114e:10e1 je 0x125ed */
L125c3:
    TR(0x125c3); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:10e3 mov ax, word ptr [si - 0x61c8] */
    TR(0x125c7); WW(DS_, 0x9fc3, AX); /* 114e:10e7 mov word ptr [0x9fc3], ax */
    TR(0x125ca); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:10ea mov ax, word ptr [si - 0x61c6] */
    TR(0x125ce); WW(DS_, 0x9fc5, AX); /* 114e:10ee mov word ptr [0x9fc5], ax */
    TR(0x125d1); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:10f1 mov bx, word ptr [si - 0x61ce] */
    TR(0x125d5); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:10f5 mov al, byte ptr [si - 0x61bf] */
    TR(0x125d9); CF = 1; /* 114e:10f9 stc  */
    TR(0x125da); PUSH(0x10fd); goto L153f0; /* 114e:10fa call 0x153f0 */
L125dd:
    TR(0x125dd); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:10fd mov ax, word ptr [si - 0x61c8] */
    TR(0x125e1); WW(DS_, (uint16_t)(SI + 0x9e3c), AX); /* 114e:1101 mov word ptr [si - 0x61c4], ax */
    TR(0x125e5); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:1105 mov ax, word ptr [si - 0x61c6] */
    TR(0x125e9); WW(DS_, (uint16_t)(SI + 0x9e3e), AX); /* 114e:1109 mov word ptr [si - 0x61c2], ax */
L125ed:
    TR(0x125ed); SI = RW(DS_, 0x9e88); /* 114e:110d mov si, word ptr [0x9e88] */
    TR(0x125f1); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1111 cmp si, -1 */
    TR(0x125f4); if (ZF) goto L12627; /* 114e:1114 je 0x12627 */
L125f6:
    TR(0x125f6); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1116 cmp word ptr [si - 0x61ce], -1 */
    TR(0x125fb); if (ZF) goto L12627; /* 114e:111b je 0x12627 */
L125fd:
    TR(0x125fd); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:111d mov ax, word ptr [si - 0x61c8] */
    TR(0x12601); WW(DS_, 0x9fc3, AX); /* 114e:1121 mov word ptr [0x9fc3], ax */
    TR(0x12604); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:1124 mov ax, word ptr [si - 0x61c6] */
    TR(0x12608); WW(DS_, 0x9fc5, AX); /* 114e:1128 mov word ptr [0x9fc5], ax */
    TR(0x1260b); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:112b mov bx, word ptr [si - 0x61ce] */
    TR(0x1260f); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:112f mov al, byte ptr [si - 0x61bf] */
    TR(0x12613); CF = 1; /* 114e:1133 stc  */
    TR(0x12614); PUSH(0x1137); goto L153f0; /* 114e:1134 call 0x153f0 */
L12617:
    TR(0x12617); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:1137 mov ax, word ptr [si - 0x61c8] */
    TR(0x1261b); WW(DS_, (uint16_t)(SI + 0x9e3c), AX); /* 114e:113b mov word ptr [si - 0x61c4], ax */
    TR(0x1261f); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:113f mov ax, word ptr [si - 0x61c6] */
    TR(0x12623); WW(DS_, (uint16_t)(SI + 0x9e3e), AX); /* 114e:1143 mov word ptr [si - 0x61c2], ax */
L12627:
    TR(0x12627); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:1147 ret  */

/* ---- f_114e_1148 */
L12628:
    TR(0x12628); WW(DS_, 0xa97a, 0x0); /* 114e:1148 mov word ptr [0xa97a], 0 */
    TR(0x1262e); WB(DS_, 0xa99c, 0x0); /* 114e:114e mov byte ptr [0xa99c], 0 */
    TR(0x12633); WW(DS_, 0xa964, 0x1); /* 114e:1153 mov word ptr [0xa964], 1 */
    TR(0x12639); AX = RW(DS_, 0xa970); /* 114e:1159 mov ax, word ptr [0xa970] */
    TR(0x1263c); { uint16_t a_ = AX, b_ = RW(DS_, 0xa96c); unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:115c sub ax, word ptr [0xa96c] */
    TR(0x12640); WW(DS_, 0xa95a, AX); /* 114e:1160 mov word ptr [0xa95a], ax */
    TR(0x12643); if (SF == OF) goto L12650; /* 114e:1163 jge 0x12650 */
L12645:
    TR(0x12645); WW(DS_, 0xa964, (uint16_t)(0u - RW(DS_, 0xa964))); /* 114e:1165 neg word ptr [0xa964] */
    TR(0x12649); WW(DS_, 0xa95a, (uint16_t)(0u - RW(DS_, 0xa95a))); /* 114e:1169 neg word ptr [0xa95a] */
    TR(0x1264d); AX = RW(DS_, 0xa95a); /* 114e:116d mov ax, word ptr [0xa95a] */
L12650:
    TR(0x12650); WW(DS_, 0xa962, 0x1); /* 114e:1170 mov word ptr [0xa962], 1 */
    TR(0x12656); BX = RW(DS_, 0xa96e); /* 114e:1176 mov bx, word ptr [0xa96e] */
    TR(0x1265a); { uint16_t a_ = BX, b_ = RW(DS_, 0xa96a); unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:117a sub bx, word ptr [0xa96a] */
    TR(0x1265e); WW(DS_, 0xa95c, BX); /* 114e:117e mov word ptr [0xa95c], bx */
    TR(0x12662); if (SF == OF) goto L12670; /* 114e:1182 jge 0x12670 */
L12664:
    TR(0x12664); WW(DS_, 0xa962, (uint16_t)(0u - RW(DS_, 0xa962))); /* 114e:1184 neg word ptr [0xa962] */
    TR(0x12668); WW(DS_, 0xa95c, (uint16_t)(0u - RW(DS_, 0xa95c))); /* 114e:1188 neg word ptr [0xa95c] */
    TR(0x1266c); BX = RW(DS_, 0xa95c); /* 114e:118c mov bx, word ptr [0xa95c] */
L12670:
    TR(0x12670); BX |= BX; /* 114e:1190 or bx, bx */
    TR(0x12672); if ((uint16_t)BX == 0) goto L12678; /* 114e:1192 je 0x12678 */
L12674:
    TR(0x12674); AX |= AX; /* 114e:1194 or ax, ax */
    TR(0x12676); if ((uint16_t)AX != 0) goto L1267b; /* 114e:1196 jne 0x1267b */
L12678:
    TR(0x12678); goto L127f7; /* 114e:1198 jmp 0x127f7 */
L1267b:
    TR(0x1267b); { uint16_t a_ = AX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 114e:119b cmp ax, bx */
    TR(0x1267d); if (!ZF) goto L12682; /* 114e:119d jne 0x12682 */
    TR(0x1267f); goto L12829; /* 114e:119f jmp 0x12829 */
L12682:
    TR(0x12682); if (!CF && !ZF) goto L12687; /* 114e:11a2 ja 0x12687 */
L12684:
    TR(0x12684); goto L127e8; /* 114e:11a4 jmp 0x127e8 */
L12687:
    TR(0x12687); { uint8_t d_ = BL; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x12687, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 114e:11a7 div bl */
    TR(0x12689); CL = AL; /* 114e:11a9 mov cl, al */
    TR(0x1268b); AH |= AH; /* 114e:11ab or ah, ah */
    TR(0x1268d); if ((uint8_t)AH == 0) goto L126db; /* 114e:11ad je 0x126db */
L1268f:
    TR(0x1268f); /* 114e:11af cmp al, 0x10 */
    TR(0x12691); if (AL >= 0x10) goto L126a9; /* 114e:11b1 jae 0x126a9 */
L12693:
    TR(0x12693); /* 114e:11b3 cmp al, 4 */
    TR(0x12695); if (AL < 0x4) goto L126a1; /* 114e:11b5 jb 0x126a1 */
    TR(0x12697); /* 114e:11b7 cmp al, 8 */
    TR(0x12699); if (AL < 0x8) goto L1269e; /* 114e:11b9 jb 0x1269e */
    TR(0x1269b); goto L12752; /* 114e:11bb jmp 0x12752 */
L1269e:
    TR(0x1269e); goto L12728; /* 114e:11be jmp 0x12728 */
L126a1:
    TR(0x126a1); /* 114e:11c1 cmp al, 1 */
    TR(0x126a3); if (AL == 0x1) goto L126a7; /* 114e:11c3 je 0x126a7 */
L126a5:
    TR(0x126a5); goto L12702; /* 114e:11c5 jmp 0x12702 */
L126a7:
    TR(0x126a7); goto L126e4; /* 114e:11c7 jmp 0x126e4 */
L126a9:
    TR(0x126a9); /* 114e:11c9 cmp al, 0x40 */
    TR(0x126ab); if (AL >= 0x40) goto L126b7; /* 114e:11cb jae 0x126b7 */
    TR(0x126ad); /* 114e:11cd cmp al, 0x20 */
    TR(0x126af); if (AL < 0x20) goto L126b4; /* 114e:11cf jb 0x126b4 */
    TR(0x126b1); goto L127a8; /* 114e:11d1 jmp 0x127a8 */
L126b4:
    TR(0x126b4); goto L1277f; /* 114e:11d4 jmp 0x1277f */
L126b7:
    TR(0x126b7); /* 114e:11d7 cmp al, 0x80 */
    TR(0x126b9); if (AL >= 0x80) goto L126be; /* 114e:11d9 jae 0x126be */
    TR(0x126bb); goto L127cb; /* 114e:11db jmp 0x127cb */
L126be:
    TR(0x126be); AL = 0; /* 114e:11de xor al, al */
    TR(0x126c0); DX = 0; /* 114e:11e0 xor dx, dx */
    TR(0x126c2); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x126c2, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:11e2 div bx */
L126c4:
    TR(0x126c4); BL = AL; /* 114e:11e4 mov bl, al */
    TR(0x126c6); BH = CL; /* 114e:11e6 mov bh, cl */
    TR(0x126c8); /* 114e:11e8 cmp bx, 0x100 */
    TR(0x126cc); if (BX == 0x100) goto L126df; /* 114e:11ec je 0x126df */
L126ce:
    TR(0x126ce); AX = 0; /* 114e:11ee xor ax, ax */
    TR(0x126d0); DX = 0x100; /* 114e:11f0 mov dx, 0x100 */
    TR(0x126d3); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x126d3, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:11f3 div bx */
L126d5:
    TR(0x126d5); WW(DS_, 0xa97a, AX); /* 114e:11f5 mov word ptr [0xa97a], ax */
L126d8:
    TR(0x126d8); goto L12842; /* 114e:11f8 jmp 0x12842 */
L126db:
    TR(0x126db); AL = 0x0; /* 114e:11fb mov al, 0 */
    TR(0x126dd); goto L126c4; /* 114e:11fd jmp 0x126c4 */
L126df:
    TR(0x126df); AX = 0xffff; /* 114e:11ff mov ax, 0xffff */
    TR(0x126e2); goto L126d5; /* 114e:1202 jmp 0x126d5 */
L126e4:
    TR(0x126e4); DL = AH; /* 114e:1204 mov dl, ah */
    TR(0x126e6); DH = 0; /* 114e:1206 xor dh, dh */
    TR(0x126e8); AX = 0; /* 114e:1208 xor ax, ax */
    TR(0x126ea); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:120a shr dx, 1 */
    TR(0x126ec); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:120c rcr ax, 1 */
    TR(0x126ee); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x126ee, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:120e div bx */
    TR(0x126f0); BX = AX; /* 114e:1210 mov bx, ax */
    TR(0x126f2); BX |= 0x8000; /* 114e:1212 or bx, 0x8000 */
    TR(0x126f6); AX = 0; /* 114e:1216 xor ax, ax */
    TR(0x126f8); DX = 0x8000; /* 114e:1218 mov dx, 0x8000 */
    TR(0x126fb); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x126fb, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:121b div bx */
    TR(0x126fd); WW(DS_, 0xa97a, AX); /* 114e:121d mov word ptr [0xa97a], ax */
    TR(0x12700); goto L126d8; /* 114e:1220 jmp 0x126d8 */
L12702:
    TR(0x12702); DL = AH; /* 114e:1222 mov dl, ah */
    TR(0x12704); DH = 0; /* 114e:1224 xor dh, dh */
    TR(0x12706); AX = 0; /* 114e:1226 xor ax, ax */
    TR(0x12708); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:1228 shr dx, 1 */
    TR(0x1270a); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:122a rcr ax, 1 */
    TR(0x1270c); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:122c shr dx, 1 */
    TR(0x1270e); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:122e rcr ax, 1 */
    TR(0x12710); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x12710, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:1230 div bx */
    TR(0x12712); BX = AX; /* 114e:1232 mov bx, ax */
    TR(0x12714); AL = CL; /* 114e:1234 mov al, cl */
    TR(0x12716); CL = 0x6; /* 114e:1236 mov cl, 6 */
    TR(0x12718); AL <<= (CL & 0x1f); /* 114e:1238 shl al, cl */
    TR(0x1271a); BH |= AL; /* 114e:123a or bh, al */
    TR(0x1271c); AX = 0; /* 114e:123c xor ax, ax */
    TR(0x1271e); DX = 0x4000; /* 114e:123e mov dx, 0x4000 */
    TR(0x12721); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x12721, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:1241 div bx */
    TR(0x12723); WW(DS_, 0xa97a, AX); /* 114e:1243 mov word ptr [0xa97a], ax */
    TR(0x12726); goto L126d8; /* 114e:1246 jmp 0x126d8 */
L12728:
    TR(0x12728); DL = AH; /* 114e:1248 mov dl, ah */
    TR(0x1272a); DH = 0; /* 114e:124a xor dh, dh */
    TR(0x1272c); AX = 0; /* 114e:124c xor ax, ax */
    TR(0x1272e); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:124e shr dx, 1 */
    TR(0x12730); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:1250 rcr ax, 1 */
    TR(0x12732); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:1252 shr dx, 1 */
    TR(0x12734); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:1254 rcr ax, 1 */
    TR(0x12736); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:1256 shr dx, 1 */
    TR(0x12738); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:1258 rcr ax, 1 */
    TR(0x1273a); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x1273a, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:125a div bx */
    TR(0x1273c); BX = AX; /* 114e:125c mov bx, ax */
    TR(0x1273e); AL = CL; /* 114e:125e mov al, cl */
    TR(0x12740); CL = 0x5; /* 114e:1260 mov cl, 5 */
    TR(0x12742); AL <<= (CL & 0x1f); /* 114e:1262 shl al, cl */
    TR(0x12744); BH |= AL; /* 114e:1264 or bh, al */
    TR(0x12746); AX = 0; /* 114e:1266 xor ax, ax */
    TR(0x12748); DX = 0x2000; /* 114e:1268 mov dx, 0x2000 */
    TR(0x1274b); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x1274b, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:126b div bx */
    TR(0x1274d); WW(DS_, 0xa97a, AX); /* 114e:126d mov word ptr [0xa97a], ax */
    TR(0x12750); goto L126d8; /* 114e:1270 jmp 0x126d8 */
L12752:
    TR(0x12752); DX = 0; /* 114e:1272 xor dx, dx */
    TR(0x12754); AL = 0; /* 114e:1274 xor al, al */
    TR(0x12756); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:1276 shl ax, 1 */
    TR(0x12758); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:1278 rcl dx, 1 */
    TR(0x1275a); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:127a shl ax, 1 */
    TR(0x1275c); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:127c rcl dx, 1 */
    TR(0x1275e); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:127e shl ax, 1 */
    TR(0x12760); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:1280 rcl dx, 1 */
    TR(0x12762); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:1282 shl ax, 1 */
    TR(0x12764); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:1284 rcl dx, 1 */
    TR(0x12766); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x12766, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:1286 div bx */
    TR(0x12768); BX = AX; /* 114e:1288 mov bx, ax */
    TR(0x1276a); AL = CL; /* 114e:128a mov al, cl */
    TR(0x1276c); CL = 0x4; /* 114e:128c mov cl, 4 */
    TR(0x1276e); AL <<= (CL & 0x1f); /* 114e:128e shl al, cl */
    TR(0x12770); BH |= AL; /* 114e:1290 or bh, al */
    TR(0x12772); AX = 0; /* 114e:1292 xor ax, ax */
    TR(0x12774); DX = 0x1000; /* 114e:1294 mov dx, 0x1000 */
    TR(0x12777); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x12777, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:1297 div bx */
    TR(0x12779); WW(DS_, 0xa97a, AX); /* 114e:1299 mov word ptr [0xa97a], ax */
    TR(0x1277c); goto L126d8; /* 114e:129c jmp 0x126d8 */
L1277f:
    TR(0x1277f); DX = 0; /* 114e:129f xor dx, dx */
    TR(0x12781); AL = 0; /* 114e:12a1 xor al, al */
    TR(0x12783); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12a3 shl ax, 1 */
    TR(0x12785); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12a5 rcl dx, 1 */
    TR(0x12787); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12a7 shl ax, 1 */
    TR(0x12789); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12a9 rcl dx, 1 */
    TR(0x1278b); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12ab shl ax, 1 */
    TR(0x1278d); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12ad rcl dx, 1 */
    TR(0x1278f); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x1278f, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:12af div bx */
    TR(0x12791); BX = AX; /* 114e:12b1 mov bx, ax */
    TR(0x12793); AL = CL; /* 114e:12b3 mov al, cl */
    TR(0x12795); CL = 0x3; /* 114e:12b5 mov cl, 3 */
    TR(0x12797); AL <<= (CL & 0x1f); /* 114e:12b7 shl al, cl */
    TR(0x12799); BH |= AL; /* 114e:12b9 or bh, al */
    TR(0x1279b); AX = 0; /* 114e:12bb xor ax, ax */
    TR(0x1279d); DX = 0x800; /* 114e:12bd mov dx, 0x800 */
    TR(0x127a0); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x127a0, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:12c0 div bx */
    TR(0x127a2); WW(DS_, 0xa97a, AX); /* 114e:12c2 mov word ptr [0xa97a], ax */
    TR(0x127a5); goto L126d8; /* 114e:12c5 jmp 0x126d8 */
L127a8:
    TR(0x127a8); DX = 0; /* 114e:12c8 xor dx, dx */
    TR(0x127aa); AL = 0; /* 114e:12ca xor al, al */
    TR(0x127ac); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12cc shl ax, 1 */
    TR(0x127ae); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12ce rcl dx, 1 */
    TR(0x127b0); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12d0 shl ax, 1 */
    TR(0x127b2); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12d2 rcl dx, 1 */
    TR(0x127b4); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x127b4, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:12d4 div bx */
    TR(0x127b6); BX = AX; /* 114e:12d6 mov bx, ax */
    TR(0x127b8); CL <<= 1; /* 114e:12d8 shl cl, 1 */
    TR(0x127ba); CL <<= 1; /* 114e:12da shl cl, 1 */
    TR(0x127bc); BH |= CL; /* 114e:12dc or bh, cl */
    TR(0x127be); AX = 0; /* 114e:12de xor ax, ax */
    TR(0x127c0); DX = 0x400; /* 114e:12e0 mov dx, 0x400 */
    TR(0x127c3); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x127c3, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:12e3 div bx */
    TR(0x127c5); WW(DS_, 0xa97a, AX); /* 114e:12e5 mov word ptr [0xa97a], ax */
    TR(0x127c8); goto L126d8; /* 114e:12e8 jmp 0x126d8 */
L127cb:
    TR(0x127cb); DX = 0; /* 114e:12eb xor dx, dx */
    TR(0x127cd); AL = 0; /* 114e:12ed xor al, al */
    TR(0x127cf); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;   } } /* 114e:12ef shl ax, 1 */
    TR(0x127d1); { uint16_t a_ = DX; unsigned c_ = CF; CF = (a_ >> 15) & 1; DX = (uint16_t)((a_ << 1) | c_); } /* 114e:12f1 rcl dx, 1 */
    TR(0x127d3); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x127d3, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:12f3 div bx */
    TR(0x127d5); BX = AX; /* 114e:12f5 mov bx, ax */
    TR(0x127d7); CL <<= 1; /* 114e:12f7 shl cl, 1 */
    TR(0x127d9); BH |= CL; /* 114e:12f9 or bh, cl */
    TR(0x127db); AX = 0; /* 114e:12fb xor ax, ax */
    TR(0x127dd); DX = 0x200; /* 114e:12fd mov dx, 0x200 */
    TR(0x127e0); { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x127e0, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 114e:1300 div bx */
    TR(0x127e2); WW(DS_, 0xa97a, AX); /* 114e:1302 mov word ptr [0xa97a], ax */
    TR(0x127e5); goto L126d8; /* 114e:1305 jmp 0x126d8 */
L127e8:
    TR(0x127e8); WB(DS_, 0xa99c, 0x1); /* 114e:1308 mov byte ptr [0xa99c], 1 */
    TR(0x127ed); AX = RW(DS_, 0xa95c); /* 114e:130d mov ax, word ptr [0xa95c] */
    TR(0x127f0); BX = RW(DS_, 0xa95a); /* 114e:1310 mov bx, word ptr [0xa95a] */
    TR(0x127f4); goto L12687; /* 114e:1314 jmp 0x12687 */
L127f7:
    TR(0x127f7); WW(DS_, 0xa97a, 0x4001); /* 114e:1317 mov word ptr [0xa97a], 0x4001 */
    TR(0x127fd); AX |= AX; /* 114e:131d or ax, ax */
    TR(0x127ff); if ((uint16_t)AX == 0) goto L12812; /* 114e:131f je 0x12812 */
    TR(0x12801); WW(DS_, 0xa95a, AX); /* 114e:1321 mov word ptr [0xa95a], ax */
    TR(0x12804); AX = RW(DS_, 0xa964); /* 114e:1324 mov ax, word ptr [0xa964] */
    TR(0x12807); WW(DS_, 0xa964, AX); /* 114e:1327 mov word ptr [0xa964], ax */
    TR(0x1280a); WW(DS_, 0xa962, 0x0); /* 114e:132a mov word ptr [0xa962], 0 */
    TR(0x12810); goto L12842; /* 114e:1330 jmp 0x12842 */
L12812:
    TR(0x12812); WW(DS_, 0xa95c, BX); /* 114e:1332 mov word ptr [0xa95c], bx */
    TR(0x12816); WW(DS_, 0xa964, 0x0); /* 114e:1336 mov word ptr [0xa964], 0 */
    TR(0x1281c); AX = RW(DS_, 0xa962); /* 114e:133c mov ax, word ptr [0xa962] */
    TR(0x1281f); WW(DS_, 0xa962, AX); /* 114e:133f mov word ptr [0xa962], ax */
    TR(0x12822); WB(DS_, 0xa99c, 0x1); /* 114e:1342 mov byte ptr [0xa99c], 1 */
    TR(0x12827); goto L12842; /* 114e:1347 jmp 0x12842 */
L12829:
    TR(0x12829); WW(DS_, 0xa97a, 0x0); /* 114e:1349 mov word ptr [0xa97a], 0 */
    TR(0x1282f); AX = RW(DS_, 0xa95a); /* 114e:134f mov ax, word ptr [0xa95a] */
    TR(0x12832); /* 114e:1352 cmp byte ptr [0xa99c], 0 */
    TR(0x12837); if (RB(DS_, 0xa99c) == 0x0) goto L1283c; /* 114e:1357 je 0x1283c */
    TR(0x12839); AX = RW(DS_, 0xa95c); /* 114e:1359 mov ax, word ptr [0xa95c] */
L1283c:
    TR(0x1283c); WW(DS_, 0xa95a, AX); /* 114e:135c mov word ptr [0xa95a], ax */
    TR(0x1283f); WW(DS_, 0xa95c, AX); /* 114e:135f mov word ptr [0xa95c], ax */
L12842:
    TR(0x12842); SI = RW(DS_, 0xa07a); /* 114e:1362 mov si, word ptr [0xa07a] */
    TR(0x12846); { uint16_t a_ = SI, b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1366 cmp si, 6 */
    TR(0x12849); if (!CF) goto L1286e; /* 114e:1369 jae 0x1286e */
L1284b:
    TR(0x1284b); SI--; /* 114e:136b dec si */
    TR(0x1284c); SI <<= 1; /* 114e:136c shl si, 1 */
    TR(0x1284e); SI <<= 1; /* 114e:136e shl si, 1 */
    TR(0x12850); { uint16_t a_ = SI; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     SI = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:1370 shl si, 1 */
    TR(0x12852); AX = RW(DS_, (uint16_t)(SI + 0xa8e2)); /* 114e:1372 mov ax, word ptr [si - 0x571e] */
    TR(0x12856); WW(DS_, 0xa982, AX); /* 114e:1376 mov word ptr [0xa982], ax */
    TR(0x12859); AX = RW(DS_, (uint16_t)(SI + 0xa8e4)); /* 114e:1379 mov ax, word ptr [si - 0x571c] */
    TR(0x1285d); WW(DS_, 0xa986, AX); /* 114e:137d mov word ptr [0xa986], ax */
    TR(0x12860); AX = RW(DS_, (uint16_t)(SI + 0xa8e6)); /* 114e:1380 mov ax, word ptr [si - 0x571a] */
    TR(0x12864); WW(DS_, 0xa984, AX); /* 114e:1384 mov word ptr [0xa984], ax */
    TR(0x12867); AX = RW(DS_, (uint16_t)(SI + 0xa8e8)); /* 114e:1387 mov ax, word ptr [si - 0x5718] */
    TR(0x1286b); WW(DS_, 0xa988, AX); /* 114e:138b mov word ptr [0xa988], ax */
L1286e:
    TR(0x1286e); WB(DS_, 0xa99b, 0x0); /* 114e:138e mov byte ptr [0xa99b], 0 */
    TR(0x12873); AX = RW(DS_, 0xa97a); /* 114e:1393 mov ax, word ptr [0xa97a] */
    TR(0x12876); WW(DS_, 0xa97c, AX); /* 114e:1396 mov word ptr [0xa97c], ax */
    TR(0x12879); WW(DS_, 0xa97e, AX); /* 114e:1399 mov word ptr [0xa97e], ax */
    TR(0x1287c); WW(DS_, 0xa980, 0x0); /* 114e:139c mov word ptr [0xa980], 0 */
    TR(0x12882); WB(DS_, 0xa99d, 0x0); /* 114e:13a2 mov byte ptr [0xa99d], 0 */
    TR(0x12887); WB(DS_, 0xa99a, 0x1); /* 114e:13a7 mov byte ptr [0xa99a], 1 */
    TR(0x1288c); WB(DS_, 0xa0cd, 0x0); /* 114e:13ac mov byte ptr [0xa0cd], 0 */
    TR(0x12891); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:13b1 ret  */

/* ---- f_114e_13b2 */
L12892:
    TR(0x12892); DI = RW(DS_, 0xa07a); /* 114e:13b2 mov di, word ptr [0xa07a] */
    TR(0x12896); { uint16_t a_ = DI, b_ = 0x5; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:13b6 cmp di, 5 */
    TR(0x12899); if (CF || ZF) goto L1289c; /* 114e:13b9 jbe 0x1289c */
    TR(0x1289b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:13bb ret  */
L1289c:
    TR(0x1289c); PUSH(CX); /* 114e:13bc push cx */
    TR(0x1289d); WW(DS_, 0xa0d7, 0xffff); /* 114e:13bd mov word ptr [0xa0d7], 0xffff */
    TR(0x128a3); /* 114e:13c3 cmp byte ptr [0xa0c2], 1 */
    TR(0x128a8); if (RB(DS_, 0xa0c2) != 0x1) goto L128da; /* 114e:13c8 jne 0x128da */
    TR(0x128aa); SI = 0x38; /* 114e:13ca mov si, 0x38 */
    TR(0x128ad); WW(DS_, (uint16_t)(SI + 0x9d5e), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5e)) + 0x4)); /* 114e:13cd add word ptr [si - 0x62a2], 4 */
    TR(0x128b2); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9d5e)), b_ = 0xb4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:13d2 cmp word ptr [si - 0x62a2], 0xb4 */
    TR(0x128b8); if (CF) goto L128d4; /* 114e:13d8 jb 0x128d4 */
    TR(0x128ba); WB(DS_, 0xa0c2, 0x0); /* 114e:13da mov byte ptr [0xa0c2], 0 */
    TR(0x128bf); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:13df mov word ptr [si - 0x62a4], 0 */
    TR(0x128c5); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:13e5 mov word ptr [si - 0x62a2], 0 */
    TR(0x128cb); WW(DS_, (uint16_t)(SI + 0x9d54), 0x0); /* 114e:13eb mov word ptr [si - 0x62ac], 0 */
    TR(0x128d1); goto L132dc; /* 114e:13f1 jmp 0x132dc */
L128d4:
    TR(0x128d4); PUSH(0x13f7); goto L143ca; /* 114e:13f4 call 0x143ca */
L128d7:
    TR(0x128d7); goto L132dc; /* 114e:13f7 jmp 0x132dc */
L128da:
    TR(0x128da); /* 114e:13fa cmp di, 1 */
    TR(0x128dd); if (DI == 0x1) goto L128e2; /* 114e:13fd je 0x128e2 */
L128df:
    TR(0x128df); goto L12ab1; /* 114e:13ff jmp 0x12ab1 */
L128e2:
    TR(0x128e2); /* 114e:1402 test byte ptr [0xa0c3], 1 */
    TR(0x128e7); if ((uint8_t)(RB(DS_, 0xa0c3) & 0x1) == 0) goto L128ec; /* 114e:1407 je 0x128ec */
    TR(0x128e9); goto L12a67; /* 114e:1409 jmp 0x12a67 */
L128ec:
    TR(0x128ec); SI = RW(DS_, 0x9e82); /* 114e:140c mov si, word ptr [0x9e82] */
    TR(0x128f0); /* 114e:1410 cmp si, -1 */
    TR(0x128f3); if (SI == 0xffff) goto L12932; /* 114e:1413 je 0x12932 */
L128f5:
    TR(0x128f5); /* 114e:1415 cmp word ptr [si - 0x61ce], -1 */
    TR(0x128fa); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12932; /* 114e:141a je 0x12932 */
    TR(0x128fc); /* 114e:141c cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12901); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12917; /* 114e:1421 jne 0x12917 */
    TR(0x12903); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1423 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12907); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1427 mov dh, byte ptr [si - 0x61c0] */
    TR(0x1290b); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:142b mov bx, word ptr [si - 0x61cb] */
    TR(0x1290f); /* 114e:142f cmp bx, 0x18 */
    TR(0x12912); if (BX > 0x18) goto L12917; /* 114e:1432 ja 0x12917 */
    TR(0x12914); goto L130f6; /* 114e:1434 jmp 0x130f6 */
L12917:
    TR(0x12917); /* 114e:1437 cmp byte ptr [si - 0x61c9], 3 */
    TR(0x1291c); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L12932; /* 114e:143c jne 0x12932 */
    TR(0x1291e); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:143e mov dl, byte ptr [si - 0x61cc] */
    TR(0x12922); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1442 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12926); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1446 mov bx, word ptr [si - 0x61cb] */
    TR(0x1292a); /* 114e:144a cmp bx, 0x19 */
    TR(0x1292d); if (BX < 0x19) goto L12932; /* 114e:144d jb 0x12932 */
    TR(0x1292f); goto L130f6; /* 114e:144f jmp 0x130f6 */
L12932:
    TR(0x12932); SI = RW(DS_, 0x9e84); /* 114e:1452 mov si, word ptr [0x9e84] */
    TR(0x12936); /* 114e:1456 cmp si, -1 */
    TR(0x12939); if (SI == 0xffff) goto L12995; /* 114e:1459 je 0x12995 */
    TR(0x1293b); /* 114e:145b cmp word ptr [si - 0x61ce], -1 */
    TR(0x12940); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12995; /* 114e:1460 je 0x12995 */
    TR(0x12942); /* 114e:1462 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12947); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L1295d; /* 114e:1467 jne 0x1295d */
    TR(0x12949); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1469 mov dl, byte ptr [si - 0x61cc] */
    TR(0x1294d); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:146d mov dh, byte ptr [si - 0x61c0] */
    TR(0x12951); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1471 mov bx, word ptr [si - 0x61cb] */
    TR(0x12955); /* 114e:1475 cmp bx, 0x18 */
    TR(0x12958); if (BX > 0x18) goto L1295d; /* 114e:1478 ja 0x1295d */
    TR(0x1295a); goto L130f6; /* 114e:147a jmp 0x130f6 */
L1295d:
    TR(0x1295d); /* 114e:147d cmp byte ptr [si - 0x61c9], 3 */
    TR(0x12962); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L12995; /* 114e:1482 jne 0x12995 */
    TR(0x12964); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1484 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12968); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1488 mov dh, byte ptr [si - 0x61c0] */
    TR(0x1296c); DH |= DH; /* 114e:148c or dh, dh */
    TR(0x1296e); if ((uint8_t)DH != 0) goto L12989; /* 114e:148e jne 0x12989 */
    TR(0x12970); { uint8_t a_ = RB(DS_, 0xa0cf), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:1490 cmp byte ptr [0xa0cf], 1 */
    TR(0x12975); if (ZF) goto L12989; /* 114e:1495 je 0x12989 */
    TR(0x12977); SI = 0x38; /* 114e:1497 mov si, 0x38 */
    TR(0x1297a); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:149a mov word ptr [si - 0x62a4], 0 */
    TR(0x12980); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:14a0 mov word ptr [si - 0x62a2], 0 */
    TR(0x12986); goto L132dc; /* 114e:14a6 jmp 0x132dc */
L12989:
    TR(0x12989); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:14a9 mov bx, word ptr [si - 0x61cb] */
    TR(0x1298d); /* 114e:14ad cmp bx, 0x19 */
    TR(0x12990); if (BX < 0x19) goto L12995; /* 114e:14b0 jb 0x12995 */
    TR(0x12992); goto L130f6; /* 114e:14b2 jmp 0x130f6 */
L12995:
    TR(0x12995); SI = RW(DS_, 0x9e86); /* 114e:14b5 mov si, word ptr [0x9e86] */
    TR(0x12999); /* 114e:14b9 cmp si, -1 */
    TR(0x1299c); if (SI == 0xffff) goto L129f8; /* 114e:14bc je 0x129f8 */
    TR(0x1299e); /* 114e:14be cmp word ptr [si - 0x61ce], -1 */
    TR(0x129a3); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L129f8; /* 114e:14c3 je 0x129f8 */
    TR(0x129a5); /* 114e:14c5 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x129aa); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L129c0; /* 114e:14ca jne 0x129c0 */
    TR(0x129ac); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:14cc mov dl, byte ptr [si - 0x61cc] */
    TR(0x129b0); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:14d0 mov dh, byte ptr [si - 0x61c0] */
    TR(0x129b4); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:14d4 mov bx, word ptr [si - 0x61cb] */
    TR(0x129b8); /* 114e:14d8 cmp bx, 0x18 */
    TR(0x129bb); if (BX > 0x18) goto L129c0; /* 114e:14db ja 0x129c0 */
    TR(0x129bd); goto L130f6; /* 114e:14dd jmp 0x130f6 */
L129c0:
    TR(0x129c0); /* 114e:14e0 cmp byte ptr [si - 0x61c9], 3 */
    TR(0x129c5); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L129f8; /* 114e:14e5 jne 0x129f8 */
    TR(0x129c7); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:14e7 mov dl, byte ptr [si - 0x61cc] */
    TR(0x129cb); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:14eb mov dh, byte ptr [si - 0x61c0] */
    TR(0x129cf); DH |= DH; /* 114e:14ef or dh, dh */
    TR(0x129d1); if ((uint8_t)DH != 0) goto L129ec; /* 114e:14f1 jne 0x129ec */
    TR(0x129d3); { uint8_t a_ = RB(DS_, 0xa0cf), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:14f3 cmp byte ptr [0xa0cf], 1 */
    TR(0x129d8); if (ZF) goto L129ec; /* 114e:14f8 je 0x129ec */
    TR(0x129da); SI = 0x38; /* 114e:14fa mov si, 0x38 */
    TR(0x129dd); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:14fd mov word ptr [si - 0x62a4], 0 */
    TR(0x129e3); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:1503 mov word ptr [si - 0x62a2], 0 */
    TR(0x129e9); goto L132dc; /* 114e:1509 jmp 0x132dc */
L129ec:
    TR(0x129ec); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:150c mov bx, word ptr [si - 0x61cb] */
    TR(0x129f0); /* 114e:1510 cmp bx, 0x19 */
    TR(0x129f3); if (BX < 0x19) goto L129f8; /* 114e:1513 jb 0x129f8 */
    TR(0x129f5); goto L130f6; /* 114e:1515 jmp 0x130f6 */
L129f8:
    TR(0x129f8); SI = RW(DS_, 0x9e88); /* 114e:1518 mov si, word ptr [0x9e88] */
    TR(0x129fc); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:151c cmp si, -1 */
    TR(0x129ff); if (!ZF) goto L12a04; /* 114e:151f jne 0x12a04 */
L12a01:
    TR(0x12a01); goto L132dc; /* 114e:1521 jmp 0x132dc */
L12a04:
    TR(0x12a04); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1524 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12a09); if (!ZF) goto L12a0e; /* 114e:1529 jne 0x12a0e */
    TR(0x12a0b); goto L132dc; /* 114e:152b jmp 0x132dc */
L12a0e:
    TR(0x12a0e); /* 114e:152e cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12a13); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12a29; /* 114e:1533 jne 0x12a29 */
    TR(0x12a15); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1535 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12a19); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1539 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12a1d); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:153d mov bx, word ptr [si - 0x61cb] */
    TR(0x12a21); /* 114e:1541 cmp bx, 0x18 */
    TR(0x12a24); if (BX > 0x18) goto L12a29; /* 114e:1544 ja 0x12a29 */
    TR(0x12a26); goto L130f6; /* 114e:1546 jmp 0x130f6 */
L12a29:
    TR(0x12a29); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:1549 cmp byte ptr [si - 0x61c9], 3 */
    TR(0x12a2e); if (ZF) goto L12a33; /* 114e:154e je 0x12a33 */
    TR(0x12a30); goto L132dc; /* 114e:1550 jmp 0x132dc */
L12a33:
    TR(0x12a33); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1553 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12a37); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1557 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12a3b); DH |= DH; /* 114e:155b or dh, dh */
    TR(0x12a3d); if ((uint8_t)DH != 0) goto L12a58; /* 114e:155d jne 0x12a58 */
    TR(0x12a3f); { uint8_t a_ = RB(DS_, 0xa0cf), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:155f cmp byte ptr [0xa0cf], 1 */
    TR(0x12a44); if (ZF) goto L12a58; /* 114e:1564 je 0x12a58 */
    TR(0x12a46); SI = 0x38; /* 114e:1566 mov si, 0x38 */
    TR(0x12a49); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:1569 mov word ptr [si - 0x62a4], 0 */
    TR(0x12a4f); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:156f mov word ptr [si - 0x62a2], 0 */
    TR(0x12a55); goto L132dc; /* 114e:1575 jmp 0x132dc */
L12a58:
    TR(0x12a58); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1578 mov bx, word ptr [si - 0x61cb] */
    TR(0x12a5c); { uint16_t a_ = BX, b_ = 0x19; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:157c cmp bx, 0x19 */
    TR(0x12a5f); if (!CF && !ZF) goto L12a64; /* 114e:157f ja 0x12a64 */
    TR(0x12a61); goto L132dc; /* 114e:1581 jmp 0x132dc */
L12a64:
    TR(0x12a64); goto L130f6; /* 114e:1584 jmp 0x130f6 */
L12a67:
    TR(0x12a67); SI = 0x38; /* 114e:1587 mov si, 0x38 */
    TR(0x12a6a); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:158a dec byte ptr [si - 0x62a6] */
    TR(0x12a6e); if (!ZF) goto L12a9f; /* 114e:158e jne 0x12a9f */
    TR(0x12a70); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:1590 mov al, byte ptr [si - 0x62a5] */
    TR(0x12a74); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:1594 mov byte ptr [si - 0x62a6], al */
    TR(0x12a78); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:1598 mov bx, word ptr [si - 0x62a8] */
    TR(0x12a7c); BX--; /* 114e:159c dec bx */
    TR(0x12a7d); BX &= 0x3; /* 114e:159d and bx, 3 */
    TR(0x12a80); WW(DS_, (uint16_t)(SI + 0x9d58), BX); /* 114e:15a0 mov word ptr [si - 0x62a8], bx */
    TR(0x12a84); BX <<= 1; /* 114e:15a4 shl bx, 1 */
    TR(0x12a86); AX = RW(DS_, (uint16_t)(BX + 0xa094)); /* 114e:15a6 mov ax, word ptr [bx - 0x5f6c] */
    TR(0x12a8a); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) + AX)); /* 114e:15aa add word ptr [si - 0x62a4], ax */
    TR(0x12a8e); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:15ae mov ax, word ptr [si - 0x62a4] */
    TR(0x12a92); { uint16_t a_ = AX, b_ = 0xa7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:15b2 cmp ax, 0xa7 */
    TR(0x12a95); if (CF) goto L12aa5; /* 114e:15b5 jb 0x12aa5 */
    TR(0x12a97); WB(DS_, 0xa0c3, 0x0); /* 114e:15b7 mov byte ptr [0xa0c3], 0 */
    TR(0x12a9c); goto L132dc; /* 114e:15bc jmp 0x132dc */
L12a9f:
    TR(0x12a9f); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:15bf mov bx, word ptr [si - 0x62a8] */
    TR(0x12aa3); BX <<= 1; /* 114e:15c3 shl bx, 1 */
L12aa5:
    TR(0x12aa5); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:15c5 mov di, word ptr [si - 0x62ae] */
    TR(0x12aa9); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:15c9 mov bx, word ptr [bx + di] */
    TR(0x12aab); PUSH(0x15ce); goto L14425; /* 114e:15cb call 0x14425 */
L12aae:
    TR(0x12aae); goto L132dc; /* 114e:15ce jmp 0x132dc */
L12ab1:
    TR(0x12ab1); /* 114e:15d1 cmp di, 2 */
    TR(0x12ab4); if (DI == 0x2) goto L12ab9; /* 114e:15d4 je 0x12ab9 */
L12ab6:
    TR(0x12ab6); goto L12c39; /* 114e:15d6 jmp 0x12c39 */
L12ab9:
    TR(0x12ab9); SI = RW(DS_, 0x9e82); /* 114e:15d9 mov si, word ptr [0x9e82] */
    TR(0x12abd); /* 114e:15dd cmp si, -1 */
    TR(0x12ac0); if (SI == 0xffff) goto L12b16; /* 114e:15e0 je 0x12b16 */
L12ac2:
    TR(0x12ac2); /* 114e:15e2 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12ac7); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12b16; /* 114e:15e7 je 0x12b16 */
L12ac9:
    TR(0x12ac9); /* 114e:15e9 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12ace); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12ae4; /* 114e:15ee jne 0x12ae4 */
L12ad0:
    TR(0x12ad0); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:15f0 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12ad4); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:15f4 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12ad8); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:15f8 mov bx, word ptr [si - 0x61cb] */
    TR(0x12adc); /* 114e:15fc cmp bx, 0x25 */
    TR(0x12adf); if (BX < 0x25) goto L12ae4; /* 114e:15ff jb 0x12ae4 */
L12ae1:
    TR(0x12ae1); goto L130f6; /* 114e:1601 jmp 0x130f6 */
L12ae4:
    TR(0x12ae4); /* 114e:1604 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12ae9); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12b16; /* 114e:1609 jne 0x12b16 */
L12aeb:
    TR(0x12aeb); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:160b mov dl, byte ptr [si - 0x61cc] */
    TR(0x12aef); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:160f mov dh, byte ptr [si - 0x61c0] */
    TR(0x12af3); DH |= DH; /* 114e:1613 or dh, dh */
    TR(0x12af5); if ((uint8_t)DH != 0) goto L12b0a; /* 114e:1615 jne 0x12b0a */
L12af7:
    TR(0x12af7); /* 114e:1617 cmp byte ptr [0xa0cf], 1 */
    TR(0x12afc); if (RB(DS_, 0xa0cf) == 0x1) goto L12b0a; /* 114e:161c je 0x12b0a */
L12afe:
    TR(0x12afe); AX = 0xa6; /* 114e:161e mov ax, 0xa6 */
    TR(0x12b01); BX = 0x84; /* 114e:1621 mov bx, 0x84 */
    TR(0x12b04); DI = 0xa7ba; /* 114e:1624 mov di, 0xa7ba */
    TR(0x12b07); goto L130a3; /* 114e:1627 jmp 0x130a3 */
L12b0a:
    TR(0x12b0a); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:162a mov bx, word ptr [si - 0x61cb] */
    TR(0x12b0e); /* 114e:162e cmp bx, 0x24 */
    TR(0x12b11); if (BX > 0x24) goto L12b16; /* 114e:1631 ja 0x12b16 */
L12b13:
    TR(0x12b13); goto L130f6; /* 114e:1633 jmp 0x130f6 */
L12b16:
    TR(0x12b16); SI = RW(DS_, 0x9e84); /* 114e:1636 mov si, word ptr [0x9e84] */
    TR(0x12b1a); /* 114e:163a cmp si, -1 */
    TR(0x12b1d); if (SI == 0xffff) goto L12b73; /* 114e:163d je 0x12b73 */
L12b1f:
    TR(0x12b1f); /* 114e:163f cmp word ptr [si - 0x61ce], -1 */
    TR(0x12b24); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12b73; /* 114e:1644 je 0x12b73 */
L12b26:
    TR(0x12b26); /* 114e:1646 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12b2b); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12b41; /* 114e:164b jne 0x12b41 */
    TR(0x12b2d); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:164d mov dl, byte ptr [si - 0x61cc] */
    TR(0x12b31); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1651 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12b35); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1655 mov bx, word ptr [si - 0x61cb] */
    TR(0x12b39); /* 114e:1659 cmp bx, 0x25 */
    TR(0x12b3c); if (BX < 0x25) goto L12b41; /* 114e:165c jb 0x12b41 */
    TR(0x12b3e); goto L130f6; /* 114e:165e jmp 0x130f6 */
L12b41:
    TR(0x12b41); /* 114e:1661 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12b46); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12b73; /* 114e:1666 jne 0x12b73 */
    TR(0x12b48); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1668 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12b4c); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:166c mov dh, byte ptr [si - 0x61c0] */
    TR(0x12b50); DH |= DH; /* 114e:1670 or dh, dh */
    TR(0x12b52); if ((uint8_t)DH != 0) goto L12b67; /* 114e:1672 jne 0x12b67 */
    TR(0x12b54); /* 114e:1674 cmp byte ptr [0xa0cf], 1 */
    TR(0x12b59); if (RB(DS_, 0xa0cf) == 0x1) goto L12b67; /* 114e:1679 je 0x12b67 */
    TR(0x12b5b); AX = 0xa6; /* 114e:167b mov ax, 0xa6 */
    TR(0x12b5e); BX = 0x84; /* 114e:167e mov bx, 0x84 */
    TR(0x12b61); DI = 0xa7ba; /* 114e:1681 mov di, 0xa7ba */
    TR(0x12b64); goto L130a3; /* 114e:1684 jmp 0x130a3 */
L12b67:
    TR(0x12b67); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1687 mov bx, word ptr [si - 0x61cb] */
    TR(0x12b6b); /* 114e:168b cmp bx, 0x24 */
    TR(0x12b6e); if (BX > 0x24) goto L12b73; /* 114e:168e ja 0x12b73 */
    TR(0x12b70); goto L130f6; /* 114e:1690 jmp 0x130f6 */
L12b73:
    TR(0x12b73); SI = RW(DS_, 0x9e86); /* 114e:1693 mov si, word ptr [0x9e86] */
    TR(0x12b77); /* 114e:1697 cmp si, -1 */
    TR(0x12b7a); if (SI == 0xffff) goto L12bd0; /* 114e:169a je 0x12bd0 */
L12b7c:
    TR(0x12b7c); /* 114e:169c cmp word ptr [si - 0x61ce], -1 */
    TR(0x12b81); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12bd0; /* 114e:16a1 je 0x12bd0 */
L12b83:
    TR(0x12b83); /* 114e:16a3 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12b88); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12b9e; /* 114e:16a8 jne 0x12b9e */
    TR(0x12b8a); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:16aa mov dl, byte ptr [si - 0x61cc] */
    TR(0x12b8e); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:16ae mov dh, byte ptr [si - 0x61c0] */
    TR(0x12b92); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:16b2 mov bx, word ptr [si - 0x61cb] */
    TR(0x12b96); /* 114e:16b6 cmp bx, 0x25 */
    TR(0x12b99); if (BX < 0x25) goto L12b9e; /* 114e:16b9 jb 0x12b9e */
    TR(0x12b9b); goto L130f6; /* 114e:16bb jmp 0x130f6 */
L12b9e:
    TR(0x12b9e); /* 114e:16be cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12ba3); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12bd0; /* 114e:16c3 jne 0x12bd0 */
L12ba5:
    TR(0x12ba5); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:16c5 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12ba9); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:16c9 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12bad); DH |= DH; /* 114e:16cd or dh, dh */
    TR(0x12baf); if ((uint8_t)DH != 0) goto L12bc4; /* 114e:16cf jne 0x12bc4 */
    TR(0x12bb1); /* 114e:16d1 cmp byte ptr [0xa0cf], 1 */
    TR(0x12bb6); if (RB(DS_, 0xa0cf) == 0x1) goto L12bc4; /* 114e:16d6 je 0x12bc4 */
    TR(0x12bb8); AX = 0xa6; /* 114e:16d8 mov ax, 0xa6 */
    TR(0x12bbb); BX = 0x84; /* 114e:16db mov bx, 0x84 */
    TR(0x12bbe); DI = 0xa7ba; /* 114e:16de mov di, 0xa7ba */
    TR(0x12bc1); goto L130a3; /* 114e:16e1 jmp 0x130a3 */
L12bc4:
    TR(0x12bc4); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:16e4 mov bx, word ptr [si - 0x61cb] */
    TR(0x12bc8); /* 114e:16e8 cmp bx, 0x24 */
    TR(0x12bcb); if (BX > 0x24) goto L12bd0; /* 114e:16eb ja 0x12bd0 */
L12bcd:
    TR(0x12bcd); goto L130f6; /* 114e:16ed jmp 0x130f6 */
L12bd0:
    TR(0x12bd0); SI = RW(DS_, 0x9e88); /* 114e:16f0 mov si, word ptr [0x9e88] */
    TR(0x12bd4); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:16f4 cmp si, -1 */
    TR(0x12bd7); if (!ZF) goto L12bdc; /* 114e:16f7 jne 0x12bdc */
L12bd9:
    TR(0x12bd9); goto L132dc; /* 114e:16f9 jmp 0x132dc */
L12bdc:
    TR(0x12bdc); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:16fc cmp word ptr [si - 0x61ce], -1 */
    TR(0x12be1); if (!ZF) goto L12be6; /* 114e:1701 jne 0x12be6 */
    TR(0x12be3); goto L132dc; /* 114e:1703 jmp 0x132dc */
L12be6:
    TR(0x12be6); /* 114e:1706 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x12beb); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L12c01; /* 114e:170b jne 0x12c01 */
    TR(0x12bed); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:170d mov dl, byte ptr [si - 0x61cc] */
    TR(0x12bf1); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1711 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12bf5); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1715 mov bx, word ptr [si - 0x61cb] */
    TR(0x12bf9); /* 114e:1719 cmp bx, 0x25 */
    TR(0x12bfc); if (BX < 0x25) goto L12c01; /* 114e:171c jb 0x12c01 */
    TR(0x12bfe); goto L130f6; /* 114e:171e jmp 0x130f6 */
L12c01:
    TR(0x12c01); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:1721 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12c06); if (ZF) goto L12c0b; /* 114e:1726 je 0x12c0b */
L12c08:
    TR(0x12c08); goto L132dc; /* 114e:1728 jmp 0x132dc */
L12c0b:
    TR(0x12c0b); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:172b mov dl, byte ptr [si - 0x61cc] */
    TR(0x12c0f); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:172f mov dh, byte ptr [si - 0x61c0] */
    TR(0x12c13); DH |= DH; /* 114e:1733 or dh, dh */
    TR(0x12c15); if ((uint8_t)DH != 0) goto L12c2a; /* 114e:1735 jne 0x12c2a */
    TR(0x12c17); /* 114e:1737 cmp byte ptr [0xa0cf], 1 */
    TR(0x12c1c); if (RB(DS_, 0xa0cf) == 0x1) goto L12c2a; /* 114e:173c je 0x12c2a */
    TR(0x12c1e); AX = 0xa6; /* 114e:173e mov ax, 0xa6 */
    TR(0x12c21); BX = 0x84; /* 114e:1741 mov bx, 0x84 */
    TR(0x12c24); DI = 0xa7ba; /* 114e:1744 mov di, 0xa7ba */
    TR(0x12c27); goto L130a3; /* 114e:1747 jmp 0x130a3 */
L12c2a:
    TR(0x12c2a); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:174a mov bx, word ptr [si - 0x61cb] */
    TR(0x12c2e); { uint16_t a_ = BX, b_ = 0x24; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:174e cmp bx, 0x24 */
    TR(0x12c31); if (CF || ZF) goto L12c36; /* 114e:1751 jbe 0x12c36 */
    TR(0x12c33); goto L132dc; /* 114e:1753 jmp 0x132dc */
L12c36:
    TR(0x12c36); goto L130f6; /* 114e:1756 jmp 0x130f6 */
L12c39:
    TR(0x12c39); /* 114e:1759 cmp di, 3 */
    TR(0x12c3c); if (DI == 0x3) goto L12c41; /* 114e:175c je 0x12c41 */
L12c3e:
    TR(0x12c3e); goto L12dc1; /* 114e:175e jmp 0x12dc1 */
L12c41:
    TR(0x12c41); SI = RW(DS_, 0x9e82); /* 114e:1761 mov si, word ptr [0x9e82] */
    TR(0x12c45); /* 114e:1765 cmp si, -1 */
    TR(0x12c48); if (SI == 0xffff) goto L12c9e; /* 114e:1768 je 0x12c9e */
L12c4a:
    TR(0x12c4a); /* 114e:176a cmp word ptr [si - 0x61ce], -1 */
    TR(0x12c4f); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12c9e; /* 114e:176f je 0x12c9e */
L12c51:
    TR(0x12c51); /* 114e:1771 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12c56); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12c6c; /* 114e:1776 jne 0x12c6c */
L12c58:
    TR(0x12c58); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1778 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12c5c); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:177c mov dh, byte ptr [si - 0x61c0] */
    TR(0x12c60); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1780 mov bx, word ptr [si - 0x61cb] */
    TR(0x12c64); /* 114e:1784 cmp bx, 0x1e */
    TR(0x12c67); if (BX < 0x1e) goto L12c6c; /* 114e:1787 jb 0x12c6c */
    TR(0x12c69); goto L130f6; /* 114e:1789 jmp 0x130f6 */
L12c6c:
    TR(0x12c6c); /* 114e:178c cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12c71); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12c9e; /* 114e:1791 jne 0x12c9e */
    TR(0x12c73); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1793 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12c77); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1797 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12c7b); DH |= DH; /* 114e:179b or dh, dh */
    TR(0x12c7d); if ((uint8_t)DH != 0) goto L12c92; /* 114e:179d jne 0x12c92 */
    TR(0x12c7f); /* 114e:179f cmp byte ptr [0xa0cf], 1 */
    TR(0x12c84); if (RB(DS_, 0xa0cf) == 0x1) goto L12c92; /* 114e:17a4 je 0x12c92 */
    TR(0x12c86); AX = 0x28; /* 114e:17a6 mov ax, 0x28 */
    TR(0x12c89); BX = 0x64; /* 114e:17a9 mov bx, 0x64 */
    TR(0x12c8c); DI = 0xa7ba; /* 114e:17ac mov di, 0xa7ba */
    TR(0x12c8f); goto L130a3; /* 114e:17af jmp 0x130a3 */
L12c92:
    TR(0x12c92); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:17b2 mov bx, word ptr [si - 0x61cb] */
    TR(0x12c96); /* 114e:17b6 cmp bx, 0xc */
    TR(0x12c99); if (BX > 0xc) goto L12c9e; /* 114e:17b9 ja 0x12c9e */
    TR(0x12c9b); goto L130f6; /* 114e:17bb jmp 0x130f6 */
L12c9e:
    TR(0x12c9e); SI = RW(DS_, 0x9e84); /* 114e:17be mov si, word ptr [0x9e84] */
    TR(0x12ca2); /* 114e:17c2 cmp si, -1 */
    TR(0x12ca5); if (SI == 0xffff) goto L12cfb; /* 114e:17c5 je 0x12cfb */
L12ca7:
    TR(0x12ca7); /* 114e:17c7 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12cac); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12cfb; /* 114e:17cc je 0x12cfb */
L12cae:
    TR(0x12cae); /* 114e:17ce cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12cb3); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12cc9; /* 114e:17d3 jne 0x12cc9 */
L12cb5:
    TR(0x12cb5); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:17d5 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12cb9); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:17d9 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12cbd); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:17dd mov bx, word ptr [si - 0x61cb] */
    TR(0x12cc1); /* 114e:17e1 cmp bx, 0x1e */
    TR(0x12cc4); if (BX < 0x1e) goto L12cc9; /* 114e:17e4 jb 0x12cc9 */
L12cc6:
    TR(0x12cc6); goto L130f6; /* 114e:17e6 jmp 0x130f6 */
L12cc9:
    TR(0x12cc9); /* 114e:17e9 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12cce); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12cfb; /* 114e:17ee jne 0x12cfb */
L12cd0:
    TR(0x12cd0); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:17f0 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12cd4); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:17f4 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12cd8); DH |= DH; /* 114e:17f8 or dh, dh */
    TR(0x12cda); if ((uint8_t)DH != 0) goto L12cef; /* 114e:17fa jne 0x12cef */
L12cdc:
    TR(0x12cdc); /* 114e:17fc cmp byte ptr [0xa0cf], 1 */
    TR(0x12ce1); if (RB(DS_, 0xa0cf) == 0x1) goto L12cef; /* 114e:1801 je 0x12cef */
L12ce3:
    TR(0x12ce3); AX = 0x28; /* 114e:1803 mov ax, 0x28 */
    TR(0x12ce6); BX = 0x64; /* 114e:1806 mov bx, 0x64 */
    TR(0x12ce9); DI = 0xa7ba; /* 114e:1809 mov di, 0xa7ba */
    TR(0x12cec); goto L130a3; /* 114e:180c jmp 0x130a3 */
L12cef:
    TR(0x12cef); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:180f mov bx, word ptr [si - 0x61cb] */
    TR(0x12cf3); /* 114e:1813 cmp bx, 0xc */
    TR(0x12cf6); if (BX > 0xc) goto L12cfb; /* 114e:1816 ja 0x12cfb */
    TR(0x12cf8); goto L130f6; /* 114e:1818 jmp 0x130f6 */
L12cfb:
    TR(0x12cfb); SI = RW(DS_, 0x9e86); /* 114e:181b mov si, word ptr [0x9e86] */
    TR(0x12cff); /* 114e:181f cmp si, -1 */
    TR(0x12d02); if (SI == 0xffff) goto L12d58; /* 114e:1822 je 0x12d58 */
    TR(0x12d04); /* 114e:1824 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12d09); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12d58; /* 114e:1829 je 0x12d58 */
    TR(0x12d0b); /* 114e:182b cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12d10); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12d26; /* 114e:1830 jne 0x12d26 */
    TR(0x12d12); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1832 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12d16); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1836 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12d1a); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:183a mov bx, word ptr [si - 0x61cb] */
    TR(0x12d1e); /* 114e:183e cmp bx, 0x1e */
    TR(0x12d21); if (BX < 0x1e) goto L12d26; /* 114e:1841 jb 0x12d26 */
    TR(0x12d23); goto L130f6; /* 114e:1843 jmp 0x130f6 */
L12d26:
    TR(0x12d26); /* 114e:1846 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12d2b); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12d58; /* 114e:184b jne 0x12d58 */
    TR(0x12d2d); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:184d mov dl, byte ptr [si - 0x61cc] */
    TR(0x12d31); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1851 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12d35); DH |= DH; /* 114e:1855 or dh, dh */
    TR(0x12d37); if ((uint8_t)DH != 0) goto L12d4c; /* 114e:1857 jne 0x12d4c */
    TR(0x12d39); /* 114e:1859 cmp byte ptr [0xa0cf], 1 */
    TR(0x12d3e); if (RB(DS_, 0xa0cf) == 0x1) goto L12d4c; /* 114e:185e je 0x12d4c */
    TR(0x12d40); AX = 0x28; /* 114e:1860 mov ax, 0x28 */
    TR(0x12d43); BX = 0x64; /* 114e:1863 mov bx, 0x64 */
    TR(0x12d46); DI = 0xa7ba; /* 114e:1866 mov di, 0xa7ba */
    TR(0x12d49); goto L130a3; /* 114e:1869 jmp 0x130a3 */
L12d4c:
    TR(0x12d4c); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:186c mov bx, word ptr [si - 0x61cb] */
    TR(0x12d50); /* 114e:1870 cmp bx, 0xc */
    TR(0x12d53); if (BX > 0xc) goto L12d58; /* 114e:1873 ja 0x12d58 */
    TR(0x12d55); goto L130f6; /* 114e:1875 jmp 0x130f6 */
L12d58:
    TR(0x12d58); SI = RW(DS_, 0x9e88); /* 114e:1878 mov si, word ptr [0x9e88] */
    TR(0x12d5c); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:187c cmp si, -1 */
    TR(0x12d5f); if (!ZF) goto L12d64; /* 114e:187f jne 0x12d64 */
L12d61:
    TR(0x12d61); goto L132dc; /* 114e:1881 jmp 0x132dc */
L12d64:
    TR(0x12d64); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1884 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12d69); if (!ZF) goto L12d6e; /* 114e:1889 jne 0x12d6e */
    TR(0x12d6b); goto L132dc; /* 114e:188b jmp 0x132dc */
L12d6e:
    TR(0x12d6e); /* 114e:188e cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12d73); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12d89; /* 114e:1893 jne 0x12d89 */
    TR(0x12d75); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1895 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12d79); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1899 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12d7d); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:189d mov bx, word ptr [si - 0x61cb] */
    TR(0x12d81); /* 114e:18a1 cmp bx, 0x1e */
    TR(0x12d84); if (BX < 0x1e) goto L12d89; /* 114e:18a4 jb 0x12d89 */
    TR(0x12d86); goto L130f6; /* 114e:18a6 jmp 0x130f6 */
L12d89:
    TR(0x12d89); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:18a9 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12d8e); if (ZF) goto L12d93; /* 114e:18ae je 0x12d93 */
    TR(0x12d90); goto L132dc; /* 114e:18b0 jmp 0x132dc */
L12d93:
    TR(0x12d93); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:18b3 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12d97); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:18b7 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12d9b); DH |= DH; /* 114e:18bb or dh, dh */
    TR(0x12d9d); if ((uint8_t)DH != 0) goto L12db2; /* 114e:18bd jne 0x12db2 */
    TR(0x12d9f); /* 114e:18bf cmp byte ptr [0xa0cf], 1 */
    TR(0x12da4); if (RB(DS_, 0xa0cf) == 0x1) goto L12db2; /* 114e:18c4 je 0x12db2 */
    TR(0x12da6); AX = 0x28; /* 114e:18c6 mov ax, 0x28 */
    TR(0x12da9); BX = 0x64; /* 114e:18c9 mov bx, 0x64 */
    TR(0x12dac); DI = 0xa7ba; /* 114e:18cc mov di, 0xa7ba */
    TR(0x12daf); goto L130a3; /* 114e:18cf jmp 0x130a3 */
L12db2:
    TR(0x12db2); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:18d2 mov bx, word ptr [si - 0x61cb] */
    TR(0x12db6); { uint16_t a_ = BX, b_ = 0xc; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:18d6 cmp bx, 0xc */
    TR(0x12db9); if (CF || ZF) goto L12dbe; /* 114e:18d9 jbe 0x12dbe */
    TR(0x12dbb); goto L132dc; /* 114e:18db jmp 0x132dc */
L12dbe:
    TR(0x12dbe); goto L130f6; /* 114e:18de jmp 0x130f6 */
L12dc1:
    TR(0x12dc1); /* 114e:18e1 cmp di, 4 */
    TR(0x12dc4); if (DI == 0x4) goto L12dc9; /* 114e:18e4 je 0x12dc9 */
L12dc6:
    TR(0x12dc6); goto L12f49; /* 114e:18e6 jmp 0x12f49 */
L12dc9:
    TR(0x12dc9); SI = RW(DS_, 0x9e82); /* 114e:18e9 mov si, word ptr [0x9e82] */
    TR(0x12dcd); /* 114e:18ed cmp si, -1 */
    TR(0x12dd0); if (SI == 0xffff) goto L12e26; /* 114e:18f0 je 0x12e26 */
L12dd2:
    TR(0x12dd2); /* 114e:18f2 cmp word ptr [si - 0x61ce], -1 */
    TR(0x12dd7); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12e26; /* 114e:18f7 je 0x12e26 */
L12dd9:
    TR(0x12dd9); /* 114e:18f9 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12dde); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12df4; /* 114e:18fe jne 0x12df4 */
L12de0:
    TR(0x12de0); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1900 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12de4); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1904 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12de8); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1908 mov bx, word ptr [si - 0x61cb] */
    TR(0x12dec); /* 114e:190c cmp bx, 0x25 */
    TR(0x12def); if (BX < 0x25) goto L12df4; /* 114e:190f jb 0x12df4 */
    TR(0x12df1); goto L130f6; /* 114e:1911 jmp 0x130f6 */
L12df4:
    TR(0x12df4); /* 114e:1914 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12df9); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12e26; /* 114e:1919 jne 0x12e26 */
    TR(0x12dfb); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:191b mov dl, byte ptr [si - 0x61cc] */
    TR(0x12dff); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:191f mov dh, byte ptr [si - 0x61c0] */
    TR(0x12e03); DH |= DH; /* 114e:1923 or dh, dh */
    TR(0x12e05); if ((uint8_t)DH != 0) goto L12e1a; /* 114e:1925 jne 0x12e1a */
    TR(0x12e07); /* 114e:1927 cmp byte ptr [0xa0cf], 1 */
    TR(0x12e0c); if (RB(DS_, 0xa0cf) == 0x1) goto L12e1a; /* 114e:192c je 0x12e1a */
    TR(0x12e0e); AX = 0xa8; /* 114e:192e mov ax, 0xa8 */
    TR(0x12e11); BX = 0x64; /* 114e:1931 mov bx, 0x64 */
    TR(0x12e14); DI = 0xa7ba; /* 114e:1934 mov di, 0xa7ba */
    TR(0x12e17); goto L130a3; /* 114e:1937 jmp 0x130a3 */
L12e1a:
    TR(0x12e1a); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:193a mov bx, word ptr [si - 0x61cb] */
    TR(0x12e1e); /* 114e:193e cmp bx, 0x24 */
    TR(0x12e21); if (BX > 0x24) goto L12e26; /* 114e:1941 ja 0x12e26 */
    TR(0x12e23); goto L130f6; /* 114e:1943 jmp 0x130f6 */
L12e26:
    TR(0x12e26); SI = RW(DS_, 0x9e84); /* 114e:1946 mov si, word ptr [0x9e84] */
    TR(0x12e2a); /* 114e:194a cmp si, -1 */
    TR(0x12e2d); if (SI == 0xffff) goto L12e83; /* 114e:194d je 0x12e83 */
    TR(0x12e2f); /* 114e:194f cmp word ptr [si - 0x61ce], -1 */
    TR(0x12e34); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12e83; /* 114e:1954 je 0x12e83 */
    TR(0x12e36); /* 114e:1956 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12e3b); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12e51; /* 114e:195b jne 0x12e51 */
    TR(0x12e3d); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:195d mov dl, byte ptr [si - 0x61cc] */
    TR(0x12e41); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1961 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12e45); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1965 mov bx, word ptr [si - 0x61cb] */
    TR(0x12e49); /* 114e:1969 cmp bx, 0x25 */
    TR(0x12e4c); if (BX < 0x25) goto L12e51; /* 114e:196c jb 0x12e51 */
    TR(0x12e4e); goto L130f6; /* 114e:196e jmp 0x130f6 */
L12e51:
    TR(0x12e51); /* 114e:1971 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12e56); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12e83; /* 114e:1976 jne 0x12e83 */
    TR(0x12e58); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1978 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12e5c); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:197c mov dh, byte ptr [si - 0x61c0] */
    TR(0x12e60); DH |= DH; /* 114e:1980 or dh, dh */
    TR(0x12e62); if ((uint8_t)DH != 0) goto L12e77; /* 114e:1982 jne 0x12e77 */
    TR(0x12e64); /* 114e:1984 cmp byte ptr [0xa0cf], 1 */
    TR(0x12e69); if (RB(DS_, 0xa0cf) == 0x1) goto L12e77; /* 114e:1989 je 0x12e77 */
    TR(0x12e6b); AX = 0xa8; /* 114e:198b mov ax, 0xa8 */
    TR(0x12e6e); BX = 0x64; /* 114e:198e mov bx, 0x64 */
    TR(0x12e71); DI = 0xa7ba; /* 114e:1991 mov di, 0xa7ba */
    TR(0x12e74); goto L130a3; /* 114e:1994 jmp 0x130a3 */
L12e77:
    TR(0x12e77); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1997 mov bx, word ptr [si - 0x61cb] */
    TR(0x12e7b); /* 114e:199b cmp bx, 0x24 */
    TR(0x12e7e); if (BX > 0x24) goto L12e83; /* 114e:199e ja 0x12e83 */
    TR(0x12e80); goto L130f6; /* 114e:19a0 jmp 0x130f6 */
L12e83:
    TR(0x12e83); SI = RW(DS_, 0x9e86); /* 114e:19a3 mov si, word ptr [0x9e86] */
    TR(0x12e87); /* 114e:19a7 cmp si, -1 */
    TR(0x12e8a); if (SI == 0xffff) goto L12ee0; /* 114e:19aa je 0x12ee0 */
    TR(0x12e8c); /* 114e:19ac cmp word ptr [si - 0x61ce], -1 */
    TR(0x12e91); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12ee0; /* 114e:19b1 je 0x12ee0 */
    TR(0x12e93); /* 114e:19b3 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12e98); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12eae; /* 114e:19b8 jne 0x12eae */
    TR(0x12e9a); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:19ba mov dl, byte ptr [si - 0x61cc] */
    TR(0x12e9e); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:19be mov dh, byte ptr [si - 0x61c0] */
    TR(0x12ea2); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:19c2 mov bx, word ptr [si - 0x61cb] */
    TR(0x12ea6); /* 114e:19c6 cmp bx, 0x25 */
    TR(0x12ea9); if (BX < 0x25) goto L12eae; /* 114e:19c9 jb 0x12eae */
    TR(0x12eab); goto L130f6; /* 114e:19cb jmp 0x130f6 */
L12eae:
    TR(0x12eae); /* 114e:19ce cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12eb3); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12ee0; /* 114e:19d3 jne 0x12ee0 */
    TR(0x12eb5); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:19d5 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12eb9); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:19d9 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12ebd); DH |= DH; /* 114e:19dd or dh, dh */
    TR(0x12ebf); if ((uint8_t)DH != 0) goto L12ed4; /* 114e:19df jne 0x12ed4 */
    TR(0x12ec1); /* 114e:19e1 cmp byte ptr [0xa0cf], 1 */
    TR(0x12ec6); if (RB(DS_, 0xa0cf) == 0x1) goto L12ed4; /* 114e:19e6 je 0x12ed4 */
    TR(0x12ec8); AX = 0xa8; /* 114e:19e8 mov ax, 0xa8 */
    TR(0x12ecb); BX = 0x64; /* 114e:19eb mov bx, 0x64 */
    TR(0x12ece); DI = 0xa7ba; /* 114e:19ee mov di, 0xa7ba */
    TR(0x12ed1); goto L130a3; /* 114e:19f1 jmp 0x130a3 */
L12ed4:
    TR(0x12ed4); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:19f4 mov bx, word ptr [si - 0x61cb] */
    TR(0x12ed8); /* 114e:19f8 cmp bx, 0x24 */
    TR(0x12edb); if (BX > 0x24) goto L12ee0; /* 114e:19fb ja 0x12ee0 */
    TR(0x12edd); goto L130f6; /* 114e:19fd jmp 0x130f6 */
L12ee0:
    TR(0x12ee0); SI = RW(DS_, 0x9e88); /* 114e:1a00 mov si, word ptr [0x9e88] */
    TR(0x12ee4); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1a04 cmp si, -1 */
    TR(0x12ee7); if (!ZF) goto L12eec; /* 114e:1a07 jne 0x12eec */
L12ee9:
    TR(0x12ee9); goto L132dc; /* 114e:1a09 jmp 0x132dc */
L12eec:
    TR(0x12eec); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1a0c cmp word ptr [si - 0x61ce], -1 */
    TR(0x12ef1); if (!ZF) goto L12ef6; /* 114e:1a11 jne 0x12ef6 */
    TR(0x12ef3); goto L132dc; /* 114e:1a13 jmp 0x132dc */
L12ef6:
    TR(0x12ef6); /* 114e:1a16 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x12efb); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L12f11; /* 114e:1a1b jne 0x12f11 */
    TR(0x12efd); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1a1d mov dl, byte ptr [si - 0x61cc] */
    TR(0x12f01); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1a21 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12f05); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1a25 mov bx, word ptr [si - 0x61cb] */
    TR(0x12f09); /* 114e:1a29 cmp bx, 0x25 */
    TR(0x12f0c); if (BX < 0x25) goto L12f11; /* 114e:1a2c jb 0x12f11 */
    TR(0x12f0e); goto L130f6; /* 114e:1a2e jmp 0x130f6 */
L12f11:
    TR(0x12f11); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:1a31 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12f16); if (ZF) goto L12f1b; /* 114e:1a36 je 0x12f1b */
    TR(0x12f18); goto L132dc; /* 114e:1a38 jmp 0x132dc */
L12f1b:
    TR(0x12f1b); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1a3b mov dl, byte ptr [si - 0x61cc] */
    TR(0x12f1f); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1a3f mov dh, byte ptr [si - 0x61c0] */
    TR(0x12f23); DH |= DH; /* 114e:1a43 or dh, dh */
    TR(0x12f25); if ((uint8_t)DH != 0) goto L12f3a; /* 114e:1a45 jne 0x12f3a */
    TR(0x12f27); /* 114e:1a47 cmp byte ptr [0xa0cf], 1 */
    TR(0x12f2c); if (RB(DS_, 0xa0cf) == 0x1) goto L12f3a; /* 114e:1a4c je 0x12f3a */
    TR(0x12f2e); AX = 0xa8; /* 114e:1a4e mov ax, 0xa8 */
    TR(0x12f31); BX = 0x64; /* 114e:1a51 mov bx, 0x64 */
    TR(0x12f34); DI = 0xa7ba; /* 114e:1a54 mov di, 0xa7ba */
    TR(0x12f37); goto L130a3; /* 114e:1a57 jmp 0x130a3 */
L12f3a:
    TR(0x12f3a); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1a5a mov bx, word ptr [si - 0x61cb] */
    TR(0x12f3e); { uint16_t a_ = BX, b_ = 0x24; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1a5e cmp bx, 0x24 */
    TR(0x12f41); if (CF || ZF) goto L12f46; /* 114e:1a61 jbe 0x12f46 */
    TR(0x12f43); goto L132dc; /* 114e:1a63 jmp 0x132dc */
L12f46:
    TR(0x12f46); goto L130f6; /* 114e:1a66 jmp 0x130f6 */
L12f49:
    TR(0x12f49); { uint16_t a_ = DI, b_ = 0x5; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1a69 cmp di, 5 */
    TR(0x12f4c); if (ZF) goto L12f51; /* 114e:1a6c je 0x12f51 */
    TR(0x12f4e); goto L132dc; /* 114e:1a6e jmp 0x132dc */
L12f51:
    TR(0x12f51); SI = RW(DS_, 0x9e82); /* 114e:1a71 mov si, word ptr [0x9e82] */
    TR(0x12f55); /* 114e:1a75 cmp si, -1 */
    TR(0x12f58); if (SI == 0xffff) goto L12fa5; /* 114e:1a78 je 0x12fa5 */
L12f5a:
    TR(0x12f5a); /* 114e:1a7a cmp word ptr [si - 0x61ce], -1 */
    TR(0x12f5f); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12fa5; /* 114e:1a7f je 0x12fa5 */
L12f61:
    TR(0x12f61); /* 114e:1a81 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12f66); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12f7c; /* 114e:1a86 jne 0x12f7c */
    TR(0x12f68); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1a88 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12f6c); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1a8c mov dh, byte ptr [si - 0x61c0] */
    TR(0x12f70); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1a90 mov bx, word ptr [si - 0x61cb] */
    TR(0x12f74); /* 114e:1a94 cmp bx, 0x1f */
    TR(0x12f77); if (BX < 0x1f) goto L12f7c; /* 114e:1a97 jb 0x12f7c */
    TR(0x12f79); goto L130f6; /* 114e:1a99 jmp 0x130f6 */
L12f7c:
    TR(0x12f7c); /* 114e:1a9c cmp byte ptr [si - 0x61c9], 3 */
    TR(0x12f81); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L12fa5; /* 114e:1aa1 jne 0x12fa5 */
    TR(0x12f83); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1aa3 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12f87); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1aa7 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12f8b); DH |= DH; /* 114e:1aab or dh, dh */
    TR(0x12f8d); if ((uint8_t)DH != 0) goto L12f99; /* 114e:1aad jne 0x12f99 */
    TR(0x12f8f); /* 114e:1aaf cmp byte ptr [0xa0cf], 1 */
    TR(0x12f94); if (RB(DS_, 0xa0cf) == 0x1) goto L12f99; /* 114e:1ab4 je 0x12f99 */
    TR(0x12f96); goto L1309a; /* 114e:1ab6 jmp 0x1309a */
L12f99:
    TR(0x12f99); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1ab9 mov bx, word ptr [si - 0x61cb] */
    TR(0x12f9d); /* 114e:1abd cmp bx, 0xc */
    TR(0x12fa0); if (BX > 0xc) goto L12fa5; /* 114e:1ac0 ja 0x12fa5 */
    TR(0x12fa2); goto L130f6; /* 114e:1ac2 jmp 0x130f6 */
L12fa5:
    TR(0x12fa5); SI = RW(DS_, 0x9e84); /* 114e:1ac5 mov si, word ptr [0x9e84] */
    TR(0x12fa9); /* 114e:1ac9 cmp si, -1 */
    TR(0x12fac); if (SI == 0xffff) goto L12ff9; /* 114e:1acc je 0x12ff9 */
L12fae:
    TR(0x12fae); /* 114e:1ace cmp word ptr [si - 0x61ce], -1 */
    TR(0x12fb3); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L12ff9; /* 114e:1ad3 je 0x12ff9 */
L12fb5:
    TR(0x12fb5); /* 114e:1ad5 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x12fba); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L12fd0; /* 114e:1ada jne 0x12fd0 */
    TR(0x12fbc); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1adc mov dl, byte ptr [si - 0x61cc] */
    TR(0x12fc0); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1ae0 mov dh, byte ptr [si - 0x61c0] */
    TR(0x12fc4); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1ae4 mov bx, word ptr [si - 0x61cb] */
    TR(0x12fc8); /* 114e:1ae8 cmp bx, 0x1f */
    TR(0x12fcb); if (BX < 0x1f) goto L12fd0; /* 114e:1aeb jb 0x12fd0 */
    TR(0x12fcd); goto L130f6; /* 114e:1aed jmp 0x130f6 */
L12fd0:
    TR(0x12fd0); /* 114e:1af0 cmp byte ptr [si - 0x61c9], 3 */
    TR(0x12fd5); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L12ff9; /* 114e:1af5 jne 0x12ff9 */
L12fd7:
    TR(0x12fd7); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1af7 mov dl, byte ptr [si - 0x61cc] */
    TR(0x12fdb); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1afb mov dh, byte ptr [si - 0x61c0] */
    TR(0x12fdf); DH |= DH; /* 114e:1aff or dh, dh */
    TR(0x12fe1); if ((uint8_t)DH != 0) goto L12fed; /* 114e:1b01 jne 0x12fed */
L12fe3:
    TR(0x12fe3); /* 114e:1b03 cmp byte ptr [0xa0cf], 1 */
    TR(0x12fe8); if (RB(DS_, 0xa0cf) == 0x1) goto L12fed; /* 114e:1b08 je 0x12fed */
L12fea:
    TR(0x12fea); goto L1309a; /* 114e:1b0a jmp 0x1309a */
L12fed:
    TR(0x12fed); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1b0d mov bx, word ptr [si - 0x61cb] */
    TR(0x12ff1); /* 114e:1b11 cmp bx, 0xc */
    TR(0x12ff4); if (BX > 0xc) goto L12ff9; /* 114e:1b14 ja 0x12ff9 */
L12ff6:
    TR(0x12ff6); goto L130f6; /* 114e:1b16 jmp 0x130f6 */
L12ff9:
    TR(0x12ff9); SI = RW(DS_, 0x9e86); /* 114e:1b19 mov si, word ptr [0x9e86] */
    TR(0x12ffd); /* 114e:1b1d cmp si, -1 */
    TR(0x13000); if (SI == 0xffff) goto L1304d; /* 114e:1b20 je 0x1304d */
L13002:
    TR(0x13002); /* 114e:1b22 cmp word ptr [si - 0x61ce], -1 */
    TR(0x13007); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L1304d; /* 114e:1b27 je 0x1304d */
L13009:
    TR(0x13009); /* 114e:1b29 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x1300e); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L13024; /* 114e:1b2e jne 0x13024 */
L13010:
    TR(0x13010); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1b30 mov dl, byte ptr [si - 0x61cc] */
    TR(0x13014); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1b34 mov dh, byte ptr [si - 0x61c0] */
    TR(0x13018); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1b38 mov bx, word ptr [si - 0x61cb] */
    TR(0x1301c); /* 114e:1b3c cmp bx, 0x1f */
    TR(0x1301f); if (BX < 0x1f) goto L13024; /* 114e:1b3f jb 0x13024 */
L13021:
    TR(0x13021); goto L130f6; /* 114e:1b41 jmp 0x130f6 */
L13024:
    TR(0x13024); /* 114e:1b44 cmp byte ptr [si - 0x61c9], 3 */
    TR(0x13029); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x3) goto L1304d; /* 114e:1b49 jne 0x1304d */
L1302b:
    TR(0x1302b); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1b4b mov dl, byte ptr [si - 0x61cc] */
    TR(0x1302f); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1b4f mov dh, byte ptr [si - 0x61c0] */
    TR(0x13033); DH |= DH; /* 114e:1b53 or dh, dh */
    TR(0x13035); if ((uint8_t)DH != 0) goto L13041; /* 114e:1b55 jne 0x13041 */
L13037:
    TR(0x13037); /* 114e:1b57 cmp byte ptr [0xa0cf], 1 */
    TR(0x1303c); if (RB(DS_, 0xa0cf) == 0x1) goto L13041; /* 114e:1b5c je 0x13041 */
L1303e:
    TR(0x1303e); goto L1309a; /* 114e:1b5e jmp 0x1309a */
L13041:
    TR(0x13041); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1b61 mov bx, word ptr [si - 0x61cb] */
    TR(0x13045); /* 114e:1b65 cmp bx, 0xc */
    TR(0x13048); if (BX > 0xc) goto L1304d; /* 114e:1b68 ja 0x1304d */
    TR(0x1304a); goto L130f6; /* 114e:1b6a jmp 0x130f6 */
L1304d:
    TR(0x1304d); SI = RW(DS_, 0x9e88); /* 114e:1b6d mov si, word ptr [0x9e88] */
    TR(0x13051); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1b71 cmp si, -1 */
    TR(0x13054); if (!ZF) goto L13059; /* 114e:1b74 jne 0x13059 */
    TR(0x13056); goto L132dc; /* 114e:1b76 jmp 0x132dc */
L13059:
    TR(0x13059); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1b79 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1305e); if (!ZF) goto L13063; /* 114e:1b7e jne 0x13063 */
    TR(0x13060); goto L132dc; /* 114e:1b80 jmp 0x132dc */
L13063:
    TR(0x13063); /* 114e:1b83 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x13068); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L1307d; /* 114e:1b88 jne 0x1307d */
    TR(0x1306a); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1b8a mov dl, byte ptr [si - 0x61cc] */
    TR(0x1306e); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1b8e mov dh, byte ptr [si - 0x61c0] */
    TR(0x13072); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1b92 mov bx, word ptr [si - 0x61cb] */
    TR(0x13076); /* 114e:1b96 cmp bx, 0x1f */
    TR(0x13079); if (BX < 0x1f) goto L1307d; /* 114e:1b99 jb 0x1307d */
    TR(0x1307b); goto L130f6; /* 114e:1b9b jmp 0x130f6 */
L1307d:
    TR(0x1307d); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:1b9d cmp byte ptr [si - 0x61c9], 3 */
    TR(0x13082); if (ZF) goto L13087; /* 114e:1ba2 je 0x13087 */
L13084:
    TR(0x13084); goto L132dc; /* 114e:1ba4 jmp 0x132dc */
L13087:
    TR(0x13087); DL = RB(DS_, (uint16_t)(SI + 0x9e34)); /* 114e:1ba7 mov dl, byte ptr [si - 0x61cc] */
    TR(0x1308b); DH = RB(DS_, (uint16_t)(SI + 0x9e40)); /* 114e:1bab mov dh, byte ptr [si - 0x61c0] */
    TR(0x1308f); DH |= DH; /* 114e:1baf or dh, dh */
    TR(0x13091); if ((uint8_t)DH != 0) goto L130e6; /* 114e:1bb1 jne 0x130e6 */
    TR(0x13093); /* 114e:1bb3 cmp byte ptr [0xa0cf], 1 */
    TR(0x13098); if (RB(DS_, 0xa0cf) == 0x1) goto L130e6; /* 114e:1bb8 je 0x130e6 */
L1309a:
    TR(0x1309a); AX = 0x20; /* 114e:1bba mov ax, 0x20 */
    TR(0x1309d); BX = 0x8c; /* 114e:1bbd mov bx, 0x8c */
    TR(0x130a0); DI = 0xa7b2; /* 114e:1bc0 mov di, 0xa7b2 */
L130a3:
    TR(0x130a3); WB(DS_, 0x9d9a, 0x0); /* 114e:1bc3 mov byte ptr [0x9d9a], 0 */
    TR(0x130a8); WB(DS_, 0xa0cf, 0x0); /* 114e:1bc8 mov byte ptr [0xa0cf], 0 */
    TR(0x130ad); WB(DS_, 0xa0d0, 0x0); /* 114e:1bcd mov byte ptr [0xa0d0], 0 */
    TR(0x130b2); WW(DS_, 0xa0d7, SI); /* 114e:1bd2 mov word ptr [0xa0d7], si */
    TR(0x130b6); CL = RB(DS_, (uint16_t)(SI + 0x9e42)); /* 114e:1bd6 mov cl, byte ptr [si - 0x61be] */
    TR(0x130ba); SI = 0x38; /* 114e:1bda mov si, 0x38 */
    TR(0x130bd); BX += 0x1c; /* 114e:1bdd add bx, 0x1c */
    TR(0x130c0); WW(DS_, (uint16_t)(SI + 0x9d5c), AX); /* 114e:1be0 mov word ptr [si - 0x62a4], ax */
    TR(0x130c4); WW(DS_, (uint16_t)(SI + 0x9d5e), BX); /* 114e:1be4 mov word ptr [si - 0x62a2], bx */
    TR(0x130c8); AL = CL; /* 114e:1be8 mov al, cl */
    TR(0x130ca); PUSH(0x1bed); goto L11b43; /* 114e:1bea call 0x11b43 */
L130cd:
    TR(0x130cd); WB(DS_, 0xa738, AL); /* 114e:1bed mov byte ptr [0xa738], al */
    TR(0x130d0); WB(DS_, 0xa739, AH); /* 114e:1bf0 mov byte ptr [0xa739], ah */
    TR(0x130d4); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:1bf4 mov byte ptr [si - 0x62a6], 1 */
    TR(0x130d9); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:1bf9 mov byte ptr [si - 0x62a5], 1 */
    TR(0x130de); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:1bfe mov byte ptr [si - 0x629c], 0xff */
    TR(0x130e3); goto L132dc; /* 114e:1c03 jmp 0x132dc */
L130e6:
    TR(0x130e6); BX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1c06 mov bx, word ptr [si - 0x61cb] */
    TR(0x130ea); { uint16_t a_ = BX, b_ = 0xc; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1c0a cmp bx, 0xc */
    TR(0x130ed); CL = RB(DS_, (uint16_t)(SI + 0x9e42)); /* 114e:1c0d mov cl, byte ptr [si - 0x61be] */
    TR(0x130f1); if (CF || ZF) goto L130f6; /* 114e:1c11 jbe 0x130f6 */
    TR(0x130f3); goto L132dc; /* 114e:1c13 jmp 0x132dc */
L130f6:
    TR(0x130f6); WB(DS_, 0x9d9a, BL); /* 114e:1c16 mov byte ptr [0x9d9a], bl */
    TR(0x130fa); WW(DS_, 0xa0d7, SI); /* 114e:1c1a mov word ptr [0xa0d7], si */
    TR(0x130fe); DI <<= 1; /* 114e:1c1e shl di, 1 */
    TR(0x13100); DI = RW(DS_, (uint16_t)(DI + 0x9a98)); /* 114e:1c20 mov di, word ptr [di - 0x6568] */
    TR(0x13104); PUSH(SI); /* 114e:1c24 push si */
    TR(0x13105); BX <<= 1; /* 114e:1c25 shl bx, 1 */
    TR(0x13107); BX <<= 1; /* 114e:1c27 shl bx, 1 */
    TR(0x13109); BX <<= 1; /* 114e:1c29 shl bx, 1 */
    TR(0x1310b); SI = 0x38; /* 114e:1c2b mov si, 0x38 */
    TR(0x1310e); AX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:1c2e mov ax, word ptr [bx + di] */
    TR(0x13110); WW(DS_, 0x9bda, AX); /* 114e:1c30 mov word ptr [0x9bda], ax */
    TR(0x13113); AX = RW(DS_, (uint16_t)(BX + DI + 0x2)); /* 114e:1c33 mov ax, word ptr [bx + di + 2] */
    TR(0x13116); WW(DS_, 0x9bdc, AX); /* 114e:1c36 mov word ptr [0x9bdc], ax */
    TR(0x13119); SI = POP(); /* 114e:1c39 pop si */
    TR(0x1311a); AL = RB(DS_, (uint16_t)(SI + 0x9e37)); /* 114e:1c3a mov al, byte ptr [si - 0x61c9] */
    TR(0x1311e); SI = 0x38; /* 114e:1c3e mov si, 0x38 */
    TR(0x13121); AL |= AL; /* 114e:1c41 or al, al */
    TR(0x13123); if ((uint8_t)AL == 0) goto L13135; /* 114e:1c43 je 0x13135 */
L13125:
    TR(0x13125); /* 114e:1c45 cmp al, 3 */
    TR(0x13127); if (AL == 0x3) goto L13135; /* 114e:1c47 je 0x13135 */
L13129:
    TR(0x13129); DI = 0xa7d2; /* 114e:1c49 mov di, 0xa7d2 */
    TR(0x1312c); DL |= DL; /* 114e:1c4c or dl, dl */
    TR(0x1312e); if ((uint8_t)DL != 0) goto L1313f; /* 114e:1c4e jne 0x1313f */
L13130:
    TR(0x13130); DI = 0xa7e2; /* 114e:1c50 mov di, 0xa7e2 */
    TR(0x13133); goto L1313f; /* 114e:1c53 jmp 0x1313f */
L13135:
    TR(0x13135); DI = 0xa7e2; /* 114e:1c55 mov di, 0xa7e2 */
    TR(0x13138); DL |= DL; /* 114e:1c58 or dl, dl */
    TR(0x1313a); if ((uint8_t)DL != 0) goto L1313f; /* 114e:1c5a jne 0x1313f */
    TR(0x1313c); DI = 0xa7d2; /* 114e:1c5c mov di, 0xa7d2 */
L1313f:
    TR(0x1313f); SI = RW(DS_, 0xa0d7); /* 114e:1c5f mov si, word ptr [0xa0d7] */
    TR(0x13143); AL = RB(DS_, (uint16_t)(SI + 0x9e42)); /* 114e:1c63 mov al, byte ptr [si - 0x61be] */
    TR(0x13147); SI = 0x38; /* 114e:1c67 mov si, 0x38 */
    TR(0x1314a); WW(DS_, 0xa0d3, DI); /* 114e:1c6a mov word ptr [0xa0d3], di */
    TR(0x1314e); /* 114e:1c6e test byte ptr [0xa0cf], 1 */
    TR(0x13153); if ((uint8_t)(RB(DS_, 0xa0cf) & 0x1) != 0) goto L13162; /* 114e:1c73 jne 0x13162 */
L13155:
    TR(0x13155); /* 114e:1c75 test byte ptr [0xa06f], 1 */
    TR(0x1315a); if ((uint8_t)(RB(DS_, 0xa06f) & 0x1) == 0) goto L1315f; /* 114e:1c7a je 0x1315f */
L1315c:
    TR(0x1315c); goto L131ea; /* 114e:1c7c jmp 0x131ea */
L1315f:
    TR(0x1315f); goto L13232; /* 114e:1c7f jmp 0x13232 */
L13162:
    TR(0x13162); BX = RW(DS_, 0x9bda); /* 114e:1c82 mov bx, word ptr [0x9bda] */
    TR(0x13166); WW(DS_, (uint16_t)(SI + 0x9d5c), BX); /* 114e:1c86 mov word ptr [si - 0x62a4], bx */
    TR(0x1316a); BX = RW(DS_, 0x9bdc); /* 114e:1c8a mov bx, word ptr [0x9bdc] */
    TR(0x1316e); WW(DS_, (uint16_t)(SI + 0x9d5e), BX); /* 114e:1c8e mov word ptr [si - 0x62a2], bx */
    TR(0x13172); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:1c92 mov bx, word ptr [si - 0x62a8] */
    TR(0x13176); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:1c96 mov di, word ptr [si - 0x62ae] */
    TR(0x1317a); BX <<= 1; /* 114e:1c9a shl bx, 1 */
    TR(0x1317c); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:1c9c mov bx, word ptr [bx + di] */
    TR(0x1317e); BX |= BX; /* 114e:1c9e or bx, bx */
    TR(0x13180); if ((uint16_t)BX == 0) goto L1318c; /* 114e:1ca0 je 0x1318c */
L13182:
    TR(0x13182); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:1ca2 inc word ptr [si - 0x62a8] */
    TR(0x13186); PUSH(0x1ca9); goto L14425; /* 114e:1ca6 call 0x14425 */
L13189:
    TR(0x13189); goto L132dc; /* 114e:1ca9 jmp 0x132dc */
L1318c:
    TR(0x1318c); WB(DS_, 0xa0d0, 0x1); /* 114e:1cac mov byte ptr [0xa0d0], 1 */
    TR(0x13191); /* 114e:1cb1 cmp byte ptr [si - 0x62a6], 1 */
    TR(0x13196); if (RB(DS_, (uint16_t)(SI + 0x9d5a)) > 0x1) goto L131c4; /* 114e:1cb6 ja 0x131c4 */
L13198:
    TR(0x13198); /* 114e:1cb8 test byte ptr [0xa06f], 1 */
    TR(0x1319d); if ((uint8_t)(RB(DS_, 0xa06f) & 0x1) != 0) goto L131e1; /* 114e:1cbd jne 0x131e1 */
L1319f:
    TR(0x1319f); WB(DS_, 0xa0cf, 0x0); /* 114e:1cbf mov byte ptr [0xa0cf], 0 */
    TR(0x131a4); WB(DS_, 0xa0d0, 0x0); /* 114e:1cc4 mov byte ptr [0xa0d0], 0 */
    TR(0x131a9); WB(DS_, 0x9e40, 0x1); /* 114e:1cc9 mov byte ptr [0x9e40], 1 */
    TR(0x131ae); WB(DS_, 0x9e54, 0x1); /* 114e:1cce mov byte ptr [0x9e54], 1 */
    TR(0x131b3); WB(DS_, 0x9e68, 0x1); /* 114e:1cd3 mov byte ptr [0x9e68], 1 */
    TR(0x131b8); WB(DS_, 0x9e7c, 0x1); /* 114e:1cd8 mov byte ptr [0x9e7c], 1 */
    TR(0x131bd); DI = RW(DS_, 0xa0d3); /* 114e:1cdd mov di, word ptr [0xa0d3] */
    TR(0x131c1); goto L13232; /* 114e:1ce1 jmp 0x13232 */
L131c4:
    TR(0x131c4); WB(DS_, 0xa0d0, 0x0); /* 114e:1ce4 mov byte ptr [0xa0d0], 0 */
    TR(0x131c9); WB(DS_, 0x9e40, 0x1); /* 114e:1ce9 mov byte ptr [0x9e40], 1 */
    TR(0x131ce); WB(DS_, 0x9e54, 0x1); /* 114e:1cee mov byte ptr [0x9e54], 1 */
    TR(0x131d3); WB(DS_, 0x9e68, 0x1); /* 114e:1cf3 mov byte ptr [0x9e68], 1 */
    TR(0x131d8); WB(DS_, 0x9e7c, 0x1); /* 114e:1cf8 mov byte ptr [0x9e7c], 1 */
    TR(0x131dd); WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x9d5a)) - 1)); /* 114e:1cfd dec byte ptr [si - 0x62a6] */
L131e1:
    TR(0x131e1); BX = RW(DS_, (uint16_t)(DI + 0x2)); /* 114e:1d01 mov bx, word ptr [di + 2] */
    TR(0x131e4); PUSH(0x1d07); goto L14425; /* 114e:1d04 call 0x14425 */
L131e7:
    TR(0x131e7); goto L132dc; /* 114e:1d07 jmp 0x132dc */
L131ea:
    TR(0x131ea); PUSH(0x1d0d); goto L132de; /* 114e:1d0a call 0x132de */
L131ed:
    TR(0x131ed); if (!CF) goto L131f1; /* 114e:1d0d jae 0x131f1 */
L131ef:
    TR(0x131ef); goto L13232; /* 114e:1d0f jmp 0x13232 */
L131f1:
    TR(0x131f1); WB(DS_, 0xa0cf, 0x1); /* 114e:1d11 mov byte ptr [0xa0cf], 1 */
    TR(0x131f6); PUSH(AX); /* 114e:1d16 push ax */
    TR(0x131f7); AX = 0xa78a; /* 114e:1d17 mov ax, 0xa78a */
    TR(0x131fa); /* 114e:1d1a cmp di, 0xa7e2 */
    TR(0x131fe); if (DI == 0xa7e2) goto L13203; /* 114e:1d1e je 0x13203 */
    TR(0x13200); AX = 0xa782; /* 114e:1d20 mov ax, 0xa782 */
L13203:
    TR(0x13203); DI = AX; /* 114e:1d23 mov di, ax */
    TR(0x13205); AX = POP(); /* 114e:1d25 pop ax */
    TR(0x13206); PUSH(0x1d29); goto L11b43; /* 114e:1d26 call 0x11b43 */
L13209:
    TR(0x13209); WB(DS_, 0xa738, AL); /* 114e:1d29 mov byte ptr [0xa738], al */
    TR(0x1320c); WB(DS_, 0xa739, AH); /* 114e:1d2c mov byte ptr [0xa739], ah */
    TR(0x13210); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:1d30 mov byte ptr [si - 0x62a6], 1 */
    TR(0x13215); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:1d35 mov byte ptr [si - 0x62a5], 1 */
    TR(0x1321a); AL = RB(DS_, 0xa0d9); /* 114e:1d3a mov al, byte ptr [0xa0d9] */
    TR(0x1321d); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:1d3d mov byte ptr [si - 0x62a6], al */
    TR(0x13221); AX = RW(DS_, 0x9bda); /* 114e:1d41 mov ax, word ptr [0x9bda] */
    TR(0x13224); WW(DS_, (uint16_t)(SI + 0x9d5c), AX); /* 114e:1d44 mov word ptr [si - 0x62a4], ax */
    TR(0x13228); AX = RW(DS_, 0x9bdc); /* 114e:1d48 mov ax, word ptr [0x9bdc] */
    TR(0x1322b); WW(DS_, (uint16_t)(SI + 0x9d5e), AX); /* 114e:1d4b mov word ptr [si - 0x62a2], ax */
    TR(0x1322f); goto L132dc; /* 114e:1d4f jmp 0x132dc */
L13232:
    TR(0x13232); BX = RW(DS_, 0x9bda); /* 114e:1d52 mov bx, word ptr [0x9bda] */
    TR(0x13236); WW(DS_, (uint16_t)(SI + 0x9d5c), BX); /* 114e:1d56 mov word ptr [si - 0x62a4], bx */
    TR(0x1323a); BX = RW(DS_, 0x9bdc); /* 114e:1d5a mov bx, word ptr [0x9bdc] */
    TR(0x1323e); WW(DS_, (uint16_t)(SI + 0x9d5e), BX); /* 114e:1d5e mov word ptr [si - 0x62a2], bx */
    TR(0x13242); PUSH(DI); /* 114e:1d62 push di */
    TR(0x13243); WB(DS_, (uint16_t)(SI + 0x9d89), AL); /* 114e:1d63 mov byte ptr [si - 0x6277], al */
    TR(0x13247); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:1d67 cwde  */
    TR(0x13248); AX <<= 1; /* 114e:1d68 shl ax, 1 */
    TR(0x1324a); DI = AX; /* 114e:1d6a mov di, ax */
    TR(0x1324c); DI = RW(DS_, (uint16_t)(DI + 0xacf6)); /* 114e:1d6c mov di, word ptr [di - 0x530a] */
    TR(0x13250); AL = RB(DS_, DI); /* 114e:1d70 mov al, byte ptr [di] */
    TR(0x13252); WB(DS_, (uint16_t)(SI + 0x9d81), AL); /* 114e:1d72 mov byte ptr [si - 0x627f], al */
    TR(0x13256); AL = RB(DS_, (uint16_t)(DI + 0x1)); /* 114e:1d76 mov al, byte ptr [di + 1] */
    TR(0x13259); WB(DS_, (uint16_t)(SI + 0x9d82), AL); /* 114e:1d79 mov byte ptr [si - 0x627e], al */
    TR(0x1325d); AL = RB(DS_, (uint16_t)(DI + 0x2)); /* 114e:1d7d mov al, byte ptr [di + 2] */
    TR(0x13260); WB(DS_, (uint16_t)(SI + 0x9d83), AL); /* 114e:1d80 mov byte ptr [si - 0x627d], al */
    TR(0x13264); AL = RB(DS_, (uint16_t)(DI + 0x3)); /* 114e:1d84 mov al, byte ptr [di + 3] */
    TR(0x13267); WB(DS_, (uint16_t)(SI + 0x9d84), AL); /* 114e:1d87 mov byte ptr [si - 0x627c], al */
    TR(0x1326b); AL = RB(DS_, (uint16_t)(DI + 0x4)); /* 114e:1d8b mov al, byte ptr [di + 4] */
    TR(0x1326e); WB(DS_, (uint16_t)(SI + 0x9d85), AL); /* 114e:1d8e mov byte ptr [si - 0x627b], al */
    TR(0x13272); AL = RB(DS_, (uint16_t)(DI + 0x5)); /* 114e:1d92 mov al, byte ptr [di + 5] */
    TR(0x13275); WB(DS_, (uint16_t)(SI + 0x9d86), AL); /* 114e:1d95 mov byte ptr [si - 0x627a], al */
    TR(0x13279); DI += 0x6; /* 114e:1d99 add di, 6 */
    TR(0x1327c); WW(DS_, (uint16_t)(SI + 0x9d87), DI); /* 114e:1d9c mov word ptr [si - 0x6279], di */
    TR(0x13280); BL = 0x0; /* 114e:1da0 mov bl, 0 */
    TR(0x13282); BH = RB(DS_, (uint16_t)(SI + 0x9d81)); /* 114e:1da2 mov bh, byte ptr [si - 0x627f] */
    TR(0x13286); WB(DS_, 0xa738, BL); /* 114e:1da6 mov byte ptr [0xa738], bl */
    TR(0x1328a); WB(DS_, 0xa739, BH); /* 114e:1daa mov byte ptr [0xa739], bh */
    TR(0x1328e); BL <<= 1; /* 114e:1dae shl bl, 1 */
    TR(0x13290); BH <<= 1; /* 114e:1db0 shl bh, 1 */
    TR(0x13292); BH <<= 1; /* 114e:1db2 shl bh, 1 */
    TR(0x13294); BL += BH; /* 114e:1db4 add bl, bh */
    TR(0x13296); BH = 0; /* 114e:1db6 xor bh, bh */
    TR(0x13298); DI = POP(); /* 114e:1db8 pop di */
    TR(0x13299); DI = RW(DS_, (uint16_t)(BX + DI)); /* 114e:1db9 mov di, word ptr [bx + di] */
    TR(0x1329b); WW(DS_, (uint16_t)(SI + 0x9d52), DI); /* 114e:1dbb mov word ptr [si - 0x62ae], di */
    TR(0x1329f); PUSH(ES_); /* 114e:1dbf push es */
    TR(0x132a0); ES_ = RW(CS_, 0x6); /* 114e:1dc0 mov es, word ptr cs:[6] */
    TR(0x132a5); BL = RB(DS_, 0x9d9a); /* 114e:1dc5 mov bl, byte ptr [0x9d9a] */
    TR(0x132a9); BH = 0; /* 114e:1dc9 xor bh, bh */
    TR(0x132ab); BX &= 0x3; /* 114e:1dcb and bx, 3 */
    TR(0x132ae); BX <<= 1; /* 114e:1dce shl bx, 1 */
    TR(0x132b0); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:1dd0 mov word ptr [si - 0x62a8], 1 */
    TR(0x132b6); DI = RW(DS_, (uint16_t)(BX + DI)); /* 114e:1dd6 mov di, word ptr [bx + di] */
    TR(0x132b8); { uint16_t a_ = DI; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DI = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:1dd8 shl di, 1 */
    TR(0x132ba); DI = RW(ES_, DI); /* 114e:1dda mov di, word ptr es:[di] */
    TR(0x132bd); WW(DS_, (uint16_t)(SI + 0x9d54), DI); /* 114e:1ddd mov word ptr [si - 0x62ac], di */
    TR(0x132c1); AX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:1de1 mov ax, word ptr es:[di + 2] */
    TR(0x132c5); WB(DS_, (uint16_t)(SI + 0x9d60), AL); /* 114e:1de5 mov byte ptr [si - 0x62a0], al */
    TR(0x132c9); WB(DS_, (uint16_t)(SI + 0x9d61), AH); /* 114e:1de9 mov byte ptr [si - 0x629f], ah */
    TR(0x132cd); ES_ = POP(); /* 114e:1ded pop es */
    TR(0x132ce); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:1dee mov byte ptr [si - 0x62a6], 1 */
    TR(0x132d3); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:1df3 mov byte ptr [si - 0x62a5], 1 */
    TR(0x132d8); WB(DS_, (uint16_t)(SI + 0x9d64), DL); /* 114e:1df8 mov byte ptr [si - 0x629c], dl */
L132dc:
    TR(0x132dc); CX = POP(); /* 114e:1dfc pop cx */
    TR(0x132dd); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:1dfd ret  */

/* ---- f_114e_1dfe */
L132de:
    TR(0x132de); PUSH(SI); /* 114e:1dfe push si */
    TR(0x132df); PUSH(AX); /* 114e:1dff push ax */
    TR(0x132e0); PUSH(BX); /* 114e:1e00 push bx */
    TR(0x132e1); SI = RW(DS_, 0xa0d7); /* 114e:1e01 mov si, word ptr [0xa0d7] */
    TR(0x132e5); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e05 cmp si, -1 */
    TR(0x132e8); if (ZF) goto L1332d; /* 114e:1e08 je 0x1332d */
L132ea:
    TR(0x132ea); AX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:1e0a mov ax, word ptr [si - 0x61cb] */
    TR(0x132ee); /* 114e:1e0e cmp byte ptr [si - 0x61cc], 0 */
    TR(0x132f3); if (RB(DS_, (uint16_t)(SI + 0x9e34)) == 0x0) goto L13314; /* 114e:1e13 je 0x13314 */
L132f5:
    TR(0x132f5); { uint16_t a_ = AX, b_ = 0x2e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e15 cmp ax, 0x2e */
    TR(0x132f8); if (!CF && !ZF) goto L1332d; /* 114e:1e18 ja 0x1332d */
L132fa:
    TR(0x132fa); { uint16_t a_ = AX, b_ = 0x28; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e1a cmp ax, 0x28 */
    TR(0x132fd); if (CF) goto L1332d; /* 114e:1e1d jb 0x1332d */
    TR(0x132ff); WB(DS_, 0xa0d9, 0x4); /* 114e:1e1f mov byte ptr [0xa0d9], 4 */
    TR(0x13304); { uint16_t a_ = AX, b_ = 0x2c; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e24 cmp ax, 0x2c */
    TR(0x13307); if (CF || ZF) goto L13330; /* 114e:1e27 jbe 0x13330 */
    TR(0x13309); BX = 0x30; /* 114e:1e29 mov bx, 0x30 */
    TR(0x1330c); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e2c sub bx, ax */
    TR(0x1330e); WB(DS_, 0xa0d9, BL); /* 114e:1e2e mov byte ptr [0xa0d9], bl */
    TR(0x13312); goto L13330; /* 114e:1e32 jmp 0x13330 */
L13314:
    TR(0x13314); { uint16_t a_ = AX, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e34 cmp ax, 2 */
    TR(0x13317); if (CF) goto L1332d; /* 114e:1e37 jb 0x1332d */
L13319:
    TR(0x13319); { uint16_t a_ = AX, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e39 cmp ax, 8 */
    TR(0x1331c); if (!CF && !ZF) goto L1332d; /* 114e:1e3c ja 0x1332d */
L1331e:
    TR(0x1331e); WB(DS_, 0xa0d9, 0x4); /* 114e:1e3e mov byte ptr [0xa0d9], 4 */
    TR(0x13323); { uint16_t a_ = AX, b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:1e43 cmp ax, 4 */
    TR(0x13326); if (!CF && !ZF) goto L13330; /* 114e:1e46 ja 0x13330 */
L13328:
    TR(0x13328); WB(DS_, 0xa0d9, AL); /* 114e:1e48 mov byte ptr [0xa0d9], al */
    TR(0x1332b); goto L13330; /* 114e:1e4b jmp 0x13330 */
L1332d:
    TR(0x1332d); CF = 1; /* 114e:1e4d stc  */
    TR(0x1332e); goto L13331; /* 114e:1e4e jmp 0x13331 */
L13330:
    TR(0x13330); CF = 0; /* 114e:1e50 clc  */
L13331:
    TR(0x13331); BX = POP(); /* 114e:1e51 pop bx */
    TR(0x13332); AX = POP(); /* 114e:1e52 pop ax */
    TR(0x13333); SI = POP(); /* 114e:1e53 pop si */
    TR(0x13334); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:1e54 ret  */

/* ---- f_114e_1e55 */
L13335:
    TR(0x13335); { uint8_t a_ = RB(DS_, 0xa0c9), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:1e55 test byte ptr [0xa0c9], 1 */
    TR(0x1333a); if (ZF) goto L1333d; /* 114e:1e5a je 0x1333d */
L1333c:
    TR(0x1333c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:1e5c ret  */
L1333d:
    TR(0x1333d); /* 114e:1e5d test byte ptr [0xa99a], 1 */
    TR(0x13342); if ((uint8_t)(RB(DS_, 0xa99a) & 0x1) == 0) goto L13347; /* 114e:1e62 je 0x13347 */
L13344:
    TR(0x13344); goto L1354e; /* 114e:1e64 jmp 0x1354e */
L13347:
    TR(0x13347); /* 114e:1e67 cmp word ptr [0xa07a], 5 */
    TR(0x1334c); if (RW(DS_, 0xa07a) <= 0x5) goto L13351; /* 114e:1e6c jbe 0x13351 */
    TR(0x1334e); goto L13654; /* 114e:1e6e jmp 0x13654 */
L13351:
    TR(0x13351); /* 114e:1e71 test byte ptr [0xa0d1], 1 */
    TR(0x13356); if ((uint8_t)(RB(DS_, 0xa0d1) & 0x1) == 0) goto L1335b; /* 114e:1e76 je 0x1335b */
    TR(0x13358); goto L134f4; /* 114e:1e78 jmp 0x134f4 */
L1335b:
    TR(0x1335b); SI = RW(DS_, 0xa0a6); /* 114e:1e7b mov si, word ptr [0xa0a6] */
    TR(0x1335f); /* 114e:1e7f cmp word ptr [si - 0x5f58], 1 */
    TR(0x13364); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L13399; /* 114e:1e84 jne 0x13399 */
L13366:
    TR(0x13366); SI = 0x0; /* 114e:1e86 mov si, 0 */
    TR(0x13369); AL = RB(DS_, (uint16_t)(SI + 0x9d84)); /* 114e:1e89 mov al, byte ptr [si - 0x627c] */
    TR(0x1336d); WB(DS_, 0xa0b7, (uint8_t)(RB(DS_, 0xa0b7) + AL)); /* 114e:1e8d add byte ptr [0xa0b7], al */
    TR(0x13371); /* 114e:1e91 cmp byte ptr [0xa0b7], 0x64 */
    TR(0x13376); if (RB(DS_, 0xa0b7) >= 0x64) goto L1337b; /* 114e:1e96 jae 0x1337b */
L13378:
    TR(0x13378); goto L13654; /* 114e:1e98 jmp 0x13654 */
L1337b:
    TR(0x1337b); WB(DS_, 0xa0b7, (uint8_t)(RB(DS_, 0xa0b7) - 0x64)); /* 114e:1e9b sub byte ptr [0xa0b7], 0x64 */
    TR(0x13380); PUSH(0x1ea3); goto L13e4b; /* 114e:1ea0 call 0x13e4b */
L13383:
    TR(0x13383); if (!CF) goto L1338b; /* 114e:1ea3 jae 0x1338b */
    TR(0x13385); PUSH(0x1ea8); goto L13e76; /* 114e:1ea5 call 0x13e76 */
L13388:
    TR(0x13388); goto L133ad; /* 114e:1ea8 jmp 0x133ad */
L1338b:
    TR(0x1338b); PUSH(0x1eae); goto L140df; /* 114e:1eab call 0x140df */
L1338e:
    TR(0x1338e); if (!CF) goto L13393; /* 114e:1eae jae 0x13393 */
L13390:
    TR(0x13390); goto L134af; /* 114e:1eb0 jmp 0x134af */
L13393:
    TR(0x13393); PUSH(0x1eb6); goto L13ed2; /* 114e:1eb3 call 0x13ed2 */
L13396:
    TR(0x13396); goto L133ad; /* 114e:1eb6 jmp 0x133ad */
L13399:
    TR(0x13399); /* 114e:1eb9 test byte ptr [0xa068], 1 */
    TR(0x1339e); if ((uint8_t)(RB(DS_, 0xa068) & 0x1) == 0) goto L133a3; /* 114e:1ebe je 0x133a3 */
L133a0:
    TR(0x133a0); goto L13654; /* 114e:1ec0 jmp 0x13654 */
L133a3:
    TR(0x133a3); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:1ec3 and byte ptr [0xa9ab], 0xf */
    TR(0x133a8); if (!ZF) goto L133ad; /* 114e:1ec8 jne 0x133ad */
L133aa:
    TR(0x133aa); goto L134af; /* 114e:1eca jmp 0x134af */
L133ad:
    TR(0x133ad); SI = 0x0; /* 114e:1ecd mov si, 0 */
    TR(0x133b0); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:1ed0 dec byte ptr [si - 0x62a6] */
    TR(0x133b4); if (ZF) goto L133b9; /* 114e:1ed4 je 0x133b9 */
    TR(0x133b6); goto L134da; /* 114e:1ed6 jmp 0x134da */
L133b9:
    TR(0x133b9); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:1ed9 mov al, byte ptr [si - 0x62a5] */
    TR(0x133bd); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:1edd mov byte ptr [si - 0x62a6], al */
    TR(0x133c1); /* 114e:1ee1 test byte ptr [0xa06b], 1 */
    TR(0x133c6); if ((uint8_t)(RB(DS_, 0xa06b) & 0x1) == 0) goto L13411; /* 114e:1ee6 je 0x13411 */
L133c8:
    TR(0x133c8); /* 114e:1ee8 cmp byte ptr [si - 0x629c], 2 */
    TR(0x133cd); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x2) goto L133e5; /* 114e:1eed je 0x133e5 */
L133cf:
    TR(0x133cf); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:1eef mov word ptr [si - 0x62a8], 1 */
    TR(0x133d5); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2d4); /* 114e:1ef5 mov word ptr [si - 0x62ae], 0xa2d4 */
    TR(0x133db); WB(DS_, (uint16_t)(SI + 0x9d64), 0x2); /* 114e:1efb mov byte ptr [si - 0x629c], 2 */
    TR(0x133e0); WB(DS_, 0xa089, 0x2); /* 114e:1f00 mov byte ptr [0xa089], 2 */
L133e5:
    TR(0x133e5); WB(DS_, 0xa08a, 0x0); /* 114e:1f05 mov byte ptr [0xa08a], 0 */
    TR(0x133ea); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:1f0a mov ax, word ptr [si - 0x62a4] */
    TR(0x133ee); { uint16_t a_ = AX, b_ = 0x10; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 16) & 1); } /* 114e:1f0e cmp ax, 0x10 */
    TR(0x133f1); WB(DS_, 0xa08b, 0x1); /* 114e:1f11 mov byte ptr [0xa08b], 1 */
    TR(0x133f6); if (CF) goto L1340f; /* 114e:1f16 jb 0x1340f */
L133f8:
    TR(0x133f8); WB(DS_, 0xa08b, 0x0); /* 114e:1f18 mov byte ptr [0xa08b], 0 */
    TR(0x133fd); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:1f1d mov bx, word ptr [si - 0x62a8] */
    TR(0x13401); BX--; /* 114e:1f21 dec bx */
    TR(0x13402); BX &= 0x3; /* 114e:1f22 and bx, 3 */
    TR(0x13405); BX <<= 1; /* 114e:1f25 shl bx, 1 */
    TR(0x13407); BX = RW(DS_, (uint16_t)(BX + 0xa094)); /* 114e:1f27 mov bx, word ptr [bx - 0x5f6c] */
    TR(0x1340b); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) - BX)); /* 114e:1f2b sub word ptr [si - 0x62a4], bx */
L1340f:
    TR(0x1340f); goto L13481; /* 114e:1f2f jmp 0x13481 */
L13411:
    TR(0x13411); /* 114e:1f31 test byte ptr [0xa06c], 1 */
    TR(0x13416); if ((uint8_t)(RB(DS_, 0xa06c) & 0x1) == 0) goto L13461; /* 114e:1f36 je 0x13461 */
L13418:
    TR(0x13418); /* 114e:1f38 cmp byte ptr [si - 0x629c], 3 */
    TR(0x1341d); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x3) goto L13435; /* 114e:1f3d je 0x13435 */
L1341f:
    TR(0x1341f); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:1f3f mov word ptr [si - 0x62a8], 1 */
    TR(0x13425); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2e8); /* 114e:1f45 mov word ptr [si - 0x62ae], 0xa2e8 */
    TR(0x1342b); WB(DS_, (uint16_t)(SI + 0x9d64), 0x3); /* 114e:1f4b mov byte ptr [si - 0x629c], 3 */
    TR(0x13430); WB(DS_, 0xa089, 0x3); /* 114e:1f50 mov byte ptr [0xa089], 3 */
L13435:
    TR(0x13435); WB(DS_, 0xa08b, 0x0); /* 114e:1f55 mov byte ptr [0xa08b], 0 */
    TR(0x1343a); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:1f5a mov ax, word ptr [si - 0x62a4] */
    TR(0x1343e); { uint16_t a_ = AX, b_ = 0xa7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 114e:1f5e cmp ax, 0xa7 */
    TR(0x13441); WB(DS_, 0xa08a, 0x1); /* 114e:1f61 mov byte ptr [0xa08a], 1 */
    TR(0x13446); if (!CF && !ZF) goto L1345f; /* 114e:1f66 ja 0x1345f */
L13448:
    TR(0x13448); WB(DS_, 0xa08a, 0x0); /* 114e:1f68 mov byte ptr [0xa08a], 0 */
    TR(0x1344d); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:1f6d mov bx, word ptr [si - 0x62a8] */
    TR(0x13451); BX--; /* 114e:1f71 dec bx */
    TR(0x13452); BX &= 0x3; /* 114e:1f72 and bx, 3 */
    TR(0x13455); BX <<= 1; /* 114e:1f75 shl bx, 1 */
    TR(0x13457); BX = RW(DS_, (uint16_t)(BX + 0xa08c)); /* 114e:1f77 mov bx, word ptr [bx - 0x5f74] */
    TR(0x1345b); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) + BX)); /* 114e:1f7b add word ptr [si - 0x62a4], bx */
L1345f:
    TR(0x1345f); goto L13481; /* 114e:1f7f jmp 0x13481 */
L13461:
    TR(0x13461); PUSH(0x1f84); goto L13fad; /* 114e:1f81 call 0x13fad */
L13464:
    TR(0x13464); if (!CF) goto L13469; /* 114e:1f84 jae 0x13469 */
    TR(0x13466); goto L134da; /* 114e:1f86 jmp 0x134da */
L13469:
    TR(0x13469); /* 114e:1f89 cmp byte ptr [si - 0x629c], 1 */
    TR(0x1346e); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x1) goto L13481; /* 114e:1f8e je 0x13481 */
L13470:
    TR(0x13470); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:1f90 mov word ptr [si - 0x62a8], 1 */
    TR(0x13476); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2c0); /* 114e:1f96 mov word ptr [si - 0x62ae], 0xa2c0 */
    TR(0x1347c); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:1f9c mov byte ptr [si - 0x629c], 1 */
L13481:
    TR(0x13481); /* 114e:1fa1 test byte ptr [0xa06a], 1 */
    TR(0x13486); if ((uint8_t)(RB(DS_, 0xa06a) & 0x1) == 0) goto L13498; /* 114e:1fa6 je 0x13498 */
L13488:
    TR(0x13488); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:1fa8 mov ax, word ptr [si - 0x62a2] */
    TR(0x1348c); { uint16_t a_ = AX, b_ = 0xb4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 114e:1fac cmp ax, 0xb4 */
    TR(0x1348f); if (!CF && !ZF) goto L13496; /* 114e:1faf ja 0x13496 */
L13491:
    TR(0x13491); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9d5e)), b_ = 0x3; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, (uint16_t)(SI + 0x9d5e), (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:1fb1 add word ptr [si - 0x62a2], 3 */
L13496:
    TR(0x13496); goto L134d2; /* 114e:1fb6 jmp 0x134d2 */
L13498:
    TR(0x13498); { uint8_t a_ = RB(DS_, 0xa069), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 114e:1fb8 test byte ptr [0xa069], 1 */
    TR(0x1349d); if (ZF) goto L134d2; /* 114e:1fbd je 0x134d2 */
L1349f:
    TR(0x1349f); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:1fbf mov ax, word ptr [si - 0x62a2] */
    TR(0x134a3); { uint16_t a_ = AX, b_ = 0x5c; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 16) & 1); } /* 114e:1fc3 cmp ax, 0x5c */
    TR(0x134a6); if (CF) goto L134ad; /* 114e:1fc6 jb 0x134ad */
L134a8:
    TR(0x134a8); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9d5e)), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   WW(DS_, (uint16_t)(SI + 0x9d5e), (uint16_t)r_);   CF = ((r_ >> 16) & 1); } /* 114e:1fc8 sub word ptr [si - 0x62a2], 3 */
L134ad:
    TR(0x134ad); goto L134d2; /* 114e:1fcd jmp 0x134d2 */
L134af:
    TR(0x134af); SI = 0x0; /* 114e:1fcf mov si, 0 */
    TR(0x134b2); { uint8_t a_ = RB(DS_, 0xa089), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 114e:1fd2 cmp byte ptr [0xa089], 3 */
    TR(0x134b7); if (!ZF) goto L134c1; /* 114e:1fd7 jne 0x134c1 */
L134b9:
    TR(0x134b9); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa352); /* 114e:1fd9 mov word ptr [si - 0x62ae], 0xa352 */
    TR(0x134bf); goto L134c7; /* 114e:1fdf jmp 0x134c7 */
L134c1:
    TR(0x134c1); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa34e); /* 114e:1fe1 mov word ptr [si - 0x62ae], 0xa34e */
L134c7:
    TR(0x134c7); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:1fe7 mov word ptr [si - 0x62a8], 1 */
    TR(0x134cd); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:1fed mov byte ptr [si - 0x629c], 0xff */
L134d2:
    TR(0x134d2); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:1ff2 mov byte ptr [si - 0x62a6], 1 */
    TR(0x134d7); PUSH(0x1ffa); goto L143ca; /* 114e:1ff7 call 0x143ca */
L134da:
    TR(0x134da); PUSH(0x1ffd); goto L1410e; /* 114e:1ffa call 0x1410e */
L134dd:
    TR(0x134dd); if (CF) goto L134e4; /* 114e:1ffd jb 0x134e4 */
L134df:
    TR(0x134df); PUSH(0x2002); goto L1429d; /* 114e:1fff call 0x1429d */
L134e2:
    TR(0x134e2); if (!CF) goto L134f1; /* 114e:2002 jae 0x134f1 */
L134e4:
    TR(0x134e4); WB(DS_, 0xa0d1, 0x0); /* 114e:2004 mov byte ptr [0xa0d1], 0 */
    TR(0x134e9); PUSH(0x200c); goto L142bc; /* 114e:2009 call 0x142bc */
L134ec:
    TR(0x134ec); if (!CF) goto L134f1; /* 114e:200c jae 0x134f1 */
    TR(0x134ee); goto L1366c; /* 114e:200e jmp 0x1366c */
L134f1:
    TR(0x134f1); goto L13654; /* 114e:2011 jmp 0x13654 */
L134f4:
    TR(0x134f4); SI = 0x0; /* 114e:2014 mov si, 0 */
    TR(0x134f7); /* 114e:2017 test byte ptr [0xa06a], 1 */
    TR(0x134fc); if ((uint8_t)(RB(DS_, 0xa06a) & 0x1) == 0) goto L13511; /* 114e:201c je 0x13511 */
    TR(0x134fe); /* 114e:201e test byte ptr [0xa0d2], 1 */
    TR(0x13503); if ((uint8_t)(RB(DS_, 0xa0d2) & 0x1) != 0) goto L1354c; /* 114e:2023 jne 0x1354c */
    TR(0x13505); /* 114e:2025 cmp word ptr [si - 0x62a8], 3 */
    TR(0x1350a); if (RW(DS_, (uint16_t)(SI + 0x9d58)) != 0x3) goto L13511; /* 114e:202a jne 0x13511 */
    TR(0x1350c); WB(DS_, 0xa0d2, 0x1); /* 114e:202c mov byte ptr [0xa0d2], 1 */
L13511:
    TR(0x13511); PUSH(0x2034); goto L143f8; /* 114e:2031 call 0x143f8 */
L13514:
    TR(0x13514); if (!CF) goto L13540; /* 114e:2034 jae 0x13540 */
    TR(0x13516); WB(DS_, 0xa0d1, 0x0); /* 114e:2036 mov byte ptr [0xa0d1], 0 */
    TR(0x1351b); SI = 0x0; /* 114e:203b mov si, 0 */
    TR(0x1351e); DI = 0xa7b2; /* 114e:203e mov di, 0xa7b2 */
    TR(0x13521); AL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:2041 mov al, byte ptr [si - 0x6277] */
    TR(0x13525); PUSH(0x2048); goto L11b43; /* 114e:2045 call 0x11b43 */
L13528:
    TR(0x13528); WB(DS_, 0xa736, AL); /* 114e:2048 mov byte ptr [0xa736], al */
    TR(0x1352b); WB(DS_, 0xa737, AH); /* 114e:204b mov byte ptr [0xa737], ah */
    TR(0x1352f); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:204f mov byte ptr [si - 0x62a6], 1 */
    TR(0x13534); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:2054 mov byte ptr [si - 0x62a5], 1 */
    TR(0x13539); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:2059 mov byte ptr [si - 0x629c], 0xff */
    TR(0x1353e); goto L1354c; /* 114e:205e jmp 0x1354c */
L13540:
    TR(0x13540); /* 114e:2060 cmp word ptr [si - 0x62a8], 5 */
    TR(0x13545); if (RW(DS_, (uint16_t)(SI + 0x9d58)) != 0x5) goto L1354c; /* 114e:2065 jne 0x1354c */
    TR(0x13547); WB(DS_, 0xa0d2, 0x0); /* 114e:2067 mov byte ptr [0xa0d2], 0 */
L1354c:
    TR(0x1354c); goto L134da; /* 114e:206c jmp 0x134da */
L1354e:
    TR(0x1354e); /* 114e:206e test byte ptr [0xa0ce], 1 */
    TR(0x13553); if ((uint8_t)(RB(DS_, 0xa0ce) & 0x1) != 0) goto L1355f; /* 114e:2073 jne 0x1355f */
L13555:
    TR(0x13555); /* 114e:2075 test byte ptr [0xa0cd], 1 */
    TR(0x1355a); if ((uint8_t)(RB(DS_, 0xa0cd) & 0x1) != 0) goto L135b9; /* 114e:207a jne 0x135b9 */
    TR(0x1355c); goto L13654; /* 114e:207c jmp 0x13654 */
L1355f:
    TR(0x1355f); SI = 0x0; /* 114e:207f mov si, 0 */
    TR(0x13562); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:2082 dec byte ptr [si - 0x62a6] */
    TR(0x13566); if (ZF) goto L13572; /* 114e:2086 je 0x13572 */
    TR(0x13568); /* 114e:2088 test byte ptr [0xa0cd], 1 */
    TR(0x1356d); if ((uint8_t)(RB(DS_, 0xa0cd) & 0x1) != 0) goto L135b9; /* 114e:208d jne 0x135b9 */
    TR(0x1356f); goto L13654; /* 114e:208f jmp 0x13654 */
L13572:
    TR(0x13572); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:2092 mov al, byte ptr [si - 0x62a5] */
    TR(0x13576); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:2096 mov byte ptr [si - 0x62a6], al */
    TR(0x1357a); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:209a mov bx, word ptr [si - 0x62a8] */
    TR(0x1357e); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:209e inc word ptr [si - 0x62a8] */
    TR(0x13582); /* 114e:20a2 cmp bx, 6 */
    TR(0x13585); if ((int16_t)BX < (int16_t)0x6) goto L13591; /* 114e:20a5 jl 0x13591 */
L13587:
    TR(0x13587); WB(DS_, 0xa0cd, 0x1); /* 114e:20a7 mov byte ptr [0xa0cd], 1 */
    TR(0x1358c); WB(DS_, 0x9fc9, 0x0); /* 114e:20ac mov byte ptr [0x9fc9], 0 */
L13591:
    TR(0x13591); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:20b1 mov di, word ptr [si - 0x62ae] */
    TR(0x13595); BX <<= 1; /* 114e:20b5 shl bx, 1 */
    TR(0x13597); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:20b7 mov bx, word ptr [bx + di] */
    TR(0x13599); BX |= BX; /* 114e:20b9 or bx, bx */
    TR(0x1359b); if ((uint16_t)BX != 0) goto L135ac; /* 114e:20bb jne 0x135ac */
L1359d:
    TR(0x1359d); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:20bd mov word ptr [si - 0x62a8], 1 */
    TR(0x135a3); BX = RW(DS_, DI); /* 114e:20c3 mov bx, word ptr [di] */
    TR(0x135a5); WB(DS_, 0xa0ce, 0x0); /* 114e:20c5 mov byte ptr [0xa0ce], 0 */
    TR(0x135aa); goto L135b9; /* 114e:20ca jmp 0x135b9 */
L135ac:
    TR(0x135ac); PUSH(0x20cf); goto L14425; /* 114e:20cc call 0x14425 */
L135af:
    TR(0x135af); /* 114e:20cf test byte ptr [0xa0cd], 1 */
    TR(0x135b4); if ((uint8_t)(RB(DS_, 0xa0cd) & 0x1) != 0) goto L135b9; /* 114e:20d4 jne 0x135b9 */
L135b6:
    TR(0x135b6); goto L13654; /* 114e:20d6 jmp 0x13654 */
L135b9:
    TR(0x135b9); AX = RW(DS_, 0xa07a); /* 114e:20d9 mov ax, word ptr [0xa07a] */
    TR(0x135bc); /* 114e:20dc cmp ax, word ptr [0xa085] */
    TR(0x135c0); if (AX != RW(DS_, 0xa085)) goto L135de; /* 114e:20e0 jne 0x135de */
L135c2:
    TR(0x135c2); /* 114e:20e2 cmp word ptr [0xa998], 0 */
    TR(0x135c7); if (RW(DS_, 0xa998) == 0x0) goto L135de; /* 114e:20e7 je 0x135de */
L135c9:
    TR(0x135c9); { uint16_t a_ = RW(DS_, 0xa998), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0xa998, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 114e:20e9 dec word ptr [0xa998] */
    TR(0x135cd); if (ZF) goto L135d2; /* 114e:20ed je 0x135d2 */
L135cf:
    TR(0x135cf); goto L13654; /* 114e:20ef jmp 0x13654 */
L135d2:
    TR(0x135d2); AX = RW(DS_, 0xa992); /* 114e:20f2 mov ax, word ptr [0xa992] */
    TR(0x135d5); WW(DS_, 0x9fd8, AX); /* 114e:20f5 mov word ptr [0x9fd8], ax */
    TR(0x135d8); AX = RW(DS_, 0xa994); /* 114e:20f8 mov ax, word ptr [0xa994] */
    TR(0x135db); WW(DS_, 0x9fda, AX); /* 114e:20fb mov word ptr [0x9fda], ax */
L135de:
    TR(0x135de); /* 114e:20fe cmp word ptr [0xa97a], 0 */
    TR(0x135e3); if (RW(DS_, 0xa97a) == 0x0) goto L13638; /* 114e:2103 je 0x13638 */
L135e5:
    TR(0x135e5); /* 114e:2105 test byte ptr [0xa99c], 1 */
    TR(0x135ea); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) != 0) goto L13612; /* 114e:210a jne 0x13612 */
    TR(0x135ec); BX = RW(DS_, 0xa964); /* 114e:210c mov bx, word ptr [0xa964] */
    TR(0x135f0); BX <<= 1; /* 114e:2110 shl bx, 1 */
    TR(0x135f2); BX <<= 1; /* 114e:2112 shl bx, 1 */
    TR(0x135f4); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:2114 add word ptr [0x9fda], bx */
    TR(0x135f8); BX = RW(DS_, 0xa97a); /* 114e:2118 mov bx, word ptr [0xa97a] */
    TR(0x135fc); { uint16_t a_ = RW(DS_, 0xa97e), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97e, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:211c add word ptr [0xa97e], bx */
    TR(0x13600); if (!CF) goto L13610; /* 114e:2120 jae 0x13610 */
    TR(0x13602); BX = RW(DS_, 0xa962); /* 114e:2122 mov bx, word ptr [0xa962] */
    TR(0x13606); BX <<= 1; /* 114e:2126 shl bx, 1 */
    TR(0x13608); BX <<= 1; /* 114e:2128 shl bx, 1 */
    TR(0x1360a); BX <<= 1; /* 114e:212a shl bx, 1 */
    TR(0x1360c); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:212c add word ptr [0x9fd8], bx */
L13610:
    TR(0x13610); goto L13654; /* 114e:2130 jmp 0x13654 */
L13612:
    TR(0x13612); BX = RW(DS_, 0xa962); /* 114e:2132 mov bx, word ptr [0xa962] */
    TR(0x13616); BX <<= 1; /* 114e:2136 shl bx, 1 */
    TR(0x13618); BX <<= 1; /* 114e:2138 shl bx, 1 */
    TR(0x1361a); BX <<= 1; /* 114e:213a shl bx, 1 */
    TR(0x1361c); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:213c add word ptr [0x9fd8], bx */
    TR(0x13620); BX = RW(DS_, 0xa97a); /* 114e:2140 mov bx, word ptr [0xa97a] */
    TR(0x13624); { uint16_t a_ = RW(DS_, 0xa97e), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97e, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:2144 add word ptr [0xa97e], bx */
    TR(0x13628); if (!CF) goto L13636; /* 114e:2148 jae 0x13636 */
L1362a:
    TR(0x1362a); BX = RW(DS_, 0xa964); /* 114e:214a mov bx, word ptr [0xa964] */
    TR(0x1362e); BX <<= 1; /* 114e:214e shl bx, 1 */
    TR(0x13630); BX <<= 1; /* 114e:2150 shl bx, 1 */
    TR(0x13632); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:2152 add word ptr [0x9fda], bx */
L13636:
    TR(0x13636); goto L13654; /* 114e:2156 jmp 0x13654 */
L13638:
    TR(0x13638); BX = RW(DS_, 0xa964); /* 114e:2158 mov bx, word ptr [0xa964] */
    TR(0x1363c); BX <<= 1; /* 114e:215c shl bx, 1 */
    TR(0x1363e); BX <<= 1; /* 114e:215e shl bx, 1 */
    TR(0x13640); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:2160 add word ptr [0x9fda], bx */
    TR(0x13644); BX = RW(DS_, 0xa962); /* 114e:2164 mov bx, word ptr [0xa962] */
    TR(0x13648); BX <<= 1; /* 114e:2168 shl bx, 1 */
    TR(0x1364a); BX <<= 1; /* 114e:216a shl bx, 1 */
    TR(0x1364c); BX <<= 1; /* 114e:216c shl bx, 1 */
    TR(0x1364e); BX <<= 1; /* 114e:216e shl bx, 1 */
    TR(0x13650); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:2170 add word ptr [0x9fd8], bx */
L13654:
    TR(0x13654); DI = RW(DS_, 0xa07a); /* 114e:2174 mov di, word ptr [0xa07a] */
    TR(0x13658); { uint16_t a_ = DI, b_ = 0x5; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2178 cmp di, 5 */
    TR(0x1365b); if (ZF || SF != OF) goto L1365f; /* 114e:217b jle 0x1365f */
    TR(0x1365d); goto L1366b; /* 114e:217d jmp 0x1366b */
L1365f:
    TR(0x1365f); SI = 0x38; /* 114e:217f mov si, 0x38 */
    TR(0x13662); WW(DS_, (uint16_t)(SI + 0x9d54), 0x0); /* 114e:2182 mov word ptr [si - 0x62ac], 0 */
    TR(0x13668); PUSH(0x218b); goto L12892; /* 114e:2188 call 0x12892 */
L1366b:
    TR(0x1366b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:218b ret  */

/* ---- f_114e_218c */
L1366c:
    TR(0x1366c); SI = 0x1; /* 114e:218c mov si, 1 */
    TR(0x1366f); WW(DS_, 0x9bd4, SI); /* 114e:218f mov word ptr [0x9bd4], si */
    TR(0x13673); CF = 0; /* 114e:2193 clc  */
    TR(0x13674); PUSH(0x2197); goto L15dd2; /* 114e:2194 call 0x15dd2 */
L13677:
    TR(0x13677); PUSH(0x219a); goto L13709; /* 114e:2197 call 0x13709 */
L1367a:
    TR(0x1367a); PUSH(0x219d); goto L11bf8; /* 114e:219a call 0x11bf8 */
L1367d:
    TR(0x1367d); WW(DS_, 0x9ea4, 0xe8); /* 114e:219d mov word ptr [0x9ea4], 0xe8 */
    TR(0x13683); WW(DS_, 0x9ea6, 0x64); /* 114e:21a3 mov word ptr [0x9ea6], 0x64 */
    TR(0x13689); WW(DS_, 0x9eb8, 0x10a); /* 114e:21a9 mov word ptr [0x9eb8], 0x10a */
    TR(0x1368f); WW(DS_, 0x9eba, 0x5d); /* 114e:21af mov word ptr [0x9eba], 0x5d */
    TR(0x13695); WW(DS_, 0x9ecc, 0x12c); /* 114e:21b5 mov word ptr [0x9ecc], 0x12c */
    TR(0x1369b); WW(DS_, 0x9ece, 0x64); /* 114e:21bb mov word ptr [0x9ece], 0x64 */
    TR(0x136a1); WW(DS_, 0x9e8a, 0xffff); /* 114e:21c1 mov word ptr [0x9e8a], 0xffff */
    TR(0x136a7); WB(DS_, 0xa0a0, 0x0); /* 114e:21c7 mov byte ptr [0xa0a0], 0 */
    TR(0x136ac); WB(DS_, 0xa0c9, 0x1); /* 114e:21cc mov byte ptr [0xa0c9], 1 */
    TR(0x136b1); WB(DS_, 0xa07f, 0x0); /* 114e:21d1 mov byte ptr [0xa07f], 0 */
    TR(0x136b6); WW(DS_, 0xa080, 0x0); /* 114e:21d6 mov word ptr [0xa080], 0 */
    TR(0x136bc); WB(DS_, 0xa084, 0x0); /* 114e:21dc mov byte ptr [0xa084], 0 */
    TR(0x136c1); WB(DS_, 0xa0c3, 0x0); /* 114e:21e1 mov byte ptr [0xa0c3], 0 */
    TR(0x136c6); WB(DS_, 0xa0c4, 0x0); /* 114e:21e6 mov byte ptr [0xa0c4], 0 */
    TR(0x136cb); WB(DS_, 0x9fdf, 0x0); /* 114e:21eb mov byte ptr [0x9fdf], 0 */
    TR(0x136d0); WB(DS_, 0x9fcb, 0x0); /* 114e:21f0 mov byte ptr [0x9fcb], 0 */
    TR(0x136d5); WB(DS_, 0xa0cc, 0x0); /* 114e:21f5 mov byte ptr [0xa0cc], 0 */
    TR(0x136da); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:21fa ret  */

/* ---- f_114e_21fb */
L136db:
    TR(0x136db); DI = RW(DS_, 0xa085); /* 114e:21fb mov di, word ptr [0xa085] */
    TR(0x136df); DI--; /* 114e:21ff dec di */
    TR(0x136e0); DI <<= 1; /* 114e:2200 shl di, 1 */
    TR(0x136e2); DI <<= 1; /* 114e:2202 shl di, 1 */
    TR(0x136e4); DI <<= 1; /* 114e:2204 shl di, 1 */
    TR(0x136e6); DI += RW(DS_, 0xa087); /* 114e:2206 add di, word ptr [0xa087] */
    TR(0x136ea); DI--; /* 114e:220a dec di */
    TR(0x136eb); AL = RB(DS_, (uint16_t)(DI + 0xa89f)); /* 114e:220b mov al, byte ptr [di - 0x5761] */
    TR(0x136ef); AH = 0; /* 114e:220f xor ah, ah */
    TR(0x136f1); DI = AX; /* 114e:2211 mov di, ax */
    TR(0x136f3); DI--; /* 114e:2213 dec di */
    TR(0x136f4); DI <<= 1; /* 114e:2214 shl di, 1 */
    TR(0x136f6); DI <<= 1; /* 114e:2216 shl di, 1 */
    TR(0x136f8); BX = 0; /* 114e:2218 xor bx, bx */
    TR(0x136fa); { uint8_t a_ = RB(DS_, 0xa736), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:221a test byte ptr [0xa736], 1 */
    TR(0x136ff); if (ZF) goto L13704; /* 114e:221f je 0x13704 */
L13701:
    TR(0x13701); BX = 0x2; /* 114e:2221 mov bx, 2 */
L13704:
    TR(0x13704); AX = RW(DS_, (uint16_t)(BX + DI + 0xa8c7)); /* 114e:2224 mov ax, word ptr [bx + di - 0x5739] */
    TR(0x13708); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2228 ret  */

/* ---- f_114e_2229 */
L13709:
    TR(0x13709); /* 114e:2229 cmp word ptr [0x9e82], -1 */
    TR(0x1370e); if (RW(DS_, 0x9e82) != 0xffff) goto L13713; /* 114e:222e jne 0x13713 */
    TR(0x13710); goto L137cd; /* 114e:2230 jmp 0x137cd */
L13713:
    TR(0x13713); SI = RW(DS_, 0x9e82); /* 114e:2233 mov si, word ptr [0x9e82] */
    TR(0x13717); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2237 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1371c); if (!ZF) goto L1371f; /* 114e:223c jne 0x1371f */
L1371e:
    TR(0x1371e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:223e ret  */
L1371f:
    TR(0x1371f); SI = RW(DS_, 0x9e82); /* 114e:223f mov si, word ptr [0x9e82] */
    TR(0x13723); /* 114e:2243 cmp word ptr [si - 0x61ce], -1 */
    TR(0x13728); if (RW(DS_, (uint16_t)(SI + 0x9e32)) != 0xffff) goto L13730; /* 114e:2248 jne 0x13730 */
    TR(0x1372a); WW(DS_, 0x9e82, 0xffff); /* 114e:224a mov word ptr [0x9e82], 0xffff */
L13730:
    TR(0x13730); SI = RW(DS_, 0x9e84); /* 114e:2250 mov si, word ptr [0x9e84] */
    TR(0x13734); /* 114e:2254 cmp si, -1 */
    TR(0x13737); if (SI == 0xffff) goto L13746; /* 114e:2257 je 0x13746 */
L13739:
    TR(0x13739); /* 114e:2259 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1373e); if (RW(DS_, (uint16_t)(SI + 0x9e32)) != 0xffff) goto L13746; /* 114e:225e jne 0x13746 */
    TR(0x13740); WW(DS_, 0x9e84, 0xffff); /* 114e:2260 mov word ptr [0x9e84], 0xffff */
L13746:
    TR(0x13746); SI = RW(DS_, 0x9e86); /* 114e:2266 mov si, word ptr [0x9e86] */
    TR(0x1374a); /* 114e:226a cmp si, -1 */
    TR(0x1374d); if (SI == 0xffff) goto L1375c; /* 114e:226d je 0x1375c */
L1374f:
    TR(0x1374f); /* 114e:226f cmp word ptr [si - 0x61ce], -1 */
    TR(0x13754); if (RW(DS_, (uint16_t)(SI + 0x9e32)) != 0xffff) goto L1375c; /* 114e:2274 jne 0x1375c */
    TR(0x13756); WW(DS_, 0x9e86, 0xffff); /* 114e:2276 mov word ptr [0x9e86], 0xffff */
L1375c:
    TR(0x1375c); SI = RW(DS_, 0x9e88); /* 114e:227c mov si, word ptr [0x9e88] */
    TR(0x13760); /* 114e:2280 cmp si, -1 */
    TR(0x13763); if (SI == 0xffff) goto L13772; /* 114e:2283 je 0x13772 */
L13765:
    TR(0x13765); /* 114e:2285 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1376a); if (RW(DS_, (uint16_t)(SI + 0x9e32)) != 0xffff) goto L13772; /* 114e:228a jne 0x13772 */
    TR(0x1376c); WW(DS_, 0x9e88, 0xffff); /* 114e:228c mov word ptr [0x9e88], 0xffff */
L13772:
    TR(0x13772); AX = RW(DS_, 0x9e82); /* 114e:2292 mov ax, word ptr [0x9e82] */
    TR(0x13775); /* 114e:2295 cmp ax, 0xffff */
    TR(0x13778); if (AX == 0xffff) goto L13795; /* 114e:2298 je 0x13795 */
L1377a:
    TR(0x1377a); /* 114e:229a cmp word ptr [0x9e84], -1 */
    TR(0x1377f); if (RW(DS_, 0x9e84) != 0xffff) goto L13786; /* 114e:229f jne 0x13786 */
L13781:
    TR(0x13781); WW(DS_, 0x9e84, AX); /* 114e:22a1 mov word ptr [0x9e84], ax */
    TR(0x13784); goto L13795; /* 114e:22a4 jmp 0x13795 */
L13786:
    TR(0x13786); /* 114e:22a6 cmp word ptr [0x9e86], -1 */
    TR(0x1378b); if (RW(DS_, 0x9e86) != 0xffff) goto L13792; /* 114e:22ab jne 0x13792 */
L1378d:
    TR(0x1378d); WW(DS_, 0x9e86, AX); /* 114e:22ad mov word ptr [0x9e86], ax */
    TR(0x13790); goto L13795; /* 114e:22b0 jmp 0x13795 */
L13792:
    TR(0x13792); WW(DS_, 0x9e88, AX); /* 114e:22b2 mov word ptr [0x9e88], ax */
L13795:
    TR(0x13795); SI = 0x0; /* 114e:22b5 mov si, 0 */
    TR(0x13798); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:22b8 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1379d); if (!ZF) goto L137a5; /* 114e:22bd jne 0x137a5 */
L1379f:
    TR(0x1379f); WW(DS_, 0x9e82, SI); /* 114e:22bf mov word ptr [0x9e82], si */
    TR(0x137a3); goto L137cc; /* 114e:22c3 jmp 0x137cc */
L137a5:
    TR(0x137a5); SI = 0x14; /* 114e:22c5 mov si, 0x14 */
    TR(0x137a8); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:22c8 cmp word ptr [si - 0x61ce], -1 */
    TR(0x137ad); if (!ZF) goto L137b5; /* 114e:22cd jne 0x137b5 */
L137af:
    TR(0x137af); WW(DS_, 0x9e82, SI); /* 114e:22cf mov word ptr [0x9e82], si */
    TR(0x137b3); goto L137cc; /* 114e:22d3 jmp 0x137cc */
L137b5:
    TR(0x137b5); SI = 0x28; /* 114e:22d5 mov si, 0x28 */
    TR(0x137b8); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:22d8 cmp word ptr [si - 0x61ce], -1 */
    TR(0x137bd); if (!ZF) goto L137c5; /* 114e:22dd jne 0x137c5 */
L137bf:
    TR(0x137bf); WW(DS_, 0x9e82, SI); /* 114e:22df mov word ptr [0x9e82], si */
    TR(0x137c3); goto L137cc; /* 114e:22e3 jmp 0x137cc */
L137c5:
    TR(0x137c5); SI = 0x3c; /* 114e:22e5 mov si, 0x3c */
    TR(0x137c8); WW(DS_, 0x9e82, SI); /* 114e:22e8 mov word ptr [0x9e82], si */
L137cc:
    TR(0x137cc); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:22ec ret  */
L137cd:
    TR(0x137cd); AX = 0x0; /* 114e:22ed mov ax, 0 */
    TR(0x137d0); DX = 0xaba4; /* 114e:22f0 mov dx, 0xaba4 */
    TR(0x137d3); PUSH(0x22f6); goto L17f7f; /* 114e:22f3 call 0x17f7f */

/* ---- f_114e_22f6 */
L137d6:
    TR(0x137d6); PUSH(AX); /* 114e:22f6 push ax */
    TR(0x137d7); PUSH(BX); /* 114e:22f7 push bx */
    TR(0x137d8); PUSH(CX); /* 114e:22f8 push cx */
    TR(0x137d9); PUSH(DX); /* 114e:22f9 push dx */
    TR(0x137da); PUSH(SI); /* 114e:22fa push si */
    TR(0x137db); /* 114e:22fb cmp word ptr [0xa07c], 1 */
    TR(0x137e0); if (RW(DS_, 0xa07c) == 0x1) goto L137e5; /* 114e:2300 je 0x137e5 */
L137e2:
    TR(0x137e2); PUSH(0x2305); goto L12374; /* 114e:2302 call 0x12374 */
L137e5:
    TR(0x137e5); /* 114e:2305 test byte ptr [0xa07f], 1 */
    TR(0x137ea); if ((uint8_t)(RB(DS_, 0xa07f) & 0x1) == 0) goto L137ef; /* 114e:230a je 0x137ef */
L137ec:
    TR(0x137ec); goto L13aca; /* 114e:230c jmp 0x13aca */
L137ef:
    TR(0x137ef); /* 114e:230f cmp word ptr [0xa080], 0 */
    TR(0x137f4); if (RW(DS_, 0xa080) == 0x0) goto L137f9; /* 114e:2314 je 0x137f9 */
L137f6:
    TR(0x137f6); goto L13b59; /* 114e:2316 jmp 0x13b59 */
L137f9:
    TR(0x137f9); SI = RW(DS_, 0x9bd4); /* 114e:2319 mov si, word ptr [0x9bd4] */
    TR(0x137fd); SI |= SI; /* 114e:231d or si, si */
    TR(0x137ff); if ((uint16_t)SI != 0) goto L13804; /* 114e:231f jne 0x13804 */
    TR(0x13801); goto L13a10; /* 114e:2321 jmp 0x13a10 */
L13804:
    TR(0x13804); /* 114e:2324 cmp si, word ptr [0xa07a] */
    TR(0x13808); if (SI != RW(DS_, 0xa07a)) goto L1380d; /* 114e:2328 jne 0x1380d */
L1380a:
    TR(0x1380a); goto L13a10; /* 114e:232a jmp 0x13a10 */
L1380d:
    TR(0x1380d); CF = 0; /* 114e:232d clc  */
    TR(0x1380e); PUSH(0x2331); goto L15dd2; /* 114e:232e call 0x15dd2 */
L13811:
    TR(0x13811); CF = 1; /* 114e:2331 stc  */
    TR(0x13812); SI = 0x0; /* 114e:2332 mov si, 0 */
    TR(0x13815); PUSH(0x2338); goto L15dd2; /* 114e:2335 call 0x15dd2 */
L13818:
    TR(0x13818); SI = RW(DS_, 0xa07a); /* 114e:2338 mov si, word ptr [0xa07a] */
    TR(0x1381c); SI--; /* 114e:233c dec si */
    TR(0x1381d); SI <<= 1; /* 114e:233d shl si, 1 */
    TR(0x1381f); SI <<= 1; /* 114e:233f shl si, 1 */
    TR(0x13821); AX = RW(DS_, (uint16_t)(SI + 0xa932)); /* 114e:2341 mov ax, word ptr [si - 0x56ce] */
    TR(0x13825); AX += RW(DS_, 0xa976); /* 114e:2345 add ax, word ptr [0xa976] */
    TR(0x13829); WW(DS_, 0xa972, AX); /* 114e:2349 mov word ptr [0xa972], ax */
    TR(0x1382c); BX = RW(DS_, (uint16_t)(SI + 0xa934)); /* 114e:234c mov bx, word ptr [si - 0x56cc] */
    TR(0x13830); BX -= RW(DS_, 0xa978); /* 114e:2350 sub bx, word ptr [0xa978] */
    TR(0x13834); WW(DS_, 0xa974, BX); /* 114e:2354 mov word ptr [0xa974], bx */
    TR(0x13838); PUSH(0x235b); goto L1188f; /* 114e:2358 call 0x1188f */
L1383b:
    TR(0x1383b); WW(DS_, 0x9d24, 0x0); /* 114e:235b mov word ptr [0x9d24], 0 */
    TR(0x13841); WW(DS_, 0x9e8a, 0x6); /* 114e:2361 mov word ptr [0x9e8a], 6 */
    TR(0x13847); AX = RW(DS_, 0x9e92); /* 114e:2367 mov ax, word ptr [0x9e92] */
    TR(0x1384a); WW(DS_, 0x9e96, AX); /* 114e:236a mov word ptr [0x9e96], ax */
    TR(0x1384d); AX = RW(DS_, 0x9e90); /* 114e:236d mov ax, word ptr [0x9e90] */
    TR(0x13850); WW(DS_, 0x9e94, AX); /* 114e:2370 mov word ptr [0x9e94], ax */
    TR(0x13853); WW(DS_, 0x9e9e, 0x4); /* 114e:2373 mov word ptr [0x9e9e], 4 */
    TR(0x13859); WW(DS_, 0x9ea4, 0xe8); /* 114e:2379 mov word ptr [0x9ea4], 0xe8 */
    TR(0x1385f); WW(DS_, 0x9ea6, 0x64); /* 114e:237f mov word ptr [0x9ea6], 0x64 */
    TR(0x13865); WW(DS_, 0x9ea8, 0xe8); /* 114e:2385 mov word ptr [0x9ea8], 0xe8 */
    TR(0x1386b); WW(DS_, 0x9eaa, 0x64); /* 114e:238b mov word ptr [0x9eaa], 0x64 */
    TR(0x13871); WB(DS_, 0x9eac, 0x0); /* 114e:2391 mov byte ptr [0x9eac], 0 */
    TR(0x13876); WW(DS_, 0x9eb2, 0x4); /* 114e:2396 mov word ptr [0x9eb2], 4 */
    TR(0x1387c); WW(DS_, 0x9eb8, 0x10a); /* 114e:239c mov word ptr [0x9eb8], 0x10a */
    TR(0x13882); WW(DS_, 0x9eba, 0x5d); /* 114e:23a2 mov word ptr [0x9eba], 0x5d */
    TR(0x13888); WW(DS_, 0x9ebc, 0x10a); /* 114e:23a8 mov word ptr [0x9ebc], 0x10a */
    TR(0x1388e); WW(DS_, 0x9ebe, 0x5d); /* 114e:23ae mov word ptr [0x9ebe], 0x5d */
    TR(0x13894); WB(DS_, 0x9ec0, 0x0); /* 114e:23b4 mov byte ptr [0x9ec0], 0 */
    TR(0x13899); WW(DS_, 0x9ec6, 0x4); /* 114e:23b9 mov word ptr [0x9ec6], 4 */
    TR(0x1389f); WW(DS_, 0x9ecc, 0x12c); /* 114e:23bf mov word ptr [0x9ecc], 0x12c */
    TR(0x138a5); WW(DS_, 0x9ece, 0x64); /* 114e:23c5 mov word ptr [0x9ece], 0x64 */
    TR(0x138ab); WW(DS_, 0x9ed0, 0x12c); /* 114e:23cb mov word ptr [0x9ed0], 0x12c */
    TR(0x138b1); WW(DS_, 0x9ed2, 0x64); /* 114e:23d1 mov word ptr [0x9ed2], 0x64 */
    TR(0x138b7); WB(DS_, 0x9ed4, 0x0); /* 114e:23d7 mov byte ptr [0x9ed4], 0 */
    TR(0x138bc); AX = RW(DS_, 0x9e90); /* 114e:23dc mov ax, word ptr [0x9e90] */
    TR(0x138bf); WW(DS_, 0x9fc3, AX); /* 114e:23df mov word ptr [0x9fc3], ax */
    TR(0x138c2); AX = RW(DS_, 0x9e92); /* 114e:23e2 mov ax, word ptr [0x9e92] */
    TR(0x138c5); WW(DS_, 0x9fc5, AX); /* 114e:23e5 mov word ptr [0x9fc5], ax */
    TR(0x138c8); BX = RW(DS_, 0x9e8a); /* 114e:23e8 mov bx, word ptr [0x9e8a] */
    TR(0x138cc); AL = RB(DS_, 0x9e99); /* 114e:23ec mov al, byte ptr [0x9e99] */
    TR(0x138cf); CF = 1; /* 114e:23ef stc  */
    TR(0x138d0); PUSH(0x23f3); goto L153f0; /* 114e:23f0 call 0x153f0 */
L138d3:
    TR(0x138d3); SI = RW(DS_, 0x9e82); /* 114e:23f3 mov si, word ptr [0x9e82] */
    TR(0x138d7); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:23f7 mov ax, word ptr [si - 0x61c4] */
    TR(0x138db); WW(DS_, 0x9fc3, AX); /* 114e:23fb mov word ptr [0x9fc3], ax */
    TR(0x138de); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:23fe mov ax, word ptr [si - 0x61c2] */
    TR(0x138e2); WW(DS_, 0x9fc5, AX); /* 114e:2402 mov word ptr [0x9fc5], ax */
    TR(0x138e5); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:2405 mov bx, word ptr [si - 0x61ce] */
    TR(0x138e9); CF = 1; /* 114e:2409 stc  */
    TR(0x138ea); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:240a mov al, byte ptr [si - 0x61bf] */
    TR(0x138ee); PUSH(0x2411); goto L153f0; /* 114e:240e call 0x153f0 */
L138f1:
    TR(0x138f1); AX = RW(DS_, 0x9ea8); /* 114e:2411 mov ax, word ptr [0x9ea8] */
    TR(0x138f4); WW(DS_, 0x9fc3, AX); /* 114e:2414 mov word ptr [0x9fc3], ax */
    TR(0x138f7); AX = RW(DS_, 0x9eaa); /* 114e:2417 mov ax, word ptr [0x9eaa] */
    TR(0x138fa); WW(DS_, 0x9fc5, AX); /* 114e:241a mov word ptr [0x9fc5], ax */
    TR(0x138fd); BX = RW(DS_, 0x9e9e); /* 114e:241d mov bx, word ptr [0x9e9e] */
    TR(0x13901); CF = 1; /* 114e:2421 stc  */
    TR(0x13902); AL = RB(DS_, 0x9ead); /* 114e:2422 mov al, byte ptr [0x9ead] */
    TR(0x13905); PUSH(0x2428); goto L153f0; /* 114e:2425 call 0x153f0 */
L13908:
    TR(0x13908); AX = RW(DS_, 0x9ebc); /* 114e:2428 mov ax, word ptr [0x9ebc] */
    TR(0x1390b); WW(DS_, 0x9fc3, AX); /* 114e:242b mov word ptr [0x9fc3], ax */
    TR(0x1390e); AX = RW(DS_, 0x9ebe); /* 114e:242e mov ax, word ptr [0x9ebe] */
    TR(0x13911); WW(DS_, 0x9fc5, AX); /* 114e:2431 mov word ptr [0x9fc5], ax */
    TR(0x13914); BX = RW(DS_, 0x9eb2); /* 114e:2434 mov bx, word ptr [0x9eb2] */
    TR(0x13918); CF = 1; /* 114e:2438 stc  */
    TR(0x13919); AL = RB(DS_, 0x9ec1); /* 114e:2439 mov al, byte ptr [0x9ec1] */
    TR(0x1391c); PUSH(0x243f); goto L153f0; /* 114e:243c call 0x153f0 */
L1391f:
    TR(0x1391f); AX = RW(DS_, 0x9ed0); /* 114e:243f mov ax, word ptr [0x9ed0] */
    TR(0x13922); WW(DS_, 0x9fc3, AX); /* 114e:2442 mov word ptr [0x9fc3], ax */
    TR(0x13925); AX = RW(DS_, 0x9ed2); /* 114e:2445 mov ax, word ptr [0x9ed2] */
    TR(0x13928); WW(DS_, 0x9fc5, AX); /* 114e:2448 mov word ptr [0x9fc5], ax */
    TR(0x1392b); BX = RW(DS_, 0x9ec6); /* 114e:244b mov bx, word ptr [0x9ec6] */
    TR(0x1392f); CF = 1; /* 114e:244f stc  */
    TR(0x13930); AL = RB(DS_, 0x9ed5); /* 114e:2450 mov al, byte ptr [0x9ed5] */
    TR(0x13933); PUSH(0x2456); goto L153f0; /* 114e:2453 call 0x153f0 */
L13936:
    TR(0x13936); SI = RW(DS_, 0x9e84); /* 114e:2456 mov si, word ptr [0x9e84] */
    TR(0x1393a); /* 114e:245a cmp si, -1 */
    TR(0x1393d); if (SI == 0xffff) goto L13960; /* 114e:245d je 0x13960 */
L1393f:
    TR(0x1393f); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:245f cmp word ptr [si - 0x61ce], -1 */
    TR(0x13944); if (ZF) goto L13960; /* 114e:2464 je 0x13960 */
L13946:
    TR(0x13946); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:2466 mov ax, word ptr [si - 0x61c8] */
    TR(0x1394a); WW(DS_, 0x9fc3, AX); /* 114e:246a mov word ptr [0x9fc3], ax */
    TR(0x1394d); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:246d mov ax, word ptr [si - 0x61c6] */
    TR(0x13951); WW(DS_, 0x9fc5, AX); /* 114e:2471 mov word ptr [0x9fc5], ax */
    TR(0x13954); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:2474 mov bx, word ptr [si - 0x61ce] */
    TR(0x13958); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:2478 mov al, byte ptr [si - 0x61bf] */
    TR(0x1395c); CF = 1; /* 114e:247c stc  */
    TR(0x1395d); PUSH(0x2480); goto L153f0; /* 114e:247d call 0x153f0 */
L13960:
    TR(0x13960); SI = RW(DS_, 0x9e86); /* 114e:2480 mov si, word ptr [0x9e86] */
    TR(0x13964); /* 114e:2484 cmp si, -1 */
    TR(0x13967); if (SI == 0xffff) goto L1398a; /* 114e:2487 je 0x1398a */
L13969:
    TR(0x13969); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2489 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1396e); if (ZF) goto L1398a; /* 114e:248e je 0x1398a */
L13970:
    TR(0x13970); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:2490 mov ax, word ptr [si - 0x61c8] */
    TR(0x13974); WW(DS_, 0x9fc3, AX); /* 114e:2494 mov word ptr [0x9fc3], ax */
    TR(0x13977); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:2497 mov ax, word ptr [si - 0x61c6] */
    TR(0x1397b); WW(DS_, 0x9fc5, AX); /* 114e:249b mov word ptr [0x9fc5], ax */
    TR(0x1397e); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:249e mov bx, word ptr [si - 0x61ce] */
    TR(0x13982); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:24a2 mov al, byte ptr [si - 0x61bf] */
    TR(0x13986); CF = 1; /* 114e:24a6 stc  */
    TR(0x13987); PUSH(0x24aa); goto L153f0; /* 114e:24a7 call 0x153f0 */
L1398a:
    TR(0x1398a); SI = RW(DS_, 0x9e88); /* 114e:24aa mov si, word ptr [0x9e88] */
    TR(0x1398e); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:24ae cmp si, -1 */
    TR(0x13991); if (ZF) goto L139b4; /* 114e:24b1 je 0x139b4 */
L13993:
    TR(0x13993); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:24b3 cmp word ptr [si - 0x61ce], -1 */
    TR(0x13998); if (ZF) goto L139b4; /* 114e:24b8 je 0x139b4 */
L1399a:
    TR(0x1399a); AX = RW(DS_, (uint16_t)(SI + 0x9e38)); /* 114e:24ba mov ax, word ptr [si - 0x61c8] */
    TR(0x1399e); WW(DS_, 0x9fc3, AX); /* 114e:24be mov word ptr [0x9fc3], ax */
    TR(0x139a1); AX = RW(DS_, (uint16_t)(SI + 0x9e3a)); /* 114e:24c1 mov ax, word ptr [si - 0x61c6] */
    TR(0x139a5); WW(DS_, 0x9fc5, AX); /* 114e:24c5 mov word ptr [0x9fc5], ax */
    TR(0x139a8); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:24c8 mov bx, word ptr [si - 0x61ce] */
    TR(0x139ac); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:24cc mov al, byte ptr [si - 0x61bf] */
    TR(0x139b0); CF = 1; /* 114e:24d0 stc  */
    TR(0x139b1); PUSH(0x24d4); goto L153f0; /* 114e:24d1 call 0x153f0 */
L139b4:
    TR(0x139b4); WB(DS_, 0xa0c9, 0x0); /* 114e:24d4 mov byte ptr [0xa0c9], 0 */
    TR(0x139b9); WB(DS_, 0xa0cb, 0x0); /* 114e:24d9 mov byte ptr [0xa0cb], 0 */
    TR(0x139be); WB(DS_, 0xa0ca, 0x0); /* 114e:24de mov byte ptr [0xa0ca], 0 */
    TR(0x139c3); WB(DS_, 0xa99a, 0x0); /* 114e:24e3 mov byte ptr [0xa99a], 0 */
    TR(0x139c8); SI = 0x0; /* 114e:24e8 mov si, 0 */
    TR(0x139cb); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:24eb mov byte ptr [si - 0x62a6], 1 */
    TR(0x139d0); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:24f0 mov byte ptr [si - 0x62a5], 1 */
    TR(0x139d5); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:24f5 mov byte ptr [si - 0x629c], 1 */
    TR(0x139da); AX = RW(DS_, 0x9bd6); /* 114e:24fa mov ax, word ptr [0x9bd6] */
    TR(0x139dd); WW(DS_, (uint16_t)(SI + 0x9d5c), AX); /* 114e:24fd mov word ptr [si - 0x62a4], ax */
    TR(0x139e1); AX = RW(DS_, 0x9bd8); /* 114e:2501 mov ax, word ptr [0x9bd8] */
    TR(0x139e4); WW(DS_, (uint16_t)(SI + 0x9d5e), AX); /* 114e:2504 mov word ptr [si - 0x62a2], ax */
    TR(0x139e8); SI = 0x38; /* 114e:2508 mov si, 0x38 */
    TR(0x139eb); WW(DS_, (uint16_t)(SI + 0x9d54), 0x0); /* 114e:250b mov word ptr [si - 0x62ac], 0 */
    TR(0x139f1); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:2511 mov byte ptr [si - 0x62a6], 1 */
    TR(0x139f6); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:2516 mov byte ptr [si - 0x62a5], 1 */
    TR(0x139fb); WW(DS_, 0x9ee0, 0xff); /* 114e:251b mov word ptr [0x9ee0], 0xff */
    TR(0x13a01); WW(DS_, 0x9ee2, 0x0); /* 114e:2521 mov word ptr [0x9ee2], 0 */
    TR(0x13a07); WW(DS_, 0x9ee4, 0x0); /* 114e:2527 mov word ptr [0x9ee4], 0 */
    TR(0x13a0d); goto L13db4; /* 114e:252d jmp 0x13db4 */
L13a10:
    TR(0x13a10); /* 114e:2530 cmp byte ptr [0xa084], 1 */
    TR(0x13a15); if (RB(DS_, 0xa084) != 0x1) goto L13a1a; /* 114e:2535 jne 0x13a1a */
L13a17:
    TR(0x13a17); goto L13cff; /* 114e:2537 jmp 0x13cff */
L13a1a:
    TR(0x13a1a); SI = RW(DS_, 0xa0a6); /* 114e:253a mov si, word ptr [0xa0a6] */
    TR(0x13a1e); /* 114e:253e cmp word ptr [si - 0x5f58], 1 */
    TR(0x13a23); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L13a62; /* 114e:2543 jne 0x13a62 */
L13a25:
    TR(0x13a25); /* 114e:2545 test byte ptr [0xa06d], 1 */
    TR(0x13a2a); if ((uint8_t)(RB(DS_, 0xa06d) & 0x1) == 0) goto L13a3b; /* 114e:254a je 0x13a3b */
L13a2c:
    TR(0x13a2c); AX = 0x14; /* 114e:254c mov ax, 0x14 */
    TR(0x13a2f); PUSH(0x2552); goto L16066; /* 114e:254f call 0x16066 */
L13a32:
    TR(0x13a32); AX += 0x5; /* 114e:2552 add ax, 5 */
    TR(0x13a35); WW(DS_, 0xa0b0, AX); /* 114e:2555 mov word ptr [0xa0b0], ax */
L13a38:
    TR(0x13a38); goto L13cff; /* 114e:2558 jmp 0x13cff */
L13a3b:
    TR(0x13a3b); /* 114e:255b cmp word ptr [0xa0b0], 0 */
    TR(0x13a40); if (RW(DS_, 0xa0b0) == 0x0) goto L13a38; /* 114e:2560 je 0x13a38 */
L13a42:
    TR(0x13a42); { uint16_t a_ = RW(DS_, 0xa0b0), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0xa0b0, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 114e:2562 dec word ptr [0xa0b0] */
    TR(0x13a46); if (!ZF) goto L13a38; /* 114e:2566 jne 0x13a38 */
L13a48:
    TR(0x13a48); AX = 0x3; /* 114e:2568 mov ax, 3 */
    TR(0x13a4b); PUSH(0x256e); goto L16066; /* 114e:256b call 0x16066 */
L13a4e:
    TR(0x13a4e); AX <<= 1; /* 114e:256e shl ax, 1 */
    TR(0x13a50); AX += 0x4; /* 114e:2570 add ax, 4 */
    TR(0x13a53); WW(DS_, 0xa0b2, AX); /* 114e:2573 mov word ptr [0xa0b2], ax */
    TR(0x13a56); AX = 0x2; /* 114e:2576 mov ax, 2 */
    TR(0x13a59); PUSH(0x257c); goto L16066; /* 114e:2579 call 0x16066 */
L13a5c:
    TR(0x13a5c); WW(DS_, 0xa0b4, AX); /* 114e:257c mov word ptr [0xa0b4], ax */
    TR(0x13a5f); goto L13a6c; /* 114e:257f jmp 0x13a6c */
L13a62:
    TR(0x13a62); /* 114e:2582 test byte ptr [0xa068], 1 */
    TR(0x13a67); if ((uint8_t)(RB(DS_, 0xa068) & 0x1) != 0) goto L13a6c; /* 114e:2587 jne 0x13a6c */
L13a69:
    TR(0x13a69); goto L13cff; /* 114e:2589 jmp 0x13cff */
L13a6c:
    TR(0x13a6c); PUSH(AX); /* 114e:258c push ax */
    TR(0x13a6d); PUSH(BX); /* 114e:258d push bx */
    TR(0x13a6e); PUSH(DX); /* 114e:258e push dx */
    TR(0x13a6f); PUSH(SI); /* 114e:258f push si */
    TR(0x13a70); DH = 0x17; /* 114e:2590 mov dh, 0x17 */
    TR(0x13a72); DL = 0x3; /* 114e:2592 mov dl, 3 */
    TR(0x13a74); SI = 0xa153; /* 114e:2594 lea si, [0xa153] */
    TR(0x13a78); BL = 0x3; /* 114e:2598 mov bl, 3 */
    TR(0x13a7a); PUSH(0x259d); goto L17ec0; /* 114e:259a call 0x17ec0 */
L13a7d:
    TR(0x13a7d); SI = POP(); /* 114e:259d pop si */
    TR(0x13a7e); DX = POP(); /* 114e:259e pop dx */
    TR(0x13a7f); BX = POP(); /* 114e:259f pop bx */
    TR(0x13a80); AX = POP(); /* 114e:25a0 pop ax */
    TR(0x13a81); WB(DS_, 0x9fc9, 0x1); /* 114e:25a1 mov byte ptr [0x9fc9], 1 */
    TR(0x13a86); WB(DS_, 0xa07f, 0x1); /* 114e:25a6 mov byte ptr [0xa07f], 1 */
    TR(0x13a8b); WB(DS_, 0xa0c6, 0x0); /* 114e:25ab mov byte ptr [0xa0c6], 0 */
    TR(0x13a90); WB(DS_, 0xa0b6, 0x0); /* 114e:25b0 mov byte ptr [0xa0b6], 0 */
    TR(0x13a95); WB(DS_, 0xa0c7, 0x0); /* 114e:25b5 mov byte ptr [0xa0c7], 0 */
    TR(0x13a9a); WB(DS_, 0xa0c8, 0x0); /* 114e:25ba mov byte ptr [0xa0c8], 0 */
    TR(0x13a9f); WB(DS_, 0xa0c5, 0x0); /* 114e:25bf mov byte ptr [0xa0c5], 0 */
    TR(0x13aa4); WB(DS_, 0xa0a0, 0x0); /* 114e:25c4 mov byte ptr [0xa0a0], 0 */
    TR(0x13aa9); SI = 0x70; /* 114e:25c9 mov si, 0x70 */
    TR(0x13aac); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:25cc mov word ptr [si - 0x62a8], 1 */
    TR(0x13ab2); SI = 0xa8; /* 114e:25d2 mov si, 0xa8 */
    TR(0x13ab5); BX = RW(DS_, 0xa0b8); /* 114e:25d5 mov bx, word ptr [0xa0b8] */
    TR(0x13ab9); BX <<= 1; /* 114e:25d9 shl bx, 1 */
    TR(0x13abb); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:25db mov di, word ptr [si - 0x62ae] */
    TR(0x13abf); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:25df mov bx, word ptr [bx + di] */
    TR(0x13ac1); PUSH(0x25e4); goto L14439; /* 114e:25e1 call 0x14439 */
L13ac4:
    TR(0x13ac4); WW(DS_, 0xa0b8, 0x1); /* 114e:25e4 mov word ptr [0xa0b8], 1 */
L13aca:
    TR(0x13aca); SI = 0x70; /* 114e:25ea mov si, 0x70 */
    TR(0x13acd); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:25ed dec byte ptr [si - 0x62a6] */
    TR(0x13ad1); if (ZF) goto L13ad6; /* 114e:25f1 je 0x13ad6 */
L13ad3:
    TR(0x13ad3); goto L13b4f; /* 114e:25f3 jmp 0x13b4f */
L13ad6:
    TR(0x13ad6); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:25f6 mov al, byte ptr [si - 0x62a5] */
    TR(0x13ada); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:25fa mov byte ptr [si - 0x62a6], al */
    TR(0x13ade); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:25fe mov bx, word ptr [si - 0x62a8] */
    TR(0x13ae2); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:2602 inc word ptr [si - 0x62a8] */
    TR(0x13ae6); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:2606 mov di, word ptr [si - 0x62ae] */
    TR(0x13aea); /* 114e:260a cmp bx, 7 */
    TR(0x13aed); if (BX < 0x7) goto L13b29; /* 114e:260d jb 0x13b29 */
L13aef:
    TR(0x13aef); /* 114e:260f cmp word ptr [0xa080], 0 */
    TR(0x13af4); if (RW(DS_, 0xa080) != 0x0) goto L13b13; /* 114e:2614 jne 0x13b13 */
L13af6:
    TR(0x13af6); WB(DS_, 0x9fc9, 0x0); /* 114e:2616 mov byte ptr [0x9fc9], 0 */
    TR(0x13afb); WW(DS_, 0xa080, 0x40); /* 114e:261b mov word ptr [0xa080], 0x40 */
    TR(0x13b01); WW(DS_, 0x9fd4, 0x108); /* 114e:2621 mov word ptr [0x9fd4], 0x108 */
    TR(0x13b07); WW(DS_, 0x9fd6, 0x40); /* 114e:2627 mov word ptr [0x9fd6], 0x40 */
    TR(0x13b0d); WW(DS_, 0x9fdc, 0x1); /* 114e:262d mov word ptr [0x9fdc], 1 */
L13b13:
    TR(0x13b13); { uint16_t a_ = RW(DS_, 0x9fd8), b_ = 0x60; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 114e:2633 cmp word ptr [0x9fd8], 0x60 */
    TR(0x13b18); if (ZF) goto L13b29; /* 114e:2638 je 0x13b29 */
L13b1a:
    TR(0x13b1a); if (!CF && !ZF) goto L13b24; /* 114e:263a ja 0x13b24 */
L13b1c:
    TR(0x13b1c); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + 0x4)); /* 114e:263c add word ptr [0x9fd8], 4 */
    TR(0x13b21); goto L13b29; /* 114e:2641 jmp 0x13b29 */
L13b24:
    TR(0x13b24); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) - 0x4)); /* 114e:2644 sub word ptr [0x9fd8], 4 */
L13b29:
    TR(0x13b29); BX <<= 1; /* 114e:2649 shl bx, 1 */
    TR(0x13b2b); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:264b mov bx, word ptr [bx + di] */
    TR(0x13b2d); BX |= BX; /* 114e:264d or bx, bx */
    TR(0x13b2f); if ((uint16_t)BX != 0) goto L13b4c; /* 114e:264f jne 0x13b4c */
L13b31:
    TR(0x13b31); /* 114e:2651 cmp word ptr [0x9fe0], 0 */
    TR(0x13b36); if (RW(DS_, 0x9fe0) != 0x0) goto L13b3e; /* 114e:2656 jne 0x13b3e */
L13b38:
    TR(0x13b38); WW(DS_, 0x9fd8, 0x60); /* 114e:2658 mov word ptr [0x9fd8], 0x60 */
L13b3e:
    TR(0x13b3e); WW(DS_, 0x9fdc, 0x10); /* 114e:265e mov word ptr [0x9fdc], 0x10 */
    TR(0x13b44); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:2664 mov word ptr [si - 0x62a8], 1 */
    TR(0x13b4a); BX = RW(DS_, DI); /* 114e:266a mov bx, word ptr [di] */
L13b4c:
    TR(0x13b4c); PUSH(0x266f); goto L14439; /* 114e:266c call 0x14439 */
L13b4f:
    TR(0x13b4f); /* 114e:266f cmp word ptr [0xa080], 0 */
    TR(0x13b54); if (RW(DS_, 0xa080) != 0x0) goto L13b59; /* 114e:2674 jne 0x13b59 */
L13b56:
    TR(0x13b56); goto L13cff; /* 114e:2676 jmp 0x13cff */
L13b59:
    TR(0x13b59); /* 114e:2679 cmp byte ptr [0xa0a0], 0 */
    TR(0x13b5e); if (RB(DS_, 0xa0a0) == 0x0) goto L13bc3; /* 114e:267e je 0x13bc3 */
L13b60:
    TR(0x13b60); BL = RB(DS_, 0xa0a0); /* 114e:2680 mov bl, byte ptr [0xa0a0] */
    TR(0x13b64); WB(DS_, 0xa0a0, (uint8_t)(RB(DS_, 0xa0a0) + 1)); /* 114e:2684 inc byte ptr [0xa0a0] */
    TR(0x13b68); BH = 0; /* 114e:2688 xor bh, bh */
    TR(0x13b6a); BX <<= 1; /* 114e:268a shl bx, 1 */
    TR(0x13b6c); BX <<= 1; /* 114e:268c shl bx, 1 */
    TR(0x13b6e); AL = RB(DS_, 0x9bd3); /* 114e:268e mov al, byte ptr [0x9bd3] */
    TR(0x13b71); AH = 0; /* 114e:2691 xor ah, ah */
    TR(0x13b73); AX <<= 1; /* 114e:2693 shl ax, 1 */
    TR(0x13b75); DI = AX; /* 114e:2695 mov di, ax */
    TR(0x13b77); DI = RW(DS_, (uint16_t)(DI + 0x9bde)); /* 114e:2697 mov di, word ptr [di - 0x6422] */
    TR(0x13b7b); AX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:269b mov ax, word ptr [bx + di] */
    TR(0x13b7d); AX |= AX; /* 114e:269d or ax, ax */
    TR(0x13b7f); if ((uint16_t)AX != 0) goto L13b9e; /* 114e:269f jne 0x13b9e */
L13b81:
    TR(0x13b81); WW(DS_, 0xa080, 0x0); /* 114e:26a1 mov word ptr [0xa080], 0 */
    TR(0x13b87); { uint8_t a_ = RB(DS_, 0xa0c8), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:26a7 cmp byte ptr [0xa0c8], 1 */
    TR(0x13b8c); if (ZF) goto L13b91; /* 114e:26ac je 0x13b91 */
L13b8e:
    TR(0x13b8e); goto L13db4; /* 114e:26ae jmp 0x13db4 */
L13b91:
    TR(0x13b91); WB(DS_, 0xa07f, 0x0); /* 114e:26b1 mov byte ptr [0xa07f], 0 */
    TR(0x13b96); WB(DS_, 0xa0a0, 0x0); /* 114e:26b6 mov byte ptr [0xa0a0], 0 */
    TR(0x13b9b); goto L13cff; /* 114e:26bb jmp 0x13cff */
L13b9e:
    TR(0x13b9e); PUSH(AX); /* 114e:26be push ax */
    TR(0x13b9f); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:26bf cwde  */
    TR(0x13ba0); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + AX)); /* 114e:26c0 add word ptr [0x9fd8], ax */
    TR(0x13ba4); AX = POP(); /* 114e:26c4 pop ax */
    TR(0x13ba5); AL = AH; /* 114e:26c5 mov al, ah */
    TR(0x13ba7); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:26c7 cwde  */
    TR(0x13ba8); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + AX)); /* 114e:26c8 add word ptr [0x9fda], ax */
    TR(0x13bac); AX = RW(DS_, (uint16_t)(BX + DI + 0x2)); /* 114e:26cc mov ax, word ptr [bx + di + 2] */
    TR(0x13baf); PUSH(AX); /* 114e:26cf push ax */
    TR(0x13bb0); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:26d0 cwde  */
    TR(0x13bb1); WW(DS_, 0x9fd4, (uint16_t)(RW(DS_, 0x9fd4) + AX)); /* 114e:26d1 add word ptr [0x9fd4], ax */
    TR(0x13bb5); AX = POP(); /* 114e:26d5 pop ax */
    TR(0x13bb6); AL = AH; /* 114e:26d6 mov al, ah */
    TR(0x13bb8); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:26d8 cwde  */
    TR(0x13bb9); WW(DS_, 0x9fd6, (uint16_t)(RW(DS_, 0x9fd6) + AX)); /* 114e:26d9 add word ptr [0x9fd6], ax */
    TR(0x13bbd); PUSH(0x26e0); goto L14464; /* 114e:26dd call 0x14464 */
L13bc0:
    TR(0x13bc0); goto L13cff; /* 114e:26e0 jmp 0x13cff */
L13bc3:
    TR(0x13bc3); /* 114e:26e3 cmp word ptr [0xa080], 0x8e */
    TR(0x13bc9); if (RW(DS_, 0xa080) < 0x8e) goto L13bfb; /* 114e:26e9 jb 0x13bfb */
L13bcb:
    TR(0x13bcb); PUSH(0x26ee); goto L1211a; /* 114e:26eb call 0x1211a */
L13bce:
    TR(0x13bce); /* 114e:26ee test byte ptr [0xa0c5], 1 */
    TR(0x13bd3); if ((uint8_t)(RB(DS_, 0xa0c5) & 0x1) != 0) goto L13bfb; /* 114e:26f3 jne 0x13bfb */
L13bd5:
    TR(0x13bd5); PUSH(0x26f8); goto L1214e; /* 114e:26f5 call 0x1214e */
L13bd8:
    TR(0x13bd8); /* 114e:26f8 test byte ptr [0xa0c6], 1 */
    TR(0x13bdd); if ((uint8_t)(RB(DS_, 0xa0c6) & 0x1) != 0) goto L13bfb; /* 114e:26fd jne 0x13bfb */
L13bdf:
    TR(0x13bdf); WB(DS_, 0xa0c7, 0x1); /* 114e:26ff mov byte ptr [0xa0c7], 1 */
    TR(0x13be4); SI = 0xa8; /* 114e:2704 mov si, 0xa8 */
    TR(0x13be7); AX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:2707 mov ax, word ptr [si - 0x62a8] */
    TR(0x13beb); /* 114e:270b cmp ax, 6 */
    TR(0x13bee); if (AX < 0x6) goto L13bfb; /* 114e:270e jb 0x13bfb */
L13bf0:
    TR(0x13bf0); /* 114e:2710 cmp ax, 8 */
    TR(0x13bf3); if (AX > 0x8) goto L13bfb; /* 114e:2713 ja 0x13bfb */
L13bf5:
    TR(0x13bf5); PUSH(0x2718); goto L11fca; /* 114e:2715 call 0x11fca */
L13bf8:
    TR(0x13bf8); goto L13cff; /* 114e:2718 jmp 0x13cff */
L13bfb:
    TR(0x13bfb); /* 114e:271b test byte ptr [0xa0c5], 1 */
    TR(0x13c00); if ((uint8_t)(RB(DS_, 0xa0c5) & 0x1) == 0) goto L13c1e; /* 114e:2720 je 0x13c1e */
    TR(0x13c02); WW(DS_, 0xa080, 0x0); /* 114e:2722 mov word ptr [0xa080], 0 */
    TR(0x13c08); PUSH(0x272b); goto L11ea8; /* 114e:2728 call 0x11ea8 */
L13c0b:
    TR(0x13c0b); { uint8_t a_ = RB(DS_, 0xa0c8), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:272b cmp byte ptr [0xa0c8], 1 */
    TR(0x13c10); if (!ZF) goto L13c15; /* 114e:2730 jne 0x13c15 */
    TR(0x13c12); goto L13db4; /* 114e:2732 jmp 0x13db4 */
L13c15:
    TR(0x13c15); PUSH(0x2738); goto L11f71; /* 114e:2735 call 0x11f71 */
L13c18:
    TR(0x13c18); PUSH(0x273b); goto L11ef9; /* 114e:2738 call 0x11ef9 */
L13c1b:
    TR(0x13c1b); goto L13db4; /* 114e:273b jmp 0x13db4 */
L13c1e:
    TR(0x13c1e); /* 114e:273e cmp word ptr [0xa080], 0x9e */
    TR(0x13c24); if (RW(DS_, 0xa080) < 0x9e) goto L13c56; /* 114e:2744 jb 0x13c56 */
L13c26:
    TR(0x13c26); WW(DS_, 0xa080, 0x0); /* 114e:2746 mov word ptr [0xa080], 0 */
    TR(0x13c2c); /* 114e:274c test byte ptr [0xa0c7], 1 */
    TR(0x13c31); if ((uint8_t)(RB(DS_, 0xa0c7) & 0x1) == 0) goto L13c3c; /* 114e:2751 je 0x13c3c */
L13c33:
    TR(0x13c33); PUSH(0x2756); goto L11ea8; /* 114e:2753 call 0x11ea8 */
L13c36:
    TR(0x13c36); PUSH(0x2759); goto L12169; /* 114e:2756 call 0x12169 */
L13c39:
    TR(0x13c39); goto L13cff; /* 114e:2759 jmp 0x13cff */
L13c3c:
    TR(0x13c3c); /* 114e:275c cmp byte ptr [0xa0c8], 1 */
    TR(0x13c41); if (RB(DS_, 0xa0c8) == 0x1) goto L13c4d; /* 114e:2761 je 0x13c4d */
    TR(0x13c43); PUSH(0x2766); goto L121a0; /* 114e:2763 call 0x121a0 */
L13c46:
    TR(0x13c46); /* 114e:2766 cmp byte ptr [0xa0a1], 4 */
    TR(0x13c4b); if (RB(DS_, 0xa0a1) == 0x4) goto L13c50; /* 114e:276b je 0x13c50 */
L13c4d:
    TR(0x13c4d); goto L13cff; /* 114e:276d jmp 0x13cff */
L13c50:
    TR(0x13c50); PUSH(0x2773); goto L11ef9; /* 114e:2770 call 0x11ef9 */
L13c53:
    TR(0x13c53); goto L13db4; /* 114e:2773 jmp 0x13db4 */
L13c56:
    TR(0x13c56); /* 114e:2776 cmp word ptr [0xa080], 0 */
    TR(0x13c5b); if (RW(DS_, 0xa080) != 0x0) goto L13c60; /* 114e:277b jne 0x13c60 */
    TR(0x13c5d); goto L13cff; /* 114e:277d jmp 0x13cff */
L13c60:
    TR(0x13c60); WW(DS_, 0xa082, 0x6); /* 114e:2780 mov word ptr [0xa082], 6 */
    TR(0x13c66); SI = RW(DS_, 0xa0a6); /* 114e:2786 mov si, word ptr [0xa0a6] */
    TR(0x13c6a); /* 114e:278a cmp word ptr [si - 0x5f58], 1 */
    TR(0x13c6f); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L13c7a; /* 114e:278f jne 0x13c7a */
L13c71:
    TR(0x13c71); AX = RW(DS_, 0xa0b2); /* 114e:2791 mov ax, word ptr [0xa0b2] */
    TR(0x13c74); WW(DS_, 0xa082, AX); /* 114e:2794 mov word ptr [0xa082], ax */
    TR(0x13c77); goto L13c96; /* 114e:2797 jmp 0x13c96 */
L13c7a:
    TR(0x13c7a); /* 114e:279a test byte ptr [0xa069], 1 */
    TR(0x13c7f); if ((uint8_t)(RB(DS_, 0xa069) & 0x1) == 0) goto L13c89; /* 114e:279f je 0x13c89 */
L13c81:
    TR(0x13c81); WW(DS_, 0xa082, 0x4); /* 114e:27a1 mov word ptr [0xa082], 4 */
    TR(0x13c87); goto L13c96; /* 114e:27a7 jmp 0x13c96 */
L13c89:
    TR(0x13c89); /* 114e:27a9 test byte ptr [0xa06a], 1 */
    TR(0x13c8e); if ((uint8_t)(RB(DS_, 0xa06a) & 0x1) == 0) goto L13c96; /* 114e:27ae je 0x13c96 */
L13c90:
    TR(0x13c90); WW(DS_, 0xa082, 0x8); /* 114e:27b0 mov word ptr [0xa082], 8 */
L13c96:
    TR(0x13c96); BX = RW(DS_, 0xa082); /* 114e:27b6 mov bx, word ptr [0xa082] */
    TR(0x13c9a); BX += RW(DS_, 0xa080); /* 114e:27ba add bx, word ptr [0xa080] */
    TR(0x13c9e); WW(DS_, 0xa080, BX); /* 114e:27be mov word ptr [0xa080], bx */
    TR(0x13ca2); WW(DS_, 0x9fd6, BX); /* 114e:27c2 mov word ptr [0x9fd6], bx */
    TR(0x13ca6); DX = 0x0; /* 114e:27c6 mov dx, 0 */
    TR(0x13ca9); SI = RW(DS_, 0xa0a6); /* 114e:27c9 mov si, word ptr [0xa0a6] */
    TR(0x13cad); /* 114e:27cd cmp word ptr [si - 0x5f58], 1 */
    TR(0x13cb2); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L13cc9; /* 114e:27d2 jne 0x13cc9 */
L13cb4:
    TR(0x13cb4); /* 114e:27d4 cmp word ptr [0xa0b4], 0 */
    TR(0x13cb9); if (RW(DS_, 0xa0b4) == 0x0) goto L13cdd; /* 114e:27d9 je 0x13cdd */
L13cbb:
    TR(0x13cbb); AX = 0x5; /* 114e:27db mov ax, 5 */
    TR(0x13cbe); PUSH(0x27e1); goto L16066; /* 114e:27de call 0x16066 */
L13cc1:
    TR(0x13cc1); AX -= 0x2; /* 114e:27e1 sub ax, 2 */
    TR(0x13cc4); DX = AX; /* 114e:27e4 mov dx, ax */
    TR(0x13cc6); goto L13cdd; /* 114e:27e6 jmp 0x13cdd */
L13cc9:
    TR(0x13cc9); /* 114e:27e9 test byte ptr [0xa06b], 1 */
    TR(0x13cce); if ((uint8_t)(RB(DS_, 0xa06b) & 0x1) == 0) goto L13cd3; /* 114e:27ee je 0x13cd3 */
L13cd0:
    TR(0x13cd0); DX = 0xfffe; /* 114e:27f0 mov dx, 0xfffe */
L13cd3:
    TR(0x13cd3); /* 114e:27f3 test byte ptr [0xa06c], 1 */
    TR(0x13cd8); if ((uint8_t)(RB(DS_, 0xa06c) & 0x1) == 0) goto L13cdd; /* 114e:27f8 je 0x13cdd */
    TR(0x13cda); DX = 0x2; /* 114e:27fa mov dx, 2 */
L13cdd:
    TR(0x13cdd); WW(DS_, 0x9fe0, DX); /* 114e:27fd mov word ptr [0x9fe0], dx */
    TR(0x13ce1); CX = RW(DS_, 0x9fd4); /* 114e:2801 mov cx, word ptr [0x9fd4] */
    TR(0x13ce5); CX += DX; /* 114e:2805 add cx, dx */
    TR(0x13ce7); /* 114e:2807 cmp cx, 0xf0 */
    TR(0x13ceb); if (CX > 0xf0) goto L13cf2; /* 114e:280b ja 0x13cf2 */
    TR(0x13ced); CX = 0xf0; /* 114e:280d mov cx, 0xf0 */
    TR(0x13cf0); goto L13cfb; /* 114e:2810 jmp 0x13cfb */
L13cf2:
    TR(0x13cf2); /* 114e:2812 cmp cx, 0x120 */
    TR(0x13cf6); if (CX < 0x120) goto L13cfb; /* 114e:2816 jb 0x13cfb */
    TR(0x13cf8); CX = 0x120; /* 114e:2818 mov cx, 0x120 */
L13cfb:
    TR(0x13cfb); WW(DS_, 0x9fd4, CX); /* 114e:281b mov word ptr [0x9fd4], cx */
L13cff:
    TR(0x13cff); /* 114e:281f cmp byte ptr [0xa0a2], 3 */
    TR(0x13d04); if (RB(DS_, 0xa0a2) != 0x3) goto L13d13; /* 114e:2824 jne 0x13d13 */
L13d06:
    TR(0x13d06); SI = 0x38; /* 114e:2826 mov si, 0x38 */
    TR(0x13d09); /* 114e:2829 cmp word ptr [si - 0x62a8], 1 */
    TR(0x13d0e); if (RW(DS_, (uint16_t)(SI + 0x9d58)) != 0x1) goto L13d13; /* 114e:282e jne 0x13d13 */
L13d10:
    TR(0x13d10); PUSH(0x2833); goto L11eb8; /* 114e:2830 call 0x11eb8 */
L13d13:
    TR(0x13d13); { uint8_t a_ = RB(DS_, 0xa084), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 114e:2833 test byte ptr [0xa084], 1 */
    TR(0x13d18); if (!ZF) goto L13d83; /* 114e:2838 jne 0x13d83 */
L13d1a:
    TR(0x13d1a); SI = RW(DS_, 0xa0a4); /* 114e:283a mov si, word ptr [0xa0a4] */
    TR(0x13d1e); /* 114e:283e cmp word ptr [si - 0x5f58], 1 */
    TR(0x13d23); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L13d64; /* 114e:2843 jne 0x13d64 */
L13d25:
    TR(0x13d25); { uint16_t a_ = RW(DS_, 0xa080), b_ = 0x7a; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2845 cmp word ptr [0xa080], 0x7a */
    TR(0x13d2a); if (!CF && !ZF) goto L13d2f; /* 114e:284a ja 0x13d2f */
L13d2c:
    TR(0x13d2c); goto L13db4; /* 114e:284c jmp 0x13db4 */
L13d2f:
    TR(0x13d2f); { uint8_t a_ = RB(DS_, 0xa0b6), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:284f cmp byte ptr [0xa0b6], 0 */
    TR(0x13d34); if (ZF) goto L13d39; /* 114e:2854 je 0x13d39 */
L13d36:
    TR(0x13d36); goto L13db4; /* 114e:2856 jmp 0x13db4 */
L13d39:
    TR(0x13d39); WB(DS_, 0xa0b6, 0x1); /* 114e:2859 mov byte ptr [0xa0b6], 1 */
    TR(0x13d3e); PUSH(0x2861); goto L1214e; /* 114e:285e call 0x1214e */
L13d41:
    TR(0x13d41); /* 114e:2861 cmp byte ptr [0xa0c6], 0 */
    TR(0x13d46); if (RB(DS_, 0xa0c6) != 0x0) goto L13d56; /* 114e:2866 jne 0x13d56 */
L13d48:
    TR(0x13d48); AX = 0x6; /* 114e:2868 mov ax, 6 */
    TR(0x13d4b); PUSH(0x286e); goto L16066; /* 114e:286b call 0x16066 */
L13d4e:
    TR(0x13d4e); { uint16_t a_ = AX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:286e cmp ax, 0 */
    TR(0x13d51); if (!ZF) goto L13d6b; /* 114e:2871 jne 0x13d6b */
L13d53:
    TR(0x13d53); goto L13db4; /* 114e:2873 jmp 0x13db4 */
L13d56:
    TR(0x13d56); AX = 0x3; /* 114e:2876 mov ax, 3 */
    TR(0x13d59); PUSH(0x287c); goto L16066; /* 114e:2879 call 0x16066 */
L13d5c:
    TR(0x13d5c); { uint16_t a_ = AX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:287c cmp ax, 0 */
    TR(0x13d5f); if (!ZF) goto L13db4; /* 114e:287f jne 0x13db4 */
    TR(0x13d61); goto L13d6b; /* 114e:2881 jmp 0x13d6b */
L13d64:
    TR(0x13d64); { uint8_t a_ = RB(DS_, 0xa06d), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:2884 test byte ptr [0xa06d], 1 */
    TR(0x13d69); if (ZF) goto L13db4; /* 114e:2889 je 0x13db4 */
L13d6b:
    TR(0x13d6b); WB(DS_, 0xa084, 0x1); /* 114e:288b mov byte ptr [0xa084], 1 */
    TR(0x13d70); WB(DS_, 0xa0c7, 0x1); /* 114e:2890 mov byte ptr [0xa0c7], 1 */
    TR(0x13d75); WB(DS_, 0xa0c8, 0x0); /* 114e:2895 mov byte ptr [0xa0c8], 0 */
    TR(0x13d7a); SI = 0xa8; /* 114e:289a mov si, 0xa8 */
    TR(0x13d7d); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:289d mov word ptr [si - 0x62a8], 1 */
L13d83:
    TR(0x13d83); SI = 0xa8; /* 114e:28a3 mov si, 0xa8 */
    TR(0x13d86); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:28a6 dec byte ptr [si - 0x62a6] */
    TR(0x13d8a); if (!ZF) goto L13db4; /* 114e:28aa jne 0x13db4 */
L13d8c:
    TR(0x13d8c); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:28ac mov al, byte ptr [si - 0x62a5] */
    TR(0x13d90); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:28b0 mov byte ptr [si - 0x62a6], al */
    TR(0x13d94); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:28b4 mov bx, word ptr [si - 0x62a8] */
    TR(0x13d98); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:28b8 inc word ptr [si - 0x62a8] */
    TR(0x13d9c); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:28bc mov di, word ptr [si - 0x62ae] */
    TR(0x13da0); BX <<= 1; /* 114e:28c0 shl bx, 1 */
    TR(0x13da2); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:28c2 mov bx, word ptr [bx + di] */
    TR(0x13da4); BX |= BX; /* 114e:28c4 or bx, bx */
    TR(0x13da6); if ((uint16_t)BX != 0) goto L13db1; /* 114e:28c6 jne 0x13db1 */
L13da8:
    TR(0x13da8); WW(DS_, (uint16_t)(SI + 0x9d58), 0x2); /* 114e:28c8 mov word ptr [si - 0x62a8], 2 */
    TR(0x13dae); BX = RW(DS_, (uint16_t)(DI + 0x2)); /* 114e:28ce mov bx, word ptr [di + 2] */
L13db1:
    TR(0x13db1); PUSH(0x28d4); goto L14439; /* 114e:28d1 call 0x14439 */
L13db4:
    TR(0x13db4); SI = POP(); /* 114e:28d4 pop si */
    TR(0x13db5); DX = POP(); /* 114e:28d5 pop dx */
    TR(0x13db6); CX = POP(); /* 114e:28d6 pop cx */
    TR(0x13db7); BX = POP(); /* 114e:28d7 pop bx */
    TR(0x13db8); AX = POP(); /* 114e:28d8 pop ax */
    TR(0x13db9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:28d9 ret  */

/* ---- f_114e_28da */
L13dba:
    TR(0x13dba); { uint8_t a_ = RB(DS_, 0xa0c9), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:28da test byte ptr [0xa0c9], 1 */
    TR(0x13dbf); if (!ZF) goto L13dc4; /* 114e:28df jne 0x13dc4 */
L13dc1:
    TR(0x13dc1); goto L13e4a; /* 114e:28e1 jmp 0x13e4a */
L13dc4:
    TR(0x13dc4); /* 114e:28e4 test byte ptr [0xa07f], 1 */
    TR(0x13dc9); if ((uint8_t)(RB(DS_, 0xa07f) & 0x1) == 0) goto L13e0e; /* 114e:28e9 je 0x13e0e */
L13dcb:
    TR(0x13dcb); /* 114e:28eb cmp word ptr [0xa07c], 1 */
    TR(0x13dd0); if (RW(DS_, 0xa07c) == 0x1) goto L13dd9; /* 114e:28f0 je 0x13dd9 */
L13dd2:
    TR(0x13dd2); SI = 0x1; /* 114e:28f2 mov si, 1 */
    TR(0x13dd5); CF = 1; /* 114e:28f5 stc  */
    TR(0x13dd6); PUSH(0x28f9); goto L15dd2; /* 114e:28f6 call 0x15dd2 */
L13dd9:
    TR(0x13dd9); SI = 0x0; /* 114e:28f9 mov si, 0 */
    TR(0x13ddc); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:28fc dec byte ptr [si - 0x62a6] */
    TR(0x13de0); if (!ZF) goto L13e0e; /* 114e:2900 jne 0x13e0e */
L13de2:
    TR(0x13de2); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:2902 mov al, byte ptr [si - 0x62a5] */
    TR(0x13de6); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:2906 mov byte ptr [si - 0x62a6], al */
    TR(0x13dea); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:290a mov bx, word ptr [si - 0x62a8] */
    TR(0x13dee); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:290e inc word ptr [si - 0x62a8] */
    TR(0x13df2); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:2912 mov di, word ptr [si - 0x62ae] */
    TR(0x13df6); BX <<= 1; /* 114e:2916 shl bx, 1 */
    TR(0x13df8); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:2918 mov bx, word ptr [bx + di] */
    TR(0x13dfa); BX |= BX; /* 114e:291a or bx, bx */
    TR(0x13dfc); if ((uint16_t)BX != 0) goto L13e0b; /* 114e:291c jne 0x13e0b */
L13dfe:
    TR(0x13dfe); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:291e mov word ptr [si - 0x62a8], 1 */
    TR(0x13e04); WB(DS_, 0xa07f, 0x0); /* 114e:2924 mov byte ptr [0xa07f], 0 */
    TR(0x13e09); BX = RW(DS_, DI); /* 114e:2929 mov bx, word ptr [di] */
L13e0b:
    TR(0x13e0b); PUSH(0x292e); goto L14425; /* 114e:292b call 0x14425 */
L13e0e:
    TR(0x13e0e); { uint8_t a_ = RB(DS_, 0xa084), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:292e test byte ptr [0xa084], 1 */
    TR(0x13e13); if (ZF) goto L13e4a; /* 114e:2933 je 0x13e4a */
L13e15:
    TR(0x13e15); SI = 0x38; /* 114e:2935 mov si, 0x38 */
    TR(0x13e18); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2938 dec byte ptr [si - 0x62a6] */
    TR(0x13e1c); if (!ZF) goto L13e4a; /* 114e:293c jne 0x13e4a */
L13e1e:
    TR(0x13e1e); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:293e mov al, byte ptr [si - 0x62a5] */
    TR(0x13e22); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:2942 mov byte ptr [si - 0x62a6], al */
    TR(0x13e26); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:2946 mov bx, word ptr [si - 0x62a8] */
    TR(0x13e2a); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:294a inc word ptr [si - 0x62a8] */
    TR(0x13e2e); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:294e mov di, word ptr [si - 0x62ae] */
    TR(0x13e32); BX <<= 1; /* 114e:2952 shl bx, 1 */
    TR(0x13e34); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:2954 mov bx, word ptr [bx + di] */
    TR(0x13e36); BX |= BX; /* 114e:2956 or bx, bx */
    TR(0x13e38); if ((uint16_t)BX != 0) goto L13e47; /* 114e:2958 jne 0x13e47 */
L13e3a:
    TR(0x13e3a); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:295a mov word ptr [si - 0x62a8], 1 */
    TR(0x13e40); WB(DS_, 0xa084, 0x0); /* 114e:2960 mov byte ptr [0xa084], 0 */
    TR(0x13e45); BX = RW(DS_, DI); /* 114e:2965 mov bx, word ptr [di] */
L13e47:
    TR(0x13e47); PUSH(0x296a); goto L14425; /* 114e:2967 call 0x14425 */
L13e4a:
    TR(0x13e4a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:296a ret  */

/* ---- f_114e_296b */
L13e4b:
    TR(0x13e4b); { uint16_t a_ = RW(DS_, 0x9d94), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:296b cmp word ptr [0x9d94], 0 */
    TR(0x13e50); if (ZF) goto L13e74; /* 114e:2970 je 0x13e74 */
    TR(0x13e52); { uint16_t a_ = RW(DS_, 0x9d8c), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2972 cmp word ptr [0x9d8c], 0 */
    TR(0x13e57); if (ZF) goto L13e74; /* 114e:2977 je 0x13e74 */
    TR(0x13e59); { uint8_t a_ = RB(DS_, 0xa0c3), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2979 cmp byte ptr [0xa0c3], 0 */
    TR(0x13e5e); if (!ZF) goto L13e74; /* 114e:297e jne 0x13e74 */
    TR(0x13e60); { uint8_t a_ = RB(DS_, 0xa0c2), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2980 cmp byte ptr [0xa0c2], 0 */
    TR(0x13e65); if (!ZF) goto L13e74; /* 114e:2985 jne 0x13e74 */
    TR(0x13e67); SI = RW(DS_, 0xa0d7); /* 114e:2987 mov si, word ptr [0xa0d7] */
    TR(0x13e6b); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e35)), b_ = 0x18; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:298b cmp byte ptr [si - 0x61cb], 0x18 */
    TR(0x13e70); if (CF) goto L13e74; /* 114e:2990 jb 0x13e74 */
    TR(0x13e72); CF = 1; /* 114e:2992 stc  */
    TR(0x13e73); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2993 ret  */
L13e74:
    TR(0x13e74); CF = 0; /* 114e:2994 clc  */
    TR(0x13e75); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2995 ret  */

/* ---- f_114e_2996 */
L13e76:
    TR(0x13e76); WB(DS_, 0xa06b, 0x0); /* 114e:2996 mov byte ptr [0xa06b], 0 */
    TR(0x13e7b); WB(DS_, 0xa06c, 0x0); /* 114e:299b mov byte ptr [0xa06c], 0 */
    TR(0x13e80); WB(DS_, 0xa069, 0x0); /* 114e:29a0 mov byte ptr [0xa069], 0 */
    TR(0x13e85); WB(DS_, 0xa06a, 0x0); /* 114e:29a5 mov byte ptr [0xa06a], 0 */
    TR(0x13e8a); SI = 0x0; /* 114e:29aa mov si, 0 */
    TR(0x13e8d); AX = RW(DS_, 0x9d94); /* 114e:29ad mov ax, word ptr [0x9d94] */
    TR(0x13e90); AX -= 0x4; /* 114e:29b0 sub ax, 4 */
    TR(0x13e93); /* 114e:29b3 cmp ax, word ptr [si - 0x62a4] */
    TR(0x13e97); if (AX > RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L13eaa; /* 114e:29b7 ja 0x13eaa */
    TR(0x13e99); AX += 0x8; /* 114e:29b9 add ax, 8 */
    TR(0x13e9c); /* 114e:29bc cmp ax, word ptr [si - 0x62a4] */
    TR(0x13ea0); if (AX >= RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L13eaf; /* 114e:29c0 jae 0x13eaf */
    TR(0x13ea2); WB(DS_, 0xa06b, 0x1); /* 114e:29c2 mov byte ptr [0xa06b], 1 */
    TR(0x13ea7); goto L13eaf; /* 114e:29c7 jmp 0x13eaf */
L13eaa:
    TR(0x13eaa); WB(DS_, 0xa06c, 0x1); /* 114e:29ca mov byte ptr [0xa06c], 1 */
L13eaf:
    TR(0x13eaf); AX = RW(DS_, 0x9d96); /* 114e:29cf mov ax, word ptr [0x9d96] */
    TR(0x13eb2); AX -= 0x4; /* 114e:29d2 sub ax, 4 */
    TR(0x13eb5); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:29d5 cmp ax, word ptr [si - 0x62a2] */
    TR(0x13eb9); if (!CF && !ZF) goto L13ecc; /* 114e:29d9 ja 0x13ecc */
    TR(0x13ebb); AX += 0x8; /* 114e:29db add ax, 8 */
    TR(0x13ebe); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:29de cmp ax, word ptr [si - 0x62a2] */
    TR(0x13ec2); if (!CF) goto L13ed1; /* 114e:29e2 jae 0x13ed1 */
    TR(0x13ec4); WB(DS_, 0xa069, 0x1); /* 114e:29e4 mov byte ptr [0xa069], 1 */
    TR(0x13ec9); goto L13ed1; /* 114e:29e9 jmp 0x13ed1 */
L13ecc:
    TR(0x13ecc); WB(DS_, 0xa06a, 0x1); /* 114e:29ec mov byte ptr [0xa06a], 1 */
L13ed1:
    TR(0x13ed1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:29f1 ret  */

/* ---- f_114e_29f2 */
L13ed2:
    TR(0x13ed2); WB(DS_, 0xa06b, 0x0); /* 114e:29f2 mov byte ptr [0xa06b], 0 */
    TR(0x13ed7); WB(DS_, 0xa06c, 0x0); /* 114e:29f7 mov byte ptr [0xa06c], 0 */
    TR(0x13edc); WB(DS_, 0xa069, 0x0); /* 114e:29fc mov byte ptr [0xa069], 0 */
    TR(0x13ee1); WB(DS_, 0xa06a, 0x0); /* 114e:2a01 mov byte ptr [0xa06a], 0 */
    TR(0x13ee6); SI = RW(DS_, 0xa07a); /* 114e:2a06 mov si, word ptr [0xa07a] */
    TR(0x13eea); SI--; /* 114e:2a0a dec si */
    TR(0x13eeb); SI <<= 1; /* 114e:2a0b shl si, 1 */
    TR(0x13eed); SI <<= 1; /* 114e:2a0d shl si, 1 */
    TR(0x13eef); AX = RW(DS_, (uint16_t)(SI + 0xa87b)); /* 114e:2a0f mov ax, word ptr [si - 0x5785] */
    TR(0x13ef3); BX = RW(DS_, (uint16_t)(SI + 0xa87d)); /* 114e:2a13 mov bx, word ptr [si - 0x5783] */
    TR(0x13ef7); SI = 0x0; /* 114e:2a17 mov si, 0 */
    TR(0x13efa); AX -= 0x4; /* 114e:2a1a sub ax, 4 */
    TR(0x13efd); /* 114e:2a1d cmp ax, word ptr [si - 0x62a4] */
    TR(0x13f01); if (AX > RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L13f14; /* 114e:2a21 ja 0x13f14 */
L13f03:
    TR(0x13f03); AX += 0x8; /* 114e:2a23 add ax, 8 */
    TR(0x13f06); /* 114e:2a26 cmp ax, word ptr [si - 0x62a4] */
    TR(0x13f0a); if (AX >= RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L13f19; /* 114e:2a2a jae 0x13f19 */
    TR(0x13f0c); WB(DS_, 0xa06b, 0x1); /* 114e:2a2c mov byte ptr [0xa06b], 1 */
    TR(0x13f11); goto L13f19; /* 114e:2a31 jmp 0x13f19 */
L13f14:
    TR(0x13f14); WB(DS_, 0xa06c, 0x1); /* 114e:2a34 mov byte ptr [0xa06c], 1 */
L13f19:
    TR(0x13f19); BX -= 0x4; /* 114e:2a39 sub bx, 4 */
    TR(0x13f1c); { uint16_t a_ = BX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2a3c cmp bx, word ptr [si - 0x62a2] */
    TR(0x13f20); if (!CF && !ZF) goto L13f33; /* 114e:2a40 ja 0x13f33 */
    TR(0x13f22); BX += 0x8; /* 114e:2a42 add bx, 8 */
    TR(0x13f25); { uint16_t a_ = BX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2a45 cmp bx, word ptr [si - 0x62a2] */
    TR(0x13f29); if (!CF) goto L13f38; /* 114e:2a49 jae 0x13f38 */
    TR(0x13f2b); WB(DS_, 0xa069, 0x1); /* 114e:2a4b mov byte ptr [0xa069], 1 */
    TR(0x13f30); goto L13f38; /* 114e:2a50 jmp 0x13f38 */
L13f33:
    TR(0x13f33); WB(DS_, 0xa06a, 0x1); /* 114e:2a53 mov byte ptr [0xa06a], 1 */
L13f38:
    TR(0x13f38); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a58 ret  */

/* ---- f_114e_2a60 */
L13f40:
    TR(0x13f40); AL = RB(DS_, 0x9d86); /* 114e:2a60 mov al, byte ptr [0x9d86] */
    TR(0x13f43); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 114e:2a63 or al, al */
    TR(0x13f45); if (ZF) goto L13f51; /* 114e:2a65 je 0x13f51 */
L13f47:
    TR(0x13f47); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:2a67 cwde  */
    TR(0x13f48); PUSH(0x2a6b); goto L16066; /* 114e:2a68 call 0x16066 */
L13f4b:
    TR(0x13f4b); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 114e:2a6b or ax, ax */
    TR(0x13f4d); if (!ZF) goto L13f51; /* 114e:2a6d jne 0x13f51 */
    TR(0x13f4f); CF = 1; /* 114e:2a6f stc  */
    TR(0x13f50); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a70 ret  */
L13f51:
    TR(0x13f51); CF = 0; /* 114e:2a71 clc  */
    TR(0x13f52); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a72 ret  */
L13f53:
    TR(0x13f53); WW(DS_, 0xa962, (uint16_t)(0u - RW(DS_, 0xa962))); /* 114e:2a73 neg word ptr [0xa962] */
    TR(0x13f57); WW(DS_, 0xa964, 0x1); /* 114e:2a77 mov word ptr [0xa964], 1 */
    TR(0x13f5d); { uint16_t a_ = RW(DS_, 0xa97a), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2a7d cmp word ptr [0xa97a], 0 */
    TR(0x13f62); if (ZF) goto L13f79; /* 114e:2a82 je 0x13f79 */
    TR(0x13f64); { uint8_t a_ = RB(DS_, 0xa99c), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:2a84 test byte ptr [0xa99c], 1 */
    TR(0x13f69); if (!ZF) goto L13f72; /* 114e:2a89 jne 0x13f72 */
    TR(0x13f6b); WW(DS_, 0xa95a, 0x5); /* 114e:2a8b mov word ptr [0xa95a], 5 */
    TR(0x13f71); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a91 ret  */
L13f72:
    TR(0x13f72); WW(DS_, 0xa95c, 0x5); /* 114e:2a92 mov word ptr [0xa95c], 5 */
    TR(0x13f78); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a98 ret  */
L13f79:
    TR(0x13f79); WW(DS_, 0xa95a, 0x5); /* 114e:2a99 mov word ptr [0xa95a], 5 */
    TR(0x13f7f); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2a9f ret  */
L13f80:
    TR(0x13f80); WW(DS_, 0xa962, (uint16_t)(0u - RW(DS_, 0xa962))); /* 114e:2aa0 neg word ptr [0xa962] */
    TR(0x13f84); WW(DS_, 0xa964, 0x1); /* 114e:2aa4 mov word ptr [0xa964], 1 */
    TR(0x13f8a); { uint16_t a_ = RW(DS_, 0xa97a), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2aaa cmp word ptr [0xa97a], 0 */
    TR(0x13f8f); if (ZF) goto L13fa6; /* 114e:2aaf je 0x13fa6 */
    TR(0x13f91); { uint8_t a_ = RB(DS_, 0xa99c), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:2ab1 test byte ptr [0xa99c], 1 */
    TR(0x13f96); if (!ZF) goto L13f9f; /* 114e:2ab6 jne 0x13f9f */
    TR(0x13f98); WW(DS_, 0xa95a, 0x5); /* 114e:2ab8 mov word ptr [0xa95a], 5 */
    TR(0x13f9e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2abe ret  */
L13f9f:
    TR(0x13f9f); WW(DS_, 0xa95c, 0x5); /* 114e:2abf mov word ptr [0xa95c], 5 */
    TR(0x13fa5); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2ac5 ret  */
L13fa6:
    TR(0x13fa6); WW(DS_, 0xa95a, 0x5); /* 114e:2ac6 mov word ptr [0xa95a], 5 */
    TR(0x13fac); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2acc ret  */

/* ---- f_114e_2acd */
L13fad:
    TR(0x13fad); { uint8_t a_ = RB(DS_, 0xa06a), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 114e:2acd test byte ptr [0xa06a], 1 */
    TR(0x13fb2); if (!ZF) goto L13fb7; /* 114e:2ad2 jne 0x13fb7 */
L13fb4:
    TR(0x13fb4); goto L140dd; /* 114e:2ad4 jmp 0x140dd */
L13fb7:
    TR(0x13fb7); PUSH(0x2ada); goto L140df; /* 114e:2ad7 call 0x140df */
L13fba:
    TR(0x13fba); if (CF) goto L13fbf; /* 114e:2ada jb 0x13fbf */
L13fbc:
    TR(0x13fbc); goto L140dd; /* 114e:2adc jmp 0x140dd */
L13fbf:
    TR(0x13fbf); DI = 0xa7fa; /* 114e:2adf mov di, 0xa7fa */
    TR(0x13fc2); /* 114e:2ae2 cmp word ptr [0xa07a], 1 */
    TR(0x13fc7); if (RW(DS_, 0xa07a) == 0x1) goto L13fda; /* 114e:2ae7 je 0x13fda */
    TR(0x13fc9); /* 114e:2ae9 cmp word ptr [0xa07a], 2 */
    TR(0x13fce); if (RW(DS_, 0xa07a) == 0x2) goto L13fda; /* 114e:2aee je 0x13fda */
    TR(0x13fd0); DI = 0xa802; /* 114e:2af0 mov di, 0xa802 */
    TR(0x13fd3); /* 114e:2af3 cmp word ptr [0xa07a], 5 */
    TR(0x13fd8); if (RW(DS_, 0xa07a) != 0x5) goto L13fdd; /* 114e:2af8 jne 0x13fdd */
L13fda:
    TR(0x13fda); goto L140af; /* 114e:2afa jmp 0x140af */
L13fdd:
    TR(0x13fdd); /* 114e:2afd cmp word ptr [0x9e82], -1 */
    TR(0x13fe2); if (RW(DS_, 0x9e82) == 0xffff) goto L14014; /* 114e:2b02 je 0x14014 */
    TR(0x13fe4); SI = RW(DS_, 0x9e82); /* 114e:2b04 mov si, word ptr [0x9e82] */
    TR(0x13fe8); /* 114e:2b08 cmp word ptr [si - 0x61ce], -1 */
    TR(0x13fed); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L14014; /* 114e:2b0d je 0x14014 */
    TR(0x13fef); /* 114e:2b0f cmp byte ptr [si - 0x61c9], 1 */
    TR(0x13ff4); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L14000; /* 114e:2b14 jne 0x14000 */
    TR(0x13ff6); /* 114e:2b16 cmp byte ptr [si - 0x61cc], 1 */
    TR(0x13ffb); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x1) goto L14000; /* 114e:2b1b jne 0x14000 */
    TR(0x13ffd); goto L140af; /* 114e:2b1d jmp 0x140af */
L14000:
    TR(0x14000); /* 114e:2b20 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x14005); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L14014; /* 114e:2b25 jne 0x14014 */
    TR(0x14007); /* 114e:2b27 cmp byte ptr [si - 0x61cc], 0 */
    TR(0x1400c); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x0) goto L14014; /* 114e:2b2c jne 0x14014 */
    TR(0x1400e); DI = 0xa7fa; /* 114e:2b2e mov di, 0xa7fa */
    TR(0x14011); goto L140af; /* 114e:2b31 jmp 0x140af */
L14014:
    TR(0x14014); /* 114e:2b34 cmp word ptr [0x9e84], -1 */
    TR(0x14019); if (RW(DS_, 0x9e84) == 0xffff) goto L14049; /* 114e:2b39 je 0x14049 */
    TR(0x1401b); SI = RW(DS_, 0x9e84); /* 114e:2b3b mov si, word ptr [0x9e84] */
    TR(0x1401f); /* 114e:2b3f cmp word ptr [si - 0x61ce], -1 */
    TR(0x14024); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L14049; /* 114e:2b44 je 0x14049 */
    TR(0x14026); /* 114e:2b46 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x1402b); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L14036; /* 114e:2b4b jne 0x14036 */
    TR(0x1402d); /* 114e:2b4d cmp byte ptr [si - 0x61cc], 1 */
    TR(0x14032); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x1) goto L14036; /* 114e:2b52 jne 0x14036 */
    TR(0x14034); goto L140af; /* 114e:2b54 jmp 0x140af */
L14036:
    TR(0x14036); /* 114e:2b56 cmp byte ptr [si - 0x61c9], 2 */
    TR(0x1403b); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L14049; /* 114e:2b5b jne 0x14049 */
    TR(0x1403d); /* 114e:2b5d cmp byte ptr [si - 0x61cc], 0 */
    TR(0x14042); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x0) goto L14049; /* 114e:2b62 jne 0x14049 */
    TR(0x14044); DI = 0xa7fa; /* 114e:2b64 mov di, 0xa7fa */
    TR(0x14047); goto L140af; /* 114e:2b67 jmp 0x140af */
L14049:
    TR(0x14049); /* 114e:2b69 cmp word ptr [0x9e86], -1 */
    TR(0x1404e); if (RW(DS_, 0x9e86) == 0xffff) goto L1407e; /* 114e:2b6e je 0x1407e */
    TR(0x14050); SI = RW(DS_, 0x9e86); /* 114e:2b70 mov si, word ptr [0x9e86] */
    TR(0x14054); /* 114e:2b74 cmp word ptr [si - 0x61ce], -1 */
    TR(0x14059); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L1407e; /* 114e:2b79 je 0x1407e */
    TR(0x1405b); /* 114e:2b7b cmp byte ptr [si - 0x61c9], 1 */
    TR(0x14060); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L1406b; /* 114e:2b80 jne 0x1406b */
    TR(0x14062); /* 114e:2b82 cmp byte ptr [si - 0x61cc], 1 */
    TR(0x14067); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x1) goto L1406b; /* 114e:2b87 jne 0x1406b */
    TR(0x14069); goto L140af; /* 114e:2b89 jmp 0x140af */
L1406b:
    TR(0x1406b); /* 114e:2b8b cmp byte ptr [si - 0x61c9], 2 */
    TR(0x14070); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L1407e; /* 114e:2b90 jne 0x1407e */
    TR(0x14072); /* 114e:2b92 cmp byte ptr [si - 0x61cc], 0 */
    TR(0x14077); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x0) goto L1407e; /* 114e:2b97 jne 0x1407e */
    TR(0x14079); DI = 0xa7fa; /* 114e:2b99 mov di, 0xa7fa */
    TR(0x1407c); goto L140af; /* 114e:2b9c jmp 0x140af */
L1407e:
    TR(0x1407e); /* 114e:2b9e cmp word ptr [0x9e88], -1 */
    TR(0x14083); if (RW(DS_, 0x9e88) == 0xffff) goto L140af; /* 114e:2ba3 je 0x140af */
    TR(0x14085); SI = RW(DS_, 0x9e88); /* 114e:2ba5 mov si, word ptr [0x9e88] */
    TR(0x14089); /* 114e:2ba9 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1408e); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L140af; /* 114e:2bae je 0x140af */
    TR(0x14090); /* 114e:2bb0 cmp byte ptr [si - 0x61c9], 1 */
    TR(0x14095); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x1) goto L1409e; /* 114e:2bb5 jne 0x1409e */
    TR(0x14097); /* 114e:2bb7 cmp byte ptr [si - 0x61cc], 1 */
    TR(0x1409c); if (RB(DS_, (uint16_t)(SI + 0x9e34)) == 0x1) goto L140af; /* 114e:2bbc je 0x140af */
L1409e:
    TR(0x1409e); /* 114e:2bbe cmp byte ptr [si - 0x61c9], 2 */
    TR(0x140a3); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x2) goto L140af; /* 114e:2bc3 jne 0x140af */
    TR(0x140a5); /* 114e:2bc5 cmp byte ptr [si - 0x61cc], 0 */
    TR(0x140aa); if (RB(DS_, (uint16_t)(SI + 0x9e34)) != 0x0) goto L140af; /* 114e:2bca jne 0x140af */
    TR(0x140ac); DI = 0xa7fa; /* 114e:2bcc mov di, 0xa7fa */
L140af:
    TR(0x140af); SI = 0x0; /* 114e:2bcf mov si, 0 */
    TR(0x140b2); AL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:2bd2 mov al, byte ptr [si - 0x6277] */
    TR(0x140b6); PUSH(0x2bd9); goto L11b43; /* 114e:2bd6 call 0x11b43 */
L140b9:
    TR(0x140b9); WB(DS_, 0xa736, AL); /* 114e:2bd9 mov byte ptr [0xa736], al */
    TR(0x140bc); WB(DS_, 0xa737, AH); /* 114e:2bdc mov byte ptr [0xa737], ah */
    TR(0x140c0); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:2be0 mov word ptr [si - 0x62a8], 1 */
    TR(0x140c6); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:2be6 mov byte ptr [si - 0x62a6], 1 */
    TR(0x140cb); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:2beb mov byte ptr [si - 0x62a5], 1 */
    TR(0x140d0); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:2bf0 mov byte ptr [si - 0x629c], 1 */
    TR(0x140d5); WB(DS_, 0xa0d1, 0x1); /* 114e:2bf5 mov byte ptr [0xa0d1], 1 */
    TR(0x140da); CF = 1; /* 114e:2bfa stc  */
    TR(0x140db); goto L140de; /* 114e:2bfb jmp 0x140de */
L140dd:
    TR(0x140dd); CF = 0; /* 114e:2bfd clc  */
L140de:
    TR(0x140de); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2bfe ret  */

/* ---- f_114e_2bff */
L140df:
    TR(0x140df); BX = RW(DS_, 0xa07a); /* 114e:2bff mov bx, word ptr [0xa07a] */
    TR(0x140e3); BX--; /* 114e:2c03 dec bx */
    TR(0x140e4); CX = BX; /* 114e:2c04 mov cx, bx */
    TR(0x140e6); BX <<= 1; /* 114e:2c06 shl bx, 1 */
    TR(0x140e8); BX <<= 1; /* 114e:2c08 shl bx, 1 */
    TR(0x140ea); BX <<= 1; /* 114e:2c0a shl bx, 1 */
    TR(0x140ec); AX = RW(DS_, 0x9d5c); /* 114e:2c0c mov ax, word ptr [0x9d5c] */
    TR(0x140ef); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + 0xa1a4)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c0f cmp ax, word ptr [bx - 0x5e5c] */
    TR(0x140f3); if (CF) goto L1410c; /* 114e:2c13 jb 0x1410c */
L140f5:
    TR(0x140f5); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + 0xa1a6)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c15 cmp ax, word ptr [bx - 0x5e5a] */
    TR(0x140f9); if (!CF && !ZF) goto L1410c; /* 114e:2c19 ja 0x1410c */
L140fb:
    TR(0x140fb); AX = RW(DS_, 0x9d5e); /* 114e:2c1b mov ax, word ptr [0x9d5e] */
    TR(0x140fe); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + 0xa1a8)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c1e cmp ax, word ptr [bx - 0x5e58] */
    TR(0x14102); if (CF) goto L1410c; /* 114e:2c22 jb 0x1410c */
L14104:
    TR(0x14104); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + 0xa1aa)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c24 cmp ax, word ptr [bx - 0x5e56] */
    TR(0x14108); if (!CF && !ZF) goto L1410c; /* 114e:2c28 ja 0x1410c */
L1410a:
    TR(0x1410a); CF = 1; /* 114e:2c2a stc  */
    TR(0x1410b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2c2b ret  */
L1410c:
    TR(0x1410c); CF = 0; /* 114e:2c2c clc  */
    TR(0x1410d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2c2d ret  */

/* ---- f_114e_2c2e */
L1410e:
    TR(0x1410e); PUSH(0x2c31); goto L140df; /* 114e:2c2e call 0x140df */
L14111:
    TR(0x14111); if (CF) goto L14116; /* 114e:2c31 jb 0x14116 */
L14113:
    TR(0x14113); goto L141a1; /* 114e:2c33 jmp 0x141a1 */
L14116:
    TR(0x14116); CL--; /* 114e:2c36 dec cl */
    TR(0x14118); /* 114e:2c38 cmp cl, 2 */
    TR(0x1411b); if ((int8_t)CL < (int8_t)0x2) goto L14122; /* 114e:2c3b jl 0x14122 */
    TR(0x1411d); CL--; /* 114e:2c3d dec cl */
    TR(0x1411f); goto L14129; /* 114e:2c3f jmp 0x14129 */
L14122:
    TR(0x14122); /* 114e:2c42 cmp cl, 0xff */
    TR(0x14125); if (CL != 0xff) goto L14129; /* 114e:2c45 jne 0x14129 */
L14127:
    TR(0x14127); CL = 0x3; /* 114e:2c47 mov cl, 3 */
L14129:
    TR(0x14129); /* 114e:2c49 cmp word ptr [0x9e82], -1 */
    TR(0x1412e); if (RW(DS_, 0x9e82) == 0xffff) goto L14141; /* 114e:2c4e je 0x14141 */
L14130:
    TR(0x14130); SI = RW(DS_, 0x9e82); /* 114e:2c50 mov si, word ptr [0x9e82] */
    TR(0x14134); /* 114e:2c54 cmp word ptr [si - 0x61ce], -1 */
    TR(0x14139); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L14141; /* 114e:2c59 je 0x14141 */
L1413b:
    TR(0x1413b); /* 114e:2c5b cmp byte ptr [si - 0x61c9], cl */
    TR(0x1413f); if (RB(DS_, (uint16_t)(SI + 0x9e37)) == CL) goto L14189; /* 114e:2c5f je 0x14189 */
L14141:
    TR(0x14141); /* 114e:2c61 cmp word ptr [0x9e84], -1 */
    TR(0x14146); if (RW(DS_, 0x9e84) == 0xffff) goto L14159; /* 114e:2c66 je 0x14159 */
    TR(0x14148); SI = RW(DS_, 0x9e84); /* 114e:2c68 mov si, word ptr [0x9e84] */
    TR(0x1414c); /* 114e:2c6c cmp word ptr [si - 0x61ce], -1 */
    TR(0x14151); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L14159; /* 114e:2c71 je 0x14159 */
    TR(0x14153); /* 114e:2c73 cmp byte ptr [si - 0x61c9], cl */
    TR(0x14157); if (RB(DS_, (uint16_t)(SI + 0x9e37)) == CL) goto L14189; /* 114e:2c77 je 0x14189 */
L14159:
    TR(0x14159); /* 114e:2c79 cmp word ptr [0x9e86], -1 */
    TR(0x1415e); if (RW(DS_, 0x9e86) == 0xffff) goto L14171; /* 114e:2c7e je 0x14171 */
    TR(0x14160); SI = RW(DS_, 0x9e86); /* 114e:2c80 mov si, word ptr [0x9e86] */
    TR(0x14164); /* 114e:2c84 cmp word ptr [si - 0x61ce], -1 */
    TR(0x14169); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L14171; /* 114e:2c89 je 0x14171 */
    TR(0x1416b); /* 114e:2c8b cmp byte ptr [si - 0x61c9], cl */
    TR(0x1416f); if (RB(DS_, (uint16_t)(SI + 0x9e37)) == CL) goto L14189; /* 114e:2c8f je 0x14189 */
L14171:
    TR(0x14171); { uint16_t a_ = RW(DS_, 0x9e88), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c91 cmp word ptr [0x9e88], -1 */
    TR(0x14176); if (ZF) goto L141a1; /* 114e:2c96 je 0x141a1 */
    TR(0x14178); SI = RW(DS_, 0x9e88); /* 114e:2c98 mov si, word ptr [0x9e88] */
    TR(0x1417c); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2c9c cmp word ptr [si - 0x61ce], -1 */
    TR(0x14181); if (ZF) goto L141a1; /* 114e:2ca1 je 0x141a1 */
    TR(0x14183); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = CL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ca3 cmp byte ptr [si - 0x61c9], cl */
    TR(0x14187); if (!ZF) goto L141a1; /* 114e:2ca7 jne 0x141a1 */
L14189:
    TR(0x14189); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e34)), b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ca9 cmp byte ptr [si - 0x61cc], 0xff */
    TR(0x1418e); if (!ZF) goto L141a1; /* 114e:2cae jne 0x141a1 */
L14190:
    TR(0x14190); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e35)), b_ = 0x2e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2cb0 cmp word ptr [si - 0x61cb], 0x2e */
    TR(0x14195); if (!CF && !ZF) goto L141a1; /* 114e:2cb5 ja 0x141a1 */
L14197:
    TR(0x14197); WB(DS_, 0xa0c4, 0x1); /* 114e:2cb7 mov byte ptr [0xa0c4], 1 */
    TR(0x1419c); PUSH(0x2cbf); goto L141a3; /* 114e:2cbc call 0x141a3 */
L1419f:
    TR(0x1419f); CF = 1; /* 114e:2cbf stc  */
    TR(0x141a0); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2cc0 ret  */
L141a1:
    TR(0x141a1); CF = 0; /* 114e:2cc1 clc  */
    TR(0x141a2); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2cc2 ret  */

/* ---- f_114e_2cc3 */
L141a3:
    TR(0x141a3); PUSH(SI); /* 114e:2cc3 push si */
    TR(0x141a4); WB(DS_, 0x9fdf, 0x0); /* 114e:2cc4 mov byte ptr [0x9fdf], 0 */
    TR(0x141a9); PUSH(0x2ccc); goto L11e47; /* 114e:2cc9 call 0x11e47 */
L141ac:
    TR(0x141ac); PUSH(0x2ccf); goto L11d50; /* 114e:2ccc call 0x11d50 */
L141af:
    TR(0x141af); PUSH(0x2cd2); goto L16656; /* 114e:2ccf call 0x16656 */
L141b2:
    TR(0x141b2); PUSH(AX); /* 114e:2cd2 push ax */
    TR(0x141b3); PUSH(BX); /* 114e:2cd3 push bx */
    TR(0x141b4); PUSH(DX); /* 114e:2cd4 push dx */
    TR(0x141b5); PUSH(SI); /* 114e:2cd5 push si */
    TR(0x141b6); DH = 0x17; /* 114e:2cd6 mov dh, 0x17 */
    TR(0x141b8); DL = 0x3; /* 114e:2cd8 mov dl, 3 */
    TR(0x141ba); SI = 0xa13d; /* 114e:2cda lea si, [0xa13d] */
    TR(0x141be); BL = 0x3; /* 114e:2cde mov bl, 3 */
    TR(0x141c0); PUSH(0x2ce3); goto L17ec0; /* 114e:2ce0 call 0x17ec0 */
L141c3:
    TR(0x141c3); SI = POP(); /* 114e:2ce3 pop si */
    TR(0x141c4); DX = POP(); /* 114e:2ce4 pop dx */
    TR(0x141c5); BX = POP(); /* 114e:2ce5 pop bx */
    TR(0x141c6); AX = POP(); /* 114e:2ce6 pop ax */
    TR(0x141c7); SI = POP(); /* 114e:2ce7 pop si */
    TR(0x141c8); { uint8_t a_ = RB(DS_, 0xa0c4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ce8 cmp byte ptr [0xa0c4], 0 */
    TR(0x141cd); if (!ZF) goto L141d2; /* 114e:2ced jne 0x141d2 */
    TR(0x141cf); PUSH(0x2cf2); goto L1539b; /* 114e:2cef call 0x1539b */
L141d2:
    TR(0x141d2); PUSH(SI); /* 114e:2cf2 push si */
    TR(0x141d3); WW(DS_, (uint16_t)(SI + 0x9e35), 0x0); /* 114e:2cf3 mov word ptr [si - 0x61cb], 0 */
    TR(0x141d9); WW(DS_, (uint16_t)(SI + 0x9e32), 0xffff); /* 114e:2cf9 mov word ptr [si - 0x61ce], 0xffff */
    TR(0x141df); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:2cff mov ax, word ptr [si - 0x61c4] */
    TR(0x141e3); WW(DS_, 0x9fc3, AX); /* 114e:2d03 mov word ptr [0x9fc3], ax */
    TR(0x141e6); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:2d06 mov ax, word ptr [si - 0x61c2] */
    TR(0x141ea); WW(DS_, 0x9fc5, AX); /* 114e:2d0a mov word ptr [0x9fc5], ax */
    TR(0x141ed); BX = RW(DS_, (uint16_t)(SI + 0x9e32)); /* 114e:2d0d mov bx, word ptr [si - 0x61ce] */
    TR(0x141f1); CF = 0; /* 114e:2d11 clc  */
    TR(0x141f2); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:2d12 mov al, byte ptr [si - 0x61bf] */
    TR(0x141f6); PUSH(0x2d19); goto L153f0; /* 114e:2d16 call 0x153f0 */
L141f9:
    TR(0x141f9); AL = RB(DS_, 0x9d89); /* 114e:2d19 mov al, byte ptr [0x9d89] */
    TR(0x141fc); SI = 0x0; /* 114e:2d1c mov si, 0 */
    TR(0x141ff); DI = 0xa7ba; /* 114e:2d1f mov di, 0xa7ba */
    TR(0x14202); PUSH(0x2d25); goto L11b43; /* 114e:2d22 call 0x11b43 */
L14205:
    TR(0x14205); WB(DS_, 0xa736, AL); /* 114e:2d25 mov byte ptr [0xa736], al */
    TR(0x14208); WB(DS_, 0xa737, AH); /* 114e:2d28 mov byte ptr [0xa737], ah */
    TR(0x1420c); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:2d2c mov byte ptr [si - 0x629c], 0xff */
    TR(0x14211); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:2d31 mov byte ptr [si - 0x62a6], 1 */
    TR(0x14216); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:2d36 mov byte ptr [si - 0x62a5], 1 */
    TR(0x1421b); SI = POP(); /* 114e:2d3b pop si */
    TR(0x1421c); /* 114e:2d3c cmp byte ptr [0x9fcb], 1 */
    TR(0x14221); if (RB(DS_, 0x9fcb) == 0x1) goto L14266; /* 114e:2d41 je 0x14266 */
L14223:
    TR(0x14223); AL = RB(DS_, 0x9dc1); /* 114e:2d43 mov al, byte ptr [0x9dc1] */
    TR(0x14226); /* 114e:2d46 cmp al, byte ptr [si - 0x61be] */
    TR(0x1422a); if (AL != RB(DS_, (uint16_t)(SI + 0x9e42))) goto L14260; /* 114e:2d4a jne 0x14260 */
L1422c:
    TR(0x1422c); AX = RW(DS_, 0x9d94); /* 114e:2d4c mov ax, word ptr [0x9d94] */
    TR(0x1422f); AX |= RW(DS_, 0x9d96); /* 114e:2d4f or ax, word ptr [0x9d96] */
    TR(0x14233); if ((uint16_t)AX != 0) goto L1423e; /* 114e:2d53 jne 0x1423e */
L14235:
    TR(0x14235); WW(DS_, 0x9d8c, 0x0); /* 114e:2d55 mov word ptr [0x9d8c], 0 */
    TR(0x1423b); goto L14260; /* 114e:2d5b jmp 0x14260 */
L1423e:
    TR(0x1423e); AL = RB(DS_, 0x9dc1); /* 114e:2d5e mov al, byte ptr [0x9dc1] */
    TR(0x14241); SI = 0x38; /* 114e:2d61 mov si, 0x38 */
    TR(0x14244); DI = 0xa7c2; /* 114e:2d64 mov di, 0xa7c2 */
    TR(0x14247); PUSH(0x2d6a); goto L11b43; /* 114e:2d67 call 0x11b43 */
L1424a:
    TR(0x1424a); WB(DS_, 0xa738, AL); /* 114e:2d6a mov byte ptr [0xa738], al */
    TR(0x1424d); WB(DS_, 0xa739, AH); /* 114e:2d6d mov byte ptr [0xa739], ah */
    TR(0x14251); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:2d71 mov byte ptr [si - 0x62a6], 1 */
    TR(0x14256); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:2d76 mov byte ptr [si - 0x62a5], 1 */
    TR(0x1425b); WB(DS_, 0xa0c2, 0x1); /* 114e:2d7b mov byte ptr [0xa0c2], 1 */
L14260:
    TR(0x14260); CX = 0x10; /* 114e:2d80 mov cx, 0x10 */
    TR(0x14263); goto L1427d; /* 114e:2d83 jmp 0x1427d */
L14266:
    TR(0x14266); WB(DS_, 0x9e34, 0x0); /* 114e:2d86 mov byte ptr [0x9e34], 0 */
    TR(0x1426b); WB(DS_, 0x9e48, 0x0); /* 114e:2d8b mov byte ptr [0x9e48], 0 */
    TR(0x14270); WB(DS_, 0x9e5c, 0x0); /* 114e:2d90 mov byte ptr [0x9e5c], 0 */
    TR(0x14275); WB(DS_, 0x9e70, 0x0); /* 114e:2d95 mov byte ptr [0x9e70], 0 */
    TR(0x1427a); CX = 0x90; /* 114e:2d9a mov cx, 0x90 */
L1427d:
    TR(0x1427d); PUSH(CX); /* 114e:2d9d push cx */
L1427e:
    TR(0x1427e); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:2d9e test byte ptr [0xabc4], 1 */
    TR(0x14283); if (ZF) { POLL_POINT(0x2d9e); goto L1427e; } /* 114e:2da3 je 0x1427e */
L14285:
    TR(0x14285); WB(DS_, 0xabc4, 0x0); /* 114e:2da5 mov byte ptr [0xabc4], 0 */
    TR(0x1428a); PUSH(0x2dad); goto L144e5; /* 114e:2daa call 0x144e5 */
L1428d:
    TR(0x1428d); PUSH(0x2db0); goto L1457a; /* 114e:2dad call 0x1457a */
L14290:
    TR(0x14290); PUSH(0x2db3); goto L12374; /* 114e:2db0 call 0x12374 */
L14293:
    TR(0x14293); PUSH(0x2db6); goto L12892; /* 114e:2db3 call 0x12892 */
L14296:
    TR(0x14296); PUSH(0x2db9); goto L16656; /* 114e:2db6 call 0x16656 */
L14299:
    TR(0x14299); CX = POP(); /* 114e:2db9 pop cx */
    TR(0x1429a); if (--CX) goto L1427d; /* 114e:2dba loop 0x1427d */
L1429c:
    TR(0x1429c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2dbc ret  */

/* ---- f_114e_2dbd */
L1429d:
    TR(0x1429d); { uint8_t a_ = RB(DS_, 0xa0c3), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2dbd cmp byte ptr [0xa0c3], 1 */
    TR(0x142a2); if (ZF) goto L142ba; /* 114e:2dc2 je 0x142ba */
L142a4:
    TR(0x142a4); { uint8_t a_ = RB(DS_, 0xa0c2), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2dc4 cmp byte ptr [0xa0c2], 1 */
    TR(0x142a9); if (ZF) goto L142ba; /* 114e:2dc9 je 0x142ba */
L142ab:
    TR(0x142ab); PUSH(0x2dce); goto L14313; /* 114e:2dcb call 0x14313 */
L142ae:
    TR(0x142ae); if (!CF) goto L142ba; /* 114e:2dce jae 0x142ba */
    TR(0x142b0); WB(DS_, 0xa0c4, 0x0); /* 114e:2dd0 mov byte ptr [0xa0c4], 0 */
    TR(0x142b5); PUSH(0x2dd8); goto L141a3; /* 114e:2dd5 call 0x141a3 */
L142b8:
    TR(0x142b8); CF = 1; /* 114e:2dd8 stc  */
    TR(0x142b9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2dd9 ret  */
L142ba:
    TR(0x142ba); CF = 0; /* 114e:2dda clc  */
    TR(0x142bb); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2ddb ret  */

/* ---- f_114e_2ddc */
L142bc:
    TR(0x142bc); WB(DS_, 0xa0a3, (uint8_t)(RB(DS_, 0xa0a3) + 1)); /* 114e:2ddc inc byte ptr [0xa0a3] */
    TR(0x142c0); { uint8_t a_ = RB(DS_, 0xa0a3), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2de0 cmp byte ptr [0xa0a3], 3 */
    TR(0x142c5); if (ZF) goto L142c9; /* 114e:2de5 je 0x142c9 */
L142c7:
    TR(0x142c7); CF = 0; /* 114e:2de7 clc  */
    TR(0x142c8); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2de8 ret  */
L142c9:
    TR(0x142c9); WB(DS_, 0xa9a6, 0x33); /* 114e:2de9 mov byte ptr [0xa9a6], 0x33 */
    TR(0x142ce); PUSH(AX); /* 114e:2dee push ax */
    TR(0x142cf); PUSH(BX); /* 114e:2def push bx */
    TR(0x142d0); PUSH(DX); /* 114e:2df0 push dx */
    TR(0x142d1); PUSH(SI); /* 114e:2df1 push si */
    TR(0x142d2); DH = 0x4; /* 114e:2df2 mov dh, 4 */
    TR(0x142d4); DL = 0x25; /* 114e:2df4 mov dl, 0x25 */
    TR(0x142d6); SI = 0xa9a6; /* 114e:2df6 lea si, [0xa9a6] */
    TR(0x142da); BL = 0x3; /* 114e:2dfa mov bl, 3 */
    TR(0x142dc); PUSH(0x2dff); goto L17ec0; /* 114e:2dfc call 0x17ec0 */
L142df:
    TR(0x142df); SI = POP(); /* 114e:2dff pop si */
    TR(0x142e0); DX = POP(); /* 114e:2e00 pop dx */
    TR(0x142e1); BX = POP(); /* 114e:2e01 pop bx */
    TR(0x142e2); AX = POP(); /* 114e:2e02 pop ax */
    TR(0x142e3); PUSH(AX); /* 114e:2e03 push ax */
    TR(0x142e4); PUSH(BX); /* 114e:2e04 push bx */
    TR(0x142e5); PUSH(DX); /* 114e:2e05 push dx */
    TR(0x142e6); PUSH(SI); /* 114e:2e06 push si */
    TR(0x142e7); DH = 0x17; /* 114e:2e07 mov dh, 0x17 */
    TR(0x142e9); DL = 0x3; /* 114e:2e09 mov dl, 3 */
    TR(0x142eb); SI = 0xa148; /* 114e:2e0b lea si, [0xa148] */
    TR(0x142ef); BL = 0x3; /* 114e:2e0f mov bl, 3 */
    TR(0x142f1); PUSH(0x2e14); goto L17ec0; /* 114e:2e11 call 0x17ec0 */
L142f4:
    TR(0x142f4); SI = POP(); /* 114e:2e14 pop si */
    TR(0x142f5); DX = POP(); /* 114e:2e15 pop dx */
    TR(0x142f6); BX = POP(); /* 114e:2e16 pop bx */
    TR(0x142f7); AX = POP(); /* 114e:2e17 pop ax */
    TR(0x142f8); CX = 0x24; /* 114e:2e18 mov cx, 0x24 */
L142fb:
    TR(0x142fb); { uint8_t a_ = RB(DS_, 0xabc4), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:2e1b test byte ptr [0xabc4], 1 */
    TR(0x14300); if (ZF) { POLL_POINT(0x2e1b); goto L142fb; } /* 114e:2e20 je 0x142fb */
L14302:
    TR(0x14302); WB(DS_, 0xabc4, 0x0); /* 114e:2e22 mov byte ptr [0xabc4], 0 */
    TR(0x14307); PUSH(CX); /* 114e:2e27 push cx */
    TR(0x14308); PUSH(0x2e2b); goto L12374; /* 114e:2e28 call 0x12374 */
L1430b:
    TR(0x1430b); CX = POP(); /* 114e:2e2b pop cx */
    TR(0x1430c); if (--CX) goto L142fb; /* 114e:2e2c loop 0x142fb */
L1430e:
    TR(0x1430e); PUSH(0x2e31); goto L121d7; /* 114e:2e2e call 0x121d7 */
L14311:
    TR(0x14311); CF = 1; /* 114e:2e31 stc  */
    TR(0x14312); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2e32 ret  */

/* ---- f_114e_2e33 */
L14313:
    TR(0x14313); { uint16_t a_ = RW(DS_, 0x9d8c), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:2e33 cmp word ptr [0x9d8c], 0 */
    TR(0x14318); if (ZF) goto L14330; /* 114e:2e38 je 0x14330 */
L1431a:
    TR(0x1431a); AX = RW(DS_, 0x9d94); /* 114e:2e3a mov ax, word ptr [0x9d94] */
    TR(0x1431d); { uint16_t a_ = AX, b_ = RW(DS_, 0x9d96); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 114e:2e3d or ax, word ptr [0x9d96] */
    TR(0x14321); if (ZF) goto L14330; /* 114e:2e41 je 0x14330 */
L14323:
    TR(0x14323); AL = RB(DS_, 0x9d9a); /* 114e:2e43 mov al, byte ptr [0x9d9a] */
    TR(0x14326); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2e46 cmp al, 3 */
    TR(0x14328); if (CF) goto L14330; /* 114e:2e48 jb 0x14330 */
L1432a:
    TR(0x1432a); { uint8_t a_ = AL, b_ = 0x2e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2e4a cmp al, 0x2e */
    TR(0x1432c); if (!CF && !ZF) goto L14330; /* 114e:2e4c ja 0x14330 */
L1432e:
    TR(0x1432e); goto L14334; /* 114e:2e4e jmp 0x14334 */
L14330:
    TR(0x14330); CF = 0; /* 114e:2e50 clc  */
    TR(0x14331); goto L143c9; /* 114e:2e51 jmp 0x143c9 */
L14334:
    TR(0x14334); AX = RW(DS_, 0x9d5c); /* 114e:2e54 mov ax, word ptr [0x9d5c] */
    TR(0x14337); AL -= RB(DS_, 0x9d60); /* 114e:2e57 sub al, byte ptr [0x9d60] */
    TR(0x1433b); WB(DS_, 0x9d65, AL); /* 114e:2e5b mov byte ptr [0x9d65], al */
    TR(0x1433e); AL += RB(DS_, 0x9d6e); /* 114e:2e5e add al, byte ptr [0x9d6e] */
    TR(0x14342); WB(DS_, 0x9d67, AL); /* 114e:2e62 mov byte ptr [0x9d67], al */
    TR(0x14345); AX = RW(DS_, 0x9d6c); /* 114e:2e65 mov ax, word ptr [0x9d6c] */
    TR(0x14348); WB(DS_, 0x9d68, AL); /* 114e:2e68 mov byte ptr [0x9d68], al */
    TR(0x1434b); AL -= RB(DS_, 0x9d6f); /* 114e:2e6b sub al, byte ptr [0x9d6f] */
    TR(0x1434f); WB(DS_, 0x9d66, AL); /* 114e:2e6f mov byte ptr [0x9d66], al */
    TR(0x14352); AX = RW(DS_, 0x9d94); /* 114e:2e72 mov ax, word ptr [0x9d94] */
    TR(0x14355); AL -= RB(DS_, 0x9d98); /* 114e:2e75 sub al, byte ptr [0x9d98] */
    TR(0x14359); WB(DS_, 0x9d9d, AL); /* 114e:2e79 mov byte ptr [0x9d9d], al */
    TR(0x1435c); AL += RB(DS_, 0x9da6); /* 114e:2e7c add al, byte ptr [0x9da6] */
    TR(0x14360); WB(DS_, 0x9d9f, AL); /* 114e:2e80 mov byte ptr [0x9d9f], al */
    TR(0x14363); AX = RW(DS_, 0x9da4); /* 114e:2e83 mov ax, word ptr [0x9da4] */
    TR(0x14366); WB(DS_, 0x9da0, AL); /* 114e:2e86 mov byte ptr [0x9da0], al */
    TR(0x14369); AL -= RB(DS_, 0x9da7); /* 114e:2e89 sub al, byte ptr [0x9da7] */
    TR(0x1436d); WB(DS_, 0x9d9e, AL); /* 114e:2e8d mov byte ptr [0x9d9e], al */
    TR(0x14370); AL = RB(DS_, 0x9d65); /* 114e:2e90 mov al, byte ptr [0x9d65] */
    TR(0x14373); WB(DS_, 0xa09c, AL); /* 114e:2e93 mov byte ptr [0xa09c], al */
    TR(0x14376); AL = RB(DS_, 0x9da6); /* 114e:2e96 mov al, byte ptr [0x9da6] */
    TR(0x14379); AL -= 0x4; /* 114e:2e99 sub al, 4 */
    TR(0x1437b); AL += RB(DS_, 0x9d67); /* 114e:2e9b add al, byte ptr [0x9d67] */
    TR(0x1437f); WB(DS_, 0xa09d, AL); /* 114e:2e9f mov byte ptr [0xa09d], al */
    TR(0x14382); AL = RB(DS_, 0x9d9f); /* 114e:2ea2 mov al, byte ptr [0x9d9f] */
    TR(0x14385); { uint8_t a_ = AL, b_ = RB(DS_, 0xa09c); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ea5 cmp al, byte ptr [0xa09c] */
    TR(0x14389); if (CF) goto L14330; /* 114e:2ea9 jb 0x14330 */
L1438b:
    TR(0x1438b); { uint8_t a_ = AL, b_ = RB(DS_, 0xa09d); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2eab cmp al, byte ptr [0xa09d] */
    TR(0x1438f); if (!CF && !ZF) goto L14330; /* 114e:2eaf ja 0x14330 */
L14391:
    TR(0x14391); /* 114e:2eb1 test byte ptr [0xa0d2], 1 */
    TR(0x14396); if ((uint8_t)(RB(DS_, 0xa0d2) & 0x1) != 0) goto L143b7; /* 114e:2eb6 jne 0x143b7 */
L14398:
    TR(0x14398); AL = RB(DS_, 0x9d68); /* 114e:2eb8 mov al, byte ptr [0x9d68] */
    TR(0x1439b); AL -= 0x4; /* 114e:2ebb sub al, 4 */
    TR(0x1439d); WB(DS_, 0xa09e, AL); /* 114e:2ebd mov byte ptr [0xa09e], al */
    TR(0x143a0); AL += 0x8; /* 114e:2ec0 add al, 8 */
    TR(0x143a2); WB(DS_, 0xa09f, AL); /* 114e:2ec2 mov byte ptr [0xa09f], al */
    TR(0x143a5); AL = RB(DS_, 0x9da0); /* 114e:2ec5 mov al, byte ptr [0x9da0] */
    TR(0x143a8); { uint8_t a_ = AL, b_ = RB(DS_, 0xa09e); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ec8 cmp al, byte ptr [0xa09e] */
    TR(0x143ac); if (CF) goto L14330; /* 114e:2ecc jb 0x14330 */
L143ae:
    TR(0x143ae); { uint8_t a_ = AL, b_ = RB(DS_, 0xa09f); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2ece cmp al, byte ptr [0xa09f] */
    TR(0x143b2); if (CF || ZF) goto L143b7; /* 114e:2ed2 jbe 0x143b7 */
L143b4:
    TR(0x143b4); goto L14330; /* 114e:2ed4 jmp 0x14330 */
L143b7:
    TR(0x143b7); { uint8_t a_ = RB(DS_, 0xa0cf), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 114e:2ed7 test byte ptr [0xa0cf], 1 */
    TR(0x143bc); if (ZF) goto L143c8; /* 114e:2edc je 0x143c8 */
    TR(0x143be); { uint8_t a_ = RB(DS_, 0xa0d1), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 114e:2ede test byte ptr [0xa0d1], 1 */
    TR(0x143c3); if (!ZF) goto L143c8; /* 114e:2ee3 jne 0x143c8 */
    TR(0x143c5); CF = 0; /* 114e:2ee5 clc  */
    TR(0x143c6); goto L143c9; /* 114e:2ee6 jmp 0x143c9 */
L143c8:
    TR(0x143c8); CF = 1; /* 114e:2ee8 stc  */
L143c9:
    TR(0x143c9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2ee9 ret  */

/* ---- f_114e_2eea */
L143ca:
    TR(0x143ca); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2eea dec byte ptr [si - 0x62a6] */
    TR(0x143ce); if (!ZF) goto L143f7; /* 114e:2eee jne 0x143f7 */
L143d0:
    TR(0x143d0); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:2ef0 mov al, byte ptr [si - 0x62a5] */
    TR(0x143d4); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:2ef4 mov byte ptr [si - 0x62a6], al */
    TR(0x143d8); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:2ef8 mov bx, word ptr [si - 0x62a8] */
    TR(0x143dc); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:2efc inc word ptr [si - 0x62a8] */
    TR(0x143e0); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:2f00 mov di, word ptr [si - 0x62ae] */
    TR(0x143e4); BX <<= 1; /* 114e:2f04 shl bx, 1 */
    TR(0x143e6); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:2f06 mov bx, word ptr [bx + di] */
    TR(0x143e8); BX |= BX; /* 114e:2f08 or bx, bx */
    TR(0x143ea); if ((uint16_t)BX != 0) goto L143f4; /* 114e:2f0a jne 0x143f4 */
L143ec:
    TR(0x143ec); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:2f0c mov word ptr [si - 0x62a8], 1 */
    TR(0x143f2); BX = RW(DS_, DI); /* 114e:2f12 mov bx, word ptr [di] */
L143f4:
    TR(0x143f4); PUSH(0x2f17); goto L14425; /* 114e:2f14 call 0x14425 */
L143f7:
    TR(0x143f7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2f17 ret  */

/* ---- f_114e_2f18 */
L143f8:
    TR(0x143f8); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:2f18 dec byte ptr [si - 0x62a6] */
    TR(0x143fc); if (ZF) goto L14401; /* 114e:2f1c je 0x14401 */
L143fe:
    TR(0x143fe); CF = 0; /* 114e:2f1e clc  */
    TR(0x143ff); goto L14424; /* 114e:2f1f jmp 0x14424 */
L14401:
    TR(0x14401); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:2f21 mov al, byte ptr [si - 0x62a5] */
    TR(0x14405); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:2f25 mov byte ptr [si - 0x62a6], al */
    TR(0x14409); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:2f29 mov bx, word ptr [si - 0x62a8] */
    TR(0x1440d); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:2f2d inc word ptr [si - 0x62a8] */
    TR(0x14411); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:2f31 mov di, word ptr [si - 0x62ae] */
    TR(0x14415); BX <<= 1; /* 114e:2f35 shl bx, 1 */
    TR(0x14417); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:2f37 mov bx, word ptr [bx + di] */
    TR(0x14419); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 114e:2f39 or bx, bx */
    TR(0x1441b); if (!ZF) goto L14420; /* 114e:2f3b jne 0x14420 */
L1441d:
    TR(0x1441d); CF = 1; /* 114e:2f3d stc  */
    TR(0x1441e); goto L14424; /* 114e:2f3e jmp 0x14424 */
L14420:
    TR(0x14420); PUSH(0x2f43); goto L14425; /* 114e:2f40 call 0x14425 */
L14423:
    TR(0x14423); CF = 0; /* 114e:2f43 clc  */
L14424:
    TR(0x14424); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2f44 ret  */

/* ---- f_114e_2f45 */
L14425:
    TR(0x14425); PUSH(ES_); /* 114e:2f45 push es */
    TR(0x14426); ES_ = RW(CS_, 0x6); /* 114e:2f46 mov es, word ptr cs:[6] */
    TR(0x1442b); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:2f4b shl bx, 1 */
    TR(0x1442d); DI = 0x0; /* 114e:2f4d mov di, 0 */
    TR(0x14430); AX = RW(ES_, (uint16_t)(BX + DI)); /* 114e:2f50 mov ax, word ptr es:[bx + di] */
    TR(0x14433); ES_ = POP(); /* 114e:2f53 pop es */
    TR(0x14434); WW(DS_, (uint16_t)(SI + 0x9d54), AX); /* 114e:2f54 mov word ptr [si - 0x62ac], ax */
    TR(0x14438); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2f58 ret  */

/* ---- f_114e_2f59 */
L14439:
    TR(0x14439); PUSH(ES_); /* 114e:2f59 push es */
    TR(0x1443a); ES_ = RW(CS_, 0x6); /* 114e:2f5a mov es, word ptr cs:[6] */
    TR(0x1443f); DI = 0x0; /* 114e:2f5f mov di, 0 */
    TR(0x14442); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:2f62 shl bx, 1 */
    TR(0x14444); DI = RW(ES_, (uint16_t)(BX + DI)); /* 114e:2f64 mov di, word ptr es:[bx + di] */
    TR(0x14447); AX = RW(ES_, DI); /* 114e:2f67 mov ax, word ptr es:[di] */
    TR(0x1444a); WB(DS_, (uint16_t)(SI + 0x9d6e), AL); /* 114e:2f6a mov byte ptr [si - 0x6292], al */
    TR(0x1444e); WB(DS_, (uint16_t)(SI + 0x9d6f), AH); /* 114e:2f6e mov byte ptr [si - 0x6291], ah */
    TR(0x14452); AX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:2f72 mov ax, word ptr es:[di + 2] */
    TR(0x14456); WB(DS_, (uint16_t)(SI + 0x9d60), AL); /* 114e:2f76 mov byte ptr [si - 0x62a0], al */
    TR(0x1445a); WB(DS_, (uint16_t)(SI + 0x9d61), AH); /* 114e:2f7a mov byte ptr [si - 0x629f], ah */
    TR(0x1445e); ES_ = POP(); /* 114e:2f7e pop es */
    TR(0x1445f); WW(DS_, (uint16_t)(SI + 0x9d54), DI); /* 114e:2f7f mov word ptr [si - 0x62ac], di */
    TR(0x14463); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:2f83 ret  */

/* ---- f_114e_2f84 */
L14464:
    TR(0x14464); WW(DS_, 0x9fe2, 0x37); /* 114e:2f84 mov word ptr [0x9fe2], 0x37 */
    TR(0x1446a); /* 114e:2f8a cmp word ptr [0xa97a], 0 */
    TR(0x1446f); if (RW(DS_, 0xa97a) == 0x0) goto L144be; /* 114e:2f8f je 0x144be */
L14471:
    TR(0x14471); /* 114e:2f91 test byte ptr [0xa99c], 1 */
    TR(0x14476); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) != 0) goto L1449b; /* 114e:2f96 jne 0x1449b */
L14478:
    TR(0x14478); BX = RW(DS_, 0xa964); /* 114e:2f98 mov bx, word ptr [0xa964] */
    TR(0x1447c); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:2f9c add word ptr [0x9e92], bx */
    TR(0x14480); WW(DS_, 0xa95a, (uint16_t)(RW(DS_, 0xa95a) - 1)); /* 114e:2fa0 dec word ptr [0xa95a] */
    TR(0x14484); AX = RW(DS_, 0xa95a); /* 114e:2fa4 mov ax, word ptr [0xa95a] */
    TR(0x14487); BX = RW(DS_, 0xa97a); /* 114e:2fa7 mov bx, word ptr [0xa97a] */
    TR(0x1448b); { uint16_t a_ = RW(DS_, 0xa97c), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97c, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:2fab add word ptr [0xa97c], bx */
    TR(0x1448f); if (!CF) goto L14499; /* 114e:2faf jae 0x14499 */
L14491:
    TR(0x14491); BX = RW(DS_, 0xa962); /* 114e:2fb1 mov bx, word ptr [0xa962] */
    TR(0x14495); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:2fb5 add word ptr [0x9e90], bx */
L14499:
    TR(0x14499); goto L144d5; /* 114e:2fb9 jmp 0x144d5 */
L1449b:
    TR(0x1449b); BX = RW(DS_, 0xa962); /* 114e:2fbb mov bx, word ptr [0xa962] */
    TR(0x1449f); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:2fbf add word ptr [0x9e90], bx */
    TR(0x144a3); WW(DS_, 0xa95c, (uint16_t)(RW(DS_, 0xa95c) - 1)); /* 114e:2fc3 dec word ptr [0xa95c] */
    TR(0x144a7); AX = RW(DS_, 0xa95c); /* 114e:2fc7 mov ax, word ptr [0xa95c] */
    TR(0x144aa); BX = RW(DS_, 0xa97a); /* 114e:2fca mov bx, word ptr [0xa97a] */
    TR(0x144ae); { uint16_t a_ = RW(DS_, 0xa97c), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97c, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:2fce add word ptr [0xa97c], bx */
    TR(0x144b2); if (!CF) goto L144bc; /* 114e:2fd2 jae 0x144bc */
L144b4:
    TR(0x144b4); BX = RW(DS_, 0xa964); /* 114e:2fd4 mov bx, word ptr [0xa964] */
    TR(0x144b8); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:2fd8 add word ptr [0x9e92], bx */
L144bc:
    TR(0x144bc); goto L144d5; /* 114e:2fdc jmp 0x144d5 */
L144be:
    TR(0x144be); BX = RW(DS_, 0xa964); /* 114e:2fde mov bx, word ptr [0xa964] */
    TR(0x144c2); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:2fe2 add word ptr [0x9e92], bx */
    TR(0x144c6); WW(DS_, 0xa95a, (uint16_t)(RW(DS_, 0xa95a) - 1)); /* 114e:2fe6 dec word ptr [0xa95a] */
    TR(0x144ca); AX = RW(DS_, 0xa95a); /* 114e:2fea mov ax, word ptr [0xa95a] */
    TR(0x144cd); BX = RW(DS_, 0xa962); /* 114e:2fed mov bx, word ptr [0xa962] */
    TR(0x144d1); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:2ff1 add word ptr [0x9e90], bx */
L144d5:
    TR(0x144d5); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 114e:2ff5 or ax, ax */
    TR(0x144d7); if (!ZF) goto L144e4; /* 114e:2ff7 jne 0x144e4 */
L144d9:
    TR(0x144d9); WW(DS_, 0x9d26, 0xff); /* 114e:2ff9 mov word ptr [0x9d26], 0xff */
    TR(0x144df); WB(DS_, 0xa0a0, 0x0); /* 114e:2fff mov byte ptr [0xa0a0], 0 */
L144e4:
    TR(0x144e4); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3004 ret  */

/* ---- f_114e_3005 */
L144e5:
    TR(0x144e5); SI = RW(DS_, 0x9e82); /* 114e:3005 mov si, word ptr [0x9e82] */
    TR(0x144e9); /* 114e:3009 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x144ee); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L144fa; /* 114e:300e jne 0x144fa */
L144f0:
    TR(0x144f0); WB(DS_, (uint16_t)(SI + 0x9e34), 0xff); /* 114e:3010 mov byte ptr [si - 0x61cc], 0xff */
    TR(0x144f5); WB(DS_, (uint16_t)(SI + 0x9e40), 0x1); /* 114e:3015 mov byte ptr [si - 0x61c0], 1 */
L144fa:
    TR(0x144fa); SI = RW(DS_, 0x9e84); /* 114e:301a mov si, word ptr [0x9e84] */
    TR(0x144fe); PUSH(0x3021); goto L1450c; /* 114e:301e call 0x1450c */
L14501:
    TR(0x14501); SI = RW(DS_, 0x9e86); /* 114e:3021 mov si, word ptr [0x9e86] */
    TR(0x14505); PUSH(0x3028); goto L1450c; /* 114e:3025 call 0x1450c */
L14508:
    TR(0x14508); SI = RW(DS_, 0x9e88); /* 114e:3028 mov si, word ptr [0x9e88] */

/* ---- f_114e_302c */
L1450c:
    TR(0x1450c); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:302c cmp si, -1 */
    TR(0x1450f); if (ZF) goto L14518; /* 114e:302f je 0x14518 */
L14511:
    TR(0x14511); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3031 cmp word ptr [si - 0x61ce], -1 */
    TR(0x14516); if (!ZF) goto L14519; /* 114e:3036 jne 0x14519 */
L14518:
    TR(0x14518); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3038 ret  */
L14519:
    TR(0x14519); DI = RW(DS_, 0x9e84); /* 114e:3039 mov di, word ptr [0x9e84] */
    TR(0x1451d); PUSH(0x3040); goto L14536; /* 114e:303d call 0x14536 */
L14520:
    TR(0x14520); DI = RW(DS_, 0x9e86); /* 114e:3040 mov di, word ptr [0x9e86] */
    TR(0x14524); PUSH(0x3047); goto L14536; /* 114e:3044 call 0x14536 */
L14527:
    TR(0x14527); DI = RW(DS_, 0x9e88); /* 114e:3047 mov di, word ptr [0x9e88] */
    TR(0x1452b); PUSH(0x304e); goto L14536; /* 114e:304b call 0x14536 */
L1452e:
    TR(0x1452e); DI = RW(DS_, 0x9e82); /* 114e:304e mov di, word ptr [0x9e82] */
    TR(0x14532); PUSH(0x3055); goto L14536; /* 114e:3052 call 0x14536 */
L14535:
    TR(0x14535); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3055 ret  */

/* ---- f_114e_3056 */
L14536:
    TR(0x14536); { uint16_t a_ = SI, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3056 cmp si, di */
    TR(0x14538); if (ZF) goto L14579; /* 114e:3058 je 0x14579 */
L1453a:
    TR(0x1453a); { uint16_t a_ = DI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:305a cmp di, -1 */
    TR(0x1453d); if (ZF) goto L14579; /* 114e:305d je 0x14579 */
L1453f:
    TR(0x1453f); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:305f cmp word ptr [di - 0x61ce], -1 */
    TR(0x14544); if (ZF) goto L14579; /* 114e:3064 je 0x14579 */
L14546:
    TR(0x14546); AL = RB(DS_, (uint16_t)(SI + 0x9e37)); /* 114e:3066 mov al, byte ptr [si - 0x61c9] */
    TR(0x1454a); /* 114e:306a cmp al, byte ptr [di - 0x61c9] */
    TR(0x1454e); if (AL != RB(DS_, (uint16_t)(DI + 0x9e37))) goto L14563; /* 114e:306e jne 0x14563 */
L14550:
    TR(0x14550); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x9e35)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3070 cmp word ptr [di - 0x61cb], 0 */
    TR(0x14555); if (!ZF) goto L14563; /* 114e:3075 jne 0x14563 */
L14557:
    TR(0x14557); WB(DS_, (uint16_t)(SI + 0x9e34), 0xff); /* 114e:3077 mov byte ptr [si - 0x61cc], 0xff */
    TR(0x1455c); WB(DS_, (uint16_t)(SI + 0x9e40), 0x1); /* 114e:307c mov byte ptr [si - 0x61c0], 1 */
    TR(0x14561); AX = POP(); /* 114e:3081 pop ax */
    TR(0x14562); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3082 ret  */
L14563:
    TR(0x14563); AL--; /* 114e:3083 dec al */
    TR(0x14565); { uint8_t a_ = AL, b_ = RB(DS_, (uint16_t)(DI + 0x9e37)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3085 cmp al, byte ptr [di - 0x61c9] */
    TR(0x14569); if (!ZF) goto L14579; /* 114e:3089 jne 0x14579 */
L1456b:
    TR(0x1456b); { uint8_t a_ = RB(DS_, (uint16_t)(DI + 0x9e34)), b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:308b cmp byte ptr [di - 0x61cc], 0xff */
    TR(0x14570); if (ZF) goto L14557; /* 114e:3090 je 0x14557 */
L14572:
    TR(0x14572); { uint8_t a_ = RB(DS_, (uint16_t)(DI + 0x9e37)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3092 cmp byte ptr [di - 0x61c9], 0 */
    TR(0x14577); if (ZF) goto L14557; /* 114e:3097 je 0x14557 */
L14579:
    TR(0x14579); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3099 ret  */

/* ---- f_114e_309a */
L1457a:
    TR(0x1457a); SI = RW(DS_, 0x9e88); /* 114e:309a mov si, word ptr [0x9e88] */
    TR(0x1457e); PUSH(0x30a1); goto L1459f; /* 114e:309e call 0x1459f */
L14581:
    TR(0x14581); WW(DS_, 0x9e88, SI); /* 114e:30a1 mov word ptr [0x9e88], si */
    TR(0x14585); SI = RW(DS_, 0x9e86); /* 114e:30a5 mov si, word ptr [0x9e86] */
    TR(0x14589); PUSH(0x30ac); goto L1459f; /* 114e:30a9 call 0x1459f */
L1458c:
    TR(0x1458c); WW(DS_, 0x9e86, SI); /* 114e:30ac mov word ptr [0x9e86], si */
    TR(0x14590); SI = RW(DS_, 0x9e84); /* 114e:30b0 mov si, word ptr [0x9e84] */
    TR(0x14594); PUSH(0x30b7); goto L1459f; /* 114e:30b4 call 0x1459f */
L14597:
    TR(0x14597); WW(DS_, 0x9e84, SI); /* 114e:30b7 mov word ptr [0x9e84], si */
    TR(0x1459b); SI = RW(DS_, 0x9e82); /* 114e:30bb mov si, word ptr [0x9e82] */

/* ---- f_114e_30bf */
L1459f:
    TR(0x1459f); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:30bf cmp si, -1 */
    TR(0x145a2); if (ZF) goto L145ab; /* 114e:30c2 je 0x145ab */
L145a4:
    TR(0x145a4); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:30c4 cmp word ptr [si - 0x61ce], -1 */
    TR(0x145a9); if (!ZF) goto L145ac; /* 114e:30c9 jne 0x145ac */
L145ab:
    TR(0x145ab); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:30cb ret  */
L145ac:
    TR(0x145ac); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e40)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:30cc cmp byte ptr [si - 0x61c0], 0 */
    TR(0x145b1); if (ZF) goto L145ab; /* 114e:30d1 je 0x145ab */
L145b3:
    TR(0x145b3); DI = RW(DS_, 0x9e84); /* 114e:30d3 mov di, word ptr [0x9e84] */
    TR(0x145b7); /* 114e:30d7 cmp si, di */
    TR(0x145b9); if (SI == DI) goto L145dc; /* 114e:30d9 je 0x145dc */
L145bb:
    TR(0x145bb); /* 114e:30db cmp di, -1 */
    TR(0x145be); if (DI == 0xffff) goto L145dc; /* 114e:30de je 0x145dc */
L145c0:
    TR(0x145c0); /* 114e:30e0 cmp word ptr [di - 0x61ce], -1 */
    TR(0x145c5); if (RW(DS_, (uint16_t)(DI + 0x9e32)) == 0xffff) goto L145dc; /* 114e:30e5 je 0x145dc */
L145c7:
    TR(0x145c7); AL = RB(DS_, (uint16_t)(DI + 0x9e37)); /* 114e:30e7 mov al, byte ptr [di - 0x61c9] */
    TR(0x145cb); /* 114e:30eb cmp al, byte ptr [si - 0x61c9] */
    TR(0x145cf); if (AL != RB(DS_, (uint16_t)(SI + 0x9e37))) goto L145dc; /* 114e:30ef jne 0x145dc */
L145d1:
    TR(0x145d1); AX = RW(DS_, (uint16_t)(DI + 0x9e35)); /* 114e:30f1 mov ax, word ptr [di - 0x61cb] */
    TR(0x145d5); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9e35)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:30f5 cmp ax, word ptr [si - 0x61cb] */
    TR(0x145d9); if (CF || ZF) goto L145dc; /* 114e:30f9 jbe 0x145dc */
    TR(0x145db); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:30fb ret  */
L145dc:
    TR(0x145dc); DI = RW(DS_, 0x9e86); /* 114e:30fc mov di, word ptr [0x9e86] */
    TR(0x145e0); /* 114e:3100 cmp si, di */
    TR(0x145e2); if (SI == DI) goto L14605; /* 114e:3102 je 0x14605 */
L145e4:
    TR(0x145e4); /* 114e:3104 cmp di, -1 */
    TR(0x145e7); if (DI == 0xffff) goto L14605; /* 114e:3107 je 0x14605 */
L145e9:
    TR(0x145e9); /* 114e:3109 cmp word ptr [di - 0x61ce], -1 */
    TR(0x145ee); if (RW(DS_, (uint16_t)(DI + 0x9e32)) == 0xffff) goto L14605; /* 114e:310e je 0x14605 */
L145f0:
    TR(0x145f0); AL = RB(DS_, (uint16_t)(DI + 0x9e37)); /* 114e:3110 mov al, byte ptr [di - 0x61c9] */
    TR(0x145f4); /* 114e:3114 cmp al, byte ptr [si - 0x61c9] */
    TR(0x145f8); if (AL != RB(DS_, (uint16_t)(SI + 0x9e37))) goto L14605; /* 114e:3118 jne 0x14605 */
L145fa:
    TR(0x145fa); AX = RW(DS_, (uint16_t)(DI + 0x9e35)); /* 114e:311a mov ax, word ptr [di - 0x61cb] */
    TR(0x145fe); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9e35)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:311e cmp ax, word ptr [si - 0x61cb] */
    TR(0x14602); if (CF || ZF) goto L14605; /* 114e:3122 jbe 0x14605 */
    TR(0x14604); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3124 ret  */
L14605:
    TR(0x14605); DI = RW(DS_, 0x9e88); /* 114e:3125 mov di, word ptr [0x9e88] */
    TR(0x14609); /* 114e:3129 cmp si, di */
    TR(0x1460b); if (SI == DI) goto L1462e; /* 114e:312b je 0x1462e */
L1460d:
    TR(0x1460d); /* 114e:312d cmp di, -1 */
    TR(0x14610); if (DI == 0xffff) goto L1462e; /* 114e:3130 je 0x1462e */
L14612:
    TR(0x14612); /* 114e:3132 cmp word ptr [di - 0x61ce], -1 */
    TR(0x14617); if (RW(DS_, (uint16_t)(DI + 0x9e32)) == 0xffff) goto L1462e; /* 114e:3137 je 0x1462e */
L14619:
    TR(0x14619); AL = RB(DS_, (uint16_t)(DI + 0x9e37)); /* 114e:3139 mov al, byte ptr [di - 0x61c9] */
    TR(0x1461d); /* 114e:313d cmp al, byte ptr [si - 0x61c9] */
    TR(0x14621); if (AL != RB(DS_, (uint16_t)(SI + 0x9e37))) goto L1462e; /* 114e:3141 jne 0x1462e */
    TR(0x14623); AX = RW(DS_, (uint16_t)(DI + 0x9e35)); /* 114e:3143 mov ax, word ptr [di - 0x61cb] */
    TR(0x14627); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9e35)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3147 cmp ax, word ptr [si - 0x61cb] */
    TR(0x1462b); if (CF || ZF) goto L1462e; /* 114e:314b jbe 0x1462e */
    TR(0x1462d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:314d ret  */
L1462e:
    TR(0x1462e); AL = RB(DS_, (uint16_t)(SI + 0x9e44)); /* 114e:314e mov al, byte ptr [si - 0x61bc] */
    TR(0x14632); WB(DS_, (uint16_t)(SI + 0x9e45), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x9e45)) + AL)); /* 114e:3152 add byte ptr [si - 0x61bb], al */
    TR(0x14636); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e45)), b_ = 0x64; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3156 cmp byte ptr [si - 0x61bb], 0x64 */
    TR(0x1463b); if (!CF) goto L1463e; /* 114e:315b jae 0x1463e */
L1463d:
    TR(0x1463d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:315d ret  */
L1463e:
    TR(0x1463e); WB(DS_, (uint16_t)(SI + 0x9e45), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x9e45)) - 0x64)); /* 114e:315e sub byte ptr [si - 0x61bb], 0x64 */
    TR(0x14643); WW(DS_, 0x9fe2, 0x37); /* 114e:3163 mov word ptr [0x9fe2], 0x37 */
    TR(0x14649); /* 114e:3169 test byte ptr [si - 0x61cc], 1 */
    TR(0x1464e); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x9e34)) & 0x1) != 0) goto L1466c; /* 114e:316e jne 0x1466c */
L14650:
    TR(0x14650); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e35)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(SI + 0x9e35), (uint16_t)r_);   SF = ((r_ >> 15) & 1); } /* 114e:3170 dec word ptr [si - 0x61cb] */
    TR(0x14654); if (!SF) goto L1465c; /* 114e:3174 jns 0x1465c */
L14656:
    TR(0x14656); WW(DS_, (uint16_t)(SI + 0x9e35), 0x0); /* 114e:3176 mov word ptr [si - 0x61cb], 0 */
L1465c:
    TR(0x1465c); AX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:317c mov ax, word ptr [si - 0x61cb] */
    TR(0x14660); AX |= AX; /* 114e:3180 or ax, ax */
    TR(0x14662); if ((uint16_t)AX != 0) goto L146bb; /* 114e:3182 jne 0x146bb */
L14664:
    TR(0x14664); WB(DS_, (uint16_t)(SI + 0x9e40), 0x0); /* 114e:3184 mov byte ptr [si - 0x61c0], 0 */
    TR(0x14669); goto L146bb; /* 114e:3189 jmp 0x146bb */
L1466c:
    TR(0x1466c); WW(DS_, (uint16_t)(SI + 0x9e35), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9e35)) + 1)); /* 114e:318c inc word ptr [si - 0x61cb] */
    TR(0x14670); AX = RW(DS_, (uint16_t)(SI + 0x9e35)); /* 114e:3190 mov ax, word ptr [si - 0x61cb] */
    TR(0x14674); /* 114e:3194 cmp ax, 0x2f */
    TR(0x14677); if (AX != 0x2f) goto L146bb; /* 114e:3197 jne 0x146bb */
L14679:
    TR(0x14679); WW(DS_, (uint16_t)(SI + 0x9e35), 0x0); /* 114e:3199 mov word ptr [si - 0x61cb], 0 */
    TR(0x1467f); WB(DS_, (uint16_t)(SI + 0x9e40), 0x0); /* 114e:319f mov byte ptr [si - 0x61c0], 0 */
    TR(0x14684); WB(DS_, (uint16_t)(SI + 0x9e34), 0x1); /* 114e:31a4 mov byte ptr [si - 0x61cc], 1 */
    TR(0x14689); WB(DS_, (uint16_t)(SI + 0x9e37), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x9e37)) + 1)); /* 114e:31a9 inc byte ptr [si - 0x61c9] */
    TR(0x1468d); /* 114e:31ad cmp byte ptr [si - 0x61c9], 4 */
    TR(0x14692); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x4) goto L146b8; /* 114e:31b2 jne 0x146b8 */
L14694:
    TR(0x14694); PUSH(0x31b7); goto L146dc; /* 114e:31b4 call 0x146dc */
L14697:
    TR(0x14697); AX = RW(DS_, (uint16_t)(SI + 0x9e3c)); /* 114e:31b7 mov ax, word ptr [si - 0x61c4] */
    TR(0x1469b); WW(DS_, 0x9fc3, AX); /* 114e:31bb mov word ptr [0x9fc3], ax */
    TR(0x1469e); AX = RW(DS_, (uint16_t)(SI + 0x9e3e)); /* 114e:31be mov ax, word ptr [si - 0x61c2] */
    TR(0x146a2); WW(DS_, 0x9fc5, AX); /* 114e:31c2 mov word ptr [0x9fc5], ax */
    TR(0x146a5); AL = RB(DS_, (uint16_t)(SI + 0x9e41)); /* 114e:31c5 mov al, byte ptr [si - 0x61bf] */
    TR(0x146a9); CF = 0; /* 114e:31c9 clc  */
    TR(0x146aa); PUSH(0x31cd); goto L153f0; /* 114e:31ca call 0x153f0 */
L146ad:
    TR(0x146ad); WW(DS_, (uint16_t)(SI + 0x9e32), 0xffff); /* 114e:31cd mov word ptr [si - 0x61ce], 0xffff */
    TR(0x146b3); SI = 0xffff; /* 114e:31d3 mov si, 0xffff */
    TR(0x146b6); goto L146db; /* 114e:31d6 jmp 0x146db */
L146b8:
    TR(0x146b8); AX = 0x1; /* 114e:31d8 mov ax, 1 */
L146bb:
    TR(0x146bb); AX--; /* 114e:31db dec ax */
    TR(0x146bc); DI = AX; /* 114e:31dc mov di, ax */
    TR(0x146be); DI <<= 1; /* 114e:31de shl di, 1 */
    TR(0x146c0); DI <<= 1; /* 114e:31e0 shl di, 1 */
    TR(0x146c2); BL = RB(DS_, (uint16_t)(SI + 0x9e37)); /* 114e:31e2 mov bl, byte ptr [si - 0x61c9] */
    TR(0x146c6); BH = 0; /* 114e:31e6 xor bh, bh */
    TR(0x146c8); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:31e8 shl bx, 1 */
    TR(0x146ca); BX = RW(DS_, (uint16_t)(BX + 0x9a90)); /* 114e:31ea mov bx, word ptr [bx - 0x6570] */
    TR(0x146ce); AX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:31ee mov ax, word ptr [bx + di] */
    TR(0x146d0); WW(DS_, (uint16_t)(SI + 0x9e38), AX); /* 114e:31f0 mov word ptr [si - 0x61c8], ax */
    TR(0x146d4); AX = RW(DS_, (uint16_t)(BX + DI + 0x2)); /* 114e:31f4 mov ax, word ptr [bx + di + 2] */
    TR(0x146d7); WW(DS_, (uint16_t)(SI + 0x9e3a), AX); /* 114e:31f7 mov word ptr [si - 0x61c6], ax */
L146db:
    TR(0x146db); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:31fb ret  */

/* ---- f_114e_31fc */
L146dc:
    TR(0x146dc); PUSH(SI); /* 114e:31fc push si */
    TR(0x146dd); /* 114e:31fd cmp byte ptr [0xa0a3], 2 */
    TR(0x146e2); if (RB(DS_, 0xa0a3) != 0x2) goto L146f6; /* 114e:3202 jne 0x146f6 */
    TR(0x146e4); /* 114e:3204 test byte ptr [0xa0c4], 1 */
    TR(0x146e9); if ((uint8_t)(RB(DS_, 0xa0c4) & 0x1) == 0) goto L146f6; /* 114e:3209 je 0x146f6 */
    TR(0x146eb); SI = RW(DS_, 0x9e82); /* 114e:320b mov si, word ptr [0x9e82] */
    TR(0x146ef); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:320f cmp byte ptr [si - 0x61c9], 0 */
    TR(0x146f4); if (ZF) goto L14767; /* 114e:3214 je 0x14767 */
L146f6:
    TR(0x146f6); /* 114e:3216 cmp word ptr [0xa0a4], 2 */
    TR(0x146fb); if (RW(DS_, 0xa0a4) != 0x2) goto L1470e; /* 114e:321b jne 0x1470e */
    TR(0x146fd); AX = RW(DS_, 0xa0ae); /* 114e:321d mov ax, word ptr [0xa0ae] */
    TR(0x14700); AL++; /* 114e:3220 inc al */
    TR(0x14702); if ((AL & 0xf) > 9 || (AL & 0xf) == 0) { AL += 6; AH++; CF = 1; } else CF = 0; AL &= 0xf; /* 114e:3222 aaa  */
    TR(0x14703); AL += 0x30; /* 114e:3223 add al, 0x30 */
    TR(0x14705); WW(DS_, 0xa0ae, AX); /* 114e:3225 mov word ptr [0xa0ae], ax */
    TR(0x14708); PUSH(0x322b); goto L15fc3; /* 114e:3228 call 0x15fc3 */
L1470b:
    TR(0x1470b); goto L1471c; /* 114e:322b jmp 0x1471c */
L1470e:
    TR(0x1470e); AX = RW(DS_, 0xa0ac); /* 114e:322e mov ax, word ptr [0xa0ac] */
    TR(0x14711); AL++; /* 114e:3231 inc al */
    TR(0x14713); if ((AL & 0xf) > 9 || (AL & 0xf) == 0) { AL += 6; AH++; CF = 1; } else CF = 0; AL &= 0xf; /* 114e:3233 aaa  */
    TR(0x14714); AL += 0x30; /* 114e:3234 add al, 0x30 */
    TR(0x14716); WW(DS_, 0xa0ac, AX); /* 114e:3236 mov word ptr [0xa0ac], ax */
    TR(0x14719); PUSH(0x323c); goto L15fe8; /* 114e:3239 call 0x15fe8 */
L1471c:
    TR(0x1471c); /* 114e:323c cmp word ptr [0xa07a], 1 */
    TR(0x14721); if (RW(DS_, 0xa07a) != 0x1) goto L1474c; /* 114e:3241 jne 0x1474c */
    TR(0x14723); AX = RW(DS_, 0x9d94); /* 114e:3243 mov ax, word ptr [0x9d94] */
    TR(0x14726); AX |= RW(DS_, 0x9d96); /* 114e:3246 or ax, word ptr [0x9d96] */
    TR(0x1472a); if ((uint16_t)AX == 0) goto L1474c; /* 114e:324a je 0x1474c */
    TR(0x1472c); /* 114e:324c cmp byte ptr [0xa0cf], 1 */
    TR(0x14731); if (RB(DS_, 0xa0cf) == 0x1) goto L1474c; /* 114e:3251 je 0x1474c */
    TR(0x14733); /* 114e:3253 cmp byte ptr [0xa0d0], 1 */
    TR(0x14738); if (RB(DS_, 0xa0d0) == 0x1) goto L1474c; /* 114e:3258 je 0x1474c */
    TR(0x1473a); WB(DS_, 0xa0c3, 0x1); /* 114e:325a mov byte ptr [0xa0c3], 1 */
    TR(0x1473f); SI = 0x38; /* 114e:325f mov si, 0x38 */
    TR(0x14742); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x2); /* 114e:3262 mov byte ptr [si - 0x62a6], 2 */
    TR(0x14747); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x2); /* 114e:3267 mov byte ptr [si - 0x62a5], 2 */
L1474c:
    TR(0x1474c); { uint8_t a_ = RB(DS_, 0xa1a3), b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:326c cmp byte ptr [0xa1a3], 9 */
    TR(0x14751); if (CF) goto L14767; /* 114e:3271 jb 0x14767 */
    TR(0x14753); { uint16_t a_ = RW(DS_, 0xa0a4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3273 cmp word ptr [0xa0a4], 0 */
    TR(0x14758); if (!ZF) goto L14767; /* 114e:3278 jne 0x14767 */
    TR(0x1475a); AX = RW(DS_, 0xa0ae); /* 114e:327a mov ax, word ptr [0xa0ae] */
    TR(0x1475d); { uint16_t a_ = AX, b_ = RW(DS_, 0xa0ac); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:327d cmp ax, word ptr [0xa0ac] */
    TR(0x14761); if (!CF) goto L14767; /* 114e:3281 jae 0x14767 */
    TR(0x14763); SI = POP(); /* 114e:3283 pop si */
    TR(0x14764); goto L1180e; /* 114e:3284 jmp 0x1180e */
L14767:
    TR(0x14767); SI = POP(); /* 114e:3287 pop si */
    TR(0x14768); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3288 ret  */

/* ---- f_114e_3289 */
L14769:
    TR(0x14769); AL = RB(DS_, 0xa9ab); /* 114e:3289 mov al, byte ptr [0xa9ab] */
    TR(0x1476c); AL |= RB(DS_, 0xa9ac); /* 114e:328c or al, byte ptr [0xa9ac] */
    TR(0x14770); if ((uint8_t)AL == 0) goto L1477a; /* 114e:3290 je 0x1477a */
L14772:
    TR(0x14772); WW(DS_, 0x9fe2, 0x37); /* 114e:3292 mov word ptr [0x9fe2], 0x37 */
    TR(0x14778); goto L14788; /* 114e:3298 jmp 0x14788 */
L1477a:
    TR(0x1477a); { uint16_t a_ = RW(DS_, 0x9fe2), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x9fe2, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 114e:329a dec word ptr [0x9fe2] */
    TR(0x1477e); if (ZF) goto L14782; /* 114e:329e je 0x14782 */
L14780:
    TR(0x14780); goto L14788; /* 114e:32a0 jmp 0x14788 */
L14782:
    TR(0x14782); PUSH(0x32a5); goto L1366c; /* 114e:32a2 call 0x1366c */
L14785:
    TR(0x14785); goto L14c7b; /* 114e:32a5 jmp 0x14c7b */
L14788:
    TR(0x14788); /* 114e:32a8 cmp word ptr [0x9d26], 0xff */
    TR(0x1478e); if (RW(DS_, 0x9d26) == 0xff) goto L14797; /* 114e:32ae je 0x14797 */
L14790:
    TR(0x14790); WW(DS_, 0x9d24, (uint16_t)(RW(DS_, 0x9d24) + 1)); /* 114e:32b0 inc word ptr [0x9d24] */
    TR(0x14794); PUSH(0x32b7); goto L14464; /* 114e:32b4 call 0x14464 */
L14797:
    TR(0x14797); SI = RW(DS_, 0x9e82); /* 114e:32b7 mov si, word ptr [0x9e82] */
    TR(0x1479b); /* 114e:32bb cmp si, -1 */
    TR(0x1479e); if (SI == 0xffff) goto L147bf; /* 114e:32be je 0x147bf */
L147a0:
    TR(0x147a0); /* 114e:32c0 cmp word ptr [si - 0x61ce], -1 */
    TR(0x147a5); if (RW(DS_, (uint16_t)(SI + 0x9e32)) == 0xffff) goto L147bf; /* 114e:32c5 je 0x147bf */
L147a7:
    TR(0x147a7); /* 114e:32c7 cmp byte ptr [si - 0x61c9], 0 */
    TR(0x147ac); if (RB(DS_, (uint16_t)(SI + 0x9e37)) != 0x0) goto L147ba; /* 114e:32cc jne 0x147ba */
L147ae:
    TR(0x147ae); WB(DS_, (uint16_t)(SI + 0x9e40), 0x1); /* 114e:32ce mov byte ptr [si - 0x61c0], 1 */
    TR(0x147b3); WB(DS_, (uint16_t)(SI + 0x9e34), 0x1); /* 114e:32d3 mov byte ptr [si - 0x61cc], 1 */
    TR(0x147b8); goto L147bf; /* 114e:32d8 jmp 0x147bf */
L147ba:
    TR(0x147ba); WB(DS_, (uint16_t)(SI + 0x9e34), 0x0); /* 114e:32da mov byte ptr [si - 0x61cc], 0 */
L147bf:
    TR(0x147bf); SI = RW(DS_, 0x9e84); /* 114e:32df mov si, word ptr [0x9e84] */
    TR(0x147c3); /* 114e:32e3 cmp si, -1 */
    TR(0x147c6); if (SI == 0xffff) goto L147d4; /* 114e:32e6 je 0x147d4 */
L147c8:
    TR(0x147c8); /* 114e:32e8 cmp byte ptr [si - 0x61cc], 0xff */
    TR(0x147cd); if (RB(DS_, (uint16_t)(SI + 0x9e34)) == 0xff) goto L147d4; /* 114e:32ed je 0x147d4 */
L147cf:
    TR(0x147cf); WB(DS_, (uint16_t)(SI + 0x9e34), 0x0); /* 114e:32ef mov byte ptr [si - 0x61cc], 0 */
L147d4:
    TR(0x147d4); SI = RW(DS_, 0x9e86); /* 114e:32f4 mov si, word ptr [0x9e86] */
    TR(0x147d8); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 114e:32f8 cmp si, -1 */
L147db:
    TR(0x147db); if (ZF) goto L147e9; /* 114e:32fb je 0x147e9 */
L147dd:
    TR(0x147dd); /* 114e:32fd cmp byte ptr [si - 0x61cc], 0xff */
    TR(0x147e2); if (RB(DS_, (uint16_t)(SI + 0x9e34)) == 0xff) goto L147e9; /* 114e:3302 je 0x147e9 */
L147e4:
    TR(0x147e4); WB(DS_, (uint16_t)(SI + 0x9e34), 0x0); /* 114e:3304 mov byte ptr [si - 0x61cc], 0 */
L147e9:
    TR(0x147e9); SI = RW(DS_, 0x9e88); /* 114e:3309 mov si, word ptr [0x9e88] */
    TR(0x147ed); /* 114e:330d cmp si, -1 */
    TR(0x147f0); if (SI == 0xffff) goto L147fe; /* 114e:3310 je 0x147fe */
L147f2:
    TR(0x147f2); /* 114e:3312 cmp byte ptr [si - 0x61cc], 0xff */
    TR(0x147f7); if (RB(DS_, (uint16_t)(SI + 0x9e34)) == 0xff) goto L147fe; /* 114e:3317 je 0x147fe */
L147f9:
    TR(0x147f9); WB(DS_, (uint16_t)(SI + 0x9e34), 0x0); /* 114e:3319 mov byte ptr [si - 0x61cc], 0 */
L147fe:
    TR(0x147fe); /* 114e:331e cmp byte ptr [0xa0d0], 1 */
    TR(0x14803); if (RB(DS_, 0xa0d0) != 0x1) goto L1481b; /* 114e:3323 jne 0x1481b */
L14805:
    TR(0x14805); WB(DS_, 0x9e40, 0x0); /* 114e:3325 mov byte ptr [0x9e40], 0 */
    TR(0x1480a); WB(DS_, 0x9e54, 0x0); /* 114e:332a mov byte ptr [0x9e54], 0 */
    TR(0x1480f); WB(DS_, 0x9e68, 0x0); /* 114e:332f mov byte ptr [0x9e68], 0 */
    TR(0x14814); WB(DS_, 0x9e7c, 0x0); /* 114e:3334 mov byte ptr [0x9e7c], 0 */
    TR(0x14819); goto L14870; /* 114e:3339 jmp 0x14870 */
L1481b:
    TR(0x1481b); SI = RW(DS_, 0xa0a4); /* 114e:333b mov si, word ptr [0xa0a4] */
    TR(0x1481f); /* 114e:333f cmp word ptr [si - 0x5f58], 1 */
    TR(0x14824); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L14841; /* 114e:3344 jne 0x14841 */
L14826:
    TR(0x14826); /* 114e:3346 cmp word ptr [0xa07a], 7 */
    TR(0x1482b); if (RW(DS_, 0xa07a) == 0x7) goto L14837; /* 114e:334b je 0x14837 */
L1482d:
    TR(0x1482d); /* 114e:334d cmp word ptr [0xa07a], 9 */
    TR(0x14832); if (RW(DS_, 0xa07a) == 0x9) goto L14837; /* 114e:3352 je 0x14837 */
L14834:
    TR(0x14834); goto L14870; /* 114e:3354 jmp 0x14870 */
L14837:
    TR(0x14837); /* 114e:3357 cmp byte ptr [0xa0ca], 0 */
    TR(0x1483c); if (RB(DS_, 0xa0ca) != 0x0) goto L14870; /* 114e:335c jne 0x14870 */
    TR(0x1483e); goto L14848; /* 114e:335e jmp 0x14848 */
L14841:
    TR(0x14841); /* 114e:3361 test byte ptr [0xa06d], 1 */
    TR(0x14846); if ((uint8_t)(RB(DS_, 0xa06d) & 0x1) == 0) goto L14870; /* 114e:3366 je 0x14870 */
L14848:
    TR(0x14848); WB(DS_, 0x9e40, 0x1); /* 114e:3368 mov byte ptr [0x9e40], 1 */
    TR(0x1484d); WB(DS_, 0x9e54, 0x1); /* 114e:336d mov byte ptr [0x9e54], 1 */
    TR(0x14852); WB(DS_, 0x9e68, 0x1); /* 114e:3372 mov byte ptr [0x9e68], 1 */
    TR(0x14857); WB(DS_, 0x9e7c, 0x1); /* 114e:3377 mov byte ptr [0x9e7c], 1 */
    TR(0x1485c); WB(DS_, 0x9e34, (uint8_t)(RB(DS_, 0x9e34) | 0x1)); /* 114e:337c or byte ptr [0x9e34], 1 */
    TR(0x14861); WB(DS_, 0x9e48, (uint8_t)(RB(DS_, 0x9e48) | 0x1)); /* 114e:3381 or byte ptr [0x9e48], 1 */
    TR(0x14866); WB(DS_, 0x9e5c, (uint8_t)(RB(DS_, 0x9e5c) | 0x1)); /* 114e:3386 or byte ptr [0x9e5c], 1 */
    TR(0x1486b); WB(DS_, 0x9e70, (uint8_t)(RB(DS_, 0x9e70) | 0x1)); /* 114e:338b or byte ptr [0x9e70], 1 */
L14870:
    TR(0x14870); PUSH(0x3393); goto L144e5; /* 114e:3390 call 0x144e5 */
L14873:
    TR(0x14873); PUSH(0x3396); goto L1457a; /* 114e:3393 call 0x1457a */
L14876:
    TR(0x14876); /* 114e:3396 cmp byte ptr [0xa0ca], 0 */
    TR(0x1487b); if (RB(DS_, 0xa0ca) == 0x0) goto L14880; /* 114e:339b je 0x14880 */
L1487d:
    TR(0x1487d); goto L14a4f; /* 114e:339d jmp 0x14a4f */
L14880:
    TR(0x14880); /* 114e:33a0 cmp word ptr [0xa07a], 5 */
    TR(0x14885); if ((int16_t)RW(DS_, 0xa07a) > (int16_t)0x5) goto L1488a; /* 114e:33a5 jg 0x1488a */
L14887:
    TR(0x14887); goto L14a4f; /* 114e:33a7 jmp 0x14a4f */
L1488a:
    TR(0x1488a); SI = RW(DS_, 0xa0a6); /* 114e:33aa mov si, word ptr [0xa0a6] */
    TR(0x1488e); /* 114e:33ae cmp word ptr [si - 0x5f58], 1 */
    TR(0x14893); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) != 0x1) goto L148c5; /* 114e:33b3 jne 0x148c5 */
    TR(0x14895); /* 114e:33b5 cmp word ptr [0xa07a], 7 */
    TR(0x1489a); if (RW(DS_, 0xa07a) == 0x7) goto L148a6; /* 114e:33ba je 0x148a6 */
    TR(0x1489c); /* 114e:33bc cmp word ptr [0xa07a], 9 */
    TR(0x148a1); if (RW(DS_, 0xa07a) == 0x9) goto L148a6; /* 114e:33c1 je 0x148a6 */
L148a3:
    TR(0x148a3); goto L14c7b; /* 114e:33c3 jmp 0x14c7b */
L148a6:
    TR(0x148a6); /* 114e:33c6 cmp word ptr [0x9ee0], 0xff */
    TR(0x148ac); if (RW(DS_, 0x9ee0) != 0xff) goto L148a3; /* 114e:33cc jne 0x148a3 */
    TR(0x148ae); WB(DS_, 0xa069, 0x0); /* 114e:33ce mov byte ptr [0xa069], 0 */
    TR(0x148b3); WB(DS_, 0xa06a, 0x0); /* 114e:33d3 mov byte ptr [0xa06a], 0 */
    TR(0x148b8); WB(DS_, 0xa06c, 0x0); /* 114e:33d8 mov byte ptr [0xa06c], 0 */
    TR(0x148bd); WB(DS_, 0xa06b, 0x1); /* 114e:33dd mov byte ptr [0xa06b], 1 */
    TR(0x148c2); goto L148cf; /* 114e:33e2 jmp 0x148cf */
L148c5:
    TR(0x148c5); AL = RB(DS_, 0xa9ab); /* 114e:33e5 mov al, byte ptr [0xa9ab] */
    TR(0x148c8); AL &= 0xf; /* 114e:33e8 and al, 0xf */
    TR(0x148ca); if ((uint8_t)AL != 0) goto L148cf; /* 114e:33ea jne 0x148cf */
L148cc:
    TR(0x148cc); goto L14c7b; /* 114e:33ec jmp 0x14c7b */
L148cf:
    TR(0x148cf); WW(DS_, 0x9fe2, 0x37); /* 114e:33ef mov word ptr [0x9fe2], 0x37 */
    TR(0x148d5); /* 114e:33f5 cmp word ptr [0x9ee0], 0xff */
    TR(0x148db); if (RW(DS_, 0x9ee0) == 0xff) goto L148e0; /* 114e:33fb je 0x148e0 */
L148dd:
    TR(0x148dd); goto L14a07; /* 114e:33fd jmp 0x14a07 */
L148e0:
    TR(0x148e0); /* 114e:3400 cmp word ptr [0xa085], 7 */
    TR(0x148e5); if (RW(DS_, 0xa085) == 0x7) goto L148ea; /* 114e:3405 je 0x148ea */
L148e7:
    TR(0x148e7); goto L1497d; /* 114e:3407 jmp 0x1497d */
L148ea:
    TR(0x148ea); BX = 0x1; /* 114e:340a mov bx, 1 */
    TR(0x148ed); /* 114e:340d cmp byte ptr [0xa06c], 1 */
    TR(0x148f2); if (RB(DS_, 0xa06c) == 0x1) goto L1492b; /* 114e:3412 je 0x1492b */
    TR(0x148f4); /* 114e:3414 cmp byte ptr [0xa06b], 1 */
    TR(0x148f9); if (RB(DS_, 0xa06b) == 0x1) goto L148fe; /* 114e:3419 je 0x148fe */
    TR(0x148fb); goto L14a0b; /* 114e:341b jmp 0x14a0b */
L148fe:
    TR(0x148fe); BX = 0x2; /* 114e:341e mov bx, 2 */
    TR(0x14901); AX = 0xd0; /* 114e:3421 mov ax, 0xd0 */
    TR(0x14904); AX -= RW(DS_, 0xa972); /* 114e:3424 sub ax, word ptr [0xa972] */
    TR(0x14908); DL = 0xc; /* 114e:3428 mov dl, 0xc */
    TR(0x1490a); { int8_t d_ = (int8_t)DL; int16_t n_ = (int16_t)AX; int q_; if (!d_) bb_fault(0x1490a, 1); q_ = n_ / d_; if (q_ > 127 || q_ < -128) bb_fault(0x1490a, 1); AL = (uint8_t)q_; AH = (uint8_t)(n_ % d_); } /* 114e:342a idiv dl */
    TR(0x1490c); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:342c cwde  */
    TR(0x1490d); AX >>= 1; /* 114e:342d shr ax, 1 */
    TR(0x1490f); AX >>= 1; /* 114e:342f shr ax, 1 */
    TR(0x14911); CX = RW(DS_, 0xa96e); /* 114e:3431 mov cx, word ptr [0xa96e] */
    TR(0x14915); CX += AX; /* 114e:3435 add cx, ax */
    TR(0x14917); /* 114e:3437 cmp word ptr [0x9eb8], cx */
    TR(0x1491b); if (RW(DS_, 0x9eb8) <= CX) goto L14920; /* 114e:343b jbe 0x14920 */
    TR(0x1491d); goto L14a0b; /* 114e:343d jmp 0x14a0b */
L14920:
    TR(0x14920); WW(DS_, 0x9ee0, 0x2); /* 114e:3440 mov word ptr [0x9ee0], 2 */
    TR(0x14926); CX = 0xb4; /* 114e:3446 mov cx, 0xb4 */
    TR(0x14929); goto L1494f; /* 114e:3449 jmp 0x1494f */
L1492b:
    TR(0x1492b); AX = RW(DS_, 0xa972); /* 114e:344b mov ax, word ptr [0xa972] */
    TR(0x1492e); DL = 0xc; /* 114e:344e mov dl, 0xc */
    TR(0x14930); { int8_t d_ = (int8_t)DL; int16_t n_ = (int16_t)AX; int q_; if (!d_) bb_fault(0x14930, 1); q_ = n_ / d_; if (q_ > 127 || q_ < -128) bb_fault(0x14930, 1); AL = (uint8_t)q_; AH = (uint8_t)(n_ % d_); } /* 114e:3450 idiv dl */
    TR(0x14932); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:3452 cwde  */
    TR(0x14933); AX >>= 1; /* 114e:3453 shr ax, 1 */
    TR(0x14935); AX >>= 1; /* 114e:3455 shr ax, 1 */
    TR(0x14937); CX = RW(DS_, 0xa96e); /* 114e:3457 mov cx, word ptr [0xa96e] */
    TR(0x1493b); CX -= AX; /* 114e:345b sub cx, ax */
    TR(0x1493d); /* 114e:345d cmp word ptr [0x9ea4], cx */
    TR(0x14941); if (RW(DS_, 0x9ea4) >= CX) goto L14946; /* 114e:3461 jae 0x14946 */
    TR(0x14943); goto L14a0b; /* 114e:3463 jmp 0x14a0b */
L14946:
    TR(0x14946); WW(DS_, 0x9ee0, 0x1); /* 114e:3466 mov word ptr [0x9ee0], 1 */
    TR(0x1494c); CX = 0x10; /* 114e:346c mov cx, 0x10 */
L1494f:
    TR(0x1494f); BX = RW(DS_, 0x9ee0); /* 114e:346f mov bx, word ptr [0x9ee0] */
    TR(0x14953); BX--; /* 114e:3473 dec bx */
    TR(0x14954); BX <<= 1; /* 114e:3474 shl bx, 1 */
    TR(0x14956); SI = RW(DS_, (uint16_t)(BX + 0x9eda)); /* 114e:3476 mov si, word ptr [bx - 0x6126] */
    TR(0x1495a); AX = RW(DS_, (uint16_t)(SI + 0x8)); /* 114e:347a mov ax, word ptr [si + 8] */
    TR(0x1495d); AX -= RW(DS_, 0xa970); /* 114e:347d sub ax, word ptr [0xa970] */
    TR(0x14961); AX <<= 1; /* 114e:3481 shl ax, 1 */
    TR(0x14963); AX <<= 1; /* 114e:3483 shl ax, 1 */
    TR(0x14965); AX <<= 1; /* 114e:3485 shl ax, 1 */
    TR(0x14967); AX += RW(DS_, 0xa974); /* 114e:3487 add ax, word ptr [0xa974] */
    TR(0x1496b); /* 114e:348b cmp ax, 0xb4 */
    TR(0x1496e); if (AX <= 0xb4) goto L14973; /* 114e:348e jbe 0x14973 */
    TR(0x14970); AX = 0xb4; /* 114e:3490 mov ax, 0xb4 */
L14973:
    TR(0x14973); WW(DS_, 0x9d5e, AX); /* 114e:3493 mov word ptr [0x9d5e], ax */
    TR(0x14976); WW(DS_, 0x9d5c, CX); /* 114e:3496 mov word ptr [0x9d5c], cx */
    TR(0x1497a); goto L14a07; /* 114e:349a jmp 0x14a07 */
L1497d:
    TR(0x1497d); /* 114e:349d cmp word ptr [0xa085], 9 */
    TR(0x14982); if (RW(DS_, 0xa085) != 0x9) goto L149e3; /* 114e:34a2 jne 0x149e3 */
    TR(0x14984); BX = 0x3; /* 114e:34a4 mov bx, 3 */
    TR(0x14987); /* 114e:34a7 cmp byte ptr [0xa06c], 1 */
    TR(0x1498c); if (RB(DS_, 0xa06c) == 0x1) goto L149bc; /* 114e:34ac je 0x149bc */
    TR(0x1498e); /* 114e:34ae cmp byte ptr [0xa06b], 1 */
    TR(0x14993); if (RB(DS_, 0xa06b) != 0x1) goto L14a0b; /* 114e:34b3 jne 0x14a0b */
    TR(0x14995); AX = 0xd0; /* 114e:34b5 mov ax, 0xd0 */
    TR(0x14998); AX -= RW(DS_, 0xa972); /* 114e:34b8 sub ax, word ptr [0xa972] */
    TR(0x1499c); DL = 0xc; /* 114e:34bc mov dl, 0xc */
    TR(0x1499e); { int8_t d_ = (int8_t)DL; int16_t n_ = (int16_t)AX; int q_; if (!d_) bb_fault(0x1499e, 1); q_ = n_ / d_; if (q_ > 127 || q_ < -128) bb_fault(0x1499e, 1); AL = (uint8_t)q_; AH = (uint8_t)(n_ % d_); } /* 114e:34be idiv dl */
    TR(0x149a0); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:34c0 cwde  */
    TR(0x149a1); AX >>= 1; /* 114e:34c1 shr ax, 1 */
    TR(0x149a3); AX >>= 1; /* 114e:34c3 shr ax, 1 */
    TR(0x149a5); CX = RW(DS_, 0xa96e); /* 114e:34c5 mov cx, word ptr [0xa96e] */
    TR(0x149a9); CX += AX; /* 114e:34c9 add cx, ax */
    TR(0x149ab); /* 114e:34cb cmp word ptr [0x9ecc], cx */
    TR(0x149af); if (RW(DS_, 0x9ecc) > CX) goto L14a0b; /* 114e:34cf ja 0x14a0b */
    TR(0x149b1); WW(DS_, 0x9ee0, 0x3); /* 114e:34d1 mov word ptr [0x9ee0], 3 */
    TR(0x149b7); CX = 0xb4; /* 114e:34d7 mov cx, 0xb4 */
    TR(0x149ba); goto L1494f; /* 114e:34da jmp 0x1494f */
L149bc:
    TR(0x149bc); AX = RW(DS_, 0xa972); /* 114e:34dc mov ax, word ptr [0xa972] */
    TR(0x149bf); DL = 0xc; /* 114e:34df mov dl, 0xc */
    TR(0x149c1); { int8_t d_ = (int8_t)DL; int16_t n_ = (int16_t)AX; int q_; if (!d_) bb_fault(0x149c1, 1); q_ = n_ / d_; if (q_ > 127 || q_ < -128) bb_fault(0x149c1, 1); AL = (uint8_t)q_; AH = (uint8_t)(n_ % d_); } /* 114e:34e1 idiv dl */
    TR(0x149c3); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:34e3 cwde  */
    TR(0x149c4); AX >>= 1; /* 114e:34e4 shr ax, 1 */
    TR(0x149c6); AX >>= 1; /* 114e:34e6 shr ax, 1 */
    TR(0x149c8); CX = RW(DS_, 0xa96e); /* 114e:34e8 mov cx, word ptr [0xa96e] */
    TR(0x149cc); CX -= AX; /* 114e:34ec sub cx, ax */
    TR(0x149ce); { uint16_t a_ = RW(DS_, 0x9eb8), b_ = CX; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 16) & 1); } /* 114e:34ee cmp word ptr [0x9eb8], cx */
    TR(0x149d2); BX = 0x2; /* 114e:34f2 mov bx, 2 */
    TR(0x149d5); if (CF) goto L14a0b; /* 114e:34f5 jb 0x14a0b */
    TR(0x149d7); WW(DS_, 0x9ee0, 0x2); /* 114e:34f7 mov word ptr [0x9ee0], 2 */
    TR(0x149dd); CX = 0x10; /* 114e:34fd mov cx, 0x10 */
    TR(0x149e0); goto L1494f; /* 114e:3500 jmp 0x1494f */
L149e3:
    TR(0x149e3); /* 114e:3503 cmp word ptr [0xa085], 6 */
    TR(0x149e8); if (RW(DS_, 0xa085) != 0x6) goto L149f2; /* 114e:3508 jne 0x149f2 */
L149ea:
    TR(0x149ea); WW(DS_, 0x9ee0, 0x1); /* 114e:350a mov word ptr [0x9ee0], 1 */
    TR(0x149f0); goto L14a07; /* 114e:3510 jmp 0x14a07 */
L149f2:
    TR(0x149f2); /* 114e:3512 cmp word ptr [0xa085], 8 */
    TR(0x149f7); if (RW(DS_, 0xa085) != 0x8) goto L14a01; /* 114e:3517 jne 0x14a01 */
L149f9:
    TR(0x149f9); WW(DS_, 0x9ee0, 0x2); /* 114e:3519 mov word ptr [0x9ee0], 2 */
    TR(0x149ff); goto L14a07; /* 114e:351f jmp 0x14a07 */
L14a01:
    TR(0x14a01); WW(DS_, 0x9ee0, 0x3); /* 114e:3521 mov word ptr [0x9ee0], 3 */
L14a07:
    TR(0x14a07); BX = RW(DS_, 0x9ee0); /* 114e:3527 mov bx, word ptr [0x9ee0] */
L14a0b:
    TR(0x14a0b); BX--; /* 114e:352b dec bx */
    TR(0x14a0c); BX <<= 1; /* 114e:352c shl bx, 1 */
    TR(0x14a0e); SI = RW(DS_, (uint16_t)(BX + 0x9eda)); /* 114e:352e mov si, word ptr [bx - 0x6126] */
    TR(0x14a12); /* 114e:3532 test byte ptr [0xa08b], 1 */
    TR(0x14a17); if ((uint8_t)(RB(DS_, 0xa08b) & 0x1) != 0) goto L14a2f; /* 114e:3537 jne 0x14a2f */
L14a19:
    TR(0x14a19); /* 114e:3539 test byte ptr [0xa06b], 1 */
    TR(0x14a1e); if ((uint8_t)(RB(DS_, 0xa06b) & 0x1) == 0) goto L14a2f; /* 114e:353e je 0x14a2f */
L14a20:
    TR(0x14a20); WW(DS_, 0xa9a0, (uint16_t)(RW(DS_, 0xa9a0) + 1)); /* 114e:3540 inc word ptr [0xa9a0] */
    TR(0x14a24); AX = RW(DS_, 0xa9a0); /* 114e:3544 mov ax, word ptr [0xa9a0] */
    TR(0x14a27); AX &= 0x3; /* 114e:3547 and ax, 3 */
    TR(0x14a2a); if ((uint16_t)AX != 0) goto L14a2f; /* 114e:354a jne 0x14a2f */
L14a2c:
    TR(0x14a2c); WW(DS_, (uint16_t)(SI + 0x6), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x6)) - 1)); /* 114e:354c dec word ptr [si + 6] */
L14a2f:
    TR(0x14a2f); /* 114e:354f test byte ptr [0xa08a], 1 */
    TR(0x14a34); if ((uint8_t)(RB(DS_, 0xa08a) & 0x1) != 0) goto L14a4c; /* 114e:3554 jne 0x14a4c */
L14a36:
    TR(0x14a36); /* 114e:3556 test byte ptr [0xa06c], 1 */
    TR(0x14a3b); if ((uint8_t)(RB(DS_, 0xa06c) & 0x1) == 0) goto L14a4c; /* 114e:355b je 0x14a4c */
L14a3d:
    TR(0x14a3d); WW(DS_, 0xa99e, (uint16_t)(RW(DS_, 0xa99e) + 1)); /* 114e:355d inc word ptr [0xa99e] */
    TR(0x14a41); AX = RW(DS_, 0xa99e); /* 114e:3561 mov ax, word ptr [0xa99e] */
    TR(0x14a44); AX &= 0x3; /* 114e:3564 and ax, 3 */
    TR(0x14a47); if ((uint16_t)AX != 0) goto L14a4c; /* 114e:3567 jne 0x14a4c */
L14a49:
    TR(0x14a49); WW(DS_, (uint16_t)(SI + 0x6), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x6)) + 1)); /* 114e:3569 inc word ptr [si + 6] */
L14a4c:
    TR(0x14a4c); goto L14c7b; /* 114e:356c jmp 0x14c7b */
L14a4f:
    TR(0x14a4f); /* 114e:356f cmp byte ptr [0xa99a], 0 */
    TR(0x14a54); if (RB(DS_, 0xa99a) == 0x0) goto L14a59; /* 114e:3574 je 0x14a59 */
L14a56:
    TR(0x14a56); goto L14b11; /* 114e:3576 jmp 0x14b11 */
L14a59:
    TR(0x14a59); /* 114e:3579 cmp byte ptr [0x9fc9], 1 */
    TR(0x14a5e); if (RB(DS_, 0x9fc9) == 0x1) goto L14a63; /* 114e:357e je 0x14a63 */
L14a60:
    TR(0x14a60); goto L14c7b; /* 114e:3580 jmp 0x14c7b */
L14a63:
    TR(0x14a63); SI = RW(DS_, 0xa0a6); /* 114e:3583 mov si, word ptr [0xa0a6] */
    TR(0x14a67); /* 114e:3587 cmp word ptr [si - 0x5f58], 1 */
    TR(0x14a6c); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) == 0x1) goto L14a71; /* 114e:358c je 0x14a71 */
L14a6e:
    TR(0x14a6e); goto L14a86; /* 114e:358e jmp 0x14a86 */
L14a71:
    TR(0x14a71); /* 114e:3591 cmp word ptr [0xa085], 5 */
    TR(0x14a76); if (RW(DS_, 0xa085) > 0x5) goto L14a80; /* 114e:3596 ja 0x14a80 */
L14a78:
    TR(0x14a78); PUSH(0x359b); goto L13e4b; /* 114e:3598 call 0x13e4b */
L14a7b:
    TR(0x14a7b); if (!CF) goto L14a80; /* 114e:359b jae 0x14a80 */
L14a7d:
    TR(0x14a7d); goto L14c7b; /* 114e:359d jmp 0x14c7b */
L14a80:
    TR(0x14a80); PUSH(0x35a3); goto L152fa; /* 114e:35a0 call 0x152fa */
L14a83:
    TR(0x14a83); goto L14abe; /* 114e:35a3 jmp 0x14abe */
L14a86:
    TR(0x14a86); /* 114e:35a6 test byte ptr [0xa068], 1 */
    TR(0x14a8b); if ((uint8_t)(RB(DS_, 0xa068) & 0x1) == 0) goto L14a7d; /* 114e:35ab je 0x14a7d */
L14a8d:
    TR(0x14a8d); AL = RB(DS_, 0xa9ab); /* 114e:35ad mov al, byte ptr [0xa9ab] */
    TR(0x14a90); AL &= 0xf; /* 114e:35b0 and al, 0xf */
    TR(0x14a92); if ((uint8_t)AL == 0) goto L14a7d; /* 114e:35b2 je 0x14a7d */
L14a94:
    TR(0x14a94); /* 114e:35b4 cmp byte ptr [0xa069], 1 */
    TR(0x14a99); if (RB(DS_, 0xa069) != 0x1) goto L14aa1; /* 114e:35b9 jne 0x14aa1 */
L14a9b:
    TR(0x14a9b); AX = 0x3; /* 114e:35bb mov ax, 3 */
    TR(0x14a9e); goto L14abe; /* 114e:35be jmp 0x14abe */
L14aa1:
    TR(0x14aa1); /* 114e:35c1 cmp byte ptr [0xa06a], 1 */
    TR(0x14aa6); if (RB(DS_, 0xa06a) != 0x1) goto L14aae; /* 114e:35c6 jne 0x14aae */
    TR(0x14aa8); AX = 0x1; /* 114e:35c8 mov ax, 1 */
    TR(0x14aab); goto L14abe; /* 114e:35cb jmp 0x14abe */
L14aae:
    TR(0x14aae); /* 114e:35ce cmp byte ptr [0xa06c], 1 */
    TR(0x14ab3); if (RB(DS_, 0xa06c) != 0x1) goto L14abb; /* 114e:35d3 jne 0x14abb */
    TR(0x14ab5); AX = 0x2; /* 114e:35d5 mov ax, 2 */
    TR(0x14ab8); goto L14abe; /* 114e:35d8 jmp 0x14abe */
L14abb:
    TR(0x14abb); AX = 0x5; /* 114e:35db mov ax, 5 */
L14abe:
    TR(0x14abe); /* 114e:35de cmp ax, word ptr [0xa07a] */
    TR(0x14ac2); if (AX != RW(DS_, 0xa07a)) goto L14ac7; /* 114e:35e2 jne 0x14ac7 */
L14ac4:
    TR(0x14ac4); goto L14c7b; /* 114e:35e4 jmp 0x14c7b */
L14ac7:
    TR(0x14ac7); WW(DS_, 0xa085, AX); /* 114e:35e7 mov word ptr [0xa085], ax */
    TR(0x14aca); DI = AX; /* 114e:35ea mov di, ax */
    TR(0x14acc); DI--; /* 114e:35ec dec di */
    TR(0x14acd); DI <<= 1; /* 114e:35ed shl di, 1 */
    TR(0x14acf); DI = RW(DS_, (uint16_t)(DI + 0x9d34)); /* 114e:35ef mov di, word ptr [di - 0x62cc] */
    TR(0x14ad3); AX = RW(DS_, DI); /* 114e:35f3 mov ax, word ptr [di] */
    TR(0x14ad5); WW(DS_, 0xa96e, AX); /* 114e:35f5 mov word ptr [0xa96e], ax */
    TR(0x14ad8); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 114e:35f8 mov ax, word ptr [di + 2] */
    TR(0x14adb); WW(DS_, 0xa970, AX); /* 114e:35fb mov word ptr [0xa970], ax */
    TR(0x14ade); AX = RW(DS_, 0x9e90); /* 114e:35fe mov ax, word ptr [0x9e90] */
    TR(0x14ae1); WW(DS_, 0xa96a, AX); /* 114e:3601 mov word ptr [0xa96a], ax */
    TR(0x14ae4); AX = RW(DS_, 0x9e92); /* 114e:3604 mov ax, word ptr [0x9e92] */
    TR(0x14ae7); WW(DS_, 0xa96c, AX); /* 114e:3607 mov word ptr [0xa96c], ax */
    TR(0x14aea); PUSH(0x360d); goto L12628; /* 114e:360a call 0x12628 */
L14aed:
    TR(0x14aed); AX = RW(DS_, 0xa07a); /* 114e:360d mov ax, word ptr [0xa07a] */
    TR(0x14af0); BX = 0xa8d7; /* 114e:3610 mov bx, 0xa8d7 */
    TR(0x14af3); AL = RB(DS_, (uint16_t)(BX + AL)); /* 114e:3613 xlatb  */
    TR(0x14af4); WW(DS_, 0xa087, AX); /* 114e:3614 mov word ptr [0xa087], ax */
    TR(0x14af7); PUSH(0x361a); goto L136db; /* 114e:3617 call 0x136db */
L14afa:
    TR(0x14afa); SI = 0x0; /* 114e:361a mov si, 0 */
    TR(0x14afd); WW(DS_, (uint16_t)(SI + 0x9d52), AX); /* 114e:361d mov word ptr [si - 0x62ae], ax */
    TR(0x14b01); WW(DS_, (uint16_t)(SI + 0x9d58), 0x0); /* 114e:3621 mov word ptr [si - 0x62a8], 0 */
    TR(0x14b07); WB(DS_, 0xa0ce, 0x1); /* 114e:3627 mov byte ptr [0xa0ce], 1 */
    TR(0x14b0c); WB(DS_, 0xa0cd, 0x0); /* 114e:362c mov byte ptr [0xa0cd], 0 */
L14b11:
    TR(0x14b11); WW(DS_, 0x9fe2, 0x37); /* 114e:3631 mov word ptr [0x9fe2], 0x37 */
    TR(0x14b17); /* 114e:3637 test byte ptr [0xa0ce], 1 */
    TR(0x14b1c); if ((uint8_t)(RB(DS_, 0xa0ce) & 0x1) == 0) goto L14b21; /* 114e:363c je 0x14b21 */
L14b1e:
    TR(0x14b1e); goto L14c7b; /* 114e:363e jmp 0x14c7b */
L14b21:
    TR(0x14b21); /* 114e:3641 cmp word ptr [0xa97a], 0 */
    TR(0x14b26); if (RW(DS_, 0xa97a) == 0x0) goto L14b75; /* 114e:3646 je 0x14b75 */
L14b28:
    TR(0x14b28); /* 114e:3648 test byte ptr [0xa99c], 1 */
    TR(0x14b2d); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) != 0) goto L14b52; /* 114e:364d jne 0x14b52 */
    TR(0x14b2f); BX = RW(DS_, 0xa964); /* 114e:364f mov bx, word ptr [0xa964] */
    TR(0x14b33); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:3653 add word ptr [0x9e92], bx */
    TR(0x14b37); WW(DS_, 0xa95a, (uint16_t)(RW(DS_, 0xa95a) - 1)); /* 114e:3657 dec word ptr [0xa95a] */
    TR(0x14b3b); AX = RW(DS_, 0xa95a); /* 114e:365b mov ax, word ptr [0xa95a] */
    TR(0x14b3e); BX = RW(DS_, 0xa97a); /* 114e:365e mov bx, word ptr [0xa97a] */
    TR(0x14b42); { uint16_t a_ = RW(DS_, 0xa97c), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97c, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:3662 add word ptr [0xa97c], bx */
    TR(0x14b46); if (!CF) goto L14b50; /* 114e:3666 jae 0x14b50 */
    TR(0x14b48); BX = RW(DS_, 0xa962); /* 114e:3668 mov bx, word ptr [0xa962] */
    TR(0x14b4c); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:366c add word ptr [0x9e90], bx */
L14b50:
    TR(0x14b50); goto L14b8c; /* 114e:3670 jmp 0x14b8c */
L14b52:
    TR(0x14b52); BX = RW(DS_, 0xa962); /* 114e:3672 mov bx, word ptr [0xa962] */
    TR(0x14b56); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:3676 add word ptr [0x9e90], bx */
    TR(0x14b5a); WW(DS_, 0xa95c, (uint16_t)(RW(DS_, 0xa95c) - 1)); /* 114e:367a dec word ptr [0xa95c] */
    TR(0x14b5e); AX = RW(DS_, 0xa95c); /* 114e:367e mov ax, word ptr [0xa95c] */
    TR(0x14b61); BX = RW(DS_, 0xa97a); /* 114e:3681 mov bx, word ptr [0xa97a] */
    TR(0x14b65); { uint16_t a_ = RW(DS_, 0xa97c), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97c, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:3685 add word ptr [0xa97c], bx */
    TR(0x14b69); if (!CF) goto L14b73; /* 114e:3689 jae 0x14b73 */
L14b6b:
    TR(0x14b6b); BX = RW(DS_, 0xa964); /* 114e:368b mov bx, word ptr [0xa964] */
    TR(0x14b6f); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:368f add word ptr [0x9e92], bx */
L14b73:
    TR(0x14b73); goto L14b8c; /* 114e:3693 jmp 0x14b8c */
L14b75:
    TR(0x14b75); BX = RW(DS_, 0xa964); /* 114e:3695 mov bx, word ptr [0xa964] */
    TR(0x14b79); WW(DS_, 0x9e92, (uint16_t)(RW(DS_, 0x9e92) + BX)); /* 114e:3699 add word ptr [0x9e92], bx */
    TR(0x14b7d); WW(DS_, 0xa95a, (uint16_t)(RW(DS_, 0xa95a) - 1)); /* 114e:369d dec word ptr [0xa95a] */
    TR(0x14b81); AX = RW(DS_, 0xa95a); /* 114e:36a1 mov ax, word ptr [0xa95a] */
    TR(0x14b84); BX = RW(DS_, 0xa962); /* 114e:36a4 mov bx, word ptr [0xa962] */
    TR(0x14b88); WW(DS_, 0x9e90, (uint16_t)(RW(DS_, 0x9e90) + BX)); /* 114e:36a8 add word ptr [0x9e90], bx */
L14b8c:
    TR(0x14b8c); AX |= AX; /* 114e:36ac or ax, ax */
    TR(0x14b8e); if ((uint16_t)AX != 0) goto L14bae; /* 114e:36ae jne 0x14bae */
L14b90:
    TR(0x14b90); WB(DS_, 0xa99b, 0x1); /* 114e:36b0 mov byte ptr [0xa99b], 1 */
    TR(0x14b95); WB(DS_, 0x9fc9, 0x1); /* 114e:36b5 mov byte ptr [0x9fc9], 1 */
    TR(0x14b9a); WB(DS_, 0xa99a, 0x0); /* 114e:36ba mov byte ptr [0xa99a], 0 */
    TR(0x14b9f); AX = RW(DS_, 0xa96e); /* 114e:36bf mov ax, word ptr [0xa96e] */
    TR(0x14ba2); WW(DS_, 0x9e90, AX); /* 114e:36c2 mov word ptr [0x9e90], ax */
    TR(0x14ba5); AX = RW(DS_, 0xa970); /* 114e:36c5 mov ax, word ptr [0xa970] */
    TR(0x14ba8); WW(DS_, 0x9e92, AX); /* 114e:36c8 mov word ptr [0x9e92], ax */
    TR(0x14bab); goto L14c7b; /* 114e:36cb jmp 0x14c7b */
L14bae:
    TR(0x14bae); /* 114e:36ce test byte ptr [0xa99d], 1 */
    TR(0x14bb3); if ((uint8_t)(RB(DS_, 0xa99d) & 0x1) == 0) goto L14bb8; /* 114e:36d3 je 0x14bb8 */
L14bb5:
    TR(0x14bb5); goto L14c7b; /* 114e:36d5 jmp 0x14c7b */
L14bb8:
    TR(0x14bb8); AX = RW(DS_, 0xa07a); /* 114e:36d8 mov ax, word ptr [0xa07a] */
    TR(0x14bbb); /* 114e:36db cmp ax, 6 */
    TR(0x14bbe); if (AX >= 0x6) goto L14be1; /* 114e:36de jae 0x14be1 */
L14bc0:
    TR(0x14bc0); AX = RW(DS_, 0x9e90); /* 114e:36e0 mov ax, word ptr [0x9e90] */
    TR(0x14bc3); /* 114e:36e3 cmp ax, word ptr [0xa982] */
    TR(0x14bc7); if ((int16_t)AX < (int16_t)RW(DS_, 0xa982)) goto L14bec; /* 114e:36e7 jl 0x14bec */
L14bc9:
    TR(0x14bc9); /* 114e:36e9 cmp ax, word ptr [0xa986] */
    TR(0x14bcd); if (AX > RW(DS_, 0xa986)) goto L14bec; /* 114e:36ed ja 0x14bec */
L14bcf:
    TR(0x14bcf); AX = RW(DS_, 0x9e92); /* 114e:36ef mov ax, word ptr [0x9e92] */
    TR(0x14bd2); /* 114e:36f2 cmp ax, word ptr [0xa984] */
    TR(0x14bd6); if ((int16_t)AX < (int16_t)RW(DS_, 0xa984)) goto L14bec; /* 114e:36f6 jl 0x14bec */
    TR(0x14bd8); /* 114e:36f8 cmp ax, word ptr [0xa988] */
    TR(0x14bdc); if (AX > RW(DS_, 0xa988)) goto L14bec; /* 114e:36fc ja 0x14bec */
    TR(0x14bde); goto L14c7b; /* 114e:36fe jmp 0x14c7b */
L14be1:
    TR(0x14be1); AX = RW(DS_, 0x9e92); /* 114e:3701 mov ax, word ptr [0x9e92] */
    TR(0x14be4); /* 114e:3704 cmp ax, 0x6e */
    TR(0x14be7); if ((int16_t)AX >= (int16_t)0x6e) goto L14bec; /* 114e:3707 jge 0x14bec */
    TR(0x14be9); goto L14c7b; /* 114e:3709 jmp 0x14c7b */
L14bec:
    TR(0x14bec); WB(DS_, 0xa99d, 0x1); /* 114e:370c mov byte ptr [0xa99d], 1 */
    TR(0x14bf1); SI = RW(DS_, 0xa085); /* 114e:3711 mov si, word ptr [0xa085] */
    TR(0x14bf5); CF = 0; /* 114e:3715 clc  */
    TR(0x14bf6); PUSH(0x3719); goto L15dd2; /* 114e:3716 call 0x15dd2 */
L14bf9:
    TR(0x14bf9); SI = RW(DS_, 0xa07a); /* 114e:3719 mov si, word ptr [0xa07a] */
    TR(0x14bfd); SI--; /* 114e:371d dec si */
    TR(0x14bfe); SI <<= 1; /* 114e:371e shl si, 1 */
    TR(0x14c00); SI <<= 1; /* 114e:3720 shl si, 1 */
    TR(0x14c02); BX = SI; /* 114e:3722 mov bx, si */
    TR(0x14c04); SI <<= 1; /* 114e:3724 shl si, 1 */
    TR(0x14c06); SI += BX; /* 114e:3726 add si, bx */
    TR(0x14c08); BX = RW(DS_, 0xa087); /* 114e:3728 mov bx, word ptr [0xa087] */
    TR(0x14c0c); BX--; /* 114e:372c dec bx */
    TR(0x14c0d); BX &= 0x7; /* 114e:372d and bx, 7 */
    TR(0x14c10); AL = RB(DS_, (uint16_t)(BX + SI + 0xa83f)); /* 114e:3730 mov al, byte ptr [bx + si - 0x57c1] */
    TR(0x14c14); AL |= AL; /* 114e:3734 or al, al */
    TR(0x14c16); if ((uint8_t)AL != 0) goto L14c1d; /* 114e:3736 jne 0x14c1d */
    TR(0x14c18); AX = 0x2; /* 114e:3738 mov ax, 2 */
    TR(0x14c1b); goto L14c7f; /* 114e:373b jmp 0x14c7f */
L14c1d:
    TR(0x14c1d); AH = 0; /* 114e:373d xor ah, ah */
    TR(0x14c1f); AX--; /* 114e:373f dec ax */
    TR(0x14c20); PUSH(SI); /* 114e:3740 push si */
    TR(0x14c21); SI = AX; /* 114e:3741 mov si, ax */
    TR(0x14c23); SI <<= 1; /* 114e:3743 shl si, 1 */
    TR(0x14c25); DI = RW(DS_, (uint16_t)(SI + 0xa88f)); /* 114e:3745 mov di, word ptr [si - 0x5771] */
    TR(0x14c29); AX = RW(DS_, 0xa07a); /* 114e:3749 mov ax, word ptr [0xa07a] */
    TR(0x14c2c); BX = 0xa8d7; /* 114e:374c mov bx, 0xa8d7 */
    TR(0x14c2f); AL = RB(DS_, (uint16_t)(BX + AL)); /* 114e:374f xlatb  */
    TR(0x14c30); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:3750 cwde  */
    TR(0x14c31); AX--; /* 114e:3751 dec ax */
    TR(0x14c32); BX = RW(DS_, 0xa0a6); /* 114e:3752 mov bx, word ptr [0xa0a6] */
    TR(0x14c36); SI = RW(DS_, (uint16_t)(BX + 0xac07)); /* 114e:3756 mov si, word ptr [bx - 0x53f9] */
    TR(0x14c3a); BX = AX; /* 114e:375a mov bx, ax */
    TR(0x14c3c); AL = RB(DS_, (uint16_t)(BX + SI)); /* 114e:375c mov al, byte ptr [bx + si] */
    TR(0x14c3e); SI = 0x0; /* 114e:375e mov si, 0 */
    TR(0x14c41); PUSH(0x3764); goto L11b43; /* 114e:3761 call 0x11b43 */
L14c44:
    TR(0x14c44); WB(DS_, 0xa736, AL); /* 114e:3764 mov byte ptr [0xa736], al */
    TR(0x14c47); WB(DS_, 0xa737, AH); /* 114e:3767 mov byte ptr [0xa737], ah */
    TR(0x14c4b); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:376b mov byte ptr [si - 0x62a6], 1 */
    TR(0x14c50); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:3770 mov byte ptr [si - 0x62a5], 1 */
    TR(0x14c55); DI = POP(); /* 114e:3775 pop di */
    TR(0x14c56); AX = RW(DS_, (uint16_t)(DI + 0xa847)); /* 114e:3776 mov ax, word ptr [di - 0x57b9] */
    TR(0x14c5a); WW(DS_, 0x9bd6, AX); /* 114e:377a mov word ptr [0x9bd6], ax */
    TR(0x14c5d); WW(DS_, (uint16_t)(SI + 0x9d5c), AX); /* 114e:377d mov word ptr [si - 0x62a4], ax */
    TR(0x14c61); BX = RW(DS_, (uint16_t)(DI + 0xa849)); /* 114e:3781 mov bx, word ptr [di - 0x57b7] */
    TR(0x14c65); WW(DS_, 0x9bd8, BX); /* 114e:3785 mov word ptr [0x9bd8], bx */
    TR(0x14c69); WW(DS_, (uint16_t)(SI + 0x9d5e), BX); /* 114e:3789 mov word ptr [si - 0x62a2], bx */
    TR(0x14c6d); SI = 0x0; /* 114e:378d mov si, 0 */
    TR(0x14c70); AL += RB(DS_, (uint16_t)(SI + 0x9d7f)); /* 114e:3790 add al, byte ptr [si - 0x6281] */
    TR(0x14c74); BL -= RB(DS_, (uint16_t)(SI + 0x9d80)); /* 114e:3794 sub bl, byte ptr [si - 0x6280] */
    TR(0x14c78); PUSH(0x379b); goto L1188f; /* 114e:3798 call 0x1188f */
L14c7b:
    TR(0x14c7b); PUSH(0x379e); goto L12374; /* 114e:379b call 0x12374 */
L14c7e:
    TR(0x14c7e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:379e ret  */
L14c7f:
    TR(0x14c7f); /* 114e:379f cmp ax, 1 */
    TR(0x14c82); if (AX != 0x1) goto L14c89; /* 114e:37a2 jne 0x14c89 */
    TR(0x14c84); DX = 0xab69; /* 114e:37a4 mov dx, 0xab69 */
    TR(0x14c87); goto L14c8c; /* 114e:37a7 jmp 0x14c8c */
L14c89:
    TR(0x14c89); DX = 0xab0f; /* 114e:37a9 mov dx, 0xab0f */
L14c8c:
    TR(0x14c8c); AX = 0; /* 114e:37ac xor ax, ax */
    TR(0x14c8e); PUSH(0x37b1); goto L17f7f; /* 114e:37ae call 0x17f7f */

/* ---- f_114e_37b1 */
L14c91:
    TR(0x14c91); WB(DS_, 0x9fdf, 0x0); /* 114e:37b1 mov byte ptr [0x9fdf], 0 */
    TR(0x14c96); { uint8_t a_ = RB(DS_, 0xa0c9), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:37b6 test byte ptr [0xa0c9], 1 */
    TR(0x14c9b); if (ZF) goto L14ca0; /* 114e:37bb je 0x14ca0 */
L14c9d:
    TR(0x14c9d); goto L150be; /* 114e:37bd jmp 0x150be */
L14ca0:
    TR(0x14ca0); /* 114e:37c0 cmp word ptr [0x9d26], 0xff */
    TR(0x14ca6); if (RW(DS_, 0x9d26) != 0xff) goto L14cab; /* 114e:37c6 jne 0x14cab */
L14ca8:
    TR(0x14ca8); goto L14d6b; /* 114e:37c8 jmp 0x14d6b */
L14cab:
    TR(0x14cab); /* 114e:37cb cmp word ptr [0xa998], 0 */
    TR(0x14cb0); if (RW(DS_, 0xa998) == 0x0) goto L14ce8; /* 114e:37d0 je 0x14ce8 */
L14cb2:
    TR(0x14cb2); { uint16_t a_ = RW(DS_, 0xa998), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0xa998, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 114e:37d2 dec word ptr [0xa998] */
    TR(0x14cb6); if (ZF) goto L14cbb; /* 114e:37d6 je 0x14cbb */
L14cb8:
    TR(0x14cb8); goto L14d6b; /* 114e:37d8 jmp 0x14d6b */
L14cbb:
    TR(0x14cbb); AX = RW(DS_, 0xa992); /* 114e:37db mov ax, word ptr [0xa992] */
    TR(0x14cbe); WW(DS_, 0x9fd8, AX); /* 114e:37de mov word ptr [0x9fd8], ax */
    TR(0x14cc1); AX = RW(DS_, 0xa994); /* 114e:37e1 mov ax, word ptr [0xa994] */
    TR(0x14cc4); WW(DS_, 0x9fda, AX); /* 114e:37e4 mov word ptr [0x9fda], ax */
    TR(0x14cc7); WW(DS_, 0x9fdc, 0x1); /* 114e:37e7 mov word ptr [0x9fdc], 1 */
    TR(0x14ccd); /* 114e:37ed test byte ptr [0x9bd2], 1 */
    TR(0x14cd2); if ((uint8_t)(RB(DS_, 0x9bd2) & 0x1) != 0) goto L14ce8; /* 114e:37f2 jne 0x14ce8 */
L14cd4:
    TR(0x14cd4); AX = RW(DS_, 0xa95a); /* 114e:37f4 mov ax, word ptr [0xa95a] */
    TR(0x14cd7); /* 114e:37f7 test byte ptr [0xa99c], 1 */
    TR(0x14cdc); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) == 0) goto L14ce1; /* 114e:37fc je 0x14ce1 */
L14cde:
    TR(0x14cde); AX = RW(DS_, 0xa95c); /* 114e:37fe mov ax, word ptr [0xa95c] */
L14ce1:
    TR(0x14ce1); AX = (uint16_t)(int16_t)((int8_t)AL * (int8_t)RB(DS_, 0x9fde)); /* 114e:3801 imul byte ptr [0x9fde] */
    TR(0x14ce5); WW(DS_, 0x9fdc, AX); /* 114e:3805 mov word ptr [0x9fdc], ax */
L14ce8:
    TR(0x14ce8); /* 114e:3808 cmp word ptr [0xa97a], 0 */
    TR(0x14ced); if (RW(DS_, 0xa97a) == 0x0) goto L14d4c; /* 114e:380d je 0x14d4c */
L14cef:
    TR(0x14cef); /* 114e:380f test byte ptr [0xa99c], 1 */
    TR(0x14cf4); if ((uint8_t)(RB(DS_, 0xa99c) & 0x1) != 0) goto L14d21; /* 114e:3814 jne 0x14d21 */
L14cf6:
    TR(0x14cf6); BX = RW(DS_, 0xa964); /* 114e:3816 mov bx, word ptr [0xa964] */
    TR(0x14cfa); BX <<= 1; /* 114e:381a shl bx, 1 */
    TR(0x14cfc); BX <<= 1; /* 114e:381c shl bx, 1 */
    TR(0x14cfe); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:381e add word ptr [0x9fda], bx */
    TR(0x14d02); BX = RW(DS_, 0xa97a); /* 114e:3822 mov bx, word ptr [0xa97a] */
    TR(0x14d06); { uint16_t a_ = RW(DS_, 0xa97e), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97e, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:3826 add word ptr [0xa97e], bx */
    TR(0x14d0a); if (!CF) goto L14d1a; /* 114e:382a jae 0x14d1a */
L14d0c:
    TR(0x14d0c); BX = RW(DS_, 0xa962); /* 114e:382c mov bx, word ptr [0xa962] */
    TR(0x14d10); BX <<= 1; /* 114e:3830 shl bx, 1 */
    TR(0x14d12); BX <<= 1; /* 114e:3832 shl bx, 1 */
    TR(0x14d14); BX <<= 1; /* 114e:3834 shl bx, 1 */
    TR(0x14d16); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:3836 add word ptr [0x9fd8], bx */
L14d1a:
    TR(0x14d1a); WB(DS_, 0x9fdf, 0x1); /* 114e:383a mov byte ptr [0x9fdf], 1 */
    TR(0x14d1f); goto L14d6b; /* 114e:383f jmp 0x14d6b */
L14d21:
    TR(0x14d21); BX = RW(DS_, 0xa962); /* 114e:3841 mov bx, word ptr [0xa962] */
    TR(0x14d25); BX <<= 1; /* 114e:3845 shl bx, 1 */
    TR(0x14d27); BX <<= 1; /* 114e:3847 shl bx, 1 */
    TR(0x14d29); BX <<= 1; /* 114e:3849 shl bx, 1 */
    TR(0x14d2b); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:384b add word ptr [0x9fd8], bx */
    TR(0x14d2f); BX = RW(DS_, 0xa97a); /* 114e:384f mov bx, word ptr [0xa97a] */
    TR(0x14d33); { uint16_t a_ = RW(DS_, 0xa97e), b_ = BX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0xa97e, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:3853 add word ptr [0xa97e], bx */
    TR(0x14d37); if (!CF) goto L14d45; /* 114e:3857 jae 0x14d45 */
L14d39:
    TR(0x14d39); BX = RW(DS_, 0xa964); /* 114e:3859 mov bx, word ptr [0xa964] */
    TR(0x14d3d); BX <<= 1; /* 114e:385d shl bx, 1 */
    TR(0x14d3f); BX <<= 1; /* 114e:385f shl bx, 1 */
    TR(0x14d41); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:3861 add word ptr [0x9fda], bx */
L14d45:
    TR(0x14d45); WB(DS_, 0x9fdf, 0x1); /* 114e:3865 mov byte ptr [0x9fdf], 1 */
    TR(0x14d4a); goto L14d6b; /* 114e:386a jmp 0x14d6b */
L14d4c:
    TR(0x14d4c); BX = RW(DS_, 0xa964); /* 114e:386c mov bx, word ptr [0xa964] */
    TR(0x14d50); BX <<= 1; /* 114e:3870 shl bx, 1 */
    TR(0x14d52); BX <<= 1; /* 114e:3872 shl bx, 1 */
    TR(0x14d54); WW(DS_, 0x9fda, (uint16_t)(RW(DS_, 0x9fda) + BX)); /* 114e:3874 add word ptr [0x9fda], bx */
    TR(0x14d58); BX = RW(DS_, 0xa962); /* 114e:3878 mov bx, word ptr [0xa962] */
    TR(0x14d5c); BX <<= 1; /* 114e:387c shl bx, 1 */
    TR(0x14d5e); BX <<= 1; /* 114e:387e shl bx, 1 */
    TR(0x14d60); BX <<= 1; /* 114e:3880 shl bx, 1 */
    TR(0x14d62); WW(DS_, 0x9fd8, (uint16_t)(RW(DS_, 0x9fd8) + BX)); /* 114e:3882 add word ptr [0x9fd8], bx */
    TR(0x14d66); WB(DS_, 0x9fdf, 0x1); /* 114e:3886 mov byte ptr [0x9fdf], 1 */
L14d6b:
    TR(0x14d6b); /* 114e:388b cmp word ptr [0x9fdc], 0xb */
    TR(0x14d70); if (RW(DS_, 0x9fdc) > 0xb) goto L14d7a; /* 114e:3890 ja 0x14d7a */
L14d72:
    TR(0x14d72); WW(DS_, 0x9fdc, 0x1); /* 114e:3892 mov word ptr [0x9fdc], 1 */
    TR(0x14d78); goto L14d7f; /* 114e:3898 jmp 0x14d7f */
L14d7a:
    TR(0x14d7a); WW(DS_, 0x9fdc, (uint16_t)(RW(DS_, 0x9fdc) - 0xa)); /* 114e:389a sub word ptr [0x9fdc], 0xa */
L14d7f:
    TR(0x14d7f); /* 114e:389f cmp byte ptr [0xa0cb], 0 */
    TR(0x14d84); if (RB(DS_, 0xa0cb) == 0x0) goto L14d89; /* 114e:38a4 je 0x14d89 */
L14d86:
    TR(0x14d86); goto L1502e; /* 114e:38a6 jmp 0x1502e */
L14d89:
    TR(0x14d89); /* 114e:38a9 cmp word ptr [0xa085], 7 */
    TR(0x14d8e); if (RW(DS_, 0xa085) == 0x7) goto L14d97; /* 114e:38ae je 0x14d97 */
L14d90:
    TR(0x14d90); /* 114e:38b0 cmp word ptr [0xa085], 9 */
    TR(0x14d95); if (RW(DS_, 0xa085) != 0x9) goto L14db1; /* 114e:38b5 jne 0x14db1 */
L14d97:
    TR(0x14d97); /* 114e:38b7 cmp word ptr [0x9ee0], 0xff */
    TR(0x14d9d); if (RW(DS_, 0x9ee0) != 0xff) goto L14db1; /* 114e:38bd jne 0x14db1 */
    TR(0x14d9f); SI = 0x0; /* 114e:38bf mov si, 0 */
    TR(0x14da2); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:38c2 mov word ptr [si - 0x62a4], 0 */
    TR(0x14da8); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:38c8 mov word ptr [si - 0x62a2], 0 */
    TR(0x14dae); goto L15096; /* 114e:38ce jmp 0x15096 */
L14db1:
    TR(0x14db1); /* 114e:38d1 cmp byte ptr [0x9d32], 1 */
    TR(0x14db6); if (RB(DS_, 0x9d32) != 0x1) goto L14ddb; /* 114e:38d6 jne 0x14ddb */
L14db8:
    TR(0x14db8); WW(DS_, 0x9fe2, 0x37); /* 114e:38d8 mov word ptr [0x9fe2], 0x37 */
    TR(0x14dbe); SI = 0x0; /* 114e:38de mov si, 0 */
    TR(0x14dc1); PUSH(0x38e4); goto L143f8; /* 114e:38e1 call 0x143f8 */
L14dc4:
    TR(0x14dc4); if (CF) goto L14dc9; /* 114e:38e4 jb 0x14dc9 */
L14dc6:
    TR(0x14dc6); goto L15096; /* 114e:38e6 jmp 0x15096 */
L14dc9:
    TR(0x14dc9); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:38e9 mov byte ptr [si - 0x62a6], 1 */
    TR(0x14dce); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:38ee mov byte ptr [si - 0x62a5], 1 */
    TR(0x14dd3); WB(DS_, 0x9d32, 0x0); /* 114e:38f3 mov byte ptr [0x9d32], 0 */
    TR(0x14dd8); goto L14fb2; /* 114e:38f8 jmp 0x14fb2 */
L14ddb:
    TR(0x14ddb); WB(DS_, 0x9fca, 0x0); /* 114e:38fb mov byte ptr [0x9fca], 0 */
    TR(0x14de0); /* 114e:3900 cmp word ptr [0x9fdc], 1 */
    TR(0x14de5); if (RW(DS_, 0x9fdc) <= 0x1) goto L14e25; /* 114e:3905 jbe 0x14e25 */
L14de7:
    TR(0x14de7); AX = RW(DS_, 0x9d5c); /* 114e:3907 mov ax, word ptr [0x9d5c] */
    TR(0x14dea); AX -= 0x3c; /* 114e:390a sub ax, 0x3c */
    TR(0x14ded); if ((int16_t)AX >= 0) goto L14df1; /* 114e:390d jns 0x14df1 */
    TR(0x14def); AX = 0; /* 114e:390f xor ax, ax */
L14df1:
    TR(0x14df1); /* 114e:3911 cmp ax, word ptr [0x9fd8] */
    TR(0x14df5); if (AX > RW(DS_, 0x9fd8)) goto L14e25; /* 114e:3915 ja 0x14e25 */
L14df7:
    TR(0x14df7); AX = RW(DS_, 0x9d5c); /* 114e:3917 mov ax, word ptr [0x9d5c] */
    TR(0x14dfa); AX += 0x3c; /* 114e:391a add ax, 0x3c */
    TR(0x14dfd); /* 114e:391d cmp ax, word ptr [0x9fd8] */
    TR(0x14e01); if (AX < RW(DS_, 0x9fd8)) goto L14e25; /* 114e:3921 jb 0x14e25 */
L14e03:
    TR(0x14e03); AX = RW(DS_, 0x9d5e); /* 114e:3923 mov ax, word ptr [0x9d5e] */
    TR(0x14e06); AX -= 0x1e; /* 114e:3926 sub ax, 0x1e */
    TR(0x14e09); BX = RW(DS_, 0x9fda); /* 114e:3929 mov bx, word ptr [0x9fda] */
    TR(0x14e0d); BX -= RW(DS_, 0x9fdc); /* 114e:392d sub bx, word ptr [0x9fdc] */
    TR(0x14e11); /* 114e:3931 cmp ax, bx */
    TR(0x14e13); if (AX < BX) goto L14e25; /* 114e:3933 jb 0x14e25 */
L14e15:
    TR(0x14e15); AX -= 0x3c; /* 114e:3935 sub ax, 0x3c */
    TR(0x14e18); if ((int16_t)AX >= 0) goto L14e1c; /* 114e:3938 jns 0x14e1c */
    TR(0x14e1a); AX = 0; /* 114e:393a xor ax, ax */
L14e1c:
    TR(0x14e1c); /* 114e:393c cmp ax, bx */
    TR(0x14e1e); if (AX > BX) goto L14e25; /* 114e:393e ja 0x14e25 */
L14e20:
    TR(0x14e20); WB(DS_, 0x9fca, 0x1); /* 114e:3940 mov byte ptr [0x9fca], 1 */
L14e25:
    TR(0x14e25); WB(DS_, 0xa83e, 0x0); /* 114e:3945 mov byte ptr [0xa83e], 0 */
    TR(0x14e2a); SI = RW(DS_, 0xa0a6); /* 114e:394a mov si, word ptr [0xa0a6] */
    TR(0x14e2e); /* 114e:394e cmp word ptr [si - 0x5f58], 1 */
    TR(0x14e33); if (RW(DS_, (uint16_t)(SI + 0xa0a8)) == 0x1) goto L14e38; /* 114e:3953 je 0x14e38 */
L14e35:
    TR(0x14e35); goto L14ead; /* 114e:3955 jmp 0x14ead */
L14e38:
    TR(0x14e38); SI = 0x0; /* 114e:3958 mov si, 0 */
    TR(0x14e3b); AL = RB(DS_, (uint16_t)(SI + 0x9d84)); /* 114e:395b mov al, byte ptr [si - 0x627c] */
    TR(0x14e3f); WB(DS_, 0xa0b7, (uint8_t)(RB(DS_, 0xa0b7) + AL)); /* 114e:395f add byte ptr [0xa0b7], al */
    TR(0x14e43); /* 114e:3963 cmp byte ptr [0xa0b7], 0x64 */
    TR(0x14e48); if (RB(DS_, 0xa0b7) >= 0x64) goto L14e94; /* 114e:3968 jae 0x14e94 */
L14e4a:
    TR(0x14e4a); WB(DS_, 0x9fcc, 0x0); /* 114e:396a mov byte ptr [0x9fcc], 0 */
    TR(0x14e4f); /* 114e:396f cmp byte ptr [0x9fca], 0 */
    TR(0x14e54); if (RB(DS_, 0x9fca) == 0x0) goto L14e5e; /* 114e:3974 je 0x14e5e */
    TR(0x14e56); WB(DS_, 0x9fcc, 0x1); /* 114e:3976 mov byte ptr [0x9fcc], 1 */
    TR(0x14e5b); PUSH(0x397e); goto L150bf; /* 114e:397b call 0x150bf */
L14e5e:
    TR(0x14e5e); /* 114e:397e cmp byte ptr [0xa0cb], 0 */
    TR(0x14e63); if (RB(DS_, 0xa0cb) == 0x0) goto L14e68; /* 114e:3983 je 0x14e68 */
    TR(0x14e65); goto L15096; /* 114e:3985 jmp 0x15096 */
L14e68:
    TR(0x14e68); PUSH(0x398b); goto L150fb; /* 114e:3988 call 0x150fb */
L14e6b:
    TR(0x14e6b); /* 114e:398b test byte ptr [0x9fcb], 1 */
    TR(0x14e70); if ((uint8_t)(RB(DS_, 0x9fcb) & 0x1) == 0) goto L14e87; /* 114e:3990 je 0x14e87 */
    TR(0x14e72); SI = RW(DS_, 0x9e82); /* 114e:3992 mov si, word ptr [0x9e82] */
    TR(0x14e76); WB(DS_, 0xa0c4, 0x1); /* 114e:3996 mov byte ptr [0xa0c4], 1 */
    TR(0x14e7b); PUSH(0x399e); goto L141a3; /* 114e:399b call 0x141a3 */
L14e7e:
    TR(0x14e7e); PUSH(0x39a1); goto L142bc; /* 114e:399e call 0x142bc */
L14e81:
    TR(0x14e81); PUSH(0x39a4); goto L1366c; /* 114e:39a1 call 0x1366c */
L14e84:
    TR(0x14e84); goto L150be; /* 114e:39a4 jmp 0x150be */
L14e87:
    TR(0x14e87); /* 114e:39a7 cmp byte ptr [0xa0cb], 1 */
    TR(0x14e8c); if (RB(DS_, 0xa0cb) == 0x1) goto L14e91; /* 114e:39ac je 0x14e91 */
L14e8e:
    TR(0x14e8e); goto L15096; /* 114e:39ae jmp 0x15096 */
L14e91:
    TR(0x14e91); goto L1502e; /* 114e:39b1 jmp 0x1502e */
L14e94:
    TR(0x14e94); WB(DS_, 0xa0b7, (uint8_t)(RB(DS_, 0xa0b7) - 0x64)); /* 114e:39b4 sub byte ptr [0xa0b7], 0x64 */
    TR(0x14e99); /* 114e:39b9 cmp byte ptr [0x9fc9], 1 */
    TR(0x14e9e); if (RB(DS_, 0x9fc9) == 0x1) goto L14eb4; /* 114e:39be je 0x14eb4 */
L14ea0:
    TR(0x14ea0); /* 114e:39c0 cmp word ptr [0x9fd8], 0 */
    TR(0x14ea5); if (RW(DS_, 0x9fd8) == 0x0) goto L14eb4; /* 114e:39c5 je 0x14eb4 */
L14ea7:
    TR(0x14ea7); PUSH(0x39ca); goto L1529e; /* 114e:39c7 call 0x1529e */
L14eaa:
    TR(0x14eaa); goto L14eb7; /* 114e:39ca jmp 0x14eb7 */
L14ead:
    TR(0x14ead); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:39cd and byte ptr [0xa9ab], 0xf */
    TR(0x14eb2); if (!ZF) goto L14eb7; /* 114e:39d2 jne 0x14eb7 */
L14eb4:
    TR(0x14eb4); goto L14fb2; /* 114e:39d4 jmp 0x14fb2 */
L14eb7:
    TR(0x14eb7); SI = 0x0; /* 114e:39d7 mov si, 0 */
    TR(0x14eba); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:39da dec byte ptr [si - 0x62a6] */
    TR(0x14ebe); if (ZF) goto L14ec3; /* 114e:39de je 0x14ec3 */
    TR(0x14ec0); goto L15096; /* 114e:39e0 jmp 0x15096 */
L14ec3:
    TR(0x14ec3); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:39e3 mov al, byte ptr [si - 0x62a5] */
    TR(0x14ec7); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:39e7 mov byte ptr [si - 0x62a6], al */
    TR(0x14ecb); /* 114e:39eb test byte ptr [0xa06b], 1 */
    TR(0x14ed0); if ((uint8_t)(RB(DS_, 0xa06b) & 0x1) == 0) goto L14f1c; /* 114e:39f0 je 0x14f1c */
L14ed2:
    TR(0x14ed2); /* 114e:39f2 cmp byte ptr [si - 0x629c], 2 */
    TR(0x14ed7); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x2) goto L14eef; /* 114e:39f7 je 0x14eef */
L14ed9:
    TR(0x14ed9); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:39f9 mov word ptr [si - 0x62a8], 1 */
    TR(0x14edf); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2d4); /* 114e:39ff mov word ptr [si - 0x62ae], 0xa2d4 */
    TR(0x14ee5); WB(DS_, (uint16_t)(SI + 0x9d64), 0x2); /* 114e:3a05 mov byte ptr [si - 0x629c], 2 */
    TR(0x14eea); WB(DS_, 0xa089, 0x2); /* 114e:3a0a mov byte ptr [0xa089], 2 */
L14eef:
    TR(0x14eef); WB(DS_, 0xa08a, 0x0); /* 114e:3a0f mov byte ptr [0xa08a], 0 */
    TR(0x14ef4); WB(DS_, 0xa08b, 0x1); /* 114e:3a14 mov byte ptr [0xa08b], 1 */
    TR(0x14ef9); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:3a19 mov ax, word ptr [si - 0x62a4] */
    TR(0x14efd); /* 114e:3a1d cmp ax, 0x10 */
    TR(0x14f00); if (AX < 0x10) goto L14f19; /* 114e:3a20 jb 0x14f19 */
L14f02:
    TR(0x14f02); WB(DS_, 0xa08b, 0x0); /* 114e:3a22 mov byte ptr [0xa08b], 0 */
    TR(0x14f07); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:3a27 mov bx, word ptr [si - 0x62a8] */
    TR(0x14f0b); BX--; /* 114e:3a2b dec bx */
    TR(0x14f0c); BX &= 0x3; /* 114e:3a2c and bx, 3 */
    TR(0x14f0f); BX <<= 1; /* 114e:3a2f shl bx, 1 */
    TR(0x14f11); BX = RW(DS_, (uint16_t)(BX + 0xa094)); /* 114e:3a31 mov bx, word ptr [bx - 0x5f6c] */
    TR(0x14f15); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) - BX)); /* 114e:3a35 sub word ptr [si - 0x62a4], bx */
L14f19:
    TR(0x14f19); goto L14f84; /* 114e:3a39 jmp 0x14f84 */
L14f1c:
    TR(0x14f1c); /* 114e:3a3c test byte ptr [0xa06c], 1 */
    TR(0x14f21); if ((uint8_t)(RB(DS_, 0xa06c) & 0x1) == 0) goto L14f6c; /* 114e:3a41 je 0x14f6c */
L14f23:
    TR(0x14f23); /* 114e:3a43 cmp byte ptr [si - 0x629c], 3 */
    TR(0x14f28); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x3) goto L14f40; /* 114e:3a48 je 0x14f40 */
L14f2a:
    TR(0x14f2a); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:3a4a mov word ptr [si - 0x62a8], 1 */
    TR(0x14f30); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2e8); /* 114e:3a50 mov word ptr [si - 0x62ae], 0xa2e8 */
    TR(0x14f36); WB(DS_, (uint16_t)(SI + 0x9d64), 0x3); /* 114e:3a56 mov byte ptr [si - 0x629c], 3 */
    TR(0x14f3b); WB(DS_, 0xa089, 0x3); /* 114e:3a5b mov byte ptr [0xa089], 3 */
L14f40:
    TR(0x14f40); WB(DS_, 0xa08b, 0x0); /* 114e:3a60 mov byte ptr [0xa08b], 0 */
    TR(0x14f45); WB(DS_, 0xa08a, 0x1); /* 114e:3a65 mov byte ptr [0xa08a], 1 */
    TR(0x14f4a); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:3a6a mov ax, word ptr [si - 0x62a4] */
    TR(0x14f4e); /* 114e:3a6e cmp ax, 0xa7 */
    TR(0x14f51); if (AX > 0xa7) goto L14f6a; /* 114e:3a71 ja 0x14f6a */
L14f53:
    TR(0x14f53); WB(DS_, 0xa08a, 0x0); /* 114e:3a73 mov byte ptr [0xa08a], 0 */
    TR(0x14f58); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:3a78 mov bx, word ptr [si - 0x62a8] */
    TR(0x14f5c); BX--; /* 114e:3a7c dec bx */
    TR(0x14f5d); BX &= 0x3; /* 114e:3a7d and bx, 3 */
    TR(0x14f60); BX <<= 1; /* 114e:3a80 shl bx, 1 */
    TR(0x14f62); BX = RW(DS_, (uint16_t)(BX + 0xa08c)); /* 114e:3a82 mov bx, word ptr [bx - 0x5f74] */
    TR(0x14f66); WW(DS_, (uint16_t)(SI + 0x9d5c), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5c)) + BX)); /* 114e:3a86 add word ptr [si - 0x62a4], bx */
L14f6a:
    TR(0x14f6a); goto L14f84; /* 114e:3a8a jmp 0x14f84 */
L14f6c:
    TR(0x14f6c); /* 114e:3a8c cmp byte ptr [si - 0x629c], 1 */
    TR(0x14f71); if (RB(DS_, (uint16_t)(SI + 0x9d64)) == 0x1) goto L14f84; /* 114e:3a91 je 0x14f84 */
L14f73:
    TR(0x14f73); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:3a93 mov word ptr [si - 0x62a8], 1 */
    TR(0x14f79); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa2c0); /* 114e:3a99 mov word ptr [si - 0x62ae], 0xa2c0 */
    TR(0x14f7f); WB(DS_, (uint16_t)(SI + 0x9d64), 0x1); /* 114e:3a9f mov byte ptr [si - 0x629c], 1 */
L14f84:
    TR(0x14f84); /* 114e:3aa4 test byte ptr [0xa06a], 1 */
    TR(0x14f89); if ((uint8_t)(RB(DS_, 0xa06a) & 0x1) == 0) goto L14f9b; /* 114e:3aa9 je 0x14f9b */
L14f8b:
    TR(0x14f8b); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3aab mov ax, word ptr [si - 0x62a2] */
    TR(0x14f8f); /* 114e:3aaf cmp ax, 0xb4 */
    TR(0x14f92); if (AX > 0xb4) goto L14f99; /* 114e:3ab2 ja 0x14f99 */
L14f94:
    TR(0x14f94); WW(DS_, (uint16_t)(SI + 0x9d5e), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5e)) + 0x3)); /* 114e:3ab4 add word ptr [si - 0x62a2], 3 */
L14f99:
    TR(0x14f99); goto L14fdb; /* 114e:3ab9 jmp 0x14fdb */
L14f9b:
    TR(0x14f9b); /* 114e:3abb test byte ptr [0xa069], 1 */
    TR(0x14fa0); if ((uint8_t)(RB(DS_, 0xa069) & 0x1) == 0) goto L14fdb; /* 114e:3ac0 je 0x14fdb */
L14fa2:
    TR(0x14fa2); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3ac2 mov ax, word ptr [si - 0x62a2] */
    TR(0x14fa6); /* 114e:3ac6 cmp ax, 0x5c */
    TR(0x14fa9); if (AX < 0x5c) goto L14fb0; /* 114e:3ac9 jb 0x14fb0 */
L14fab:
    TR(0x14fab); WW(DS_, (uint16_t)(SI + 0x9d5e), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d5e)) - 0x3)); /* 114e:3acb sub word ptr [si - 0x62a2], 3 */
L14fb0:
    TR(0x14fb0); goto L14fdb; /* 114e:3ad0 jmp 0x14fdb */
L14fb2:
    TR(0x14fb2); WB(DS_, 0xa83e, 0x1); /* 114e:3ad2 mov byte ptr [0xa83e], 1 */
    TR(0x14fb7); SI = 0x0; /* 114e:3ad7 mov si, 0 */
    TR(0x14fba); /* 114e:3ada cmp byte ptr [0xa089], 3 */
    TR(0x14fbf); if (RB(DS_, 0xa089) != 0x3) goto L14fca; /* 114e:3adf jne 0x14fca */
L14fc1:
    TR(0x14fc1); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa352); /* 114e:3ae1 mov word ptr [si - 0x62ae], 0xa352 */
    TR(0x14fc7); goto L14fd0; /* 114e:3ae7 jmp 0x14fd0 */
L14fca:
    TR(0x14fca); WW(DS_, (uint16_t)(SI + 0x9d52), 0xa34e); /* 114e:3aea mov word ptr [si - 0x62ae], 0xa34e */
L14fd0:
    TR(0x14fd0); WW(DS_, (uint16_t)(SI + 0x9d58), 0x0); /* 114e:3af0 mov word ptr [si - 0x62a8], 0 */
    TR(0x14fd6); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:3af6 mov byte ptr [si - 0x629c], 0xff */
L14fdb:
    TR(0x14fdb); WB(DS_, 0x9fcc, 0x0); /* 114e:3afb mov byte ptr [0x9fcc], 0 */
    TR(0x14fe0); /* 114e:3b00 cmp byte ptr [0x9fca], 0 */
    TR(0x14fe5); if (RB(DS_, 0x9fca) == 0x0) goto L14fef; /* 114e:3b05 je 0x14fef */
L14fe7:
    TR(0x14fe7); WB(DS_, 0x9fcc, 0x1); /* 114e:3b07 mov byte ptr [0x9fcc], 1 */
    TR(0x14fec); PUSH(0x3b0f); goto L150bf; /* 114e:3b0c call 0x150bf */
L14fef:
    TR(0x14fef); /* 114e:3b0f cmp byte ptr [0xa0cb], 1 */
    TR(0x14ff4); if (RB(DS_, 0xa0cb) != 0x1) goto L14ffd; /* 114e:3b14 jne 0x14ffd */
    TR(0x14ff6); { uint16_t a_ = RW(DS_, 0xa085), b_ = 0x5; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 114e:3b16 cmp word ptr [0xa085], 5 */
    TR(0x14ffb); if (CF || ZF) goto L15023; /* 114e:3b1b jbe 0x15023 */
L14ffd:
    TR(0x14ffd); PUSH(0x3b20); goto L150fb; /* 114e:3b1d call 0x150fb */
L15000:
    TR(0x15000); /* 114e:3b20 test byte ptr [0x9fcb], 1 */
    TR(0x15005); if ((uint8_t)(RB(DS_, 0x9fcb) & 0x1) == 0) goto L1501c; /* 114e:3b25 je 0x1501c */
    TR(0x15007); SI = RW(DS_, 0x9e82); /* 114e:3b27 mov si, word ptr [0x9e82] */
    TR(0x1500b); WB(DS_, 0xa0c4, 0x1); /* 114e:3b2b mov byte ptr [0xa0c4], 1 */
    TR(0x15010); PUSH(0x3b33); goto L141a3; /* 114e:3b30 call 0x141a3 */
L15013:
    TR(0x15013); PUSH(0x3b36); goto L142bc; /* 114e:3b33 call 0x142bc */
L15016:
    TR(0x15016); PUSH(0x3b39); goto L1366c; /* 114e:3b36 call 0x1366c */
L15019:
    TR(0x15019); goto L150be; /* 114e:3b39 jmp 0x150be */
L1501c:
    TR(0x1501c); { uint8_t a_ = RB(DS_, 0xa0cb), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 114e:3b3c cmp byte ptr [0xa0cb], 1 */
    TR(0x15021); if (ZF) goto L1502e; /* 114e:3b41 je 0x1502e */
L15023:
    TR(0x15023); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:3b43 mov byte ptr [si - 0x62a6], 1 */
    TR(0x15028); PUSH(0x3b4b); goto L143ca; /* 114e:3b48 call 0x143ca */
L1502b:
    TR(0x1502b); goto L15096; /* 114e:3b4b jmp 0x15096 */
L1502e:
    TR(0x1502e); SI = 0x0; /* 114e:3b4e mov si, 0 */
    TR(0x15031); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9d5a)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(SI + 0x9d5a), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 114e:3b51 dec byte ptr [si - 0x62a6] */
    TR(0x15035); if (!ZF) goto L15096; /* 114e:3b55 jne 0x15096 */
L15037:
    TR(0x15037); AL = RB(DS_, (uint16_t)(SI + 0x9d5b)); /* 114e:3b57 mov al, byte ptr [si - 0x62a5] */
    TR(0x1503b); WB(DS_, (uint16_t)(SI + 0x9d5a), AL); /* 114e:3b5b mov byte ptr [si - 0x62a6], al */
    TR(0x1503f); BX = RW(DS_, (uint16_t)(SI + 0x9d58)); /* 114e:3b5f mov bx, word ptr [si - 0x62a8] */
    TR(0x15043); WW(DS_, (uint16_t)(SI + 0x9d58), (uint16_t)(RW(DS_, (uint16_t)(SI + 0x9d58)) + 1)); /* 114e:3b63 inc word ptr [si - 0x62a8] */
    TR(0x15047); /* 114e:3b67 cmp bx, 2 */
    TR(0x1504a); if (BX != 0x2) goto L15051; /* 114e:3b6a jne 0x15051 */
L1504c:
    TR(0x1504c); WB(DS_, 0x9fdf, 0x0); /* 114e:3b6c mov byte ptr [0x9fdf], 0 */
L15051:
    TR(0x15051); DI = RW(DS_, (uint16_t)(SI + 0x9d52)); /* 114e:3b71 mov di, word ptr [si - 0x62ae] */
    TR(0x15055); BX <<= 1; /* 114e:3b75 shl bx, 1 */
    TR(0x15057); BX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:3b77 mov bx, word ptr [bx + di] */
    TR(0x15059); BX |= BX; /* 114e:3b79 or bx, bx */
    TR(0x1505b); if ((uint16_t)BX == 0) goto L15062; /* 114e:3b7b je 0x15062 */
L1505d:
    TR(0x1505d); PUSH(0x3b80); goto L14425; /* 114e:3b7d call 0x14425 */
L15060:
    TR(0x15060); goto L15096; /* 114e:3b80 jmp 0x15096 */
L15062:
    TR(0x15062); AL = RB(DS_, 0x9d89); /* 114e:3b82 mov al, byte ptr [0x9d89] */
    TR(0x15065); BX = RW(DS_, 0xa07a); /* 114e:3b85 mov bx, word ptr [0xa07a] */
    TR(0x15069); BX--; /* 114e:3b89 dec bx */
    TR(0x1506a); BX <<= 1; /* 114e:3b8a shl bx, 1 */
    TR(0x1506c); DI = RW(DS_, (uint16_t)(BX + 0xa81a)); /* 114e:3b8c mov di, word ptr [bx - 0x57e6] */
    TR(0x15070); SI = 0x0; /* 114e:3b90 mov si, 0 */
    TR(0x15073); PUSH(0x3b96); goto L11b43; /* 114e:3b93 call 0x11b43 */
L15076:
    TR(0x15076); WB(DS_, 0xa736, AL); /* 114e:3b96 mov byte ptr [0xa736], al */
    TR(0x15079); WB(DS_, 0xa737, AH); /* 114e:3b99 mov byte ptr [0xa737], ah */
    TR(0x1507d); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:3b9d mov byte ptr [si - 0x62a6], 1 */
    TR(0x15082); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:3ba2 mov byte ptr [si - 0x62a5], 1 */
    TR(0x15087); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:3ba7 mov byte ptr [si - 0x629c], 0xff */
    TR(0x1508c); WB(DS_, 0xa0ca, 0x1); /* 114e:3bac mov byte ptr [0xa0ca], 1 */
    TR(0x15091); WB(DS_, 0x9fc9, 0x1); /* 114e:3bb1 mov byte ptr [0x9fc9], 1 */
L15096:
    TR(0x15096); DI = RW(DS_, 0xa07a); /* 114e:3bb6 mov di, word ptr [0xa07a] */
    TR(0x1509a); { uint16_t a_ = DI, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3bba cmp di, 2 */
    TR(0x1509d); if (SF != OF) goto L150a4; /* 114e:3bbd jl 0x150a4 */
L1509f:
    TR(0x1509f); { uint16_t a_ = DI, b_ = 0x5; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3bbf cmp di, 5 */
    TR(0x150a2); if (ZF || SF != OF) goto L150a6; /* 114e:3bc2 jle 0x150a6 */
L150a4:
    TR(0x150a4); goto L150be; /* 114e:3bc4 jmp 0x150be */
L150a6:
    TR(0x150a6); SI = 0x38; /* 114e:3bc6 mov si, 0x38 */
    TR(0x150a9); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x0); /* 114e:3bc9 mov word ptr [si - 0x62a4], 0 */
    TR(0x150af); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x0); /* 114e:3bcf mov word ptr [si - 0x62a2], 0 */
    TR(0x150b5); WW(DS_, (uint16_t)(SI + 0x9d54), 0x0); /* 114e:3bd5 mov word ptr [si - 0x62ac], 0 */
    TR(0x150bb); PUSH(0x3bde); goto L12892; /* 114e:3bdb call 0x12892 */
L150be:
    TR(0x150be); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3bde ret  */

/* ---- f_114e_3bdf */
L150bf:
    TR(0x150bf); PUSH(DI); /* 114e:3bdf push di */
    TR(0x150c0); AX = RW(DS_, 0x9d5c); /* 114e:3be0 mov ax, word ptr [0x9d5c] */
    TR(0x150c3); AX -= 0xa; /* 114e:3be3 sub ax, 0xa */
    TR(0x150c6); BL = RB(DS_, 0xa83e); /* 114e:3be6 mov bl, byte ptr [0xa83e] */
    TR(0x150ca); BH = 0; /* 114e:3bea xor bh, bh */
    TR(0x150cc); BX <<= 1; /* 114e:3bec shl bx, 1 */
    TR(0x150ce); DI = RW(DS_, (uint16_t)(BX + 0xa832)); /* 114e:3bee mov di, word ptr [bx - 0x57ce] */
    TR(0x150d2); /* 114e:3bf2 cmp ax, word ptr [0x9fd8] */
    TR(0x150d6); if (AX > RW(DS_, 0x9fd8)) goto L150e9; /* 114e:3bf6 ja 0x150e9 */
L150d8:
    TR(0x150d8); DI = RW(DS_, (uint16_t)(BX + 0xa83a)); /* 114e:3bf8 mov di, word ptr [bx - 0x57c6] */
    TR(0x150dc); AX += 0x14; /* 114e:3bfc add ax, 0x14 */
    TR(0x150df); /* 114e:3bff cmp ax, word ptr [0x9fd8] */
    TR(0x150e3); if (AX < RW(DS_, 0x9fd8)) goto L150e9; /* 114e:3c03 jb 0x150e9 */
L150e5:
    TR(0x150e5); DI = RW(DS_, (uint16_t)(BX + 0xa836)); /* 114e:3c05 mov di, word ptr [bx - 0x57ca] */
L150e9:
    TR(0x150e9); BH = 0x0; /* 114e:3c09 mov bh, 0 */
    TR(0x150eb); BL = RB(DS_, 0x9d81); /* 114e:3c0b mov bl, byte ptr [0x9d81] */
    TR(0x150ef); BL <<= 1; /* 114e:3c0f shl bl, 1 */
    TR(0x150f1); { uint8_t a_ = BL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)((unsigned)a_ << n_);     BL = r_;     CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = ((r_ >> 7) & 1) ^ CF;   } } /* 114e:3c11 shl bl, 1 */
    TR(0x150f3); AX = RW(DS_, (uint16_t)(BX + DI)); /* 114e:3c13 mov ax, word ptr [bx + di] */
    TR(0x150f5); WW(DS_, (uint16_t)(SI + 0x9d52), AX); /* 114e:3c15 mov word ptr [si - 0x62ae], ax */
    TR(0x150f9); DI = POP(); /* 114e:3c19 pop di */
    TR(0x150fa); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3c1a ret  */

/* ---- f_114e_3c1b */
L150fb:
    TR(0x150fb); { uint8_t a_ = RB(DS_, 0xa0cb), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3c1b cmp byte ptr [0xa0cb], 0 */
    TR(0x15100); if (ZF) goto L15103; /* 114e:3c20 je 0x15103 */
    TR(0x15102); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3c22 ret  */
L15103:
    TR(0x15103); { uint8_t a_ = RB(DS_, 0xa0cc), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 114e:3c23 cmp byte ptr [0xa0cc], 1 */
    TR(0x15108); if (CF || ZF) goto L1510f; /* 114e:3c28 jbe 0x1510f */
    TR(0x1510a); { uint8_t a_ = RB(DS_, 0xa0cc), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0xa0cc, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3c2a dec byte ptr [0xa0cc] */
    TR(0x1510e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3c2e ret  */
L1510f:
    TR(0x1510f); SI = 0x0; /* 114e:3c2f mov si, 0 */
    TR(0x15112); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3c32 mov ax, word ptr [si - 0x62a2] */
    TR(0x15116); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5c)); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 114e:3c36 or ax, word ptr [si - 0x62a4] */
    TR(0x1511a); if (!ZF) goto L1511d; /* 114e:3c3a jne 0x1511d */
    TR(0x1511c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3c3c ret  */
L1511d:
    TR(0x1511d); /* 114e:3c3d cmp word ptr [0x9d30], 0 */
    TR(0x15122); if (RW(DS_, 0x9d30) == 0x0) goto L15198; /* 114e:3c42 je 0x15198 */
L15124:
    TR(0x15124); DI = RW(DS_, 0x9d30); /* 114e:3c44 mov di, word ptr [0x9d30] */
    TR(0x15128); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:3c48 mov ax, word ptr [si - 0x62a4] */
    TR(0x1512c); /* 114e:3c4c cmp ax, word ptr [di] */
    TR(0x1512e); if (AX < RW(DS_, DI)) goto L15146; /* 114e:3c4e jb 0x15146 */
L15130:
    TR(0x15130); /* 114e:3c50 cmp ax, word ptr [di + 4] */
    TR(0x15133); if (AX > RW(DS_, (uint16_t)(DI + 0x4))) goto L15146; /* 114e:3c53 ja 0x15146 */
L15135:
    TR(0x15135); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3c55 mov ax, word ptr [si - 0x62a2] */
    TR(0x15139); /* 114e:3c59 cmp ax, word ptr [di + 2] */
    TR(0x1513c); if (AX < RW(DS_, (uint16_t)(DI + 0x2))) goto L15146; /* 114e:3c5c jb 0x15146 */
L1513e:
    TR(0x1513e); /* 114e:3c5e cmp ax, word ptr [di + 6] */
    TR(0x15141); if (AX > RW(DS_, (uint16_t)(DI + 0x6))) goto L15146; /* 114e:3c61 ja 0x15146 */
L15143:
    TR(0x15143); goto L15162; /* 114e:3c63 jmp 0x15162 */
L15146:
    TR(0x15146); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:3c66 mov ax, word ptr [si - 0x62a4] */
    TR(0x1514a); /* 114e:3c6a cmp ax, word ptr [di + 8] */
    TR(0x1514d); if (AX < RW(DS_, (uint16_t)(DI + 0x8))) goto L15198; /* 114e:3c6d jb 0x15198 */
L1514f:
    TR(0x1514f); /* 114e:3c6f cmp ax, word ptr [di + 0xc] */
    TR(0x15152); if (AX > RW(DS_, (uint16_t)(DI + 0xc))) goto L15198; /* 114e:3c72 ja 0x15198 */
    TR(0x15154); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3c74 mov ax, word ptr [si - 0x62a2] */
    TR(0x15158); /* 114e:3c78 cmp ax, word ptr [di + 0xa] */
    TR(0x1515b); if (AX < RW(DS_, (uint16_t)(DI + 0xa))) goto L15198; /* 114e:3c7b jb 0x15198 */
    TR(0x1515d); /* 114e:3c7d cmp ax, word ptr [di + 0xe] */
    TR(0x15160); if (AX > RW(DS_, (uint16_t)(DI + 0xe))) goto L15198; /* 114e:3c80 ja 0x15198 */
L15162:
    TR(0x15162); /* 114e:3c82 cmp byte ptr [0x9d33], 1 */
    TR(0x15167); if (RB(DS_, 0x9d33) == 0x1) goto L1519d; /* 114e:3c87 je 0x1519d */
L15169:
    TR(0x15169); WB(DS_, 0x9d33, 0x1); /* 114e:3c89 mov byte ptr [0x9d33], 1 */
    TR(0x1516e); WB(DS_, 0x9d32, 0x1); /* 114e:3c8e mov byte ptr [0x9d32], 1 */
    TR(0x15173); SI = 0x0; /* 114e:3c93 mov si, 0 */
    TR(0x15176); DI = 0xa7f2; /* 114e:3c96 mov di, 0xa7f2 */
    TR(0x15179); AL = RB(DS_, (uint16_t)(SI + 0x9d89)); /* 114e:3c99 mov al, byte ptr [si - 0x6277] */
    TR(0x1517d); PUSH(0x3ca0); goto L11b43; /* 114e:3c9d call 0x11b43 */
L15180:
    TR(0x15180); WB(DS_, 0xa736, AL); /* 114e:3ca0 mov byte ptr [0xa736], al */
    TR(0x15183); WB(DS_, 0xa737, AH); /* 114e:3ca3 mov byte ptr [0xa737], ah */
    TR(0x15187); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x2); /* 114e:3ca7 mov byte ptr [si - 0x62a6], 2 */
    TR(0x1518c); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x2); /* 114e:3cac mov byte ptr [si - 0x62a5], 2 */
    TR(0x15191); WW(DS_, (uint16_t)(SI + 0x9d58), 0x0); /* 114e:3cb1 mov word ptr [si - 0x62a8], 0 */
    TR(0x15197); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3cb7 ret  */
L15198:
    TR(0x15198); WB(DS_, 0x9d33, 0x0); /* 114e:3cb8 mov byte ptr [0x9d33], 0 */
L1519d:
    TR(0x1519d); /* 114e:3cbd cmp byte ptr [0x9bd2], 0 */
    TR(0x151a2); if (RB(DS_, 0x9bd2) != 0x0) goto L151ad; /* 114e:3cc2 jne 0x151ad */
L151a4:
    TR(0x151a4); /* 114e:3cc4 cmp word ptr [0x9fdc], 1 */
    TR(0x151a9); if (RW(DS_, 0x9fdc) == 0x1) goto L151ad; /* 114e:3cc9 je 0x151ad */
L151ab:
    TR(0x151ab); goto L151e7; /* 114e:3ccb jmp 0x151e7 */
L151ad:
    TR(0x151ad); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:3ccd mov ax, word ptr [si - 0x62a2] */
    TR(0x151b1); AX -= 0x4; /* 114e:3cd1 sub ax, 4 */
    TR(0x151b4); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fda); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3cd4 cmp ax, word ptr [0x9fda] */
    TR(0x151b8); if (CF || ZF) goto L151bb; /* 114e:3cd8 jbe 0x151bb */
L151ba:
    TR(0x151ba); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3cda ret  */
L151bb:
    TR(0x151bb); AX += 0x8; /* 114e:3cdb add ax, 8 */
    TR(0x151be); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fda); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3cde cmp ax, word ptr [0x9fda] */
    TR(0x151c2); if (!CF) goto L151c5; /* 114e:3ce2 jae 0x151c5 */
L151c4:
    TR(0x151c4); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3ce4 ret  */
L151c5:
    TR(0x151c5); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:3ce5 mov ax, word ptr [si - 0x62a4] */
    TR(0x151c9); /* 114e:3ce9 cmp byte ptr [0xa089], 2 */
    TR(0x151ce); if (RB(DS_, 0xa089) == 0x2) goto L151d3; /* 114e:3cee je 0x151d3 */
L151d0:
    TR(0x151d0); AX += 0x8; /* 114e:3cf0 add ax, 8 */
L151d3:
    TR(0x151d3); AX -= 0x10; /* 114e:3cf3 sub ax, 0x10 */
    TR(0x151d6); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fd8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3cf6 cmp ax, word ptr [0x9fd8] */
    TR(0x151da); if (CF || ZF) goto L151dd; /* 114e:3cfa jbe 0x151dd */
L151dc:
    TR(0x151dc); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3cfc ret  */
L151dd:
    TR(0x151dd); AX += 0x18; /* 114e:3cfd add ax, 0x18 */
    TR(0x151e0); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fd8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d00 cmp ax, word ptr [0x9fd8] */
    TR(0x151e4); if (!CF) goto L15237; /* 114e:3d04 jae 0x15237 */
L151e6:
    TR(0x151e6); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3d06 ret  */
L151e7:
    TR(0x151e7); AX = RW(DS_, 0x9fdc); /* 114e:3d07 mov ax, word ptr [0x9fdc] */
    TR(0x151ea); { uint16_t a_ = AX, b_ = 0x8; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d0a cmp ax, 8 */
    TR(0x151ed); if (CF) goto L151e6; /* 114e:3d0d jb 0x151e6 */
L151ef:
    TR(0x151ef); { uint16_t a_ = AX, b_ = 0x23; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d0f cmp ax, 0x23 */
    TR(0x151f2); if (!CF && !ZF) goto L151e6; /* 114e:3d12 ja 0x151e6 */
L151f4:
    TR(0x151f4); AX = RW(DS_, 0x9d5e); /* 114e:3d14 mov ax, word ptr [0x9d5e] */
    TR(0x151f7); AX -= 0x4; /* 114e:3d17 sub ax, 4 */
    TR(0x151fa); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fda); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d1a cmp ax, word ptr [0x9fda] */
    TR(0x151fe); if (!CF && !ZF) goto L151e6; /* 114e:3d1e ja 0x151e6 */
L15200:
    TR(0x15200); AX += 0xa; /* 114e:3d20 add ax, 0xa */
    TR(0x15203); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fda); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d23 cmp ax, word ptr [0x9fda] */
    TR(0x15207); if (CF) goto L151e6; /* 114e:3d27 jb 0x151e6 */
    TR(0x15209); AX = RW(DS_, 0x9d5c); /* 114e:3d29 mov ax, word ptr [0x9d5c] */
    TR(0x1520c); AX -= 0x4; /* 114e:3d2c sub ax, 4 */
    TR(0x1520f); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fd8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d2f cmp ax, word ptr [0x9fd8] */
    TR(0x15213); if (!CF && !ZF) goto L151e6; /* 114e:3d33 ja 0x151e6 */
    TR(0x15215); AX += 0x2b; /* 114e:3d35 add ax, 0x2b */
    TR(0x15218); { uint16_t a_ = AX, b_ = RW(DS_, 0x9fd8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3d38 cmp ax, word ptr [0x9fd8] */
    TR(0x1521c); if (CF) goto L151e6; /* 114e:3d3c jb 0x151e6 */
    TR(0x1521e); WB(DS_, 0x9fcb, 0x1); /* 114e:3d3e mov byte ptr [0x9fcb], 1 */
    TR(0x15223); WB(DS_, 0x9fdf, 0x0); /* 114e:3d43 mov byte ptr [0x9fdf], 0 */
    TR(0x15228); WB(DS_, 0xa0ca, 0x1); /* 114e:3d48 mov byte ptr [0xa0ca], 1 */
    TR(0x1522d); WB(DS_, 0x9fc9, 0x1); /* 114e:3d4d mov byte ptr [0x9fc9], 1 */
    TR(0x15232); WB(DS_, 0xa0c4, 0x1); /* 114e:3d52 mov byte ptr [0xa0c4], 1 */
L15237:
    TR(0x15237); /* 114e:3d57 cmp byte ptr [0xa0cc], 0 */
    TR(0x1523c); if (RB(DS_, 0xa0cc) != 0x0) goto L1525d; /* 114e:3d5c jne 0x1525d */
L1523e:
    TR(0x1523e); WB(DS_, 0xa0cc, 0x5); /* 114e:3d5e mov byte ptr [0xa0cc], 5 */
    TR(0x15243); WW(DS_, 0x9d26, 0x2); /* 114e:3d63 mov word ptr [0x9d26], 2 */
    TR(0x15249); PUSH(0x3d6c); goto L13f40; /* 114e:3d69 call 0x13f40 */
L1524c:
    TR(0x1524c); if (CF) goto L15250; /* 114e:3d6c jb 0x15250 */
L1524e:
    TR(0x1524e); goto L1525d; /* 114e:3d6e jmp 0x1525d */
L15250:
    TR(0x15250); /* 114e:3d70 cmp byte ptr [0x9bd2], 0 */
    TR(0x15255); if (RB(DS_, 0x9bd2) == 0x0) goto L1525a; /* 114e:3d75 je 0x1525a */
    TR(0x15257); goto L13f53; /* 114e:3d77 jmp 0x13f53 */
L1525a:
    TR(0x1525a); goto L13f80; /* 114e:3d7a jmp 0x13f80 */
L1525d:
    TR(0x1525d); WB(DS_, 0xa0cb, 0x1); /* 114e:3d7d mov byte ptr [0xa0cb], 1 */
    TR(0x15262); WW(DS_, 0x9d26, 0xff); /* 114e:3d82 mov word ptr [0x9d26], 0xff */
    TR(0x15268); DI = 0xa27e; /* 114e:3d88 mov di, 0xa27e */
    TR(0x1526b); WW(DS_, (uint16_t)(SI + 0x9d52), DI); /* 114e:3d8b mov word ptr [si - 0x62ae], di */
    TR(0x1526f); WW(DS_, (uint16_t)(SI + 0x9d58), 0x1); /* 114e:3d8f mov word ptr [si - 0x62a8], 1 */
    TR(0x15275); PUSH(ES_); /* 114e:3d95 push es */
    TR(0x15276); ES_ = RW(CS_, 0x6); /* 114e:3d96 mov es, word ptr cs:[6] */
    TR(0x1527b); DI = RW(DS_, DI); /* 114e:3d9b mov di, word ptr [di] */
    TR(0x1527d); { uint16_t a_ = DI; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     DI = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 15) & 1;     OF = ((r_ >> 15) & 1) ^ CF;   } } /* 114e:3d9d shl di, 1 */
    TR(0x1527f); DI = RW(ES_, DI); /* 114e:3d9f mov di, word ptr es:[di] */
    TR(0x15282); WW(DS_, (uint16_t)(SI + 0x9d54), DI); /* 114e:3da2 mov word ptr [si - 0x62ac], di */
    TR(0x15286); AX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:3da6 mov ax, word ptr es:[di + 2] */
    TR(0x1528a); WB(DS_, (uint16_t)(SI + 0x9d60), AL); /* 114e:3daa mov byte ptr [si - 0x62a0], al */
    TR(0x1528e); WB(DS_, (uint16_t)(SI + 0x9d61), AH); /* 114e:3dae mov byte ptr [si - 0x629f], ah */
    TR(0x15292); ES_ = POP(); /* 114e:3db2 pop es */
    TR(0x15293); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x1); /* 114e:3db3 mov byte ptr [si - 0x62a6], 1 */
    TR(0x15298); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x1); /* 114e:3db8 mov byte ptr [si - 0x62a5], 1 */
    TR(0x1529d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3dbd ret  */

/* ---- f_114e_3dbe */
L1529e:
    TR(0x1529e); WB(DS_, 0xa06b, 0x0); /* 114e:3dbe mov byte ptr [0xa06b], 0 */
    TR(0x152a3); WB(DS_, 0xa06c, 0x0); /* 114e:3dc3 mov byte ptr [0xa06c], 0 */
    TR(0x152a8); WB(DS_, 0xa069, 0x0); /* 114e:3dc8 mov byte ptr [0xa069], 0 */
    TR(0x152ad); WB(DS_, 0xa06a, 0x0); /* 114e:3dcd mov byte ptr [0xa06a], 0 */
    TR(0x152b2); SI = 0x0; /* 114e:3dd2 mov si, 0 */
    TR(0x152b5); AX = RW(DS_, 0x9fd8); /* 114e:3dd5 mov ax, word ptr [0x9fd8] */
    TR(0x152b8); AX -= 0x2; /* 114e:3dd8 sub ax, 2 */
    TR(0x152bb); /* 114e:3ddb cmp ax, word ptr [si - 0x62a4] */
    TR(0x152bf); if (AX > RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L152d2; /* 114e:3ddf ja 0x152d2 */
L152c1:
    TR(0x152c1); AX += 0x4; /* 114e:3de1 add ax, 4 */
    TR(0x152c4); /* 114e:3de4 cmp ax, word ptr [si - 0x62a4] */
    TR(0x152c8); if (AX >= RW(DS_, (uint16_t)(SI + 0x9d5c))) goto L152d7; /* 114e:3de8 jae 0x152d7 */
L152ca:
    TR(0x152ca); WB(DS_, 0xa06b, 0x1); /* 114e:3dea mov byte ptr [0xa06b], 1 */
    TR(0x152cf); goto L152d7; /* 114e:3def jmp 0x152d7 */
L152d2:
    TR(0x152d2); WB(DS_, 0xa06c, 0x1); /* 114e:3df2 mov byte ptr [0xa06c], 1 */
L152d7:
    TR(0x152d7); AX = RW(DS_, 0x9fda); /* 114e:3df7 mov ax, word ptr [0x9fda] */
    TR(0x152da); AX -= 0x4; /* 114e:3dfa sub ax, 4 */
    TR(0x152dd); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3dfd cmp ax, word ptr [si - 0x62a2] */
    TR(0x152e1); if (!CF && !ZF) goto L152f4; /* 114e:3e01 ja 0x152f4 */
L152e3:
    TR(0x152e3); AX += 0x8; /* 114e:3e03 add ax, 8 */
    TR(0x152e6); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(SI + 0x9d5e)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3e06 cmp ax, word ptr [si - 0x62a2] */
    TR(0x152ea); if (!CF) goto L152f9; /* 114e:3e0a jae 0x152f9 */
L152ec:
    TR(0x152ec); WB(DS_, 0xa069, 0x1); /* 114e:3e0c mov byte ptr [0xa069], 1 */
    TR(0x152f1); goto L152f9; /* 114e:3e11 jmp 0x152f9 */
L152f4:
    TR(0x152f4); WB(DS_, 0xa06a, 0x1); /* 114e:3e14 mov byte ptr [0xa06a], 1 */
L152f9:
    TR(0x152f9); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3e19 ret  */

/* ---- f_114e_3e1a */
L152fa:
    TR(0x152fa); AL = 0x0; /* 114e:3e1a mov al, 0 */
    TR(0x152fc); SI = RW(DS_, 0x9e82); /* 114e:3e1c mov si, word ptr [0x9e82] */
    TR(0x15300); PUSH(0x3e23); goto L1535d; /* 114e:3e20 call 0x1535d */
L15303:
    TR(0x15303); SI = RW(DS_, 0x9e84); /* 114e:3e23 mov si, word ptr [0x9e84] */
    TR(0x15307); PUSH(0x3e2a); goto L1535d; /* 114e:3e27 call 0x1535d */
L1530a:
    TR(0x1530a); SI = RW(DS_, 0x9e86); /* 114e:3e2a mov si, word ptr [0x9e86] */
    TR(0x1530e); PUSH(0x3e31); goto L1535d; /* 114e:3e2e call 0x1535d */
L15311:
    TR(0x15311); SI = RW(DS_, 0x9e88); /* 114e:3e31 mov si, word ptr [0x9e88] */
    TR(0x15315); PUSH(0x3e38); goto L1535d; /* 114e:3e35 call 0x1535d */
L15318:
    TR(0x15318); /* 114e:3e38 cmp al, 0 */
    TR(0x1531a); if (AL != 0x0) goto L1533b; /* 114e:3e3a jne 0x1533b */
L1531c:
    TR(0x1531c); SI = RW(DS_, 0x9e82); /* 114e:3e3c mov si, word ptr [0x9e82] */
    TR(0x15320); PUSH(0x3e43); goto L15384; /* 114e:3e40 call 0x15384 */
L15323:
    TR(0x15323); SI = RW(DS_, 0x9e84); /* 114e:3e43 mov si, word ptr [0x9e84] */
    TR(0x15327); PUSH(0x3e4a); goto L15384; /* 114e:3e47 call 0x15384 */
L1532a:
    TR(0x1532a); SI = RW(DS_, 0x9e86); /* 114e:3e4a mov si, word ptr [0x9e86] */
    TR(0x1532e); PUSH(0x3e51); goto L15384; /* 114e:3e4e call 0x15384 */
L15331:
    TR(0x15331); SI = RW(DS_, 0x9e88); /* 114e:3e51 mov si, word ptr [0x9e88] */
    TR(0x15335); PUSH(0x3e58); goto L15384; /* 114e:3e55 call 0x15384 */
L15338:
    TR(0x15338); goto L1534a; /* 114e:3e58 jmp 0x1534a */
L1533b:
    TR(0x1533b); /* 114e:3e5b cmp word ptr [0xa07a], 5 */
    TR(0x15340); if (RW(DS_, 0xa07a) <= 0x5) goto L1534a; /* 114e:3e60 jbe 0x1534a */
    TR(0x15342); AL++; /* 114e:3e62 inc al */
    TR(0x15344); /* 114e:3e64 cmp al, 5 */
    TR(0x15346); if (AL != 0x5) goto L1534a; /* 114e:3e66 jne 0x1534a */
    TR(0x15348); AL = 0x3; /* 114e:3e68 mov al, 3 */
L1534a:
    TR(0x1534a); AL++; /* 114e:3e6a inc al */
    TR(0x1534c); /* 114e:3e6c cmp al, 3 */
    TR(0x1534e); if (AL <= 0x3) goto L15352; /* 114e:3e6e jbe 0x15352 */
    TR(0x15350); AL++; /* 114e:3e70 inc al */
L15352:
    TR(0x15352); { uint8_t a_ = AL, b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3e72 cmp al, 6 */
    TR(0x15354); if (!ZF) goto L1535a; /* 114e:3e74 jne 0x1535a */
    TR(0x15356); AX = 0x1; /* 114e:3e76 mov ax, 1 */
    TR(0x15359); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3e79 ret  */
L1535a:
    TR(0x1535a); AH = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:3e7a xor ah, ah */
    TR(0x1535c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3e7c ret  */

/* ---- f_114e_3e7d */
L1535d:
    TR(0x1535d); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3e7d cmp si, -1 */
    TR(0x15360); if (ZF) goto L15383; /* 114e:3e80 je 0x15383 */
L15362:
    TR(0x15362); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3e82 cmp word ptr [si - 0x61ce], -1 */
    TR(0x15367); if (ZF) goto L15383; /* 114e:3e87 je 0x15383 */
L15369:
    TR(0x15369); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e40)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3e89 cmp byte ptr [si - 0x61c0], 0 */
    TR(0x1536e); if (ZF) goto L15383; /* 114e:3e8e je 0x15383 */
L15370:
    TR(0x15370); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3e90 cmp byte ptr [si - 0x61c9], al */
    TR(0x15374); if (CF) goto L15383; /* 114e:3e94 jb 0x15383 */
L15376:
    TR(0x15376); AL = RB(DS_, (uint16_t)(SI + 0x9e37)); /* 114e:3e96 mov al, byte ptr [si - 0x61c9] */
    TR(0x1537a); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e35)), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3e9a cmp byte ptr [si - 0x61cb], 1 */
    TR(0x1537f); if (CF) goto L15383; /* 114e:3e9f jb 0x15383 */
L15381:
    TR(0x15381); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 114e:3ea1 inc al */
L15383:
    TR(0x15383); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3ea3 ret  */

/* ---- f_114e_3ea4 */
L15384:
    TR(0x15384); { uint16_t a_ = SI, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3ea4 cmp si, -1 */
    TR(0x15387); if (ZF) goto L1539a; /* 114e:3ea7 je 0x1539a */
L15389:
    TR(0x15389); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x9e32)), b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:3ea9 cmp word ptr [si - 0x61ce], -1 */
    TR(0x1538e); if (ZF) goto L1539a; /* 114e:3eae je 0x1539a */
    TR(0x15390); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e37)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3eb0 cmp byte ptr [si - 0x61c9], al */
    TR(0x15394); if (CF) goto L1539a; /* 114e:3eb4 jb 0x1539a */
    TR(0x15396); AL = RB(DS_, (uint16_t)(SI + 0x9e37)); /* 114e:3eb6 mov al, byte ptr [si - 0x61c9] */
L1539a:
    TR(0x1539a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3eba ret  */

/* ---- f_114e_3ebb */
L1539b:
    TR(0x1539b); AL = RB(DS_, 0x9dc1); /* 114e:3ebb mov al, byte ptr [0x9dc1] */
    TR(0x1539e); /* 114e:3ebe cmp word ptr [0x9e82], -1 */
    TR(0x153a3); if (RW(DS_, 0x9e82) == 0xffff) goto L153af; /* 114e:3ec3 je 0x153af */
    TR(0x153a5); SI = RW(DS_, 0x9e82); /* 114e:3ec5 mov si, word ptr [0x9e82] */
    TR(0x153a9); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e42)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3ec9 cmp byte ptr [si - 0x61be], al */
    TR(0x153ad); if (ZF) goto L153e2; /* 114e:3ecd je 0x153e2 */
L153af:
    TR(0x153af); /* 114e:3ecf cmp word ptr [0x9e84], -1 */
    TR(0x153b4); if (RW(DS_, 0x9e84) == 0xffff) goto L153c0; /* 114e:3ed4 je 0x153c0 */
    TR(0x153b6); SI = RW(DS_, 0x9e84); /* 114e:3ed6 mov si, word ptr [0x9e84] */
    TR(0x153ba); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e42)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3eda cmp byte ptr [si - 0x61be], al */
    TR(0x153be); if (ZF) goto L153e2; /* 114e:3ede je 0x153e2 */
L153c0:
    TR(0x153c0); /* 114e:3ee0 cmp word ptr [0x9e86], -1 */
    TR(0x153c5); if (RW(DS_, 0x9e86) == 0xffff) goto L153d1; /* 114e:3ee5 je 0x153d1 */
    TR(0x153c7); SI = RW(DS_, 0x9e86); /* 114e:3ee7 mov si, word ptr [0x9e86] */
    TR(0x153cb); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e42)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3eeb cmp byte ptr [si - 0x61be], al */
    TR(0x153cf); if (ZF) goto L153e2; /* 114e:3eef je 0x153e2 */
L153d1:
    TR(0x153d1); /* 114e:3ef1 cmp word ptr [0x9e88], -1 */
    TR(0x153d6); if (RW(DS_, 0x9e88) == 0xffff) goto L153e3; /* 114e:3ef6 je 0x153e3 */
    TR(0x153d8); SI = RW(DS_, 0x9e88); /* 114e:3ef8 mov si, word ptr [0x9e88] */
    TR(0x153dc); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x9e42)), b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:3efc cmp byte ptr [si - 0x61be], al */
    TR(0x153e0); if (!ZF) goto L153e3; /* 114e:3f00 jne 0x153e3 */
L153e2:
    TR(0x153e2); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3f02 ret  */
L153e3:
    TR(0x153e3); DX = 0xab3d; /* 114e:3f03 mov dx, 0xab3d */
    TR(0x153e6); AX = 0; /* 114e:3f06 xor ax, ax */
    TR(0x153e8); PUSH(0x3f0b); goto L17f7f; /* 114e:3f08 call 0x17f7f */
L153eb:
    TR(0x153eb); WB(DS_, (uint16_t)(BX + SI), (uint8_t)(RB(DS_, (uint16_t)(BX + SI)) + AL)); /* 114e:3f0b add byte ptr [bx + si], al */
    TR(0x153ed); WB(DS_, (uint16_t)(BX + SI), (uint8_t)(RB(DS_, (uint16_t)(BX + SI)) + AL)); /* 114e:3f0d add byte ptr [bx + si], al */
    TR(0x153ef); { uint8_t a_ = RB(DS_, 0x8e56), b_ = AL; unsigned r_ = (unsigned)a_ + b_;   WB(DS_, 0x8e56, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 114e:3f0f add byte ptr [0x8e56], al */
    goto L153f3;

/* ---- f_114e_3f10 */
L153f0:
    TR(0x153f0); PUSH(ES_); /* 114e:3f10 push es */
    TR(0x153f1); PUSH(SI); /* 114e:3f11 push si */
    TR(0x153f2); ES_ = RW(DS_, 0x9fac); /* 114e:3f12 mov es, word ptr [0x9fac] */
    goto L153f6;
L153f3:
    TR(0x153f3); PUSH(ES_); /* 114e:3f13 push es */
    TR(0x153f4); LODSB(DS_); /* 114e:3f14 lodsb al, byte ptr [si] */
    TR(0x153f5); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 114e:3f15 lahf  */
L153f6:
    TR(0x153f6); PUSH(GETFLAGS()); /* 114e:3f16 pushf  */
    TR(0x153f7); AH = 0; /* 114e:3f17 xor ah, ah */
    TR(0x153f9); DI = AX; /* 114e:3f19 mov di, ax */
    TR(0x153fb); DI += 0x9f94; /* 114e:3f1b add di, 0x9f94 */
    TR(0x153ff); DI = RW(DS_, DI); /* 114e:3f1f mov di, word ptr [di] */
    TR(0x15401); SI = RW(DS_, 0x9fc5); /* 114e:3f21 mov si, word ptr [0x9fc5] */
    TR(0x15405); SI <<= 1; /* 114e:3f25 shl si, 1 */
    TR(0x15407); SI += 0x8000; /* 114e:3f27 add si, 0x8000 */
    TR(0x1540b); SI = RW(DS_, SI); /* 114e:3f2b mov si, word ptr [si] */
    TR(0x1540d); AX = RW(DS_, 0x9fc3); /* 114e:3f2d mov ax, word ptr [0x9fc3] */
    TR(0x15410); AX >>= 1; /* 114e:3f30 shr ax, 1 */
    TR(0x15412); AX >>= 1; /* 114e:3f32 shr ax, 1 */
    TR(0x15414); SI += AX; /* 114e:3f34 add si, ax */
    TR(0x15416); SETFLAGS(POP()); /* 114e:3f36 popf  */
L15417:
    TR(0x15417); if (CF) goto L1541b; /* 114e:3f37 jb 0x1541b */
L15419:
    TR(0x15419); goto L1548d; /* 114e:3f39 jmp 0x1548d */
L1541b:
    TR(0x1541b); BX += 0x9f66; /* 114e:3f3b add bx, 0x9f66 */
    TR(0x1541f); BX = RW(DS_, BX); /* 114e:3f3f mov bx, word ptr [bx] */
    TR(0x15421); AX = RW(DS_, 0x9fc3); /* 114e:3f41 mov ax, word ptr [0x9fc3] */
    TR(0x15424); AX &= 0x3; /* 114e:3f44 and ax, 3 */
    TR(0x15427); AX <<= 1; /* 114e:3f47 shl ax, 1 */
    TR(0x15429); AX <<= 1; /* 114e:3f49 shl ax, 1 */
    TR(0x1542b); AX <<= 1; /* 114e:3f4b shl ax, 1 */
    TR(0x1542d); BX += AX; /* 114e:3f4d add bx, ax */
    TR(0x1542f); AL = RB(ES_, SI); /* 114e:3f4f mov al, byte ptr es:[si] */
    TR(0x15432); WB(DS_, DI, AL); /* 114e:3f52 mov byte ptr [di], al */
    TR(0x15434); CX = RW(DS_, BX); /* 114e:3f54 mov cx, word ptr [bx] */
    TR(0x15436); AL &= CH; /* 114e:3f56 and al, ch */
    TR(0x15438); AL |= CL; /* 114e:3f58 or al, cl */
    TR(0x1543a); WB(ES_, SI, AL); /* 114e:3f5a mov byte ptr es:[si], al */
    TR(0x1543d); BX += 0x2; /* 114e:3f5d add bx, 2 */
    TR(0x15440); DI++; /* 114e:3f60 inc di */
    TR(0x15441); SI++; /* 114e:3f61 inc si */
    TR(0x15442); AL = RB(ES_, SI); /* 114e:3f62 mov al, byte ptr es:[si] */
    TR(0x15445); WB(DS_, DI, AL); /* 114e:3f65 mov byte ptr [di], al */
    TR(0x15447); CX = RW(DS_, BX); /* 114e:3f67 mov cx, word ptr [bx] */
    TR(0x15449); AL &= CH; /* 114e:3f69 and al, ch */
    TR(0x1544b); AL |= CL; /* 114e:3f6b or al, cl */
    TR(0x1544d); WB(ES_, SI, AL); /* 114e:3f6d mov byte ptr es:[si], al */
    TR(0x15450); BX += 0x2; /* 114e:3f70 add bx, 2 */
    TR(0x15453); DI++; /* 114e:3f73 inc di */
    TR(0x15454); SI = RW(DS_, 0x9fc5); /* 114e:3f74 mov si, word ptr [0x9fc5] */
    TR(0x15458); SI++; /* 114e:3f78 inc si */
    TR(0x15459); SI <<= 1; /* 114e:3f79 shl si, 1 */
    TR(0x1545b); SI += 0x8000; /* 114e:3f7b add si, 0x8000 */
    TR(0x1545f); SI = RW(DS_, SI); /* 114e:3f7f mov si, word ptr [si] */
    TR(0x15461); AX = RW(DS_, 0x9fc3); /* 114e:3f81 mov ax, word ptr [0x9fc3] */
    TR(0x15464); AX >>= 1; /* 114e:3f84 shr ax, 1 */
    TR(0x15466); AX >>= 1; /* 114e:3f86 shr ax, 1 */
    TR(0x15468); SI += AX; /* 114e:3f88 add si, ax */
    TR(0x1546a); AL = RB(ES_, SI); /* 114e:3f8a mov al, byte ptr es:[si] */
    TR(0x1546d); WB(DS_, DI, AL); /* 114e:3f8d mov byte ptr [di], al */
    TR(0x1546f); CX = RW(DS_, BX); /* 114e:3f8f mov cx, word ptr [bx] */
    TR(0x15471); AL &= CH; /* 114e:3f91 and al, ch */
    TR(0x15473); AL |= CL; /* 114e:3f93 or al, cl */
    TR(0x15475); WB(ES_, SI, AL); /* 114e:3f95 mov byte ptr es:[si], al */
    TR(0x15478); BX += 0x2; /* 114e:3f98 add bx, 2 */
    TR(0x1547b); DI++; /* 114e:3f9b inc di */
    TR(0x1547c); SI++; /* 114e:3f9c inc si */
    TR(0x1547d); AL = RB(ES_, SI); /* 114e:3f9d mov al, byte ptr es:[si] */
    TR(0x15480); WB(DS_, DI, AL); /* 114e:3fa0 mov byte ptr [di], al */
    TR(0x15482); CX = RW(DS_, BX); /* 114e:3fa2 mov cx, word ptr [bx] */
    TR(0x15484); AL &= CH; /* 114e:3fa4 and al, ch */
    TR(0x15486); { uint8_t a_ = AL, b_ = CL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:3fa6 or al, cl */
    TR(0x15488); WB(ES_, SI, AL); /* 114e:3fa8 mov byte ptr es:[si], al */
    TR(0x1548b); goto L154bc; /* 114e:3fab jmp 0x154bc */
L1548d:
    TR(0x1548d); AL = RB(DS_, DI); /* 114e:3fad mov al, byte ptr [di] */
    TR(0x1548f); WB(ES_, SI, AL); /* 114e:3faf mov byte ptr es:[si], al */
    TR(0x15492); DI++; /* 114e:3fb2 inc di */
    TR(0x15493); SI++; /* 114e:3fb3 inc si */
    TR(0x15494); AL = RB(DS_, DI); /* 114e:3fb4 mov al, byte ptr [di] */
    TR(0x15496); WB(ES_, SI, AL); /* 114e:3fb6 mov byte ptr es:[si], al */
    TR(0x15499); DI++; /* 114e:3fb9 inc di */
    TR(0x1549a); SI = RW(DS_, 0x9fc5); /* 114e:3fba mov si, word ptr [0x9fc5] */
    TR(0x1549e); SI++; /* 114e:3fbe inc si */
    TR(0x1549f); SI <<= 1; /* 114e:3fbf shl si, 1 */
    TR(0x154a1); SI += 0x8000; /* 114e:3fc1 add si, 0x8000 */
    TR(0x154a5); SI = RW(DS_, SI); /* 114e:3fc5 mov si, word ptr [si] */
    TR(0x154a7); AX = RW(DS_, 0x9fc3); /* 114e:3fc7 mov ax, word ptr [0x9fc3] */
    TR(0x154aa); AX >>= 1; /* 114e:3fca shr ax, 1 */
    TR(0x154ac); AX >>= 1; /* 114e:3fcc shr ax, 1 */
    TR(0x154ae); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 114e:3fce add si, ax */
    TR(0x154b0); AL = RB(DS_, DI); /* 114e:3fd0 mov al, byte ptr [di] */
    TR(0x154b2); WB(ES_, SI, AL); /* 114e:3fd2 mov byte ptr es:[si], al */
    TR(0x154b5); DI++; /* 114e:3fd5 inc di */
    TR(0x154b6); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:3fd6 inc si */
    TR(0x154b7); AL = RB(DS_, DI); /* 114e:3fd7 mov al, byte ptr [di] */
    TR(0x154b9); WB(ES_, SI, AL); /* 114e:3fd9 mov byte ptr es:[si], al */
L154bc:
    TR(0x154bc); SI = POP(); /* 114e:3fdc pop si */
    TR(0x154bd); ES_ = POP(); /* 114e:3fdd pop es */
    TR(0x154be); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:3fde ret  */

/* ---- f_114e_3fdf */
L154bf:
    TR(0x154bf); PUSH(ES_); /* 114e:3fdf push es */
    TR(0x154c0); if (CF) goto L154ed; /* 114e:3fe0 jb 0x154ed */
L154c2:
    TR(0x154c2); WB(CS_, 0x69c8, 0x0); /* 114e:3fe2 mov byte ptr cs:[0x69c8], 0 */
    TR(0x154c8); /* 114e:3fe8 nop  */
    TR(0x154c9); /* 114e:3fe9 cmp di, 0xc226 */
    TR(0x154cd); if (DI == 0xc226) goto L154d6; /* 114e:3fed je 0x154d6 */
L154cf:
    TR(0x154cf); WB(CS_, 0x69c8, 0x1); /* 114e:3fef mov byte ptr cs:[0x69c8], 1 */
    TR(0x154d5); /* 114e:3ff5 nop  */
L154d6:
    TR(0x154d6); /* 114e:3ff6 cmp ax, 0x10 */
    TR(0x154d9); if ((int16_t)AX < (int16_t)0x10) goto L1552f; /* 114e:3ff9 jl 0x1552f */
L154db:
    TR(0x154db); /* 114e:3ffb cmp ax, 0xca */
    TR(0x154de); if (AX > 0xca) goto L1552f; /* 114e:3ffe ja 0x1552f */
L154e0:
    TR(0x154e0); /* 114e:4000 cmp bx, 0x38 */
    TR(0x154e3); if ((int16_t)BX < (int16_t)0x38) goto L1552f; /* 114e:4003 jl 0x1552f */
L154e5:
    TR(0x154e5); /* 114e:4005 cmp bx, 0xb4 */
    TR(0x154e9); if (BX > 0xb4) goto L1552f; /* 114e:4009 ja 0x1552f */
L154eb:
    TR(0x154eb); goto L15509; /* 114e:400b jmp 0x15509 */
L154ed:
    TR(0x154ed); WB(CS_, 0x69c8, 0xff); /* 114e:400d mov byte ptr cs:[0x69c8], 0xff */
    TR(0x154f3); /* 114e:4013 nop  */
    TR(0x154f4); /* 114e:4014 cmp ax, 0xe0 */
    TR(0x154f7); if ((int16_t)AX < (int16_t)0xe0) goto L1552f; /* 114e:4017 jl 0x1552f */
L154f9:
    TR(0x154f9); /* 114e:4019 cmp ax, 0x138 */
    TR(0x154fc); if (AX > 0x138) goto L1552f; /* 114e:401c ja 0x1552f */
L154fe:
    TR(0x154fe); /* 114e:401e cmp bx, 0x34 */
    TR(0x15501); if ((int16_t)BX < (int16_t)0x34) goto L1552f; /* 114e:4021 jl 0x1552f */
L15503:
    TR(0x15503); /* 114e:4023 cmp bx, 0xb4 */
    TR(0x15507); if (BX > 0xb4) goto L1552f; /* 114e:4027 ja 0x1552f */
L15509:
    TR(0x15509); WW(CS_, 0xc, AX); /* 114e:4029 mov word ptr cs:[0xc], ax */
    TR(0x1550d); AX >>= 1; /* 114e:402d shr ax, 1 */
    TR(0x1550f); AX >>= 1; /* 114e:402f shr ax, 1 */
    TR(0x15511); AX |= AX; /* 114e:4031 or ax, ax */
    TR(0x15513); if ((uint16_t)AX == 0) goto L15535; /* 114e:4033 je 0x15535 */
L15515:
    TR(0x15515); WW(CS_, 0x8, AX); /* 114e:4035 mov word ptr cs:[8], ax */
    TR(0x15519); WW(CS_, 0xa, BX); /* 114e:4039 mov word ptr cs:[0xa], bx */
    TR(0x1551e); WB(CS_, 0xe, 0x4); /* 114e:403e mov byte ptr cs:[0xe], 4 */
    TR(0x15524); WB(CS_, 0xf, 0x4); /* 114e:4044 mov byte ptr cs:[0xf], 4 */
    TR(0x1552a); PUSH(0x404d); goto L16485; /* 114e:404a call 0x16485 */
L1552d:
    TR(0x1552d); ES_ = POP(); /* 114e:404d pop es */
    TR(0x1552e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:404e ret  */
L1552f:
    TR(0x1552f); AX = 0; /* 114e:404f sub ax, ax */
    TR(0x15531); BX = AX; /* 114e:4051 mov bx, ax */
    TR(0x15533); goto L15515; /* 114e:4053 jmp 0x15515 */
L15535:
    TR(0x15535); DX = 0xaac8; /* 114e:4055 mov dx, 0xaac8 */
    TR(0x15538); AX = 0x0; /* 114e:4058 mov ax, 0 */
    TR(0x1553b); PUSH(0x405e); goto L17f7f; /* 114e:405b call 0x17f7f */

/* ---- f_114e_405e */
L1553e:
    TR(0x1553e); WB(DS_, 0xa9ab, 0x0); /* 114e:405e mov byte ptr [0xa9ab], 0 */
    TR(0x15543); WB(DS_, 0xa9ac, 0x0); /* 114e:4063 mov byte ptr [0xa9ac], 0 */
    TR(0x15548); WB(DS_, 0xa068, 0x0); /* 114e:4068 mov byte ptr [0xa068], 0 */
    TR(0x1554d); WB(DS_, 0xa06b, 0x0); /* 114e:406d mov byte ptr [0xa06b], 0 */
    TR(0x15552); WB(DS_, 0xa06c, 0x0); /* 114e:4072 mov byte ptr [0xa06c], 0 */
    TR(0x15557); WB(DS_, 0xa069, 0x0); /* 114e:4077 mov byte ptr [0xa069], 0 */
    TR(0x1555c); WB(DS_, 0xa06a, 0x0); /* 114e:407c mov byte ptr [0xa06a], 0 */
    TR(0x15561); WB(DS_, 0xa06d, 0x0); /* 114e:4081 mov byte ptr [0xa06d], 0 */
    TR(0x15566); WB(DS_, 0xa070, 0x0); /* 114e:4086 mov byte ptr [0xa070], 0 */
    TR(0x1556b); WB(DS_, 0xa071, 0x0); /* 114e:408b mov byte ptr [0xa071], 0 */
    TR(0x15570); WB(DS_, 0xa06e, 0x0); /* 114e:4090 mov byte ptr [0xa06e], 0 */
    TR(0x15575); WB(DS_, 0xa06f, 0x0); /* 114e:4095 mov byte ptr [0xa06f], 0 */
    TR(0x1557a); /* 114e:409a cmp byte ptr [0xabf9], 0x43 */
    TR(0x1557f); if (RB(DS_, 0xabf9) != 0x43) goto L155e8; /* 114e:409f jne 0x155e8 */
L15581:
    TR(0x15581); /* 114e:40a1 cmp byte ptr [0xac02], 0 */
    TR(0x15586); if (RB(DS_, 0xac02) != 0x0) goto L1558b; /* 114e:40a6 jne 0x1558b */
L15588:
    TR(0x15588); goto L1566d; /* 114e:40a8 jmp 0x1566d */
L1558b:
    TR(0x1558b); PUSH(0x40ae); goto L157b6; /* 114e:40ab call 0x157b6 */
L1558e:
    TR(0x1558e); AL |= AL; /* 114e:40ae or al, al */
    TR(0x15590); if ((uint8_t)AL != 0) goto L15595; /* 114e:40b0 jne 0x15595 */
    TR(0x15592); goto L1566d; /* 114e:40b2 jmp 0x1566d */
L15595:
    TR(0x15595); /* 114e:40b5 cmp word ptr [0xa0a4], 0 */
    TR(0x1559a); if (RW(DS_, 0xa0a4) != 0x0) goto L155c2; /* 114e:40ba jne 0x155c2 */
L1559c:
    TR(0x1559c); /* 114e:40bc test al, 1 */
    TR(0x1559e); if ((uint8_t)(AL & 0x1) == 0) goto L155a3; /* 114e:40be je 0x155a3 */
    TR(0x155a0); PUSH(0x40c3); goto L15745; /* 114e:40c0 call 0x15745 */
L155a3:
    TR(0x155a3); /* 114e:40c3 test al, 2 */
    TR(0x155a5); if ((uint8_t)(AL & 0x2) == 0) goto L155aa; /* 114e:40c5 je 0x155aa */
    TR(0x155a7); PUSH(0x40ca); goto L15750; /* 114e:40c7 call 0x15750 */
L155aa:
    TR(0x155aa); /* 114e:40ca test al, 4 */
    TR(0x155ac); if ((uint8_t)(AL & 0x4) == 0) goto L155b1; /* 114e:40cc je 0x155b1 */
    TR(0x155ae); PUSH(0x40d1); goto L1575b; /* 114e:40ce call 0x1575b */
L155b1:
    TR(0x155b1); /* 114e:40d1 test al, 8 */
    TR(0x155b3); if ((uint8_t)(AL & 0x8) == 0) goto L155b8; /* 114e:40d3 je 0x155b8 */
    TR(0x155b5); PUSH(0x40d8); goto L15766; /* 114e:40d5 call 0x15766 */
L155b8:
    TR(0x155b8); /* 114e:40d8 test al, 0x10 */
    TR(0x155ba); if ((uint8_t)(AL & 0x10) == 0) goto L155bf; /* 114e:40da je 0x155bf */
    TR(0x155bc); PUSH(0x40df); goto L15771; /* 114e:40dc call 0x15771 */
L155bf:
    TR(0x155bf); goto L1566d; /* 114e:40df jmp 0x1566d */
L155c2:
    TR(0x155c2); /* 114e:40e2 test al, 1 */
    TR(0x155c4); if ((uint8_t)(AL & 0x1) == 0) goto L155c9; /* 114e:40e4 je 0x155c9 */
    TR(0x155c6); PUSH(0x40e9); goto L1577f; /* 114e:40e6 call 0x1577f */
L155c9:
    TR(0x155c9); /* 114e:40e9 test al, 2 */
    TR(0x155cb); if ((uint8_t)(AL & 0x2) == 0) goto L155d0; /* 114e:40eb je 0x155d0 */
    TR(0x155cd); PUSH(0x40f0); goto L1578a; /* 114e:40ed call 0x1578a */
L155d0:
    TR(0x155d0); /* 114e:40f0 test al, 4 */
    TR(0x155d2); if ((uint8_t)(AL & 0x4) == 0) goto L155d7; /* 114e:40f2 je 0x155d7 */
    TR(0x155d4); PUSH(0x40f7); goto L15795; /* 114e:40f4 call 0x15795 */
L155d7:
    TR(0x155d7); /* 114e:40f7 test al, 8 */
    TR(0x155d9); if ((uint8_t)(AL & 0x8) == 0) goto L155de; /* 114e:40f9 je 0x155de */
    TR(0x155db); PUSH(0x40fe); goto L157a0; /* 114e:40fb call 0x157a0 */
L155de:
    TR(0x155de); /* 114e:40fe test al, 0x10 */
    TR(0x155e0); if ((uint8_t)(AL & 0x10) == 0) goto L155e5; /* 114e:4100 je 0x155e5 */
    TR(0x155e2); PUSH(0x4105); goto L157ab; /* 114e:4102 call 0x157ab */
L155e5:
    TR(0x155e5); goto L1566d; /* 114e:4105 jmp 0x1566d */
L155e8:
    TR(0x155e8); /* 114e:4108 cmp byte ptr [0xac02], 0 */
    TR(0x155ed); if (RB(DS_, 0xac02) == 0x0) goto L155ff; /* 114e:410d je 0x155ff */
    TR(0x155ef); PUSH(0x4112); goto L157b6; /* 114e:410f call 0x157b6 */
L155f2:
    TR(0x155f2); AL |= AL; /* 114e:4112 or al, al */
    TR(0x155f4); if ((uint8_t)AL == 0) goto L1566d; /* 114e:4114 je 0x1566d */
    TR(0x155f6); /* 114e:4116 cmp word ptr [0xa0a4], 0 */
    TR(0x155fb); if (RW(DS_, 0xa0a4) == 0x0) goto L155c2; /* 114e:411b je 0x155c2 */
    TR(0x155fd); goto L1559c; /* 114e:411d jmp 0x1559c */
L155ff:
    TR(0x155ff); /* 114e:411f cmp word ptr [0xa0a4], 0 */
    TR(0x15604); if (RW(DS_, 0xa0a4) == 0x0) goto L1563b; /* 114e:4124 je 0x1563b */
L15606:
    TR(0x15606); /* 114e:4126 test byte ptr [0x9ff9], 1 */
    TR(0x1560b); if ((uint8_t)(RB(DS_, 0x9ff9) & 0x1) == 0) goto L15610; /* 114e:412b je 0x15610 */
L1560d:
    TR(0x1560d); PUSH(0x4130); goto L15745; /* 114e:412d call 0x15745 */
L15610:
    TR(0x15610); /* 114e:4130 test byte ptr [0xa015], 1 */
    TR(0x15615); if ((uint8_t)(RB(DS_, 0xa015) & 0x1) == 0) goto L1561a; /* 114e:4135 je 0x1561a */
L15617:
    TR(0x15617); PUSH(0x413a); goto L15750; /* 114e:4137 call 0x15750 */
L1561a:
    TR(0x1561a); /* 114e:413a test byte ptr [0xa006], 1 */
    TR(0x1561f); if ((uint8_t)(RB(DS_, 0xa006) & 0x1) == 0) goto L15624; /* 114e:413f je 0x15624 */
L15621:
    TR(0x15621); PUSH(0x4144); goto L1575b; /* 114e:4141 call 0x1575b */
L15624:
    TR(0x15624); /* 114e:4144 test byte ptr [0xa008], 1 */
    TR(0x15629); if ((uint8_t)(RB(DS_, 0xa008) & 0x1) == 0) goto L1562e; /* 114e:4149 je 0x1562e */
L1562b:
    TR(0x1562b); PUSH(0x414e); goto L15766; /* 114e:414b call 0x15766 */
L1562e:
    TR(0x1562e); /* 114e:414e test byte ptr [0xa012], 1 */
    TR(0x15633); if ((uint8_t)(RB(DS_, 0xa012) & 0x1) == 0) goto L15638; /* 114e:4153 je 0x15638 */
L15635:
    TR(0x15635); PUSH(0x4158); goto L15771; /* 114e:4155 call 0x15771 */
L15638:
    TR(0x15638); goto L1566d; /* 114e:4158 jmp 0x1566d */
L1563b:
    TR(0x1563b); /* 114e:415b test byte ptr [0x9ff9], 1 */
    TR(0x15640); if ((uint8_t)(RB(DS_, 0x9ff9) & 0x1) == 0) goto L15645; /* 114e:4160 je 0x15645 */
    TR(0x15642); PUSH(0x4165); goto L1577f; /* 114e:4162 call 0x1577f */
L15645:
    TR(0x15645); /* 114e:4165 test byte ptr [0xa015], 1 */
    TR(0x1564a); if ((uint8_t)(RB(DS_, 0xa015) & 0x1) == 0) goto L1564f; /* 114e:416a je 0x1564f */
    TR(0x1564c); PUSH(0x416f); goto L1578a; /* 114e:416c call 0x1578a */
L1564f:
    TR(0x1564f); /* 114e:416f test byte ptr [0xa006], 1 */
    TR(0x15654); if ((uint8_t)(RB(DS_, 0xa006) & 0x1) == 0) goto L15659; /* 114e:4174 je 0x15659 */
    TR(0x15656); PUSH(0x4179); goto L15795; /* 114e:4176 call 0x15795 */
L15659:
    TR(0x15659); /* 114e:4179 test byte ptr [0xa008], 1 */
    TR(0x1565e); if ((uint8_t)(RB(DS_, 0xa008) & 0x1) == 0) goto L15663; /* 114e:417e je 0x15663 */
    TR(0x15660); PUSH(0x4183); goto L157a0; /* 114e:4180 call 0x157a0 */
L15663:
    TR(0x15663); /* 114e:4183 test byte ptr [0xa012], 1 */
    TR(0x15668); if ((uint8_t)(RB(DS_, 0xa012) & 0x1) == 0) goto L1566d; /* 114e:4188 je 0x1566d */
    TR(0x1566a); PUSH(0x418d); goto L157ab; /* 114e:418a call 0x157ab */
L1566d:
    TR(0x1566d); /* 114e:418d cmp word ptr [0xa0a4], 0 */
    TR(0x15672); if (RW(DS_, 0xa0a4) != 0x0) goto L156d1; /* 114e:4192 jne 0x156d1 */
L15674:
    TR(0x15674); /* 114e:4194 test byte ptr [0xa030], 1 */
    TR(0x15679); if ((uint8_t)(RB(DS_, 0xa030) & 0x1) == 0) goto L1567e; /* 114e:4199 je 0x1567e */
L1567b:
    TR(0x1567b); PUSH(0x419e); goto L15745; /* 114e:419b call 0x15745 */
L1567e:
    TR(0x1567e); /* 114e:419e test byte ptr [0xa038], 1 */
    TR(0x15683); if ((uint8_t)(RB(DS_, 0xa038) & 0x1) == 0) goto L15688; /* 114e:41a3 je 0x15688 */
L15685:
    TR(0x15685); PUSH(0x41a8); goto L15750; /* 114e:41a5 call 0x15750 */
L15688:
    TR(0x15688); /* 114e:41a8 test byte ptr [0xa033], 1 */
    TR(0x1568d); if ((uint8_t)(RB(DS_, 0xa033) & 0x1) == 0) goto L15692; /* 114e:41ad je 0x15692 */
L1568f:
    TR(0x1568f); PUSH(0x41b2); goto L1575b; /* 114e:41af call 0x1575b */
L15692:
    TR(0x15692); /* 114e:41b2 test byte ptr [0xa035], 1 */
    TR(0x15697); if ((uint8_t)(RB(DS_, 0xa035) & 0x1) == 0) goto L1569c; /* 114e:41b7 je 0x1569c */
L15699:
    TR(0x15699); PUSH(0x41bc); goto L15766; /* 114e:41b9 call 0x15766 */
L1569c:
    TR(0x1569c); /* 114e:41bc test byte ptr [0xa011], 1 */
    TR(0x156a1); if ((uint8_t)(RB(DS_, 0xa011) & 0x1) == 0) goto L156a6; /* 114e:41c1 je 0x156a6 */
    TR(0x156a3); PUSH(0x41c6); goto L15745; /* 114e:41c3 call 0x15745 */
L156a6:
    TR(0x156a6); /* 114e:41c6 test byte ptr [0xa032], 1 */
    TR(0x156ab); if ((uint8_t)(RB(DS_, 0xa032) & 0x1) == 0) goto L156b0; /* 114e:41cb je 0x156b0 */
    TR(0x156ad); PUSH(0x41d0); goto L15750; /* 114e:41cd call 0x15750 */
L156b0:
    TR(0x156b0); /* 114e:41d0 test byte ptr [0xa013], 1 */
    TR(0x156b5); if ((uint8_t)(RB(DS_, 0xa013) & 0x1) == 0) goto L156ba; /* 114e:41d5 je 0x156ba */
    TR(0x156b7); PUSH(0x41da); goto L1575b; /* 114e:41d7 call 0x1575b */
L156ba:
    TR(0x156ba); /* 114e:41da test byte ptr [0xa036], 1 */
    TR(0x156bf); if ((uint8_t)(RB(DS_, 0xa036) & 0x1) == 0) goto L156c4; /* 114e:41df je 0x156c4 */
    TR(0x156c1); PUSH(0x41e4); goto L15766; /* 114e:41e1 call 0x15766 */
L156c4:
    TR(0x156c4); /* 114e:41e4 test byte ptr [0xa01e], 1 */
    TR(0x156c9); if ((uint8_t)(RB(DS_, 0xa01e) & 0x1) == 0) goto L156ce; /* 114e:41e9 je 0x156ce */
L156cb:
    TR(0x156cb); PUSH(0x41ee); goto L15771; /* 114e:41eb call 0x15771 */
L156ce:
    TR(0x156ce); goto L1572b; /* 114e:41ee jmp 0x1572b */
L156d1:
    TR(0x156d1); /* 114e:41f1 test byte ptr [0xa030], 1 */
    TR(0x156d6); if ((uint8_t)(RB(DS_, 0xa030) & 0x1) == 0) goto L156db; /* 114e:41f6 je 0x156db */
L156d8:
    TR(0x156d8); PUSH(0x41fb); goto L1577f; /* 114e:41f8 call 0x1577f */
L156db:
    TR(0x156db); /* 114e:41fb test byte ptr [0xa038], 1 */
    TR(0x156e0); if ((uint8_t)(RB(DS_, 0xa038) & 0x1) == 0) goto L156e5; /* 114e:4200 je 0x156e5 */
L156e2:
    TR(0x156e2); PUSH(0x4205); goto L1578a; /* 114e:4202 call 0x1578a */
L156e5:
    TR(0x156e5); /* 114e:4205 test byte ptr [0xa033], 1 */
    TR(0x156ea); if ((uint8_t)(RB(DS_, 0xa033) & 0x1) == 0) goto L156ef; /* 114e:420a je 0x156ef */
L156ec:
    TR(0x156ec); PUSH(0x420f); goto L15795; /* 114e:420c call 0x15795 */
L156ef:
    TR(0x156ef); /* 114e:420f test byte ptr [0xa035], 1 */
    TR(0x156f4); if ((uint8_t)(RB(DS_, 0xa035) & 0x1) == 0) goto L156f9; /* 114e:4214 je 0x156f9 */
L156f6:
    TR(0x156f6); PUSH(0x4219); goto L157a0; /* 114e:4216 call 0x157a0 */
L156f9:
    TR(0x156f9); /* 114e:4219 test byte ptr [0xa011], 1 */
    TR(0x156fe); if ((uint8_t)(RB(DS_, 0xa011) & 0x1) == 0) goto L15703; /* 114e:421e je 0x15703 */
    TR(0x15700); PUSH(0x4223); goto L1577f; /* 114e:4220 call 0x1577f */
L15703:
    TR(0x15703); /* 114e:4223 test byte ptr [0xa032], 1 */
    TR(0x15708); if ((uint8_t)(RB(DS_, 0xa032) & 0x1) == 0) goto L1570d; /* 114e:4228 je 0x1570d */
    TR(0x1570a); PUSH(0x422d); goto L1578a; /* 114e:422a call 0x1578a */
L1570d:
    TR(0x1570d); /* 114e:422d test byte ptr [0xa013], 1 */
    TR(0x15712); if ((uint8_t)(RB(DS_, 0xa013) & 0x1) == 0) goto L15717; /* 114e:4232 je 0x15717 */
    TR(0x15714); PUSH(0x4237); goto L15795; /* 114e:4234 call 0x15795 */
L15717:
    TR(0x15717); /* 114e:4237 test byte ptr [0xa036], 1 */
    TR(0x1571c); if ((uint8_t)(RB(DS_, 0xa036) & 0x1) == 0) goto L15721; /* 114e:423c je 0x15721 */
    TR(0x1571e); PUSH(0x4241); goto L157a0; /* 114e:423e call 0x157a0 */
L15721:
    TR(0x15721); /* 114e:4241 test byte ptr [0xa01e], 1 */
    TR(0x15726); if ((uint8_t)(RB(DS_, 0xa01e) & 0x1) == 0) goto L1572b; /* 114e:4246 je 0x1572b */
L15728:
    TR(0x15728); PUSH(0x424b); goto L157ab; /* 114e:4248 call 0x157ab */
L1572b:
    TR(0x1572b); { uint8_t a_ = RB(DS_, 0x9fe9), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:424b test byte ptr [0x9fe9], 1 */
    TR(0x15730); if (ZF) goto L15735; /* 114e:4250 je 0x15735 */
    TR(0x15732); PUSH(0x4255); goto L1577c; /* 114e:4252 call 0x1577c */
L15735:
    TR(0x15735); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4255 ret  */

/* ---- f_114e_4265 */
L15745:
    TR(0x15745); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0x1; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4265 or byte ptr [0xa9ab], 1 */
    TR(0x1574a); WB(DS_, 0xa069, 0x1); /* 114e:426a mov byte ptr [0xa069], 1 */
    TR(0x1574f); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:426f ret  */

/* ---- f_114e_4270 */
L15750:
    TR(0x15750); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0x2; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4270 or byte ptr [0xa9ab], 2 */
    TR(0x15755); WB(DS_, 0xa06a, 0x1); /* 114e:4275 mov byte ptr [0xa06a], 1 */
    TR(0x1575a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:427a ret  */

/* ---- f_114e_427b */
L1575b:
    TR(0x1575b); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0x4; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:427b or byte ptr [0xa9ab], 4 */
    TR(0x15760); WB(DS_, 0xa06b, 0x1); /* 114e:4280 mov byte ptr [0xa06b], 1 */
    TR(0x15765); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4285 ret  */

/* ---- f_114e_4286 */
L15766:
    TR(0x15766); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0x8; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4286 or byte ptr [0xa9ab], 8 */
    TR(0x1576b); WB(DS_, 0xa06c, 0x1); /* 114e:428b mov byte ptr [0xa06c], 1 */
    TR(0x15770); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4290 ret  */

/* ---- f_114e_4291 */
L15771:
    TR(0x15771); { uint8_t a_ = RB(DS_, 0xa9ab), b_ = 0x10; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ab, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4291 or byte ptr [0xa9ab], 0x10 */
    TR(0x15776); WB(DS_, 0xa068, 0x1); /* 114e:4296 mov byte ptr [0xa068], 1 */
    TR(0x1577b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:429b ret  */

/* ---- f_114e_429c */
L1577c:
    TR(0x1577c); goto L11849; /* 114e:429c jmp 0x11849 */

/* ---- f_114e_429f */
L1577f:
    TR(0x1577f); { uint8_t a_ = RB(DS_, 0xa9ac), b_ = 0x1; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ac, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:429f or byte ptr [0xa9ac], 1 */
    TR(0x15784); WB(DS_, 0xa06e, 0x1); /* 114e:42a4 mov byte ptr [0xa06e], 1 */
    TR(0x15789); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:42a9 ret  */

/* ---- f_114e_42aa */
L1578a:
    TR(0x1578a); { uint8_t a_ = RB(DS_, 0xa9ac), b_ = 0x2; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ac, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:42aa or byte ptr [0xa9ac], 2 */
    TR(0x1578f); WB(DS_, 0xa06f, 0x1); /* 114e:42af mov byte ptr [0xa06f], 1 */
    TR(0x15794); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:42b4 ret  */

/* ---- f_114e_42b5 */
L15795:
    TR(0x15795); { uint8_t a_ = RB(DS_, 0xa9ac), b_ = 0x4; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ac, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:42b5 or byte ptr [0xa9ac], 4 */
    TR(0x1579a); WB(DS_, 0xa070, 0x1); /* 114e:42ba mov byte ptr [0xa070], 1 */
    TR(0x1579f); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:42bf ret  */

/* ---- f_114e_42c0 */
L157a0:
    TR(0x157a0); { uint8_t a_ = RB(DS_, 0xa9ac), b_ = 0x8; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ac, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:42c0 or byte ptr [0xa9ac], 8 */
    TR(0x157a5); WB(DS_, 0xa071, 0x1); /* 114e:42c5 mov byte ptr [0xa071], 1 */
    TR(0x157aa); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:42ca ret  */

/* ---- f_114e_42cb */
L157ab:
    TR(0x157ab); { uint8_t a_ = RB(DS_, 0xa9ac), b_ = 0x10; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, 0xa9ac, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:42cb or byte ptr [0xa9ac], 0x10 */
    TR(0x157b0); WB(DS_, 0xa06d, 0x1); /* 114e:42d0 mov byte ptr [0xa06d], 1 */
    TR(0x157b5); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:42d5 ret  */

/* ---- f_114e_42d6 */
L157b6:
    TR(0x157b6); PUSH(BX); /* 114e:42d6 push bx */
    TR(0x157b7); PUSH(CX); /* 114e:42d7 push cx */
    TR(0x157b8); PUSH(DX); /* 114e:42d8 push dx */
    TR(0x157b9); DX = 0x201; /* 114e:42d9 mov dx, 0x201 */
    TR(0x157bc); BX = 0; /* 114e:42dc xor bx, bx */
    TR(0x157be); CX = 0; /* 114e:42de xor cx, cx */
    TR(0x157c0); IF_ = 0; /* 114e:42e0 cli  */
    TR(0x157c1); io_out(DX, AL); /* 114e:42e1 out dx, al */
    TR(0x157c2); goto L157c5; /* 114e:42e2 jmp 0x157c5 */
L157c5:
    TR(0x157c5); goto L157c8; /* 114e:42e5 jmp 0x157c8 */
L157c8:
    TR(0x157c8); goto L157cb; /* 114e:42e8 jmp 0x157cb */
L157cb:
    TR(0x157cb); /* 114e:42eb nop  */
L157cc:
    TR(0x157cc); AL = io_in(DX); /* 114e:42ec in al, dx */
    TR(0x157cd); PUSH(AX); /* 114e:42ed push ax */
    TR(0x157ce); { uint16_t a_ = AX, b_ = 0x3; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 114e:42ee and ax, 3 */
    TR(0x157d1); if (ZF) goto L157dd; /* 114e:42f1 je 0x157dd */
    TR(0x157d3); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 114e:42f3 rcr ax, 1 */
    TR(0x157d5); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 114e:42f5 adc bx, 0 */
    TR(0x157d8); CX += AX; /* 114e:42f8 add cx, ax */
    TR(0x157da); AX = POP(); /* 114e:42fa pop ax */
    TR(0x157db); goto L157cc; /* 114e:42fb jmp 0x157cc */
L157dd:
    TR(0x157dd); IF_ = 1; /* 114e:42fd sti  */
    TR(0x157de); DL = 0x0; /* 114e:42fe mov dl, 0 */
    TR(0x157e0); /* 114e:4300 cmp bx, word ptr [0xabfc] */
    TR(0x157e4); if (BX >= RW(DS_, 0xabfc)) goto L157e9; /* 114e:4304 jae 0x157e9 */
    TR(0x157e6); DL |= 0x4; /* 114e:4306 or dl, 4 */
L157e9:
    TR(0x157e9); /* 114e:4309 cmp bx, word ptr [0xabfa] */
    TR(0x157ed); if (BX < RW(DS_, 0xabfa)) goto L157f2; /* 114e:430d jb 0x157f2 */
    TR(0x157ef); DL |= 0x8; /* 114e:430f or dl, 8 */
L157f2:
    TR(0x157f2); /* 114e:4312 cmp cx, word ptr [0xac00] */
    TR(0x157f6); if (CX >= RW(DS_, 0xac00)) goto L157fb; /* 114e:4316 jae 0x157fb */
    TR(0x157f8); DL |= 0x1; /* 114e:4318 or dl, 1 */
L157fb:
    TR(0x157fb); /* 114e:431b cmp cx, word ptr [0xabfe] */
    TR(0x157ff); if (CX < RW(DS_, 0xabfe)) goto L15804; /* 114e:431f jb 0x15804 */
    TR(0x15801); DL |= 0x2; /* 114e:4321 or dl, 2 */
L15804:
    TR(0x15804); AX = POP(); /* 114e:4324 pop ax */
    TR(0x15805); AL = (uint8_t)~AL; /* 114e:4325 not al */
    TR(0x15807); AL &= 0x30; /* 114e:4327 and al, 0x30 */
    TR(0x15809); { uint8_t a_ = DL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4329 or dl, al */
    TR(0x1580b); AL = DL; /* 114e:432b mov al, dl */
    TR(0x1580d); DX = POP(); /* 114e:432d pop dx */
    TR(0x1580e); CX = POP(); /* 114e:432e pop cx */
    TR(0x1580f); BX = POP(); /* 114e:432f pop bx */
    TR(0x15810); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4330 ret  */

/* ---- f_114e_4331 */
L15811:
    TR(0x15811); VH(0x15811); PUSH(ES_); /* 114e:4331 push es */
    TR(0x15812); PUSH(BP); /* 114e:4332 push bp */
    TR(0x15813); PUSH(SI); /* 114e:4333 push si */
    TR(0x15814); PUSH(DS_); /* 114e:4334 push ds */
    TR(0x15815); ES_ = RW(CS_, 0x69c9); /* 114e:4335 mov es, word ptr cs:[0x69c9] */
    TR(0x1581a); { uint16_t a_ = RW(CS_, 0xa); unsigned n_ = 1 & 0x1f; WW(CS_, 0xa, (uint16_t)((unsigned)a_ << n_)); } /* 114e:433a shl word ptr cs:[0xa], 1 */
    TR(0x1581f); CL = RB(CS_, 0xe); /* 114e:433f mov cl, byte ptr cs:[0xe] */
    TR(0x15824); CL >>= 1; /* 114e:4344 shr cl, 1 */
    TR(0x15826); CL >>= 1; /* 114e:4346 shr cl, 1 */
    TR(0x15828); CH = 0; /* 114e:4348 xor ch, ch */
    TR(0x1582a); WW(CS_, 0x45a5, CX); /* 114e:434a mov word ptr cs:[0x45a5], cx */
    TR(0x1582f); /* 114e:434f cmp cx, 0xe */
    TR(0x15832); if (CX <= 0xe) goto L15839; /* 114e:4352 jbe 0x15839 */
    TR(0x15834); AX = CX; /* 114e:4354 mov ax, cx */
    TR(0x15836); goto L15c2f; /* 114e:4356 jmp 0x15c2f */
L15839:
    TR(0x15839); CX <<= 1; /* 114e:4359 shl cx, 1 */
    TR(0x1583b); CX += 0x4733; /* 114e:435b add cx, 0x4733 */
    TR(0x1583f); BP = CX; /* 114e:435f mov bp, cx */
    TR(0x15841); CX = RW(CS_, BP); /* 114e:4361 mov cx, word ptr cs:[bp] */
    TR(0x15845); WW(CS_, 0x10, CX); /* 114e:4365 mov word ptr cs:[0x10], cx */
    TR(0x1584a); DS_ = RW(CS_, 0x6); /* 114e:436a mov ds, word ptr cs:[6] */
    TR(0x1584f); CX = 0xb9e6; /* 114e:436f mov cx, 0xb9e6 */
    TR(0x15852); AX = RW(CS_, 0xc); /* 114e:4372 mov ax, word ptr cs:[0xc] */
    TR(0x15856); AX &= 0x3; /* 114e:4376 and ax, 3 */
    TR(0x15859); if ((uint16_t)AX != 0) goto L1585e; /* 114e:4379 jne 0x1585e */
L1585b:
    TR(0x1585b); goto L15a87; /* 114e:437b jmp 0x15a87 */
L1585e:
    TR(0x1585e); CX += 0x200; /* 114e:437e add cx, 0x200 */
    TR(0x15862); AL--; /* 114e:4382 dec al */
    TR(0x15864); if ((uint8_t)AL == 0) goto L15872; /* 114e:4384 je 0x15872 */
L15866:
    TR(0x15866); CX += 0x200; /* 114e:4386 add cx, 0x200 */
    TR(0x1586a); AL--; /* 114e:438a dec al */
    TR(0x1586c); if ((uint8_t)AL == 0) goto L15872; /* 114e:438c je 0x15872 */
L1586e:
    TR(0x1586e); CX += 0x200; /* 114e:438e add cx, 0x200 */
L15872:
    TR(0x15872); DX = 0; /* 114e:4392 xor dx, dx */
    TR(0x15874); SI = DI; /* 114e:4394 mov si, di */
    TR(0x15876); DI = RW(CS_, 0xa); /* 114e:4396 mov di, word ptr cs:[0xa] */
    TR(0x1587b); DI = RW(DS_, (uint16_t)(DI + 0xb656)); /* 114e:439b mov di, word ptr [di - 0x49aa] */
    TR(0x1587f); DI += RW(CS_, 0x8); /* 114e:439f add di, word ptr cs:[8] */
    TR(0x15884); DI += RW(CS_, 0x69cb); /* 114e:43a4 add di, word ptr cs:[0x69cb] */
    TR(0x15889); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:43a9 xor ax, ax */
    TR(0x1588b); jkey = 0x114e0 + RW(CS_, 0x10); goto dispatch; /* 114e:43ab jmp word ptr cs:[0x10] */
L15890:
    TR(0x15890); BL = RB(DS_, SI); /* 114e:43b0 mov bl, byte ptr [si] */
    TR(0x15892); BH = DH; /* 114e:43b2 mov bh, dh */
    TR(0x15894); BX <<= 1; /* 114e:43b4 shl bx, 1 */
    TR(0x15896); BX += CX; /* 114e:43b6 add bx, cx */
    TR(0x15898); AX |= RW(DS_, BX); /* 114e:43b8 or ax, word ptr [bx] */
    TR(0x1589a); DL = AL; /* 114e:43ba mov dl, al */
    TR(0x1589c); AL = RB(ES_, DI); /* 114e:43bc mov al, byte ptr es:[di] */
    TR(0x1589f); BX = 0xb7e6; /* 114e:43bf mov bx, 0xb7e6 */
    TR(0x158a2); BX += DX; /* 114e:43c2 add bx, dx */
    TR(0x158a4); AL &= RB(DS_, BX); /* 114e:43c4 and al, byte ptr [bx] */
    TR(0x158a6); BX += 0x100; /* 114e:43c6 add bx, 0x100 */
    TR(0x158aa); AL |= RB(DS_, BX); /* 114e:43ca or al, byte ptr [bx] */
    TR(0x158ac); STOSB(); /* 114e:43cc stosb byte ptr es:[di], al */
    TR(0x158ad); AL = AH; /* 114e:43cd mov al, ah */
    TR(0x158af); AH = DH; /* 114e:43cf mov ah, dh */
    TR(0x158b1); SI++; /* 114e:43d1 inc si */
L158b2:
    TR(0x158b2); BL = RB(DS_, SI); /* 114e:43d2 mov bl, byte ptr [si] */
    TR(0x158b4); BH = DH; /* 114e:43d4 mov bh, dh */
    TR(0x158b6); BX <<= 1; /* 114e:43d6 shl bx, 1 */
    TR(0x158b8); BX += CX; /* 114e:43d8 add bx, cx */
    TR(0x158ba); AX |= RW(DS_, BX); /* 114e:43da or ax, word ptr [bx] */
    TR(0x158bc); DL = AL; /* 114e:43dc mov dl, al */
    TR(0x158be); AL = RB(ES_, DI); /* 114e:43de mov al, byte ptr es:[di] */
    TR(0x158c1); BX = 0xb7e6; /* 114e:43e1 mov bx, 0xb7e6 */
    TR(0x158c4); BX += DX; /* 114e:43e4 add bx, dx */
    TR(0x158c6); AL &= RB(DS_, BX); /* 114e:43e6 and al, byte ptr [bx] */
    TR(0x158c8); BX += 0x100; /* 114e:43e8 add bx, 0x100 */
    TR(0x158cc); AL |= RB(DS_, BX); /* 114e:43ec or al, byte ptr [bx] */
    TR(0x158ce); STOSB(); /* 114e:43ee stosb byte ptr es:[di], al */
    TR(0x158cf); AL = AH; /* 114e:43ef mov al, ah */
    TR(0x158d1); AH = DH; /* 114e:43f1 mov ah, dh */
    TR(0x158d3); SI++; /* 114e:43f3 inc si */
L158d4:
    TR(0x158d4); BL = RB(DS_, SI); /* 114e:43f4 mov bl, byte ptr [si] */
    TR(0x158d6); BH = DH; /* 114e:43f6 mov bh, dh */
    TR(0x158d8); BX <<= 1; /* 114e:43f8 shl bx, 1 */
    TR(0x158da); BX += CX; /* 114e:43fa add bx, cx */
    TR(0x158dc); AX |= RW(DS_, BX); /* 114e:43fc or ax, word ptr [bx] */
    TR(0x158de); DL = AL; /* 114e:43fe mov dl, al */
    TR(0x158e0); AL = RB(ES_, DI); /* 114e:4400 mov al, byte ptr es:[di] */
    TR(0x158e3); BX = 0xb7e6; /* 114e:4403 mov bx, 0xb7e6 */
    TR(0x158e6); BX += DX; /* 114e:4406 add bx, dx */
    TR(0x158e8); AL &= RB(DS_, BX); /* 114e:4408 and al, byte ptr [bx] */
    TR(0x158ea); BX += 0x100; /* 114e:440a add bx, 0x100 */
    TR(0x158ee); AL |= RB(DS_, BX); /* 114e:440e or al, byte ptr [bx] */
    TR(0x158f0); STOSB(); /* 114e:4410 stosb byte ptr es:[di], al */
    TR(0x158f1); AL = AH; /* 114e:4411 mov al, ah */
    TR(0x158f3); AH = DH; /* 114e:4413 mov ah, dh */
    TR(0x158f5); SI++; /* 114e:4415 inc si */
L158f6:
    TR(0x158f6); BL = RB(DS_, SI); /* 114e:4416 mov bl, byte ptr [si] */
    TR(0x158f8); BH = DH; /* 114e:4418 mov bh, dh */
    TR(0x158fa); BX <<= 1; /* 114e:441a shl bx, 1 */
    TR(0x158fc); BX += CX; /* 114e:441c add bx, cx */
    TR(0x158fe); AX |= RW(DS_, BX); /* 114e:441e or ax, word ptr [bx] */
    TR(0x15900); DL = AL; /* 114e:4420 mov dl, al */
    TR(0x15902); AL = RB(ES_, DI); /* 114e:4422 mov al, byte ptr es:[di] */
    TR(0x15905); BX = 0xb7e6; /* 114e:4425 mov bx, 0xb7e6 */
    TR(0x15908); BX += DX; /* 114e:4428 add bx, dx */
    TR(0x1590a); AL &= RB(DS_, BX); /* 114e:442a and al, byte ptr [bx] */
    TR(0x1590c); BX += 0x100; /* 114e:442c add bx, 0x100 */
    TR(0x15910); AL |= RB(DS_, BX); /* 114e:4430 or al, byte ptr [bx] */
    TR(0x15912); STOSB(); /* 114e:4432 stosb byte ptr es:[di], al */
    TR(0x15913); AL = AH; /* 114e:4433 mov al, ah */
    TR(0x15915); AH = DH; /* 114e:4435 mov ah, dh */
    TR(0x15917); SI++; /* 114e:4437 inc si */
L15918:
    TR(0x15918); BL = RB(DS_, SI); /* 114e:4438 mov bl, byte ptr [si] */
    TR(0x1591a); BH = DH; /* 114e:443a mov bh, dh */
    TR(0x1591c); BX <<= 1; /* 114e:443c shl bx, 1 */
    TR(0x1591e); BX += CX; /* 114e:443e add bx, cx */
    TR(0x15920); AX |= RW(DS_, BX); /* 114e:4440 or ax, word ptr [bx] */
    TR(0x15922); DL = AL; /* 114e:4442 mov dl, al */
    TR(0x15924); AL = RB(ES_, DI); /* 114e:4444 mov al, byte ptr es:[di] */
    TR(0x15927); BX = 0xb7e6; /* 114e:4447 mov bx, 0xb7e6 */
    TR(0x1592a); BX += DX; /* 114e:444a add bx, dx */
    TR(0x1592c); AL &= RB(DS_, BX); /* 114e:444c and al, byte ptr [bx] */
    TR(0x1592e); BX += 0x100; /* 114e:444e add bx, 0x100 */
    TR(0x15932); AL |= RB(DS_, BX); /* 114e:4452 or al, byte ptr [bx] */
    TR(0x15934); STOSB(); /* 114e:4454 stosb byte ptr es:[di], al */
    TR(0x15935); AL = AH; /* 114e:4455 mov al, ah */
    TR(0x15937); AH = DH; /* 114e:4457 mov ah, dh */
    TR(0x15939); SI++; /* 114e:4459 inc si */
L1593a:
    TR(0x1593a); BL = RB(DS_, SI); /* 114e:445a mov bl, byte ptr [si] */
    TR(0x1593c); BH = DH; /* 114e:445c mov bh, dh */
    TR(0x1593e); BX <<= 1; /* 114e:445e shl bx, 1 */
    TR(0x15940); BX += CX; /* 114e:4460 add bx, cx */
    TR(0x15942); AX |= RW(DS_, BX); /* 114e:4462 or ax, word ptr [bx] */
    TR(0x15944); DL = AL; /* 114e:4464 mov dl, al */
    TR(0x15946); AL = RB(ES_, DI); /* 114e:4466 mov al, byte ptr es:[di] */
    TR(0x15949); BX = 0xb7e6; /* 114e:4469 mov bx, 0xb7e6 */
    TR(0x1594c); BX += DX; /* 114e:446c add bx, dx */
    TR(0x1594e); AL &= RB(DS_, BX); /* 114e:446e and al, byte ptr [bx] */
    TR(0x15950); BX += 0x100; /* 114e:4470 add bx, 0x100 */
    TR(0x15954); AL |= RB(DS_, BX); /* 114e:4474 or al, byte ptr [bx] */
    TR(0x15956); STOSB(); /* 114e:4476 stosb byte ptr es:[di], al */
    TR(0x15957); AL = AH; /* 114e:4477 mov al, ah */
    TR(0x15959); AH = DH; /* 114e:4479 mov ah, dh */
    TR(0x1595b); SI++; /* 114e:447b inc si */
L1595c:
    TR(0x1595c); BL = RB(DS_, SI); /* 114e:447c mov bl, byte ptr [si] */
    TR(0x1595e); BH = DH; /* 114e:447e mov bh, dh */
    TR(0x15960); BX <<= 1; /* 114e:4480 shl bx, 1 */
    TR(0x15962); BX += CX; /* 114e:4482 add bx, cx */
    TR(0x15964); AX |= RW(DS_, BX); /* 114e:4484 or ax, word ptr [bx] */
    TR(0x15966); DL = AL; /* 114e:4486 mov dl, al */
    TR(0x15968); AL = RB(ES_, DI); /* 114e:4488 mov al, byte ptr es:[di] */
L1596b:
    TR(0x1596b); BX = 0xb7e6; /* 114e:448b mov bx, 0xb7e6 */
    TR(0x1596e); BX += DX; /* 114e:448e add bx, dx */
    TR(0x15970); AL &= RB(DS_, BX); /* 114e:4490 and al, byte ptr [bx] */
    TR(0x15972); BX += 0x100; /* 114e:4492 add bx, 0x100 */
    TR(0x15976); AL |= RB(DS_, BX); /* 114e:4496 or al, byte ptr [bx] */
    TR(0x15978); STOSB(); /* 114e:4498 stosb byte ptr es:[di], al */
    TR(0x15979); AL = AH; /* 114e:4499 mov al, ah */
    TR(0x1597b); AH = DH; /* 114e:449b mov ah, dh */
    TR(0x1597d); SI++; /* 114e:449d inc si */
L1597e:
    TR(0x1597e); BL = RB(DS_, SI); /* 114e:449e mov bl, byte ptr [si] */
    TR(0x15980); BH = DH; /* 114e:44a0 mov bh, dh */
    TR(0x15982); BX <<= 1; /* 114e:44a2 shl bx, 1 */
    TR(0x15984); BX += CX; /* 114e:44a4 add bx, cx */
L15986:
    TR(0x15986); AX |= RW(DS_, BX); /* 114e:44a6 or ax, word ptr [bx] */
    TR(0x15988); DL = AL; /* 114e:44a8 mov dl, al */
    TR(0x1598a); AL = RB(ES_, DI); /* 114e:44aa mov al, byte ptr es:[di] */
    TR(0x1598d); BX = 0xb7e6; /* 114e:44ad mov bx, 0xb7e6 */
    TR(0x15990); BX += DX; /* 114e:44b0 add bx, dx */
    TR(0x15992); AL &= RB(DS_, BX); /* 114e:44b2 and al, byte ptr [bx] */
    TR(0x15994); BX += 0x100; /* 114e:44b4 add bx, 0x100 */
    TR(0x15998); AL |= RB(DS_, BX); /* 114e:44b8 or al, byte ptr [bx] */
L1599a:
    TR(0x1599a); STOSB(); /* 114e:44ba stosb byte ptr es:[di], al */
    TR(0x1599b); AL = AH; /* 114e:44bb mov al, ah */
    TR(0x1599d); AH = DH; /* 114e:44bd mov ah, dh */
    TR(0x1599f); SI++; /* 114e:44bf inc si */
L159a0:
    TR(0x159a0); BL = RB(DS_, SI); /* 114e:44c0 mov bl, byte ptr [si] */
    TR(0x159a2); BH = DH; /* 114e:44c2 mov bh, dh */
    TR(0x159a4); BX <<= 1; /* 114e:44c4 shl bx, 1 */
    TR(0x159a6); BX += CX; /* 114e:44c6 add bx, cx */
    TR(0x159a8); AX |= RW(DS_, BX); /* 114e:44c8 or ax, word ptr [bx] */
L159aa:
    TR(0x159aa); DL = AL; /* 114e:44ca mov dl, al */
    TR(0x159ac); AL = RB(ES_, DI); /* 114e:44cc mov al, byte ptr es:[di] */
    TR(0x159af); BX = 0xb7e6; /* 114e:44cf mov bx, 0xb7e6 */
    TR(0x159b2); BX += DX; /* 114e:44d2 add bx, dx */
L159b4:
    TR(0x159b4); AL &= RB(DS_, BX); /* 114e:44d4 and al, byte ptr [bx] */
    TR(0x159b6); BX += 0x100; /* 114e:44d6 add bx, 0x100 */
    TR(0x159ba); AL |= RB(DS_, BX); /* 114e:44da or al, byte ptr [bx] */
    TR(0x159bc); STOSB(); /* 114e:44dc stosb byte ptr es:[di], al */
    TR(0x159bd); AL = AH; /* 114e:44dd mov al, ah */
    TR(0x159bf); AH = DH; /* 114e:44df mov ah, dh */
    TR(0x159c1); SI++; /* 114e:44e1 inc si */
L159c2:
    TR(0x159c2); BL = RB(DS_, SI); /* 114e:44e2 mov bl, byte ptr [si] */
    TR(0x159c4); BH = DH; /* 114e:44e4 mov bh, dh */
    TR(0x159c6); BX <<= 1; /* 114e:44e6 shl bx, 1 */
L159c8:
    TR(0x159c8); BX += CX; /* 114e:44e8 add bx, cx */
    TR(0x159ca); AX |= RW(DS_, BX); /* 114e:44ea or ax, word ptr [bx] */
    TR(0x159cc); DL = AL; /* 114e:44ec mov dl, al */
    TR(0x159ce); AL = RB(ES_, DI); /* 114e:44ee mov al, byte ptr es:[di] */
    TR(0x159d1); BX = 0xb7e6; /* 114e:44f1 mov bx, 0xb7e6 */
    TR(0x159d4); BX += DX; /* 114e:44f4 add bx, dx */
    TR(0x159d6); AL &= RB(DS_, BX); /* 114e:44f6 and al, byte ptr [bx] */
    TR(0x159d8); BX += 0x100; /* 114e:44f8 add bx, 0x100 */
    TR(0x159dc); AL |= RB(DS_, BX); /* 114e:44fc or al, byte ptr [bx] */
L159de:
    TR(0x159de); STOSB(); /* 114e:44fe stosb byte ptr es:[di], al */
    TR(0x159df); AL = AH; /* 114e:44ff mov al, ah */
L159e1:
    TR(0x159e1); AH = DH; /* 114e:4501 mov ah, dh */
    TR(0x159e3); SI++; /* 114e:4503 inc si */
L159e4:
    TR(0x159e4); BL = RB(DS_, SI); /* 114e:4504 mov bl, byte ptr [si] */
    TR(0x159e6); BH = DH; /* 114e:4506 mov bh, dh */
L159e8:
    TR(0x159e8); BX <<= 1; /* 114e:4508 shl bx, 1 */
    TR(0x159ea); BX += CX; /* 114e:450a add bx, cx */
    TR(0x159ec); AX |= RW(DS_, BX); /* 114e:450c or ax, word ptr [bx] */
    TR(0x159ee); DL = AL; /* 114e:450e mov dl, al */
    TR(0x159f0); AL = RB(ES_, DI); /* 114e:4510 mov al, byte ptr es:[di] */
    TR(0x159f3); BX = 0xb7e6; /* 114e:4513 mov bx, 0xb7e6 */
    TR(0x159f6); BX += DX; /* 114e:4516 add bx, dx */
    TR(0x159f8); AL &= RB(DS_, BX); /* 114e:4518 and al, byte ptr [bx] */
L159fa:
    TR(0x159fa); BX += 0x100; /* 114e:451a add bx, 0x100 */
    TR(0x159fe); AL |= RB(DS_, BX); /* 114e:451e or al, byte ptr [bx] */
    TR(0x15a00); STOSB(); /* 114e:4520 stosb byte ptr es:[di], al */
    TR(0x15a01); AL = AH; /* 114e:4521 mov al, ah */
    TR(0x15a03); AH = DH; /* 114e:4523 mov ah, dh */
    TR(0x15a05); SI++; /* 114e:4525 inc si */
L15a06:
    TR(0x15a06); BL = RB(DS_, SI); /* 114e:4526 mov bl, byte ptr [si] */
L15a08:
    TR(0x15a08); BH = DH; /* 114e:4528 mov bh, dh */
    TR(0x15a0a); BX <<= 1; /* 114e:452a shl bx, 1 */
    TR(0x15a0c); BX += CX; /* 114e:452c add bx, cx */
    TR(0x15a0e); AX |= RW(DS_, BX); /* 114e:452e or ax, word ptr [bx] */
    TR(0x15a10); DL = AL; /* 114e:4530 mov dl, al */
L15a12:
    TR(0x15a12); AL = RB(ES_, DI); /* 114e:4532 mov al, byte ptr es:[di] */
    TR(0x15a15); BX = 0xb7e6; /* 114e:4535 mov bx, 0xb7e6 */
    TR(0x15a18); BX += DX; /* 114e:4538 add bx, dx */
    TR(0x15a1a); AL &= RB(DS_, BX); /* 114e:453a and al, byte ptr [bx] */
    TR(0x15a1c); BX += 0x100; /* 114e:453c add bx, 0x100 */
    TR(0x15a20); AL |= RB(DS_, BX); /* 114e:4540 or al, byte ptr [bx] */
    TR(0x15a22); STOSB(); /* 114e:4542 stosb byte ptr es:[di], al */
    TR(0x15a23); AL = AH; /* 114e:4543 mov al, ah */
    TR(0x15a25); AH = DH; /* 114e:4545 mov ah, dh */
    TR(0x15a27); SI++; /* 114e:4547 inc si */
L15a28:
    TR(0x15a28); BL = RB(DS_, SI); /* 114e:4548 mov bl, byte ptr [si] */
    TR(0x15a2a); BH = DH; /* 114e:454a mov bh, dh */
    TR(0x15a2c); BX <<= 1; /* 114e:454c shl bx, 1 */
    TR(0x15a2e); BX += CX; /* 114e:454e add bx, cx */
    TR(0x15a30); AX |= RW(DS_, BX); /* 114e:4550 or ax, word ptr [bx] */
    TR(0x15a32); DL = AL; /* 114e:4552 mov dl, al */
    TR(0x15a34); AL = RB(ES_, DI); /* 114e:4554 mov al, byte ptr es:[di] */
    TR(0x15a37); BX = 0xb7e6; /* 114e:4557 mov bx, 0xb7e6 */
    TR(0x15a3a); BX += DX; /* 114e:455a add bx, dx */
L15a3c:
    TR(0x15a3c); AL &= RB(DS_, BX); /* 114e:455c and al, byte ptr [bx] */
    TR(0x15a3e); BX += 0x100; /* 114e:455e add bx, 0x100 */
    TR(0x15a42); AL |= RB(DS_, BX); /* 114e:4562 or al, byte ptr [bx] */
    TR(0x15a44); STOSB(); /* 114e:4564 stosb byte ptr es:[di], al */
    TR(0x15a45); SI++; /* 114e:4565 inc si */
L15a46:
    TR(0x15a46); DL = AH; /* 114e:4566 mov dl, ah */
L15a48:
    TR(0x15a48); AL = RB(ES_, DI); /* 114e:4568 mov al, byte ptr es:[di] */
    TR(0x15a4b); BX = 0xb7e6; /* 114e:456b mov bx, 0xb7e6 */
    TR(0x15a4e); BX += DX; /* 114e:456e add bx, dx */
    TR(0x15a50); AL &= RB(DS_, BX); /* 114e:4570 and al, byte ptr [bx] */
    TR(0x15a52); BX += 0x100; /* 114e:4572 add bx, 0x100 */
    TR(0x15a56); AL |= RB(DS_, BX); /* 114e:4576 or al, byte ptr [bx] */
    TR(0x15a58); STOSB(); /* 114e:4578 stosb byte ptr es:[di], al */
    TR(0x15a59); { uint16_t a_ = RW(CS_, 0xa), b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0xa, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:4579 add word ptr cs:[0xa], 2 */
    TR(0x15a5f); { uint8_t a_ = RB(CS_, 0xf), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(CS_, 0xf, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:457f dec byte ptr cs:[0xf] */
    TR(0x15a64); if (ZF) goto L15a80; /* 114e:4584 je 0x15a80 */
L15a66:
    TR(0x15a66); DI = RW(CS_, 0xa); /* 114e:4586 mov di, word ptr cs:[0xa] */
    TR(0x15a6b); DI = RW(DS_, (uint16_t)(DI + 0xb656)); /* 114e:458b mov di, word ptr [di - 0x49aa] */
    TR(0x15a6f); DI += RW(CS_, 0x8); /* 114e:458f add di, word ptr cs:[8] */
    TR(0x15a74); DI += RW(CS_, 0x69cb); /* 114e:4594 add di, word ptr cs:[0x69cb] */
    TR(0x15a79); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:4599 xor ax, ax */
L15a7b:
    TR(0x15a7b); jkey = 0x114e0 + RW(CS_, 0x10); goto dispatch; /* 114e:459b jmp word ptr cs:[0x10] */
L15a80:
    TR(0x15a80); DS_ = POP(); /* 114e:45a0 pop ds */
    TR(0x15a81); SI = POP(); /* 114e:45a1 pop si */
    TR(0x15a82); BP = POP(); /* 114e:45a2 pop bp */
    TR(0x15a83); ES_ = POP(); /* 114e:45a3 pop es */
    TR(0x15a84); VH(0x15a84); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:45a4 ret  */
L15a87:
    TR(0x15a87); CX = RW(CS_, 0x45a5); /* 114e:45a7 mov cx, word ptr cs:[0x45a5] */
    TR(0x15a8c); CX--; /* 114e:45ac dec cx */
    TR(0x15a8d); CX <<= 1; /* 114e:45ad shl cx, 1 */
    TR(0x15a8f); CX += 0x4717; /* 114e:45af add cx, 0x4717 */
    TR(0x15a93); BP = CX; /* 114e:45b3 mov bp, cx */
    TR(0x15a95); CX = RW(CS_, BP); /* 114e:45b5 mov cx, word ptr cs:[bp] */
    TR(0x15a99); WW(CS_, 0x10, CX); /* 114e:45b9 mov word ptr cs:[0x10], cx */
    TR(0x15a9e); DX = 0; /* 114e:45be xor dx, dx */
    TR(0x15aa0); SI = DI; /* 114e:45c0 mov si, di */
    TR(0x15aa2); DI = RW(CS_, 0xa); /* 114e:45c2 mov di, word ptr cs:[0xa] */
    TR(0x15aa7); DI = RW(DS_, (uint16_t)(DI + 0xb656)); /* 114e:45c7 mov di, word ptr [di - 0x49aa] */
    TR(0x15aab); DI += RW(CS_, 0x8); /* 114e:45cb add di, word ptr cs:[8] */
    TR(0x15ab0); DI += RW(CS_, 0x69cb); /* 114e:45d0 add di, word ptr cs:[0x69cb] */
    TR(0x15ab5); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:45d5 xor ax, ax */
    TR(0x15ab7); DX = AX; /* 114e:45d7 mov dx, ax */
    TR(0x15ab9); CX = 0xb7e6; /* 114e:45d9 mov cx, 0xb7e6 */
    TR(0x15abc); jkey = 0x114e0 + RW(CS_, 0x10); goto dispatch; /* 114e:45dc jmp word ptr cs:[0x10] */
L15ac1:
    TR(0x15ac1); DL = RB(DS_, SI); /* 114e:45e1 mov dl, byte ptr [si] */
    TR(0x15ac3); AL = RB(ES_, DI); /* 114e:45e3 mov al, byte ptr es:[di] */
    TR(0x15ac6); BX = CX; /* 114e:45e6 mov bx, cx */
    TR(0x15ac8); BX += DX; /* 114e:45e8 add bx, dx */
    TR(0x15aca); AL &= RB(DS_, BX); /* 114e:45ea and al, byte ptr [bx] */
    TR(0x15acc); BX += 0x100; /* 114e:45ec add bx, 0x100 */
    TR(0x15ad0); AL |= RB(DS_, BX); /* 114e:45f0 or al, byte ptr [bx] */
    TR(0x15ad2); STOSB(); /* 114e:45f2 stosb byte ptr es:[di], al */
    TR(0x15ad3); SI++; /* 114e:45f3 inc si */
L15ad4:
    TR(0x15ad4); DL = RB(DS_, SI); /* 114e:45f4 mov dl, byte ptr [si] */
    TR(0x15ad6); AL = RB(ES_, DI); /* 114e:45f6 mov al, byte ptr es:[di] */
    TR(0x15ad9); BX = CX; /* 114e:45f9 mov bx, cx */
    TR(0x15adb); BX += DX; /* 114e:45fb add bx, dx */
    TR(0x15add); AL &= RB(DS_, BX); /* 114e:45fd and al, byte ptr [bx] */
    TR(0x15adf); BX += 0x100; /* 114e:45ff add bx, 0x100 */
    TR(0x15ae3); AL |= RB(DS_, BX); /* 114e:4603 or al, byte ptr [bx] */
    TR(0x15ae5); STOSB(); /* 114e:4605 stosb byte ptr es:[di], al */
    TR(0x15ae6); SI++; /* 114e:4606 inc si */
L15ae7:
    TR(0x15ae7); DL = RB(DS_, SI); /* 114e:4607 mov dl, byte ptr [si] */
    TR(0x15ae9); AL = RB(ES_, DI); /* 114e:4609 mov al, byte ptr es:[di] */
    TR(0x15aec); BX = CX; /* 114e:460c mov bx, cx */
    TR(0x15aee); BX += DX; /* 114e:460e add bx, dx */
    TR(0x15af0); AL &= RB(DS_, BX); /* 114e:4610 and al, byte ptr [bx] */
    TR(0x15af2); BX += 0x100; /* 114e:4612 add bx, 0x100 */
    TR(0x15af6); AL |= RB(DS_, BX); /* 114e:4616 or al, byte ptr [bx] */
    TR(0x15af8); STOSB(); /* 114e:4618 stosb byte ptr es:[di], al */
    TR(0x15af9); SI++; /* 114e:4619 inc si */
L15afa:
    TR(0x15afa); DL = RB(DS_, SI); /* 114e:461a mov dl, byte ptr [si] */
    TR(0x15afc); AL = RB(ES_, DI); /* 114e:461c mov al, byte ptr es:[di] */
    TR(0x15aff); BX = CX; /* 114e:461f mov bx, cx */
    TR(0x15b01); BX += DX; /* 114e:4621 add bx, dx */
    TR(0x15b03); AL &= RB(DS_, BX); /* 114e:4623 and al, byte ptr [bx] */
    TR(0x15b05); BX += 0x100; /* 114e:4625 add bx, 0x100 */
    TR(0x15b09); AL |= RB(DS_, BX); /* 114e:4629 or al, byte ptr [bx] */
    TR(0x15b0b); STOSB(); /* 114e:462b stosb byte ptr es:[di], al */
    TR(0x15b0c); SI++; /* 114e:462c inc si */
L15b0d:
    TR(0x15b0d); DL = RB(DS_, SI); /* 114e:462d mov dl, byte ptr [si] */
    TR(0x15b0f); AL = RB(ES_, DI); /* 114e:462f mov al, byte ptr es:[di] */
    TR(0x15b12); BX = CX; /* 114e:4632 mov bx, cx */
    TR(0x15b14); BX += DX; /* 114e:4634 add bx, dx */
    TR(0x15b16); AL &= RB(DS_, BX); /* 114e:4636 and al, byte ptr [bx] */
    TR(0x15b18); BX += 0x100; /* 114e:4638 add bx, 0x100 */
    TR(0x15b1c); AL |= RB(DS_, BX); /* 114e:463c or al, byte ptr [bx] */
    TR(0x15b1e); STOSB(); /* 114e:463e stosb byte ptr es:[di], al */
    TR(0x15b1f); SI++; /* 114e:463f inc si */
L15b20:
    TR(0x15b20); DL = RB(DS_, SI); /* 114e:4640 mov dl, byte ptr [si] */
    TR(0x15b22); AL = RB(ES_, DI); /* 114e:4642 mov al, byte ptr es:[di] */
    TR(0x15b25); BX = CX; /* 114e:4645 mov bx, cx */
    TR(0x15b27); BX += DX; /* 114e:4647 add bx, dx */
    TR(0x15b29); AL &= RB(DS_, BX); /* 114e:4649 and al, byte ptr [bx] */
    TR(0x15b2b); BX += 0x100; /* 114e:464b add bx, 0x100 */
    TR(0x15b2f); AL |= RB(DS_, BX); /* 114e:464f or al, byte ptr [bx] */
    TR(0x15b31); STOSB(); /* 114e:4651 stosb byte ptr es:[di], al */
    TR(0x15b32); SI++; /* 114e:4652 inc si */
L15b33:
    TR(0x15b33); DL = RB(DS_, SI); /* 114e:4653 mov dl, byte ptr [si] */
    TR(0x15b35); AL = RB(ES_, DI); /* 114e:4655 mov al, byte ptr es:[di] */
    TR(0x15b38); BX = CX; /* 114e:4658 mov bx, cx */
    TR(0x15b3a); BX += DX; /* 114e:465a add bx, dx */
    TR(0x15b3c); AL &= RB(DS_, BX); /* 114e:465c and al, byte ptr [bx] */
    TR(0x15b3e); BX += 0x100; /* 114e:465e add bx, 0x100 */
    TR(0x15b42); AL |= RB(DS_, BX); /* 114e:4662 or al, byte ptr [bx] */
    TR(0x15b44); STOSB(); /* 114e:4664 stosb byte ptr es:[di], al */
    TR(0x15b45); SI++; /* 114e:4665 inc si */
L15b46:
    TR(0x15b46); DL = RB(DS_, SI); /* 114e:4666 mov dl, byte ptr [si] */
    TR(0x15b48); AL = RB(ES_, DI); /* 114e:4668 mov al, byte ptr es:[di] */
    TR(0x15b4b); BX = CX; /* 114e:466b mov bx, cx */
    TR(0x15b4d); BX += DX; /* 114e:466d add bx, dx */
    TR(0x15b4f); AL &= RB(DS_, BX); /* 114e:466f and al, byte ptr [bx] */
    TR(0x15b51); BX += 0x100; /* 114e:4671 add bx, 0x100 */
    TR(0x15b55); AL |= RB(DS_, BX); /* 114e:4675 or al, byte ptr [bx] */
    TR(0x15b57); STOSB(); /* 114e:4677 stosb byte ptr es:[di], al */
    TR(0x15b58); SI++; /* 114e:4678 inc si */
L15b59:
    TR(0x15b59); DL = RB(DS_, SI); /* 114e:4679 mov dl, byte ptr [si] */
    TR(0x15b5b); AL = RB(ES_, DI); /* 114e:467b mov al, byte ptr es:[di] */
    TR(0x15b5e); BX = CX; /* 114e:467e mov bx, cx */
    TR(0x15b60); BX += DX; /* 114e:4680 add bx, dx */
L15b62:
    TR(0x15b62); AL &= RB(DS_, BX); /* 114e:4682 and al, byte ptr [bx] */
    TR(0x15b64); BX += 0x100; /* 114e:4684 add bx, 0x100 */
    TR(0x15b68); AL |= RB(DS_, BX); /* 114e:4688 or al, byte ptr [bx] */
    TR(0x15b6a); STOSB(); /* 114e:468a stosb byte ptr es:[di], al */
    TR(0x15b6b); SI++; /* 114e:468b inc si */
L15b6c:
    TR(0x15b6c); DL = RB(DS_, SI); /* 114e:468c mov dl, byte ptr [si] */
    TR(0x15b6e); AL = RB(ES_, DI); /* 114e:468e mov al, byte ptr es:[di] */
    TR(0x15b71); BX = CX; /* 114e:4691 mov bx, cx */
    TR(0x15b73); BX += DX; /* 114e:4693 add bx, dx */
    TR(0x15b75); AL &= RB(DS_, BX); /* 114e:4695 and al, byte ptr [bx] */
    TR(0x15b77); BX += 0x100; /* 114e:4697 add bx, 0x100 */
    TR(0x15b7b); AL |= RB(DS_, BX); /* 114e:469b or al, byte ptr [bx] */
    TR(0x15b7d); STOSB(); /* 114e:469d stosb byte ptr es:[di], al */
    TR(0x15b7e); SI++; /* 114e:469e inc si */
L15b7f:
    TR(0x15b7f); DL = RB(DS_, SI); /* 114e:469f mov dl, byte ptr [si] */
L15b81:
    TR(0x15b81); AL = RB(ES_, DI); /* 114e:46a1 mov al, byte ptr es:[di] */
    TR(0x15b84); BX = CX; /* 114e:46a4 mov bx, cx */
    TR(0x15b86); BX += DX; /* 114e:46a6 add bx, dx */
    TR(0x15b88); AL &= RB(DS_, BX); /* 114e:46a8 and al, byte ptr [bx] */
    TR(0x15b8a); BX += 0x100; /* 114e:46aa add bx, 0x100 */
    TR(0x15b8e); AL |= RB(DS_, BX); /* 114e:46ae or al, byte ptr [bx] */
    TR(0x15b90); STOSB(); /* 114e:46b0 stosb byte ptr es:[di], al */
    TR(0x15b91); SI++; /* 114e:46b1 inc si */
L15b92:
    TR(0x15b92); DL = RB(DS_, SI); /* 114e:46b2 mov dl, byte ptr [si] */
    TR(0x15b94); AL = RB(ES_, DI); /* 114e:46b4 mov al, byte ptr es:[di] */
    TR(0x15b97); BX = CX; /* 114e:46b7 mov bx, cx */
    TR(0x15b99); BX += DX; /* 114e:46b9 add bx, dx */
    TR(0x15b9b); AL &= RB(DS_, BX); /* 114e:46bb and al, byte ptr [bx] */
    TR(0x15b9d); BX += 0x100; /* 114e:46bd add bx, 0x100 */
    TR(0x15ba1); AL |= RB(DS_, BX); /* 114e:46c1 or al, byte ptr [bx] */
    TR(0x15ba3); STOSB(); /* 114e:46c3 stosb byte ptr es:[di], al */
    TR(0x15ba4); SI++; /* 114e:46c4 inc si */
L15ba5:
    TR(0x15ba5); DL = RB(DS_, SI); /* 114e:46c5 mov dl, byte ptr [si] */
    TR(0x15ba7); AL = RB(ES_, DI); /* 114e:46c7 mov al, byte ptr es:[di] */
    TR(0x15baa); BX = CX; /* 114e:46ca mov bx, cx */
    TR(0x15bac); BX += DX; /* 114e:46cc add bx, dx */
    TR(0x15bae); AL &= RB(DS_, BX); /* 114e:46ce and al, byte ptr [bx] */
    TR(0x15bb0); BX += 0x100; /* 114e:46d0 add bx, 0x100 */
    TR(0x15bb4); AL |= RB(DS_, BX); /* 114e:46d4 or al, byte ptr [bx] */
    TR(0x15bb6); STOSB(); /* 114e:46d6 stosb byte ptr es:[di], al */
    TR(0x15bb7); SI++; /* 114e:46d7 inc si */
L15bb8:
    TR(0x15bb8); DL = RB(DS_, SI); /* 114e:46d8 mov dl, byte ptr [si] */
    TR(0x15bba); AL = RB(ES_, DI); /* 114e:46da mov al, byte ptr es:[di] */
    TR(0x15bbd); BX = CX; /* 114e:46dd mov bx, cx */
    TR(0x15bbf); BX += DX; /* 114e:46df add bx, dx */
    TR(0x15bc1); AL &= RB(DS_, BX); /* 114e:46e1 and al, byte ptr [bx] */
    TR(0x15bc3); BX += 0x100; /* 114e:46e3 add bx, 0x100 */
    TR(0x15bc7); AL |= RB(DS_, BX); /* 114e:46e7 or al, byte ptr [bx] */
    TR(0x15bc9); STOSB(); /* 114e:46e9 stosb byte ptr es:[di], al */
L15bca:
    TR(0x15bca); SI++; /* 114e:46ea inc si */
    TR(0x15bcb); { uint16_t a_ = RW(CS_, 0xa), b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0xa, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:46eb add word ptr cs:[0xa], 2 */
    TR(0x15bd1); { uint8_t a_ = RB(CS_, 0xf), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(CS_, 0xf, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:46f1 dec byte ptr cs:[0xf] */
L15bd6:
    TR(0x15bd6); if (ZF) goto L15bf2; /* 114e:46f6 je 0x15bf2 */
L15bd8:
    TR(0x15bd8); DI = RW(CS_, 0xa); /* 114e:46f8 mov di, word ptr cs:[0xa] */
    TR(0x15bdd); DI = RW(DS_, (uint16_t)(DI + 0xb656)); /* 114e:46fd mov di, word ptr [di - 0x49aa] */
    TR(0x15be1); DI += RW(CS_, 0x8); /* 114e:4701 add di, word ptr cs:[8] */
    TR(0x15be6); DI += RW(CS_, 0x69cb); /* 114e:4706 add di, word ptr cs:[0x69cb] */
    TR(0x15beb); AX = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:470b xor ax, ax */
    TR(0x15bed); jkey = 0x114e0 + RW(CS_, 0x10); goto dispatch; /* 114e:470d jmp word ptr cs:[0x10] */
L15bf2:
    TR(0x15bf2); DS_ = POP(); /* 114e:4712 pop ds */
    TR(0x15bf3); SI = POP(); /* 114e:4713 pop si */
    TR(0x15bf4); BP = POP(); /* 114e:4714 pop bp */
    TR(0x15bf5); ES_ = POP(); /* 114e:4715 pop es */
    TR(0x15bf6); VH(0x15bf6); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4716 ret  */
L15c2f:
    TR(0x15c2f); DX = 0xa9f3; /* 114e:474f mov dx, 0xa9f3 */
    TR(0x15c32); PUSH(0x4755); goto L17f7f; /* 114e:4752 call 0x17f7f */

/* ---- f_114e_4755 */
L15c35:
    TR(0x15c35); PUSH(ES_); /* 114e:4755 push es */
    TR(0x15c36); PUSH(BP); /* 114e:4756 push bp */
    TR(0x15c37); PUSH(DI); /* 114e:4757 push di */
    TR(0x15c38); PUSH(SI); /* 114e:4758 push si */
    TR(0x15c39); PUSH(BX); /* 114e:4759 push bx */
    TR(0x15c3a); ES_ = RW(CS_, 0x69c9); /* 114e:475a mov es, word ptr cs:[0x69c9] */
    TR(0x15c3f); { uint16_t a_ = RW(CS_, 0xa); unsigned n_ = 1 & 0x1f; WW(CS_, 0xa, (uint16_t)((unsigned)a_ << n_)); } /* 114e:475f shl word ptr cs:[0xa], 1 */
    TR(0x15c44); BL = RB(CS_, 0xe); /* 114e:4764 mov bl, byte ptr cs:[0xe] */
    TR(0x15c49); BL += 0x3; /* 114e:4769 add bl, 3 */
    TR(0x15c4c); BL >>= 1; /* 114e:476c shr bl, 1 */
    TR(0x15c4e); BL >>= 1; /* 114e:476e shr bl, 1 */
    TR(0x15c50); BH = 0; /* 114e:4770 xor bh, bh */
    TR(0x15c52); /* 114e:4772 cmp bx, 0xe */
    TR(0x15c55); if (BX <= 0xe) goto L15c5b; /* 114e:4775 jbe 0x15c5b */
    TR(0x15c57); AX = BX; /* 114e:4777 mov ax, bx */
    TR(0x15c59); goto L15c8b; /* 114e:4779 jmp 0x15c8b */
L15c5b:
    TR(0x15c5b); BX++; /* 114e:477b inc bx */
    TR(0x15c5c); BX >>= 1; /* 114e:477c shr bx, 1 */
L15c5e:
    TR(0x15c5e); DI = RW(CS_, 0xa); /* 114e:477e mov di, word ptr cs:[0xa] */
    TR(0x15c63); DI = RW(DS_, (uint16_t)(DI + 0x8000)); /* 114e:4783 mov di, word ptr [di - 0x8000] */
    TR(0x15c67); DI += RW(CS_, 0x8); /* 114e:4787 add di, word ptr cs:[8] */
    TR(0x15c6c); SI = DI; /* 114e:478c mov si, di */
    TR(0x15c6e); DI += RW(CS_, 0x69cb); /* 114e:478e add di, word ptr cs:[0x69cb] */
    TR(0x15c73); CX = BX; /* 114e:4793 mov cx, bx */
L15c75:
    TR(0x15c75); while (CX) { MOVSW(DS_); CX--; } /* 114e:4795 rep movsw word ptr es:[di], word ptr [si] */
L15c77:
    TR(0x15c77); MOVSB(DS_); /* 114e:4797 movsb byte ptr es:[di], byte ptr [si] */
L15c78:
    TR(0x15c78); { uint16_t a_ = RW(CS_, 0xa), b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0xa, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:4798 add word ptr cs:[0xa], 2 */
    TR(0x15c7e); { uint8_t a_ = RB(CS_, 0xf), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(CS_, 0xf, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:479e dec byte ptr cs:[0xf] */
    TR(0x15c83); if (!ZF) goto L15c5e; /* 114e:47a3 jne 0x15c5e */
L15c85:
    TR(0x15c85); BX = POP(); /* 114e:47a5 pop bx */
    TR(0x15c86); SI = POP(); /* 114e:47a6 pop si */
    TR(0x15c87); DI = POP(); /* 114e:47a7 pop di */
    TR(0x15c88); BP = POP(); /* 114e:47a8 pop bp */
    TR(0x15c89); ES_ = POP(); /* 114e:47a9 pop es */
    TR(0x15c8a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:47aa ret  */
L15c8b:
    TR(0x15c8b); DX = 0xaa4b; /* 114e:47ab mov dx, 0xaa4b */
    TR(0x15c8e); PUSH(0x47b1); goto L17f7f; /* 114e:47ae call 0x17f7f */

/* ---- f_114e_47b1 */
L15c91:
    TR(0x15c91); VH(0x15c91); PUSH(SI); /* 114e:47b1 push si */
    TR(0x15c92); DI = 0x7b6; /* 114e:47b2 mov di, 0x7b6 */
    TR(0x15c95); CX = 0x4c; /* 114e:47b5 mov cx, 0x4c */
L15c98:
    TR(0x15c98); PUSH(CX); /* 114e:47b8 push cx */
    TR(0x15c99); CX = 0x1a; /* 114e:47b9 mov cx, 0x1a */
L15c9c:
    TR(0x15c9c); LODSB(DS_); /* 114e:47bc lodsb al, byte ptr [si] */
    TR(0x15c9d); AH = AL; /* 114e:47bd mov ah, al */
    TR(0x15c9f); AL &= 0xc0; /* 114e:47bf and al, 0xc0 */
    TR(0x15ca1); /* 114e:47c1 cmp al, 0xc0 */
    TR(0x15ca3); if (AL != 0xc0) goto L15cb6; /* 114e:47c3 jne 0x15cb6 */
L15ca5:
    TR(0x15ca5); AH &= 0x3f; /* 114e:47c5 and ah, 0x3f */
    TR(0x15ca8); LODSB(DS_); /* 114e:47c8 lodsb al, byte ptr [si] */
L15ca9:
    TR(0x15ca9); STOSB(); /* 114e:47c9 stosb byte ptr es:[di], al */
    TR(0x15caa); WB(DS_, (uint16_t)(DI + 0x3fff), AL); /* 114e:47ca mov byte ptr [di + 0x3fff], al */
    TR(0x15cae); CX--; /* 114e:47ce dec cx */
    TR(0x15caf); AH--; /* 114e:47cf dec ah */
    TR(0x15cb1); if ((uint8_t)AH != 0) goto L15ca9; /* 114e:47d1 jne 0x15ca9 */
L15cb3:
    TR(0x15cb3); CX++; /* 114e:47d3 inc cx */
    TR(0x15cb4); goto L15cbd; /* 114e:47d4 jmp 0x15cbd */
L15cb6:
    TR(0x15cb6); AL = AH; /* 114e:47d6 mov al, ah */
    TR(0x15cb8); STOSB(); /* 114e:47d8 stosb byte ptr es:[di], al */
    TR(0x15cb9); WB(DS_, (uint16_t)(DI + 0x3fff), AL); /* 114e:47d9 mov byte ptr [di + 0x3fff], al */
L15cbd:
    TR(0x15cbd); if (--CX) goto L15c9c; /* 114e:47dd loop 0x15c9c */
L15cbf:
    TR(0x15cbf); DI += 0x1fe6; /* 114e:47df add di, 0x1fe6 */
    TR(0x15cc3); CX = 0x1a; /* 114e:47e3 mov cx, 0x1a */
L15cc6:
    TR(0x15cc6); LODSB(DS_); /* 114e:47e6 lodsb al, byte ptr [si] */
    TR(0x15cc7); AH = AL; /* 114e:47e7 mov ah, al */
    TR(0x15cc9); AL &= 0xc0; /* 114e:47e9 and al, 0xc0 */
    TR(0x15ccb); /* 114e:47eb cmp al, 0xc0 */
    TR(0x15ccd); if (AL != 0xc0) goto L15ce0; /* 114e:47ed jne 0x15ce0 */
L15ccf:
    TR(0x15ccf); AH &= 0x3f; /* 114e:47ef and ah, 0x3f */
    TR(0x15cd2); LODSB(DS_); /* 114e:47f2 lodsb al, byte ptr [si] */
L15cd3:
    TR(0x15cd3); STOSB(); /* 114e:47f3 stosb byte ptr es:[di], al */
    TR(0x15cd4); WB(DS_, (uint16_t)(DI + 0x3fff), AL); /* 114e:47f4 mov byte ptr [di + 0x3fff], al */
    TR(0x15cd8); CX--; /* 114e:47f8 dec cx */
    TR(0x15cd9); AH--; /* 114e:47f9 dec ah */
    TR(0x15cdb); if ((uint8_t)AH != 0) goto L15cd3; /* 114e:47fb jne 0x15cd3 */
L15cdd:
    TR(0x15cdd); CX++; /* 114e:47fd inc cx */
    TR(0x15cde); goto L15ce7; /* 114e:47fe jmp 0x15ce7 */
L15ce0:
    TR(0x15ce0); AL = AH; /* 114e:4800 mov al, ah */
    TR(0x15ce2); STOSB(); /* 114e:4802 stosb byte ptr es:[di], al */
    TR(0x15ce3); WB(DS_, (uint16_t)(DI + 0x3fff), AL); /* 114e:4803 mov byte ptr [di + 0x3fff], al */
L15ce7:
    TR(0x15ce7); if (--CX) goto L15cc6; /* 114e:4807 loop 0x15cc6 */
L15ce9:
    TR(0x15ce9); { uint16_t a_ = DI, b_ = 0x1fca; unsigned r_ = (unsigned)a_ - b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4809 sub di, 0x1fca */
    TR(0x15ced); CX = POP(); /* 114e:480d pop cx */
    TR(0x15cee); if (--CX) goto L15c98; /* 114e:480e loop 0x15c98 */
L15cf0:
    TR(0x15cf0); SI = POP(); /* 114e:4810 pop si */
    TR(0x15cf1); VH(0x15cf1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4811 ret  */

/* ---- f_114e_4812 */
L15cf2:
    TR(0x15cf2); VH(0x15cf2); PUSH(SI); /* 114e:4812 push si */
    TR(0x15cf3); PUSH(DS_); /* 114e:4813 push ds */
    TR(0x15cf4); PUSH(AX); /* 114e:4814 push ax */
    TR(0x15cf5); AX = 0; /* 114e:4815 sub ax, ax */
    TR(0x15cf7); WW(CS_, 0x68c9, AX); /* 114e:4817 mov word ptr cs:[0x68c9], ax */
    TR(0x15cfb); WB(CS_, 0x68e1, AL); /* 114e:481b mov byte ptr cs:[0x68e1], al */
    TR(0x15cff); WB(CS_, 0x68e5, AL); /* 114e:481f mov byte ptr cs:[0x68e5], al */
    TR(0x15d03); WB(CS_, 0x68e4, AL); /* 114e:4823 mov byte ptr cs:[0x68e4], al */
    TR(0x15d07); WW(CS_, 0x68e8, AX); /* 114e:4827 mov word ptr cs:[0x68e8], ax */
    TR(0x15d0b); WB(CS_, 0x6900, AL); /* 114e:482b mov byte ptr cs:[0x6900], al */
    TR(0x15d0f); WB(CS_, 0x6904, AL); /* 114e:482f mov byte ptr cs:[0x6904], al */
    TR(0x15d13); WB(CS_, 0x6903, AL); /* 114e:4833 mov byte ptr cs:[0x6903], al */
    TR(0x15d17); WW(CS_, 0x6907, AX); /* 114e:4837 mov word ptr cs:[0x6907], ax */
    TR(0x15d1b); WB(CS_, 0x691f, AL); /* 114e:483b mov byte ptr cs:[0x691f], al */
    TR(0x15d1f); WB(CS_, 0x6923, AL); /* 114e:483f mov byte ptr cs:[0x6923], al */
    TR(0x15d23); WB(CS_, 0x6922, AL); /* 114e:4843 mov byte ptr cs:[0x6922], al */
    TR(0x15d27); WW(CS_, 0x6926, AX); /* 114e:4847 mov word ptr cs:[0x6926], ax */
    TR(0x15d2b); WB(CS_, 0x693e, AL); /* 114e:484b mov byte ptr cs:[0x693e], al */
    TR(0x15d2f); WB(CS_, 0x6942, AL); /* 114e:484f mov byte ptr cs:[0x6942], al */
    TR(0x15d33); WB(CS_, 0x6941, AL); /* 114e:4853 mov byte ptr cs:[0x6941], al */
    TR(0x15d37); WW(CS_, 0x696b, AX); /* 114e:4857 mov word ptr cs:[0x696b], ax */
    TR(0x15d3b); WB(CS_, 0x6985, AL); /* 114e:485b mov byte ptr cs:[0x6985], al */
    TR(0x15d3f); WB(CS_, 0x6987, AL); /* 114e:485f mov byte ptr cs:[0x6987], al */
    TR(0x15d43); WB(CS_, 0x6986, AL); /* 114e:4863 mov byte ptr cs:[0x6986], al */
    TR(0x15d47); WW(CS_, 0x698a, AX); /* 114e:4867 mov word ptr cs:[0x698a], ax */
    TR(0x15d4b); WB(CS_, 0x69a4, AL); /* 114e:486b mov byte ptr cs:[0x69a4], al */
    TR(0x15d4f); WB(CS_, 0x69a6, AL); /* 114e:486f mov byte ptr cs:[0x69a6], al */
    TR(0x15d53); WB(CS_, 0x69a5, AL); /* 114e:4873 mov byte ptr cs:[0x69a5], al */
    TR(0x15d57); WW(CS_, 0x69a9, AX); /* 114e:4877 mov word ptr cs:[0x69a9], ax */
    TR(0x15d5b); WB(CS_, 0x69c3, AL); /* 114e:487b mov byte ptr cs:[0x69c3], al */
    TR(0x15d5f); WB(CS_, 0x69c5, AL); /* 114e:487f mov byte ptr cs:[0x69c5], al */
    TR(0x15d63); WB(CS_, 0x69c4, AL); /* 114e:4883 mov byte ptr cs:[0x69c4], al */
    TR(0x15d67); AX = POP(); /* 114e:4887 pop ax */
    TR(0x15d68); CX = SEG(0xc72); /* 114e:4888 mov cx, 0xc72 */
    TR(0x15d6b); DS_ = CX; /* 114e:488b mov ds, cx */
    TR(0x15d6d); DI = 0x780; /* 114e:488d mov di, 0x780 */
    TR(0x15d70); CX = 0x4c; /* 114e:4890 mov cx, 0x4c */
L15d73:
    TR(0x15d73); PUSH(CX); /* 114e:4893 push cx */
    TR(0x15d74); CX = 0x34; /* 114e:4894 mov cx, 0x34 */
L15d77:
    TR(0x15d77); LODSB(DS_); /* 114e:4897 lodsb al, byte ptr [si] */
    TR(0x15d78); AH = AL; /* 114e:4898 mov ah, al */
    TR(0x15d7a); AL &= 0xc0; /* 114e:489a and al, 0xc0 */
    TR(0x15d7c); /* 114e:489c cmp al, 0xc0 */
    TR(0x15d7e); if (AL != 0xc0) goto L15d92; /* 114e:489e jne 0x15d92 */
L15d80:
    TR(0x15d80); AH &= 0x3f; /* 114e:48a0 and ah, 0x3f */
    TR(0x15d83); LODSB(DS_); /* 114e:48a3 lodsb al, byte ptr [si] */
L15d84:
    TR(0x15d84); STOSB(); /* 114e:48a4 stosb byte ptr es:[di], al */
    TR(0x15d85); WB(ES_, (uint16_t)(DI + 0x3fff), AL); /* 114e:48a5 mov byte ptr es:[di + 0x3fff], al */
    TR(0x15d8a); CX--; /* 114e:48aa dec cx */
    TR(0x15d8b); AH--; /* 114e:48ab dec ah */
    TR(0x15d8d); if ((uint8_t)AH != 0) goto L15d84; /* 114e:48ad jne 0x15d84 */
L15d8f:
    TR(0x15d8f); CX++; /* 114e:48af inc cx */
    TR(0x15d90); goto L15d9a; /* 114e:48b0 jmp 0x15d9a */
L15d92:
    TR(0x15d92); AL = AH; /* 114e:48b2 mov al, ah */
    TR(0x15d94); STOSB(); /* 114e:48b4 stosb byte ptr es:[di], al */
    TR(0x15d95); WB(ES_, (uint16_t)(DI + 0x3fff), AL); /* 114e:48b5 mov byte ptr es:[di + 0x3fff], al */
L15d9a:
    TR(0x15d9a); if (--CX) goto L15d77; /* 114e:48ba loop 0x15d77 */
L15d9c:
    TR(0x15d9c); DI += 0x1fcc; /* 114e:48bc add di, 0x1fcc */
    TR(0x15da0); CX = 0x34; /* 114e:48c0 mov cx, 0x34 */
L15da3:
    TR(0x15da3); LODSB(DS_); /* 114e:48c3 lodsb al, byte ptr [si] */
    TR(0x15da4); AH = AL; /* 114e:48c4 mov ah, al */
    TR(0x15da6); AL &= 0xc0; /* 114e:48c6 and al, 0xc0 */
    TR(0x15da8); /* 114e:48c8 cmp al, 0xc0 */
    TR(0x15daa); if (AL != 0xc0) goto L15dbe; /* 114e:48ca jne 0x15dbe */
L15dac:
    TR(0x15dac); AH &= 0x3f; /* 114e:48cc and ah, 0x3f */
    TR(0x15daf); LODSB(DS_); /* 114e:48cf lodsb al, byte ptr [si] */
L15db0:
    TR(0x15db0); STOSB(); /* 114e:48d0 stosb byte ptr es:[di], al */
    TR(0x15db1); WB(ES_, (uint16_t)(DI + 0x3fff), AL); /* 114e:48d1 mov byte ptr es:[di + 0x3fff], al */
    TR(0x15db6); CX--; /* 114e:48d6 dec cx */
    TR(0x15db7); AH--; /* 114e:48d7 dec ah */
    TR(0x15db9); if ((uint8_t)AH != 0) goto L15db0; /* 114e:48d9 jne 0x15db0 */
L15dbb:
    TR(0x15dbb); CX++; /* 114e:48db inc cx */
    TR(0x15dbc); goto L15dc6; /* 114e:48dc jmp 0x15dc6 */
L15dbe:
    TR(0x15dbe); AL = AH; /* 114e:48de mov al, ah */
    TR(0x15dc0); STOSB(); /* 114e:48e0 stosb byte ptr es:[di], al */
    TR(0x15dc1); WB(ES_, (uint16_t)(DI + 0x3fff), AL); /* 114e:48e1 mov byte ptr es:[di + 0x3fff], al */
L15dc6:
    TR(0x15dc6); if (--CX) goto L15da3; /* 114e:48e6 loop 0x15da3 */
L15dc8:
    TR(0x15dc8); { uint16_t a_ = DI, b_ = 0x1fe4; unsigned r_ = (unsigned)a_ - b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:48e8 sub di, 0x1fe4 */
    TR(0x15dcc); CX = POP(); /* 114e:48ec pop cx */
    TR(0x15dcd); if (--CX) goto L15d73; /* 114e:48ed loop 0x15d73 */
L15dcf:
    TR(0x15dcf); DS_ = POP(); /* 114e:48ef pop ds */
    TR(0x15dd0); SI = POP(); /* 114e:48f0 pop si */
    TR(0x15dd1); VH(0x15dd1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:48f1 ret  */

/* ---- f_114e_48f2 */
L15dd2:
    TR(0x15dd2); PUSH(DI); /* 114e:48f2 push di */
    TR(0x15dd3); PUSH(SI); /* 114e:48f3 push si */
    TR(0x15dd4); if (!CF) goto L15dd9; /* 114e:48f4 jae 0x15dd9 */
L15dd6:
    TR(0x15dd6); goto L15e5d; /* 114e:48f6 jmp 0x15e5d */
L15dd9:
    TR(0x15dd9); WB(DS_, 0xa0c3, 0x0); /* 114e:48f9 mov byte ptr [0xa0c3], 0 */
    TR(0x15dde); WW(DS_, 0xa07a, SI); /* 114e:48fe mov word ptr [0xa07a], si */
    TR(0x15de2); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 114e:4902 or si, si */
    TR(0x15de4); if (!ZF) goto L15de9; /* 114e:4904 jne 0x15de9 */
    TR(0x15de6); goto L15e81; /* 114e:4906 jmp 0x15e81 */
L15de9:
    TR(0x15de9); /* 114e:4909 cmp si, 0xa */
    TR(0x15dec); if ((int16_t)SI <= (int16_t)0xa) goto L15df1; /* 114e:490c jle 0x15df1 */
    TR(0x15dee); goto L15e84; /* 114e:490e jmp 0x15e84 */
L15df1:
    TR(0x15df1); SI--; /* 114e:4911 dec si */
    TR(0x15df2); SI <<= 1; /* 114e:4912 shl si, 1 */
    TR(0x15df4); BX = RW(DS_, 0x9d2a); /* 114e:4914 mov bx, word ptr [0x9d2a] */
    TR(0x15df8); DI = RW(DS_, (uint16_t)(BX + SI)); /* 114e:4918 mov di, word ptr [bx + si] */
    TR(0x15dfa); WW(DS_, 0x9d30, DI); /* 114e:491a mov word ptr [0x9d30], di */
    TR(0x15dfe); BX = RW(DS_, 0x9d28); /* 114e:491e mov bx, word ptr [0x9d28] */
    TR(0x15e02); SI = RW(DS_, (uint16_t)(BX + SI)); /* 114e:4922 mov si, word ptr [bx + si] */
    TR(0x15e04); PUSH(0x4927); goto L15cf2; /* 114e:4924 call 0x15cf2 */
L15e07:
    TR(0x15e07); CX = 0x34; /* 114e:4927 mov cx, 0x34 */
    TR(0x15e0a); DX = 0x98; /* 114e:492a mov dx, 0x98 */
    TR(0x15e0d); SI = 0x780; /* 114e:492d mov si, 0x780 */
    TR(0x15e10); DI = 0x780; /* 114e:4930 mov di, 0x780 */
    TR(0x15e13); PUSH(0x4936); goto L15ee0; /* 114e:4933 call 0x15ee0 */
L15e16:
    TR(0x15e16); AX = RW(DS_, 0xa07a); /* 114e:4936 mov ax, word ptr [0xa07a] */
    TR(0x15e19); BX = 0xa8d7; /* 114e:4939 mov bx, 0xa8d7 */
    TR(0x15e1c); AL = RB(DS_, (uint16_t)(BX + AL)); /* 114e:493c xlatb  */
    TR(0x15e1d); AX = (uint16_t)(int16_t)(int8_t)AL; /* 114e:493d cwde  */
    TR(0x15e1e); AX--; /* 114e:493e dec ax */
    TR(0x15e1f); PUSH(AX); /* 114e:493f push ax */
    TR(0x15e20); BX = RW(DS_, 0xa0a6); /* 114e:4940 mov bx, word ptr [0xa0a6] */
    TR(0x15e24); DI = RW(DS_, (uint16_t)(BX + 0xac07)); /* 114e:4944 mov di, word ptr [bx - 0x53f9] */
    TR(0x15e28); BX = AX; /* 114e:4948 mov bx, ax */
    TR(0x15e2a); AL = RB(DS_, (uint16_t)(BX + DI)); /* 114e:494a mov al, byte ptr [bx + di] */
    TR(0x15e2c); BX = POP(); /* 114e:494c pop bx */
    TR(0x15e2d); BX <<= 1; /* 114e:494d shl bx, 1 */
    TR(0x15e2f); DI = RW(DS_, (uint16_t)(BX + 0xa81a)); /* 114e:494f mov di, word ptr [bx - 0x57e6] */
    TR(0x15e33); SI = 0x0; /* 114e:4953 mov si, 0 */
    TR(0x15e36); PUSH(0x4959); goto L11b43; /* 114e:4956 call 0x11b43 */
L15e39:
    TR(0x15e39); WB(DS_, 0xa736, AL); /* 114e:4959 mov byte ptr [0xa736], al */
    TR(0x15e3c); WB(DS_, 0xa737, AH); /* 114e:495c mov byte ptr [0xa737], ah */
    TR(0x15e40); WB(DS_, (uint16_t)(SI + 0x9d5a), 0x2); /* 114e:4960 mov byte ptr [si - 0x62a6], 2 */
    TR(0x15e45); WB(DS_, (uint16_t)(SI + 0x9d5b), 0x2); /* 114e:4965 mov byte ptr [si - 0x62a5], 2 */
    TR(0x15e4a); WB(DS_, (uint16_t)(SI + 0x9d64), 0xff); /* 114e:496a mov byte ptr [si - 0x629c], 0xff */
    TR(0x15e4f); WW(DS_, (uint16_t)(SI + 0x9d5c), 0x58); /* 114e:496f mov word ptr [si - 0x62a4], 0x58 */
    TR(0x15e55); WW(DS_, (uint16_t)(SI + 0x9d5e), 0x58); /* 114e:4975 mov word ptr [si - 0x62a2], 0x58 */
    TR(0x15e5b); goto L15e81; /* 114e:497b jmp 0x15e81 */
L15e5d:
    TR(0x15e5d); WW(DS_, 0xa07c, SI); /* 114e:497d mov word ptr [0xa07c], si */
    TR(0x15e61); SI |= SI; /* 114e:4981 or si, si */
    TR(0x15e63); if ((uint16_t)SI == 0) goto L15e6b; /* 114e:4983 je 0x15e6b */
L15e65:
    TR(0x15e65); SI = RW(DS_, 0x9d2c); /* 114e:4985 mov si, word ptr [0x9d2c] */
    TR(0x15e69); goto L15e6f; /* 114e:4989 jmp 0x15e6f */
L15e6b:
    TR(0x15e6b); SI = RW(DS_, 0x9d2e); /* 114e:498b mov si, word ptr [0x9d2e] */
L15e6f:
    TR(0x15e6f); PUSH(0x4992); goto L15c91; /* 114e:498f call 0x15c91 */
L15e72:
    TR(0x15e72); CX = 0x1a; /* 114e:4992 mov cx, 0x1a */
    TR(0x15e75); DX = 0x98; /* 114e:4995 mov dx, 0x98 */
    TR(0x15e78); SI = 0x7b6; /* 114e:4998 mov si, 0x7b6 */
    TR(0x15e7b); DI = 0x7b6; /* 114e:499b mov di, 0x7b6 */
    TR(0x15e7e); PUSH(0x49a1); goto L15ee0; /* 114e:499e call 0x15ee0 */
L15e81:
    TR(0x15e81); SI = POP(); /* 114e:49a1 pop si */
    TR(0x15e82); DI = POP(); /* 114e:49a2 pop di */
    TR(0x15e83); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:49a3 ret  */
L15e84:
    TR(0x15e84); DX = 0xaa77; /* 114e:49a4 mov dx, 0xaa77 */
    TR(0x15e87); AX = 0x0; /* 114e:49a7 mov ax, 0 */
    TR(0x15e8a); PUSH(0x49ad); goto L17f7f; /* 114e:49aa call 0x17f7f */

/* ---- f_114e_49ad */
L15e8d:
    TR(0x15e8d); DI = 0x0; /* 114e:49ad mov di, 0 */
    TR(0x15e90); SI = 0x8190; /* 114e:49b0 mov si, 0x8190 */
    TR(0x15e93); CX = 0x18; /* 114e:49b3 mov cx, 0x18 */
L15e96:
    TR(0x15e96); PUSH(CX); /* 114e:49b6 push cx */
    TR(0x15e97); CX = 0x50; /* 114e:49b7 mov cx, 0x50 */
L15e9a:
    TR(0x15e9a); REP_MOVSB(DS_); /* 114e:49ba rep movsb byte ptr es:[di], byte ptr [si] */
L15e9c:
    TR(0x15e9c); DI += 0x1fb0; /* 114e:49bc add di, 0x1fb0 */
    TR(0x15ea0); CX = 0x50; /* 114e:49c0 mov cx, 0x50 */
L15ea3:
    TR(0x15ea3); REP_MOVSB(DS_); /* 114e:49c3 rep movsb byte ptr es:[di], byte ptr [si] */
L15ea5:
    TR(0x15ea5); DI -= 0x2000; /* 114e:49c5 sub di, 0x2000 */
    TR(0x15ea9); CX = POP(); /* 114e:49c9 pop cx */
    TR(0x15eaa); if (--CX) goto L15e96; /* 114e:49ca loop 0x15e96 */
L15eac:
    TR(0x15eac); DI = 0x4000; /* 114e:49cc mov di, 0x4000 */
    TR(0x15eaf); SI = 0x8190; /* 114e:49cf mov si, 0x8190 */
    TR(0x15eb2); CX = 0x18; /* 114e:49d2 mov cx, 0x18 */
L15eb5:
    TR(0x15eb5); PUSH(CX); /* 114e:49d5 push cx */
    TR(0x15eb6); CX = 0x50; /* 114e:49d6 mov cx, 0x50 */
L15eb9:
    TR(0x15eb9); REP_MOVSB(DS_); /* 114e:49d9 rep movsb byte ptr es:[di], byte ptr [si] */
L15ebb:
    TR(0x15ebb); DI += 0x1fb0; /* 114e:49db add di, 0x1fb0 */
    TR(0x15ebf); CX = 0x50; /* 114e:49df mov cx, 0x50 */
L15ec2:
    TR(0x15ec2); REP_MOVSB(DS_); /* 114e:49e2 rep movsb byte ptr es:[di], byte ptr [si] */
L15ec4:
    TR(0x15ec4); DI -= 0x2000; /* 114e:49e4 sub di, 0x2000 */
    TR(0x15ec8); CX = POP(); /* 114e:49e8 pop cx */
    TR(0x15ec9); if (--CX) goto L15eb5; /* 114e:49e9 loop 0x15eb5 */
L15ecb:
    TR(0x15ecb); CX = 0x50; /* 114e:49eb mov cx, 0x50 */
    TR(0x15ece); DX = 0x30; /* 114e:49ee mov dx, 0x30 */
    TR(0x15ed1); SI = 0x8190; /* 114e:49f1 mov si, 0x8190 */
    TR(0x15ed4); DI = 0; /* 114e:49f4 xor di, di */
    TR(0x15ed6); PUSH(ES_); /* 114e:49f6 push es */
    TR(0x15ed7); ES_ = RW(DS_, 0x9fac); /* 114e:49f7 mov es, word ptr [0x9fac] */
    TR(0x15edb); PUSH(0x49fe); goto L15f14; /* 114e:49fb call 0x15f14 */
L15ede:
    TR(0x15ede); ES_ = POP(); /* 114e:49fe pop es */
    TR(0x15edf); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:49ff ret  */

/* ---- f_114e_4a00 */
L15ee0:
    TR(0x15ee0); PUSH(ES_); /* 114e:4a00 push es */
    TR(0x15ee1); ES_ = RW(DS_, 0x9fac); /* 114e:4a01 mov es, word ptr [0x9fac] */
    TR(0x15ee5); WW(DS_, 0xa9af, CX); /* 114e:4a05 mov word ptr [0xa9af], cx */
L15ee9:
    TR(0x15ee9); REP_MOVSB(DS_); /* 114e:4a09 rep movsb byte ptr es:[di], byte ptr [si] */
L15eeb:
    TR(0x15eeb); DI += 0x2000; /* 114e:4a0b add di, 0x2000 */
    TR(0x15eef); SI += 0x2000; /* 114e:4a0f add si, 0x2000 */
    TR(0x15ef3); CX = RW(DS_, 0xa9af); /* 114e:4a13 mov cx, word ptr [0xa9af] */
    TR(0x15ef7); DI -= CX; /* 114e:4a17 sub di, cx */
    TR(0x15ef9); SI -= CX; /* 114e:4a19 sub si, cx */
L15efb:
    TR(0x15efb); REP_MOVSB(DS_); /* 114e:4a1b rep movsb byte ptr es:[di], byte ptr [si] */
L15efd:
    TR(0x15efd); CX = RW(DS_, 0xa9af); /* 114e:4a1d mov cx, word ptr [0xa9af] */
    TR(0x15f01); DI -= 0x1fb0; /* 114e:4a21 sub di, 0x1fb0 */
    TR(0x15f05); SI -= 0x1fb0; /* 114e:4a25 sub si, 0x1fb0 */
    TR(0x15f09); DI -= CX; /* 114e:4a29 sub di, cx */
    TR(0x15f0b); SI -= CX; /* 114e:4a2b sub si, cx */
    TR(0x15f0d); { uint16_t a_ = DX, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4a2d sub dx, 2 */
    TR(0x15f10); if (!ZF) goto L15ee9; /* 114e:4a30 jne 0x15ee9 */
L15f12:
    TR(0x15f12); ES_ = POP(); /* 114e:4a32 pop es */
    TR(0x15f13); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4a33 ret  */

/* ---- f_114e_4a34 */
L15f14:
    TR(0x15f14); WW(DS_, 0xa9af, CX); /* 114e:4a34 mov word ptr [0xa9af], cx */
L15f18:
    TR(0x15f18); REP_MOVSB(DS_); /* 114e:4a38 rep movsb byte ptr es:[di], byte ptr [si] */
L15f1a:
    TR(0x15f1a); DI += 0x2000; /* 114e:4a3a add di, 0x2000 */
    TR(0x15f1e); CX = RW(DS_, 0xa9af); /* 114e:4a3e mov cx, word ptr [0xa9af] */
    TR(0x15f22); DI -= CX; /* 114e:4a42 sub di, cx */
L15f24:
    TR(0x15f24); REP_MOVSB(DS_); /* 114e:4a44 rep movsb byte ptr es:[di], byte ptr [si] */
L15f26:
    TR(0x15f26); CX = RW(DS_, 0xa9af); /* 114e:4a46 mov cx, word ptr [0xa9af] */
    TR(0x15f2a); DI -= 0x1fb0; /* 114e:4a4a sub di, 0x1fb0 */
    TR(0x15f2e); DI -= CX; /* 114e:4a4e sub di, cx */
    TR(0x15f30); { uint16_t a_ = DX, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4a50 sub dx, 2 */
    TR(0x15f33); if (!ZF) goto L15f18; /* 114e:4a53 jne 0x15f18 */
L15f35:
    TR(0x15f35); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4a55 ret  */

/* ---- f_114e_4a56 */
L15f36:
    TR(0x15f36); PUSH(AX); /* 114e:4a56 push ax */
    TR(0x15f37); PUSH(BX); /* 114e:4a57 push bx */
    TR(0x15f38); PUSH(DX); /* 114e:4a58 push dx */
    TR(0x15f39); PUSH(SI); /* 114e:4a59 push si */
    TR(0x15f3a); DH = 0x2; /* 114e:4a5a mov dh, 2 */
    TR(0x15f3c); DL = 0x1; /* 114e:4a5c mov dl, 1 */
    TR(0x15f3e); SI = 0xa189; /* 114e:4a5e lea si, [0xa189] */
    TR(0x15f42); BL = 0x3; /* 114e:4a62 mov bl, 3 */
    TR(0x15f44); PUSH(0x4a67); goto L17ec0; /* 114e:4a64 call 0x17ec0 */
L15f47:
    TR(0x15f47); SI = POP(); /* 114e:4a67 pop si */
    TR(0x15f48); DX = POP(); /* 114e:4a68 pop dx */
    TR(0x15f49); BX = POP(); /* 114e:4a69 pop bx */
    TR(0x15f4a); AX = POP(); /* 114e:4a6a pop ax */
    TR(0x15f4b); PUSH(AX); /* 114e:4a6b push ax */
    TR(0x15f4c); PUSH(BX); /* 114e:4a6c push bx */
    TR(0x15f4d); PUSH(DX); /* 114e:4a6d push dx */
    TR(0x15f4e); PUSH(SI); /* 114e:4a6e push si */
    TR(0x15f4f); DH = 0x4; /* 114e:4a6f mov dh, 4 */
    TR(0x15f51); DL = 0x1; /* 114e:4a71 mov dl, 1 */
    TR(0x15f53); SI = 0xa194; /* 114e:4a73 lea si, [0xa194] */
    TR(0x15f57); BL = 0x3; /* 114e:4a77 mov bl, 3 */
    TR(0x15f59); PUSH(0x4a7c); goto L17ec0; /* 114e:4a79 call 0x17ec0 */
L15f5c:
    TR(0x15f5c); SI = POP(); /* 114e:4a7c pop si */
    TR(0x15f5d); DX = POP(); /* 114e:4a7d pop dx */
    TR(0x15f5e); BX = POP(); /* 114e:4a7e pop bx */
    TR(0x15f5f); AX = POP(); /* 114e:4a7f pop ax */
    TR(0x15f60); AX = 0; /* 114e:4a80 xor ax, ax */
    TR(0x15f62); WW(DS_, 0xa9a6, AX); /* 114e:4a82 mov word ptr [0xa9a6], ax */
    TR(0x15f65); AL = RB(DS_, 0xa0a1); /* 114e:4a85 mov al, byte ptr [0xa0a1] */
    TR(0x15f68); AL += 0x30; /* 114e:4a88 add al, 0x30 */
    TR(0x15f6a); WB(DS_, 0xa9a6, AL); /* 114e:4a8a mov byte ptr [0xa9a6], al */
    TR(0x15f6d); PUSH(AX); /* 114e:4a8d push ax */
    TR(0x15f6e); PUSH(BX); /* 114e:4a8e push bx */
    TR(0x15f6f); PUSH(DX); /* 114e:4a8f push dx */
    TR(0x15f70); PUSH(SI); /* 114e:4a90 push si */
    TR(0x15f71); DH = 0x4; /* 114e:4a91 mov dh, 4 */
    TR(0x15f73); DL = 0x1d; /* 114e:4a93 mov dl, 0x1d */
    TR(0x15f75); SI = 0xa9a6; /* 114e:4a95 lea si, [0xa9a6] */
    TR(0x15f79); BL = 0x3; /* 114e:4a99 mov bl, 3 */
    TR(0x15f7b); PUSH(0x4a9e); goto L17ec0; /* 114e:4a9b call 0x17ec0 */
L15f7e:
    TR(0x15f7e); SI = POP(); /* 114e:4a9e pop si */
    TR(0x15f7f); DX = POP(); /* 114e:4a9f pop dx */
    TR(0x15f80); BX = POP(); /* 114e:4aa0 pop bx */
    TR(0x15f81); AX = POP(); /* 114e:4aa1 pop ax */
    TR(0x15f82); AL = RB(DS_, 0xa0a2); /* 114e:4aa2 mov al, byte ptr [0xa0a2] */
    TR(0x15f85); AL += 0x30; /* 114e:4aa5 add al, 0x30 */
    TR(0x15f87); WB(DS_, 0xa9a6, AL); /* 114e:4aa7 mov byte ptr [0xa9a6], al */
    TR(0x15f8a); PUSH(AX); /* 114e:4aaa push ax */
    TR(0x15f8b); PUSH(BX); /* 114e:4aab push bx */
    TR(0x15f8c); PUSH(DX); /* 114e:4aac push dx */
    TR(0x15f8d); PUSH(SI); /* 114e:4aad push si */
    TR(0x15f8e); DH = 0x4; /* 114e:4aae mov dh, 4 */
    TR(0x15f90); DL = 0x21; /* 114e:4ab0 mov dl, 0x21 */
    TR(0x15f92); SI = 0xa9a6; /* 114e:4ab2 lea si, [0xa9a6] */
    TR(0x15f96); BL = 0x3; /* 114e:4ab6 mov bl, 3 */
    TR(0x15f98); PUSH(0x4abb); goto L17ec0; /* 114e:4ab8 call 0x17ec0 */
L15f9b:
    TR(0x15f9b); SI = POP(); /* 114e:4abb pop si */
    TR(0x15f9c); DX = POP(); /* 114e:4abc pop dx */
    TR(0x15f9d); BX = POP(); /* 114e:4abd pop bx */
    TR(0x15f9e); AX = POP(); /* 114e:4abe pop ax */
    TR(0x15f9f); AL = RB(DS_, 0xa0a3); /* 114e:4abf mov al, byte ptr [0xa0a3] */
    TR(0x15fa2); AL += 0x30; /* 114e:4ac2 add al, 0x30 */
    TR(0x15fa4); WB(DS_, 0xa9a6, AL); /* 114e:4ac4 mov byte ptr [0xa9a6], al */
    TR(0x15fa7); PUSH(AX); /* 114e:4ac7 push ax */
    TR(0x15fa8); PUSH(BX); /* 114e:4ac8 push bx */
    TR(0x15fa9); PUSH(DX); /* 114e:4ac9 push dx */
    TR(0x15faa); PUSH(SI); /* 114e:4aca push si */
    TR(0x15fab); DH = 0x4; /* 114e:4acb mov dh, 4 */
    TR(0x15fad); DL = 0x25; /* 114e:4acd mov dl, 0x25 */
    TR(0x15faf); SI = 0xa9a6; /* 114e:4acf lea si, [0xa9a6] */
    TR(0x15fb3); BL = 0x3; /* 114e:4ad3 mov bl, 3 */
    TR(0x15fb5); PUSH(0x4ad8); goto L17ec0; /* 114e:4ad5 call 0x17ec0 */
L15fb8:
    TR(0x15fb8); SI = POP(); /* 114e:4ad8 pop si */
    TR(0x15fb9); DX = POP(); /* 114e:4ad9 pop dx */
    TR(0x15fba); BX = POP(); /* 114e:4ada pop bx */
    TR(0x15fbb); AX = POP(); /* 114e:4adb pop ax */
    TR(0x15fbc); PUSH(0x4adf); goto L15fc3; /* 114e:4adc call 0x15fc3 */
L15fbf:
    TR(0x15fbf); PUSH(0x4ae2); goto L15fe8; /* 114e:4adf call 0x15fe8 */
L15fc2:
    TR(0x15fc2); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4ae2 ret  */

/* ---- f_114e_4ae3 */
L15fc3:
    TR(0x15fc3); AX = RW(DS_, 0xa0ae); /* 114e:4ae3 mov ax, word ptr [0xa0ae] */
    TR(0x15fc6); /* 114e:4ae6 cmp ah, 0x30 */
    TR(0x15fc9); if (AH != 0x30) goto L15fcd; /* 114e:4ae9 jne 0x15fcd */
L15fcb:
    TR(0x15fcb); AH = 0x20; /* 114e:4aeb mov ah, 0x20 */
L15fcd:
    TR(0x15fcd); { uint8_t t_ = AL; AL = AH; AH = t_; } /* 114e:4aed xchg al, ah */
    TR(0x15fcf); WW(DS_, 0xa0bc, AX); /* 114e:4aef mov word ptr [0xa0bc], ax */
    TR(0x15fd2); PUSH(AX); /* 114e:4af2 push ax */
    TR(0x15fd3); PUSH(BX); /* 114e:4af3 push bx */
    TR(0x15fd4); PUSH(DX); /* 114e:4af4 push dx */
    TR(0x15fd5); PUSH(SI); /* 114e:4af5 push si */
    TR(0x15fd6); DH = 0x2; /* 114e:4af6 mov dh, 2 */
    TR(0x15fd8); DL = 0xb; /* 114e:4af8 mov dl, 0xb */
    TR(0x15fda); SI = 0xa0bc; /* 114e:4afa lea si, [0xa0bc] */
    TR(0x15fde); BL = 0x3; /* 114e:4afe mov bl, 3 */
    TR(0x15fe0); PUSH(0x4b03); goto L17ec0; /* 114e:4b00 call 0x17ec0 */
L15fe3:
    TR(0x15fe3); SI = POP(); /* 114e:4b03 pop si */
    TR(0x15fe4); DX = POP(); /* 114e:4b04 pop dx */
    TR(0x15fe5); BX = POP(); /* 114e:4b05 pop bx */
    TR(0x15fe6); AX = POP(); /* 114e:4b06 pop ax */
    TR(0x15fe7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4b07 ret  */

/* ---- f_114e_4b08 */
L15fe8:
    TR(0x15fe8); AX = RW(DS_, 0xa0ac); /* 114e:4b08 mov ax, word ptr [0xa0ac] */
    TR(0x15feb); /* 114e:4b0b cmp ah, 0x30 */
    TR(0x15fee); if (AH != 0x30) goto L15ff2; /* 114e:4b0e jne 0x15ff2 */
L15ff0:
    TR(0x15ff0); AH = 0x20; /* 114e:4b10 mov ah, 0x20 */
L15ff2:
    TR(0x15ff2); { uint8_t t_ = AL; AL = AH; AH = t_; } /* 114e:4b12 xchg al, ah */
    TR(0x15ff4); WW(DS_, 0xa0bf, AX); /* 114e:4b14 mov word ptr [0xa0bf], ax */
    TR(0x15ff7); PUSH(AX); /* 114e:4b17 push ax */
    TR(0x15ff8); PUSH(BX); /* 114e:4b18 push bx */
    TR(0x15ff9); PUSH(DX); /* 114e:4b19 push dx */
    TR(0x15ffa); PUSH(SI); /* 114e:4b1a push si */
    TR(0x15ffb); DH = 0x4; /* 114e:4b1b mov dh, 4 */
    TR(0x15ffd); DL = 0xb; /* 114e:4b1d mov dl, 0xb */
    TR(0x15fff); SI = 0xa0bf; /* 114e:4b1f lea si, [0xa0bf] */
    TR(0x16003); BL = 0x3; /* 114e:4b23 mov bl, 3 */
    TR(0x16005); PUSH(0x4b28); goto L17ec0; /* 114e:4b25 call 0x17ec0 */
L16008:
    TR(0x16008); SI = POP(); /* 114e:4b28 pop si */
    TR(0x16009); DX = POP(); /* 114e:4b29 pop dx */
    TR(0x1600a); BX = POP(); /* 114e:4b2a pop bx */
    TR(0x1600b); AX = POP(); /* 114e:4b2b pop ax */
    TR(0x1600c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4b2c ret  */

/* ---- f_114e_4b2d */
L1600d:
    TR(0x1600d); AL = RB(DS_, 0xa1a3); /* 114e:4b2d mov al, byte ptr [0xa1a3] */
    TR(0x16010); /* 114e:4b30 cmp al, 9 */
    TR(0x16012); if (AL <= 0x9) goto L1604b; /* 114e:4b32 jbe 0x1604b */
    TR(0x16014); WB(DS_, 0xa9a6, 0x31); /* 114e:4b34 mov byte ptr [0xa9a6], 0x31 */
    TR(0x16019); AL -= 0xa; /* 114e:4b39 sub al, 0xa */
    TR(0x1601b); PUSH(AX); /* 114e:4b3b push ax */
    TR(0x1601c); PUSH(BX); /* 114e:4b3c push bx */
    TR(0x1601d); PUSH(DX); /* 114e:4b3d push dx */
    TR(0x1601e); PUSH(SI); /* 114e:4b3e push si */
    TR(0x1601f); DH = 0x4; /* 114e:4b3f mov dh, 4 */
    TR(0x16021); DL = 0x16; /* 114e:4b41 mov dl, 0x16 */
    TR(0x16023); SI = 0xa9a6; /* 114e:4b43 lea si, [0xa9a6] */
    TR(0x16027); BL = 0x3; /* 114e:4b47 mov bl, 3 */
    TR(0x16029); PUSH(0x4b4c); goto L17ec0; /* 114e:4b49 call 0x17ec0 */
L1602c:
    TR(0x1602c); SI = POP(); /* 114e:4b4c pop si */
    TR(0x1602d); DX = POP(); /* 114e:4b4d pop dx */
    TR(0x1602e); BX = POP(); /* 114e:4b4e pop bx */
    TR(0x1602f); AX = POP(); /* 114e:4b4f pop ax */
    TR(0x16030); AL += 0x30; /* 114e:4b50 add al, 0x30 */
    TR(0x16032); WB(DS_, 0xa9a6, AL); /* 114e:4b52 mov byte ptr [0xa9a6], al */
    TR(0x16035); PUSH(AX); /* 114e:4b55 push ax */
    TR(0x16036); PUSH(BX); /* 114e:4b56 push bx */
    TR(0x16037); PUSH(DX); /* 114e:4b57 push dx */
    TR(0x16038); PUSH(SI); /* 114e:4b58 push si */
    TR(0x16039); DH = 0x4; /* 114e:4b59 mov dh, 4 */
    TR(0x1603b); DL = 0x17; /* 114e:4b5b mov dl, 0x17 */
    TR(0x1603d); SI = 0xa9a6; /* 114e:4b5d lea si, [0xa9a6] */
    TR(0x16041); BL = 0x3; /* 114e:4b61 mov bl, 3 */
    TR(0x16043); PUSH(0x4b66); goto L17ec0; /* 114e:4b63 call 0x17ec0 */
L16046:
    TR(0x16046); SI = POP(); /* 114e:4b66 pop si */
    TR(0x16047); DX = POP(); /* 114e:4b67 pop dx */
    TR(0x16048); BX = POP(); /* 114e:4b68 pop bx */
    TR(0x16049); AX = POP(); /* 114e:4b69 pop ax */
    TR(0x1604a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4b6a ret  */
L1604b:
    TR(0x1604b); AL += 0x30; /* 114e:4b6b add al, 0x30 */
    TR(0x1604d); WB(DS_, 0xa9a6, AL); /* 114e:4b6d mov byte ptr [0xa9a6], al */
    TR(0x16050); PUSH(AX); /* 114e:4b70 push ax */
    TR(0x16051); PUSH(BX); /* 114e:4b71 push bx */
    TR(0x16052); PUSH(DX); /* 114e:4b72 push dx */
    TR(0x16053); PUSH(SI); /* 114e:4b73 push si */
    TR(0x16054); DH = 0x4; /* 114e:4b74 mov dh, 4 */
    TR(0x16056); DL = 0x16; /* 114e:4b76 mov dl, 0x16 */
    TR(0x16058); SI = 0xa9a6; /* 114e:4b78 lea si, [0xa9a6] */
    TR(0x1605c); BL = 0x3; /* 114e:4b7c mov bl, 3 */
    TR(0x1605e); PUSH(0x4b81); goto L17ec0; /* 114e:4b7e call 0x17ec0 */
L16061:
    TR(0x16061); SI = POP(); /* 114e:4b81 pop si */
    TR(0x16062); DX = POP(); /* 114e:4b82 pop dx */
    TR(0x16063); BX = POP(); /* 114e:4b83 pop bx */
    TR(0x16064); AX = POP(); /* 114e:4b84 pop ax */
    TR(0x16065); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4b85 ret  */

/* ---- f_114e_4b86 */
L16066:
    TR(0x16066); PUSH(DX); /* 114e:4b86 push dx */
    TR(0x16067); DX = AX; /* 114e:4b87 mov dx, ax */
    TR(0x16069); AX = 0; /* 114e:4b89 xor ax, ax */
    TR(0x1606b); { uint16_t a_ = DX, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4b8b cmp dx, 0 */
    TR(0x1606e); if (ZF) goto L160a3; /* 114e:4b8e je 0x160a3 */
L16070:
    TR(0x16070); AL = RB(DS_, 0xabc5); /* 114e:4b90 mov al, byte ptr [0xabc5] */
    TR(0x16073); /* 114e:4b93 cmp al, 0x55 */
    TR(0x16075); if (AL == 0x55) goto L1607f; /* 114e:4b95 je 0x1607f */
L16077:
    TR(0x16077); /* 114e:4b97 cmp al, 0 */
    TR(0x16079); if (AL == 0x0) goto L1607f; /* 114e:4b99 je 0x1607f */
L1607b:
    TR(0x1607b); /* 114e:4b9b cmp al, 0xaa */
    TR(0x1607d); if (AL != 0xaa) goto L16084; /* 114e:4b9d jne 0x16084 */
L1607f:
    TR(0x1607f); AL = 0xb4; /* 114e:4b9f mov al, 0xb4 */
    TR(0x16081); WB(DS_, 0xabc5, AL); /* 114e:4ba1 mov byte ptr [0xabc5], al */
L16084:
    TR(0x16084); AL >>= 1; /* 114e:4ba4 shr al, 1 */
    TR(0x16086); AL ^= RB(DS_, 0xabc5); /* 114e:4ba6 xor al, byte ptr [0xabc5] */
    TR(0x1608a); AL >>= 1; /* 114e:4baa shr al, 1 */
    TR(0x1608c); AL ^= RB(DS_, 0xabc5); /* 114e:4bac xor al, byte ptr [0xabc5] */
    TR(0x16090); AL ^= 0x1; /* 114e:4bb0 xor al, 1 */
    TR(0x16092); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     AL = r_;     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 114e:4bb2 shr al, 1 */
    TR(0x16094); { uint8_t a_ = RB(DS_, 0xabc5); unsigned c_ = CF; CF = a_ & 1; WB(DS_, 0xabc5, (uint8_t)((a_ >> 1) | (c_ << 7))); } /* 114e:4bb4 rcr byte ptr [0xabc5], 1 */
    TR(0x16098); AL = RB(DS_, 0xabc5); /* 114e:4bb8 mov al, byte ptr [0xabc5] */
    TR(0x1609b); AH = 0; /* 114e:4bbb xor ah, ah */
    TR(0x1609d); { uint8_t d_ = DL; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) bb_fault(0x1609d, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 114e:4bbd div dl */
    TR(0x1609f); AL = AH; /* 114e:4bbf mov al, ah */
    TR(0x160a1); AH = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:4bc1 xor ah, ah */
L160a3:
    TR(0x160a3); DX = POP(); /* 114e:4bc3 pop dx */
    TR(0x160a4); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4bc4 ret  */

/* ---- f_114e_4bc5 */
L160a5:
    TR(0x160a5); PUSH(AX); /* 114e:4bc5 push ax */
    TR(0x160a6); AX = RW(CS_, 0x8); /* 114e:4bc6 mov ax, word ptr cs:[8] */
    TR(0x160aa); AX |= RW(CS_, 0xa); /* 114e:4bca or ax, word ptr cs:[0xa] */
    TR(0x160af); if ((uint16_t)AX == 0) goto L160d8; /* 114e:4bcf je 0x160d8 */
L160b1:
    TR(0x160b1); AX = RW(CS_, 0x68c9); /* 114e:4bd1 mov ax, word ptr cs:[0x68c9] */
    TR(0x160b5); /* 114e:4bd5 cmp di, ax */
    TR(0x160b7); if (DI != AX) goto L160f0; /* 114e:4bd7 jne 0x160f0 */
L160b9:
    TR(0x160b9); AX = RW(CS_, 0x68cb); /* 114e:4bd9 mov ax, word ptr cs:[0x68cb] */
    TR(0x160bd); /* 114e:4bdd cmp ax, word ptr cs:[8] */
    TR(0x160c2); if (AX != RW(CS_, 0x8)) goto L160f0; /* 114e:4be2 jne 0x160f0 */
L160c4:
    TR(0x160c4); AX = RW(CS_, 0x68d7); /* 114e:4be4 mov ax, word ptr cs:[0x68d7] */
    TR(0x160c8); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4be8 cmp ax, word ptr cs:[0xa] */
    TR(0x160cd); if (!ZF) goto L160f0; /* 114e:4bed jne 0x160f0 */
L160cf:
    TR(0x160cf); WB(CS_, 0x68e4, 0x1); /* 114e:4bef mov byte ptr cs:[0x68e4], 1 */
    TR(0x160d5); /* 114e:4bf5 nop  */
    TR(0x160d6); AX = POP(); /* 114e:4bf6 pop ax */
    TR(0x160d7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4bf7 ret  */
L160d8:
    TR(0x160d8); { uint8_t a_ = RB(CS_, 0x68e5), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4bf8 test byte ptr cs:[0x68e5], 0xff */
    TR(0x160de); if (ZF) goto L160ee; /* 114e:4bfe je 0x160ee */
    TR(0x160e0); WB(CS_, 0x68e2, 0x1); /* 114e:4c00 mov byte ptr cs:[0x68e2], 1 */
    TR(0x160e6); /* 114e:4c06 nop  */
    TR(0x160e7); WB(CS_, 0x68e4, 0x0); /* 114e:4c07 mov byte ptr cs:[0x68e4], 0 */
    TR(0x160ed); /* 114e:4c0d nop  */
L160ee:
    TR(0x160ee); AX = POP(); /* 114e:4c0e pop ax */
    TR(0x160ef); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4c0f ret  */
L160f0:
    TR(0x160f0); WB(CS_, 0x68e2, 0x1); /* 114e:4c10 mov byte ptr cs:[0x68e2], 1 */
    TR(0x160f6); /* 114e:4c16 nop  */
    TR(0x160f7); WB(CS_, 0x68e3, 0x1); /* 114e:4c17 mov byte ptr cs:[0x68e3], 1 */
    TR(0x160fd); /* 114e:4c1d nop  */
    TR(0x160fe); WB(CS_, 0x68e4, 0x1); /* 114e:4c1e mov byte ptr cs:[0x68e4], 1 */
    TR(0x16104); /* 114e:4c24 nop  */
    TR(0x16105); WW(CS_, 0x68c9, DI); /* 114e:4c25 mov word ptr cs:[0x68c9], di */
    TR(0x1610a); AX = RW(CS_, 0x8); /* 114e:4c2a mov ax, word ptr cs:[8] */
    TR(0x1610e); WW(CS_, 0x68cb, AX); /* 114e:4c2e mov word ptr cs:[0x68cb], ax */
    TR(0x16112); AX = RW(CS_, 0xc); /* 114e:4c32 mov ax, word ptr cs:[0xc] */
    TR(0x16116); WW(CS_, 0x68d3, AX); /* 114e:4c36 mov word ptr cs:[0x68d3], ax */
    TR(0x1611a); AL = RB(CS_, 0xe); /* 114e:4c3a mov al, byte ptr cs:[0xe] */
    TR(0x1611e); WB(CS_, 0x68d5, AL); /* 114e:4c3e mov byte ptr cs:[0x68d5], al */
    TR(0x16122); AL += 0x3; /* 114e:4c42 add al, 3 */
    TR(0x16124); AL >>= 1; /* 114e:4c44 shr al, 1 */
    TR(0x16126); AL >>= 1; /* 114e:4c46 shr al, 1 */
    TR(0x16128); AL++; /* 114e:4c48 inc al */
    TR(0x1612a); AL &= 0xfe; /* 114e:4c4a and al, 0xfe */
    TR(0x1612c); AH = 0; /* 114e:4c4c sub ah, ah */
    TR(0x1612e); AX += RW(CS_, 0x68cb); /* 114e:4c4e add ax, word ptr cs:[0x68cb] */
    TR(0x16133); WW(CS_, 0x68cf, AX); /* 114e:4c53 mov word ptr cs:[0x68cf], ax */
    TR(0x16137); AX = RW(CS_, 0xa); /* 114e:4c57 mov ax, word ptr cs:[0xa] */
    TR(0x1613b); WW(CS_, 0x68d7, AX); /* 114e:4c5b mov word ptr cs:[0x68d7], ax */
    TR(0x1613f); AL = RB(CS_, 0xf); /* 114e:4c5f mov al, byte ptr cs:[0xf] */
    TR(0x16143); WB(CS_, 0x68df, AL); /* 114e:4c63 mov byte ptr cs:[0x68df], al */
    TR(0x16147); AH = 0; /* 114e:4c67 sub ah, ah */
    TR(0x16149); { uint16_t a_ = AX, b_ = RW(CS_, 0x68d7); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:4c69 add ax, word ptr cs:[0x68d7] */
    TR(0x1614e); WW(CS_, 0x68dd, AX); /* 114e:4c6e mov word ptr cs:[0x68dd], ax */
    TR(0x16152); AX = POP(); /* 114e:4c72 pop ax */
    TR(0x16153); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4c73 ret  */

/* ---- f_114e_4c74 */
L16154:
    TR(0x16154); PUSH(AX); /* 114e:4c74 push ax */
    TR(0x16155); AX = RW(CS_, 0x8); /* 114e:4c75 mov ax, word ptr cs:[8] */
    TR(0x16159); AX |= RW(CS_, 0xa); /* 114e:4c79 or ax, word ptr cs:[0xa] */
    TR(0x1615e); if ((uint16_t)AX == 0) goto L16187; /* 114e:4c7e je 0x16187 */
L16160:
    TR(0x16160); AX = RW(CS_, 0x68e8); /* 114e:4c80 mov ax, word ptr cs:[0x68e8] */
    TR(0x16164); /* 114e:4c84 cmp di, ax */
    TR(0x16166); if (DI != AX) goto L1619f; /* 114e:4c86 jne 0x1619f */
L16168:
    TR(0x16168); AX = RW(CS_, 0x68ea); /* 114e:4c88 mov ax, word ptr cs:[0x68ea] */
    TR(0x1616c); /* 114e:4c8c cmp ax, word ptr cs:[8] */
    TR(0x16171); if (AX != RW(CS_, 0x8)) goto L1619f; /* 114e:4c91 jne 0x1619f */
L16173:
    TR(0x16173); AX = RW(CS_, 0x68f6); /* 114e:4c93 mov ax, word ptr cs:[0x68f6] */
    TR(0x16177); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4c97 cmp ax, word ptr cs:[0xa] */
    TR(0x1617c); if (!ZF) goto L1619f; /* 114e:4c9c jne 0x1619f */
L1617e:
    TR(0x1617e); WB(CS_, 0x6903, 0x1); /* 114e:4c9e mov byte ptr cs:[0x6903], 1 */
    TR(0x16184); /* 114e:4ca4 nop  */
    TR(0x16185); AX = POP(); /* 114e:4ca5 pop ax */
    TR(0x16186); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4ca6 ret  */
L16187:
    TR(0x16187); { uint8_t a_ = RB(CS_, 0x6904), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4ca7 test byte ptr cs:[0x6904], 0xff */
    TR(0x1618d); if (ZF) goto L1619d; /* 114e:4cad je 0x1619d */
    TR(0x1618f); WB(CS_, 0x6901, 0x1); /* 114e:4caf mov byte ptr cs:[0x6901], 1 */
    TR(0x16195); /* 114e:4cb5 nop  */
    TR(0x16196); WB(CS_, 0x6903, 0x0); /* 114e:4cb6 mov byte ptr cs:[0x6903], 0 */
    TR(0x1619c); /* 114e:4cbc nop  */
L1619d:
    TR(0x1619d); AX = POP(); /* 114e:4cbd pop ax */
    TR(0x1619e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4cbe ret  */
L1619f:
    TR(0x1619f); WB(CS_, 0x6901, 0x1); /* 114e:4cbf mov byte ptr cs:[0x6901], 1 */
    TR(0x161a5); /* 114e:4cc5 nop  */
    TR(0x161a6); WB(CS_, 0x6902, 0x1); /* 114e:4cc6 mov byte ptr cs:[0x6902], 1 */
    TR(0x161ac); /* 114e:4ccc nop  */
    TR(0x161ad); WB(CS_, 0x6903, 0x1); /* 114e:4ccd mov byte ptr cs:[0x6903], 1 */
    TR(0x161b3); /* 114e:4cd3 nop  */
    TR(0x161b4); WW(CS_, 0x68e8, DI); /* 114e:4cd4 mov word ptr cs:[0x68e8], di */
    TR(0x161b9); AX = RW(CS_, 0x8); /* 114e:4cd9 mov ax, word ptr cs:[8] */
    TR(0x161bd); WW(CS_, 0x68ea, AX); /* 114e:4cdd mov word ptr cs:[0x68ea], ax */
    TR(0x161c1); AX = RW(CS_, 0xc); /* 114e:4ce1 mov ax, word ptr cs:[0xc] */
    TR(0x161c5); WW(CS_, 0x68f2, AX); /* 114e:4ce5 mov word ptr cs:[0x68f2], ax */
    TR(0x161c9); AL = RB(CS_, 0xe); /* 114e:4ce9 mov al, byte ptr cs:[0xe] */
    TR(0x161cd); WB(CS_, 0x68f4, AL); /* 114e:4ced mov byte ptr cs:[0x68f4], al */
    TR(0x161d1); AL += 0x3; /* 114e:4cf1 add al, 3 */
    TR(0x161d3); AL >>= 1; /* 114e:4cf3 shr al, 1 */
    TR(0x161d5); AL >>= 1; /* 114e:4cf5 shr al, 1 */
    TR(0x161d7); AL++; /* 114e:4cf7 inc al */
    TR(0x161d9); AL &= 0xfe; /* 114e:4cf9 and al, 0xfe */
    TR(0x161db); AH = 0; /* 114e:4cfb sub ah, ah */
    TR(0x161dd); AX += RW(CS_, 0x68ea); /* 114e:4cfd add ax, word ptr cs:[0x68ea] */
    TR(0x161e2); WW(CS_, 0x68ee, AX); /* 114e:4d02 mov word ptr cs:[0x68ee], ax */
    TR(0x161e6); AX = RW(CS_, 0xa); /* 114e:4d06 mov ax, word ptr cs:[0xa] */
    TR(0x161ea); WW(CS_, 0x68f6, AX); /* 114e:4d0a mov word ptr cs:[0x68f6], ax */
    TR(0x161ee); AL = RB(CS_, 0xf); /* 114e:4d0e mov al, byte ptr cs:[0xf] */
    TR(0x161f2); WB(CS_, 0x68fe, AL); /* 114e:4d12 mov byte ptr cs:[0x68fe], al */
    TR(0x161f6); AH = 0; /* 114e:4d16 sub ah, ah */
    TR(0x161f8); { uint16_t a_ = AX, b_ = RW(CS_, 0x68f6); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:4d18 add ax, word ptr cs:[0x68f6] */
    TR(0x161fd); WW(CS_, 0x68fc, AX); /* 114e:4d1d mov word ptr cs:[0x68fc], ax */
    TR(0x16201); AX = POP(); /* 114e:4d21 pop ax */
    TR(0x16202); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4d22 ret  */

/* ---- f_114e_4d23 */
L16203:
    TR(0x16203); PUSH(AX); /* 114e:4d23 push ax */
    TR(0x16204); AX = RW(CS_, 0x8); /* 114e:4d24 mov ax, word ptr cs:[8] */
    TR(0x16208); AX |= RW(CS_, 0xa); /* 114e:4d28 or ax, word ptr cs:[0xa] */
    TR(0x1620d); if ((uint16_t)AX == 0) goto L16236; /* 114e:4d2d je 0x16236 */
L1620f:
    TR(0x1620f); AX = RW(CS_, 0x6907); /* 114e:4d2f mov ax, word ptr cs:[0x6907] */
    TR(0x16213); /* 114e:4d33 cmp di, ax */
    TR(0x16215); if (DI != AX) goto L1624e; /* 114e:4d35 jne 0x1624e */
L16217:
    TR(0x16217); AX = RW(CS_, 0x6909); /* 114e:4d37 mov ax, word ptr cs:[0x6909] */
    TR(0x1621b); /* 114e:4d3b cmp ax, word ptr cs:[8] */
    TR(0x16220); if (AX != RW(CS_, 0x8)) goto L1624e; /* 114e:4d40 jne 0x1624e */
L16222:
    TR(0x16222); AX = RW(CS_, 0x6915); /* 114e:4d42 mov ax, word ptr cs:[0x6915] */
    TR(0x16226); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4d46 cmp ax, word ptr cs:[0xa] */
    TR(0x1622b); if (!ZF) goto L1624e; /* 114e:4d4b jne 0x1624e */
L1622d:
    TR(0x1622d); WB(CS_, 0x6922, 0x1); /* 114e:4d4d mov byte ptr cs:[0x6922], 1 */
    TR(0x16233); /* 114e:4d53 nop  */
    TR(0x16234); AX = POP(); /* 114e:4d54 pop ax */
    TR(0x16235); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4d55 ret  */
L16236:
    TR(0x16236); { uint8_t a_ = RB(CS_, 0x6923), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4d56 test byte ptr cs:[0x6923], 0xff */
    TR(0x1623c); if (ZF) goto L1624c; /* 114e:4d5c je 0x1624c */
L1623e:
    TR(0x1623e); WB(CS_, 0x6920, 0x1); /* 114e:4d5e mov byte ptr cs:[0x6920], 1 */
    TR(0x16244); /* 114e:4d64 nop  */
    TR(0x16245); WB(CS_, 0x6922, 0x0); /* 114e:4d65 mov byte ptr cs:[0x6922], 0 */
    TR(0x1624b); /* 114e:4d6b nop  */
L1624c:
    TR(0x1624c); AX = POP(); /* 114e:4d6c pop ax */
    TR(0x1624d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4d6d ret  */
L1624e:
    TR(0x1624e); WB(CS_, 0x6920, 0x1); /* 114e:4d6e mov byte ptr cs:[0x6920], 1 */
    TR(0x16254); /* 114e:4d74 nop  */
    TR(0x16255); WB(CS_, 0x6921, 0x1); /* 114e:4d75 mov byte ptr cs:[0x6921], 1 */
    TR(0x1625b); /* 114e:4d7b nop  */
    TR(0x1625c); WB(CS_, 0x6922, 0x1); /* 114e:4d7c mov byte ptr cs:[0x6922], 1 */
    TR(0x16262); /* 114e:4d82 nop  */
    TR(0x16263); WW(CS_, 0x6907, DI); /* 114e:4d83 mov word ptr cs:[0x6907], di */
    TR(0x16268); AX = RW(CS_, 0x8); /* 114e:4d88 mov ax, word ptr cs:[8] */
    TR(0x1626c); WW(CS_, 0x6909, AX); /* 114e:4d8c mov word ptr cs:[0x6909], ax */
    TR(0x16270); AX = RW(CS_, 0xc); /* 114e:4d90 mov ax, word ptr cs:[0xc] */
    TR(0x16274); WW(CS_, 0x6911, AX); /* 114e:4d94 mov word ptr cs:[0x6911], ax */
    TR(0x16278); AL = RB(CS_, 0xe); /* 114e:4d98 mov al, byte ptr cs:[0xe] */
    TR(0x1627c); WB(CS_, 0x6913, AL); /* 114e:4d9c mov byte ptr cs:[0x6913], al */
    TR(0x16280); AL += 0x3; /* 114e:4da0 add al, 3 */
    TR(0x16282); AL >>= 1; /* 114e:4da2 shr al, 1 */
    TR(0x16284); AL >>= 1; /* 114e:4da4 shr al, 1 */
    TR(0x16286); AL++; /* 114e:4da6 inc al */
    TR(0x16288); AL &= 0xfe; /* 114e:4da8 and al, 0xfe */
    TR(0x1628a); AH = 0; /* 114e:4daa sub ah, ah */
    TR(0x1628c); AX += RW(CS_, 0x6909); /* 114e:4dac add ax, word ptr cs:[0x6909] */
    TR(0x16291); WW(CS_, 0x690d, AX); /* 114e:4db1 mov word ptr cs:[0x690d], ax */
    TR(0x16295); AX = RW(CS_, 0xa); /* 114e:4db5 mov ax, word ptr cs:[0xa] */
    TR(0x16299); WW(CS_, 0x6915, AX); /* 114e:4db9 mov word ptr cs:[0x6915], ax */
    TR(0x1629d); AL = RB(CS_, 0xf); /* 114e:4dbd mov al, byte ptr cs:[0xf] */
    TR(0x162a1); WB(CS_, 0x691d, AL); /* 114e:4dc1 mov byte ptr cs:[0x691d], al */
    TR(0x162a5); AH = 0; /* 114e:4dc5 sub ah, ah */
    TR(0x162a7); { uint16_t a_ = AX, b_ = RW(CS_, 0x6915); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:4dc7 add ax, word ptr cs:[0x6915] */
    TR(0x162ac); WW(CS_, 0x691b, AX); /* 114e:4dcc mov word ptr cs:[0x691b], ax */
    TR(0x162b0); AX = POP(); /* 114e:4dd0 pop ax */
    TR(0x162b1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4dd1 ret  */

/* ---- f_114e_4dd2 */
L162b2:
    TR(0x162b2); PUSH(AX); /* 114e:4dd2 push ax */
    TR(0x162b3); AX = RW(CS_, 0x8); /* 114e:4dd3 mov ax, word ptr cs:[8] */
    TR(0x162b7); AX |= RW(CS_, 0xa); /* 114e:4dd7 or ax, word ptr cs:[0xa] */
    TR(0x162bc); if ((uint16_t)AX == 0) goto L162e5; /* 114e:4ddc je 0x162e5 */
L162be:
    TR(0x162be); AX = RW(CS_, 0x6926); /* 114e:4dde mov ax, word ptr cs:[0x6926] */
    TR(0x162c2); /* 114e:4de2 cmp di, ax */
    TR(0x162c4); if (DI != AX) goto L162fd; /* 114e:4de4 jne 0x162fd */
L162c6:
    TR(0x162c6); AX = RW(CS_, 0x6928); /* 114e:4de6 mov ax, word ptr cs:[0x6928] */
    TR(0x162ca); /* 114e:4dea cmp ax, word ptr cs:[8] */
    TR(0x162cf); if (AX != RW(CS_, 0x8)) goto L162fd; /* 114e:4def jne 0x162fd */
L162d1:
    TR(0x162d1); AX = RW(CS_, 0x6934); /* 114e:4df1 mov ax, word ptr cs:[0x6934] */
    TR(0x162d5); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4df5 cmp ax, word ptr cs:[0xa] */
    TR(0x162da); if (!ZF) goto L162fd; /* 114e:4dfa jne 0x162fd */
L162dc:
    TR(0x162dc); WB(CS_, 0x6941, 0x1); /* 114e:4dfc mov byte ptr cs:[0x6941], 1 */
    TR(0x162e2); /* 114e:4e02 nop  */
    TR(0x162e3); AX = POP(); /* 114e:4e03 pop ax */
    TR(0x162e4); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4e04 ret  */
L162e5:
    TR(0x162e5); { uint8_t a_ = RB(CS_, 0x6942), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4e05 test byte ptr cs:[0x6942], 0xff */
    TR(0x162eb); if (ZF) goto L162fb; /* 114e:4e0b je 0x162fb */
L162ed:
    TR(0x162ed); WB(CS_, 0x693f, 0x1); /* 114e:4e0d mov byte ptr cs:[0x693f], 1 */
    TR(0x162f3); /* 114e:4e13 nop  */
    TR(0x162f4); WB(CS_, 0x6941, 0x0); /* 114e:4e14 mov byte ptr cs:[0x6941], 0 */
    TR(0x162fa); /* 114e:4e1a nop  */
L162fb:
    TR(0x162fb); AX = POP(); /* 114e:4e1b pop ax */
    TR(0x162fc); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4e1c ret  */
L162fd:
    TR(0x162fd); WB(CS_, 0x693f, 0x1); /* 114e:4e1d mov byte ptr cs:[0x693f], 1 */
    TR(0x16303); /* 114e:4e23 nop  */
    TR(0x16304); WB(CS_, 0x6940, 0x1); /* 114e:4e24 mov byte ptr cs:[0x6940], 1 */
    TR(0x1630a); /* 114e:4e2a nop  */
    TR(0x1630b); WB(CS_, 0x6941, 0x1); /* 114e:4e2b mov byte ptr cs:[0x6941], 1 */
    TR(0x16311); /* 114e:4e31 nop  */
    TR(0x16312); WW(CS_, 0x6926, DI); /* 114e:4e32 mov word ptr cs:[0x6926], di */
    TR(0x16317); AX = RW(CS_, 0x8); /* 114e:4e37 mov ax, word ptr cs:[8] */
    TR(0x1631b); WW(CS_, 0x6928, AX); /* 114e:4e3b mov word ptr cs:[0x6928], ax */
    TR(0x1631f); AX = RW(CS_, 0xc); /* 114e:4e3f mov ax, word ptr cs:[0xc] */
    TR(0x16323); WW(CS_, 0x6930, AX); /* 114e:4e43 mov word ptr cs:[0x6930], ax */
    TR(0x16327); AL = RB(CS_, 0xe); /* 114e:4e47 mov al, byte ptr cs:[0xe] */
    TR(0x1632b); WB(CS_, 0x6932, AL); /* 114e:4e4b mov byte ptr cs:[0x6932], al */
    TR(0x1632f); AL += 0x3; /* 114e:4e4f add al, 3 */
    TR(0x16331); AL >>= 1; /* 114e:4e51 shr al, 1 */
    TR(0x16333); AL >>= 1; /* 114e:4e53 shr al, 1 */
    TR(0x16335); AL++; /* 114e:4e55 inc al */
    TR(0x16337); AL &= 0xfe; /* 114e:4e57 and al, 0xfe */
    TR(0x16339); AH = 0; /* 114e:4e59 sub ah, ah */
    TR(0x1633b); AX += RW(CS_, 0x6928); /* 114e:4e5b add ax, word ptr cs:[0x6928] */
    TR(0x16340); WW(CS_, 0x692c, AX); /* 114e:4e60 mov word ptr cs:[0x692c], ax */
    TR(0x16344); AX = RW(CS_, 0xa); /* 114e:4e64 mov ax, word ptr cs:[0xa] */
    TR(0x16348); WW(CS_, 0x6934, AX); /* 114e:4e68 mov word ptr cs:[0x6934], ax */
    TR(0x1634c); AL = RB(CS_, 0xf); /* 114e:4e6c mov al, byte ptr cs:[0xf] */
    TR(0x16350); WB(CS_, 0x693c, AL); /* 114e:4e70 mov byte ptr cs:[0x693c], al */
    TR(0x16354); AH = 0; /* 114e:4e74 sub ah, ah */
    TR(0x16356); { uint16_t a_ = AX, b_ = RW(CS_, 0x6934); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:4e76 add ax, word ptr cs:[0x6934] */
    TR(0x1635b); WW(CS_, 0x693a, AX); /* 114e:4e7b mov word ptr cs:[0x693a], ax */
    TR(0x1635f); AX = POP(); /* 114e:4e7f pop ax */
    TR(0x16360); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4e80 ret  */

/* ---- f_114e_4e81 */
L16361:
    TR(0x16361); PUSH(AX); /* 114e:4e81 push ax */
    TR(0x16362); AX = RW(CS_, 0x8); /* 114e:4e82 mov ax, word ptr cs:[8] */
    TR(0x16366); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 114e:4e86 or ax, word ptr cs:[0xa] */
    TR(0x1636b); if (ZF) goto L1638d; /* 114e:4e8b je 0x1638d */
L1636d:
    TR(0x1636d); AX = RW(CS_, 0x6945); /* 114e:4e8d mov ax, word ptr cs:[0x6945] */
    TR(0x16371); { uint16_t a_ = DI, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4e91 cmp di, ax */
    TR(0x16373); if (!ZF) goto L16396; /* 114e:4e93 jne 0x16396 */
L16375:
    TR(0x16375); AX = RW(CS_, 0x6947); /* 114e:4e95 mov ax, word ptr cs:[0x6947] */
    TR(0x16379); { uint16_t a_ = AX, b_ = RW(CS_, 0x8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4e99 cmp ax, word ptr cs:[8] */
    TR(0x1637e); if (!ZF) goto L16396; /* 114e:4e9e jne 0x16396 */
L16380:
    TR(0x16380); AX = RW(CS_, 0x694f); /* 114e:4ea0 mov ax, word ptr cs:[0x694f] */
    TR(0x16384); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4ea4 cmp ax, word ptr cs:[0xa] */
    TR(0x16389); if (!ZF) goto L16396; /* 114e:4ea9 jne 0x16396 */
L1638b:
    TR(0x1638b); AX = POP(); /* 114e:4eab pop ax */
    TR(0x1638c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4eac ret  */
L1638d:
    TR(0x1638d); WB(CS_, 0x6956, 0x1); /* 114e:4ead mov byte ptr cs:[0x6956], 1 */
    TR(0x16393); /* 114e:4eb3 nop  */
    TR(0x16394); AX = POP(); /* 114e:4eb4 pop ax */
    TR(0x16395); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4eb5 ret  */
L16396:
    TR(0x16396); WB(CS_, 0x6956, 0x1); /* 114e:4eb6 mov byte ptr cs:[0x6956], 1 */
    TR(0x1639c); /* 114e:4ebc nop  */
    TR(0x1639d); WB(CS_, 0x6957, 0x1); /* 114e:4ebd mov byte ptr cs:[0x6957], 1 */
    TR(0x163a3); /* 114e:4ec3 nop  */
    TR(0x163a4); WW(CS_, 0x6945, DI); /* 114e:4ec4 mov word ptr cs:[0x6945], di */
    TR(0x163a9); AX = RW(CS_, 0x6947); /* 114e:4ec9 mov ax, word ptr cs:[0x6947] */
    TR(0x163ad); WW(CS_, 0x6949, AX); /* 114e:4ecd mov word ptr cs:[0x6949], ax */
    TR(0x163b1); AX = RW(CS_, 0x8); /* 114e:4ed1 mov ax, word ptr cs:[8] */
    TR(0x163b5); WW(CS_, 0x6947, AX); /* 114e:4ed5 mov word ptr cs:[0x6947], ax */
    TR(0x163b9); AX = RW(CS_, 0xc); /* 114e:4ed9 mov ax, word ptr cs:[0xc] */
    TR(0x163bd); WW(CS_, 0x694b, AX); /* 114e:4edd mov word ptr cs:[0x694b], ax */
    TR(0x163c1); AL = RB(CS_, 0x694d); /* 114e:4ee1 mov al, byte ptr cs:[0x694d] */
    TR(0x163c5); WB(CS_, 0x694e, AL); /* 114e:4ee5 mov byte ptr cs:[0x694e], al */
    TR(0x163c9); AL = RB(CS_, 0xe); /* 114e:4ee9 mov al, byte ptr cs:[0xe] */
    TR(0x163cd); WB(CS_, 0x694d, AL); /* 114e:4eed mov byte ptr cs:[0x694d], al */
    TR(0x163d1); AX = RW(CS_, 0x694f); /* 114e:4ef1 mov ax, word ptr cs:[0x694f] */
    TR(0x163d5); WW(CS_, 0x6951, AX); /* 114e:4ef5 mov word ptr cs:[0x6951], ax */
    TR(0x163d9); AX = RW(CS_, 0xa); /* 114e:4ef9 mov ax, word ptr cs:[0xa] */
    TR(0x163dd); WW(CS_, 0x694f, AX); /* 114e:4efd mov word ptr cs:[0x694f], ax */
    TR(0x163e1); AL = RB(CS_, 0x6953); /* 114e:4f01 mov al, byte ptr cs:[0x6953] */
    TR(0x163e5); WB(CS_, 0x6954, AL); /* 114e:4f05 mov byte ptr cs:[0x6954], al */
    TR(0x163e9); AL = RB(CS_, 0xf); /* 114e:4f09 mov al, byte ptr cs:[0xf] */
    TR(0x163ed); WB(CS_, 0x6953, AL); /* 114e:4f0d mov byte ptr cs:[0x6953], al */
    TR(0x163f1); AX = POP(); /* 114e:4f11 pop ax */
    TR(0x163f2); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4f12 ret  */

/* ---- f_114e_4f13 */
L163f3:
    TR(0x163f3); PUSH(AX); /* 114e:4f13 push ax */
    TR(0x163f4); AX = RW(CS_, 0x8); /* 114e:4f14 mov ax, word ptr cs:[8] */
    TR(0x163f8); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 114e:4f18 or ax, word ptr cs:[0xa] */
    TR(0x163fd); if (ZF) goto L1641f; /* 114e:4f1d je 0x1641f */
L163ff:
    TR(0x163ff); AX = RW(CS_, 0x6958); /* 114e:4f1f mov ax, word ptr cs:[0x6958] */
    TR(0x16403); { uint16_t a_ = DI, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4f23 cmp di, ax */
    TR(0x16405); if (!ZF) goto L16428; /* 114e:4f25 jne 0x16428 */
L16407:
    TR(0x16407); AX = RW(CS_, 0x695a); /* 114e:4f27 mov ax, word ptr cs:[0x695a] */
    TR(0x1640b); { uint16_t a_ = AX, b_ = RW(CS_, 0x8); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4f2b cmp ax, word ptr cs:[8] */
    TR(0x16410); if (!ZF) goto L16428; /* 114e:4f30 jne 0x16428 */
L16412:
    TR(0x16412); AX = RW(CS_, 0x6962); /* 114e:4f32 mov ax, word ptr cs:[0x6962] */
    TR(0x16416); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4f36 cmp ax, word ptr cs:[0xa] */
    TR(0x1641b); if (!ZF) goto L16428; /* 114e:4f3b jne 0x16428 */
L1641d:
    TR(0x1641d); AX = POP(); /* 114e:4f3d pop ax */
    TR(0x1641e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4f3e ret  */
L1641f:
    TR(0x1641f); WB(CS_, 0x6969, 0x1); /* 114e:4f3f mov byte ptr cs:[0x6969], 1 */
    TR(0x16425); /* 114e:4f45 nop  */
    TR(0x16426); AX = POP(); /* 114e:4f46 pop ax */
    TR(0x16427); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4f47 ret  */
L16428:
    TR(0x16428); WB(CS_, 0x6969, 0x1); /* 114e:4f48 mov byte ptr cs:[0x6969], 1 */
    TR(0x1642e); /* 114e:4f4e nop  */
    TR(0x1642f); WB(CS_, 0x696a, 0x1); /* 114e:4f4f mov byte ptr cs:[0x696a], 1 */
    TR(0x16435); /* 114e:4f55 nop  */
    TR(0x16436); WW(CS_, 0x6958, DI); /* 114e:4f56 mov word ptr cs:[0x6958], di */
    TR(0x1643b); AX = RW(CS_, 0x695a); /* 114e:4f5b mov ax, word ptr cs:[0x695a] */
    TR(0x1643f); WW(CS_, 0x695c, AX); /* 114e:4f5f mov word ptr cs:[0x695c], ax */
    TR(0x16443); AX = RW(CS_, 0x8); /* 114e:4f63 mov ax, word ptr cs:[8] */
    TR(0x16447); WW(CS_, 0x695a, AX); /* 114e:4f67 mov word ptr cs:[0x695a], ax */
    TR(0x1644b); AX = RW(CS_, 0xc); /* 114e:4f6b mov ax, word ptr cs:[0xc] */
    TR(0x1644f); WW(CS_, 0x695e, AX); /* 114e:4f6f mov word ptr cs:[0x695e], ax */
    TR(0x16453); AL = RB(CS_, 0x6960); /* 114e:4f73 mov al, byte ptr cs:[0x6960] */
    TR(0x16457); WB(CS_, 0x6961, AL); /* 114e:4f77 mov byte ptr cs:[0x6961], al */
    TR(0x1645b); AL = RB(CS_, 0xe); /* 114e:4f7b mov al, byte ptr cs:[0xe] */
    TR(0x1645f); WB(CS_, 0x6960, AL); /* 114e:4f7f mov byte ptr cs:[0x6960], al */
    TR(0x16463); AX = RW(CS_, 0x6962); /* 114e:4f83 mov ax, word ptr cs:[0x6962] */
    TR(0x16467); WW(CS_, 0x6964, AX); /* 114e:4f87 mov word ptr cs:[0x6964], ax */
    TR(0x1646b); AX = RW(CS_, 0xa); /* 114e:4f8b mov ax, word ptr cs:[0xa] */
    TR(0x1646f); WW(CS_, 0x6962, AX); /* 114e:4f8f mov word ptr cs:[0x6962], ax */
    TR(0x16473); AL = RB(CS_, 0x6966); /* 114e:4f93 mov al, byte ptr cs:[0x6966] */
    TR(0x16477); WB(CS_, 0x6967, AL); /* 114e:4f97 mov byte ptr cs:[0x6967], al */
    TR(0x1647b); AL = RB(CS_, 0xf); /* 114e:4f9b mov al, byte ptr cs:[0xf] */
    TR(0x1647f); WB(CS_, 0x6966, AL); /* 114e:4f9f mov byte ptr cs:[0x6966], al */
    TR(0x16483); AX = POP(); /* 114e:4fa3 pop ax */
    TR(0x16484); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4fa4 ret  */

/* ---- f_114e_4fa5 */
L16485:
    TR(0x16485); PUSH(AX); /* 114e:4fa5 push ax */
    TR(0x16486); { uint8_t a_ = RB(CS_, 0x69c8), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 114e:4fa6 cmp byte ptr cs:[0x69c8], 1 */
    TR(0x1648c); if (CF) goto L16496; /* 114e:4fac jb 0x16496 */
L1648e:
    TR(0x1648e); if (!CF && !ZF) goto L16493; /* 114e:4fae ja 0x16493 */
L16490:
    TR(0x16490); goto L16544; /* 114e:4fb0 jmp 0x16544 */
L16493:
    TR(0x16493); goto L165f2; /* 114e:4fb3 jmp 0x165f2 */
L16496:
    TR(0x16496); AX = RW(CS_, 0x8); /* 114e:4fb6 mov ax, word ptr cs:[8] */
    TR(0x1649a); AX |= RW(CS_, 0xa); /* 114e:4fba or ax, word ptr cs:[0xa] */
    TR(0x1649f); if ((uint16_t)AX == 0) goto L164c8; /* 114e:4fbf je 0x164c8 */
L164a1:
    TR(0x164a1); AX = RW(CS_, 0x696b); /* 114e:4fc1 mov ax, word ptr cs:[0x696b] */
    TR(0x164a5); /* 114e:4fc5 cmp di, ax */
    TR(0x164a7); if (DI != AX) goto L164e0; /* 114e:4fc7 jne 0x164e0 */
L164a9:
    TR(0x164a9); AX = RW(CS_, 0x6975); /* 114e:4fc9 mov ax, word ptr cs:[0x6975] */
    TR(0x164ad); /* 114e:4fcd cmp ax, word ptr cs:[8] */
    TR(0x164b2); if (AX != RW(CS_, 0x8)) goto L164e0; /* 114e:4fd2 jne 0x164e0 */
L164b4:
    TR(0x164b4); AX = RW(CS_, 0x697d); /* 114e:4fd4 mov ax, word ptr cs:[0x697d] */
    TR(0x164b8); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:4fd8 cmp ax, word ptr cs:[0xa] */
    TR(0x164bd); if (!ZF) goto L164e0; /* 114e:4fdd jne 0x164e0 */
L164bf:
    TR(0x164bf); WB(CS_, 0x6986, 0x1); /* 114e:4fdf mov byte ptr cs:[0x6986], 1 */
    TR(0x164c5); /* 114e:4fe5 nop  */
    TR(0x164c6); AX = POP(); /* 114e:4fe6 pop ax */
    TR(0x164c7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4fe7 ret  */
L164c8:
    TR(0x164c8); { uint8_t a_ = RB(CS_, 0x6987), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:4fe8 test byte ptr cs:[0x6987], 0xff */
    TR(0x164ce); if (ZF) goto L164de; /* 114e:4fee je 0x164de */
L164d0:
    TR(0x164d0); WB(CS_, 0x696d, 0x1); /* 114e:4ff0 mov byte ptr cs:[0x696d], 1 */
    TR(0x164d6); /* 114e:4ff6 nop  */
    TR(0x164d7); WB(CS_, 0x6986, 0x0); /* 114e:4ff7 mov byte ptr cs:[0x6986], 0 */
    TR(0x164dd); /* 114e:4ffd nop  */
L164de:
    TR(0x164de); AX = POP(); /* 114e:4ffe pop ax */
    TR(0x164df); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:4fff ret  */
L164e0:
    TR(0x164e0); WB(CS_, 0x696d, 0x1); /* 114e:5000 mov byte ptr cs:[0x696d], 1 */
    TR(0x164e6); /* 114e:5006 nop  */
    TR(0x164e7); WB(CS_, 0x696e, 0x1); /* 114e:5007 mov byte ptr cs:[0x696e], 1 */
    TR(0x164ed); /* 114e:500d nop  */
    TR(0x164ee); WB(CS_, 0x6986, 0x1); /* 114e:500e mov byte ptr cs:[0x6986], 1 */
    TR(0x164f4); /* 114e:5014 nop  */
    TR(0x164f5); WW(CS_, 0x696b, DI); /* 114e:5015 mov word ptr cs:[0x696b], di */
    TR(0x164fa); AX = RW(CS_, 0x8); /* 114e:501a mov ax, word ptr cs:[8] */
    TR(0x164fe); WW(CS_, 0x6975, AX); /* 114e:501e mov word ptr cs:[0x6975], ax */
    TR(0x16502); AX = RW(CS_, 0xc); /* 114e:5022 mov ax, word ptr cs:[0xc] */
    TR(0x16506); WW(CS_, 0x696f, AX); /* 114e:5026 mov word ptr cs:[0x696f], ax */
    TR(0x1650a); AL = RB(CS_, 0xe); /* 114e:502a mov al, byte ptr cs:[0xe] */
    TR(0x1650e); WB(CS_, 0x6971, AL); /* 114e:502e mov byte ptr cs:[0x6971], al */
    TR(0x16512); AL += 0x3; /* 114e:5032 add al, 3 */
    TR(0x16514); AL >>= 1; /* 114e:5034 shr al, 1 */
    TR(0x16516); AL >>= 1; /* 114e:5036 shr al, 1 */
    TR(0x16518); AL++; /* 114e:5038 inc al */
    TR(0x1651a); AL &= 0xfe; /* 114e:503a and al, 0xfe */
    TR(0x1651c); AH = 0; /* 114e:503c sub ah, ah */
    TR(0x1651e); AX += RW(CS_, 0x6975); /* 114e:503e add ax, word ptr cs:[0x6975] */
    TR(0x16523); WW(CS_, 0x6979, AX); /* 114e:5043 mov word ptr cs:[0x6979], ax */
    TR(0x16527); AX = RW(CS_, 0xa); /* 114e:5047 mov ax, word ptr cs:[0xa] */
    TR(0x1652b); WW(CS_, 0x697d, AX); /* 114e:504b mov word ptr cs:[0x697d], ax */
    TR(0x1652f); AL = RB(CS_, 0xf); /* 114e:504f mov al, byte ptr cs:[0xf] */
    TR(0x16533); WB(CS_, 0x6972, AL); /* 114e:5053 mov byte ptr cs:[0x6972], al */
    TR(0x16537); AH = 0; /* 114e:5057 sub ah, ah */
    TR(0x16539); { uint16_t a_ = AX, b_ = RW(CS_, 0x697d); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:5059 add ax, word ptr cs:[0x697d] */
    TR(0x1653e); WW(CS_, 0x6981, AX); /* 114e:505e mov word ptr cs:[0x6981], ax */
    TR(0x16542); AX = POP(); /* 114e:5062 pop ax */
    TR(0x16543); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5063 ret  */
L16544:
    TR(0x16544); AX = RW(CS_, 0x8); /* 114e:5064 mov ax, word ptr cs:[8] */
    TR(0x16548); AX |= RW(CS_, 0xa); /* 114e:5068 or ax, word ptr cs:[0xa] */
    TR(0x1654d); if ((uint16_t)AX == 0) goto L16576; /* 114e:506d je 0x16576 */
L1654f:
    TR(0x1654f); AX = RW(CS_, 0x69a9); /* 114e:506f mov ax, word ptr cs:[0x69a9] */
    TR(0x16553); /* 114e:5073 cmp di, ax */
    TR(0x16555); if (DI != AX) goto L1658e; /* 114e:5075 jne 0x1658e */
L16557:
    TR(0x16557); AX = RW(CS_, 0x69b3); /* 114e:5077 mov ax, word ptr cs:[0x69b3] */
    TR(0x1655b); /* 114e:507b cmp ax, word ptr cs:[8] */
    TR(0x16560); if (AX != RW(CS_, 0x8)) goto L1658e; /* 114e:5080 jne 0x1658e */
L16562:
    TR(0x16562); AX = RW(CS_, 0x69bb); /* 114e:5082 mov ax, word ptr cs:[0x69bb] */
    TR(0x16566); { uint16_t a_ = AX, b_ = RW(CS_, 0xa); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 114e:5086 cmp ax, word ptr cs:[0xa] */
    TR(0x1656b); if (!ZF) goto L1658e; /* 114e:508b jne 0x1658e */
L1656d:
    TR(0x1656d); WB(CS_, 0x69c4, 0x1); /* 114e:508d mov byte ptr cs:[0x69c4], 1 */
    TR(0x16573); /* 114e:5093 nop  */
    TR(0x16574); AX = POP(); /* 114e:5094 pop ax */
    TR(0x16575); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5095 ret  */
L16576:
    TR(0x16576); { uint8_t a_ = RB(CS_, 0x69c5), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5096 test byte ptr cs:[0x69c5], 0xff */
    TR(0x1657c); if (ZF) goto L1658c; /* 114e:509c je 0x1658c */
L1657e:
    TR(0x1657e); WB(CS_, 0x69ab, 0x1); /* 114e:509e mov byte ptr cs:[0x69ab], 1 */
    TR(0x16584); /* 114e:50a4 nop  */
    TR(0x16585); WB(CS_, 0x69c4, 0x0); /* 114e:50a5 mov byte ptr cs:[0x69c4], 0 */
    TR(0x1658b); /* 114e:50ab nop  */
L1658c:
    TR(0x1658c); AX = POP(); /* 114e:50ac pop ax */
    TR(0x1658d); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:50ad ret  */
L1658e:
    TR(0x1658e); WB(CS_, 0x69ab, 0x1); /* 114e:50ae mov byte ptr cs:[0x69ab], 1 */
    TR(0x16594); /* 114e:50b4 nop  */
    TR(0x16595); WB(CS_, 0x69ac, 0x1); /* 114e:50b5 mov byte ptr cs:[0x69ac], 1 */
    TR(0x1659b); /* 114e:50bb nop  */
    TR(0x1659c); WB(CS_, 0x69c4, 0x1); /* 114e:50bc mov byte ptr cs:[0x69c4], 1 */
    TR(0x165a2); /* 114e:50c2 nop  */
    TR(0x165a3); WW(CS_, 0x69a9, DI); /* 114e:50c3 mov word ptr cs:[0x69a9], di */
    TR(0x165a8); AX = RW(CS_, 0x8); /* 114e:50c8 mov ax, word ptr cs:[8] */
    TR(0x165ac); WW(CS_, 0x69b3, AX); /* 114e:50cc mov word ptr cs:[0x69b3], ax */
    TR(0x165b0); AX = RW(CS_, 0xc); /* 114e:50d0 mov ax, word ptr cs:[0xc] */
    TR(0x165b4); WW(CS_, 0x69ad, AX); /* 114e:50d4 mov word ptr cs:[0x69ad], ax */
    TR(0x165b8); AL = RB(CS_, 0xe); /* 114e:50d8 mov al, byte ptr cs:[0xe] */
    TR(0x165bc); WB(CS_, 0x69af, AL); /* 114e:50dc mov byte ptr cs:[0x69af], al */
    TR(0x165c0); AL += 0x3; /* 114e:50e0 add al, 3 */
    TR(0x165c2); AL >>= 1; /* 114e:50e2 shr al, 1 */
    TR(0x165c4); AL >>= 1; /* 114e:50e4 shr al, 1 */
    TR(0x165c6); AL++; /* 114e:50e6 inc al */
    TR(0x165c8); AL &= 0xfe; /* 114e:50e8 and al, 0xfe */
    TR(0x165ca); AH = 0; /* 114e:50ea sub ah, ah */
    TR(0x165cc); AX += RW(CS_, 0x69b3); /* 114e:50ec add ax, word ptr cs:[0x69b3] */
    TR(0x165d1); WW(CS_, 0x69b7, AX); /* 114e:50f1 mov word ptr cs:[0x69b7], ax */
    TR(0x165d5); AX = RW(CS_, 0xa); /* 114e:50f5 mov ax, word ptr cs:[0xa] */
    TR(0x165d9); WW(CS_, 0x69bb, AX); /* 114e:50f9 mov word ptr cs:[0x69bb], ax */
    TR(0x165dd); AL = RB(CS_, 0xf); /* 114e:50fd mov al, byte ptr cs:[0xf] */
    TR(0x165e1); WB(CS_, 0x69b0, AL); /* 114e:5101 mov byte ptr cs:[0x69b0], al */
    TR(0x165e5); AH = 0; /* 114e:5105 sub ah, ah */
    TR(0x165e7); { uint16_t a_ = AX, b_ = RW(CS_, 0x69bb); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:5107 add ax, word ptr cs:[0x69bb] */
    TR(0x165ec); WW(CS_, 0x69bf, AX); /* 114e:510c mov word ptr cs:[0x69bf], ax */
    TR(0x165f0); AX = POP(); /* 114e:5110 pop ax */
    TR(0x165f1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5111 ret  */
L165f2:
    TR(0x165f2); WB(CS_, 0x698c, 0x1); /* 114e:5112 mov byte ptr cs:[0x698c], 1 */
    TR(0x165f8); /* 114e:5118 nop  */
    TR(0x165f9); WB(CS_, 0x698d, 0x1); /* 114e:5119 mov byte ptr cs:[0x698d], 1 */
    TR(0x165ff); /* 114e:511f nop  */
    TR(0x16600); WB(CS_, 0x69a5, 0x1); /* 114e:5120 mov byte ptr cs:[0x69a5], 1 */
    TR(0x16606); /* 114e:5126 nop  */
    TR(0x16607); WW(CS_, 0x698a, DI); /* 114e:5127 mov word ptr cs:[0x698a], di */
    TR(0x1660c); AX = RW(CS_, 0x8); /* 114e:512c mov ax, word ptr cs:[8] */
    TR(0x16610); WW(CS_, 0x6994, AX); /* 114e:5130 mov word ptr cs:[0x6994], ax */
    TR(0x16614); AX = RW(CS_, 0xc); /* 114e:5134 mov ax, word ptr cs:[0xc] */
    TR(0x16618); WW(CS_, 0x698e, AX); /* 114e:5138 mov word ptr cs:[0x698e], ax */
    TR(0x1661c); AL = RB(CS_, 0xe); /* 114e:513c mov al, byte ptr cs:[0xe] */
    TR(0x16620); WB(CS_, 0x6990, AL); /* 114e:5140 mov byte ptr cs:[0x6990], al */
    TR(0x16624); AL += 0x3; /* 114e:5144 add al, 3 */
    TR(0x16626); AL >>= 1; /* 114e:5146 shr al, 1 */
    TR(0x16628); AL >>= 1; /* 114e:5148 shr al, 1 */
    TR(0x1662a); AL++; /* 114e:514a inc al */
    TR(0x1662c); AL &= 0xfe; /* 114e:514c and al, 0xfe */
    TR(0x1662e); AH = 0; /* 114e:514e sub ah, ah */
    TR(0x16630); AX += RW(CS_, 0x6994); /* 114e:5150 add ax, word ptr cs:[0x6994] */
    TR(0x16635); WW(CS_, 0x6998, AX); /* 114e:5155 mov word ptr cs:[0x6998], ax */
    TR(0x16639); AX = RW(CS_, 0xa); /* 114e:5159 mov ax, word ptr cs:[0xa] */
    TR(0x1663d); WW(CS_, 0x699c, AX); /* 114e:515d mov word ptr cs:[0x699c], ax */
    TR(0x16641); AL = RB(CS_, 0xf); /* 114e:5161 mov al, byte ptr cs:[0xf] */
    TR(0x16645); WB(CS_, 0x6991, AL); /* 114e:5165 mov byte ptr cs:[0x6991], al */
    TR(0x16649); AH = 0; /* 114e:5169 sub ah, ah */
    TR(0x1664b); { uint16_t a_ = AX, b_ = RW(CS_, 0x699c); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 114e:516b add ax, word ptr cs:[0x699c] */
    TR(0x16650); WW(CS_, 0x69a0, AX); /* 114e:5170 mov word ptr cs:[0x69a0], ax */
    TR(0x16654); AX = POP(); /* 114e:5174 pop ax */
    TR(0x16655); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5175 ret  */

/* ---- f_114e_5176 */
L16656:
    TR(0x16656); PUSH(SI); /* 114e:5176 push si */
    TR(0x16657); AX = 0; /* 114e:5177 sub ax, ax */
    TR(0x16659); WB(CS_, 0x68e2, AL); /* 114e:5179 mov byte ptr cs:[0x68e2], al */
    TR(0x1665d); WB(CS_, 0x68e3, AL); /* 114e:517d mov byte ptr cs:[0x68e3], al */
    TR(0x16661); WB(CS_, 0x6901, AL); /* 114e:5181 mov byte ptr cs:[0x6901], al */
    TR(0x16665); WB(CS_, 0x6902, AL); /* 114e:5185 mov byte ptr cs:[0x6902], al */
    TR(0x16669); WB(CS_, 0x6920, AL); /* 114e:5189 mov byte ptr cs:[0x6920], al */
    TR(0x1666d); WB(CS_, 0x6921, AL); /* 114e:518d mov byte ptr cs:[0x6921], al */
    TR(0x16671); WB(CS_, 0x693f, AL); /* 114e:5191 mov byte ptr cs:[0x693f], al */
    TR(0x16675); WB(CS_, 0x6940, AL); /* 114e:5195 mov byte ptr cs:[0x6940], al */
    TR(0x16679); WB(CS_, 0x6956, AL); /* 114e:5199 mov byte ptr cs:[0x6956], al */
    TR(0x1667d); WB(CS_, 0x6957, AL); /* 114e:519d mov byte ptr cs:[0x6957], al */
    TR(0x16681); WB(CS_, 0x6969, AL); /* 114e:51a1 mov byte ptr cs:[0x6969], al */
    TR(0x16685); WB(CS_, 0x696a, AL); /* 114e:51a5 mov byte ptr cs:[0x696a], al */
    TR(0x16689); SI = 0x0; /* 114e:51a9 mov si, 0 */
    TR(0x1668c); PUSH(0x51af); goto L11a36; /* 114e:51ac call 0x11a36 */
L1668f:
    TR(0x1668f); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 114e:51af lahf  */
    TR(0x16690); WB(DS_, 0x9fcf, AH); /* 114e:51b0 mov byte ptr [0x9fcf], ah */
    TR(0x16694); SI = 0x38; /* 114e:51b4 mov si, 0x38 */
    TR(0x16697); PUSH(0x51ba); goto L11a36; /* 114e:51b7 call 0x11a36 */
L1669a:
    TR(0x1669a); AH = (uint8_t)(0x02 | CF | (ZF << 6) | (SF << 7)); /* 114e:51ba lahf  */
    TR(0x1669b); WB(DS_, 0x9fce, AH); /* 114e:51bb mov byte ptr [0x9fce], ah */
    TR(0x1669f); SI = 0x0; /* 114e:51bf mov si, 0 */
    TR(0x166a2); AX = RW(DS_, (uint16_t)(SI + 0x9d72)); /* 114e:51c2 mov ax, word ptr [si - 0x628e] */
    TR(0x166a6); WW(CS_, 0x8, AX); /* 114e:51c6 mov word ptr cs:[8], ax */
    TR(0x166aa); AX = RW(DS_, (uint16_t)(SI + 0x9d74)); /* 114e:51ca mov ax, word ptr [si - 0x628c] */
    TR(0x166ae); WW(CS_, 0xa, AX); /* 114e:51ce mov word ptr cs:[0xa], ax */
    TR(0x166b2); AX = RW(DS_, (uint16_t)(SI + 0x9d78)); /* 114e:51d2 mov ax, word ptr [si - 0x6288] */
    TR(0x166b6); WW(CS_, 0xc, AX); /* 114e:51d6 mov word ptr cs:[0xc], ax */
    TR(0x166ba); DI = RW(DS_, (uint16_t)(SI + 0x9d7b)); /* 114e:51da mov di, word ptr [si - 0x6285] */
    TR(0x166be); DI += 0x4; /* 114e:51de add di, 4 */
    TR(0x166c1); AL = RB(DS_, (uint16_t)(SI + 0x9d76)); /* 114e:51e1 mov al, byte ptr [si - 0x628a] */
    TR(0x166c5); WB(CS_, 0xe, AL); /* 114e:51e5 mov byte ptr cs:[0xe], al */
    TR(0x166c9); AH = RB(DS_, (uint16_t)(SI + 0x9d77)); /* 114e:51e9 mov ah, byte ptr [si - 0x6289] */
    TR(0x166cd); WB(CS_, 0xf, AH); /* 114e:51ed mov byte ptr cs:[0xf], ah */
    TR(0x166d2); /* 114e:51f2 test byte ptr [0x9fcf], 1 */
    TR(0x166d7); if ((uint8_t)(RB(DS_, 0x9fcf) & 0x1) == 0) goto L166e3; /* 114e:51f7 je 0x166e3 */
    TR(0x166d9); AX = 0; /* 114e:51f9 sub ax, ax */
    TR(0x166db); WW(CS_, 0x8, AX); /* 114e:51fb mov word ptr cs:[8], ax */
    TR(0x166df); WW(CS_, 0xa, AX); /* 114e:51ff mov word ptr cs:[0xa], ax */
L166e3:
    TR(0x166e3); PUSH(0x5206); goto L160a5; /* 114e:5203 call 0x160a5 */
L166e6:
    TR(0x166e6); AX = RW(DS_, (uint16_t)(SI + 0x9d6a)); /* 114e:5206 mov ax, word ptr [si - 0x6296] */
    TR(0x166ea); WW(CS_, 0x8, AX); /* 114e:520a mov word ptr cs:[8], ax */
    TR(0x166ee); AX = RW(DS_, (uint16_t)(SI + 0x9d6c)); /* 114e:520e mov ax, word ptr [si - 0x6294] */
    TR(0x166f2); WW(CS_, 0xa, AX); /* 114e:5212 mov word ptr cs:[0xa], ax */
    TR(0x166f6); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:5216 mov ax, word ptr [si - 0x62a4] */
    TR(0x166fa); AL -= RB(DS_, (uint16_t)(SI + 0x9d60)); /* 114e:521a sub al, byte ptr [si - 0x62a0] */
    TR(0x166fe); WW(CS_, 0xc, AX); /* 114e:521e mov word ptr cs:[0xc], ax */
    TR(0x16702); DI = RW(DS_, (uint16_t)(SI + 0x9d54)); /* 114e:5222 mov di, word ptr [si - 0x62ac] */
    TR(0x16706); DI += 0xa; /* 114e:5226 add di, 0xa */
    TR(0x16709); AL = RB(DS_, (uint16_t)(SI + 0x9d6e)); /* 114e:5229 mov al, byte ptr [si - 0x6292] */
    TR(0x1670d); WB(CS_, 0xe, AL); /* 114e:522d mov byte ptr cs:[0xe], al */
    TR(0x16711); AH = RB(DS_, (uint16_t)(SI + 0x9d6f)); /* 114e:5231 mov ah, byte ptr [si - 0x6291] */
    TR(0x16715); WB(CS_, 0xf, AH); /* 114e:5235 mov byte ptr cs:[0xf], ah */
    TR(0x1671a); /* 114e:523a test byte ptr [0x9fcf], 1 */
    TR(0x1671f); if ((uint8_t)(RB(DS_, 0x9fcf) & 0x1) == 0) goto L1672b; /* 114e:523f je 0x1672b */
    TR(0x16721); AX = 0; /* 114e:5241 sub ax, ax */
    TR(0x16723); WW(CS_, 0x8, AX); /* 114e:5243 mov word ptr cs:[8], ax */
    TR(0x16727); WW(CS_, 0xa, AX); /* 114e:5247 mov word ptr cs:[0xa], ax */
L1672b:
    TR(0x1672b); PUSH(0x524e); goto L16154; /* 114e:524b call 0x16154 */
L1672e:
    TR(0x1672e); SI = 0x38; /* 114e:524e mov si, 0x38 */
    TR(0x16731); AX = RW(DS_, (uint16_t)(SI + 0x9d72)); /* 114e:5251 mov ax, word ptr [si - 0x628e] */
    TR(0x16735); WW(CS_, 0x8, AX); /* 114e:5255 mov word ptr cs:[8], ax */
    TR(0x16739); AX = RW(DS_, (uint16_t)(SI + 0x9d74)); /* 114e:5259 mov ax, word ptr [si - 0x628c] */
    TR(0x1673d); WW(CS_, 0xa, AX); /* 114e:525d mov word ptr cs:[0xa], ax */
    TR(0x16741); AX = RW(DS_, (uint16_t)(SI + 0x9d78)); /* 114e:5261 mov ax, word ptr [si - 0x6288] */
    TR(0x16745); WW(CS_, 0xc, AX); /* 114e:5265 mov word ptr cs:[0xc], ax */
    TR(0x16749); DI = RW(DS_, (uint16_t)(SI + 0x9d7b)); /* 114e:5269 mov di, word ptr [si - 0x6285] */
    TR(0x1674d); DI += 0x4; /* 114e:526d add di, 4 */
    TR(0x16750); AL = RB(DS_, (uint16_t)(SI + 0x9d76)); /* 114e:5270 mov al, byte ptr [si - 0x628a] */
    TR(0x16754); WB(CS_, 0xe, AL); /* 114e:5274 mov byte ptr cs:[0xe], al */
    TR(0x16758); AH = RB(DS_, (uint16_t)(SI + 0x9d77)); /* 114e:5278 mov ah, byte ptr [si - 0x6289] */
    TR(0x1675c); WB(CS_, 0xf, AH); /* 114e:527c mov byte ptr cs:[0xf], ah */
    TR(0x16761); /* 114e:5281 test byte ptr [0x9fce], 1 */
    TR(0x16766); if ((uint8_t)(RB(DS_, 0x9fce) & 0x1) == 0) goto L16772; /* 114e:5286 je 0x16772 */
L16768:
    TR(0x16768); AX = 0; /* 114e:5288 sub ax, ax */
    TR(0x1676a); WW(CS_, 0x8, AX); /* 114e:528a mov word ptr cs:[8], ax */
    TR(0x1676e); WW(CS_, 0xa, AX); /* 114e:528e mov word ptr cs:[0xa], ax */
L16772:
    TR(0x16772); PUSH(0x5295); goto L16203; /* 114e:5292 call 0x16203 */
L16775:
    TR(0x16775); AX = RW(DS_, (uint16_t)(SI + 0x9d6a)); /* 114e:5295 mov ax, word ptr [si - 0x6296] */
    TR(0x16779); WW(CS_, 0x8, AX); /* 114e:5299 mov word ptr cs:[8], ax */
    TR(0x1677d); AX = RW(DS_, (uint16_t)(SI + 0x9d6c)); /* 114e:529d mov ax, word ptr [si - 0x6294] */
    TR(0x16781); WW(CS_, 0xa, AX); /* 114e:52a1 mov word ptr cs:[0xa], ax */
    TR(0x16785); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:52a5 mov ax, word ptr [si - 0x62a4] */
    TR(0x16789); AL -= RB(DS_, (uint16_t)(SI + 0x9d60)); /* 114e:52a9 sub al, byte ptr [si - 0x62a0] */
    TR(0x1678d); WW(CS_, 0xc, AX); /* 114e:52ad mov word ptr cs:[0xc], ax */
    TR(0x16791); DI = RW(DS_, (uint16_t)(SI + 0x9d54)); /* 114e:52b1 mov di, word ptr [si - 0x62ac] */
    TR(0x16795); DI += 0xa; /* 114e:52b5 add di, 0xa */
    TR(0x16798); AL = RB(DS_, (uint16_t)(SI + 0x9d6e)); /* 114e:52b8 mov al, byte ptr [si - 0x6292] */
    TR(0x1679c); WB(CS_, 0xe, AL); /* 114e:52bc mov byte ptr cs:[0xe], al */
    TR(0x167a0); AH = RB(DS_, (uint16_t)(SI + 0x9d6f)); /* 114e:52c0 mov ah, byte ptr [si - 0x6291] */
    TR(0x167a4); WB(CS_, 0xf, AH); /* 114e:52c4 mov byte ptr cs:[0xf], ah */
    TR(0x167a9); /* 114e:52c9 test byte ptr [0x9fce], 1 */
    TR(0x167ae); if ((uint8_t)(RB(DS_, 0x9fce) & 0x1) == 0) goto L167ba; /* 114e:52ce je 0x167ba */
L167b0:
    TR(0x167b0); AX = 0; /* 114e:52d0 sub ax, ax */
    TR(0x167b2); WW(CS_, 0x8, AX); /* 114e:52d2 mov word ptr cs:[8], ax */
    TR(0x167b6); WW(CS_, 0xa, AX); /* 114e:52d6 mov word ptr cs:[0xa], ax */
L167ba:
    TR(0x167ba); PUSH(0x52dd); goto L162b2; /* 114e:52da call 0x162b2 */
L167bd:
    TR(0x167bd); /* 114e:52dd cmp word ptr [0xa07c], 1 */
    TR(0x167c2); if (RW(DS_, 0xa07c) == 0x1) goto L167c7; /* 114e:52e2 je 0x167c7 */
L167c4:
    TR(0x167c4); goto L16858; /* 114e:52e4 jmp 0x16858 */
L167c7:
    TR(0x167c7); PUSH(ES_); /* 114e:52e7 push es */
    TR(0x167c8); ES_ = RW(CS_, 0x6); /* 114e:52e8 mov es, word ptr cs:[6] */
    TR(0x167cd); SI = 0xa8; /* 114e:52ed mov si, 0xa8 */
    TR(0x167d0); DI = RW(DS_, (uint16_t)(SI + 0x9d54)); /* 114e:52f0 mov di, word ptr [si - 0x62ac] */
    TR(0x167d4); DX = RW(ES_, DI); /* 114e:52f4 mov dx, word ptr es:[di] */
    TR(0x167d7); BX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:52f7 mov bx, word ptr es:[di + 2] */
    TR(0x167db); PUSH(BX); /* 114e:52fb push bx */
    TR(0x167dc); BH = 0; /* 114e:52fc xor bh, bh */
    TR(0x167de); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:52fe mov ax, word ptr [si - 0x62a4] */
    TR(0x167e2); AX -= BX; /* 114e:5302 sub ax, bx */
    TR(0x167e4); BX = POP(); /* 114e:5304 pop bx */
    TR(0x167e5); WW(CS_, 0xc, AX); /* 114e:5305 mov word ptr cs:[0xc], ax */
    TR(0x167e9); AX >>= 1; /* 114e:5309 shr ax, 1 */
    TR(0x167eb); AX >>= 1; /* 114e:530b shr ax, 1 */
    TR(0x167ed); WW(CS_, 0x8, AX); /* 114e:530d mov word ptr cs:[8], ax */
    TR(0x167f1); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:5311 mov ax, word ptr [si - 0x62a2] */
    TR(0x167f5); PUSH(DX); /* 114e:5315 push dx */
    TR(0x167f6); DL = DH; /* 114e:5316 mov dl, dh */
    TR(0x167f8); DH = 0; /* 114e:5318 xor dh, dh */
    TR(0x167fa); AX -= DX; /* 114e:531a sub ax, dx */
    TR(0x167fc); DX = POP(); /* 114e:531c pop dx */
    TR(0x167fd); WW(CS_, 0xa, AX); /* 114e:531d mov word ptr cs:[0xa], ax */
    TR(0x16801); DI += 0xa; /* 114e:5321 add di, 0xa */
    TR(0x16804); AX = DX; /* 114e:5324 mov ax, dx */
    TR(0x16806); WB(CS_, 0xe, AL); /* 114e:5326 mov byte ptr cs:[0xe], al */
    TR(0x1680a); WB(CS_, 0xf, AH); /* 114e:532a mov byte ptr cs:[0xf], ah */
    TR(0x1680f); PUSH(0x5332); goto L16361; /* 114e:532f call 0x16361 */
L16812:
    TR(0x16812); SI = 0x70; /* 114e:5332 mov si, 0x70 */
    TR(0x16815); DI = RW(DS_, (uint16_t)(SI + 0x9d54)); /* 114e:5335 mov di, word ptr [si - 0x62ac] */
    TR(0x16819); DX = RW(ES_, DI); /* 114e:5339 mov dx, word ptr es:[di] */
    TR(0x1681c); BX = RW(ES_, (uint16_t)(DI + 0x2)); /* 114e:533c mov bx, word ptr es:[di + 2] */
    TR(0x16820); PUSH(BX); /* 114e:5340 push bx */
    TR(0x16821); BH = 0; /* 114e:5341 xor bh, bh */
    TR(0x16823); AX = RW(DS_, (uint16_t)(SI + 0x9d5c)); /* 114e:5343 mov ax, word ptr [si - 0x62a4] */
    TR(0x16827); AX -= BX; /* 114e:5347 sub ax, bx */
    TR(0x16829); BX = POP(); /* 114e:5349 pop bx */
    TR(0x1682a); WW(CS_, 0xc, AX); /* 114e:534a mov word ptr cs:[0xc], ax */
    TR(0x1682e); AX >>= 1; /* 114e:534e shr ax, 1 */
    TR(0x16830); AX >>= 1; /* 114e:5350 shr ax, 1 */
    TR(0x16832); WW(CS_, 0x8, AX); /* 114e:5352 mov word ptr cs:[8], ax */
    TR(0x16836); AX = RW(DS_, (uint16_t)(SI + 0x9d5e)); /* 114e:5356 mov ax, word ptr [si - 0x62a2] */
    TR(0x1683a); PUSH(DX); /* 114e:535a push dx */
    TR(0x1683b); DL = DH; /* 114e:535b mov dl, dh */
    TR(0x1683d); DH = 0; /* 114e:535d xor dh, dh */
    TR(0x1683f); AX -= DX; /* 114e:535f sub ax, dx */
    TR(0x16841); DX = POP(); /* 114e:5361 pop dx */
    TR(0x16842); WW(CS_, 0xa, AX); /* 114e:5362 mov word ptr cs:[0xa], ax */
    TR(0x16846); DI += 0xa; /* 114e:5366 add di, 0xa */
    TR(0x16849); AX = DX; /* 114e:5369 mov ax, dx */
    TR(0x1684b); WB(CS_, 0xe, AL); /* 114e:536b mov byte ptr cs:[0xe], al */
    TR(0x1684f); WB(CS_, 0xf, AH); /* 114e:536f mov byte ptr cs:[0xf], ah */
    TR(0x16854); PUSH(0x5377); goto L163f3; /* 114e:5374 call 0x163f3 */
L16857:
    TR(0x16857); ES_ = POP(); /* 114e:5377 pop es */
L16858:
    TR(0x16858); AL = 0x1; /* 114e:5378 mov al, 1 */
    TR(0x1685a); WB(CS_, 0x68e6, AL); /* 114e:537a mov byte ptr cs:[0x68e6], al */
    TR(0x1685e); WB(CS_, 0x6905, AL); /* 114e:537e mov byte ptr cs:[0x6905], al */
    TR(0x16862); WB(CS_, 0x6924, AL); /* 114e:5382 mov byte ptr cs:[0x6924], al */
    TR(0x16866); WB(CS_, 0x6943, AL); /* 114e:5386 mov byte ptr cs:[0x6943], al */
    TR(0x1686a); WB(CS_, 0x6988, AL); /* 114e:538a mov byte ptr cs:[0x6988], al */
    TR(0x1686e); WB(CS_, 0x69a7, AL); /* 114e:538e mov byte ptr cs:[0x69a7], al */
    TR(0x16872); WB(CS_, 0x69c6, AL); /* 114e:5392 mov byte ptr cs:[0x69c6], al */
    TR(0x16876); WB(CS_, 0x68e7, AL); /* 114e:5396 mov byte ptr cs:[0x68e7], al */
    TR(0x1687a); WB(CS_, 0x6906, AL); /* 114e:539a mov byte ptr cs:[0x6906], al */
    TR(0x1687e); WB(CS_, 0x6925, AL); /* 114e:539e mov byte ptr cs:[0x6925], al */
    TR(0x16882); WB(CS_, 0x6944, AL); /* 114e:53a2 mov byte ptr cs:[0x6944], al */
    TR(0x16886); WB(CS_, 0x6989, AL); /* 114e:53a6 mov byte ptr cs:[0x6989], al */
    TR(0x1688a); WB(CS_, 0x69a8, AL); /* 114e:53aa mov byte ptr cs:[0x69a8], al */
    TR(0x1688e); WB(CS_, 0x69c7, AL); /* 114e:53ae mov byte ptr cs:[0x69c7], al */
    TR(0x16892); AL = RB(CS_, 0x68e2); /* 114e:53b2 mov al, byte ptr cs:[0x68e2] */
    TR(0x16896); AL |= RB(CS_, 0x6901); /* 114e:53b6 or al, byte ptr cs:[0x6901] */
    TR(0x1689b); AL |= RB(CS_, 0x6920); /* 114e:53bb or al, byte ptr cs:[0x6920] */
    TR(0x168a0); AL |= RB(CS_, 0x693f); /* 114e:53c0 or al, byte ptr cs:[0x693f] */
    TR(0x168a5); AL |= RB(CS_, 0x6956); /* 114e:53c5 or al, byte ptr cs:[0x6956] */
    TR(0x168aa); AL |= RB(CS_, 0x6969); /* 114e:53ca or al, byte ptr cs:[0x6969] */
    TR(0x168af); AL |= RB(CS_, 0x696d); /* 114e:53cf or al, byte ptr cs:[0x696d] */
    TR(0x168b4); AL |= RB(CS_, 0x698c); /* 114e:53d4 or al, byte ptr cs:[0x698c] */
    TR(0x168b9); AL |= RB(CS_, 0x69ab); /* 114e:53d9 or al, byte ptr cs:[0x69ab] */
    TR(0x168be); if ((uint8_t)AL != 0) goto L168c3; /* 114e:53de jne 0x168c3 */
    TR(0x168c0); goto L16f9b; /* 114e:53e0 jmp 0x16f9b */
L168c3:
    TR(0x168c3); AL = RB(CS_, 0x68e1); /* 114e:53e3 mov al, byte ptr cs:[0x68e1] */
    TR(0x168c7); AL |= RB(CS_, 0x68e5); /* 114e:53e7 or al, byte ptr cs:[0x68e5] */
    TR(0x168cc); if ((uint8_t)AL == 0) goto L168d6; /* 114e:53ec je 0x168d6 */
L168ce:
    TR(0x168ce); /* 114e:53ee cmp byte ptr cs:[0x68e2], 1 */
    TR(0x168d4); if (RB(CS_, 0x68e2) != 0x1) goto L168d9; /* 114e:53f4 jne 0x168d9 */
L168d6:
    TR(0x168d6); goto L16a79; /* 114e:53f6 jmp 0x16a79 */
L168d9:
    TR(0x168d9); /* 114e:53f9 test byte ptr cs:[0x6900], 0xff */
    TR(0x168df); if ((uint8_t)(RB(CS_, 0x6900) & 0xff) == 0) goto L1692d; /* 114e:53ff je 0x1692d */
L168e1:
    TR(0x168e1); /* 114e:5401 test byte ptr cs:[0x6904], 0xff */
    TR(0x168e7); if ((uint8_t)(RB(CS_, 0x6904) & 0xff) == 0) goto L1692d; /* 114e:5407 je 0x1692d */
L168e9:
    TR(0x168e9); /* 114e:5409 test byte ptr cs:[0x6901], 0xff */
    TR(0x168ef); if ((uint8_t)(RB(CS_, 0x6901) & 0xff) == 0) goto L1692d; /* 114e:540f je 0x1692d */
L168f1:
    TR(0x168f1); /* 114e:5411 test byte ptr cs:[0x6906], 0xff */
    TR(0x168f7); if ((uint8_t)(RB(CS_, 0x6906) & 0xff) != 0) goto L1692d; /* 114e:5417 jne 0x1692d */
    TR(0x168f9); AX = RW(CS_, 0x68cf); /* 114e:5419 mov ax, word ptr cs:[0x68cf] */
    TR(0x168fd); /* 114e:541d cmp ax, word ptr cs:[0x68f0] */
    TR(0x16902); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f0)) goto L1692d; /* 114e:5422 jl 0x1692d */
    TR(0x16904); AX = RW(CS_, 0x68ec); /* 114e:5424 mov ax, word ptr cs:[0x68ec] */
    TR(0x16908); /* 114e:5428 cmp ax, word ptr cs:[0x68cb] */
    TR(0x1690d); if ((int16_t)AX < (int16_t)RW(CS_, 0x68cb)) goto L1692d; /* 114e:542d jl 0x1692d */
    TR(0x1690f); AX = RW(CS_, 0x68dd); /* 114e:542f mov ax, word ptr cs:[0x68dd] */
    TR(0x16913); /* 114e:5433 cmp ax, word ptr cs:[0x68f8] */
    TR(0x16918); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f8)) goto L1692d; /* 114e:5438 jl 0x1692d */
    TR(0x1691a); AX = RW(CS_, 0x68fa); /* 114e:543a mov ax, word ptr cs:[0x68fa] */
    TR(0x1691e); /* 114e:543e cmp ax, word ptr cs:[0x68d7] */
    TR(0x16923); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d7)) goto L1692d; /* 114e:5443 jl 0x1692d */
    TR(0x16925); { uint8_t a_ = RB(CS_, 0x68e7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e7, (uint8_t)(a_ >> n_)); } /* 114e:5445 shr byte ptr cs:[0x68e7], 1 */
    TR(0x1692a); goto L16a79; /* 114e:544a jmp 0x16a79 */
L1692d:
    TR(0x1692d); /* 114e:544d test byte ptr cs:[0x693e], 0xff */
    TR(0x16933); if ((uint8_t)(RB(CS_, 0x693e) & 0xff) == 0) goto L16981; /* 114e:5453 je 0x16981 */
L16935:
    TR(0x16935); /* 114e:5455 test byte ptr cs:[0x6942], 0xff */
    TR(0x1693b); if ((uint8_t)(RB(CS_, 0x6942) & 0xff) == 0) goto L16981; /* 114e:545b je 0x16981 */
L1693d:
    TR(0x1693d); /* 114e:545d test byte ptr cs:[0x693f], 0xff */
    TR(0x16943); if ((uint8_t)(RB(CS_, 0x693f) & 0xff) == 0) goto L16981; /* 114e:5463 je 0x16981 */
L16945:
    TR(0x16945); /* 114e:5465 test byte ptr cs:[0x6944], 0xff */
    TR(0x1694b); if ((uint8_t)(RB(CS_, 0x6944) & 0xff) != 0) goto L16981; /* 114e:546b jne 0x16981 */
    TR(0x1694d); AX = RW(CS_, 0x68cf); /* 114e:546d mov ax, word ptr cs:[0x68cf] */
    TR(0x16951); /* 114e:5471 cmp ax, word ptr cs:[0x692e] */
    TR(0x16956); if ((int16_t)AX < (int16_t)RW(CS_, 0x692e)) goto L16981; /* 114e:5476 jl 0x16981 */
    TR(0x16958); AX = RW(CS_, 0x692a); /* 114e:5478 mov ax, word ptr cs:[0x692a] */
    TR(0x1695c); /* 114e:547c cmp ax, word ptr cs:[0x68cb] */
    TR(0x16961); if ((int16_t)AX < (int16_t)RW(CS_, 0x68cb)) goto L16981; /* 114e:5481 jl 0x16981 */
    TR(0x16963); AX = RW(CS_, 0x68dd); /* 114e:5483 mov ax, word ptr cs:[0x68dd] */
    TR(0x16967); /* 114e:5487 cmp ax, word ptr cs:[0x6936] */
    TR(0x1696c); if ((int16_t)AX < (int16_t)RW(CS_, 0x6936)) goto L16981; /* 114e:548c jl 0x16981 */
    TR(0x1696e); AX = RW(CS_, 0x6938); /* 114e:548e mov ax, word ptr cs:[0x6938] */
    TR(0x16972); /* 114e:5492 cmp ax, word ptr cs:[0x68d7] */
    TR(0x16977); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d7)) goto L16981; /* 114e:5497 jl 0x16981 */
    TR(0x16979); { uint8_t a_ = RB(CS_, 0x68e7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e7, (uint8_t)(a_ >> n_)); } /* 114e:5499 shr byte ptr cs:[0x68e7], 1 */
    TR(0x1697e); goto L16a79; /* 114e:549e jmp 0x16a79 */
L16981:
    TR(0x16981); /* 114e:54a1 test byte ptr cs:[0x691f], 0xff */
    TR(0x16987); if ((uint8_t)(RB(CS_, 0x691f) & 0xff) == 0) goto L169d5; /* 114e:54a7 je 0x169d5 */
L16989:
    TR(0x16989); /* 114e:54a9 test byte ptr cs:[0x6923], 0xff */
    TR(0x1698f); if ((uint8_t)(RB(CS_, 0x6923) & 0xff) == 0) goto L169d5; /* 114e:54af je 0x169d5 */
L16991:
    TR(0x16991); /* 114e:54b1 test byte ptr cs:[0x6920], 0xff */
    TR(0x16997); if ((uint8_t)(RB(CS_, 0x6920) & 0xff) == 0) goto L169d5; /* 114e:54b7 je 0x169d5 */
L16999:
    TR(0x16999); /* 114e:54b9 test byte ptr cs:[0x6925], 0xff */
    TR(0x1699f); if ((uint8_t)(RB(CS_, 0x6925) & 0xff) != 0) goto L169d5; /* 114e:54bf jne 0x169d5 */
    TR(0x169a1); AX = RW(CS_, 0x68cf); /* 114e:54c1 mov ax, word ptr cs:[0x68cf] */
    TR(0x169a5); /* 114e:54c5 cmp ax, word ptr cs:[0x690f] */
    TR(0x169aa); if ((int16_t)AX < (int16_t)RW(CS_, 0x690f)) goto L169d5; /* 114e:54ca jl 0x169d5 */
    TR(0x169ac); AX = RW(CS_, 0x690b); /* 114e:54cc mov ax, word ptr cs:[0x690b] */
    TR(0x169b0); /* 114e:54d0 cmp ax, word ptr cs:[0x68cb] */
    TR(0x169b5); if ((int16_t)AX < (int16_t)RW(CS_, 0x68cb)) goto L169d5; /* 114e:54d5 jl 0x169d5 */
    TR(0x169b7); AX = RW(CS_, 0x68dd); /* 114e:54d7 mov ax, word ptr cs:[0x68dd] */
    TR(0x169bb); /* 114e:54db cmp ax, word ptr cs:[0x6917] */
    TR(0x169c0); if ((int16_t)AX < (int16_t)RW(CS_, 0x6917)) goto L169d5; /* 114e:54e0 jl 0x169d5 */
    TR(0x169c2); AX = RW(CS_, 0x6919); /* 114e:54e2 mov ax, word ptr cs:[0x6919] */
    TR(0x169c6); /* 114e:54e6 cmp ax, word ptr cs:[0x68d7] */
    TR(0x169cb); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d7)) goto L169d5; /* 114e:54eb jl 0x169d5 */
    TR(0x169cd); { uint8_t a_ = RB(CS_, 0x68e7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e7, (uint8_t)(a_ >> n_)); } /* 114e:54ed shr byte ptr cs:[0x68e7], 1 */
    TR(0x169d2); goto L16a79; /* 114e:54f2 jmp 0x16a79 */
L169d5:
    TR(0x169d5); /* 114e:54f5 test byte ptr cs:[0x69c3], 0xff */
    TR(0x169db); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L16a28; /* 114e:54fb je 0x16a28 */
L169dd:
    TR(0x169dd); /* 114e:54fd test byte ptr cs:[0x69c5], 0xff */
    TR(0x169e3); if ((uint8_t)(RB(CS_, 0x69c5) & 0xff) == 0) goto L16a28; /* 114e:5503 je 0x16a28 */
L169e5:
    TR(0x169e5); /* 114e:5505 test byte ptr cs:[0x69ab], 0xff */
    TR(0x169eb); if ((uint8_t)(RB(CS_, 0x69ab) & 0xff) == 0) goto L16a28; /* 114e:550b je 0x16a28 */
L169ed:
    TR(0x169ed); /* 114e:550d test byte ptr cs:[0x69c7], 0xff */
    TR(0x169f3); if ((uint8_t)(RB(CS_, 0x69c7) & 0xff) != 0) goto L16a28; /* 114e:5513 jne 0x16a28 */
    TR(0x169f5); AX = RW(CS_, 0x68cf); /* 114e:5515 mov ax, word ptr cs:[0x68cf] */
    TR(0x169f9); /* 114e:5519 cmp ax, word ptr cs:[0x69b5] */
    TR(0x169fe); if ((int16_t)AX < (int16_t)RW(CS_, 0x69b5)) goto L16a28; /* 114e:551e jl 0x16a28 */
    TR(0x16a00); AX = RW(CS_, 0x69b9); /* 114e:5520 mov ax, word ptr cs:[0x69b9] */
    TR(0x16a04); /* 114e:5524 cmp ax, word ptr cs:[0x68cb] */
    TR(0x16a09); if ((int16_t)AX < (int16_t)RW(CS_, 0x68cb)) goto L16a28; /* 114e:5529 jl 0x16a28 */
    TR(0x16a0b); AX = RW(CS_, 0x68dd); /* 114e:552b mov ax, word ptr cs:[0x68dd] */
    TR(0x16a0f); /* 114e:552f cmp ax, word ptr cs:[0x69bd] */
    TR(0x16a14); if ((int16_t)AX < (int16_t)RW(CS_, 0x69bd)) goto L16a28; /* 114e:5534 jl 0x16a28 */
    TR(0x16a16); AX = RW(CS_, 0x69c1); /* 114e:5536 mov ax, word ptr cs:[0x69c1] */
    TR(0x16a1a); /* 114e:553a cmp ax, word ptr cs:[0x68d7] */
    TR(0x16a1f); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d7)) goto L16a28; /* 114e:553f jl 0x16a28 */
    TR(0x16a21); { uint8_t a_ = RB(CS_, 0x68e7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e7, (uint8_t)(a_ >> n_)); } /* 114e:5541 shr byte ptr cs:[0x68e7], 1 */
    TR(0x16a26); goto L16a79; /* 114e:5546 jmp 0x16a79 */
L16a28:
    TR(0x16a28); /* 114e:5548 test byte ptr cs:[0x6985], 0xff */
    TR(0x16a2e); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L16a79; /* 114e:554e je 0x16a79 */
L16a30:
    TR(0x16a30); /* 114e:5550 test byte ptr cs:[0x6987], 0xff */
    TR(0x16a36); if ((uint8_t)(RB(CS_, 0x6987) & 0xff) == 0) goto L16a79; /* 114e:5556 je 0x16a79 */
L16a38:
    TR(0x16a38); /* 114e:5558 test byte ptr cs:[0x696d], 0xff */
    TR(0x16a3e); if ((uint8_t)(RB(CS_, 0x696d) & 0xff) == 0) goto L16a79; /* 114e:555e je 0x16a79 */
L16a40:
    TR(0x16a40); /* 114e:5560 test byte ptr cs:[0x6989], 0xff */
    TR(0x16a46); if ((uint8_t)(RB(CS_, 0x6989) & 0xff) != 0) goto L16a79; /* 114e:5566 jne 0x16a79 */
    TR(0x16a48); AX = RW(CS_, 0x68cf); /* 114e:5568 mov ax, word ptr cs:[0x68cf] */
    TR(0x16a4c); /* 114e:556c cmp ax, word ptr cs:[0x6977] */
    TR(0x16a51); if ((int16_t)AX < (int16_t)RW(CS_, 0x6977)) goto L16a79; /* 114e:5571 jl 0x16a79 */
    TR(0x16a53); AX = RW(CS_, 0x697b); /* 114e:5573 mov ax, word ptr cs:[0x697b] */
    TR(0x16a57); /* 114e:5577 cmp ax, word ptr cs:[0x68cb] */
    TR(0x16a5c); if ((int16_t)AX < (int16_t)RW(CS_, 0x68cb)) goto L16a79; /* 114e:557c jl 0x16a79 */
    TR(0x16a5e); AX = RW(CS_, 0x68dd); /* 114e:557e mov ax, word ptr cs:[0x68dd] */
    TR(0x16a62); /* 114e:5582 cmp ax, word ptr cs:[0x697f] */
    TR(0x16a67); if ((int16_t)AX < (int16_t)RW(CS_, 0x697f)) goto L16a79; /* 114e:5587 jl 0x16a79 */
    TR(0x16a69); AX = RW(CS_, 0x6983); /* 114e:5589 mov ax, word ptr cs:[0x6983] */
    TR(0x16a6d); /* 114e:558d cmp ax, word ptr cs:[0x68d7] */
    TR(0x16a72); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d7)) goto L16a79; /* 114e:5592 jl 0x16a79 */
    TR(0x16a74); { uint8_t a_ = RB(CS_, 0x68e7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e7, (uint8_t)(a_ >> n_)); } /* 114e:5594 shr byte ptr cs:[0x68e7], 1 */
L16a79:
    TR(0x16a79); AL = RB(CS_, 0x6900); /* 114e:5599 mov al, byte ptr cs:[0x6900] */
    TR(0x16a7d); AL |= RB(CS_, 0x6904); /* 114e:559d or al, byte ptr cs:[0x6904] */
    TR(0x16a82); if ((uint8_t)AL == 0) goto L16a8c; /* 114e:55a2 je 0x16a8c */
L16a84:
    TR(0x16a84); /* 114e:55a4 cmp byte ptr cs:[0x6901], 1 */
    TR(0x16a8a); if (RB(CS_, 0x6901) != 0x1) goto L16a8f; /* 114e:55aa jne 0x16a8f */
L16a8c:
    TR(0x16a8c); goto L16c2f; /* 114e:55ac jmp 0x16c2f */
L16a8f:
    TR(0x16a8f); /* 114e:55af test byte ptr cs:[0x68e1], 0xff */
    TR(0x16a95); if ((uint8_t)(RB(CS_, 0x68e1) & 0xff) == 0) goto L16ae3; /* 114e:55b5 je 0x16ae3 */
L16a97:
    TR(0x16a97); /* 114e:55b7 test byte ptr cs:[0x68e5], 0xff */
    TR(0x16a9d); if ((uint8_t)(RB(CS_, 0x68e5) & 0xff) == 0) goto L16ae3; /* 114e:55bd je 0x16ae3 */
L16a9f:
    TR(0x16a9f); /* 114e:55bf test byte ptr cs:[0x68e2], 0xff */
    TR(0x16aa5); if ((uint8_t)(RB(CS_, 0x68e2) & 0xff) == 0) goto L16ae3; /* 114e:55c5 je 0x16ae3 */
    TR(0x16aa7); /* 114e:55c7 test byte ptr cs:[0x68e7], 0xff */
    TR(0x16aad); if ((uint8_t)(RB(CS_, 0x68e7) & 0xff) != 0) goto L16ae3; /* 114e:55cd jne 0x16ae3 */
    TR(0x16aaf); AX = RW(CS_, 0x68ee); /* 114e:55cf mov ax, word ptr cs:[0x68ee] */
    TR(0x16ab3); /* 114e:55d3 cmp ax, word ptr cs:[0x68d1] */
    TR(0x16ab8); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d1)) goto L16ae3; /* 114e:55d8 jl 0x16ae3 */
    TR(0x16aba); AX = RW(CS_, 0x68cd); /* 114e:55da mov ax, word ptr cs:[0x68cd] */
    TR(0x16abe); /* 114e:55de cmp ax, word ptr cs:[0x68ea] */
    TR(0x16ac3); if ((int16_t)AX < (int16_t)RW(CS_, 0x68ea)) goto L16ae3; /* 114e:55e3 jl 0x16ae3 */
    TR(0x16ac5); AX = RW(CS_, 0x68fc); /* 114e:55e5 mov ax, word ptr cs:[0x68fc] */
    TR(0x16ac9); /* 114e:55e9 cmp ax, word ptr cs:[0x68d9] */
    TR(0x16ace); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d9)) goto L16ae3; /* 114e:55ee jl 0x16ae3 */
    TR(0x16ad0); AX = RW(CS_, 0x68db); /* 114e:55f0 mov ax, word ptr cs:[0x68db] */
    TR(0x16ad4); /* 114e:55f4 cmp ax, word ptr cs:[0x68f6] */
    TR(0x16ad9); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f6)) goto L16ae3; /* 114e:55f9 jl 0x16ae3 */
    TR(0x16adb); { uint8_t a_ = RB(CS_, 0x6906); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6906, (uint8_t)(a_ >> n_)); } /* 114e:55fb shr byte ptr cs:[0x6906], 1 */
    TR(0x16ae0); goto L16c2f; /* 114e:5600 jmp 0x16c2f */
L16ae3:
    TR(0x16ae3); /* 114e:5603 test byte ptr cs:[0x693e], 0xff */
    TR(0x16ae9); if ((uint8_t)(RB(CS_, 0x693e) & 0xff) == 0) goto L16b37; /* 114e:5609 je 0x16b37 */
L16aeb:
    TR(0x16aeb); /* 114e:560b test byte ptr cs:[0x6942], 0xff */
    TR(0x16af1); if ((uint8_t)(RB(CS_, 0x6942) & 0xff) == 0) goto L16b37; /* 114e:5611 je 0x16b37 */
L16af3:
    TR(0x16af3); /* 114e:5613 test byte ptr cs:[0x693f], 0xff */
    TR(0x16af9); if ((uint8_t)(RB(CS_, 0x693f) & 0xff) == 0) goto L16b37; /* 114e:5619 je 0x16b37 */
L16afb:
    TR(0x16afb); /* 114e:561b test byte ptr cs:[0x6944], 0xff */
    TR(0x16b01); if ((uint8_t)(RB(CS_, 0x6944) & 0xff) != 0) goto L16b37; /* 114e:5621 jne 0x16b37 */
    TR(0x16b03); AX = RW(CS_, 0x68ee); /* 114e:5623 mov ax, word ptr cs:[0x68ee] */
    TR(0x16b07); /* 114e:5627 cmp ax, word ptr cs:[0x692e] */
    TR(0x16b0c); if ((int16_t)AX < (int16_t)RW(CS_, 0x692e)) goto L16b37; /* 114e:562c jl 0x16b37 */
    TR(0x16b0e); AX = RW(CS_, 0x692a); /* 114e:562e mov ax, word ptr cs:[0x692a] */
    TR(0x16b12); /* 114e:5632 cmp ax, word ptr cs:[0x68ea] */
    TR(0x16b17); if ((int16_t)AX < (int16_t)RW(CS_, 0x68ea)) goto L16b37; /* 114e:5637 jl 0x16b37 */
    TR(0x16b19); AX = RW(CS_, 0x68fc); /* 114e:5639 mov ax, word ptr cs:[0x68fc] */
    TR(0x16b1d); /* 114e:563d cmp ax, word ptr cs:[0x6936] */
    TR(0x16b22); if ((int16_t)AX < (int16_t)RW(CS_, 0x6936)) goto L16b37; /* 114e:5642 jl 0x16b37 */
    TR(0x16b24); AX = RW(CS_, 0x6938); /* 114e:5644 mov ax, word ptr cs:[0x6938] */
    TR(0x16b28); /* 114e:5648 cmp ax, word ptr cs:[0x68f6] */
    TR(0x16b2d); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f6)) goto L16b37; /* 114e:564d jl 0x16b37 */
    TR(0x16b2f); { uint8_t a_ = RB(CS_, 0x6906); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6906, (uint8_t)(a_ >> n_)); } /* 114e:564f shr byte ptr cs:[0x6906], 1 */
    TR(0x16b34); goto L16c2f; /* 114e:5654 jmp 0x16c2f */
L16b37:
    TR(0x16b37); /* 114e:5657 test byte ptr cs:[0x691f], 0xff */
    TR(0x16b3d); if ((uint8_t)(RB(CS_, 0x691f) & 0xff) == 0) goto L16b8b; /* 114e:565d je 0x16b8b */
L16b3f:
    TR(0x16b3f); /* 114e:565f test byte ptr cs:[0x6923], 0xff */
    TR(0x16b45); if ((uint8_t)(RB(CS_, 0x6923) & 0xff) == 0) goto L16b8b; /* 114e:5665 je 0x16b8b */
L16b47:
    TR(0x16b47); /* 114e:5667 test byte ptr cs:[0x6920], 0xff */
    TR(0x16b4d); if ((uint8_t)(RB(CS_, 0x6920) & 0xff) == 0) goto L16b8b; /* 114e:566d je 0x16b8b */
L16b4f:
    TR(0x16b4f); /* 114e:566f test byte ptr cs:[0x6925], 0xff */
    TR(0x16b55); if ((uint8_t)(RB(CS_, 0x6925) & 0xff) != 0) goto L16b8b; /* 114e:5675 jne 0x16b8b */
    TR(0x16b57); AX = RW(CS_, 0x68ee); /* 114e:5677 mov ax, word ptr cs:[0x68ee] */
    TR(0x16b5b); /* 114e:567b cmp ax, word ptr cs:[0x690f] */
    TR(0x16b60); if ((int16_t)AX < (int16_t)RW(CS_, 0x690f)) goto L16b8b; /* 114e:5680 jl 0x16b8b */
    TR(0x16b62); AX = RW(CS_, 0x690b); /* 114e:5682 mov ax, word ptr cs:[0x690b] */
    TR(0x16b66); /* 114e:5686 cmp ax, word ptr cs:[0x68ea] */
    TR(0x16b6b); if ((int16_t)AX < (int16_t)RW(CS_, 0x68ea)) goto L16b8b; /* 114e:568b jl 0x16b8b */
    TR(0x16b6d); AX = RW(CS_, 0x68fc); /* 114e:568d mov ax, word ptr cs:[0x68fc] */
    TR(0x16b71); /* 114e:5691 cmp ax, word ptr cs:[0x6917] */
    TR(0x16b76); if ((int16_t)AX < (int16_t)RW(CS_, 0x6917)) goto L16b8b; /* 114e:5696 jl 0x16b8b */
    TR(0x16b78); AX = RW(CS_, 0x6919); /* 114e:5698 mov ax, word ptr cs:[0x6919] */
    TR(0x16b7c); /* 114e:569c cmp ax, word ptr cs:[0x68f6] */
    TR(0x16b81); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f6)) goto L16b8b; /* 114e:56a1 jl 0x16b8b */
    TR(0x16b83); { uint8_t a_ = RB(CS_, 0x6906); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6906, (uint8_t)(a_ >> n_)); } /* 114e:56a3 shr byte ptr cs:[0x6906], 1 */
    TR(0x16b88); goto L16c2f; /* 114e:56a8 jmp 0x16c2f */
L16b8b:
    TR(0x16b8b); /* 114e:56ab test byte ptr cs:[0x69c3], 0xff */
    TR(0x16b91); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L16bde; /* 114e:56b1 je 0x16bde */
L16b93:
    TR(0x16b93); /* 114e:56b3 test byte ptr cs:[0x69c5], 0xff */
    TR(0x16b99); if ((uint8_t)(RB(CS_, 0x69c5) & 0xff) == 0) goto L16bde; /* 114e:56b9 je 0x16bde */
L16b9b:
    TR(0x16b9b); /* 114e:56bb test byte ptr cs:[0x69ab], 0xff */
    TR(0x16ba1); if ((uint8_t)(RB(CS_, 0x69ab) & 0xff) == 0) goto L16bde; /* 114e:56c1 je 0x16bde */
L16ba3:
    TR(0x16ba3); /* 114e:56c3 test byte ptr cs:[0x69c7], 0xff */
    TR(0x16ba9); if ((uint8_t)(RB(CS_, 0x69c7) & 0xff) != 0) goto L16bde; /* 114e:56c9 jne 0x16bde */
    TR(0x16bab); AX = RW(CS_, 0x68ee); /* 114e:56cb mov ax, word ptr cs:[0x68ee] */
    TR(0x16baf); /* 114e:56cf cmp ax, word ptr cs:[0x69b5] */
    TR(0x16bb4); if ((int16_t)AX < (int16_t)RW(CS_, 0x69b5)) goto L16bde; /* 114e:56d4 jl 0x16bde */
    TR(0x16bb6); AX = RW(CS_, 0x69b9); /* 114e:56d6 mov ax, word ptr cs:[0x69b9] */
    TR(0x16bba); /* 114e:56da cmp ax, word ptr cs:[0x68ea] */
    TR(0x16bbf); if ((int16_t)AX < (int16_t)RW(CS_, 0x68ea)) goto L16bde; /* 114e:56df jl 0x16bde */
    TR(0x16bc1); AX = RW(CS_, 0x68fc); /* 114e:56e1 mov ax, word ptr cs:[0x68fc] */
    TR(0x16bc5); /* 114e:56e5 cmp ax, word ptr cs:[0x69bd] */
    TR(0x16bca); if ((int16_t)AX < (int16_t)RW(CS_, 0x69bd)) goto L16bde; /* 114e:56ea jl 0x16bde */
    TR(0x16bcc); AX = RW(CS_, 0x69c1); /* 114e:56ec mov ax, word ptr cs:[0x69c1] */
    TR(0x16bd0); /* 114e:56f0 cmp ax, word ptr cs:[0x68f6] */
    TR(0x16bd5); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f6)) goto L16bde; /* 114e:56f5 jl 0x16bde */
    TR(0x16bd7); { uint8_t a_ = RB(CS_, 0x6906); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6906, (uint8_t)(a_ >> n_)); } /* 114e:56f7 shr byte ptr cs:[0x6906], 1 */
    TR(0x16bdc); goto L16c2f; /* 114e:56fc jmp 0x16c2f */
L16bde:
    TR(0x16bde); /* 114e:56fe test byte ptr cs:[0x6985], 0xff */
    TR(0x16be4); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L16c2f; /* 114e:5704 je 0x16c2f */
L16be6:
    TR(0x16be6); /* 114e:5706 test byte ptr cs:[0x6987], 0xff */
    TR(0x16bec); if ((uint8_t)(RB(CS_, 0x6987) & 0xff) == 0) goto L16c2f; /* 114e:570c je 0x16c2f */
L16bee:
    TR(0x16bee); /* 114e:570e test byte ptr cs:[0x696d], 0xff */
    TR(0x16bf4); if ((uint8_t)(RB(CS_, 0x696d) & 0xff) == 0) goto L16c2f; /* 114e:5714 je 0x16c2f */
L16bf6:
    TR(0x16bf6); /* 114e:5716 test byte ptr cs:[0x6989], 0xff */
    TR(0x16bfc); if ((uint8_t)(RB(CS_, 0x6989) & 0xff) != 0) goto L16c2f; /* 114e:571c jne 0x16c2f */
    TR(0x16bfe); AX = RW(CS_, 0x68ee); /* 114e:571e mov ax, word ptr cs:[0x68ee] */
    TR(0x16c02); /* 114e:5722 cmp ax, word ptr cs:[0x6977] */
    TR(0x16c07); if ((int16_t)AX < (int16_t)RW(CS_, 0x6977)) goto L16c2f; /* 114e:5727 jl 0x16c2f */
    TR(0x16c09); AX = RW(CS_, 0x697b); /* 114e:5729 mov ax, word ptr cs:[0x697b] */
    TR(0x16c0d); /* 114e:572d cmp ax, word ptr cs:[0x68ea] */
    TR(0x16c12); if ((int16_t)AX < (int16_t)RW(CS_, 0x68ea)) goto L16c2f; /* 114e:5732 jl 0x16c2f */
    TR(0x16c14); AX = RW(CS_, 0x68fc); /* 114e:5734 mov ax, word ptr cs:[0x68fc] */
    TR(0x16c18); /* 114e:5738 cmp ax, word ptr cs:[0x697f] */
    TR(0x16c1d); if ((int16_t)AX < (int16_t)RW(CS_, 0x697f)) goto L16c2f; /* 114e:573d jl 0x16c2f */
    TR(0x16c1f); AX = RW(CS_, 0x6983); /* 114e:573f mov ax, word ptr cs:[0x6983] */
    TR(0x16c23); /* 114e:5743 cmp ax, word ptr cs:[0x68f6] */
    TR(0x16c28); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f6)) goto L16c2f; /* 114e:5748 jl 0x16c2f */
    TR(0x16c2a); { uint8_t a_ = RB(CS_, 0x6906); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6906, (uint8_t)(a_ >> n_)); } /* 114e:574a shr byte ptr cs:[0x6906], 1 */
L16c2f:
    TR(0x16c2f); AL = RB(CS_, 0x691f); /* 114e:574f mov al, byte ptr cs:[0x691f] */
    TR(0x16c33); AL |= RB(CS_, 0x6923); /* 114e:5753 or al, byte ptr cs:[0x6923] */
    TR(0x16c38); if ((uint8_t)AL == 0) goto L16c42; /* 114e:5758 je 0x16c42 */
L16c3a:
    TR(0x16c3a); /* 114e:575a cmp byte ptr cs:[0x6920], 1 */
    TR(0x16c40); if (RB(CS_, 0x6920) != 0x1) goto L16c45; /* 114e:5760 jne 0x16c45 */
L16c42:
    TR(0x16c42); goto L16de5; /* 114e:5762 jmp 0x16de5 */
L16c45:
    TR(0x16c45); /* 114e:5765 test byte ptr cs:[0x68e1], 0xff */
    TR(0x16c4b); if ((uint8_t)(RB(CS_, 0x68e1) & 0xff) == 0) goto L16c99; /* 114e:576b je 0x16c99 */
L16c4d:
    TR(0x16c4d); /* 114e:576d test byte ptr cs:[0x68e5], 0xff */
    TR(0x16c53); if ((uint8_t)(RB(CS_, 0x68e5) & 0xff) == 0) goto L16c99; /* 114e:5773 je 0x16c99 */
L16c55:
    TR(0x16c55); /* 114e:5775 test byte ptr cs:[0x68e2], 0xff */
    TR(0x16c5b); if ((uint8_t)(RB(CS_, 0x68e2) & 0xff) == 0) goto L16c99; /* 114e:577b je 0x16c99 */
L16c5d:
    TR(0x16c5d); /* 114e:577d test byte ptr cs:[0x68e7], 0xff */
    TR(0x16c63); if ((uint8_t)(RB(CS_, 0x68e7) & 0xff) != 0) goto L16c99; /* 114e:5783 jne 0x16c99 */
    TR(0x16c65); AX = RW(CS_, 0x690d); /* 114e:5785 mov ax, word ptr cs:[0x690d] */
    TR(0x16c69); /* 114e:5789 cmp ax, word ptr cs:[0x68d1] */
    TR(0x16c6e); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d1)) goto L16c99; /* 114e:578e jl 0x16c99 */
    TR(0x16c70); AX = RW(CS_, 0x68cd); /* 114e:5790 mov ax, word ptr cs:[0x68cd] */
    TR(0x16c74); /* 114e:5794 cmp ax, word ptr cs:[0x6909] */
    TR(0x16c79); if ((int16_t)AX < (int16_t)RW(CS_, 0x6909)) goto L16c99; /* 114e:5799 jl 0x16c99 */
    TR(0x16c7b); AX = RW(CS_, 0x691b); /* 114e:579b mov ax, word ptr cs:[0x691b] */
    TR(0x16c7f); /* 114e:579f cmp ax, word ptr cs:[0x68d9] */
    TR(0x16c84); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d9)) goto L16c99; /* 114e:57a4 jl 0x16c99 */
    TR(0x16c86); AX = RW(CS_, 0x68db); /* 114e:57a6 mov ax, word ptr cs:[0x68db] */
    TR(0x16c8a); /* 114e:57aa cmp ax, word ptr cs:[0x6915] */
    TR(0x16c8f); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L16c99; /* 114e:57af jl 0x16c99 */
    TR(0x16c91); { uint8_t a_ = RB(CS_, 0x6925); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6925, (uint8_t)(a_ >> n_)); } /* 114e:57b1 shr byte ptr cs:[0x6925], 1 */
    TR(0x16c96); goto L16de5; /* 114e:57b6 jmp 0x16de5 */
L16c99:
    TR(0x16c99); /* 114e:57b9 test byte ptr cs:[0x693e], 0xff */
    TR(0x16c9f); if ((uint8_t)(RB(CS_, 0x693e) & 0xff) == 0) goto L16ced; /* 114e:57bf je 0x16ced */
L16ca1:
    TR(0x16ca1); /* 114e:57c1 test byte ptr cs:[0x6942], 0xff */
    TR(0x16ca7); if ((uint8_t)(RB(CS_, 0x6942) & 0xff) == 0) goto L16ced; /* 114e:57c7 je 0x16ced */
L16ca9:
    TR(0x16ca9); /* 114e:57c9 test byte ptr cs:[0x693f], 0xff */
    TR(0x16caf); if ((uint8_t)(RB(CS_, 0x693f) & 0xff) == 0) goto L16ced; /* 114e:57cf je 0x16ced */
L16cb1:
    TR(0x16cb1); /* 114e:57d1 test byte ptr cs:[0x6944], 0xff */
    TR(0x16cb7); if ((uint8_t)(RB(CS_, 0x6944) & 0xff) != 0) goto L16ced; /* 114e:57d7 jne 0x16ced */
    TR(0x16cb9); AX = RW(CS_, 0x690d); /* 114e:57d9 mov ax, word ptr cs:[0x690d] */
    TR(0x16cbd); /* 114e:57dd cmp ax, word ptr cs:[0x692e] */
    TR(0x16cc2); if ((int16_t)AX < (int16_t)RW(CS_, 0x692e)) goto L16ced; /* 114e:57e2 jl 0x16ced */
    TR(0x16cc4); AX = RW(CS_, 0x692a); /* 114e:57e4 mov ax, word ptr cs:[0x692a] */
    TR(0x16cc8); /* 114e:57e8 cmp ax, word ptr cs:[0x6909] */
    TR(0x16ccd); if ((int16_t)AX < (int16_t)RW(CS_, 0x6909)) goto L16ced; /* 114e:57ed jl 0x16ced */
    TR(0x16ccf); AX = RW(CS_, 0x691b); /* 114e:57ef mov ax, word ptr cs:[0x691b] */
    TR(0x16cd3); /* 114e:57f3 cmp ax, word ptr cs:[0x6936] */
    TR(0x16cd8); if ((int16_t)AX < (int16_t)RW(CS_, 0x6936)) goto L16ced; /* 114e:57f8 jl 0x16ced */
    TR(0x16cda); AX = RW(CS_, 0x6938); /* 114e:57fa mov ax, word ptr cs:[0x6938] */
    TR(0x16cde); /* 114e:57fe cmp ax, word ptr cs:[0x6915] */
    TR(0x16ce3); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L16ced; /* 114e:5803 jl 0x16ced */
    TR(0x16ce5); { uint8_t a_ = RB(CS_, 0x6925); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6925, (uint8_t)(a_ >> n_)); } /* 114e:5805 shr byte ptr cs:[0x6925], 1 */
    TR(0x16cea); goto L16de5; /* 114e:580a jmp 0x16de5 */
L16ced:
    TR(0x16ced); /* 114e:580d test byte ptr cs:[0x6900], 0xff */
    TR(0x16cf3); if ((uint8_t)(RB(CS_, 0x6900) & 0xff) == 0) goto L16d41; /* 114e:5813 je 0x16d41 */
L16cf5:
    TR(0x16cf5); /* 114e:5815 test byte ptr cs:[0x6904], 0xff */
    TR(0x16cfb); if ((uint8_t)(RB(CS_, 0x6904) & 0xff) == 0) goto L16d41; /* 114e:581b je 0x16d41 */
L16cfd:
    TR(0x16cfd); /* 114e:581d test byte ptr cs:[0x6901], 0xff */
    TR(0x16d03); if ((uint8_t)(RB(CS_, 0x6901) & 0xff) == 0) goto L16d41; /* 114e:5823 je 0x16d41 */
L16d05:
    TR(0x16d05); /* 114e:5825 test byte ptr cs:[0x6906], 0xff */
    TR(0x16d0b); if ((uint8_t)(RB(CS_, 0x6906) & 0xff) != 0) goto L16d41; /* 114e:582b jne 0x16d41 */
    TR(0x16d0d); AX = RW(CS_, 0x690d); /* 114e:582d mov ax, word ptr cs:[0x690d] */
    TR(0x16d11); /* 114e:5831 cmp ax, word ptr cs:[0x68f0] */
    TR(0x16d16); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f0)) goto L16d41; /* 114e:5836 jl 0x16d41 */
    TR(0x16d18); AX = RW(CS_, 0x68ec); /* 114e:5838 mov ax, word ptr cs:[0x68ec] */
    TR(0x16d1c); /* 114e:583c cmp ax, word ptr cs:[0x6909] */
    TR(0x16d21); if ((int16_t)AX < (int16_t)RW(CS_, 0x6909)) goto L16d41; /* 114e:5841 jl 0x16d41 */
    TR(0x16d23); AX = RW(CS_, 0x691b); /* 114e:5843 mov ax, word ptr cs:[0x691b] */
    TR(0x16d27); /* 114e:5847 cmp ax, word ptr cs:[0x68f8] */
    TR(0x16d2c); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f8)) goto L16d41; /* 114e:584c jl 0x16d41 */
    TR(0x16d2e); AX = RW(CS_, 0x68fa); /* 114e:584e mov ax, word ptr cs:[0x68fa] */
    TR(0x16d32); /* 114e:5852 cmp ax, word ptr cs:[0x6915] */
    TR(0x16d37); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L16d41; /* 114e:5857 jl 0x16d41 */
    TR(0x16d39); { uint8_t a_ = RB(CS_, 0x6925); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6925, (uint8_t)(a_ >> n_)); } /* 114e:5859 shr byte ptr cs:[0x6925], 1 */
    TR(0x16d3e); goto L16de5; /* 114e:585e jmp 0x16de5 */
L16d41:
    TR(0x16d41); /* 114e:5861 test byte ptr cs:[0x69c3], 0xff */
    TR(0x16d47); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L16d94; /* 114e:5867 je 0x16d94 */
L16d49:
    TR(0x16d49); /* 114e:5869 test byte ptr cs:[0x69c5], 0xff */
    TR(0x16d4f); if ((uint8_t)(RB(CS_, 0x69c5) & 0xff) == 0) goto L16d94; /* 114e:586f je 0x16d94 */
L16d51:
    TR(0x16d51); /* 114e:5871 test byte ptr cs:[0x69ab], 0xff */
    TR(0x16d57); if ((uint8_t)(RB(CS_, 0x69ab) & 0xff) == 0) goto L16d94; /* 114e:5877 je 0x16d94 */
L16d59:
    TR(0x16d59); /* 114e:5879 test byte ptr cs:[0x69c7], 0xff */
    TR(0x16d5f); if ((uint8_t)(RB(CS_, 0x69c7) & 0xff) != 0) goto L16d94; /* 114e:587f jne 0x16d94 */
    TR(0x16d61); AX = RW(CS_, 0x690d); /* 114e:5881 mov ax, word ptr cs:[0x690d] */
    TR(0x16d65); /* 114e:5885 cmp ax, word ptr cs:[0x69b5] */
    TR(0x16d6a); if ((int16_t)AX < (int16_t)RW(CS_, 0x69b5)) goto L16d94; /* 114e:588a jl 0x16d94 */
    TR(0x16d6c); AX = RW(CS_, 0x69b9); /* 114e:588c mov ax, word ptr cs:[0x69b9] */
    TR(0x16d70); /* 114e:5890 cmp ax, word ptr cs:[0x6909] */
    TR(0x16d75); if ((int16_t)AX < (int16_t)RW(CS_, 0x6909)) goto L16d94; /* 114e:5895 jl 0x16d94 */
    TR(0x16d77); AX = RW(CS_, 0x691b); /* 114e:5897 mov ax, word ptr cs:[0x691b] */
    TR(0x16d7b); /* 114e:589b cmp ax, word ptr cs:[0x69bd] */
    TR(0x16d80); if ((int16_t)AX < (int16_t)RW(CS_, 0x69bd)) goto L16d94; /* 114e:58a0 jl 0x16d94 */
    TR(0x16d82); AX = RW(CS_, 0x69c1); /* 114e:58a2 mov ax, word ptr cs:[0x69c1] */
    TR(0x16d86); /* 114e:58a6 cmp ax, word ptr cs:[0x6915] */
    TR(0x16d8b); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L16d94; /* 114e:58ab jl 0x16d94 */
    TR(0x16d8d); { uint8_t a_ = RB(CS_, 0x6925); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6925, (uint8_t)(a_ >> n_)); } /* 114e:58ad shr byte ptr cs:[0x6925], 1 */
    TR(0x16d92); goto L16de5; /* 114e:58b2 jmp 0x16de5 */
L16d94:
    TR(0x16d94); /* 114e:58b4 test byte ptr cs:[0x6985], 0xff */
    TR(0x16d9a); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L16de5; /* 114e:58ba je 0x16de5 */
L16d9c:
    TR(0x16d9c); /* 114e:58bc test byte ptr cs:[0x6987], 0xff */
    TR(0x16da2); if ((uint8_t)(RB(CS_, 0x6987) & 0xff) == 0) goto L16de5; /* 114e:58c2 je 0x16de5 */
L16da4:
    TR(0x16da4); /* 114e:58c4 test byte ptr cs:[0x696d], 0xff */
    TR(0x16daa); if ((uint8_t)(RB(CS_, 0x696d) & 0xff) == 0) goto L16de5; /* 114e:58ca je 0x16de5 */
L16dac:
    TR(0x16dac); /* 114e:58cc test byte ptr cs:[0x6989], 0xff */
    TR(0x16db2); if ((uint8_t)(RB(CS_, 0x6989) & 0xff) != 0) goto L16de5; /* 114e:58d2 jne 0x16de5 */
    TR(0x16db4); AX = RW(CS_, 0x690d); /* 114e:58d4 mov ax, word ptr cs:[0x690d] */
    TR(0x16db8); /* 114e:58d8 cmp ax, word ptr cs:[0x6977] */
    TR(0x16dbd); if ((int16_t)AX < (int16_t)RW(CS_, 0x6977)) goto L16de5; /* 114e:58dd jl 0x16de5 */
    TR(0x16dbf); AX = RW(CS_, 0x697b); /* 114e:58df mov ax, word ptr cs:[0x697b] */
    TR(0x16dc3); /* 114e:58e3 cmp ax, word ptr cs:[0x6909] */
    TR(0x16dc8); if ((int16_t)AX < (int16_t)RW(CS_, 0x6909)) goto L16de5; /* 114e:58e8 jl 0x16de5 */
    TR(0x16dca); AX = RW(CS_, 0x691b); /* 114e:58ea mov ax, word ptr cs:[0x691b] */
    TR(0x16dce); /* 114e:58ee cmp ax, word ptr cs:[0x697f] */
    TR(0x16dd3); if ((int16_t)AX < (int16_t)RW(CS_, 0x697f)) goto L16de5; /* 114e:58f3 jl 0x16de5 */
    TR(0x16dd5); AX = RW(CS_, 0x6983); /* 114e:58f5 mov ax, word ptr cs:[0x6983] */
    TR(0x16dd9); /* 114e:58f9 cmp ax, word ptr cs:[0x6915] */
    TR(0x16dde); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L16de5; /* 114e:58fe jl 0x16de5 */
    TR(0x16de0); { uint8_t a_ = RB(CS_, 0x6925); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6925, (uint8_t)(a_ >> n_)); } /* 114e:5900 shr byte ptr cs:[0x6925], 1 */
L16de5:
    TR(0x16de5); AL = RB(CS_, 0x693e); /* 114e:5905 mov al, byte ptr cs:[0x693e] */
    TR(0x16de9); AL |= RB(CS_, 0x6942); /* 114e:5909 or al, byte ptr cs:[0x6942] */
    TR(0x16dee); if ((uint8_t)AL == 0) goto L16df8; /* 114e:590e je 0x16df8 */
L16df0:
    TR(0x16df0); /* 114e:5910 cmp byte ptr cs:[0x693f], 1 */
    TR(0x16df6); if (RB(CS_, 0x693f) != 0x1) goto L16dfb; /* 114e:5916 jne 0x16dfb */
L16df8:
    TR(0x16df8); goto L16f9b; /* 114e:5918 jmp 0x16f9b */
L16dfb:
    TR(0x16dfb); /* 114e:591b test byte ptr cs:[0x68e1], 0xff */
    TR(0x16e01); if ((uint8_t)(RB(CS_, 0x68e1) & 0xff) == 0) goto L16e4f; /* 114e:5921 je 0x16e4f */
L16e03:
    TR(0x16e03); /* 114e:5923 test byte ptr cs:[0x68e5], 0xff */
    TR(0x16e09); if ((uint8_t)(RB(CS_, 0x68e5) & 0xff) == 0) goto L16e4f; /* 114e:5929 je 0x16e4f */
L16e0b:
    TR(0x16e0b); /* 114e:592b test byte ptr cs:[0x68e2], 0xff */
    TR(0x16e11); if ((uint8_t)(RB(CS_, 0x68e2) & 0xff) == 0) goto L16e4f; /* 114e:5931 je 0x16e4f */
L16e13:
    TR(0x16e13); /* 114e:5933 test byte ptr cs:[0x68e7], 0xff */
    TR(0x16e19); if ((uint8_t)(RB(CS_, 0x68e7) & 0xff) != 0) goto L16e4f; /* 114e:5939 jne 0x16e4f */
    TR(0x16e1b); AX = RW(CS_, 0x692c); /* 114e:593b mov ax, word ptr cs:[0x692c] */
    TR(0x16e1f); /* 114e:593f cmp ax, word ptr cs:[0x68d1] */
    TR(0x16e24); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d1)) goto L16e4f; /* 114e:5944 jl 0x16e4f */
    TR(0x16e26); AX = RW(CS_, 0x68cd); /* 114e:5946 mov ax, word ptr cs:[0x68cd] */
    TR(0x16e2a); /* 114e:594a cmp ax, word ptr cs:[0x6928] */
    TR(0x16e2f); if ((int16_t)AX < (int16_t)RW(CS_, 0x6928)) goto L16e4f; /* 114e:594f jl 0x16e4f */
    TR(0x16e31); AX = RW(CS_, 0x693a); /* 114e:5951 mov ax, word ptr cs:[0x693a] */
    TR(0x16e35); /* 114e:5955 cmp ax, word ptr cs:[0x68d9] */
    TR(0x16e3a); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d9)) goto L16e4f; /* 114e:595a jl 0x16e4f */
    TR(0x16e3c); AX = RW(CS_, 0x68db); /* 114e:595c mov ax, word ptr cs:[0x68db] */
    TR(0x16e40); /* 114e:5960 cmp ax, word ptr cs:[0x6934] */
    TR(0x16e45); if ((int16_t)AX < (int16_t)RW(CS_, 0x6934)) goto L16e4f; /* 114e:5965 jl 0x16e4f */
    TR(0x16e47); { uint8_t a_ = RB(CS_, 0x6944); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6944, (uint8_t)(a_ >> n_)); } /* 114e:5967 shr byte ptr cs:[0x6944], 1 */
    TR(0x16e4c); goto L16f9b; /* 114e:596c jmp 0x16f9b */
L16e4f:
    TR(0x16e4f); /* 114e:596f test byte ptr cs:[0x6900], 0xff */
    TR(0x16e55); if ((uint8_t)(RB(CS_, 0x6900) & 0xff) == 0) goto L16ea3; /* 114e:5975 je 0x16ea3 */
L16e57:
    TR(0x16e57); /* 114e:5977 test byte ptr cs:[0x6904], 0xff */
    TR(0x16e5d); if ((uint8_t)(RB(CS_, 0x6904) & 0xff) == 0) goto L16ea3; /* 114e:597d je 0x16ea3 */
L16e5f:
    TR(0x16e5f); /* 114e:597f test byte ptr cs:[0x6901], 0xff */
    TR(0x16e65); if ((uint8_t)(RB(CS_, 0x6901) & 0xff) == 0) goto L16ea3; /* 114e:5985 je 0x16ea3 */
L16e67:
    TR(0x16e67); /* 114e:5987 test byte ptr cs:[0x6906], 0xff */
    TR(0x16e6d); if ((uint8_t)(RB(CS_, 0x6906) & 0xff) != 0) goto L16ea3; /* 114e:598d jne 0x16ea3 */
    TR(0x16e6f); AX = RW(CS_, 0x692c); /* 114e:598f mov ax, word ptr cs:[0x692c] */
    TR(0x16e73); /* 114e:5993 cmp ax, word ptr cs:[0x68f0] */
    TR(0x16e78); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f0)) goto L16ea3; /* 114e:5998 jl 0x16ea3 */
    TR(0x16e7a); AX = RW(CS_, 0x68ec); /* 114e:599a mov ax, word ptr cs:[0x68ec] */
    TR(0x16e7e); /* 114e:599e cmp ax, word ptr cs:[0x6928] */
    TR(0x16e83); if ((int16_t)AX < (int16_t)RW(CS_, 0x6928)) goto L16ea3; /* 114e:59a3 jl 0x16ea3 */
    TR(0x16e85); AX = RW(CS_, 0x693a); /* 114e:59a5 mov ax, word ptr cs:[0x693a] */
    TR(0x16e89); /* 114e:59a9 cmp ax, word ptr cs:[0x68f8] */
    TR(0x16e8e); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f8)) goto L16ea3; /* 114e:59ae jl 0x16ea3 */
    TR(0x16e90); AX = RW(CS_, 0x68fa); /* 114e:59b0 mov ax, word ptr cs:[0x68fa] */
    TR(0x16e94); /* 114e:59b4 cmp ax, word ptr cs:[0x6934] */
    TR(0x16e99); if ((int16_t)AX < (int16_t)RW(CS_, 0x6934)) goto L16ea3; /* 114e:59b9 jl 0x16ea3 */
    TR(0x16e9b); { uint8_t a_ = RB(CS_, 0x6944); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6944, (uint8_t)(a_ >> n_)); } /* 114e:59bb shr byte ptr cs:[0x6944], 1 */
    TR(0x16ea0); goto L16f9b; /* 114e:59c0 jmp 0x16f9b */
L16ea3:
    TR(0x16ea3); /* 114e:59c3 test byte ptr cs:[0x691f], 0xff */
    TR(0x16ea9); if ((uint8_t)(RB(CS_, 0x691f) & 0xff) == 0) goto L16ef7; /* 114e:59c9 je 0x16ef7 */
L16eab:
    TR(0x16eab); /* 114e:59cb test byte ptr cs:[0x6923], 0xff */
    TR(0x16eb1); if ((uint8_t)(RB(CS_, 0x6923) & 0xff) == 0) goto L16ef7; /* 114e:59d1 je 0x16ef7 */
L16eb3:
    TR(0x16eb3); /* 114e:59d3 test byte ptr cs:[0x6920], 0xff */
    TR(0x16eb9); if ((uint8_t)(RB(CS_, 0x6920) & 0xff) == 0) goto L16ef7; /* 114e:59d9 je 0x16ef7 */
    TR(0x16ebb); /* 114e:59db test byte ptr cs:[0x6925], 0xff */
    TR(0x16ec1); if ((uint8_t)(RB(CS_, 0x6925) & 0xff) != 0) goto L16ef7; /* 114e:59e1 jne 0x16ef7 */
    TR(0x16ec3); AX = RW(CS_, 0x692c); /* 114e:59e3 mov ax, word ptr cs:[0x692c] */
    TR(0x16ec7); /* 114e:59e7 cmp ax, word ptr cs:[0x690f] */
    TR(0x16ecc); if ((int16_t)AX < (int16_t)RW(CS_, 0x690f)) goto L16ef7; /* 114e:59ec jl 0x16ef7 */
    TR(0x16ece); AX = RW(CS_, 0x690b); /* 114e:59ee mov ax, word ptr cs:[0x690b] */
    TR(0x16ed2); /* 114e:59f2 cmp ax, word ptr cs:[0x6928] */
    TR(0x16ed7); if ((int16_t)AX < (int16_t)RW(CS_, 0x6928)) goto L16ef7; /* 114e:59f7 jl 0x16ef7 */
    TR(0x16ed9); AX = RW(CS_, 0x693a); /* 114e:59f9 mov ax, word ptr cs:[0x693a] */
    TR(0x16edd); /* 114e:59fd cmp ax, word ptr cs:[0x6917] */
    TR(0x16ee2); if ((int16_t)AX < (int16_t)RW(CS_, 0x6917)) goto L16ef7; /* 114e:5a02 jl 0x16ef7 */
    TR(0x16ee4); AX = RW(CS_, 0x6919); /* 114e:5a04 mov ax, word ptr cs:[0x6919] */
    TR(0x16ee8); /* 114e:5a08 cmp ax, word ptr cs:[0x6934] */
    TR(0x16eed); if ((int16_t)AX < (int16_t)RW(CS_, 0x6934)) goto L16ef7; /* 114e:5a0d jl 0x16ef7 */
    TR(0x16eef); { uint8_t a_ = RB(CS_, 0x6944); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6944, (uint8_t)(a_ >> n_)); } /* 114e:5a0f shr byte ptr cs:[0x6944], 1 */
    TR(0x16ef4); goto L16f9b; /* 114e:5a14 jmp 0x16f9b */
L16ef7:
    TR(0x16ef7); /* 114e:5a17 test byte ptr cs:[0x69c3], 0xff */
    TR(0x16efd); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L16f4a; /* 114e:5a1d je 0x16f4a */
L16eff:
    TR(0x16eff); /* 114e:5a1f test byte ptr cs:[0x69c5], 0xff */
    TR(0x16f05); if ((uint8_t)(RB(CS_, 0x69c5) & 0xff) == 0) goto L16f4a; /* 114e:5a25 je 0x16f4a */
L16f07:
    TR(0x16f07); /* 114e:5a27 test byte ptr cs:[0x69ab], 0xff */
    TR(0x16f0d); if ((uint8_t)(RB(CS_, 0x69ab) & 0xff) == 0) goto L16f4a; /* 114e:5a2d je 0x16f4a */
L16f0f:
    TR(0x16f0f); /* 114e:5a2f test byte ptr cs:[0x69c7], 0xff */
    TR(0x16f15); if ((uint8_t)(RB(CS_, 0x69c7) & 0xff) != 0) goto L16f4a; /* 114e:5a35 jne 0x16f4a */
    TR(0x16f17); AX = RW(CS_, 0x692c); /* 114e:5a37 mov ax, word ptr cs:[0x692c] */
    TR(0x16f1b); /* 114e:5a3b cmp ax, word ptr cs:[0x69b5] */
    TR(0x16f20); if ((int16_t)AX < (int16_t)RW(CS_, 0x69b5)) goto L16f4a; /* 114e:5a40 jl 0x16f4a */
    TR(0x16f22); AX = RW(CS_, 0x69b9); /* 114e:5a42 mov ax, word ptr cs:[0x69b9] */
    TR(0x16f26); /* 114e:5a46 cmp ax, word ptr cs:[0x6928] */
    TR(0x16f2b); if ((int16_t)AX < (int16_t)RW(CS_, 0x6928)) goto L16f4a; /* 114e:5a4b jl 0x16f4a */
    TR(0x16f2d); AX = RW(CS_, 0x693a); /* 114e:5a4d mov ax, word ptr cs:[0x693a] */
    TR(0x16f31); /* 114e:5a51 cmp ax, word ptr cs:[0x69bd] */
    TR(0x16f36); if ((int16_t)AX < (int16_t)RW(CS_, 0x69bd)) goto L16f4a; /* 114e:5a56 jl 0x16f4a */
    TR(0x16f38); AX = RW(CS_, 0x69c1); /* 114e:5a58 mov ax, word ptr cs:[0x69c1] */
    TR(0x16f3c); /* 114e:5a5c cmp ax, word ptr cs:[0x6934] */
    TR(0x16f41); if ((int16_t)AX < (int16_t)RW(CS_, 0x6934)) goto L16f4a; /* 114e:5a61 jl 0x16f4a */
    TR(0x16f43); { uint8_t a_ = RB(CS_, 0x6944); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6944, (uint8_t)(a_ >> n_)); } /* 114e:5a63 shr byte ptr cs:[0x6944], 1 */
    TR(0x16f48); goto L16f9b; /* 114e:5a68 jmp 0x16f9b */
L16f4a:
    TR(0x16f4a); /* 114e:5a6a test byte ptr cs:[0x6985], 0xff */
    TR(0x16f50); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L16f9b; /* 114e:5a70 je 0x16f9b */
L16f52:
    TR(0x16f52); /* 114e:5a72 test byte ptr cs:[0x6987], 0xff */
    TR(0x16f58); if ((uint8_t)(RB(CS_, 0x6987) & 0xff) == 0) goto L16f9b; /* 114e:5a78 je 0x16f9b */
L16f5a:
    TR(0x16f5a); /* 114e:5a7a test byte ptr cs:[0x696d], 0xff */
    TR(0x16f60); if ((uint8_t)(RB(CS_, 0x696d) & 0xff) == 0) goto L16f9b; /* 114e:5a80 je 0x16f9b */
L16f62:
    TR(0x16f62); /* 114e:5a82 test byte ptr cs:[0x6989], 0xff */
    TR(0x16f68); if ((uint8_t)(RB(CS_, 0x6989) & 0xff) != 0) goto L16f9b; /* 114e:5a88 jne 0x16f9b */
    TR(0x16f6a); AX = RW(CS_, 0x692c); /* 114e:5a8a mov ax, word ptr cs:[0x692c] */
    TR(0x16f6e); /* 114e:5a8e cmp ax, word ptr cs:[0x6977] */
    TR(0x16f73); if ((int16_t)AX < (int16_t)RW(CS_, 0x6977)) goto L16f9b; /* 114e:5a93 jl 0x16f9b */
    TR(0x16f75); AX = RW(CS_, 0x697b); /* 114e:5a95 mov ax, word ptr cs:[0x697b] */
    TR(0x16f79); /* 114e:5a99 cmp ax, word ptr cs:[0x6928] */
    TR(0x16f7e); if ((int16_t)AX < (int16_t)RW(CS_, 0x6928)) goto L16f9b; /* 114e:5a9e jl 0x16f9b */
    TR(0x16f80); AX = RW(CS_, 0x693a); /* 114e:5aa0 mov ax, word ptr cs:[0x693a] */
    TR(0x16f84); /* 114e:5aa4 cmp ax, word ptr cs:[0x697f] */
    TR(0x16f89); if ((int16_t)AX < (int16_t)RW(CS_, 0x697f)) goto L16f9b; /* 114e:5aa9 jl 0x16f9b */
    TR(0x16f8b); AX = RW(CS_, 0x6983); /* 114e:5aab mov ax, word ptr cs:[0x6983] */
    TR(0x16f8f); /* 114e:5aaf cmp ax, word ptr cs:[0x6934] */
    TR(0x16f94); if ((int16_t)AX < (int16_t)RW(CS_, 0x6934)) goto L16f9b; /* 114e:5ab4 jl 0x16f9b */
    TR(0x16f96); { uint8_t a_ = RB(CS_, 0x6944); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6944, (uint8_t)(a_ >> n_)); } /* 114e:5ab6 shr byte ptr cs:[0x6944], 1 */
L16f9b:
    TR(0x16f9b); DX = 0x3da; /* 114e:5abb mov dx, 0x3da */
L16f9e:
    TR(0x16f9e); AL = io_in(DX); /* 114e:5abe in al, dx */
    TR(0x16f9f); AL &= 0x8; /* 114e:5abf and al, 8 */
    TR(0x16fa1); if ((uint8_t)AL == 0) goto L16f9e; /* 114e:5ac1 je 0x16f9e */
L16fa3:
    TR(0x16fa3); AL = RB(CS_, 0x6956); /* 114e:5ac3 mov al, byte ptr cs:[0x6956] */
    TR(0x16fa7); AL &= RB(CS_, 0x6955); /* 114e:5ac7 and al, byte ptr cs:[0x6955] */
    TR(0x16fac); if ((uint8_t)AL == 0) goto L16fe0; /* 114e:5acc je 0x16fe0 */
L16fae:
    TR(0x16fae); AX = RW(CS_, 0x6949); /* 114e:5ace mov ax, word ptr cs:[0x6949] */
    TR(0x16fb2); WW(CS_, 0x8, AX); /* 114e:5ad2 mov word ptr cs:[8], ax */
    TR(0x16fb6); AX = RW(CS_, 0x6951); /* 114e:5ad6 mov ax, word ptr cs:[0x6951] */
    TR(0x16fba); WW(CS_, 0xa, AX); /* 114e:5ada mov word ptr cs:[0xa], ax */
    TR(0x16fbe); AL = RB(CS_, 0x694e); /* 114e:5ade mov al, byte ptr cs:[0x694e] */
    TR(0x16fc2); WB(CS_, 0xe, AL); /* 114e:5ae2 mov byte ptr cs:[0xe], al */
    TR(0x16fc6); AH = RB(CS_, 0x6954); /* 114e:5ae6 mov ah, byte ptr cs:[0x6954] */
    TR(0x16fcb); WB(CS_, 0xf, AH); /* 114e:5aeb mov byte ptr cs:[0xf], ah */
    TR(0x16fd0); AX = 0xb800; /* 114e:5af0 mov ax, 0xb800 */
    TR(0x16fd3); WW(CS_, 0x69c9, AX); /* 114e:5af3 mov word ptr cs:[0x69c9], ax */
    TR(0x16fd7); AX = 0; /* 114e:5af7 sub ax, ax */
    TR(0x16fd9); WW(CS_, 0x69cb, AX); /* 114e:5af9 mov word ptr cs:[0x69cb], ax */
    TR(0x16fdd); PUSH(0x5b00); goto L15c35; /* 114e:5afd call 0x15c35 */
L16fe0:
    TR(0x16fe0); AL = RB(CS_, 0x6969); /* 114e:5b00 mov al, byte ptr cs:[0x6969] */
    TR(0x16fe4); AL &= RB(CS_, 0x6968); /* 114e:5b04 and al, byte ptr cs:[0x6968] */
    TR(0x16fe9); if ((uint8_t)AL == 0) goto L1701d; /* 114e:5b09 je 0x1701d */
L16feb:
    TR(0x16feb); AX = RW(CS_, 0x695c); /* 114e:5b0b mov ax, word ptr cs:[0x695c] */
    TR(0x16fef); WW(CS_, 0x8, AX); /* 114e:5b0f mov word ptr cs:[8], ax */
    TR(0x16ff3); AX = RW(CS_, 0x6964); /* 114e:5b13 mov ax, word ptr cs:[0x6964] */
    TR(0x16ff7); WW(CS_, 0xa, AX); /* 114e:5b17 mov word ptr cs:[0xa], ax */
    TR(0x16ffb); AL = RB(CS_, 0x6961); /* 114e:5b1b mov al, byte ptr cs:[0x6961] */
    TR(0x16fff); WB(CS_, 0xe, AL); /* 114e:5b1f mov byte ptr cs:[0xe], al */
    TR(0x17003); AH = RB(CS_, 0x6967); /* 114e:5b23 mov ah, byte ptr cs:[0x6967] */
    TR(0x17008); WB(CS_, 0xf, AH); /* 114e:5b28 mov byte ptr cs:[0xf], ah */
    TR(0x1700d); AX = 0xb800; /* 114e:5b2d mov ax, 0xb800 */
    TR(0x17010); WW(CS_, 0x69c9, AX); /* 114e:5b30 mov word ptr cs:[0x69c9], ax */
    TR(0x17014); AX = 0; /* 114e:5b34 sub ax, ax */
    TR(0x17016); WW(CS_, 0x69cb, AX); /* 114e:5b36 mov word ptr cs:[0x69cb], ax */
    TR(0x1701a); PUSH(0x5b3d); goto L15c35; /* 114e:5b3a call 0x15c35 */
L1701d:
    TR(0x1701d); /* 114e:5b3d test byte ptr cs:[0x6985], 0xff */
    TR(0x17023); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L17070; /* 114e:5b43 je 0x17070 */
L17025:
    TR(0x17025); /* 114e:5b45 test byte ptr cs:[0x6987], 0xff */
    TR(0x1702b); if ((uint8_t)(RB(CS_, 0x6987) & 0xff) == 0) goto L17070; /* 114e:5b4b je 0x17070 */
L1702d:
    TR(0x1702d); AL = RB(CS_, 0x696d); /* 114e:5b4d mov al, byte ptr cs:[0x696d] */
    TR(0x17031); AL |= RB(CS_, 0x6989); /* 114e:5b51 or al, byte ptr cs:[0x6989] */
    TR(0x17036); if ((uint8_t)AL == 0) goto L17070; /* 114e:5b56 je 0x17070 */
L17038:
    TR(0x17038); AX = RW(CS_, 0x6977); /* 114e:5b58 mov ax, word ptr cs:[0x6977] */
    TR(0x1703c); WW(CS_, 0x8, AX); /* 114e:5b5c mov word ptr cs:[8], ax */
    TR(0x17040); AX = RW(CS_, 0x697f); /* 114e:5b60 mov ax, word ptr cs:[0x697f] */
    TR(0x17044); WW(CS_, 0xa, AX); /* 114e:5b64 mov word ptr cs:[0xa], ax */
    TR(0x17048); AL = RB(CS_, 0x6973); /* 114e:5b68 mov al, byte ptr cs:[0x6973] */
    TR(0x1704c); WB(CS_, 0xe, AL); /* 114e:5b6c mov byte ptr cs:[0xe], al */
    TR(0x17050); AH = RB(CS_, 0x6974); /* 114e:5b70 mov ah, byte ptr cs:[0x6974] */
    TR(0x17055); WB(CS_, 0xf, AH); /* 114e:5b75 mov byte ptr cs:[0xf], ah */
    TR(0x1705a); AX = SEG(0x20); /* 114e:5b7a mov ax, 0x20 */
    TR(0x1705d); WW(CS_, 0x69c9, AX); /* 114e:5b7d mov word ptr cs:[0x69c9], ax */
    TR(0x17061); AX = 0x4000; /* 114e:5b81 mov ax, 0x4000 */
    TR(0x17064); WW(CS_, 0x69cb, AX); /* 114e:5b84 mov word ptr cs:[0x69cb], ax */
    TR(0x17068); PUSH(0x5b8b); goto L15c35; /* 114e:5b88 call 0x15c35 */
L1706b:
    TR(0x1706b); { uint8_t a_ = RB(CS_, 0x6988); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6988, (uint8_t)(a_ >> n_)); } /* 114e:5b8b shr byte ptr cs:[0x6988], 1 */
L17070:
    TR(0x17070); /* 114e:5b90 test byte ptr cs:[0x69c3], 0xff */
    TR(0x17076); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L170c3; /* 114e:5b96 je 0x170c3 */
L17078:
    TR(0x17078); /* 114e:5b98 test byte ptr cs:[0x69c5], 0xff */
    TR(0x1707e); if ((uint8_t)(RB(CS_, 0x69c5) & 0xff) == 0) goto L170c3; /* 114e:5b9e je 0x170c3 */
L17080:
    TR(0x17080); AL = RB(CS_, 0x69ab); /* 114e:5ba0 mov al, byte ptr cs:[0x69ab] */
    TR(0x17084); AL |= RB(CS_, 0x69c7); /* 114e:5ba4 or al, byte ptr cs:[0x69c7] */
    TR(0x17089); if ((uint8_t)AL == 0) goto L170c3; /* 114e:5ba9 je 0x170c3 */
L1708b:
    TR(0x1708b); AX = RW(CS_, 0x69b5); /* 114e:5bab mov ax, word ptr cs:[0x69b5] */
    TR(0x1708f); WW(CS_, 0x8, AX); /* 114e:5baf mov word ptr cs:[8], ax */
    TR(0x17093); AX = RW(CS_, 0x69bd); /* 114e:5bb3 mov ax, word ptr cs:[0x69bd] */
    TR(0x17097); WW(CS_, 0xa, AX); /* 114e:5bb7 mov word ptr cs:[0xa], ax */
    TR(0x1709b); AL = RB(CS_, 0x69b1); /* 114e:5bbb mov al, byte ptr cs:[0x69b1] */
    TR(0x1709f); WB(CS_, 0xe, AL); /* 114e:5bbf mov byte ptr cs:[0xe], al */
    TR(0x170a3); AH = RB(CS_, 0x69b2); /* 114e:5bc3 mov ah, byte ptr cs:[0x69b2] */
    TR(0x170a8); WB(CS_, 0xf, AH); /* 114e:5bc8 mov byte ptr cs:[0xf], ah */
    TR(0x170ad); AX = SEG(0x20); /* 114e:5bcd mov ax, 0x20 */
    TR(0x170b0); WW(CS_, 0x69c9, AX); /* 114e:5bd0 mov word ptr cs:[0x69c9], ax */
    TR(0x170b4); AX = 0x4000; /* 114e:5bd4 mov ax, 0x4000 */
    TR(0x170b7); WW(CS_, 0x69cb, AX); /* 114e:5bd7 mov word ptr cs:[0x69cb], ax */
    TR(0x170bb); PUSH(0x5bde); goto L15c35; /* 114e:5bdb call 0x15c35 */
L170be:
    TR(0x170be); { uint8_t a_ = RB(CS_, 0x69c6); unsigned n_ = 1 & 0x1f; WB(CS_, 0x69c6, (uint8_t)(a_ >> n_)); } /* 114e:5bde shr byte ptr cs:[0x69c6], 1 */
L170c3:
    TR(0x170c3); /* 114e:5be3 test byte ptr cs:[0x69a4], 0xff */
    TR(0x170c9); if ((uint8_t)(RB(CS_, 0x69a4) & 0xff) == 0) goto L17115; /* 114e:5be9 je 0x17115 */
L170cb:
    TR(0x170cb); /* 114e:5beb test byte ptr cs:[0x69a6], 0xff */
    TR(0x170d1); if ((uint8_t)(RB(CS_, 0x69a6) & 0xff) == 0) goto L17115; /* 114e:5bf1 je 0x17115 */
L170d3:
    TR(0x170d3); AL = RB(CS_, 0x698c); /* 114e:5bf3 mov al, byte ptr cs:[0x698c] */
    TR(0x170d7); AL |= RB(CS_, 0x69a8); /* 114e:5bf7 or al, byte ptr cs:[0x69a8] */
    TR(0x170dc); if ((uint8_t)AL == 0) goto L17115; /* 114e:5bfc je 0x17115 */
L170de:
    TR(0x170de); AX = RW(CS_, 0x6996); /* 114e:5bfe mov ax, word ptr cs:[0x6996] */
    TR(0x170e2); WW(CS_, 0x8, AX); /* 114e:5c02 mov word ptr cs:[8], ax */
    TR(0x170e6); AX = RW(CS_, 0x699e); /* 114e:5c06 mov ax, word ptr cs:[0x699e] */
    TR(0x170ea); WW(CS_, 0xa, AX); /* 114e:5c0a mov word ptr cs:[0xa], ax */
    TR(0x170ee); AL = RB(CS_, 0x6992); /* 114e:5c0e mov al, byte ptr cs:[0x6992] */
    TR(0x170f2); WB(CS_, 0xe, AL); /* 114e:5c12 mov byte ptr cs:[0xe], al */
    TR(0x170f6); AH = RB(CS_, 0x6993); /* 114e:5c16 mov ah, byte ptr cs:[0x6993] */
    TR(0x170fb); WB(CS_, 0xf, AH); /* 114e:5c1b mov byte ptr cs:[0xf], ah */
    TR(0x17100); AX = 0xb800; /* 114e:5c20 mov ax, 0xb800 */
    TR(0x17103); WW(CS_, 0x69c9, AX); /* 114e:5c23 mov word ptr cs:[0x69c9], ax */
    TR(0x17107); AX = 0; /* 114e:5c27 sub ax, ax */
    TR(0x17109); WW(CS_, 0x69cb, AX); /* 114e:5c29 mov word ptr cs:[0x69cb], ax */
    TR(0x1710d); PUSH(0x5c30); goto L15c35; /* 114e:5c2d call 0x15c35 */
L17110:
    TR(0x17110); { uint8_t a_ = RB(CS_, 0x69a7); unsigned n_ = 1 & 0x1f; WB(CS_, 0x69a7, (uint8_t)(a_ >> n_)); } /* 114e:5c30 shr byte ptr cs:[0x69a7], 1 */
L17115:
    TR(0x17115); /* 114e:5c35 test byte ptr cs:[0x6957], 0xff */
    TR(0x1711b); if ((uint8_t)(RB(CS_, 0x6957) & 0xff) == 0) goto L1716e; /* 114e:5c3b je 0x1716e */
L1711d:
    TR(0x1711d); AX = RW(CS_, 0x6947); /* 114e:5c3d mov ax, word ptr cs:[0x6947] */
    TR(0x17121); AX |= RW(CS_, 0x694f); /* 114e:5c41 or ax, word ptr cs:[0x694f] */
    TR(0x17126); if ((uint16_t)AX == 0) goto L1716e; /* 114e:5c46 je 0x1716e */
L17128:
    TR(0x17128); WB(CS_, 0x6955, 0x1); /* 114e:5c48 mov byte ptr cs:[0x6955], 1 */
    TR(0x1712e); /* 114e:5c4e nop  */
    TR(0x1712f); AX = RW(CS_, 0x6947); /* 114e:5c4f mov ax, word ptr cs:[0x6947] */
    TR(0x17133); WW(CS_, 0x8, AX); /* 114e:5c53 mov word ptr cs:[8], ax */
    TR(0x17137); AX = RW(CS_, 0x694b); /* 114e:5c57 mov ax, word ptr cs:[0x694b] */
    TR(0x1713b); WW(CS_, 0xc, AX); /* 114e:5c5b mov word ptr cs:[0xc], ax */
    TR(0x1713f); AX = RW(CS_, 0x694f); /* 114e:5c5f mov ax, word ptr cs:[0x694f] */
    TR(0x17143); WW(CS_, 0xa, AX); /* 114e:5c63 mov word ptr cs:[0xa], ax */
    TR(0x17147); AL = RB(CS_, 0x694d); /* 114e:5c67 mov al, byte ptr cs:[0x694d] */
    TR(0x1714b); WB(CS_, 0xe, AL); /* 114e:5c6b mov byte ptr cs:[0xe], al */
    TR(0x1714f); AH = RB(CS_, 0x6953); /* 114e:5c6f mov ah, byte ptr cs:[0x6953] */
    TR(0x17154); WB(CS_, 0xf, AH); /* 114e:5c74 mov byte ptr cs:[0xf], ah */
    TR(0x17159); DI = RW(CS_, 0x6945); /* 114e:5c79 mov di, word ptr cs:[0x6945] */
    TR(0x1715e); AX = 0xb800; /* 114e:5c7e mov ax, 0xb800 */
    TR(0x17161); WW(CS_, 0x69c9, AX); /* 114e:5c81 mov word ptr cs:[0x69c9], ax */
    TR(0x17165); AX = 0; /* 114e:5c85 sub ax, ax */
    TR(0x17167); WW(CS_, 0x69cb, AX); /* 114e:5c87 mov word ptr cs:[0x69cb], ax */
    TR(0x1716b); PUSH(0x5c8e); goto L15811; /* 114e:5c8b call 0x15811 */
L1716e:
    TR(0x1716e); /* 114e:5c8e test byte ptr cs:[0x696a], 0xff */
    TR(0x17174); if ((uint8_t)(RB(CS_, 0x696a) & 0xff) == 0) goto L171c7; /* 114e:5c94 je 0x171c7 */
L17176:
    TR(0x17176); AX = RW(CS_, 0x695a); /* 114e:5c96 mov ax, word ptr cs:[0x695a] */
    TR(0x1717a); AX |= RW(CS_, 0x6962); /* 114e:5c9a or ax, word ptr cs:[0x6962] */
    TR(0x1717f); if ((uint16_t)AX == 0) goto L171c7; /* 114e:5c9f je 0x171c7 */
L17181:
    TR(0x17181); WB(CS_, 0x6968, 0x1); /* 114e:5ca1 mov byte ptr cs:[0x6968], 1 */
    TR(0x17187); /* 114e:5ca7 nop  */
    TR(0x17188); AX = RW(CS_, 0x695a); /* 114e:5ca8 mov ax, word ptr cs:[0x695a] */
    TR(0x1718c); WW(CS_, 0x8, AX); /* 114e:5cac mov word ptr cs:[8], ax */
    TR(0x17190); AX = RW(CS_, 0x695e); /* 114e:5cb0 mov ax, word ptr cs:[0x695e] */
    TR(0x17194); WW(CS_, 0xc, AX); /* 114e:5cb4 mov word ptr cs:[0xc], ax */
    TR(0x17198); AX = RW(CS_, 0x6962); /* 114e:5cb8 mov ax, word ptr cs:[0x6962] */
    TR(0x1719c); WW(CS_, 0xa, AX); /* 114e:5cbc mov word ptr cs:[0xa], ax */
    TR(0x171a0); AL = RB(CS_, 0x6960); /* 114e:5cc0 mov al, byte ptr cs:[0x6960] */
    TR(0x171a4); WB(CS_, 0xe, AL); /* 114e:5cc4 mov byte ptr cs:[0xe], al */
    TR(0x171a8); AH = RB(CS_, 0x6966); /* 114e:5cc8 mov ah, byte ptr cs:[0x6966] */
    TR(0x171ad); WB(CS_, 0xf, AH); /* 114e:5ccd mov byte ptr cs:[0xf], ah */
    TR(0x171b2); DI = RW(CS_, 0x6958); /* 114e:5cd2 mov di, word ptr cs:[0x6958] */
    TR(0x171b7); AX = 0xb800; /* 114e:5cd7 mov ax, 0xb800 */
    TR(0x171ba); WW(CS_, 0x69c9, AX); /* 114e:5cda mov word ptr cs:[0x69c9], ax */
    TR(0x171be); AX = 0; /* 114e:5cde sub ax, ax */
    TR(0x171c0); WW(CS_, 0x69cb, AX); /* 114e:5ce0 mov word ptr cs:[0x69cb], ax */
    TR(0x171c4); PUSH(0x5ce7); goto L15811; /* 114e:5ce4 call 0x15811 */
L171c7:
    TR(0x171c7); /* 114e:5ce7 test byte ptr cs:[0x68e1], 0xff */
    TR(0x171cd); if ((uint8_t)(RB(CS_, 0x68e1) & 0xff) == 0) goto L1721a; /* 114e:5ced je 0x1721a */
L171cf:
    TR(0x171cf); /* 114e:5cef test byte ptr cs:[0x68e5], 0xff */
    TR(0x171d5); if ((uint8_t)(RB(CS_, 0x68e5) & 0xff) == 0) goto L1721a; /* 114e:5cf5 je 0x1721a */
L171d7:
    TR(0x171d7); AL = RB(CS_, 0x68e2); /* 114e:5cf7 mov al, byte ptr cs:[0x68e2] */
    TR(0x171db); AL |= RB(CS_, 0x68e7); /* 114e:5cfb or al, byte ptr cs:[0x68e7] */
    TR(0x171e0); if ((uint8_t)AL == 0) goto L1721a; /* 114e:5d00 je 0x1721a */
L171e2:
    TR(0x171e2); AX = RW(CS_, 0x68d1); /* 114e:5d02 mov ax, word ptr cs:[0x68d1] */
    TR(0x171e6); WW(CS_, 0x8, AX); /* 114e:5d06 mov word ptr cs:[8], ax */
    TR(0x171ea); AX = RW(CS_, 0x68d9); /* 114e:5d0a mov ax, word ptr cs:[0x68d9] */
    TR(0x171ee); WW(CS_, 0xa, AX); /* 114e:5d0e mov word ptr cs:[0xa], ax */
    TR(0x171f2); AL = RB(CS_, 0x68d6); /* 114e:5d12 mov al, byte ptr cs:[0x68d6] */
    TR(0x171f6); WB(CS_, 0xe, AL); /* 114e:5d16 mov byte ptr cs:[0xe], al */
    TR(0x171fa); AH = RB(CS_, 0x68e0); /* 114e:5d1a mov ah, byte ptr cs:[0x68e0] */
    TR(0x171ff); WB(CS_, 0xf, AH); /* 114e:5d1f mov byte ptr cs:[0xf], ah */
    TR(0x17204); AX = SEG(0x20); /* 114e:5d24 mov ax, 0x20 */
    TR(0x17207); WW(CS_, 0x69c9, AX); /* 114e:5d27 mov word ptr cs:[0x69c9], ax */
    TR(0x1720b); AX = 0x4000; /* 114e:5d2b mov ax, 0x4000 */
    TR(0x1720e); WW(CS_, 0x69cb, AX); /* 114e:5d2e mov word ptr cs:[0x69cb], ax */
    TR(0x17212); PUSH(0x5d35); goto L15c35; /* 114e:5d32 call 0x15c35 */
L17215:
    TR(0x17215); { uint8_t a_ = RB(CS_, 0x68e6); unsigned n_ = 1 & 0x1f; WB(CS_, 0x68e6, (uint8_t)(a_ >> n_)); } /* 114e:5d35 shr byte ptr cs:[0x68e6], 1 */
L1721a:
    TR(0x1721a); /* 114e:5d3a test byte ptr cs:[0x6900], 0xff */
    TR(0x17220); if ((uint8_t)(RB(CS_, 0x6900) & 0xff) == 0) goto L1726d; /* 114e:5d40 je 0x1726d */
L17222:
    TR(0x17222); /* 114e:5d42 test byte ptr cs:[0x6904], 0xff */
    TR(0x17228); if ((uint8_t)(RB(CS_, 0x6904) & 0xff) == 0) goto L1726d; /* 114e:5d48 je 0x1726d */
L1722a:
    TR(0x1722a); AL = RB(CS_, 0x6901); /* 114e:5d4a mov al, byte ptr cs:[0x6901] */
    TR(0x1722e); AL |= RB(CS_, 0x6906); /* 114e:5d4e or al, byte ptr cs:[0x6906] */
    TR(0x17233); if ((uint8_t)AL == 0) goto L1726d; /* 114e:5d53 je 0x1726d */
L17235:
    TR(0x17235); AX = RW(CS_, 0x68f0); /* 114e:5d55 mov ax, word ptr cs:[0x68f0] */
    TR(0x17239); WW(CS_, 0x8, AX); /* 114e:5d59 mov word ptr cs:[8], ax */
    TR(0x1723d); AX = RW(CS_, 0x68f8); /* 114e:5d5d mov ax, word ptr cs:[0x68f8] */
    TR(0x17241); WW(CS_, 0xa, AX); /* 114e:5d61 mov word ptr cs:[0xa], ax */
    TR(0x17245); AL = RB(CS_, 0x68f5); /* 114e:5d65 mov al, byte ptr cs:[0x68f5] */
    TR(0x17249); WB(CS_, 0xe, AL); /* 114e:5d69 mov byte ptr cs:[0xe], al */
    TR(0x1724d); AH = RB(CS_, 0x68ff); /* 114e:5d6d mov ah, byte ptr cs:[0x68ff] */
    TR(0x17252); WB(CS_, 0xf, AH); /* 114e:5d72 mov byte ptr cs:[0xf], ah */
    TR(0x17257); AX = SEG(0x20); /* 114e:5d77 mov ax, 0x20 */
    TR(0x1725a); WW(CS_, 0x69c9, AX); /* 114e:5d7a mov word ptr cs:[0x69c9], ax */
    TR(0x1725e); AX = 0x4000; /* 114e:5d7e mov ax, 0x4000 */
    TR(0x17261); WW(CS_, 0x69cb, AX); /* 114e:5d81 mov word ptr cs:[0x69cb], ax */
    TR(0x17265); PUSH(0x5d88); goto L15c35; /* 114e:5d85 call 0x15c35 */
L17268:
    TR(0x17268); { uint8_t a_ = RB(CS_, 0x6905); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6905, (uint8_t)(a_ >> n_)); } /* 114e:5d88 shr byte ptr cs:[0x6905], 1 */
L1726d:
    TR(0x1726d); /* 114e:5d8d test byte ptr cs:[0x691f], 0xff */
    TR(0x17273); if ((uint8_t)(RB(CS_, 0x691f) & 0xff) == 0) goto L172c0; /* 114e:5d93 je 0x172c0 */
L17275:
    TR(0x17275); /* 114e:5d95 test byte ptr cs:[0x6923], 0xff */
    TR(0x1727b); if ((uint8_t)(RB(CS_, 0x6923) & 0xff) == 0) goto L172c0; /* 114e:5d9b je 0x172c0 */
L1727d:
    TR(0x1727d); AL = RB(CS_, 0x6920); /* 114e:5d9d mov al, byte ptr cs:[0x6920] */
    TR(0x17281); AL |= RB(CS_, 0x6925); /* 114e:5da1 or al, byte ptr cs:[0x6925] */
    TR(0x17286); if ((uint8_t)AL == 0) goto L172c0; /* 114e:5da6 je 0x172c0 */
L17288:
    TR(0x17288); AX = RW(CS_, 0x690f); /* 114e:5da8 mov ax, word ptr cs:[0x690f] */
    TR(0x1728c); WW(CS_, 0x8, AX); /* 114e:5dac mov word ptr cs:[8], ax */
    TR(0x17290); AX = RW(CS_, 0x6917); /* 114e:5db0 mov ax, word ptr cs:[0x6917] */
    TR(0x17294); WW(CS_, 0xa, AX); /* 114e:5db4 mov word ptr cs:[0xa], ax */
    TR(0x17298); AL = RB(CS_, 0x6914); /* 114e:5db8 mov al, byte ptr cs:[0x6914] */
    TR(0x1729c); WB(CS_, 0xe, AL); /* 114e:5dbc mov byte ptr cs:[0xe], al */
    TR(0x172a0); AH = RB(CS_, 0x691e); /* 114e:5dc0 mov ah, byte ptr cs:[0x691e] */
    TR(0x172a5); WB(CS_, 0xf, AH); /* 114e:5dc5 mov byte ptr cs:[0xf], ah */
    TR(0x172aa); AX = SEG(0x20); /* 114e:5dca mov ax, 0x20 */
    TR(0x172ad); WW(CS_, 0x69c9, AX); /* 114e:5dcd mov word ptr cs:[0x69c9], ax */
    TR(0x172b1); AX = 0x4000; /* 114e:5dd1 mov ax, 0x4000 */
    TR(0x172b4); WW(CS_, 0x69cb, AX); /* 114e:5dd4 mov word ptr cs:[0x69cb], ax */
    TR(0x172b8); PUSH(0x5ddb); goto L15c35; /* 114e:5dd8 call 0x15c35 */
L172bb:
    TR(0x172bb); { uint8_t a_ = RB(CS_, 0x6924); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6924, (uint8_t)(a_ >> n_)); } /* 114e:5ddb shr byte ptr cs:[0x6924], 1 */
L172c0:
    TR(0x172c0); /* 114e:5de0 test byte ptr cs:[0x693e], 0xff */
    TR(0x172c6); if ((uint8_t)(RB(CS_, 0x693e) & 0xff) == 0) goto L17313; /* 114e:5de6 je 0x17313 */
L172c8:
    TR(0x172c8); /* 114e:5de8 test byte ptr cs:[0x6942], 0xff */
    TR(0x172ce); if ((uint8_t)(RB(CS_, 0x6942) & 0xff) == 0) goto L17313; /* 114e:5dee je 0x17313 */
L172d0:
    TR(0x172d0); AL = RB(CS_, 0x693f); /* 114e:5df0 mov al, byte ptr cs:[0x693f] */
    TR(0x172d4); AL |= RB(CS_, 0x6944); /* 114e:5df4 or al, byte ptr cs:[0x6944] */
    TR(0x172d9); if ((uint8_t)AL == 0) goto L17313; /* 114e:5df9 je 0x17313 */
L172db:
    TR(0x172db); AX = RW(CS_, 0x692e); /* 114e:5dfb mov ax, word ptr cs:[0x692e] */
    TR(0x172df); WW(CS_, 0x8, AX); /* 114e:5dff mov word ptr cs:[8], ax */
    TR(0x172e3); AX = RW(CS_, 0x6936); /* 114e:5e03 mov ax, word ptr cs:[0x6936] */
    TR(0x172e7); WW(CS_, 0xa, AX); /* 114e:5e07 mov word ptr cs:[0xa], ax */
    TR(0x172eb); AL = RB(CS_, 0x6933); /* 114e:5e0b mov al, byte ptr cs:[0x6933] */
    TR(0x172ef); WB(CS_, 0xe, AL); /* 114e:5e0f mov byte ptr cs:[0xe], al */
    TR(0x172f3); AH = RB(CS_, 0x693d); /* 114e:5e13 mov ah, byte ptr cs:[0x693d] */
    TR(0x172f8); WB(CS_, 0xf, AH); /* 114e:5e18 mov byte ptr cs:[0xf], ah */
    TR(0x172fd); AX = SEG(0x20); /* 114e:5e1d mov ax, 0x20 */
    TR(0x17300); WW(CS_, 0x69c9, AX); /* 114e:5e20 mov word ptr cs:[0x69c9], ax */
    TR(0x17304); AX = 0x4000; /* 114e:5e24 mov ax, 0x4000 */
    TR(0x17307); WW(CS_, 0x69cb, AX); /* 114e:5e27 mov word ptr cs:[0x69cb], ax */
    TR(0x1730b); PUSH(0x5e2e); goto L15c35; /* 114e:5e2b call 0x15c35 */
L1730e:
    TR(0x1730e); { uint8_t a_ = RB(CS_, 0x6943); unsigned n_ = 1 & 0x1f; WB(CS_, 0x6943, (uint8_t)(a_ >> n_)); } /* 114e:5e2e shr byte ptr cs:[0x6943], 1 */
L17313:
    TR(0x17313); AX = RW(CS_, 0x68fc); /* 114e:5e33 mov ax, word ptr cs:[0x68fc] */
    TR(0x17317); /* 114e:5e37 cmp ax, word ptr cs:[0x693a] */
    TR(0x1731c); if ((int16_t)AX > (int16_t)RW(CS_, 0x693a)) goto L17354; /* 114e:5e3c jg 0x17354 */
L1731e:
    TR(0x1731e); PUSH(0x5e41); goto L17586; /* 114e:5e3e call 0x17586 */
L17321:
    TR(0x17321); /* 114e:5e41 cmp byte ptr [0x9fcd], 0 */
    TR(0x17326); if (RB(DS_, 0x9fcd) != 0x0) goto L1732b; /* 114e:5e46 jne 0x1732b */
L17328:
    TR(0x17328); PUSH(0x5e4b); goto L1752d; /* 114e:5e48 call 0x1752d */
L1732b:
    TR(0x1732b); PUSH(0x5e4e); goto L173c9; /* 114e:5e4b call 0x173c9 */
L1732e:
    TR(0x1732e); PUSH(0x5e51); goto L17422; /* 114e:5e4e call 0x17422 */
L17331:
    TR(0x17331); /* 114e:5e51 cmp byte ptr [0x9fcd], 0 */
    TR(0x17336); if (RB(DS_, 0x9fcd) == 0x0) goto L17342; /* 114e:5e56 je 0x17342 */
L17338:
    TR(0x17338); /* 114e:5e58 cmp byte ptr [0x9fcd], 3 */
    TR(0x1733d); if (RB(DS_, 0x9fcd) == 0x3) goto L17342; /* 114e:5e5d je 0x17342 */
L1733f:
    TR(0x1733f); PUSH(0x5e62); goto L1752d; /* 114e:5e5f call 0x1752d */
L17342:
    TR(0x17342); PUSH(0x5e65); goto L1747b; /* 114e:5e62 call 0x1747b */
L17345:
    TR(0x17345); PUSH(0x5e68); goto L174d4; /* 114e:5e65 call 0x174d4 */
L17348:
    TR(0x17348); /* 114e:5e68 cmp byte ptr [0x9fcd], 3 */
    TR(0x1734d); if (RB(DS_, 0x9fcd) != 0x3) goto L17352; /* 114e:5e6d jne 0x17352 */
L1734f:
    TR(0x1734f); PUSH(0x5e72); goto L1752d; /* 114e:5e6f call 0x1752d */
L17352:
    TR(0x17352); goto L17388; /* 114e:5e72 jmp 0x17388 */
L17354:
    TR(0x17354); PUSH(0x5e77); goto L17586; /* 114e:5e74 call 0x17586 */
L17357:
    TR(0x17357); /* 114e:5e77 cmp byte ptr [0x9fcd], 0 */
    TR(0x1735c); if (RB(DS_, 0x9fcd) != 0x0) goto L17361; /* 114e:5e7c jne 0x17361 */
L1735e:
    TR(0x1735e); PUSH(0x5e81); goto L1752d; /* 114e:5e7e call 0x1752d */
L17361:
    TR(0x17361); PUSH(0x5e84); goto L1747b; /* 114e:5e81 call 0x1747b */
L17364:
    TR(0x17364); PUSH(0x5e87); goto L174d4; /* 114e:5e84 call 0x174d4 */
L17367:
    TR(0x17367); /* 114e:5e87 cmp byte ptr [0x9fcd], 0 */
    TR(0x1736c); if (RB(DS_, 0x9fcd) == 0x0) goto L17378; /* 114e:5e8c je 0x17378 */
    TR(0x1736e); /* 114e:5e8e cmp byte ptr [0x9fcd], 3 */
    TR(0x17373); if (RB(DS_, 0x9fcd) == 0x3) goto L17378; /* 114e:5e93 je 0x17378 */
    TR(0x17375); PUSH(0x5e98); goto L1752d; /* 114e:5e95 call 0x1752d */
L17378:
    TR(0x17378); PUSH(0x5e9b); goto L173c9; /* 114e:5e98 call 0x173c9 */
L1737b:
    TR(0x1737b); PUSH(0x5e9e); goto L17422; /* 114e:5e9b call 0x17422 */
L1737e:
    TR(0x1737e); /* 114e:5e9e cmp byte ptr [0x9fcd], 3 */
    TR(0x17383); if (RB(DS_, 0x9fcd) != 0x3) goto L17388; /* 114e:5ea3 jne 0x17388 */
    TR(0x17385); PUSH(0x5ea8); goto L1752d; /* 114e:5ea5 call 0x1752d */
L17388:
    TR(0x17388); DX = 0x3da; /* 114e:5ea8 mov dx, 0x3da */
L1738b:
    TR(0x1738b); AL = io_in(DX); /* 114e:5eab in al, dx */
    TR(0x1738c); AL &= 0x8; /* 114e:5eac and al, 8 */
    TR(0x1738e); if ((uint8_t)AL == 0) goto L1738b; /* 114e:5eae je 0x1738b */
L17390:
    TR(0x17390); AX = RW(CS_, 0x68d7); /* 114e:5eb0 mov ax, word ptr cs:[0x68d7] */
    TR(0x17394); /* 114e:5eb4 cmp ax, word ptr cs:[0x6915] */
    TR(0x17399); if ((int16_t)AX < (int16_t)RW(CS_, 0x6915)) goto L173b2; /* 114e:5eb9 jl 0x173b2 */
L1739b:
    TR(0x1739b); PUSH(0x5ebe); goto L1779f; /* 114e:5ebb call 0x1779f */
L1739e:
    TR(0x1739e); PUSH(0x5ec1); goto L17b1a; /* 114e:5ebe call 0x17b1a */
L173a1:
    TR(0x173a1); PUSH(0x5ec4); goto L17c43; /* 114e:5ec1 call 0x17c43 */
L173a4:
    TR(0x173a4); PUSH(0x5ec7); goto L178c8; /* 114e:5ec4 call 0x178c8 */
L173a7:
    TR(0x173a7); PUSH(0x5eca); goto L179f1; /* 114e:5ec7 call 0x179f1 */
L173aa:
    TR(0x173aa); PUSH(0x5ecd); goto L17676; /* 114e:5eca call 0x17676 */
L173ad:
    TR(0x173ad); PUSH(0x5ed0); goto L175df; /* 114e:5ecd call 0x175df */
L173b0:
    TR(0x173b0); SI = POP(); /* 114e:5ed0 pop si */
    TR(0x173b1); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5ed1 ret  */
L173b2:
    TR(0x173b2); PUSH(0x5ed5); goto L1779f; /* 114e:5ed2 call 0x1779f */
L173b5:
    TR(0x173b5); PUSH(0x5ed8); goto L178c8; /* 114e:5ed5 call 0x178c8 */
L173b8:
    TR(0x173b8); PUSH(0x5edb); goto L179f1; /* 114e:5ed8 call 0x179f1 */
L173bb:
    TR(0x173bb); PUSH(0x5ede); goto L17b1a; /* 114e:5edb call 0x17b1a */
L173be:
    TR(0x173be); PUSH(0x5ee1); goto L17c43; /* 114e:5ede call 0x17c43 */
L173c1:
    TR(0x173c1); PUSH(0x5ee4); goto L17676; /* 114e:5ee1 call 0x17676 */
L173c4:
    TR(0x173c4); PUSH(0x5ee7); goto L175df; /* 114e:5ee4 call 0x175df */
L173c7:
    TR(0x173c7); SI = POP(); /* 114e:5ee7 pop si */
    TR(0x173c8); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5ee8 ret  */

/* ---- f_114e_5ee9 */
L173c9:
    TR(0x173c9); { uint8_t a_ = RB(CS_, 0x68e4), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5ee9 test byte ptr cs:[0x68e4], 0xff */
    TR(0x173cf); if (ZF) goto L17421; /* 114e:5eef je 0x17421 */
L173d1:
    TR(0x173d1); AL = RB(CS_, 0x68e3); /* 114e:5ef1 mov al, byte ptr cs:[0x68e3] */
    TR(0x173d5); { uint8_t a_ = AL, b_ = RB(CS_, 0x68e7); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5ef5 or al, byte ptr cs:[0x68e7] */
    TR(0x173da); if (ZF) goto L17421; /* 114e:5efa je 0x17421 */
L173dc:
    TR(0x173dc); AX = RW(CS_, 0x68cb); /* 114e:5efc mov ax, word ptr cs:[0x68cb] */
    TR(0x173e0); WW(CS_, 0x8, AX); /* 114e:5f00 mov word ptr cs:[8], ax */
    TR(0x173e4); AX = RW(CS_, 0x68d3); /* 114e:5f04 mov ax, word ptr cs:[0x68d3] */
    TR(0x173e8); WW(CS_, 0xc, AX); /* 114e:5f08 mov word ptr cs:[0xc], ax */
    TR(0x173ec); AX = RW(CS_, 0x68d7); /* 114e:5f0c mov ax, word ptr cs:[0x68d7] */
    TR(0x173f0); WW(CS_, 0xa, AX); /* 114e:5f10 mov word ptr cs:[0xa], ax */
    TR(0x173f4); AL = RB(CS_, 0x68d5); /* 114e:5f14 mov al, byte ptr cs:[0x68d5] */
    TR(0x173f8); WB(CS_, 0xe, AL); /* 114e:5f18 mov byte ptr cs:[0xe], al */
    TR(0x173fc); AH = RB(CS_, 0x68df); /* 114e:5f1c mov ah, byte ptr cs:[0x68df] */
    TR(0x17401); WB(CS_, 0xf, AH); /* 114e:5f21 mov byte ptr cs:[0xf], ah */
    TR(0x17406); DI = RW(CS_, 0x68c9); /* 114e:5f26 mov di, word ptr cs:[0x68c9] */
    TR(0x1740b); AX = SEG(0x20); /* 114e:5f2b mov ax, 0x20 */
    TR(0x1740e); WW(CS_, 0x69c9, AX); /* 114e:5f2e mov word ptr cs:[0x69c9], ax */
    TR(0x17412); AX = 0x4000; /* 114e:5f32 mov ax, 0x4000 */
    TR(0x17415); WW(CS_, 0x69cb, AX); /* 114e:5f35 mov word ptr cs:[0x69cb], ax */
    TR(0x17419); PUSH(0x5f3c); goto L15811; /* 114e:5f39 call 0x15811 */
L1741c:
    TR(0x1741c); { uint8_t a_ = RB(CS_, 0x68e6); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x68e6, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:5f3c shr byte ptr cs:[0x68e6], 1 */
L17421:
    TR(0x17421); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5f41 ret  */

/* ---- f_114e_5f42 */
L17422:
    TR(0x17422); { uint8_t a_ = RB(CS_, 0x6903), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5f42 test byte ptr cs:[0x6903], 0xff */
    TR(0x17428); if (ZF) goto L1747a; /* 114e:5f48 je 0x1747a */
L1742a:
    TR(0x1742a); AL = RB(CS_, 0x6902); /* 114e:5f4a mov al, byte ptr cs:[0x6902] */
    TR(0x1742e); { uint8_t a_ = AL, b_ = RB(CS_, 0x6906); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5f4e or al, byte ptr cs:[0x6906] */
    TR(0x17433); if (ZF) goto L1747a; /* 114e:5f53 je 0x1747a */
L17435:
    TR(0x17435); AX = RW(CS_, 0x68ea); /* 114e:5f55 mov ax, word ptr cs:[0x68ea] */
    TR(0x17439); WW(CS_, 0x8, AX); /* 114e:5f59 mov word ptr cs:[8], ax */
    TR(0x1743d); AX = RW(CS_, 0x68f2); /* 114e:5f5d mov ax, word ptr cs:[0x68f2] */
    TR(0x17441); WW(CS_, 0xc, AX); /* 114e:5f61 mov word ptr cs:[0xc], ax */
    TR(0x17445); AX = RW(CS_, 0x68f6); /* 114e:5f65 mov ax, word ptr cs:[0x68f6] */
    TR(0x17449); WW(CS_, 0xa, AX); /* 114e:5f69 mov word ptr cs:[0xa], ax */
    TR(0x1744d); AL = RB(CS_, 0x68f4); /* 114e:5f6d mov al, byte ptr cs:[0x68f4] */
    TR(0x17451); WB(CS_, 0xe, AL); /* 114e:5f71 mov byte ptr cs:[0xe], al */
    TR(0x17455); AH = RB(CS_, 0x68fe); /* 114e:5f75 mov ah, byte ptr cs:[0x68fe] */
    TR(0x1745a); WB(CS_, 0xf, AH); /* 114e:5f7a mov byte ptr cs:[0xf], ah */
    TR(0x1745f); DI = RW(CS_, 0x68e8); /* 114e:5f7f mov di, word ptr cs:[0x68e8] */
    TR(0x17464); AX = SEG(0x20); /* 114e:5f84 mov ax, 0x20 */
    TR(0x17467); WW(CS_, 0x69c9, AX); /* 114e:5f87 mov word ptr cs:[0x69c9], ax */
    TR(0x1746b); AX = 0x4000; /* 114e:5f8b mov ax, 0x4000 */
    TR(0x1746e); WW(CS_, 0x69cb, AX); /* 114e:5f8e mov word ptr cs:[0x69cb], ax */
    TR(0x17472); PUSH(0x5f95); goto L15811; /* 114e:5f92 call 0x15811 */
L17475:
    TR(0x17475); { uint8_t a_ = RB(CS_, 0x6905); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x6905, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:5f95 shr byte ptr cs:[0x6905], 1 */
L1747a:
    TR(0x1747a); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5f9a ret  */

/* ---- f_114e_5f9b */
L1747b:
    TR(0x1747b); { uint8_t a_ = RB(CS_, 0x6922), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5f9b test byte ptr cs:[0x6922], 0xff */
    TR(0x17481); if (ZF) goto L174d3; /* 114e:5fa1 je 0x174d3 */
L17483:
    TR(0x17483); AL = RB(CS_, 0x6921); /* 114e:5fa3 mov al, byte ptr cs:[0x6921] */
    TR(0x17487); { uint8_t a_ = AL, b_ = RB(CS_, 0x6925); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5fa7 or al, byte ptr cs:[0x6925] */
    TR(0x1748c); if (ZF) goto L174d3; /* 114e:5fac je 0x174d3 */
L1748e:
    TR(0x1748e); AX = RW(CS_, 0x6909); /* 114e:5fae mov ax, word ptr cs:[0x6909] */
    TR(0x17492); WW(CS_, 0x8, AX); /* 114e:5fb2 mov word ptr cs:[8], ax */
    TR(0x17496); AX = RW(CS_, 0x6911); /* 114e:5fb6 mov ax, word ptr cs:[0x6911] */
    TR(0x1749a); WW(CS_, 0xc, AX); /* 114e:5fba mov word ptr cs:[0xc], ax */
    TR(0x1749e); AX = RW(CS_, 0x6915); /* 114e:5fbe mov ax, word ptr cs:[0x6915] */
    TR(0x174a2); WW(CS_, 0xa, AX); /* 114e:5fc2 mov word ptr cs:[0xa], ax */
    TR(0x174a6); AL = RB(CS_, 0x6913); /* 114e:5fc6 mov al, byte ptr cs:[0x6913] */
    TR(0x174aa); WB(CS_, 0xe, AL); /* 114e:5fca mov byte ptr cs:[0xe], al */
    TR(0x174ae); AH = RB(CS_, 0x691d); /* 114e:5fce mov ah, byte ptr cs:[0x691d] */
    TR(0x174b3); WB(CS_, 0xf, AH); /* 114e:5fd3 mov byte ptr cs:[0xf], ah */
    TR(0x174b8); DI = RW(CS_, 0x6907); /* 114e:5fd8 mov di, word ptr cs:[0x6907] */
    TR(0x174bd); AX = SEG(0x20); /* 114e:5fdd mov ax, 0x20 */
    TR(0x174c0); WW(CS_, 0x69c9, AX); /* 114e:5fe0 mov word ptr cs:[0x69c9], ax */
    TR(0x174c4); AX = 0x4000; /* 114e:5fe4 mov ax, 0x4000 */
    TR(0x174c7); WW(CS_, 0x69cb, AX); /* 114e:5fe7 mov word ptr cs:[0x69cb], ax */
    TR(0x174cb); PUSH(0x5fee); goto L15811; /* 114e:5feb call 0x15811 */
L174ce:
    TR(0x174ce); { uint8_t a_ = RB(CS_, 0x6924); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x6924, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:5fee shr byte ptr cs:[0x6924], 1 */
L174d3:
    TR(0x174d3); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:5ff3 ret  */

/* ---- f_114e_5ff4 */
L174d4:
    TR(0x174d4); { uint8_t a_ = RB(CS_, 0x6941), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:5ff4 test byte ptr cs:[0x6941], 0xff */
    TR(0x174da); if (ZF) goto L1752c; /* 114e:5ffa je 0x1752c */
L174dc:
    TR(0x174dc); AL = RB(CS_, 0x6940); /* 114e:5ffc mov al, byte ptr cs:[0x6940] */
    TR(0x174e0); { uint8_t a_ = AL, b_ = RB(CS_, 0x6944); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:6000 or al, byte ptr cs:[0x6944] */
    TR(0x174e5); if (ZF) goto L1752c; /* 114e:6005 je 0x1752c */
L174e7:
    TR(0x174e7); AX = RW(CS_, 0x6928); /* 114e:6007 mov ax, word ptr cs:[0x6928] */
    TR(0x174eb); WW(CS_, 0x8, AX); /* 114e:600b mov word ptr cs:[8], ax */
    TR(0x174ef); AX = RW(CS_, 0x6930); /* 114e:600f mov ax, word ptr cs:[0x6930] */
    TR(0x174f3); WW(CS_, 0xc, AX); /* 114e:6013 mov word ptr cs:[0xc], ax */
    TR(0x174f7); AX = RW(CS_, 0x6934); /* 114e:6017 mov ax, word ptr cs:[0x6934] */
    TR(0x174fb); WW(CS_, 0xa, AX); /* 114e:601b mov word ptr cs:[0xa], ax */
    TR(0x174ff); AL = RB(CS_, 0x6932); /* 114e:601f mov al, byte ptr cs:[0x6932] */
    TR(0x17503); WB(CS_, 0xe, AL); /* 114e:6023 mov byte ptr cs:[0xe], al */
    TR(0x17507); AH = RB(CS_, 0x693c); /* 114e:6027 mov ah, byte ptr cs:[0x693c] */
    TR(0x1750c); WB(CS_, 0xf, AH); /* 114e:602c mov byte ptr cs:[0xf], ah */
    TR(0x17511); DI = RW(CS_, 0x6926); /* 114e:6031 mov di, word ptr cs:[0x6926] */
    TR(0x17516); AX = SEG(0x20); /* 114e:6036 mov ax, 0x20 */
    TR(0x17519); WW(CS_, 0x69c9, AX); /* 114e:6039 mov word ptr cs:[0x69c9], ax */
    TR(0x1751d); AX = 0x4000; /* 114e:603d mov ax, 0x4000 */
    TR(0x17520); WW(CS_, 0x69cb, AX); /* 114e:6040 mov word ptr cs:[0x69cb], ax */
    TR(0x17524); PUSH(0x6047); goto L15811; /* 114e:6044 call 0x15811 */
L17527:
    TR(0x17527); { uint8_t a_ = RB(CS_, 0x6943); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x6943, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:6047 shr byte ptr cs:[0x6943], 1 */
L1752c:
    TR(0x1752c); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:604c ret  */

/* ---- f_114e_604d */
L1752d:
    TR(0x1752d); { uint8_t a_ = RB(CS_, 0x6986), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:604d test byte ptr cs:[0x6986], 0xff */
    TR(0x17533); if (ZF) goto L17585; /* 114e:6053 je 0x17585 */
L17535:
    TR(0x17535); AL = RB(CS_, 0x696e); /* 114e:6055 mov al, byte ptr cs:[0x696e] */
    TR(0x17539); { uint8_t a_ = AL, b_ = RB(CS_, 0x6989); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:6059 or al, byte ptr cs:[0x6989] */
    TR(0x1753e); if (ZF) goto L17585; /* 114e:605e je 0x17585 */
L17540:
    TR(0x17540); AX = RW(CS_, 0x6975); /* 114e:6060 mov ax, word ptr cs:[0x6975] */
    TR(0x17544); WW(CS_, 0x8, AX); /* 114e:6064 mov word ptr cs:[8], ax */
    TR(0x17548); AX = RW(CS_, 0x696f); /* 114e:6068 mov ax, word ptr cs:[0x696f] */
    TR(0x1754c); WW(CS_, 0xc, AX); /* 114e:606c mov word ptr cs:[0xc], ax */
    TR(0x17550); AX = RW(CS_, 0x697d); /* 114e:6070 mov ax, word ptr cs:[0x697d] */
    TR(0x17554); WW(CS_, 0xa, AX); /* 114e:6074 mov word ptr cs:[0xa], ax */
    TR(0x17558); AL = RB(CS_, 0x6971); /* 114e:6078 mov al, byte ptr cs:[0x6971] */
    TR(0x1755c); WB(CS_, 0xe, AL); /* 114e:607c mov byte ptr cs:[0xe], al */
    TR(0x17560); AH = RB(CS_, 0x6972); /* 114e:6080 mov ah, byte ptr cs:[0x6972] */
    TR(0x17565); WB(CS_, 0xf, AH); /* 114e:6085 mov byte ptr cs:[0xf], ah */
    TR(0x1756a); DI = RW(CS_, 0x696b); /* 114e:608a mov di, word ptr cs:[0x696b] */
    TR(0x1756f); AX = SEG(0x20); /* 114e:608f mov ax, 0x20 */
    TR(0x17572); WW(CS_, 0x69c9, AX); /* 114e:6092 mov word ptr cs:[0x69c9], ax */
    TR(0x17576); AX = 0x4000; /* 114e:6096 mov ax, 0x4000 */
    TR(0x17579); WW(CS_, 0x69cb, AX); /* 114e:6099 mov word ptr cs:[0x69cb], ax */
    TR(0x1757d); PUSH(0x60a0); goto L15811; /* 114e:609d call 0x15811 */
L17580:
    TR(0x17580); { uint8_t a_ = RB(CS_, 0x6988); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x6988, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:60a0 shr byte ptr cs:[0x6988], 1 */
L17585:
    TR(0x17585); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:60a5 ret  */

/* ---- f_114e_60a6 */
L17586:
    TR(0x17586); { uint8_t a_ = RB(CS_, 0x69c4), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:60a6 test byte ptr cs:[0x69c4], 0xff */
    TR(0x1758c); if (ZF) goto L175de; /* 114e:60ac je 0x175de */
L1758e:
    TR(0x1758e); AL = RB(CS_, 0x69ac); /* 114e:60ae mov al, byte ptr cs:[0x69ac] */
    TR(0x17592); { uint8_t a_ = AL, b_ = RB(CS_, 0x69c7); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:60b2 or al, byte ptr cs:[0x69c7] */
    TR(0x17597); if (ZF) goto L175de; /* 114e:60b7 je 0x175de */
L17599:
    TR(0x17599); AX = RW(CS_, 0x69b3); /* 114e:60b9 mov ax, word ptr cs:[0x69b3] */
    TR(0x1759d); WW(CS_, 0x8, AX); /* 114e:60bd mov word ptr cs:[8], ax */
    TR(0x175a1); AX = RW(CS_, 0x69ad); /* 114e:60c1 mov ax, word ptr cs:[0x69ad] */
    TR(0x175a5); WW(CS_, 0xc, AX); /* 114e:60c5 mov word ptr cs:[0xc], ax */
    TR(0x175a9); AX = RW(CS_, 0x69bb); /* 114e:60c9 mov ax, word ptr cs:[0x69bb] */
    TR(0x175ad); WW(CS_, 0xa, AX); /* 114e:60cd mov word ptr cs:[0xa], ax */
    TR(0x175b1); AL = RB(CS_, 0x69af); /* 114e:60d1 mov al, byte ptr cs:[0x69af] */
    TR(0x175b5); WB(CS_, 0xe, AL); /* 114e:60d5 mov byte ptr cs:[0xe], al */
    TR(0x175b9); AH = RB(CS_, 0x69b0); /* 114e:60d9 mov ah, byte ptr cs:[0x69b0] */
    TR(0x175be); WB(CS_, 0xf, AH); /* 114e:60de mov byte ptr cs:[0xf], ah */
    TR(0x175c3); DI = RW(CS_, 0x69a9); /* 114e:60e3 mov di, word ptr cs:[0x69a9] */
    TR(0x175c8); AX = SEG(0x20); /* 114e:60e8 mov ax, 0x20 */
    TR(0x175cb); WW(CS_, 0x69c9, AX); /* 114e:60eb mov word ptr cs:[0x69c9], ax */
    TR(0x175cf); AX = 0x4000; /* 114e:60ef mov ax, 0x4000 */
    TR(0x175d2); WW(CS_, 0x69cb, AX); /* 114e:60f2 mov word ptr cs:[0x69cb], ax */
    TR(0x175d6); PUSH(0x60f9); goto L15811; /* 114e:60f6 call 0x15811 */
L175d9:
    TR(0x175d9); { uint8_t a_ = RB(CS_, 0x69c6); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x69c6, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:60f9 shr byte ptr cs:[0x69c6], 1 */
L175de:
    TR(0x175de); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:60fe ret  */

/* ---- f_114e_60ff */
L175df:
    TR(0x175df); { uint8_t a_ = RB(CS_, 0x69a5), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:60ff test byte ptr cs:[0x69a5], 0xff */
    TR(0x175e5); if (ZF) goto L175f2; /* 114e:6105 je 0x175f2 */
L175e7:
    TR(0x175e7); AL = RB(CS_, 0x698d); /* 114e:6107 mov al, byte ptr cs:[0x698d] */
    TR(0x175eb); { uint8_t a_ = AL, b_ = RB(CS_, 0x69a8); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:610b or al, byte ptr cs:[0x69a8] */
    TR(0x175f0); if (!ZF) goto L175f3; /* 114e:6110 jne 0x175f3 */
L175f2:
    TR(0x175f2); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6112 ret  */
L175f3:
    TR(0x175f3); AX = RW(CS_, 0x6994); /* 114e:6113 mov ax, word ptr cs:[0x6994] */
    TR(0x175f7); WW(CS_, 0x8, AX); /* 114e:6117 mov word ptr cs:[8], ax */
    TR(0x175fb); AX = RW(CS_, 0x698e); /* 114e:611b mov ax, word ptr cs:[0x698e] */
    TR(0x175ff); WW(CS_, 0xc, AX); /* 114e:611f mov word ptr cs:[0xc], ax */
    TR(0x17603); AX = RW(CS_, 0x699c); /* 114e:6123 mov ax, word ptr cs:[0x699c] */
    TR(0x17607); WW(CS_, 0xa, AX); /* 114e:6127 mov word ptr cs:[0xa], ax */
    TR(0x1760b); AL = RB(CS_, 0x6990); /* 114e:612b mov al, byte ptr cs:[0x6990] */
    TR(0x1760f); WB(CS_, 0xe, AL); /* 114e:612f mov byte ptr cs:[0xe], al */
    TR(0x17613); AH = RB(CS_, 0x6991); /* 114e:6133 mov ah, byte ptr cs:[0x6991] */
    TR(0x17618); WB(CS_, 0xf, AH); /* 114e:6138 mov byte ptr cs:[0xf], ah */
    TR(0x1761d); DI = RW(CS_, 0x698a); /* 114e:613d mov di, word ptr cs:[0x698a] */
    TR(0x17622); AX = 0xb800; /* 114e:6142 mov ax, 0xb800 */
    TR(0x17625); WW(CS_, 0x69c9, AX); /* 114e:6145 mov word ptr cs:[0x69c9], ax */
    TR(0x17629); AX = 0; /* 114e:6149 sub ax, ax */
    TR(0x1762b); WW(CS_, 0x69cb, AX); /* 114e:614b mov word ptr cs:[0x69cb], ax */
    TR(0x1762f); PUSH(0x6152); goto L15811; /* 114e:614f call 0x15811 */
L17632:
    TR(0x17632); { uint8_t a_ = RB(CS_, 0x69a7); unsigned n_ = 1 & 0x1f;   if (n_) { uint8_t r_ = (uint8_t)(a_ >> n_);     WB(CS_, 0x69a7, r_);     CF = n_ <= 8 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);     SF = (r_ >> 7) & 1;     OF = (a_ >> 7) & 1;   } } /* 114e:6152 shr byte ptr cs:[0x69a7], 1 */
    TR(0x17637); WB(CS_, 0x69a6, 0x1); /* 114e:6157 mov byte ptr cs:[0x69a6], 1 */
    TR(0x1763d); /* 114e:615d nop  */
    TR(0x1763e); WB(CS_, 0x69a4, 0x1); /* 114e:615e mov byte ptr cs:[0x69a4], 1 */
    TR(0x17644); /* 114e:6164 nop  */
    TR(0x17645); AX = RW(CS_, 0x6994); /* 114e:6165 mov ax, word ptr cs:[0x6994] */
    TR(0x17649); WW(CS_, 0x6996, AX); /* 114e:6169 mov word ptr cs:[0x6996], ax */
    TR(0x1764d); AL = RB(CS_, 0x6990); /* 114e:616d mov al, byte ptr cs:[0x6990] */
    TR(0x17651); WB(CS_, 0x6992, AL); /* 114e:6171 mov byte ptr cs:[0x6992], al */
    TR(0x17655); AX = RW(CS_, 0x6998); /* 114e:6175 mov ax, word ptr cs:[0x6998] */
    TR(0x17659); WW(CS_, 0x699a, AX); /* 114e:6179 mov word ptr cs:[0x699a], ax */
    TR(0x1765d); AX = RW(CS_, 0x699c); /* 114e:617d mov ax, word ptr cs:[0x699c] */
    TR(0x17661); WW(CS_, 0x699e, AX); /* 114e:6181 mov word ptr cs:[0x699e], ax */
    TR(0x17665); AL = RB(CS_, 0x6991); /* 114e:6185 mov al, byte ptr cs:[0x6991] */
    TR(0x17669); WB(CS_, 0x6993, AL); /* 114e:6189 mov byte ptr cs:[0x6993], al */
    TR(0x1766d); AX = RW(CS_, 0x69a0); /* 114e:618d mov ax, word ptr cs:[0x69a0] */
    TR(0x17671); WW(CS_, 0x69a2, AX); /* 114e:6191 mov word ptr cs:[0x69a2], ax */
    TR(0x17675); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6195 ret  */

/* ---- f_114e_6196 */
L17676:
    TR(0x17676); { uint8_t a_ = RB(CS_, 0x6988), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:6196 test byte ptr cs:[0x6988], 0xff */
    TR(0x1767c); if (!ZF) goto L176c7; /* 114e:619c jne 0x176c7 */
L1767e:
    TR(0x1767e); AL = RB(CS_, 0x696e); /* 114e:619e mov al, byte ptr cs:[0x696e] */
    TR(0x17682); AL |= RB(CS_, 0x6989); /* 114e:61a2 or al, byte ptr cs:[0x6989] */
    TR(0x17687); AL &= RB(CS_, 0x6986); /* 114e:61a7 and al, byte ptr cs:[0x6986] */
    TR(0x1768c); if ((uint8_t)AL != 0) goto L176c8; /* 114e:61ac jne 0x176c8 */
L1768e:
    TR(0x1768e); AX = RW(CS_, 0x6977); /* 114e:61ae mov ax, word ptr cs:[0x6977] */
    TR(0x17692); WW(CS_, 0x69cd, AX); /* 114e:61b2 mov word ptr cs:[0x69cd], ax */
    TR(0x17696); AX = RW(CS_, 0x697f); /* 114e:61b6 mov ax, word ptr cs:[0x697f] */
    TR(0x1769a); WW(CS_, 0x69cf, AX); /* 114e:61ba mov word ptr cs:[0x69cf], ax */
    TR(0x1769e); AX = RW(CS_, 0x697b); /* 114e:61be mov ax, word ptr cs:[0x697b] */
    TR(0x176a2); AX -= RW(CS_, 0x6977); /* 114e:61c2 sub ax, word ptr cs:[0x6977] */
    TR(0x176a7); AX++; /* 114e:61c7 inc ax */
    TR(0x176a8); WB(CS_, 0x69d1, AL); /* 114e:61c8 mov byte ptr cs:[0x69d1], al */
    TR(0x176ac); AH = RB(CS_, 0x6974); /* 114e:61cc mov ah, byte ptr cs:[0x6974] */
    TR(0x176b1); WB(CS_, 0x69d2, AH); /* 114e:61d1 mov byte ptr cs:[0x69d2], ah */
    TR(0x176b6); PUSH(0x61d9); goto L17d6c; /* 114e:61d6 call 0x17d6c */
L176b9:
    TR(0x176b9); WB(CS_, 0x6987, 0x0); /* 114e:61d9 mov byte ptr cs:[0x6987], 0 */
    TR(0x176bf); /* 114e:61df nop  */
    TR(0x176c0); WB(CS_, 0x6985, 0x0); /* 114e:61e0 mov byte ptr cs:[0x6985], 0 */
    TR(0x176c6); /* 114e:61e6 nop  */
L176c7:
    TR(0x176c7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:61e7 ret  */
L176c8:
    TR(0x176c8); /* 114e:61e8 test byte ptr cs:[0x6985], 0xff */
    TR(0x176ce); if ((uint8_t)(RB(CS_, 0x6985) & 0xff) == 0) goto L17735; /* 114e:61ee je 0x17735 */
L176d0:
    TR(0x176d0); AL = RB(CS_, 0x696d); /* 114e:61f0 mov al, byte ptr cs:[0x696d] */
    TR(0x176d4); AL |= RB(CS_, 0x6989); /* 114e:61f4 or al, byte ptr cs:[0x6989] */
    TR(0x176d9); if ((uint8_t)AL == 0) goto L17735; /* 114e:61f9 je 0x17735 */
L176db:
    TR(0x176db); AX = RW(CS_, 0x6975); /* 114e:61fb mov ax, word ptr cs:[0x6975] */
    TR(0x176df); /* 114e:61ff cmp ax, word ptr cs:[0x6977] */
    TR(0x176e4); if ((int16_t)AX < (int16_t)RW(CS_, 0x6977)) goto L176ea; /* 114e:6204 jl 0x176ea */
L176e6:
    TR(0x176e6); AX = RW(CS_, 0x6977); /* 114e:6206 mov ax, word ptr cs:[0x6977] */
L176ea:
    TR(0x176ea); WW(CS_, 0x69cd, AX); /* 114e:620a mov word ptr cs:[0x69cd], ax */
    TR(0x176ee); BX = RW(CS_, 0x6979); /* 114e:620e mov bx, word ptr cs:[0x6979] */
    TR(0x176f3); /* 114e:6213 cmp bx, word ptr cs:[0x697b] */
    TR(0x176f8); if ((int16_t)BX > (int16_t)RW(CS_, 0x697b)) goto L176ff; /* 114e:6218 jg 0x176ff */
L176fa:
    TR(0x176fa); BX = RW(CS_, 0x697b); /* 114e:621a mov bx, word ptr cs:[0x697b] */
L176ff:
    TR(0x176ff); BX -= AX; /* 114e:621f sub bx, ax */
    TR(0x17701); BX++; /* 114e:6221 inc bx */
    TR(0x17702); WB(CS_, 0x69d1, BL); /* 114e:6222 mov byte ptr cs:[0x69d1], bl */
    TR(0x17707); AX = RW(CS_, 0x697d); /* 114e:6227 mov ax, word ptr cs:[0x697d] */
    TR(0x1770b); /* 114e:622b cmp ax, word ptr cs:[0x697f] */
    TR(0x17710); if ((int16_t)AX < (int16_t)RW(CS_, 0x697f)) goto L17716; /* 114e:6230 jl 0x17716 */
L17712:
    TR(0x17712); AX = RW(CS_, 0x697f); /* 114e:6232 mov ax, word ptr cs:[0x697f] */
L17716:
    TR(0x17716); WW(CS_, 0x69cf, AX); /* 114e:6236 mov word ptr cs:[0x69cf], ax */
    TR(0x1771a); BX = RW(CS_, 0x6981); /* 114e:623a mov bx, word ptr cs:[0x6981] */
    TR(0x1771f); /* 114e:623f cmp bx, word ptr cs:[0x6983] */
    TR(0x17724); if ((int16_t)BX > (int16_t)RW(CS_, 0x6983)) goto L1772b; /* 114e:6244 jg 0x1772b */
L17726:
    TR(0x17726); BX = RW(CS_, 0x6983); /* 114e:6246 mov bx, word ptr cs:[0x6983] */
L1772b:
    TR(0x1772b); BX -= AX; /* 114e:624b sub bx, ax */
    TR(0x1772d); BX++; /* 114e:624d inc bx */
    TR(0x1772e); WB(CS_, 0x69d2, BL); /* 114e:624e mov byte ptr cs:[0x69d2], bl */
    TR(0x17733); goto L1775d; /* 114e:6253 jmp 0x1775d */
L17735:
    TR(0x17735); AX = RW(CS_, 0x6975); /* 114e:6255 mov ax, word ptr cs:[0x6975] */
    TR(0x17739); WW(CS_, 0x69cd, AX); /* 114e:6259 mov word ptr cs:[0x69cd], ax */
    TR(0x1773d); AX = RW(CS_, 0x697d); /* 114e:625d mov ax, word ptr cs:[0x697d] */
    TR(0x17741); WW(CS_, 0x69cf, AX); /* 114e:6261 mov word ptr cs:[0x69cf], ax */
    TR(0x17745); AX = RW(CS_, 0x6979); /* 114e:6265 mov ax, word ptr cs:[0x6979] */
    TR(0x17749); AX -= RW(CS_, 0x6975); /* 114e:6269 sub ax, word ptr cs:[0x6975] */
    TR(0x1774e); AX++; /* 114e:626e inc ax */
    TR(0x1774f); WB(CS_, 0x69d1, AL); /* 114e:626f mov byte ptr cs:[0x69d1], al */
    TR(0x17753); AH = RB(CS_, 0x6972); /* 114e:6273 mov ah, byte ptr cs:[0x6972] */
    TR(0x17758); WB(CS_, 0x69d2, AH); /* 114e:6278 mov byte ptr cs:[0x69d2], ah */
L1775d:
    TR(0x1775d); PUSH(0x6280); goto L17d6c; /* 114e:627d call 0x17d6c */
L17760:
    TR(0x17760); WB(CS_, 0x6987, 0x1); /* 114e:6280 mov byte ptr cs:[0x6987], 1 */
    TR(0x17766); /* 114e:6286 nop  */
    TR(0x17767); WB(CS_, 0x6985, 0x1); /* 114e:6287 mov byte ptr cs:[0x6985], 1 */
    TR(0x1776d); /* 114e:628d nop  */
    TR(0x1776e); AX = RW(CS_, 0x6975); /* 114e:628e mov ax, word ptr cs:[0x6975] */
    TR(0x17772); WW(CS_, 0x6977, AX); /* 114e:6292 mov word ptr cs:[0x6977], ax */
    TR(0x17776); AL = RB(CS_, 0x6971); /* 114e:6296 mov al, byte ptr cs:[0x6971] */
    TR(0x1777a); WB(CS_, 0x6973, AL); /* 114e:629a mov byte ptr cs:[0x6973], al */
    TR(0x1777e); AX = RW(CS_, 0x6979); /* 114e:629e mov ax, word ptr cs:[0x6979] */
    TR(0x17782); WW(CS_, 0x697b, AX); /* 114e:62a2 mov word ptr cs:[0x697b], ax */
    TR(0x17786); AX = RW(CS_, 0x697d); /* 114e:62a6 mov ax, word ptr cs:[0x697d] */
    TR(0x1778a); WW(CS_, 0x697f, AX); /* 114e:62aa mov word ptr cs:[0x697f], ax */
    TR(0x1778e); AL = RB(CS_, 0x6972); /* 114e:62ae mov al, byte ptr cs:[0x6972] */
    TR(0x17792); WB(CS_, 0x6974, AL); /* 114e:62b2 mov byte ptr cs:[0x6974], al */
    TR(0x17796); AX = RW(CS_, 0x6981); /* 114e:62b6 mov ax, word ptr cs:[0x6981] */
    TR(0x1779a); WW(CS_, 0x6983, AX); /* 114e:62ba mov word ptr cs:[0x6983], ax */
    TR(0x1779e); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:62be ret  */

/* ---- f_114e_62bf */
L1779f:
    TR(0x1779f); { uint8_t a_ = RB(CS_, 0x69c6), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:62bf test byte ptr cs:[0x69c6], 0xff */
    TR(0x177a5); if (!ZF) goto L177f0; /* 114e:62c5 jne 0x177f0 */
L177a7:
    TR(0x177a7); AL = RB(CS_, 0x69ac); /* 114e:62c7 mov al, byte ptr cs:[0x69ac] */
    TR(0x177ab); AL |= RB(CS_, 0x69c7); /* 114e:62cb or al, byte ptr cs:[0x69c7] */
    TR(0x177b0); AL &= RB(CS_, 0x69c4); /* 114e:62d0 and al, byte ptr cs:[0x69c4] */
    TR(0x177b5); if ((uint8_t)AL != 0) goto L177f1; /* 114e:62d5 jne 0x177f1 */
L177b7:
    TR(0x177b7); AX = RW(CS_, 0x69b5); /* 114e:62d7 mov ax, word ptr cs:[0x69b5] */
    TR(0x177bb); WW(CS_, 0x69cd, AX); /* 114e:62db mov word ptr cs:[0x69cd], ax */
    TR(0x177bf); AX = RW(CS_, 0x69bd); /* 114e:62df mov ax, word ptr cs:[0x69bd] */
    TR(0x177c3); WW(CS_, 0x69cf, AX); /* 114e:62e3 mov word ptr cs:[0x69cf], ax */
    TR(0x177c7); AX = RW(CS_, 0x69b9); /* 114e:62e7 mov ax, word ptr cs:[0x69b9] */
    TR(0x177cb); AX -= RW(CS_, 0x69b5); /* 114e:62eb sub ax, word ptr cs:[0x69b5] */
    TR(0x177d0); AX++; /* 114e:62f0 inc ax */
    TR(0x177d1); WB(CS_, 0x69d1, AL); /* 114e:62f1 mov byte ptr cs:[0x69d1], al */
    TR(0x177d5); AH = RB(CS_, 0x69b2); /* 114e:62f5 mov ah, byte ptr cs:[0x69b2] */
    TR(0x177da); WB(CS_, 0x69d2, AH); /* 114e:62fa mov byte ptr cs:[0x69d2], ah */
    TR(0x177df); PUSH(0x6302); goto L17d6c; /* 114e:62ff call 0x17d6c */
L177e2:
    TR(0x177e2); WB(CS_, 0x69c5, 0x0); /* 114e:6302 mov byte ptr cs:[0x69c5], 0 */
    TR(0x177e8); /* 114e:6308 nop  */
    TR(0x177e9); WB(CS_, 0x69c3, 0x0); /* 114e:6309 mov byte ptr cs:[0x69c3], 0 */
    TR(0x177ef); /* 114e:630f nop  */
L177f0:
    TR(0x177f0); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6310 ret  */
L177f1:
    TR(0x177f1); /* 114e:6311 test byte ptr cs:[0x69c3], 0xff */
    TR(0x177f7); if ((uint8_t)(RB(CS_, 0x69c3) & 0xff) == 0) goto L1785e; /* 114e:6317 je 0x1785e */
L177f9:
    TR(0x177f9); AL = RB(CS_, 0x69ab); /* 114e:6319 mov al, byte ptr cs:[0x69ab] */
    TR(0x177fd); AL |= RB(CS_, 0x69c7); /* 114e:631d or al, byte ptr cs:[0x69c7] */
    TR(0x17802); if ((uint8_t)AL == 0) goto L1785e; /* 114e:6322 je 0x1785e */
L17804:
    TR(0x17804); AX = RW(CS_, 0x69b3); /* 114e:6324 mov ax, word ptr cs:[0x69b3] */
    TR(0x17808); /* 114e:6328 cmp ax, word ptr cs:[0x69b5] */
    TR(0x1780d); if ((int16_t)AX < (int16_t)RW(CS_, 0x69b5)) goto L17813; /* 114e:632d jl 0x17813 */
L1780f:
    TR(0x1780f); AX = RW(CS_, 0x69b5); /* 114e:632f mov ax, word ptr cs:[0x69b5] */
L17813:
    TR(0x17813); WW(CS_, 0x69cd, AX); /* 114e:6333 mov word ptr cs:[0x69cd], ax */
    TR(0x17817); BX = RW(CS_, 0x69b7); /* 114e:6337 mov bx, word ptr cs:[0x69b7] */
    TR(0x1781c); /* 114e:633c cmp bx, word ptr cs:[0x69b9] */
    TR(0x17821); if ((int16_t)BX > (int16_t)RW(CS_, 0x69b9)) goto L17828; /* 114e:6341 jg 0x17828 */
L17823:
    TR(0x17823); BX = RW(CS_, 0x69b9); /* 114e:6343 mov bx, word ptr cs:[0x69b9] */
L17828:
    TR(0x17828); BX -= AX; /* 114e:6348 sub bx, ax */
    TR(0x1782a); BX++; /* 114e:634a inc bx */
    TR(0x1782b); WB(CS_, 0x69d1, BL); /* 114e:634b mov byte ptr cs:[0x69d1], bl */
    TR(0x17830); AX = RW(CS_, 0x69bb); /* 114e:6350 mov ax, word ptr cs:[0x69bb] */
    TR(0x17834); /* 114e:6354 cmp ax, word ptr cs:[0x69bd] */
    TR(0x17839); if ((int16_t)AX < (int16_t)RW(CS_, 0x69bd)) goto L1783f; /* 114e:6359 jl 0x1783f */
L1783b:
    TR(0x1783b); AX = RW(CS_, 0x69bd); /* 114e:635b mov ax, word ptr cs:[0x69bd] */
L1783f:
    TR(0x1783f); WW(CS_, 0x69cf, AX); /* 114e:635f mov word ptr cs:[0x69cf], ax */
    TR(0x17843); BX = RW(CS_, 0x69bf); /* 114e:6363 mov bx, word ptr cs:[0x69bf] */
    TR(0x17848); /* 114e:6368 cmp bx, word ptr cs:[0x69c1] */
    TR(0x1784d); if ((int16_t)BX > (int16_t)RW(CS_, 0x69c1)) goto L17854; /* 114e:636d jg 0x17854 */
L1784f:
    TR(0x1784f); BX = RW(CS_, 0x69c1); /* 114e:636f mov bx, word ptr cs:[0x69c1] */
L17854:
    TR(0x17854); BX -= AX; /* 114e:6374 sub bx, ax */
    TR(0x17856); BX++; /* 114e:6376 inc bx */
    TR(0x17857); WB(CS_, 0x69d2, BL); /* 114e:6377 mov byte ptr cs:[0x69d2], bl */
    TR(0x1785c); goto L17886; /* 114e:637c jmp 0x17886 */
L1785e:
    TR(0x1785e); AX = RW(CS_, 0x69b3); /* 114e:637e mov ax, word ptr cs:[0x69b3] */
    TR(0x17862); WW(CS_, 0x69cd, AX); /* 114e:6382 mov word ptr cs:[0x69cd], ax */
    TR(0x17866); AX = RW(CS_, 0x69bb); /* 114e:6386 mov ax, word ptr cs:[0x69bb] */
    TR(0x1786a); WW(CS_, 0x69cf, AX); /* 114e:638a mov word ptr cs:[0x69cf], ax */
    TR(0x1786e); AX = RW(CS_, 0x69b7); /* 114e:638e mov ax, word ptr cs:[0x69b7] */
    TR(0x17872); AX -= RW(CS_, 0x69b3); /* 114e:6392 sub ax, word ptr cs:[0x69b3] */
    TR(0x17877); AX++; /* 114e:6397 inc ax */
    TR(0x17878); WB(CS_, 0x69d1, AL); /* 114e:6398 mov byte ptr cs:[0x69d1], al */
    TR(0x1787c); AH = RB(CS_, 0x69b0); /* 114e:639c mov ah, byte ptr cs:[0x69b0] */
    TR(0x17881); WB(CS_, 0x69d2, AH); /* 114e:63a1 mov byte ptr cs:[0x69d2], ah */
L17886:
    TR(0x17886); PUSH(0x63a9); goto L17d6c; /* 114e:63a6 call 0x17d6c */
L17889:
    TR(0x17889); WB(CS_, 0x69c5, 0x1); /* 114e:63a9 mov byte ptr cs:[0x69c5], 1 */
    TR(0x1788f); /* 114e:63af nop  */
    TR(0x17890); WB(CS_, 0x69c3, 0x1); /* 114e:63b0 mov byte ptr cs:[0x69c3], 1 */
    TR(0x17896); /* 114e:63b6 nop  */
    TR(0x17897); AX = RW(CS_, 0x69b3); /* 114e:63b7 mov ax, word ptr cs:[0x69b3] */
    TR(0x1789b); WW(CS_, 0x69b5, AX); /* 114e:63bb mov word ptr cs:[0x69b5], ax */
    TR(0x1789f); AL = RB(CS_, 0x69af); /* 114e:63bf mov al, byte ptr cs:[0x69af] */
    TR(0x178a3); WB(CS_, 0x69b1, AL); /* 114e:63c3 mov byte ptr cs:[0x69b1], al */
    TR(0x178a7); AX = RW(CS_, 0x69b7); /* 114e:63c7 mov ax, word ptr cs:[0x69b7] */
    TR(0x178ab); WW(CS_, 0x69b9, AX); /* 114e:63cb mov word ptr cs:[0x69b9], ax */
    TR(0x178af); AX = RW(CS_, 0x69bb); /* 114e:63cf mov ax, word ptr cs:[0x69bb] */
    TR(0x178b3); WW(CS_, 0x69bd, AX); /* 114e:63d3 mov word ptr cs:[0x69bd], ax */
    TR(0x178b7); AL = RB(CS_, 0x69b0); /* 114e:63d7 mov al, byte ptr cs:[0x69b0] */
    TR(0x178bb); WB(CS_, 0x69b2, AL); /* 114e:63db mov byte ptr cs:[0x69b2], al */
    TR(0x178bf); AX = RW(CS_, 0x69bf); /* 114e:63df mov ax, word ptr cs:[0x69bf] */
    TR(0x178c3); WW(CS_, 0x69c1, AX); /* 114e:63e3 mov word ptr cs:[0x69c1], ax */
    TR(0x178c7); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:63e7 ret  */

/* ---- f_114e_63e8 */
L178c8:
    TR(0x178c8); { uint8_t a_ = RB(CS_, 0x68e6), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:63e8 test byte ptr cs:[0x68e6], 0xff */
    TR(0x178ce); if (!ZF) goto L17919; /* 114e:63ee jne 0x17919 */
L178d0:
    TR(0x178d0); AL = RB(CS_, 0x68e3); /* 114e:63f0 mov al, byte ptr cs:[0x68e3] */
    TR(0x178d4); AL |= RB(CS_, 0x68e7); /* 114e:63f4 or al, byte ptr cs:[0x68e7] */
    TR(0x178d9); AL &= RB(CS_, 0x68e4); /* 114e:63f9 and al, byte ptr cs:[0x68e4] */
    TR(0x178de); if ((uint8_t)AL != 0) goto L1791a; /* 114e:63fe jne 0x1791a */
    TR(0x178e0); AX = RW(CS_, 0x68d1); /* 114e:6400 mov ax, word ptr cs:[0x68d1] */
    TR(0x178e4); WW(CS_, 0x69cd, AX); /* 114e:6404 mov word ptr cs:[0x69cd], ax */
    TR(0x178e8); AX = RW(CS_, 0x68d9); /* 114e:6408 mov ax, word ptr cs:[0x68d9] */
    TR(0x178ec); WW(CS_, 0x69cf, AX); /* 114e:640c mov word ptr cs:[0x69cf], ax */
    TR(0x178f0); AX = RW(CS_, 0x68cd); /* 114e:6410 mov ax, word ptr cs:[0x68cd] */
    TR(0x178f4); AX -= RW(CS_, 0x68d1); /* 114e:6414 sub ax, word ptr cs:[0x68d1] */
    TR(0x178f9); AX++; /* 114e:6419 inc ax */
    TR(0x178fa); WB(CS_, 0x69d1, AL); /* 114e:641a mov byte ptr cs:[0x69d1], al */
    TR(0x178fe); AH = RB(CS_, 0x68e0); /* 114e:641e mov ah, byte ptr cs:[0x68e0] */
    TR(0x17903); WB(CS_, 0x69d2, AH); /* 114e:6423 mov byte ptr cs:[0x69d2], ah */
    TR(0x17908); PUSH(0x642b); goto L17d6c; /* 114e:6428 call 0x17d6c */
L1790b:
    TR(0x1790b); WB(CS_, 0x68e5, 0x0); /* 114e:642b mov byte ptr cs:[0x68e5], 0 */
    TR(0x17911); /* 114e:6431 nop  */
    TR(0x17912); WB(CS_, 0x68e1, 0x0); /* 114e:6432 mov byte ptr cs:[0x68e1], 0 */
    TR(0x17918); /* 114e:6438 nop  */
L17919:
    TR(0x17919); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6439 ret  */
L1791a:
    TR(0x1791a); /* 114e:643a test byte ptr cs:[0x68e1], 0xff */
    TR(0x17920); if ((uint8_t)(RB(CS_, 0x68e1) & 0xff) == 0) goto L17987; /* 114e:6440 je 0x17987 */
L17922:
    TR(0x17922); AL = RB(CS_, 0x68e2); /* 114e:6442 mov al, byte ptr cs:[0x68e2] */
    TR(0x17926); AL |= RB(CS_, 0x68e7); /* 114e:6446 or al, byte ptr cs:[0x68e7] */
    TR(0x1792b); if ((uint8_t)AL == 0) goto L17987; /* 114e:644b je 0x17987 */
L1792d:
    TR(0x1792d); AX = RW(CS_, 0x68cb); /* 114e:644d mov ax, word ptr cs:[0x68cb] */
    TR(0x17931); /* 114e:6451 cmp ax, word ptr cs:[0x68d1] */
    TR(0x17936); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d1)) goto L1793c; /* 114e:6456 jl 0x1793c */
L17938:
    TR(0x17938); AX = RW(CS_, 0x68d1); /* 114e:6458 mov ax, word ptr cs:[0x68d1] */
L1793c:
    TR(0x1793c); WW(CS_, 0x69cd, AX); /* 114e:645c mov word ptr cs:[0x69cd], ax */
    TR(0x17940); BX = RW(CS_, 0x68cf); /* 114e:6460 mov bx, word ptr cs:[0x68cf] */
    TR(0x17945); /* 114e:6465 cmp bx, word ptr cs:[0x68cd] */
    TR(0x1794a); if ((int16_t)BX > (int16_t)RW(CS_, 0x68cd)) goto L17951; /* 114e:646a jg 0x17951 */
L1794c:
    TR(0x1794c); BX = RW(CS_, 0x68cd); /* 114e:646c mov bx, word ptr cs:[0x68cd] */
L17951:
    TR(0x17951); BX -= AX; /* 114e:6471 sub bx, ax */
    TR(0x17953); BX++; /* 114e:6473 inc bx */
    TR(0x17954); WB(CS_, 0x69d1, BL); /* 114e:6474 mov byte ptr cs:[0x69d1], bl */
    TR(0x17959); AX = RW(CS_, 0x68d7); /* 114e:6479 mov ax, word ptr cs:[0x68d7] */
    TR(0x1795d); /* 114e:647d cmp ax, word ptr cs:[0x68d9] */
    TR(0x17962); if ((int16_t)AX < (int16_t)RW(CS_, 0x68d9)) goto L17968; /* 114e:6482 jl 0x17968 */
L17964:
    TR(0x17964); AX = RW(CS_, 0x68d9); /* 114e:6484 mov ax, word ptr cs:[0x68d9] */
L17968:
    TR(0x17968); WW(CS_, 0x69cf, AX); /* 114e:6488 mov word ptr cs:[0x69cf], ax */
    TR(0x1796c); BX = RW(CS_, 0x68dd); /* 114e:648c mov bx, word ptr cs:[0x68dd] */
    TR(0x17971); /* 114e:6491 cmp bx, word ptr cs:[0x68db] */
    TR(0x17976); if ((int16_t)BX > (int16_t)RW(CS_, 0x68db)) goto L1797d; /* 114e:6496 jg 0x1797d */
L17978:
    TR(0x17978); BX = RW(CS_, 0x68db); /* 114e:6498 mov bx, word ptr cs:[0x68db] */
L1797d:
    TR(0x1797d); BX -= AX; /* 114e:649d sub bx, ax */
    TR(0x1797f); BX++; /* 114e:649f inc bx */
    TR(0x17980); WB(CS_, 0x69d2, BL); /* 114e:64a0 mov byte ptr cs:[0x69d2], bl */
    TR(0x17985); goto L179af; /* 114e:64a5 jmp 0x179af */
L17987:
    TR(0x17987); AX = RW(CS_, 0x68cb); /* 114e:64a7 mov ax, word ptr cs:[0x68cb] */
    TR(0x1798b); WW(CS_, 0x69cd, AX); /* 114e:64ab mov word ptr cs:[0x69cd], ax */
    TR(0x1798f); AX = RW(CS_, 0x68d7); /* 114e:64af mov ax, word ptr cs:[0x68d7] */
    TR(0x17993); WW(CS_, 0x69cf, AX); /* 114e:64b3 mov word ptr cs:[0x69cf], ax */
    TR(0x17997); AX = RW(CS_, 0x68cf); /* 114e:64b7 mov ax, word ptr cs:[0x68cf] */
    TR(0x1799b); AX -= RW(CS_, 0x68cb); /* 114e:64bb sub ax, word ptr cs:[0x68cb] */
    TR(0x179a0); AX++; /* 114e:64c0 inc ax */
    TR(0x179a1); WB(CS_, 0x69d1, AL); /* 114e:64c1 mov byte ptr cs:[0x69d1], al */
    TR(0x179a5); AH = RB(CS_, 0x68df); /* 114e:64c5 mov ah, byte ptr cs:[0x68df] */
    TR(0x179aa); WB(CS_, 0x69d2, AH); /* 114e:64ca mov byte ptr cs:[0x69d2], ah */
L179af:
    TR(0x179af); PUSH(0x64d2); goto L17d6c; /* 114e:64cf call 0x17d6c */
L179b2:
    TR(0x179b2); WB(CS_, 0x68e5, 0x1); /* 114e:64d2 mov byte ptr cs:[0x68e5], 1 */
    TR(0x179b8); /* 114e:64d8 nop  */
    TR(0x179b9); WB(CS_, 0x68e1, 0x1); /* 114e:64d9 mov byte ptr cs:[0x68e1], 1 */
    TR(0x179bf); /* 114e:64df nop  */
    TR(0x179c0); AX = RW(CS_, 0x68cb); /* 114e:64e0 mov ax, word ptr cs:[0x68cb] */
    TR(0x179c4); WW(CS_, 0x68d1, AX); /* 114e:64e4 mov word ptr cs:[0x68d1], ax */
    TR(0x179c8); AL = RB(CS_, 0x68d5); /* 114e:64e8 mov al, byte ptr cs:[0x68d5] */
    TR(0x179cc); WB(CS_, 0x68d6, AL); /* 114e:64ec mov byte ptr cs:[0x68d6], al */
    TR(0x179d0); AX = RW(CS_, 0x68cf); /* 114e:64f0 mov ax, word ptr cs:[0x68cf] */
    TR(0x179d4); WW(CS_, 0x68cd, AX); /* 114e:64f4 mov word ptr cs:[0x68cd], ax */
    TR(0x179d8); AX = RW(CS_, 0x68d7); /* 114e:64f8 mov ax, word ptr cs:[0x68d7] */
    TR(0x179dc); WW(CS_, 0x68d9, AX); /* 114e:64fc mov word ptr cs:[0x68d9], ax */
    TR(0x179e0); AL = RB(CS_, 0x68df); /* 114e:6500 mov al, byte ptr cs:[0x68df] */
    TR(0x179e4); WB(CS_, 0x68e0, AL); /* 114e:6504 mov byte ptr cs:[0x68e0], al */
    TR(0x179e8); AX = RW(CS_, 0x68dd); /* 114e:6508 mov ax, word ptr cs:[0x68dd] */
    TR(0x179ec); WW(CS_, 0x68db, AX); /* 114e:650c mov word ptr cs:[0x68db], ax */
    TR(0x179f0); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6510 ret  */

/* ---- f_114e_6511 */
L179f1:
    TR(0x179f1); { uint8_t a_ = RB(CS_, 0x6905), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:6511 test byte ptr cs:[0x6905], 0xff */
    TR(0x179f7); if (!ZF) goto L17a42; /* 114e:6517 jne 0x17a42 */
L179f9:
    TR(0x179f9); AL = RB(CS_, 0x6902); /* 114e:6519 mov al, byte ptr cs:[0x6902] */
    TR(0x179fd); AL |= RB(CS_, 0x6906); /* 114e:651d or al, byte ptr cs:[0x6906] */
    TR(0x17a02); AL &= RB(CS_, 0x6903); /* 114e:6522 and al, byte ptr cs:[0x6903] */
    TR(0x17a07); if ((uint8_t)AL != 0) goto L17a43; /* 114e:6527 jne 0x17a43 */
    TR(0x17a09); AX = RW(CS_, 0x68f0); /* 114e:6529 mov ax, word ptr cs:[0x68f0] */
    TR(0x17a0d); WW(CS_, 0x69cd, AX); /* 114e:652d mov word ptr cs:[0x69cd], ax */
    TR(0x17a11); AX = RW(CS_, 0x68f8); /* 114e:6531 mov ax, word ptr cs:[0x68f8] */
    TR(0x17a15); WW(CS_, 0x69cf, AX); /* 114e:6535 mov word ptr cs:[0x69cf], ax */
    TR(0x17a19); AX = RW(CS_, 0x68ec); /* 114e:6539 mov ax, word ptr cs:[0x68ec] */
    TR(0x17a1d); AX -= RW(CS_, 0x68f0); /* 114e:653d sub ax, word ptr cs:[0x68f0] */
    TR(0x17a22); AX++; /* 114e:6542 inc ax */
    TR(0x17a23); WB(CS_, 0x69d1, AL); /* 114e:6543 mov byte ptr cs:[0x69d1], al */
    TR(0x17a27); AH = RB(CS_, 0x68ff); /* 114e:6547 mov ah, byte ptr cs:[0x68ff] */
    TR(0x17a2c); WB(CS_, 0x69d2, AH); /* 114e:654c mov byte ptr cs:[0x69d2], ah */
    TR(0x17a31); PUSH(0x6554); goto L17d6c; /* 114e:6551 call 0x17d6c */
L17a34:
    TR(0x17a34); WB(CS_, 0x6904, 0x0); /* 114e:6554 mov byte ptr cs:[0x6904], 0 */
    TR(0x17a3a); /* 114e:655a nop  */
    TR(0x17a3b); WB(CS_, 0x6900, 0x0); /* 114e:655b mov byte ptr cs:[0x6900], 0 */
    TR(0x17a41); /* 114e:6561 nop  */
L17a42:
    TR(0x17a42); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6562 ret  */
L17a43:
    TR(0x17a43); /* 114e:6563 test byte ptr cs:[0x6900], 0xff */
    TR(0x17a49); if ((uint8_t)(RB(CS_, 0x6900) & 0xff) == 0) goto L17ab0; /* 114e:6569 je 0x17ab0 */
L17a4b:
    TR(0x17a4b); AL = RB(CS_, 0x6901); /* 114e:656b mov al, byte ptr cs:[0x6901] */
    TR(0x17a4f); AL |= RB(CS_, 0x6906); /* 114e:656f or al, byte ptr cs:[0x6906] */
    TR(0x17a54); if ((uint8_t)AL == 0) goto L17ab0; /* 114e:6574 je 0x17ab0 */
L17a56:
    TR(0x17a56); AX = RW(CS_, 0x68ea); /* 114e:6576 mov ax, word ptr cs:[0x68ea] */
    TR(0x17a5a); /* 114e:657a cmp ax, word ptr cs:[0x68f0] */
    TR(0x17a5f); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f0)) goto L17a65; /* 114e:657f jl 0x17a65 */
L17a61:
    TR(0x17a61); AX = RW(CS_, 0x68f0); /* 114e:6581 mov ax, word ptr cs:[0x68f0] */
L17a65:
    TR(0x17a65); WW(CS_, 0x69cd, AX); /* 114e:6585 mov word ptr cs:[0x69cd], ax */
    TR(0x17a69); BX = RW(CS_, 0x68ee); /* 114e:6589 mov bx, word ptr cs:[0x68ee] */
    TR(0x17a6e); /* 114e:658e cmp bx, word ptr cs:[0x68ec] */
    TR(0x17a73); if ((int16_t)BX > (int16_t)RW(CS_, 0x68ec)) goto L17a7a; /* 114e:6593 jg 0x17a7a */
L17a75:
    TR(0x17a75); BX = RW(CS_, 0x68ec); /* 114e:6595 mov bx, word ptr cs:[0x68ec] */
L17a7a:
    TR(0x17a7a); BX -= AX; /* 114e:659a sub bx, ax */
    TR(0x17a7c); BX++; /* 114e:659c inc bx */
    TR(0x17a7d); WB(CS_, 0x69d1, BL); /* 114e:659d mov byte ptr cs:[0x69d1], bl */
    TR(0x17a82); AX = RW(CS_, 0x68f6); /* 114e:65a2 mov ax, word ptr cs:[0x68f6] */
    TR(0x17a86); /* 114e:65a6 cmp ax, word ptr cs:[0x68f8] */
    TR(0x17a8b); if ((int16_t)AX < (int16_t)RW(CS_, 0x68f8)) goto L17a91; /* 114e:65ab jl 0x17a91 */
L17a8d:
    TR(0x17a8d); AX = RW(CS_, 0x68f8); /* 114e:65ad mov ax, word ptr cs:[0x68f8] */
L17a91:
    TR(0x17a91); WW(CS_, 0x69cf, AX); /* 114e:65b1 mov word ptr cs:[0x69cf], ax */
    TR(0x17a95); BX = RW(CS_, 0x68fc); /* 114e:65b5 mov bx, word ptr cs:[0x68fc] */
    TR(0x17a9a); /* 114e:65ba cmp bx, word ptr cs:[0x68fa] */
    TR(0x17a9f); if ((int16_t)BX > (int16_t)RW(CS_, 0x68fa)) goto L17aa6; /* 114e:65bf jg 0x17aa6 */
L17aa1:
    TR(0x17aa1); BX = RW(CS_, 0x68fa); /* 114e:65c1 mov bx, word ptr cs:[0x68fa] */
L17aa6:
    TR(0x17aa6); BX -= AX; /* 114e:65c6 sub bx, ax */
    TR(0x17aa8); BX++; /* 114e:65c8 inc bx */
    TR(0x17aa9); WB(CS_, 0x69d2, BL); /* 114e:65c9 mov byte ptr cs:[0x69d2], bl */
    TR(0x17aae); goto L17ad8; /* 114e:65ce jmp 0x17ad8 */
L17ab0:
    TR(0x17ab0); AX = RW(CS_, 0x68ea); /* 114e:65d0 mov ax, word ptr cs:[0x68ea] */
    TR(0x17ab4); WW(CS_, 0x69cd, AX); /* 114e:65d4 mov word ptr cs:[0x69cd], ax */
    TR(0x17ab8); AX = RW(CS_, 0x68f6); /* 114e:65d8 mov ax, word ptr cs:[0x68f6] */
    TR(0x17abc); WW(CS_, 0x69cf, AX); /* 114e:65dc mov word ptr cs:[0x69cf], ax */
    TR(0x17ac0); AX = RW(CS_, 0x68ee); /* 114e:65e0 mov ax, word ptr cs:[0x68ee] */
    TR(0x17ac4); AX -= RW(CS_, 0x68ea); /* 114e:65e4 sub ax, word ptr cs:[0x68ea] */
    TR(0x17ac9); AX++; /* 114e:65e9 inc ax */
    TR(0x17aca); WB(CS_, 0x69d1, AL); /* 114e:65ea mov byte ptr cs:[0x69d1], al */
    TR(0x17ace); AH = RB(CS_, 0x68fe); /* 114e:65ee mov ah, byte ptr cs:[0x68fe] */
    TR(0x17ad3); WB(CS_, 0x69d2, AH); /* 114e:65f3 mov byte ptr cs:[0x69d2], ah */
L17ad8:
    TR(0x17ad8); PUSH(0x65fb); goto L17d6c; /* 114e:65f8 call 0x17d6c */
L17adb:
    TR(0x17adb); WB(CS_, 0x6904, 0x1); /* 114e:65fb mov byte ptr cs:[0x6904], 1 */
    TR(0x17ae1); /* 114e:6601 nop  */
    TR(0x17ae2); WB(CS_, 0x6900, 0x1); /* 114e:6602 mov byte ptr cs:[0x6900], 1 */
    TR(0x17ae8); /* 114e:6608 nop  */
    TR(0x17ae9); AX = RW(CS_, 0x68ea); /* 114e:6609 mov ax, word ptr cs:[0x68ea] */
    TR(0x17aed); WW(CS_, 0x68f0, AX); /* 114e:660d mov word ptr cs:[0x68f0], ax */
    TR(0x17af1); AL = RB(CS_, 0x68f4); /* 114e:6611 mov al, byte ptr cs:[0x68f4] */
    TR(0x17af5); WB(CS_, 0x68f5, AL); /* 114e:6615 mov byte ptr cs:[0x68f5], al */
    TR(0x17af9); AX = RW(CS_, 0x68ee); /* 114e:6619 mov ax, word ptr cs:[0x68ee] */
    TR(0x17afd); WW(CS_, 0x68ec, AX); /* 114e:661d mov word ptr cs:[0x68ec], ax */
    TR(0x17b01); AX = RW(CS_, 0x68f6); /* 114e:6621 mov ax, word ptr cs:[0x68f6] */
    TR(0x17b05); WW(CS_, 0x68f8, AX); /* 114e:6625 mov word ptr cs:[0x68f8], ax */
    TR(0x17b09); AL = RB(CS_, 0x68fe); /* 114e:6629 mov al, byte ptr cs:[0x68fe] */
    TR(0x17b0d); WB(CS_, 0x68ff, AL); /* 114e:662d mov byte ptr cs:[0x68ff], al */
    TR(0x17b11); AX = RW(CS_, 0x68fc); /* 114e:6631 mov ax, word ptr cs:[0x68fc] */
    TR(0x17b15); WW(CS_, 0x68fa, AX); /* 114e:6635 mov word ptr cs:[0x68fa], ax */
    TR(0x17b19); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6639 ret  */

/* ---- f_114e_663a */
L17b1a:
    TR(0x17b1a); { uint8_t a_ = RB(CS_, 0x6924), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:663a test byte ptr cs:[0x6924], 0xff */
    TR(0x17b20); if (!ZF) goto L17b6b; /* 114e:6640 jne 0x17b6b */
L17b22:
    TR(0x17b22); AL = RB(CS_, 0x6921); /* 114e:6642 mov al, byte ptr cs:[0x6921] */
    TR(0x17b26); AL |= RB(CS_, 0x6925); /* 114e:6646 or al, byte ptr cs:[0x6925] */
    TR(0x17b2b); AL &= RB(CS_, 0x6922); /* 114e:664b and al, byte ptr cs:[0x6922] */
    TR(0x17b30); if ((uint8_t)AL != 0) goto L17b6c; /* 114e:6650 jne 0x17b6c */
L17b32:
    TR(0x17b32); AX = RW(CS_, 0x690f); /* 114e:6652 mov ax, word ptr cs:[0x690f] */
    TR(0x17b36); WW(CS_, 0x69cd, AX); /* 114e:6656 mov word ptr cs:[0x69cd], ax */
    TR(0x17b3a); AX = RW(CS_, 0x6917); /* 114e:665a mov ax, word ptr cs:[0x6917] */
    TR(0x17b3e); WW(CS_, 0x69cf, AX); /* 114e:665e mov word ptr cs:[0x69cf], ax */
    TR(0x17b42); AX = RW(CS_, 0x690b); /* 114e:6662 mov ax, word ptr cs:[0x690b] */
    TR(0x17b46); AX -= RW(CS_, 0x690f); /* 114e:6666 sub ax, word ptr cs:[0x690f] */
    TR(0x17b4b); AX++; /* 114e:666b inc ax */
    TR(0x17b4c); WB(CS_, 0x69d1, AL); /* 114e:666c mov byte ptr cs:[0x69d1], al */
    TR(0x17b50); AH = RB(CS_, 0x691e); /* 114e:6670 mov ah, byte ptr cs:[0x691e] */
    TR(0x17b55); WB(CS_, 0x69d2, AH); /* 114e:6675 mov byte ptr cs:[0x69d2], ah */
    TR(0x17b5a); PUSH(0x667d); goto L17d6c; /* 114e:667a call 0x17d6c */
L17b5d:
    TR(0x17b5d); WB(CS_, 0x6923, 0x0); /* 114e:667d mov byte ptr cs:[0x6923], 0 */
    TR(0x17b63); /* 114e:6683 nop  */
    TR(0x17b64); WB(CS_, 0x691f, 0x0); /* 114e:6684 mov byte ptr cs:[0x691f], 0 */
    TR(0x17b6a); /* 114e:668a nop  */
L17b6b:
    TR(0x17b6b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:668b ret  */
L17b6c:
    TR(0x17b6c); /* 114e:668c test byte ptr cs:[0x691f], 0xff */
    TR(0x17b72); if ((uint8_t)(RB(CS_, 0x691f) & 0xff) == 0) goto L17bd9; /* 114e:6692 je 0x17bd9 */
L17b74:
    TR(0x17b74); AL = RB(CS_, 0x6920); /* 114e:6694 mov al, byte ptr cs:[0x6920] */
    TR(0x17b78); AL |= RB(CS_, 0x6925); /* 114e:6698 or al, byte ptr cs:[0x6925] */
    TR(0x17b7d); if ((uint8_t)AL == 0) goto L17bd9; /* 114e:669d je 0x17bd9 */
L17b7f:
    TR(0x17b7f); AX = RW(CS_, 0x6909); /* 114e:669f mov ax, word ptr cs:[0x6909] */
    TR(0x17b83); /* 114e:66a3 cmp ax, word ptr cs:[0x690f] */
    TR(0x17b88); if ((int16_t)AX < (int16_t)RW(CS_, 0x690f)) goto L17b8e; /* 114e:66a8 jl 0x17b8e */
L17b8a:
    TR(0x17b8a); AX = RW(CS_, 0x690f); /* 114e:66aa mov ax, word ptr cs:[0x690f] */
L17b8e:
    TR(0x17b8e); WW(CS_, 0x69cd, AX); /* 114e:66ae mov word ptr cs:[0x69cd], ax */
    TR(0x17b92); BX = RW(CS_, 0x690d); /* 114e:66b2 mov bx, word ptr cs:[0x690d] */
    TR(0x17b97); /* 114e:66b7 cmp bx, word ptr cs:[0x690b] */
    TR(0x17b9c); if ((int16_t)BX > (int16_t)RW(CS_, 0x690b)) goto L17ba3; /* 114e:66bc jg 0x17ba3 */
L17b9e:
    TR(0x17b9e); BX = RW(CS_, 0x690b); /* 114e:66be mov bx, word ptr cs:[0x690b] */
L17ba3:
    TR(0x17ba3); BX -= AX; /* 114e:66c3 sub bx, ax */
    TR(0x17ba5); BX++; /* 114e:66c5 inc bx */
    TR(0x17ba6); WB(CS_, 0x69d1, BL); /* 114e:66c6 mov byte ptr cs:[0x69d1], bl */
    TR(0x17bab); AX = RW(CS_, 0x6915); /* 114e:66cb mov ax, word ptr cs:[0x6915] */
    TR(0x17baf); /* 114e:66cf cmp ax, word ptr cs:[0x6917] */
    TR(0x17bb4); if ((int16_t)AX < (int16_t)RW(CS_, 0x6917)) goto L17bba; /* 114e:66d4 jl 0x17bba */
L17bb6:
    TR(0x17bb6); AX = RW(CS_, 0x6917); /* 114e:66d6 mov ax, word ptr cs:[0x6917] */
L17bba:
    TR(0x17bba); WW(CS_, 0x69cf, AX); /* 114e:66da mov word ptr cs:[0x69cf], ax */
    TR(0x17bbe); BX = RW(CS_, 0x691b); /* 114e:66de mov bx, word ptr cs:[0x691b] */
    TR(0x17bc3); /* 114e:66e3 cmp bx, word ptr cs:[0x6919] */
    TR(0x17bc8); if ((int16_t)BX > (int16_t)RW(CS_, 0x6919)) goto L17bcf; /* 114e:66e8 jg 0x17bcf */
L17bca:
    TR(0x17bca); BX = RW(CS_, 0x6919); /* 114e:66ea mov bx, word ptr cs:[0x6919] */
L17bcf:
    TR(0x17bcf); BX -= AX; /* 114e:66ef sub bx, ax */
    TR(0x17bd1); BX++; /* 114e:66f1 inc bx */
    TR(0x17bd2); WB(CS_, 0x69d2, BL); /* 114e:66f2 mov byte ptr cs:[0x69d2], bl */
    TR(0x17bd7); goto L17c01; /* 114e:66f7 jmp 0x17c01 */
L17bd9:
    TR(0x17bd9); AX = RW(CS_, 0x6909); /* 114e:66f9 mov ax, word ptr cs:[0x6909] */
    TR(0x17bdd); WW(CS_, 0x69cd, AX); /* 114e:66fd mov word ptr cs:[0x69cd], ax */
    TR(0x17be1); AX = RW(CS_, 0x6915); /* 114e:6701 mov ax, word ptr cs:[0x6915] */
    TR(0x17be5); WW(CS_, 0x69cf, AX); /* 114e:6705 mov word ptr cs:[0x69cf], ax */
    TR(0x17be9); AX = RW(CS_, 0x690d); /* 114e:6709 mov ax, word ptr cs:[0x690d] */
    TR(0x17bed); AX -= RW(CS_, 0x6909); /* 114e:670d sub ax, word ptr cs:[0x6909] */
    TR(0x17bf2); AX++; /* 114e:6712 inc ax */
    TR(0x17bf3); WB(CS_, 0x69d1, AL); /* 114e:6713 mov byte ptr cs:[0x69d1], al */
    TR(0x17bf7); AH = RB(CS_, 0x691d); /* 114e:6717 mov ah, byte ptr cs:[0x691d] */
    TR(0x17bfc); WB(CS_, 0x69d2, AH); /* 114e:671c mov byte ptr cs:[0x69d2], ah */
L17c01:
    TR(0x17c01); PUSH(0x6724); goto L17d6c; /* 114e:6721 call 0x17d6c */
L17c04:
    TR(0x17c04); WB(CS_, 0x6923, 0x1); /* 114e:6724 mov byte ptr cs:[0x6923], 1 */
    TR(0x17c0a); /* 114e:672a nop  */
    TR(0x17c0b); WB(CS_, 0x691f, 0x1); /* 114e:672b mov byte ptr cs:[0x691f], 1 */
    TR(0x17c11); /* 114e:6731 nop  */
    TR(0x17c12); AX = RW(CS_, 0x6909); /* 114e:6732 mov ax, word ptr cs:[0x6909] */
    TR(0x17c16); WW(CS_, 0x690f, AX); /* 114e:6736 mov word ptr cs:[0x690f], ax */
    TR(0x17c1a); AL = RB(CS_, 0x6913); /* 114e:673a mov al, byte ptr cs:[0x6913] */
    TR(0x17c1e); WB(CS_, 0x6914, AL); /* 114e:673e mov byte ptr cs:[0x6914], al */
    TR(0x17c22); AX = RW(CS_, 0x690d); /* 114e:6742 mov ax, word ptr cs:[0x690d] */
    TR(0x17c26); WW(CS_, 0x690b, AX); /* 114e:6746 mov word ptr cs:[0x690b], ax */
    TR(0x17c2a); AX = RW(CS_, 0x6915); /* 114e:674a mov ax, word ptr cs:[0x6915] */
    TR(0x17c2e); WW(CS_, 0x6917, AX); /* 114e:674e mov word ptr cs:[0x6917], ax */
    TR(0x17c32); AL = RB(CS_, 0x691d); /* 114e:6752 mov al, byte ptr cs:[0x691d] */
    TR(0x17c36); WB(CS_, 0x691e, AL); /* 114e:6756 mov byte ptr cs:[0x691e], al */
    TR(0x17c3a); AX = RW(CS_, 0x691b); /* 114e:675a mov ax, word ptr cs:[0x691b] */
    TR(0x17c3e); WW(CS_, 0x6919, AX); /* 114e:675e mov word ptr cs:[0x6919], ax */
    TR(0x17c42); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6762 ret  */

/* ---- f_114e_6763 */
L17c43:
    TR(0x17c43); { uint8_t a_ = RB(CS_, 0x6943), b_ = 0xff; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 114e:6763 test byte ptr cs:[0x6943], 0xff */
    TR(0x17c49); if (!ZF) goto L17c94; /* 114e:6769 jne 0x17c94 */
L17c4b:
    TR(0x17c4b); AL = RB(CS_, 0x6940); /* 114e:676b mov al, byte ptr cs:[0x6940] */
    TR(0x17c4f); AL |= RB(CS_, 0x6944); /* 114e:676f or al, byte ptr cs:[0x6944] */
    TR(0x17c54); AL &= RB(CS_, 0x6941); /* 114e:6774 and al, byte ptr cs:[0x6941] */
    TR(0x17c59); if ((uint8_t)AL != 0) goto L17c95; /* 114e:6779 jne 0x17c95 */
L17c5b:
    TR(0x17c5b); AX = RW(CS_, 0x692e); /* 114e:677b mov ax, word ptr cs:[0x692e] */
    TR(0x17c5f); WW(CS_, 0x69cd, AX); /* 114e:677f mov word ptr cs:[0x69cd], ax */
    TR(0x17c63); AX = RW(CS_, 0x6936); /* 114e:6783 mov ax, word ptr cs:[0x6936] */
    TR(0x17c67); WW(CS_, 0x69cf, AX); /* 114e:6787 mov word ptr cs:[0x69cf], ax */
    TR(0x17c6b); AX = RW(CS_, 0x692a); /* 114e:678b mov ax, word ptr cs:[0x692a] */
    TR(0x17c6f); AX -= RW(CS_, 0x692e); /* 114e:678f sub ax, word ptr cs:[0x692e] */
    TR(0x17c74); AX++; /* 114e:6794 inc ax */
    TR(0x17c75); WB(CS_, 0x69d1, AL); /* 114e:6795 mov byte ptr cs:[0x69d1], al */
    TR(0x17c79); AH = RB(CS_, 0x693d); /* 114e:6799 mov ah, byte ptr cs:[0x693d] */
    TR(0x17c7e); WB(CS_, 0x69d2, AH); /* 114e:679e mov byte ptr cs:[0x69d2], ah */
    TR(0x17c83); PUSH(0x67a6); goto L17d6c; /* 114e:67a3 call 0x17d6c */
L17c86:
    TR(0x17c86); WB(CS_, 0x6942, 0x0); /* 114e:67a6 mov byte ptr cs:[0x6942], 0 */
    TR(0x17c8c); /* 114e:67ac nop  */
    TR(0x17c8d); WB(CS_, 0x693e, 0x0); /* 114e:67ad mov byte ptr cs:[0x693e], 0 */
    TR(0x17c93); /* 114e:67b3 nop  */
L17c94:
    TR(0x17c94); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:67b4 ret  */
L17c95:
    TR(0x17c95); /* 114e:67b5 test byte ptr cs:[0x693e], 0xff */
    TR(0x17c9b); if ((uint8_t)(RB(CS_, 0x693e) & 0xff) == 0) goto L17d02; /* 114e:67bb je 0x17d02 */
L17c9d:
    TR(0x17c9d); AL = RB(CS_, 0x693f); /* 114e:67bd mov al, byte ptr cs:[0x693f] */
    TR(0x17ca1); AL |= RB(CS_, 0x6944); /* 114e:67c1 or al, byte ptr cs:[0x6944] */
    TR(0x17ca6); if ((uint8_t)AL == 0) goto L17d02; /* 114e:67c6 je 0x17d02 */
L17ca8:
    TR(0x17ca8); AX = RW(CS_, 0x6928); /* 114e:67c8 mov ax, word ptr cs:[0x6928] */
    TR(0x17cac); /* 114e:67cc cmp ax, word ptr cs:[0x692e] */
    TR(0x17cb1); if ((int16_t)AX < (int16_t)RW(CS_, 0x692e)) goto L17cb7; /* 114e:67d1 jl 0x17cb7 */
L17cb3:
    TR(0x17cb3); AX = RW(CS_, 0x692e); /* 114e:67d3 mov ax, word ptr cs:[0x692e] */
L17cb7:
    TR(0x17cb7); WW(CS_, 0x69cd, AX); /* 114e:67d7 mov word ptr cs:[0x69cd], ax */
    TR(0x17cbb); BX = RW(CS_, 0x692c); /* 114e:67db mov bx, word ptr cs:[0x692c] */
    TR(0x17cc0); /* 114e:67e0 cmp bx, word ptr cs:[0x692a] */
    TR(0x17cc5); if ((int16_t)BX > (int16_t)RW(CS_, 0x692a)) goto L17ccc; /* 114e:67e5 jg 0x17ccc */
L17cc7:
    TR(0x17cc7); BX = RW(CS_, 0x692a); /* 114e:67e7 mov bx, word ptr cs:[0x692a] */
L17ccc:
    TR(0x17ccc); BX -= AX; /* 114e:67ec sub bx, ax */
    TR(0x17cce); BX++; /* 114e:67ee inc bx */
    TR(0x17ccf); WB(CS_, 0x69d1, BL); /* 114e:67ef mov byte ptr cs:[0x69d1], bl */
    TR(0x17cd4); AX = RW(CS_, 0x6934); /* 114e:67f4 mov ax, word ptr cs:[0x6934] */
    TR(0x17cd8); /* 114e:67f8 cmp ax, word ptr cs:[0x6936] */
    TR(0x17cdd); if ((int16_t)AX < (int16_t)RW(CS_, 0x6936)) goto L17ce3; /* 114e:67fd jl 0x17ce3 */
L17cdf:
    TR(0x17cdf); AX = RW(CS_, 0x6936); /* 114e:67ff mov ax, word ptr cs:[0x6936] */
L17ce3:
    TR(0x17ce3); WW(CS_, 0x69cf, AX); /* 114e:6803 mov word ptr cs:[0x69cf], ax */
    TR(0x17ce7); BX = RW(CS_, 0x693a); /* 114e:6807 mov bx, word ptr cs:[0x693a] */
    TR(0x17cec); /* 114e:680c cmp bx, word ptr cs:[0x6938] */
    TR(0x17cf1); if ((int16_t)BX > (int16_t)RW(CS_, 0x6938)) goto L17cf8; /* 114e:6811 jg 0x17cf8 */
L17cf3:
    TR(0x17cf3); BX = RW(CS_, 0x6938); /* 114e:6813 mov bx, word ptr cs:[0x6938] */
L17cf8:
    TR(0x17cf8); BX -= AX; /* 114e:6818 sub bx, ax */
    TR(0x17cfa); BX++; /* 114e:681a inc bx */
    TR(0x17cfb); WB(CS_, 0x69d2, BL); /* 114e:681b mov byte ptr cs:[0x69d2], bl */
    TR(0x17d00); goto L17d2a; /* 114e:6820 jmp 0x17d2a */
L17d02:
    TR(0x17d02); AX = RW(CS_, 0x6928); /* 114e:6822 mov ax, word ptr cs:[0x6928] */
    TR(0x17d06); WW(CS_, 0x69cd, AX); /* 114e:6826 mov word ptr cs:[0x69cd], ax */
    TR(0x17d0a); AX = RW(CS_, 0x6934); /* 114e:682a mov ax, word ptr cs:[0x6934] */
    TR(0x17d0e); WW(CS_, 0x69cf, AX); /* 114e:682e mov word ptr cs:[0x69cf], ax */
    TR(0x17d12); AX = RW(CS_, 0x692c); /* 114e:6832 mov ax, word ptr cs:[0x692c] */
    TR(0x17d16); AX -= RW(CS_, 0x6928); /* 114e:6836 sub ax, word ptr cs:[0x6928] */
    TR(0x17d1b); AX++; /* 114e:683b inc ax */
    TR(0x17d1c); WB(CS_, 0x69d1, AL); /* 114e:683c mov byte ptr cs:[0x69d1], al */
    TR(0x17d20); AH = RB(CS_, 0x693c); /* 114e:6840 mov ah, byte ptr cs:[0x693c] */
    TR(0x17d25); WB(CS_, 0x69d2, AH); /* 114e:6845 mov byte ptr cs:[0x69d2], ah */
L17d2a:
    TR(0x17d2a); PUSH(0x684d); goto L17d6c; /* 114e:684a call 0x17d6c */
L17d2d:
    TR(0x17d2d); WB(CS_, 0x6942, 0x1); /* 114e:684d mov byte ptr cs:[0x6942], 1 */
    TR(0x17d33); /* 114e:6853 nop  */
    TR(0x17d34); WB(CS_, 0x693e, 0x1); /* 114e:6854 mov byte ptr cs:[0x693e], 1 */
    TR(0x17d3a); /* 114e:685a nop  */
    TR(0x17d3b); AX = RW(CS_, 0x6928); /* 114e:685b mov ax, word ptr cs:[0x6928] */
    TR(0x17d3f); WW(CS_, 0x692e, AX); /* 114e:685f mov word ptr cs:[0x692e], ax */
    TR(0x17d43); AL = RB(CS_, 0x6932); /* 114e:6863 mov al, byte ptr cs:[0x6932] */
    TR(0x17d47); WB(CS_, 0x6933, AL); /* 114e:6867 mov byte ptr cs:[0x6933], al */
    TR(0x17d4b); AX = RW(CS_, 0x692c); /* 114e:686b mov ax, word ptr cs:[0x692c] */
    TR(0x17d4f); WW(CS_, 0x692a, AX); /* 114e:686f mov word ptr cs:[0x692a], ax */
    TR(0x17d53); AX = RW(CS_, 0x6934); /* 114e:6873 mov ax, word ptr cs:[0x6934] */
    TR(0x17d57); WW(CS_, 0x6936, AX); /* 114e:6877 mov word ptr cs:[0x6936], ax */
    TR(0x17d5b); AL = RB(CS_, 0x693c); /* 114e:687b mov al, byte ptr cs:[0x693c] */
    TR(0x17d5f); WB(CS_, 0x693d, AL); /* 114e:687f mov byte ptr cs:[0x693d], al */
    TR(0x17d63); AX = RW(CS_, 0x693a); /* 114e:6883 mov ax, word ptr cs:[0x693a] */
    TR(0x17d67); WW(CS_, 0x6938, AX); /* 114e:6887 mov word ptr cs:[0x6938], ax */
    TR(0x17d6b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:688b ret  */

/* ---- f_114e_688c */
L17d6c:
    TR(0x17d6c); PUSH(ES_); /* 114e:688c push es */
    TR(0x17d6d); AX = 0xb800; /* 114e:688d mov ax, 0xb800 */
    TR(0x17d70); ES_ = AX; /* 114e:6890 mov es, ax */
    TR(0x17d72); { uint16_t a_ = RW(CS_, 0x69cf); unsigned n_ = 1 & 0x1f; WW(CS_, 0x69cf, (uint16_t)((unsigned)a_ << n_)); } /* 114e:6892 shl word ptr cs:[0x69cf], 1 */
    TR(0x17d77); BL = RB(CS_, 0x69d1); /* 114e:6897 mov bl, byte ptr cs:[0x69d1] */
    TR(0x17d7c); BH = 0; /* 114e:689c sub bh, bh */
    TR(0x17d7e); BX++; /* 114e:689e inc bx */
    TR(0x17d7f); BX >>= 1; /* 114e:689f shr bx, 1 */
L17d81:
    TR(0x17d81); DI = RW(CS_, 0x69cf); /* 114e:68a1 mov di, word ptr cs:[0x69cf] */
    TR(0x17d86); DI = RW(DS_, (uint16_t)(DI + 0x8000)); /* 114e:68a6 mov di, word ptr [di - 0x8000] */
L17d8a:
    TR(0x17d8a); DI += RW(CS_, 0x69cd); /* 114e:68aa add di, word ptr cs:[0x69cd] */
L17d8f:
    TR(0x17d8f); SI = DI; /* 114e:68af mov si, di */
    TR(0x17d91); SI += 0x4000; /* 114e:68b1 add si, 0x4000 */
    TR(0x17d95); CX = BX; /* 114e:68b5 mov cx, bx */
L17d97:
    TR(0x17d97); while (CX) { MOVSW(DS_); CX--; } /* 114e:68b7 rep movsw word ptr es:[di], word ptr [si] */
L17d99:
    TR(0x17d99); MOVSB(DS_); /* 114e:68b9 movsb byte ptr es:[di], byte ptr [si] */
    TR(0x17d9a); { uint16_t a_ = RW(CS_, 0x69cf), b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0x69cf, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 114e:68ba add word ptr cs:[0x69cf], 2 */
    TR(0x17da0); { uint8_t a_ = RB(CS_, 0x69d2), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(CS_, 0x69d2, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:68c0 dec byte ptr cs:[0x69d2] */
    TR(0x17da5); if (!ZF) goto L17d81; /* 114e:68c5 jne 0x17d81 */
L17da7:
    TR(0x17da7); ES_ = POP(); /* 114e:68c7 pop es */
    TR(0x17da8); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:68c8 ret  */

/* ---- f_114e_69e0 */
L17ec0:
    TR(0x17ec0); PUSH(AX); /* 114e:69e0 push ax */
    TR(0x17ec1); PUSH(BX); /* 114e:69e1 push bx */
    TR(0x17ec2); PUSH(DX); /* 114e:69e2 push dx */
    TR(0x17ec3); PUSH(SI); /* 114e:69e3 push si */
L17ec4:
    TR(0x17ec4); AL = RB(DS_, SI); /* 114e:69e4 mov al, byte ptr [si] */
    TR(0x17ec6); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 114e:69e6 cmp al, 0 */
    TR(0x17ec8); if (ZF) goto L17ed2; /* 114e:69e8 je 0x17ed2 */
L17eca:
    TR(0x17eca); PUSH(0x69ed); goto L17ed7; /* 114e:69ea call 0x17ed7 */
L17ecd:
    TR(0x17ecd); SI++; /* 114e:69ed inc si */
    TR(0x17ece); DL++; /* 114e:69ee inc dl */
    TR(0x17ed0); goto L17ec4; /* 114e:69f0 jmp 0x17ec4 */
L17ed2:
    TR(0x17ed2); SI = POP(); /* 114e:69f2 pop si */
    TR(0x17ed3); DX = POP(); /* 114e:69f3 pop dx */
    TR(0x17ed4); BX = POP(); /* 114e:69f4 pop bx */
    TR(0x17ed5); AX = POP(); /* 114e:69f5 pop ax */
    TR(0x17ed6); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:69f6 ret  */

/* ---- f_114e_69f7 */
L17ed7:
    TR(0x17ed7); PUSH(BX); /* 114e:69f7 push bx */
    TR(0x17ed8); PUSH(BX); /* 114e:69f8 push bx */
    TR(0x17ed9); PUSH(AX); /* 114e:69f9 push ax */
    TR(0x17eda); BH = 0; /* 114e:69fa sub bh, bh */
    TR(0x17edc); AH = 0x2; /* 114e:69fc mov ah, 2 */
    TR(0x17ede); do_int(0x10); /* 114e:69fe int 0x10 */
L17ee0:
    TR(0x17ee0); AX = POP(); /* 114e:6a00 pop ax */
    TR(0x17ee1); BX = POP(); /* 114e:6a01 pop bx */
    TR(0x17ee2); BH = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 114e:6a02 sub bh, bh */
    TR(0x17ee4); AH = 0x9; /* 114e:6a04 mov ah, 9 */
    TR(0x17ee6); CX = 0x1; /* 114e:6a06 mov cx, 1 */
    TR(0x17ee9); do_int(0x10); /* 114e:6a09 int 0x10 */
L17eeb:
    TR(0x17eeb); BX = POP(); /* 114e:6a0b pop bx */
    TR(0x17eec); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6a0c ret  */

/* ---- f_114e_6a10 */
L17ef0:
    TR(0x17ef0); PUSH(DX); /* 114e:6a10 push dx */
    TR(0x17ef1); AH = 0x3d; /* 114e:6a11 mov ah, 0x3d */
    TR(0x17ef3); do_int(0x21); /* 114e:6a13 int 0x21 */
L17ef5:
    TR(0x17ef5); DX = POP(); /* 114e:6a15 pop dx */
    TR(0x17ef6); if (!CF) goto L17efb; /* 114e:6a16 jae 0x17efb */
    TR(0x17ef8); DX = 0xc40e; /* 114e:6a18 mov dx, 0xc40e */
L17efb:
    TR(0x17efb); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6a1b ret  */

/* ---- f_114e_6a34 */
L17f14:
    TR(0x17f14); AH = 0x3f; /* 114e:6a34 mov ah, 0x3f */
    TR(0x17f16); do_int(0x21); /* 114e:6a36 int 0x21 */
L17f18:
    TR(0x17f18); DX = 0xc426; /* 114e:6a38 mov dx, 0xc426 */
    TR(0x17f1b); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6a3b ret  */

/* ---- f_114e_6a3c */
L17f1c:
    TR(0x17f1c); PUSH(DX); /* 114e:6a3c push dx */
    TR(0x17f1d); AH = 0x3e; /* 114e:6a3d mov ah, 0x3e */
    TR(0x17f1f); do_int(0x21); /* 114e:6a3f int 0x21 */
L17f21:
    TR(0x17f21); DX = POP(); /* 114e:6a41 pop dx */
    TR(0x17f22); if (!CF) goto L17f27; /* 114e:6a42 jae 0x17f27 */
    TR(0x17f24); DX = 0xc46f; /* 114e:6a44 mov dx, 0xc46f */
L17f27:
    TR(0x17f27); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6a47 ret  */

/* ---- f_114e_6a9f */
L17f7f:
    TR(0x17f7f); PUSH(AX); /* 114e:6a9f push ax */
    TR(0x17f80); PUSH(DS_); /* 114e:6aa0 push ds */
    TR(0x17f81); ES_ = POP(); /* 114e:6aa1 pop es */
    TR(0x17f82); DI = DX; /* 114e:6aa2 mov di, dx */
    TR(0x17f84); CX = 0xffff; /* 114e:6aa4 mov cx, 0xffff */
    TR(0x17f87); AL = 0x0; /* 114e:6aa7 mov al, 0 */
    TR(0x17f89); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 114e:6aa9 repne scasb al, byte ptr es:[di] */
    TR(0x17f8b); DI--; /* 114e:6aab dec di */
    TR(0x17f8c); WB(DS_, DI, 0x24); /* 114e:6aac mov byte ptr [di], 0x24 */
    TR(0x17f8f); AH = 0x9; /* 114e:6aaf mov ah, 9 */
    TR(0x17f91); do_int(0x21); /* 114e:6ab1 int 0x21 */
    TR(0x17f93); DX = POP(); /* 114e:6ab3 pop dx */
    TR(0x17f94); DX |= DX; /* 114e:6ab4 or dx, dx */
    TR(0x17f96); if ((uint16_t)DX == 0) goto L17ffa; /* 114e:6ab6 je 0x17ffa */
    TR(0x17f98); /* 114e:6ab8 cmp dl, 2 */
    TR(0x17f9b); if (DL != 0x2) goto L17fa3; /* 114e:6abb jne 0x17fa3 */
    TR(0x17f9d); DX = 0xc487; /* 114e:6abd mov dx, 0xc487 */
    TR(0x17fa0); goto L17fef; /* 114e:6ac0 jmp 0x17fef */
L17fa3:
    TR(0x17fa3); /* 114e:6ac3 cmp dl, 3 */
    TR(0x17fa6); if (DL != 0x3) goto L17fae; /* 114e:6ac6 jne 0x17fae */
    TR(0x17fa8); DX = 0xc499; /* 114e:6ac8 mov dx, 0xc499 */
    TR(0x17fab); goto L17fef; /* 114e:6acb jmp 0x17fef */
L17fae:
    TR(0x17fae); /* 114e:6ace cmp dl, 4 */
    TR(0x17fb1); if (DL != 0x4) goto L17fb9; /* 114e:6ad1 jne 0x17fb9 */
    TR(0x17fb3); DX = 0xc4ab; /* 114e:6ad3 mov dx, 0xc4ab */
    TR(0x17fb6); goto L17fef; /* 114e:6ad6 jmp 0x17fef */
L17fb9:
    TR(0x17fb9); /* 114e:6ad9 cmp dl, 5 */
    TR(0x17fbc); if (DL != 0x5) goto L17fc4; /* 114e:6adc jne 0x17fc4 */
    TR(0x17fbe); DX = 0xc4cf; /* 114e:6ade mov dx, 0xc4cf */
    TR(0x17fc1); goto L17fef; /* 114e:6ae1 jmp 0x17fef */
L17fc4:
    TR(0x17fc4); /* 114e:6ae4 cmp dl, 6 */
    TR(0x17fc7); if (DL != 0x6) goto L17fcf; /* 114e:6ae7 jne 0x17fcf */
    TR(0x17fc9); DX = 0xc4bd; /* 114e:6ae9 mov dx, 0xc4bd */
    TR(0x17fcc); goto L17fef; /* 114e:6aec jmp 0x17fef */
L17fcf:
    TR(0x17fcf); /* 114e:6aef cmp dl, 0xc */
    TR(0x17fd2); if (DL != 0xc) goto L17fda; /* 114e:6af2 jne 0x17fda */
    TR(0x17fd4); DX = 0xc4e0; /* 114e:6af4 mov dx, 0xc4e0 */
    TR(0x17fd7); goto L17fef; /* 114e:6af7 jmp 0x17fef */
L17fda:
    TR(0x17fda); PUSH(DX); /* 114e:6afa push dx */
    TR(0x17fdb); DX = 0xc4f1; /* 114e:6afb mov dx, 0xc4f1 */
    TR(0x17fde); AH = 0x9; /* 114e:6afe mov ah, 9 */
    TR(0x17fe0); do_int(0x21); /* 114e:6b00 int 0x21 */
    TR(0x17fe2); DX = POP(); /* 114e:6b02 pop dx */
    TR(0x17fe3); DI = 0xc50c; /* 114e:6b03 mov di, 0xc50c */
    TR(0x17fe6); PUSH(0x6b09); goto L18000; /* 114e:6b06 call 0x18000 */
L17fe9:
    TR(0x17fe9); DI = 0xc510; /* 114e:6b09 mov di, 0xc510 */
    TR(0x17fec); WB(DS_, DI, 0x24); /* 114e:6b0c mov byte ptr [di], 0x24 */
L17fef:
    TR(0x17fef); AH = 0x9; /* 114e:6b0f mov ah, 9 */
    TR(0x17ff1); do_int(0x21); /* 114e:6b11 int 0x21 */
    TR(0x17ff3); DX = 0xc508; /* 114e:6b13 mov dx, 0xc508 */
    TR(0x17ff6); AH = 0x9; /* 114e:6b16 mov ah, 9 */
    TR(0x17ff8); do_int(0x21); /* 114e:6b18 int 0x21 */
L17ffa:
    TR(0x17ffa); AX = 0x4c01; /* 114e:6b1a mov ax, 0x4c01 */
    TR(0x17ffd); do_int(0x21); /* 114e:6b1d int 0x21 */
    TR(0x17fff); WB(DS_, (uint16_t)(BX + DI + 0x50), (uint8_t)(RB(DS_, (uint16_t)(BX + DI + 0x50)) + DL)); /* 114e:6b1f add byte ptr [bx + di + 0x50], dl */
    goto L18002;

/* ---- f_114e_6b20 */
L18000:
    TR(0x18000); PUSH(CX); /* 114e:6b20 push cx */
    TR(0x18001); PUSH(AX); /* 114e:6b21 push ax */
L18002:
    TR(0x18002); PUSH(DI); /* 114e:6b22 push di */
    TR(0x18003); CX = 0x4; /* 114e:6b23 mov cx, 4 */
L18006:
    TR(0x18006); PUSH(CX); /* 114e:6b26 push cx */
    TR(0x18007); CL = 0x4; /* 114e:6b27 mov cl, 4 */
    TR(0x18009); { uint16_t a_ = DX; unsigned n_ = CL & 0x1f, k_ = n_ % 16;   if (n_) { uint16_t r_ = k_ ? (uint16_t)((a_ << k_) | (a_ >> (16 - k_))) : a_;     DX = r_;   } } /* 114e:6b29 rol dx, cl */
    TR(0x1800b); AL = DL; /* 114e:6b2b mov al, dl */
    TR(0x1800d); { uint8_t a_ = AL, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   CF = 0; } /* 114e:6b2d and al, 0xf */
    TR(0x1800f); { uint8_t o_ = AL; int c_ = CF; if ((AL & 0xf) > 9) AL += 6; if (o_ > 0x99 || c_) { AL += 0x60; CF = 1; } else CF = 0; ZF = (AL == 0); SF = AL >> 7; } /* 114e:6b2f daa  */
    TR(0x18010); { uint8_t a_ = AL, b_ = 0xf0; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   CF = (r_ > 0xff); } /* 114e:6b30 add al, 0xf0 */
    TR(0x18012); { uint8_t a_ = AL, b_ = 0x40; unsigned r_ = (unsigned)a_ + b_ + CF;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 114e:6b32 adc al, 0x40 */
    TR(0x18014); STOSB(); /* 114e:6b34 stosb byte ptr es:[di], al */
    TR(0x18015); CX = POP(); /* 114e:6b35 pop cx */
    TR(0x18016); if (--CX) goto L18006; /* 114e:6b36 loop 0x18006 */
    TR(0x18018); WB(DS_, DI, 0x0); /* 114e:6b38 mov byte ptr [di], 0 */
    TR(0x1801b); DI = POP(); /* 114e:6b3b pop di */
    TR(0x1801c); DX = DI; /* 114e:6b3c mov dx, di */
    TR(0x1801e); AX = POP(); /* 114e:6b3e pop ax */
    TR(0x1801f); CX = POP(); /* 114e:6b3f pop cx */
    TR(0x18020); { uint16_t o_ = POP(); jkey = 0x114e0 + o_; goto dispatch; } /* 114e:6b40 ret  */

dispatch:
    switch (jkey) {
    case 0x114e0: goto L114e0;
    case 0x114f2: goto L114f2;
    case 0x11509: goto L11509;
    case 0x11511: goto L11511;
    case 0x1151c: goto L1151c;
    case 0x1151e: goto L1151e;
    case 0x11526: goto L11526;
    case 0x11530: goto L11530;
    case 0x11535: goto L11535;
    case 0x1153e: goto L1153e;
    case 0x11540: goto L11540;
    case 0x11546: goto L11546;
    case 0x11548: goto L11548;
    case 0x1154e: goto L1154e;
    case 0x11564: goto L11564;
    case 0x1156c: goto L1156c;
    case 0x11581: goto L11581;
    case 0x1158b: goto L1158b;
    case 0x115a7: goto L115a7;
    case 0x115b0: goto L115b0;
    case 0x115cd: goto L115cd;
    case 0x115e7: goto L115e7;
    case 0x115ed: goto L115ed;
    case 0x115f4: goto L115f4;
    case 0x115fa: goto L115fa;
    case 0x115fd: goto L115fd;
    case 0x1160a: goto L1160a;
    case 0x11679: goto L11679;
    case 0x1167c: goto L1167c;
    case 0x116e3: goto L116e3;
    case 0x116ea: goto L116ea;
    case 0x116f2: goto L116f2;
    case 0x116f9: goto L116f9;
    case 0x116fc: goto L116fc;
    case 0x116ff: goto L116ff;
    case 0x11702: goto L11702;
    case 0x11705: goto L11705;
    case 0x1170c: goto L1170c;
    case 0x1170f: goto L1170f;
    case 0x11712: goto L11712;
    case 0x11715: goto L11715;
    case 0x11718: goto L11718;
    case 0x1171b: goto L1171b;
    case 0x1171e: goto L1171e;
    case 0x11721: goto L11721;
    case 0x11728: goto L11728;
    case 0x1178a: goto L1178a;
    case 0x1178b: goto L1178b;
    case 0x1178c: goto L1178c;
    case 0x117b9: goto L117b9;
    case 0x117c6: goto L117c6;
    case 0x117cf: goto L117cf;
    case 0x117e9: goto L117e9;
    case 0x117f6: goto L117f6;
    case 0x117f7: goto L117f7;
    case 0x117f8: goto L117f8;
    case 0x1181f: goto L1181f;
    case 0x11823: goto L11823;
    case 0x1185a: goto L1185a;
    case 0x1185e: goto L1185e;
    case 0x1188a: goto L1188a;
    case 0x1188f: goto L1188f;
    case 0x118c0: goto L118c0;
    case 0x118c7: goto L118c7;
    case 0x118e0: goto L118e0;
    case 0x118e4: goto L118e4;
    case 0x118e9: goto L118e9;
    case 0x118ef: goto L118ef;
    case 0x118f4: goto L118f4;
    case 0x118fc: goto L118fc;
    case 0x11915: goto L11915;
    case 0x11919: goto L11919;
    case 0x1191e: goto L1191e;
    case 0x11924: goto L11924;
    case 0x11929: goto L11929;
    case 0x1192f: goto L1192f;
    case 0x1195f: goto L1195f;
    case 0x11969: goto L11969;
    case 0x11970: goto L11970;
    case 0x11973: goto L11973;
    case 0x11993: goto L11993;
    case 0x11996: goto L11996;
    case 0x119b5: goto L119b5;
    case 0x119ba: goto L119ba;
    case 0x11a36: goto L11a36;
    case 0x11a3e: goto L11a3e;
    case 0x11a48: goto L11a48;
    case 0x11a4c: goto L11a4c;
    case 0x11a98: goto L11a98;
    case 0x11a9c: goto L11a9c;
    case 0x11b25: goto L11b25;
    case 0x11b2a: goto L11b2a;
    case 0x11b2d: goto L11b2d;
    case 0x11b42: goto L11b42;
    case 0x11b43: goto L11b43;
    case 0x11be6: goto L11be6;
    case 0x11bf8: goto L11bf8;
    case 0x11c16: goto L11c16;
    case 0x11c49: goto L11c49;
    case 0x11c59: goto L11c59;
    case 0x11cf1: goto L11cf1;
    case 0x11cff: goto L11cff;
    case 0x11d0a: goto L11d0a;
    case 0x11d22: goto L11d22;
    case 0x11d26: goto L11d26;
    case 0x11d41: goto L11d41;
    case 0x11d50: goto L11d50;
    case 0x11d57: goto L11d57;
    case 0x11d5a: goto L11d5a;
    case 0x11d61: goto L11d61;
    case 0x11d6a: goto L11d6a;
    case 0x11d71: goto L11d71;
    case 0x11d78: goto L11d78;
    case 0x11d7f: goto L11d7f;
    case 0x11d95: goto L11d95;
    case 0x11d9d: goto L11d9d;
    case 0x11da4: goto L11da4;
    case 0x11dac: goto L11dac;
    case 0x11db3: goto L11db3;
    case 0x11dba: goto L11dba;
    case 0x11dc1: goto L11dc1;
    case 0x11dc4: goto L11dc4;
    case 0x11dcb: goto L11dcb;
    case 0x11dd2: goto L11dd2;
    case 0x11ddc: goto L11ddc;
    case 0x11ddd: goto L11ddd;
    case 0x11e02: goto L11e02;
    case 0x11e0f: goto L11e0f;
    case 0x11e16: goto L11e16;
    case 0x11e1c: goto L11e1c;
    case 0x11e28: goto L11e28;
    case 0x11e2e: goto L11e2e;
    case 0x11e39: goto L11e39;
    case 0x11e47: goto L11e47;
    case 0x11e53: goto L11e53;
    case 0x11e5a: goto L11e5a;
    case 0x11e66: goto L11e66;
    case 0x11e6c: goto L11e6c;
    case 0x11e71: goto L11e71;
    case 0x11e7d: goto L11e7d;
    case 0x11e83: goto L11e83;
    case 0x11e88: goto L11e88;
    case 0x11e89: goto L11e89;
    case 0x11e9a: goto L11e9a;
    case 0x11ea3: goto L11ea3;
    case 0x11ea8: goto L11ea8;
    case 0x11eb5: goto L11eb5;
    case 0x11eb8: goto L11eb8;
    case 0x11ebc: goto L11ebc;
    case 0x11ecd: goto L11ecd;
    case 0x11ed5: goto L11ed5;
    case 0x11edc: goto L11edc;
    case 0x11ee3: goto L11ee3;
    case 0x11ef1: goto L11ef1;
    case 0x11ef4: goto L11ef4;
    case 0x11ef7: goto L11ef7;
    case 0x11ef9: goto L11ef9;
    case 0x11f0a: goto L11f0a;
    case 0x11f26: goto L11f26;
    case 0x11f37: goto L11f37;
    case 0x11f3e: goto L11f3e;
    case 0x11f4b: goto L11f4b;
    case 0x11f5a: goto L11f5a;
    case 0x11f5d: goto L11f5d;
    case 0x11f60: goto L11f60;
    case 0x11f63: goto L11f63;
    case 0x11f66: goto L11f66;
    case 0x11f6c: goto L11f6c;
    case 0x11f6f: goto L11f6f;
    case 0x11f71: goto L11f71;
    case 0x11f82: goto L11f82;
    case 0x11f93: goto L11f93;
    case 0x11fac: goto L11fac;
    case 0x11fc3: goto L11fc3;
    case 0x11fc6: goto L11fc6;
    case 0x11fca: goto L11fca;
    case 0x11ff1: goto L11ff1;
    case 0x12006: goto L12006;
    case 0x12064: goto L12064;
    case 0x12077: goto L12077;
    case 0x1208c: goto L1208c;
    case 0x1209d: goto L1209d;
    case 0x120b8: goto L120b8;
    case 0x120bf: goto L120bf;
    case 0x120d0: goto L120d0;
    case 0x120d5: goto L120d5;
    case 0x120e6: goto L120e6;
    case 0x120eb: goto L120eb;
    case 0x12106: goto L12106;
    case 0x12119: goto L12119;
    case 0x1211a: goto L1211a;
    case 0x12126: goto L12126;
    case 0x1213a: goto L1213a;
    case 0x12142: goto L12142;
    case 0x1214c: goto L1214c;
    case 0x1214e: goto L1214e;
    case 0x1215b: goto L1215b;
    case 0x12163: goto L12163;
    case 0x12169: goto L12169;
    case 0x1217a: goto L1217a;
    case 0x1219b: goto L1219b;
    case 0x121a0: goto L121a0;
    case 0x121b1: goto L121b1;
    case 0x121d2: goto L121d2;
    case 0x121d7: goto L121d7;
    case 0x1220b: goto L1220b;
    case 0x1220e: goto L1220e;
    case 0x12211: goto L12211;
    case 0x12218: goto L12218;
    case 0x1222b: goto L1222b;
    case 0x1223e: goto L1223e;
    case 0x12245: goto L12245;
    case 0x12260: goto L12260;
    case 0x12291: goto L12291;
    case 0x12298: goto L12298;
    case 0x12309: goto L12309;
    case 0x12314: goto L12314;
    case 0x1232e: goto L1232e;
    case 0x12345: goto L12345;
    case 0x1235c: goto L1235c;
    case 0x12373: goto L12373;
    case 0x12374: goto L12374;
    case 0x1237d: goto L1237d;
    case 0x12384: goto L12384;
    case 0x12389: goto L12389;
    case 0x12392: goto L12392;
    case 0x12399: goto L12399;
    case 0x1239e: goto L1239e;
    case 0x123a7: goto L123a7;
    case 0x123ae: goto L123ae;
    case 0x123b3: goto L123b3;
    case 0x123bc: goto L123bc;
    case 0x123c3: goto L123c3;
    case 0x123c8: goto L123c8;
    case 0x123d1: goto L123d1;
    case 0x123d8: goto L123d8;
    case 0x123ee: goto L123ee;
    case 0x123f7: goto L123f7;
    case 0x123fe: goto L123fe;
    case 0x12414: goto L12414;
    case 0x1241d: goto L1241d;
    case 0x12424: goto L12424;
    case 0x1243a: goto L1243a;
    case 0x1244d: goto L1244d;
    case 0x12460: goto L12460;
    case 0x12473: goto L12473;
    case 0x1247c: goto L1247c;
    case 0x12483: goto L12483;
    case 0x12499: goto L12499;
    case 0x124ac: goto L124ac;
    case 0x124b3: goto L124b3;
    case 0x124ca: goto L124ca;
    case 0x124d6: goto L124d6;
    case 0x124df: goto L124df;
    case 0x124e6: goto L124e6;
    case 0x12500: goto L12500;
    case 0x12510: goto L12510;
    case 0x12527: goto L12527;
    case 0x1254a: goto L1254a;
    case 0x1256d: goto L1256d;
    case 0x12582: goto L12582;
    case 0x12589: goto L12589;
    case 0x125a3: goto L125a3;
    case 0x125b3: goto L125b3;
    case 0x125bc: goto L125bc;
    case 0x125c3: goto L125c3;
    case 0x125dd: goto L125dd;
    case 0x125ed: goto L125ed;
    case 0x125f6: goto L125f6;
    case 0x125fd: goto L125fd;
    case 0x12617: goto L12617;
    case 0x12627: goto L12627;
    case 0x12628: goto L12628;
    case 0x12645: goto L12645;
    case 0x12650: goto L12650;
    case 0x12664: goto L12664;
    case 0x12670: goto L12670;
    case 0x12674: goto L12674;
    case 0x1267b: goto L1267b;
    case 0x12682: goto L12682;
    case 0x12684: goto L12684;
    case 0x12687: goto L12687;
    case 0x1268f: goto L1268f;
    case 0x12693: goto L12693;
    case 0x126a1: goto L126a1;
    case 0x126a5: goto L126a5;
    case 0x126a7: goto L126a7;
    case 0x126c4: goto L126c4;
    case 0x126ce: goto L126ce;
    case 0x126d8: goto L126d8;
    case 0x126db: goto L126db;
    case 0x126e4: goto L126e4;
    case 0x12702: goto L12702;
    case 0x127e8: goto L127e8;
    case 0x12842: goto L12842;
    case 0x1284b: goto L1284b;
    case 0x12892: goto L12892;
    case 0x1289c: goto L1289c;
    case 0x128d7: goto L128d7;
    case 0x128da: goto L128da;
    case 0x128df: goto L128df;
    case 0x128e2: goto L128e2;
    case 0x128ec: goto L128ec;
    case 0x128f5: goto L128f5;
    case 0x12932: goto L12932;
    case 0x12995: goto L12995;
    case 0x129f8: goto L129f8;
    case 0x12a01: goto L12a01;
    case 0x12aae: goto L12aae;
    case 0x12ab1: goto L12ab1;
    case 0x12ab6: goto L12ab6;
    case 0x12ab9: goto L12ab9;
    case 0x12ac2: goto L12ac2;
    case 0x12ac9: goto L12ac9;
    case 0x12ad0: goto L12ad0;
    case 0x12ae1: goto L12ae1;
    case 0x12ae4: goto L12ae4;
    case 0x12aeb: goto L12aeb;
    case 0x12af7: goto L12af7;
    case 0x12afe: goto L12afe;
    case 0x12b0a: goto L12b0a;
    case 0x12b13: goto L12b13;
    case 0x12b16: goto L12b16;
    case 0x12b1f: goto L12b1f;
    case 0x12b26: goto L12b26;
    case 0x12b41: goto L12b41;
    case 0x12b73: goto L12b73;
    case 0x12b7c: goto L12b7c;
    case 0x12b83: goto L12b83;
    case 0x12b9e: goto L12b9e;
    case 0x12ba5: goto L12ba5;
    case 0x12bc4: goto L12bc4;
    case 0x12bcd: goto L12bcd;
    case 0x12bd0: goto L12bd0;
    case 0x12bd9: goto L12bd9;
    case 0x12bdc: goto L12bdc;
    case 0x12be6: goto L12be6;
    case 0x12c01: goto L12c01;
    case 0x12c08: goto L12c08;
    case 0x12c39: goto L12c39;
    case 0x12c3e: goto L12c3e;
    case 0x12c41: goto L12c41;
    case 0x12c4a: goto L12c4a;
    case 0x12c51: goto L12c51;
    case 0x12c58: goto L12c58;
    case 0x12c6c: goto L12c6c;
    case 0x12c9e: goto L12c9e;
    case 0x12ca7: goto L12ca7;
    case 0x12cae: goto L12cae;
    case 0x12cb5: goto L12cb5;
    case 0x12cc6: goto L12cc6;
    case 0x12cc9: goto L12cc9;
    case 0x12cd0: goto L12cd0;
    case 0x12cdc: goto L12cdc;
    case 0x12ce3: goto L12ce3;
    case 0x12cfb: goto L12cfb;
    case 0x12d58: goto L12d58;
    case 0x12d61: goto L12d61;
    case 0x12dc1: goto L12dc1;
    case 0x12dc6: goto L12dc6;
    case 0x12dc9: goto L12dc9;
    case 0x12dd2: goto L12dd2;
    case 0x12dd9: goto L12dd9;
    case 0x12de0: goto L12de0;
    case 0x12df4: goto L12df4;
    case 0x12e26: goto L12e26;
    case 0x12e83: goto L12e83;
    case 0x12ee0: goto L12ee0;
    case 0x12ee9: goto L12ee9;
    case 0x12f49: goto L12f49;
    case 0x12f51: goto L12f51;
    case 0x12f5a: goto L12f5a;
    case 0x12f61: goto L12f61;
    case 0x12f7c: goto L12f7c;
    case 0x12fa5: goto L12fa5;
    case 0x12fae: goto L12fae;
    case 0x12fb5: goto L12fb5;
    case 0x12fd0: goto L12fd0;
    case 0x12fd7: goto L12fd7;
    case 0x12fe3: goto L12fe3;
    case 0x12fea: goto L12fea;
    case 0x12fed: goto L12fed;
    case 0x12ff6: goto L12ff6;
    case 0x12ff9: goto L12ff9;
    case 0x13002: goto L13002;
    case 0x13009: goto L13009;
    case 0x13010: goto L13010;
    case 0x13021: goto L13021;
    case 0x13024: goto L13024;
    case 0x1302b: goto L1302b;
    case 0x13037: goto L13037;
    case 0x1303e: goto L1303e;
    case 0x1304d: goto L1304d;
    case 0x13059: goto L13059;
    case 0x13063: goto L13063;
    case 0x1307d: goto L1307d;
    case 0x13084: goto L13084;
    case 0x1309a: goto L1309a;
    case 0x130a3: goto L130a3;
    case 0x130cd: goto L130cd;
    case 0x130f6: goto L130f6;
    case 0x13125: goto L13125;
    case 0x13129: goto L13129;
    case 0x13130: goto L13130;
    case 0x13135: goto L13135;
    case 0x1313f: goto L1313f;
    case 0x13155: goto L13155;
    case 0x1315c: goto L1315c;
    case 0x1315f: goto L1315f;
    case 0x13162: goto L13162;
    case 0x13182: goto L13182;
    case 0x13189: goto L13189;
    case 0x1318c: goto L1318c;
    case 0x13198: goto L13198;
    case 0x1319f: goto L1319f;
    case 0x131c4: goto L131c4;
    case 0x131e1: goto L131e1;
    case 0x131e7: goto L131e7;
    case 0x131ea: goto L131ea;
    case 0x131ed: goto L131ed;
    case 0x131ef: goto L131ef;
    case 0x131f1: goto L131f1;
    case 0x13203: goto L13203;
    case 0x13209: goto L13209;
    case 0x13232: goto L13232;
    case 0x132dc: goto L132dc;
    case 0x132de: goto L132de;
    case 0x132ea: goto L132ea;
    case 0x132f5: goto L132f5;
    case 0x132fa: goto L132fa;
    case 0x13314: goto L13314;
    case 0x13319: goto L13319;
    case 0x1331e: goto L1331e;
    case 0x13328: goto L13328;
    case 0x1332d: goto L1332d;
    case 0x13330: goto L13330;
    case 0x13331: goto L13331;
    case 0x13335: goto L13335;
    case 0x1333c: goto L1333c;
    case 0x1333d: goto L1333d;
    case 0x13344: goto L13344;
    case 0x13347: goto L13347;
    case 0x13351: goto L13351;
    case 0x1335b: goto L1335b;
    case 0x13366: goto L13366;
    case 0x13378: goto L13378;
    case 0x1337b: goto L1337b;
    case 0x13383: goto L13383;
    case 0x13388: goto L13388;
    case 0x1338b: goto L1338b;
    case 0x1338e: goto L1338e;
    case 0x13390: goto L13390;
    case 0x13393: goto L13393;
    case 0x13396: goto L13396;
    case 0x13399: goto L13399;
    case 0x133a0: goto L133a0;
    case 0x133a3: goto L133a3;
    case 0x133aa: goto L133aa;
    case 0x133ad: goto L133ad;
    case 0x133b9: goto L133b9;
    case 0x133c8: goto L133c8;
    case 0x133cf: goto L133cf;
    case 0x133e5: goto L133e5;
    case 0x133f8: goto L133f8;
    case 0x13411: goto L13411;
    case 0x13418: goto L13418;
    case 0x1341f: goto L1341f;
    case 0x13435: goto L13435;
    case 0x13448: goto L13448;
    case 0x13461: goto L13461;
    case 0x13464: goto L13464;
    case 0x13469: goto L13469;
    case 0x13470: goto L13470;
    case 0x13481: goto L13481;
    case 0x13488: goto L13488;
    case 0x13491: goto L13491;
    case 0x13498: goto L13498;
    case 0x1349f: goto L1349f;
    case 0x134a8: goto L134a8;
    case 0x134af: goto L134af;
    case 0x134b9: goto L134b9;
    case 0x134c1: goto L134c1;
    case 0x134c7: goto L134c7;
    case 0x134d2: goto L134d2;
    case 0x134da: goto L134da;
    case 0x134dd: goto L134dd;
    case 0x134df: goto L134df;
    case 0x134e2: goto L134e2;
    case 0x134e4: goto L134e4;
    case 0x134ec: goto L134ec;
    case 0x134f1: goto L134f1;
    case 0x13514: goto L13514;
    case 0x13528: goto L13528;
    case 0x1354e: goto L1354e;
    case 0x13555: goto L13555;
    case 0x1355f: goto L1355f;
    case 0x13572: goto L13572;
    case 0x13587: goto L13587;
    case 0x13591: goto L13591;
    case 0x1359d: goto L1359d;
    case 0x135ac: goto L135ac;
    case 0x135af: goto L135af;
    case 0x135b6: goto L135b6;
    case 0x135b9: goto L135b9;
    case 0x135c2: goto L135c2;
    case 0x135c9: goto L135c9;
    case 0x135cf: goto L135cf;
    case 0x135d2: goto L135d2;
    case 0x135de: goto L135de;
    case 0x135e5: goto L135e5;
    case 0x13612: goto L13612;
    case 0x1362a: goto L1362a;
    case 0x13636: goto L13636;
    case 0x13654: goto L13654;
    case 0x1365f: goto L1365f;
    case 0x1366b: goto L1366b;
    case 0x1366c: goto L1366c;
    case 0x13677: goto L13677;
    case 0x1367a: goto L1367a;
    case 0x1367d: goto L1367d;
    case 0x136db: goto L136db;
    case 0x13701: goto L13701;
    case 0x13704: goto L13704;
    case 0x13709: goto L13709;
    case 0x13713: goto L13713;
    case 0x1371e: goto L1371e;
    case 0x1371f: goto L1371f;
    case 0x13730: goto L13730;
    case 0x13739: goto L13739;
    case 0x13746: goto L13746;
    case 0x1374f: goto L1374f;
    case 0x1375c: goto L1375c;
    case 0x13765: goto L13765;
    case 0x13772: goto L13772;
    case 0x1377a: goto L1377a;
    case 0x13781: goto L13781;
    case 0x13786: goto L13786;
    case 0x1378d: goto L1378d;
    case 0x13792: goto L13792;
    case 0x13795: goto L13795;
    case 0x1379f: goto L1379f;
    case 0x137a5: goto L137a5;
    case 0x137af: goto L137af;
    case 0x137b5: goto L137b5;
    case 0x137bf: goto L137bf;
    case 0x137c5: goto L137c5;
    case 0x137cc: goto L137cc;
    case 0x137d6: goto L137d6;
    case 0x137e2: goto L137e2;
    case 0x137e5: goto L137e5;
    case 0x137ec: goto L137ec;
    case 0x137ef: goto L137ef;
    case 0x137f6: goto L137f6;
    case 0x137f9: goto L137f9;
    case 0x13804: goto L13804;
    case 0x1380a: goto L1380a;
    case 0x1380d: goto L1380d;
    case 0x13811: goto L13811;
    case 0x13818: goto L13818;
    case 0x1383b: goto L1383b;
    case 0x138d3: goto L138d3;
    case 0x138f1: goto L138f1;
    case 0x13908: goto L13908;
    case 0x1391f: goto L1391f;
    case 0x13936: goto L13936;
    case 0x1393f: goto L1393f;
    case 0x13946: goto L13946;
    case 0x13960: goto L13960;
    case 0x13969: goto L13969;
    case 0x13970: goto L13970;
    case 0x1398a: goto L1398a;
    case 0x13993: goto L13993;
    case 0x1399a: goto L1399a;
    case 0x139b4: goto L139b4;
    case 0x13a10: goto L13a10;
    case 0x13a17: goto L13a17;
    case 0x13a1a: goto L13a1a;
    case 0x13a25: goto L13a25;
    case 0x13a2c: goto L13a2c;
    case 0x13a32: goto L13a32;
    case 0x13a38: goto L13a38;
    case 0x13a3b: goto L13a3b;
    case 0x13a42: goto L13a42;
    case 0x13a48: goto L13a48;
    case 0x13a4e: goto L13a4e;
    case 0x13a5c: goto L13a5c;
    case 0x13a62: goto L13a62;
    case 0x13a69: goto L13a69;
    case 0x13a6c: goto L13a6c;
    case 0x13a7d: goto L13a7d;
    case 0x13ac4: goto L13ac4;
    case 0x13aca: goto L13aca;
    case 0x13ad3: goto L13ad3;
    case 0x13ad6: goto L13ad6;
    case 0x13aef: goto L13aef;
    case 0x13af6: goto L13af6;
    case 0x13b13: goto L13b13;
    case 0x13b1a: goto L13b1a;
    case 0x13b1c: goto L13b1c;
    case 0x13b24: goto L13b24;
    case 0x13b29: goto L13b29;
    case 0x13b31: goto L13b31;
    case 0x13b38: goto L13b38;
    case 0x13b3e: goto L13b3e;
    case 0x13b4c: goto L13b4c;
    case 0x13b4f: goto L13b4f;
    case 0x13b56: goto L13b56;
    case 0x13b59: goto L13b59;
    case 0x13b60: goto L13b60;
    case 0x13b81: goto L13b81;
    case 0x13b8e: goto L13b8e;
    case 0x13b91: goto L13b91;
    case 0x13b9e: goto L13b9e;
    case 0x13bc0: goto L13bc0;
    case 0x13bc3: goto L13bc3;
    case 0x13bcb: goto L13bcb;
    case 0x13bce: goto L13bce;
    case 0x13bd5: goto L13bd5;
    case 0x13bd8: goto L13bd8;
    case 0x13bdf: goto L13bdf;
    case 0x13bf0: goto L13bf0;
    case 0x13bf5: goto L13bf5;
    case 0x13bf8: goto L13bf8;
    case 0x13bfb: goto L13bfb;
    case 0x13c0b: goto L13c0b;
    case 0x13c18: goto L13c18;
    case 0x13c1b: goto L13c1b;
    case 0x13c1e: goto L13c1e;
    case 0x13c26: goto L13c26;
    case 0x13c33: goto L13c33;
    case 0x13c36: goto L13c36;
    case 0x13c39: goto L13c39;
    case 0x13c46: goto L13c46;
    case 0x13c53: goto L13c53;
    case 0x13c56: goto L13c56;
    case 0x13c60: goto L13c60;
    case 0x13c71: goto L13c71;
    case 0x13c7a: goto L13c7a;
    case 0x13c81: goto L13c81;
    case 0x13c89: goto L13c89;
    case 0x13c90: goto L13c90;
    case 0x13c96: goto L13c96;
    case 0x13cb4: goto L13cb4;
    case 0x13cbb: goto L13cbb;
    case 0x13cc1: goto L13cc1;
    case 0x13cc9: goto L13cc9;
    case 0x13cd0: goto L13cd0;
    case 0x13cd3: goto L13cd3;
    case 0x13cdd: goto L13cdd;
    case 0x13cf2: goto L13cf2;
    case 0x13cfb: goto L13cfb;
    case 0x13cff: goto L13cff;
    case 0x13d06: goto L13d06;
    case 0x13d10: goto L13d10;
    case 0x13d13: goto L13d13;
    case 0x13d1a: goto L13d1a;
    case 0x13d25: goto L13d25;
    case 0x13d2c: goto L13d2c;
    case 0x13d2f: goto L13d2f;
    case 0x13d36: goto L13d36;
    case 0x13d39: goto L13d39;
    case 0x13d41: goto L13d41;
    case 0x13d48: goto L13d48;
    case 0x13d4e: goto L13d4e;
    case 0x13d53: goto L13d53;
    case 0x13d5c: goto L13d5c;
    case 0x13d64: goto L13d64;
    case 0x13d6b: goto L13d6b;
    case 0x13d83: goto L13d83;
    case 0x13d8c: goto L13d8c;
    case 0x13da8: goto L13da8;
    case 0x13db1: goto L13db1;
    case 0x13db4: goto L13db4;
    case 0x13dba: goto L13dba;
    case 0x13dc1: goto L13dc1;
    case 0x13dc4: goto L13dc4;
    case 0x13dcb: goto L13dcb;
    case 0x13dd2: goto L13dd2;
    case 0x13dd9: goto L13dd9;
    case 0x13de2: goto L13de2;
    case 0x13dfe: goto L13dfe;
    case 0x13e0b: goto L13e0b;
    case 0x13e0e: goto L13e0e;
    case 0x13e15: goto L13e15;
    case 0x13e1e: goto L13e1e;
    case 0x13e3a: goto L13e3a;
    case 0x13e47: goto L13e47;
    case 0x13e4a: goto L13e4a;
    case 0x13e4b: goto L13e4b;
    case 0x13e74: goto L13e74;
    case 0x13e76: goto L13e76;
    case 0x13ed2: goto L13ed2;
    case 0x13f03: goto L13f03;
    case 0x13f14: goto L13f14;
    case 0x13f19: goto L13f19;
    case 0x13f33: goto L13f33;
    case 0x13f40: goto L13f40;
    case 0x13f47: goto L13f47;
    case 0x13f4b: goto L13f4b;
    case 0x13f51: goto L13f51;
    case 0x13fad: goto L13fad;
    case 0x13fb4: goto L13fb4;
    case 0x13fb7: goto L13fb7;
    case 0x13fba: goto L13fba;
    case 0x13fbc: goto L13fbc;
    case 0x140b9: goto L140b9;
    case 0x140dd: goto L140dd;
    case 0x140df: goto L140df;
    case 0x140f5: goto L140f5;
    case 0x140fb: goto L140fb;
    case 0x14104: goto L14104;
    case 0x1410a: goto L1410a;
    case 0x1410c: goto L1410c;
    case 0x1410e: goto L1410e;
    case 0x14111: goto L14111;
    case 0x14113: goto L14113;
    case 0x14116: goto L14116;
    case 0x14122: goto L14122;
    case 0x14127: goto L14127;
    case 0x14129: goto L14129;
    case 0x14130: goto L14130;
    case 0x1413b: goto L1413b;
    case 0x14141: goto L14141;
    case 0x14159: goto L14159;
    case 0x14171: goto L14171;
    case 0x14189: goto L14189;
    case 0x14190: goto L14190;
    case 0x14197: goto L14197;
    case 0x1419f: goto L1419f;
    case 0x141a1: goto L141a1;
    case 0x141a3: goto L141a3;
    case 0x141ac: goto L141ac;
    case 0x141af: goto L141af;
    case 0x141b2: goto L141b2;
    case 0x141c3: goto L141c3;
    case 0x141d2: goto L141d2;
    case 0x141f9: goto L141f9;
    case 0x14205: goto L14205;
    case 0x14223: goto L14223;
    case 0x1422c: goto L1422c;
    case 0x14235: goto L14235;
    case 0x1424a: goto L1424a;
    case 0x14260: goto L14260;
    case 0x1427d: goto L1427d;
    case 0x1427e: goto L1427e;
    case 0x14285: goto L14285;
    case 0x1428d: goto L1428d;
    case 0x14290: goto L14290;
    case 0x14293: goto L14293;
    case 0x14296: goto L14296;
    case 0x14299: goto L14299;
    case 0x1429c: goto L1429c;
    case 0x1429d: goto L1429d;
    case 0x142a4: goto L142a4;
    case 0x142ab: goto L142ab;
    case 0x142ae: goto L142ae;
    case 0x142b8: goto L142b8;
    case 0x142ba: goto L142ba;
    case 0x142bc: goto L142bc;
    case 0x142c7: goto L142c7;
    case 0x142c9: goto L142c9;
    case 0x142df: goto L142df;
    case 0x142f4: goto L142f4;
    case 0x142fb: goto L142fb;
    case 0x14302: goto L14302;
    case 0x1430b: goto L1430b;
    case 0x1430e: goto L1430e;
    case 0x14311: goto L14311;
    case 0x14313: goto L14313;
    case 0x1431a: goto L1431a;
    case 0x14323: goto L14323;
    case 0x1432a: goto L1432a;
    case 0x1432e: goto L1432e;
    case 0x14330: goto L14330;
    case 0x14334: goto L14334;
    case 0x1438b: goto L1438b;
    case 0x14391: goto L14391;
    case 0x14398: goto L14398;
    case 0x143ae: goto L143ae;
    case 0x143b4: goto L143b4;
    case 0x143c9: goto L143c9;
    case 0x143ca: goto L143ca;
    case 0x143d0: goto L143d0;
    case 0x143ec: goto L143ec;
    case 0x143f4: goto L143f4;
    case 0x143f7: goto L143f7;
    case 0x143f8: goto L143f8;
    case 0x143fe: goto L143fe;
    case 0x14401: goto L14401;
    case 0x1441d: goto L1441d;
    case 0x14420: goto L14420;
    case 0x14423: goto L14423;
    case 0x14424: goto L14424;
    case 0x14425: goto L14425;
    case 0x14439: goto L14439;
    case 0x14464: goto L14464;
    case 0x14471: goto L14471;
    case 0x14478: goto L14478;
    case 0x14491: goto L14491;
    case 0x14499: goto L14499;
    case 0x1449b: goto L1449b;
    case 0x144b4: goto L144b4;
    case 0x144bc: goto L144bc;
    case 0x144be: goto L144be;
    case 0x144d5: goto L144d5;
    case 0x144d9: goto L144d9;
    case 0x144e4: goto L144e4;
    case 0x144e5: goto L144e5;
    case 0x144f0: goto L144f0;
    case 0x144fa: goto L144fa;
    case 0x14501: goto L14501;
    case 0x14508: goto L14508;
    case 0x1450c: goto L1450c;
    case 0x14511: goto L14511;
    case 0x14518: goto L14518;
    case 0x14519: goto L14519;
    case 0x14520: goto L14520;
    case 0x14527: goto L14527;
    case 0x1452e: goto L1452e;
    case 0x14535: goto L14535;
    case 0x14536: goto L14536;
    case 0x1453a: goto L1453a;
    case 0x1453f: goto L1453f;
    case 0x14546: goto L14546;
    case 0x14550: goto L14550;
    case 0x14557: goto L14557;
    case 0x14563: goto L14563;
    case 0x1456b: goto L1456b;
    case 0x14572: goto L14572;
    case 0x14579: goto L14579;
    case 0x1457a: goto L1457a;
    case 0x14581: goto L14581;
    case 0x1458c: goto L1458c;
    case 0x14597: goto L14597;
    case 0x1459f: goto L1459f;
    case 0x145a4: goto L145a4;
    case 0x145ab: goto L145ab;
    case 0x145ac: goto L145ac;
    case 0x145b3: goto L145b3;
    case 0x145bb: goto L145bb;
    case 0x145c0: goto L145c0;
    case 0x145c7: goto L145c7;
    case 0x145d1: goto L145d1;
    case 0x145dc: goto L145dc;
    case 0x145e4: goto L145e4;
    case 0x145e9: goto L145e9;
    case 0x145f0: goto L145f0;
    case 0x145fa: goto L145fa;
    case 0x14605: goto L14605;
    case 0x1460d: goto L1460d;
    case 0x14612: goto L14612;
    case 0x14619: goto L14619;
    case 0x1462e: goto L1462e;
    case 0x1463d: goto L1463d;
    case 0x1463e: goto L1463e;
    case 0x14650: goto L14650;
    case 0x14656: goto L14656;
    case 0x1465c: goto L1465c;
    case 0x14664: goto L14664;
    case 0x1466c: goto L1466c;
    case 0x14679: goto L14679;
    case 0x14694: goto L14694;
    case 0x14697: goto L14697;
    case 0x146ad: goto L146ad;
    case 0x146b8: goto L146b8;
    case 0x146bb: goto L146bb;
    case 0x146db: goto L146db;
    case 0x146dc: goto L146dc;
    case 0x146f6: goto L146f6;
    case 0x1470b: goto L1470b;
    case 0x1470e: goto L1470e;
    case 0x1471c: goto L1471c;
    case 0x1474c: goto L1474c;
    case 0x14767: goto L14767;
    case 0x14769: goto L14769;
    case 0x14772: goto L14772;
    case 0x1477a: goto L1477a;
    case 0x14780: goto L14780;
    case 0x14782: goto L14782;
    case 0x14785: goto L14785;
    case 0x14788: goto L14788;
    case 0x14790: goto L14790;
    case 0x14797: goto L14797;
    case 0x147a0: goto L147a0;
    case 0x147a7: goto L147a7;
    case 0x147ae: goto L147ae;
    case 0x147ba: goto L147ba;
    case 0x147bf: goto L147bf;
    case 0x147c8: goto L147c8;
    case 0x147cf: goto L147cf;
    case 0x147d4: goto L147d4;
    case 0x147db: goto L147db;
    case 0x147dd: goto L147dd;
    case 0x147e4: goto L147e4;
    case 0x147e9: goto L147e9;
    case 0x147f2: goto L147f2;
    case 0x147f9: goto L147f9;
    case 0x147fe: goto L147fe;
    case 0x14805: goto L14805;
    case 0x1481b: goto L1481b;
    case 0x14826: goto L14826;
    case 0x1482d: goto L1482d;
    case 0x14834: goto L14834;
    case 0x14841: goto L14841;
    case 0x14848: goto L14848;
    case 0x14870: goto L14870;
    case 0x14873: goto L14873;
    case 0x14876: goto L14876;
    case 0x1487d: goto L1487d;
    case 0x14880: goto L14880;
    case 0x14887: goto L14887;
    case 0x1488a: goto L1488a;
    case 0x148c5: goto L148c5;
    case 0x148cc: goto L148cc;
    case 0x148cf: goto L148cf;
    case 0x148dd: goto L148dd;
    case 0x148e0: goto L148e0;
    case 0x148e7: goto L148e7;
    case 0x1497d: goto L1497d;
    case 0x149e3: goto L149e3;
    case 0x149ea: goto L149ea;
    case 0x149f2: goto L149f2;
    case 0x149f9: goto L149f9;
    case 0x14a01: goto L14a01;
    case 0x14a07: goto L14a07;
    case 0x14a19: goto L14a19;
    case 0x14a20: goto L14a20;
    case 0x14a2c: goto L14a2c;
    case 0x14a2f: goto L14a2f;
    case 0x14a36: goto L14a36;
    case 0x14a3d: goto L14a3d;
    case 0x14a49: goto L14a49;
    case 0x14a4c: goto L14a4c;
    case 0x14a4f: goto L14a4f;
    case 0x14a56: goto L14a56;
    case 0x14a59: goto L14a59;
    case 0x14a60: goto L14a60;
    case 0x14a63: goto L14a63;
    case 0x14a6e: goto L14a6e;
    case 0x14a71: goto L14a71;
    case 0x14a78: goto L14a78;
    case 0x14a7b: goto L14a7b;
    case 0x14a7d: goto L14a7d;
    case 0x14a80: goto L14a80;
    case 0x14a83: goto L14a83;
    case 0x14a86: goto L14a86;
    case 0x14a8d: goto L14a8d;
    case 0x14a94: goto L14a94;
    case 0x14a9b: goto L14a9b;
    case 0x14abe: goto L14abe;
    case 0x14ac4: goto L14ac4;
    case 0x14ac7: goto L14ac7;
    case 0x14aed: goto L14aed;
    case 0x14afa: goto L14afa;
    case 0x14b11: goto L14b11;
    case 0x14b1e: goto L14b1e;
    case 0x14b21: goto L14b21;
    case 0x14b28: goto L14b28;
    case 0x14b52: goto L14b52;
    case 0x14b6b: goto L14b6b;
    case 0x14b73: goto L14b73;
    case 0x14b8c: goto L14b8c;
    case 0x14b90: goto L14b90;
    case 0x14bae: goto L14bae;
    case 0x14bb5: goto L14bb5;
    case 0x14bb8: goto L14bb8;
    case 0x14bc0: goto L14bc0;
    case 0x14bc9: goto L14bc9;
    case 0x14bcf: goto L14bcf;
    case 0x14bec: goto L14bec;
    case 0x14bf9: goto L14bf9;
    case 0x14c1d: goto L14c1d;
    case 0x14c44: goto L14c44;
    case 0x14c7b: goto L14c7b;
    case 0x14c7e: goto L14c7e;
    case 0x14c91: goto L14c91;
    case 0x14c9d: goto L14c9d;
    case 0x14ca0: goto L14ca0;
    case 0x14ca8: goto L14ca8;
    case 0x14cab: goto L14cab;
    case 0x14cb2: goto L14cb2;
    case 0x14cb8: goto L14cb8;
    case 0x14cbb: goto L14cbb;
    case 0x14cd4: goto L14cd4;
    case 0x14cde: goto L14cde;
    case 0x14ce1: goto L14ce1;
    case 0x14ce8: goto L14ce8;
    case 0x14cef: goto L14cef;
    case 0x14cf6: goto L14cf6;
    case 0x14d0c: goto L14d0c;
    case 0x14d1a: goto L14d1a;
    case 0x14d21: goto L14d21;
    case 0x14d39: goto L14d39;
    case 0x14d45: goto L14d45;
    case 0x14d6b: goto L14d6b;
    case 0x14d72: goto L14d72;
    case 0x14d7a: goto L14d7a;
    case 0x14d7f: goto L14d7f;
    case 0x14d86: goto L14d86;
    case 0x14d89: goto L14d89;
    case 0x14d90: goto L14d90;
    case 0x14db1: goto L14db1;
    case 0x14db8: goto L14db8;
    case 0x14dc4: goto L14dc4;
    case 0x14dc6: goto L14dc6;
    case 0x14dc9: goto L14dc9;
    case 0x14ddb: goto L14ddb;
    case 0x14de7: goto L14de7;
    case 0x14df1: goto L14df1;
    case 0x14df7: goto L14df7;
    case 0x14e03: goto L14e03;
    case 0x14e15: goto L14e15;
    case 0x14e1c: goto L14e1c;
    case 0x14e20: goto L14e20;
    case 0x14e25: goto L14e25;
    case 0x14e35: goto L14e35;
    case 0x14e38: goto L14e38;
    case 0x14e4a: goto L14e4a;
    case 0x14e5e: goto L14e5e;
    case 0x14e68: goto L14e68;
    case 0x14e6b: goto L14e6b;
    case 0x14e7e: goto L14e7e;
    case 0x14e81: goto L14e81;
    case 0x14e84: goto L14e84;
    case 0x14e87: goto L14e87;
    case 0x14e8e: goto L14e8e;
    case 0x14e94: goto L14e94;
    case 0x14ea0: goto L14ea0;
    case 0x14ea7: goto L14ea7;
    case 0x14eaa: goto L14eaa;
    case 0x14ead: goto L14ead;
    case 0x14eb4: goto L14eb4;
    case 0x14eb7: goto L14eb7;
    case 0x14ec3: goto L14ec3;
    case 0x14ed2: goto L14ed2;
    case 0x14ed9: goto L14ed9;
    case 0x14eef: goto L14eef;
    case 0x14f02: goto L14f02;
    case 0x14f19: goto L14f19;
    case 0x14f1c: goto L14f1c;
    case 0x14f23: goto L14f23;
    case 0x14f2a: goto L14f2a;
    case 0x14f40: goto L14f40;
    case 0x14f53: goto L14f53;
    case 0x14f6a: goto L14f6a;
    case 0x14f6c: goto L14f6c;
    case 0x14f73: goto L14f73;
    case 0x14f84: goto L14f84;
    case 0x14f8b: goto L14f8b;
    case 0x14f94: goto L14f94;
    case 0x14f99: goto L14f99;
    case 0x14f9b: goto L14f9b;
    case 0x14fa2: goto L14fa2;
    case 0x14fab: goto L14fab;
    case 0x14fb0: goto L14fb0;
    case 0x14fb2: goto L14fb2;
    case 0x14fc1: goto L14fc1;
    case 0x14fca: goto L14fca;
    case 0x14fd0: goto L14fd0;
    case 0x14fdb: goto L14fdb;
    case 0x14fe7: goto L14fe7;
    case 0x14fef: goto L14fef;
    case 0x14ffd: goto L14ffd;
    case 0x15000: goto L15000;
    case 0x15013: goto L15013;
    case 0x15016: goto L15016;
    case 0x15019: goto L15019;
    case 0x1501c: goto L1501c;
    case 0x15023: goto L15023;
    case 0x1502b: goto L1502b;
    case 0x1502e: goto L1502e;
    case 0x15037: goto L15037;
    case 0x1504c: goto L1504c;
    case 0x15051: goto L15051;
    case 0x1505d: goto L1505d;
    case 0x15060: goto L15060;
    case 0x15062: goto L15062;
    case 0x15076: goto L15076;
    case 0x15096: goto L15096;
    case 0x1509f: goto L1509f;
    case 0x150a4: goto L150a4;
    case 0x150a6: goto L150a6;
    case 0x150be: goto L150be;
    case 0x150bf: goto L150bf;
    case 0x150d8: goto L150d8;
    case 0x150e5: goto L150e5;
    case 0x150e9: goto L150e9;
    case 0x150fb: goto L150fb;
    case 0x15103: goto L15103;
    case 0x1510f: goto L1510f;
    case 0x1511d: goto L1511d;
    case 0x15124: goto L15124;
    case 0x15130: goto L15130;
    case 0x15135: goto L15135;
    case 0x1513e: goto L1513e;
    case 0x15143: goto L15143;
    case 0x15146: goto L15146;
    case 0x1514f: goto L1514f;
    case 0x15162: goto L15162;
    case 0x15169: goto L15169;
    case 0x15180: goto L15180;
    case 0x15198: goto L15198;
    case 0x1519d: goto L1519d;
    case 0x151a4: goto L151a4;
    case 0x151ab: goto L151ab;
    case 0x151ad: goto L151ad;
    case 0x151ba: goto L151ba;
    case 0x151bb: goto L151bb;
    case 0x151c4: goto L151c4;
    case 0x151c5: goto L151c5;
    case 0x151d0: goto L151d0;
    case 0x151d3: goto L151d3;
    case 0x151dc: goto L151dc;
    case 0x151dd: goto L151dd;
    case 0x151e6: goto L151e6;
    case 0x151e7: goto L151e7;
    case 0x151ef: goto L151ef;
    case 0x151f4: goto L151f4;
    case 0x15200: goto L15200;
    case 0x15237: goto L15237;
    case 0x1523e: goto L1523e;
    case 0x1524c: goto L1524c;
    case 0x1524e: goto L1524e;
    case 0x1525d: goto L1525d;
    case 0x1529e: goto L1529e;
    case 0x152c1: goto L152c1;
    case 0x152ca: goto L152ca;
    case 0x152d2: goto L152d2;
    case 0x152d7: goto L152d7;
    case 0x152e3: goto L152e3;
    case 0x152ec: goto L152ec;
    case 0x152f4: goto L152f4;
    case 0x152f9: goto L152f9;
    case 0x152fa: goto L152fa;
    case 0x15303: goto L15303;
    case 0x1530a: goto L1530a;
    case 0x15311: goto L15311;
    case 0x15318: goto L15318;
    case 0x1531c: goto L1531c;
    case 0x15323: goto L15323;
    case 0x1532a: goto L1532a;
    case 0x15331: goto L15331;
    case 0x15338: goto L15338;
    case 0x1533b: goto L1533b;
    case 0x1534a: goto L1534a;
    case 0x15352: goto L15352;
    case 0x1535a: goto L1535a;
    case 0x1535d: goto L1535d;
    case 0x15362: goto L15362;
    case 0x15369: goto L15369;
    case 0x15370: goto L15370;
    case 0x15376: goto L15376;
    case 0x15381: goto L15381;
    case 0x15383: goto L15383;
    case 0x15384: goto L15384;
    case 0x15389: goto L15389;
    case 0x1539a: goto L1539a;
    case 0x1539b: goto L1539b;
    case 0x153eb: goto L153eb;
    case 0x153f0: goto L153f0;
    case 0x15417: goto L15417;
    case 0x15419: goto L15419;
    case 0x1541b: goto L1541b;
    case 0x1548d: goto L1548d;
    case 0x154bc: goto L154bc;
    case 0x154bf: goto L154bf;
    case 0x154c2: goto L154c2;
    case 0x154cf: goto L154cf;
    case 0x154d6: goto L154d6;
    case 0x154db: goto L154db;
    case 0x154e0: goto L154e0;
    case 0x154e5: goto L154e5;
    case 0x154eb: goto L154eb;
    case 0x154ed: goto L154ed;
    case 0x154f9: goto L154f9;
    case 0x154fe: goto L154fe;
    case 0x15503: goto L15503;
    case 0x15509: goto L15509;
    case 0x15515: goto L15515;
    case 0x1552d: goto L1552d;
    case 0x1552f: goto L1552f;
    case 0x1553e: goto L1553e;
    case 0x15581: goto L15581;
    case 0x15588: goto L15588;
    case 0x1558e: goto L1558e;
    case 0x155a3: goto L155a3;
    case 0x155aa: goto L155aa;
    case 0x155b1: goto L155b1;
    case 0x155b8: goto L155b8;
    case 0x155bf: goto L155bf;
    case 0x155c9: goto L155c9;
    case 0x155d0: goto L155d0;
    case 0x155d7: goto L155d7;
    case 0x155de: goto L155de;
    case 0x155e5: goto L155e5;
    case 0x155e8: goto L155e8;
    case 0x155f2: goto L155f2;
    case 0x155ff: goto L155ff;
    case 0x15606: goto L15606;
    case 0x1560d: goto L1560d;
    case 0x15610: goto L15610;
    case 0x15617: goto L15617;
    case 0x1561a: goto L1561a;
    case 0x15621: goto L15621;
    case 0x15624: goto L15624;
    case 0x1562b: goto L1562b;
    case 0x1562e: goto L1562e;
    case 0x15635: goto L15635;
    case 0x15638: goto L15638;
    case 0x15645: goto L15645;
    case 0x1564f: goto L1564f;
    case 0x15659: goto L15659;
    case 0x15663: goto L15663;
    case 0x1566d: goto L1566d;
    case 0x15674: goto L15674;
    case 0x1567b: goto L1567b;
    case 0x1567e: goto L1567e;
    case 0x15685: goto L15685;
    case 0x15688: goto L15688;
    case 0x1568f: goto L1568f;
    case 0x15692: goto L15692;
    case 0x15699: goto L15699;
    case 0x1569c: goto L1569c;
    case 0x156a6: goto L156a6;
    case 0x156b0: goto L156b0;
    case 0x156ba: goto L156ba;
    case 0x156c4: goto L156c4;
    case 0x156cb: goto L156cb;
    case 0x156ce: goto L156ce;
    case 0x156d1: goto L156d1;
    case 0x156d8: goto L156d8;
    case 0x156db: goto L156db;
    case 0x156e2: goto L156e2;
    case 0x156e5: goto L156e5;
    case 0x156ec: goto L156ec;
    case 0x156ef: goto L156ef;
    case 0x156f6: goto L156f6;
    case 0x156f9: goto L156f9;
    case 0x15703: goto L15703;
    case 0x1570d: goto L1570d;
    case 0x15717: goto L15717;
    case 0x15721: goto L15721;
    case 0x15728: goto L15728;
    case 0x1572b: goto L1572b;
    case 0x15735: goto L15735;
    case 0x15745: goto L15745;
    case 0x15750: goto L15750;
    case 0x1575b: goto L1575b;
    case 0x15766: goto L15766;
    case 0x15771: goto L15771;
    case 0x1577c: goto L1577c;
    case 0x1577f: goto L1577f;
    case 0x1578a: goto L1578a;
    case 0x15795: goto L15795;
    case 0x157a0: goto L157a0;
    case 0x157ab: goto L157ab;
    case 0x157b6: goto L157b6;
    case 0x15811: goto L15811;
    case 0x15839: goto L15839;
    case 0x1585b: goto L1585b;
    case 0x1585e: goto L1585e;
    case 0x15866: goto L15866;
    case 0x1586e: goto L1586e;
    case 0x15872: goto L15872;
    case 0x15890: goto L15890;
    case 0x158b2: goto L158b2;
    case 0x158d4: goto L158d4;
    case 0x158f6: goto L158f6;
    case 0x15918: goto L15918;
    case 0x1593a: goto L1593a;
    case 0x1595c: goto L1595c;
    case 0x1596b: goto L1596b;
    case 0x1597e: goto L1597e;
    case 0x15986: goto L15986;
    case 0x1599a: goto L1599a;
    case 0x159a0: goto L159a0;
    case 0x159aa: goto L159aa;
    case 0x159b4: goto L159b4;
    case 0x159c2: goto L159c2;
    case 0x159c8: goto L159c8;
    case 0x159de: goto L159de;
    case 0x159e1: goto L159e1;
    case 0x159e4: goto L159e4;
    case 0x159e8: goto L159e8;
    case 0x159fa: goto L159fa;
    case 0x15a06: goto L15a06;
    case 0x15a08: goto L15a08;
    case 0x15a12: goto L15a12;
    case 0x15a28: goto L15a28;
    case 0x15a3c: goto L15a3c;
    case 0x15a46: goto L15a46;
    case 0x15a48: goto L15a48;
    case 0x15a66: goto L15a66;
    case 0x15a7b: goto L15a7b;
    case 0x15a80: goto L15a80;
    case 0x15a87: goto L15a87;
    case 0x15ac1: goto L15ac1;
    case 0x15ad4: goto L15ad4;
    case 0x15ae7: goto L15ae7;
    case 0x15afa: goto L15afa;
    case 0x15b0d: goto L15b0d;
    case 0x15b20: goto L15b20;
    case 0x15b33: goto L15b33;
    case 0x15b46: goto L15b46;
    case 0x15b59: goto L15b59;
    case 0x15b62: goto L15b62;
    case 0x15b6c: goto L15b6c;
    case 0x15b7f: goto L15b7f;
    case 0x15b81: goto L15b81;
    case 0x15b92: goto L15b92;
    case 0x15ba5: goto L15ba5;
    case 0x15bb8: goto L15bb8;
    case 0x15bca: goto L15bca;
    case 0x15bd6: goto L15bd6;
    case 0x15bd8: goto L15bd8;
    case 0x15bf2: goto L15bf2;
    case 0x15c35: goto L15c35;
    case 0x15c5b: goto L15c5b;
    case 0x15c5e: goto L15c5e;
    case 0x15c75: goto L15c75;
    case 0x15c77: goto L15c77;
    case 0x15c78: goto L15c78;
    case 0x15c85: goto L15c85;
    case 0x15c91: goto L15c91;
    case 0x15c98: goto L15c98;
    case 0x15c9c: goto L15c9c;
    case 0x15ca5: goto L15ca5;
    case 0x15ca9: goto L15ca9;
    case 0x15cb3: goto L15cb3;
    case 0x15cb6: goto L15cb6;
    case 0x15cbd: goto L15cbd;
    case 0x15cbf: goto L15cbf;
    case 0x15cc6: goto L15cc6;
    case 0x15ccf: goto L15ccf;
    case 0x15cd3: goto L15cd3;
    case 0x15cdd: goto L15cdd;
    case 0x15ce0: goto L15ce0;
    case 0x15ce7: goto L15ce7;
    case 0x15ce9: goto L15ce9;
    case 0x15cf0: goto L15cf0;
    case 0x15cf2: goto L15cf2;
    case 0x15d73: goto L15d73;
    case 0x15d77: goto L15d77;
    case 0x15d80: goto L15d80;
    case 0x15d84: goto L15d84;
    case 0x15d8f: goto L15d8f;
    case 0x15d92: goto L15d92;
    case 0x15d9a: goto L15d9a;
    case 0x15d9c: goto L15d9c;
    case 0x15da3: goto L15da3;
    case 0x15dac: goto L15dac;
    case 0x15db0: goto L15db0;
    case 0x15dbb: goto L15dbb;
    case 0x15dbe: goto L15dbe;
    case 0x15dc6: goto L15dc6;
    case 0x15dc8: goto L15dc8;
    case 0x15dcf: goto L15dcf;
    case 0x15dd2: goto L15dd2;
    case 0x15dd6: goto L15dd6;
    case 0x15dd9: goto L15dd9;
    case 0x15de9: goto L15de9;
    case 0x15df1: goto L15df1;
    case 0x15e07: goto L15e07;
    case 0x15e16: goto L15e16;
    case 0x15e39: goto L15e39;
    case 0x15e5d: goto L15e5d;
    case 0x15e65: goto L15e65;
    case 0x15e6b: goto L15e6b;
    case 0x15e6f: goto L15e6f;
    case 0x15e72: goto L15e72;
    case 0x15e81: goto L15e81;
    case 0x15e8d: goto L15e8d;
    case 0x15e96: goto L15e96;
    case 0x15e9a: goto L15e9a;
    case 0x15e9c: goto L15e9c;
    case 0x15ea3: goto L15ea3;
    case 0x15ea5: goto L15ea5;
    case 0x15eac: goto L15eac;
    case 0x15eb5: goto L15eb5;
    case 0x15eb9: goto L15eb9;
    case 0x15ebb: goto L15ebb;
    case 0x15ec2: goto L15ec2;
    case 0x15ec4: goto L15ec4;
    case 0x15ecb: goto L15ecb;
    case 0x15ede: goto L15ede;
    case 0x15ee0: goto L15ee0;
    case 0x15ee9: goto L15ee9;
    case 0x15eeb: goto L15eeb;
    case 0x15efb: goto L15efb;
    case 0x15efd: goto L15efd;
    case 0x15f12: goto L15f12;
    case 0x15f14: goto L15f14;
    case 0x15f18: goto L15f18;
    case 0x15f1a: goto L15f1a;
    case 0x15f24: goto L15f24;
    case 0x15f26: goto L15f26;
    case 0x15f35: goto L15f35;
    case 0x15f36: goto L15f36;
    case 0x15f47: goto L15f47;
    case 0x15f5c: goto L15f5c;
    case 0x15f7e: goto L15f7e;
    case 0x15f9b: goto L15f9b;
    case 0x15fb8: goto L15fb8;
    case 0x15fbf: goto L15fbf;
    case 0x15fc2: goto L15fc2;
    case 0x15fc3: goto L15fc3;
    case 0x15fcb: goto L15fcb;
    case 0x15fe3: goto L15fe3;
    case 0x15fe8: goto L15fe8;
    case 0x15ff0: goto L15ff0;
    case 0x16008: goto L16008;
    case 0x1600d: goto L1600d;
    case 0x1602c: goto L1602c;
    case 0x16046: goto L16046;
    case 0x1604b: goto L1604b;
    case 0x16061: goto L16061;
    case 0x16066: goto L16066;
    case 0x16070: goto L16070;
    case 0x16077: goto L16077;
    case 0x1607b: goto L1607b;
    case 0x16084: goto L16084;
    case 0x160a5: goto L160a5;
    case 0x160b1: goto L160b1;
    case 0x160b9: goto L160b9;
    case 0x160c4: goto L160c4;
    case 0x160cf: goto L160cf;
    case 0x160f0: goto L160f0;
    case 0x16154: goto L16154;
    case 0x16160: goto L16160;
    case 0x16168: goto L16168;
    case 0x16173: goto L16173;
    case 0x1617e: goto L1617e;
    case 0x1619f: goto L1619f;
    case 0x16203: goto L16203;
    case 0x1620f: goto L1620f;
    case 0x16217: goto L16217;
    case 0x16222: goto L16222;
    case 0x1622d: goto L1622d;
    case 0x16236: goto L16236;
    case 0x1623e: goto L1623e;
    case 0x1624c: goto L1624c;
    case 0x1624e: goto L1624e;
    case 0x162b2: goto L162b2;
    case 0x162be: goto L162be;
    case 0x162c6: goto L162c6;
    case 0x162d1: goto L162d1;
    case 0x162dc: goto L162dc;
    case 0x162e5: goto L162e5;
    case 0x162ed: goto L162ed;
    case 0x162fb: goto L162fb;
    case 0x162fd: goto L162fd;
    case 0x16361: goto L16361;
    case 0x1636d: goto L1636d;
    case 0x16375: goto L16375;
    case 0x16380: goto L16380;
    case 0x1638b: goto L1638b;
    case 0x16396: goto L16396;
    case 0x163f3: goto L163f3;
    case 0x163ff: goto L163ff;
    case 0x16407: goto L16407;
    case 0x16412: goto L16412;
    case 0x1641d: goto L1641d;
    case 0x16428: goto L16428;
    case 0x16485: goto L16485;
    case 0x1648e: goto L1648e;
    case 0x16490: goto L16490;
    case 0x16493: goto L16493;
    case 0x16496: goto L16496;
    case 0x164a1: goto L164a1;
    case 0x164a9: goto L164a9;
    case 0x164b4: goto L164b4;
    case 0x164bf: goto L164bf;
    case 0x164c8: goto L164c8;
    case 0x164d0: goto L164d0;
    case 0x164de: goto L164de;
    case 0x164e0: goto L164e0;
    case 0x16544: goto L16544;
    case 0x1654f: goto L1654f;
    case 0x16557: goto L16557;
    case 0x16562: goto L16562;
    case 0x1656d: goto L1656d;
    case 0x16576: goto L16576;
    case 0x1657e: goto L1657e;
    case 0x1658c: goto L1658c;
    case 0x1658e: goto L1658e;
    case 0x165f2: goto L165f2;
    case 0x16656: goto L16656;
    case 0x1668f: goto L1668f;
    case 0x1669a: goto L1669a;
    case 0x166e3: goto L166e3;
    case 0x166e6: goto L166e6;
    case 0x1672b: goto L1672b;
    case 0x1672e: goto L1672e;
    case 0x16768: goto L16768;
    case 0x16772: goto L16772;
    case 0x16775: goto L16775;
    case 0x167b0: goto L167b0;
    case 0x167ba: goto L167ba;
    case 0x167bd: goto L167bd;
    case 0x167c4: goto L167c4;
    case 0x167c7: goto L167c7;
    case 0x16812: goto L16812;
    case 0x16857: goto L16857;
    case 0x16858: goto L16858;
    case 0x168c3: goto L168c3;
    case 0x168ce: goto L168ce;
    case 0x168d6: goto L168d6;
    case 0x168d9: goto L168d9;
    case 0x168e1: goto L168e1;
    case 0x168e9: goto L168e9;
    case 0x168f1: goto L168f1;
    case 0x1692d: goto L1692d;
    case 0x16935: goto L16935;
    case 0x1693d: goto L1693d;
    case 0x16945: goto L16945;
    case 0x16981: goto L16981;
    case 0x16989: goto L16989;
    case 0x16991: goto L16991;
    case 0x16999: goto L16999;
    case 0x169d5: goto L169d5;
    case 0x169dd: goto L169dd;
    case 0x169e5: goto L169e5;
    case 0x169ed: goto L169ed;
    case 0x16a28: goto L16a28;
    case 0x16a30: goto L16a30;
    case 0x16a38: goto L16a38;
    case 0x16a40: goto L16a40;
    case 0x16a79: goto L16a79;
    case 0x16a84: goto L16a84;
    case 0x16a8c: goto L16a8c;
    case 0x16a8f: goto L16a8f;
    case 0x16a97: goto L16a97;
    case 0x16a9f: goto L16a9f;
    case 0x16ae3: goto L16ae3;
    case 0x16aeb: goto L16aeb;
    case 0x16af3: goto L16af3;
    case 0x16afb: goto L16afb;
    case 0x16b37: goto L16b37;
    case 0x16b3f: goto L16b3f;
    case 0x16b47: goto L16b47;
    case 0x16b4f: goto L16b4f;
    case 0x16b8b: goto L16b8b;
    case 0x16b93: goto L16b93;
    case 0x16b9b: goto L16b9b;
    case 0x16ba3: goto L16ba3;
    case 0x16bde: goto L16bde;
    case 0x16be6: goto L16be6;
    case 0x16bee: goto L16bee;
    case 0x16bf6: goto L16bf6;
    case 0x16c2f: goto L16c2f;
    case 0x16c3a: goto L16c3a;
    case 0x16c42: goto L16c42;
    case 0x16c45: goto L16c45;
    case 0x16c4d: goto L16c4d;
    case 0x16c55: goto L16c55;
    case 0x16c5d: goto L16c5d;
    case 0x16c99: goto L16c99;
    case 0x16ca1: goto L16ca1;
    case 0x16ca9: goto L16ca9;
    case 0x16cb1: goto L16cb1;
    case 0x16ced: goto L16ced;
    case 0x16cf5: goto L16cf5;
    case 0x16cfd: goto L16cfd;
    case 0x16d05: goto L16d05;
    case 0x16d41: goto L16d41;
    case 0x16d49: goto L16d49;
    case 0x16d51: goto L16d51;
    case 0x16d59: goto L16d59;
    case 0x16d94: goto L16d94;
    case 0x16d9c: goto L16d9c;
    case 0x16da4: goto L16da4;
    case 0x16dac: goto L16dac;
    case 0x16de5: goto L16de5;
    case 0x16df0: goto L16df0;
    case 0x16df8: goto L16df8;
    case 0x16dfb: goto L16dfb;
    case 0x16e03: goto L16e03;
    case 0x16e0b: goto L16e0b;
    case 0x16e13: goto L16e13;
    case 0x16e4f: goto L16e4f;
    case 0x16e57: goto L16e57;
    case 0x16e5f: goto L16e5f;
    case 0x16e67: goto L16e67;
    case 0x16ea3: goto L16ea3;
    case 0x16eab: goto L16eab;
    case 0x16eb3: goto L16eb3;
    case 0x16ef7: goto L16ef7;
    case 0x16eff: goto L16eff;
    case 0x16f07: goto L16f07;
    case 0x16f0f: goto L16f0f;
    case 0x16f4a: goto L16f4a;
    case 0x16f52: goto L16f52;
    case 0x16f5a: goto L16f5a;
    case 0x16f62: goto L16f62;
    case 0x16f9b: goto L16f9b;
    case 0x16f9e: goto L16f9e;
    case 0x16fa3: goto L16fa3;
    case 0x16fae: goto L16fae;
    case 0x16fe0: goto L16fe0;
    case 0x16feb: goto L16feb;
    case 0x1701d: goto L1701d;
    case 0x17025: goto L17025;
    case 0x1702d: goto L1702d;
    case 0x17038: goto L17038;
    case 0x1706b: goto L1706b;
    case 0x17070: goto L17070;
    case 0x17078: goto L17078;
    case 0x17080: goto L17080;
    case 0x1708b: goto L1708b;
    case 0x170be: goto L170be;
    case 0x170c3: goto L170c3;
    case 0x170cb: goto L170cb;
    case 0x170d3: goto L170d3;
    case 0x170de: goto L170de;
    case 0x17110: goto L17110;
    case 0x17115: goto L17115;
    case 0x1711d: goto L1711d;
    case 0x17128: goto L17128;
    case 0x1716e: goto L1716e;
    case 0x17176: goto L17176;
    case 0x17181: goto L17181;
    case 0x171c7: goto L171c7;
    case 0x171cf: goto L171cf;
    case 0x171d7: goto L171d7;
    case 0x171e2: goto L171e2;
    case 0x17215: goto L17215;
    case 0x1721a: goto L1721a;
    case 0x17222: goto L17222;
    case 0x1722a: goto L1722a;
    case 0x17235: goto L17235;
    case 0x17268: goto L17268;
    case 0x1726d: goto L1726d;
    case 0x17275: goto L17275;
    case 0x1727d: goto L1727d;
    case 0x17288: goto L17288;
    case 0x172bb: goto L172bb;
    case 0x172c0: goto L172c0;
    case 0x172c8: goto L172c8;
    case 0x172d0: goto L172d0;
    case 0x172db: goto L172db;
    case 0x1730e: goto L1730e;
    case 0x17313: goto L17313;
    case 0x1731e: goto L1731e;
    case 0x17321: goto L17321;
    case 0x17328: goto L17328;
    case 0x1732b: goto L1732b;
    case 0x1732e: goto L1732e;
    case 0x17331: goto L17331;
    case 0x17338: goto L17338;
    case 0x1733f: goto L1733f;
    case 0x17342: goto L17342;
    case 0x17345: goto L17345;
    case 0x17348: goto L17348;
    case 0x1734f: goto L1734f;
    case 0x17352: goto L17352;
    case 0x17354: goto L17354;
    case 0x17357: goto L17357;
    case 0x1735e: goto L1735e;
    case 0x17361: goto L17361;
    case 0x17364: goto L17364;
    case 0x17367: goto L17367;
    case 0x17378: goto L17378;
    case 0x1737b: goto L1737b;
    case 0x1737e: goto L1737e;
    case 0x17388: goto L17388;
    case 0x1738b: goto L1738b;
    case 0x17390: goto L17390;
    case 0x1739b: goto L1739b;
    case 0x1739e: goto L1739e;
    case 0x173a1: goto L173a1;
    case 0x173a4: goto L173a4;
    case 0x173a7: goto L173a7;
    case 0x173aa: goto L173aa;
    case 0x173ad: goto L173ad;
    case 0x173b0: goto L173b0;
    case 0x173b2: goto L173b2;
    case 0x173b5: goto L173b5;
    case 0x173b8: goto L173b8;
    case 0x173bb: goto L173bb;
    case 0x173be: goto L173be;
    case 0x173c1: goto L173c1;
    case 0x173c4: goto L173c4;
    case 0x173c7: goto L173c7;
    case 0x173c9: goto L173c9;
    case 0x173d1: goto L173d1;
    case 0x173dc: goto L173dc;
    case 0x1741c: goto L1741c;
    case 0x17422: goto L17422;
    case 0x1742a: goto L1742a;
    case 0x17435: goto L17435;
    case 0x17475: goto L17475;
    case 0x1747b: goto L1747b;
    case 0x17483: goto L17483;
    case 0x1748e: goto L1748e;
    case 0x174ce: goto L174ce;
    case 0x174d3: goto L174d3;
    case 0x174d4: goto L174d4;
    case 0x174dc: goto L174dc;
    case 0x174e7: goto L174e7;
    case 0x17527: goto L17527;
    case 0x1752c: goto L1752c;
    case 0x1752d: goto L1752d;
    case 0x17535: goto L17535;
    case 0x17540: goto L17540;
    case 0x17580: goto L17580;
    case 0x17585: goto L17585;
    case 0x17586: goto L17586;
    case 0x1758e: goto L1758e;
    case 0x17599: goto L17599;
    case 0x175d9: goto L175d9;
    case 0x175de: goto L175de;
    case 0x175df: goto L175df;
    case 0x175e7: goto L175e7;
    case 0x175f2: goto L175f2;
    case 0x175f3: goto L175f3;
    case 0x17632: goto L17632;
    case 0x17676: goto L17676;
    case 0x1767e: goto L1767e;
    case 0x1768e: goto L1768e;
    case 0x176b9: goto L176b9;
    case 0x176c7: goto L176c7;
    case 0x176c8: goto L176c8;
    case 0x176d0: goto L176d0;
    case 0x176db: goto L176db;
    case 0x176e6: goto L176e6;
    case 0x176ea: goto L176ea;
    case 0x176fa: goto L176fa;
    case 0x176ff: goto L176ff;
    case 0x17712: goto L17712;
    case 0x17716: goto L17716;
    case 0x17726: goto L17726;
    case 0x1772b: goto L1772b;
    case 0x17735: goto L17735;
    case 0x1775d: goto L1775d;
    case 0x17760: goto L17760;
    case 0x1779f: goto L1779f;
    case 0x177a7: goto L177a7;
    case 0x177b7: goto L177b7;
    case 0x177e2: goto L177e2;
    case 0x177f0: goto L177f0;
    case 0x177f1: goto L177f1;
    case 0x177f9: goto L177f9;
    case 0x17804: goto L17804;
    case 0x1780f: goto L1780f;
    case 0x17813: goto L17813;
    case 0x17823: goto L17823;
    case 0x17828: goto L17828;
    case 0x1783b: goto L1783b;
    case 0x1783f: goto L1783f;
    case 0x1784f: goto L1784f;
    case 0x17854: goto L17854;
    case 0x1785e: goto L1785e;
    case 0x17886: goto L17886;
    case 0x17889: goto L17889;
    case 0x178c8: goto L178c8;
    case 0x178d0: goto L178d0;
    case 0x1790b: goto L1790b;
    case 0x1791a: goto L1791a;
    case 0x17922: goto L17922;
    case 0x1792d: goto L1792d;
    case 0x17938: goto L17938;
    case 0x1793c: goto L1793c;
    case 0x1794c: goto L1794c;
    case 0x17951: goto L17951;
    case 0x17964: goto L17964;
    case 0x17968: goto L17968;
    case 0x17978: goto L17978;
    case 0x1797d: goto L1797d;
    case 0x17987: goto L17987;
    case 0x179af: goto L179af;
    case 0x179b2: goto L179b2;
    case 0x179f1: goto L179f1;
    case 0x179f9: goto L179f9;
    case 0x17a34: goto L17a34;
    case 0x17a43: goto L17a43;
    case 0x17a4b: goto L17a4b;
    case 0x17a56: goto L17a56;
    case 0x17a61: goto L17a61;
    case 0x17a65: goto L17a65;
    case 0x17a75: goto L17a75;
    case 0x17a7a: goto L17a7a;
    case 0x17a8d: goto L17a8d;
    case 0x17a91: goto L17a91;
    case 0x17aa1: goto L17aa1;
    case 0x17aa6: goto L17aa6;
    case 0x17ab0: goto L17ab0;
    case 0x17ad8: goto L17ad8;
    case 0x17adb: goto L17adb;
    case 0x17b1a: goto L17b1a;
    case 0x17b22: goto L17b22;
    case 0x17b32: goto L17b32;
    case 0x17b5d: goto L17b5d;
    case 0x17b6b: goto L17b6b;
    case 0x17b6c: goto L17b6c;
    case 0x17b74: goto L17b74;
    case 0x17b7f: goto L17b7f;
    case 0x17b8a: goto L17b8a;
    case 0x17b8e: goto L17b8e;
    case 0x17b9e: goto L17b9e;
    case 0x17ba3: goto L17ba3;
    case 0x17bb6: goto L17bb6;
    case 0x17bba: goto L17bba;
    case 0x17bca: goto L17bca;
    case 0x17bcf: goto L17bcf;
    case 0x17bd9: goto L17bd9;
    case 0x17c01: goto L17c01;
    case 0x17c04: goto L17c04;
    case 0x17c43: goto L17c43;
    case 0x17c4b: goto L17c4b;
    case 0x17c5b: goto L17c5b;
    case 0x17c86: goto L17c86;
    case 0x17c94: goto L17c94;
    case 0x17c95: goto L17c95;
    case 0x17c9d: goto L17c9d;
    case 0x17ca8: goto L17ca8;
    case 0x17cb3: goto L17cb3;
    case 0x17cb7: goto L17cb7;
    case 0x17cc7: goto L17cc7;
    case 0x17ccc: goto L17ccc;
    case 0x17cdf: goto L17cdf;
    case 0x17ce3: goto L17ce3;
    case 0x17cf3: goto L17cf3;
    case 0x17cf8: goto L17cf8;
    case 0x17d02: goto L17d02;
    case 0x17d2a: goto L17d2a;
    case 0x17d2d: goto L17d2d;
    case 0x17d6c: goto L17d6c;
    case 0x17d81: goto L17d81;
    case 0x17d8a: goto L17d8a;
    case 0x17d8f: goto L17d8f;
    case 0x17d97: goto L17d97;
    case 0x17d99: goto L17d99;
    case 0x17da7: goto L17da7;
    case 0x17ec0: goto L17ec0;
    case 0x17ec4: goto L17ec4;
    case 0x17eca: goto L17eca;
    case 0x17ecd: goto L17ecd;
    case 0x17ed2: goto L17ed2;
    case 0x17ed7: goto L17ed7;
    case 0x17ee0: goto L17ee0;
    case 0x17eeb: goto L17eeb;
    case 0x17ef0: goto L17ef0;
    case 0x17ef5: goto L17ef5;
    case 0x17efb: goto L17efb;
    case 0x17f14: goto L17f14;
    case 0x17f18: goto L17f18;
    case 0x17f1c: goto L17f1c;
    case 0x17f21: goto L17f21;
    case 0x17f27: goto L17f27;
    case 0x17f7f: goto L17f7f;
    case 0x17fe9: goto L17fe9;
    case 0x18000: goto L18000;
    }
    if (jkey == KEY(PSPSEG, 0)) return;          /* retf to PSP:0000 (int 20h) */
    jkey = bb_unknown(jkey);
    goto dispatch;
}
