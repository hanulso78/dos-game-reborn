/* sc_code.c - Space Commanders (SPACECOM.EXE) translated by tools/asm2c.py.  Do not edit. */
#include "cpu.h"

void sc_run_code(void)
{
    uint32_t jkey;
    CS_ = SEG(0x0);
    goto L00000;

/* ---- f_0000_0000 */
L00000:
    TR(0x00000); IF_ = 0; /* 0000:0000 cli  */
    TR(0x00001); AX = SEG(0x13d); /* 0000:0001 mov ax, 0x13d */
    TR(0x00004); SS_ = AX; /* 0000:0004 mov ss, ax */
L00006:
    TR(0x00006); SP = 0x29d8; /* 0000:0006 mov sp, 0x29d8 */
L00009:
    TR(0x00009); PUSH(ES_); /* 0000:0009 push es */
    TR(0x0000a); AX = 0; /* 0000:000a xor ax, ax */
    TR(0x0000c); PUSH(AX); /* 0000:000c push ax */
    TR(0x0000d); ES_ = AX; /* 0000:000d mov es, ax */
    TR(0x0000f); CX = 0x40; /* 0000:000f mov cx, 0x40 */
    TR(0x00012); DI = 0x28d0; /* 0000:0012 mov di, 0x28d0 */
    TR(0x00015); AL = 0; /* 0000:0015 xor al, al */
L00017:
    TR(0x00017); while (CX) { STOSB(); CX--; } /* 0000:0017 rep stosb byte ptr es:[di], al */
L00019:
    TR(0x00019); AX = 0; /* 0000:0019 xor ax, ax */
    TR(0x0001b); DS_ = AX; /* 0000:001b mov ds, ax */
    TR(0x0001d); DI = 0x24; /* 0000:001d mov di, 0x24 */
    TR(0x00020); AX = RW(DS_, DI); /* 0000:0020 mov ax, word ptr [di] */
    TR(0x00022); WW(CS_, 0x36a, AX); /* 0000:0022 mov word ptr cs:[0x36a], ax */
    TR(0x00026); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 0000:0026 mov ax, word ptr [di + 2] */
    TR(0x00029); WW(CS_, 0x36c, AX); /* 0000:0029 mov word ptr cs:[0x36c], ax */
    TR(0x0002d); WW(DS_, DI, 0x32c); /* 0000:002d mov word ptr [di], 0x32c */
    TR(0x00031); WW(DS_, (uint16_t)(DI + 0x2), SEG(0x0)); /* 0000:0031 mov word ptr [di + 2], 0 */
    TR(0x00036); DI = 0x20; /* 0000:0036 mov di, 0x20 */
    TR(0x00039); AX = RW(DS_, DI); /* 0000:0039 mov ax, word ptr [di] */
    TR(0x0003b); WW(CS_, 0x114, AX); /* 0000:003b mov word ptr cs:[0x114], ax */
    TR(0x0003f); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 0000:003f mov ax, word ptr [di + 2] */
    TR(0x00042); WW(CS_, 0x116, AX); /* 0000:0042 mov word ptr cs:[0x116], ax */
    TR(0x00046); WW(DS_, DI, 0x94); /* 0000:0046 mov word ptr [di], 0x94 */
    TR(0x0004a); WW(DS_, (uint16_t)(DI + 0x2), SEG(0x0)); /* 0000:004a mov word ptr [di + 2], 0 */
    TR(0x0004f); AX = SEG(0x13d); /* 0000:004f mov ax, 0x13d */
    TR(0x00052); DS_ = AX; /* 0000:0052 mov ds, ax */
    TR(0x00054); AX = 0xb800; /* 0000:0054 mov ax, 0xb800 */
    TR(0x00057); ES_ = AX; /* 0000:0057 mov es, ax */
    TR(0x00059); AL = io_in(0x40); /* 0000:0059 in al, 0x40 */
    TR(0x0005b); AH = AL; /* 0000:005b mov ah, al */
    TR(0x0005d); AL = io_in(0x40); /* 0000:005d in al, 0x40 */
    TR(0x0005f); WW(DS_, 0x3, AX); /* 0000:005f mov word ptr [3], ax */
    TR(0x00062); WW(DS_, 0x1, AX); /* 0000:0062 mov word ptr [1], ax */
    TR(0x00065); WW(DS_, 0x5, 0x1); /* 0000:0065 mov word ptr [5], 1 */
    TR(0x0006b); AL = 0x36; /* 0000:006b mov al, 0x36 */
    TR(0x0006d); io_out(0x43, AL); /* 0000:006d out 0x43, al */
    TR(0x0006f); AX = 0x51e; /* 0000:006f mov ax, 0x51e */
    TR(0x00072); io_out(0x40, AL); /* 0000:0072 out 0x40, al */
    TR(0x00074); AL = AH; /* 0000:0074 mov al, ah */
    TR(0x00076); io_out(0x40, AL); /* 0000:0076 out 0x40, al */
    TR(0x00078); AL = 0xb6; /* 0000:0078 mov al, 0xb6 */
    TR(0x0007a); io_out(0x43, AL); /* 0000:007a out 0x43, al */
    TR(0x0007c); AX = 0x4; /* 0000:007c mov ax, 4 */
    TR(0x0007f); io_out(0x42, AL); /* 0000:007f out 0x42, al */
    TR(0x00081); AL = AH; /* 0000:0081 mov al, ah */
    TR(0x00083); io_out(0x42, AL); /* 0000:0083 out 0x42, al */
    TR(0x00085); AL = io_in(0x61); /* 0000:0085 in al, 0x61 */
    TR(0x00087); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0087 or al, 3 */
    TR(0x00089); io_out(0x61, AL); /* 0000:0089 out 0x61, al */
    TR(0x0008b); AX = 0x5; /* 0000:008b mov ax, 5 */
    TR(0x0008e); do_int(0x10); /* 0000:008e int 0x10 */
L00090:
    TR(0x00090); IF_ = 1; /* 0000:0090 sti  */
L00091:
    TR(0x00091); goto L00191; /* 0000:0091 jmp 0x191 */

/* ---- f_0000_0094 */
L00094:
    TR(0x00094); PUSH(DS_); /* 0000:0094 push ds */
    TR(0x00095); PUSH(AX); /* 0000:0095 push ax */
    TR(0x00096); AX = SEG(0x13d); /* 0000:0096 mov ax, 0x13d */
    TR(0x00099); DS_ = AX; /* 0000:0099 mov ds, ax */
    TR(0x0009b); WW(DS_, 0x2902, (uint16_t)(RW(DS_, 0x2902) - 1)); /* 0000:009b dec word ptr [0x2902] */
    TR(0x0009f); WW(DS_, 0x2908, (uint16_t)(RW(DS_, 0x2908) - 1)); /* 0000:009f dec word ptr [0x2908] */
    TR(0x000a3); WW(DS_, 0x290a, (uint16_t)(RW(DS_, 0x290a) - 1)); /* 0000:00a3 dec word ptr [0x290a] */
L000a7:
    TR(0x000a7); WW(DS_, 0x2906, (uint16_t)(RW(DS_, 0x2906) - 1)); /* 0000:00a7 dec word ptr [0x2906] */
    TR(0x000ab); WW(DS_, 0x290c, (uint16_t)(RW(DS_, 0x290c) - 1)); /* 0000:00ab dec word ptr [0x290c] */
    TR(0x000af); WW(DS_, 0x2904, (uint16_t)(RW(DS_, 0x2904) - 1)); /* 0000:00af dec word ptr [0x2904] */
    TR(0x000b3); { uint16_t a_ = RW(DS_, 0x290e), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x290e, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:00b3 dec word ptr [0x290e] */
    TR(0x000b7); if (ZF) goto L000c6; /* 0000:00b7 je 0xc6 */
L000b9:
    TR(0x000b9); { uint8_t a_ = RB(DS_, 0x28d0), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28d0, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:00b9 dec byte ptr [0x28d0] */
    TR(0x000bd); if (ZF) goto L00108; /* 0000:00bd je 0x108 */
L000bf:
    TR(0x000bf); AL = 0x20; /* 0000:00bf mov al, 0x20 */
    TR(0x000c1); io_out(0x20, AL); /* 0000:00c1 out 0x20, al */
    TR(0x000c3); AX = POP(); /* 0000:00c3 pop ax */
L000c4:
    TR(0x000c4); DS_ = POP(); /* 0000:00c4 pop ds */
L000c5:
    TR(0x000c5); { uint16_t o_ = POP(); CS_ = POP(); SETFLAGS(POP()); irq_leave(); jkey = KEY(CS_, o_); goto dispatch; } /* 0000:00c5 iret  */
L000c6:
    TR(0x000c6); { uint8_t a_ = RB(DS_, 0x28e4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:00c6 cmp byte ptr [0x28e4], 0 */
    TR(0x000cb); if (ZF) goto L000b9; /* 0000:00cb je 0xb9 */
L000cd:
    TR(0x000cd); PUSH(SI); /* 0000:00cd push si */
    TR(0x000ce); SI = RW(DS_, 0x28e7); /* 0000:00ce mov si, word ptr [0x28e7] */
L000d2:
    TR(0x000d2); AL = RB(DS_, SI); /* 0000:00d2 mov al, byte ptr [si] */
    TR(0x000d4); AL &= AL; /* 0000:00d4 and al, al */
    TR(0x000d6); if ((uint8_t)AL == 0) goto L000ee; /* 0000:00d6 je 0xee */
L000d8:
    TR(0x000d8); WB(DS_, 0x290e, AL); /* 0000:00d8 mov byte ptr [0x290e], al */
    TR(0x000db); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 0000:00db mov ax, word ptr [si + 2] */
    TR(0x000de); io_out(0x42, AL); /* 0000:00de out 0x42, al */
    TR(0x000e0); AL = AH; /* 0000:00e0 mov al, ah */
    TR(0x000e2); io_out(0x42, AL); /* 0000:00e2 out 0x42, al */
    TR(0x000e4); { uint16_t a_ = SI, b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:00e4 add si, 4 */
    TR(0x000e7); WW(DS_, 0x28e7, SI); /* 0000:00e7 mov word ptr [0x28e7], si */
    TR(0x000eb); SI = POP(); /* 0000:00eb pop si */
    TR(0x000ec); goto L000b9; /* 0000:00ec jmp 0xb9 */
L000ee:
    TR(0x000ee); { uint8_t a_ = RB(DS_, 0x28e9), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28e9, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 0000:00ee dec byte ptr [0x28e9] */
    TR(0x000f2); if (ZF) goto L000fa; /* 0000:00f2 je 0xfa */
L000f4:
    TR(0x000f4); SI = RW(DS_, 0x28e5); /* 0000:00f4 mov si, word ptr [0x28e5] */
    TR(0x000f8); goto L000d2; /* 0000:00f8 jmp 0xd2 */
L000fa:
    TR(0x000fa); AL = 0x4; /* 0000:00fa mov al, 4 */
    TR(0x000fc); io_out(0x42, AL); /* 0000:00fc out 0x42, al */
    TR(0x000fe); AL = 0; CF = 0; /* 0000:00fe xor al, al */
    TR(0x00100); io_out(0x42, AL); /* 0000:0100 out 0x42, al */
    TR(0x00102); WB(DS_, 0x28e4, AL); /* 0000:0102 mov byte ptr [0x28e4], al */
    TR(0x00105); SI = POP(); /* 0000:0105 pop si */
    TR(0x00106); goto L000b9; /* 0000:0106 jmp 0xb9 */
L00108:
    TR(0x00108); WB(DS_, 0x28d0, 0x32); /* 0000:0108 mov byte ptr [0x28d0], 0x32 */
    TR(0x0010d); AX = POP(); /* 0000:010d pop ax */
    TR(0x0010e); DS_ = POP(); /* 0000:010e pop ds */
    TR(0x0010f); { uint16_t o_ = RW(CS_, 0x114), s_ = RW(CS_, (uint16_t)(0x114 + 2)); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 0000:010f ljmp cs:[0x114] */

/* ---- f_0000_0118 */
L00118:
    TR(0x00118); { uint16_t a_ = RW(DS_, 0x2900), b_ = 0x9550; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0118 cmp word ptr [0x2900], 0x9550 */
    TR(0x0011e); if (ZF) goto L00127; /* 0000:011e je 0x127 */
    TR(0x00120); AX = 0x2ad; /* 0000:0120 mov ax, 0x2ad */
    TR(0x00123); PUSH(AX); /* 0000:0123 push ax */
    TR(0x00124); { uint16_t o_ = POP(); SP += 2; jkey = 0x00000 + o_; goto dispatch; } /* 0000:0124 ret 2 */
L00127:
    TR(0x00127); PUSH(ES_); /* 0000:0127 push es */
    TR(0x00128); AX = SEG(0x13d); /* 0000:0128 mov ax, 0x13d */
    TR(0x0012b); ES_ = AX; /* 0000:012b mov es, ax */
    TR(0x0012d); CX = 0x40; /* 0000:012d mov cx, 0x40 */
    TR(0x00130); DI = 0x28d0; /* 0000:0130 mov di, 0x28d0 */
    TR(0x00133); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0133 xor al, al */
L00135:
    TR(0x00135); while (CX) { STOSB(); CX--; } /* 0000:0135 rep stosb byte ptr es:[di], al */
L00137:
    TR(0x00137); ES_ = POP(); /* 0000:0137 pop es */
    TR(0x00138); PUSH(0x013b); goto L00658; /* 0000:0138 call 0x658 */
L0013b:
    TR(0x0013b); PUSH(0x013e); goto L007ac; /* 0000:013b call 0x7ac */
L0013e:
    TR(0x0013e); PUSH(0x0141); goto L004cd; /* 0000:013e call 0x4cd */
L00141:
    TR(0x00141); PUSH(0x0144); goto L00c3d; /* 0000:0141 call 0xc3d */
L00144:
    TR(0x00144); CX = RW(DS_, 0x16); /* 0000:0144 mov cx, word ptr [0x16] */
L00148:
    TR(0x00148); PUSH(0x014b); goto L0050e; /* 0000:0148 call 0x50e */
L0014b:
    TR(0x0014b); if (--CX) goto L00148; /* 0000:014b loop 0x148 */
L0014d:
    TR(0x0014d); { uint8_t a_ = RB(DS_, 0x0), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, 0x0, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:014d inc byte ptr [0] */
    TR(0x00151); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0151 ret  */

/* ---- f_0000_0152 */
L00152:
    TR(0x00152); DI = DX; /* 0000:0152 mov di, dx */
    TR(0x00154); PUSH(0x0157); goto L00fd7; /* 0000:0154 call 0xfd7 */
L00157:
    TR(0x00157); BP = 0x28c; /* 0000:0157 mov bp, 0x28c */
    TR(0x0015a); CX = 0x38; /* 0000:015a mov cx, 0x38 */
L0015d:
    TR(0x0015d); /* 0000:015d cmp bp, bx */
    TR(0x0015f); if (BP == BX) goto L0016c; /* 0000:015f je 0x16c */
L00161:
    TR(0x00161); /* 0000:0161 test byte ptr [bp + 2], 1 */
    TR(0x00165); if ((uint8_t)(RB(SS_, (uint16_t)(BP + 0x2)) & 0x1) == 0) goto L0016c; /* 0000:0165 je 0x16c */
L00167:
    TR(0x00167); PUSH(0x016a); goto L00f00; /* 0000:0167 call 0xf00 */
L0016a:
    TR(0x0016a); if (CF) goto L00174; /* 0000:016a jb 0x174 */
L0016c:
    TR(0x0016c); BP += 0x17; /* 0000:016c add bp, 0x17 */
    TR(0x0016f); if (--CX) goto L0015d; /* 0000:016f loop 0x15d */
L00171:
    TR(0x00171); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0171 xor al, al */
    TR(0x00173); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0173 ret  */
L00174:
    TR(0x00174); AL = RB(SS_, BP); /* 0000:0174 mov al, byte ptr [bp] */
    TR(0x00177); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0177 ret  */

/* ---- f_0000_0178 */
L00178:
    TR(0x00178); SI = RW(DS_, (uint16_t)(BX + 0x8)); /* 0000:0178 mov si, word ptr [bx + 8] */
    TR(0x0017b); goto L0018b; /* 0000:017b jmp 0x18b */

/* ---- f_0000_017d */
L0017d:
    TR(0x0017d); SI = RW(DS_, (uint16_t)(BX + 0x8)); /* 0000:017d mov si, word ptr [bx + 8] */
    TR(0x00180); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0xa)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(BX + 0xa), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0180 dec byte ptr [bx + 0xa] */
    TR(0x00183); if (!ZF && SF == OF) goto L00190; /* 0000:0183 jg 0x190 */
L00185:
    TR(0x00185); AL = RB(DS_, (uint16_t)(BX + 0x1)); /* 0000:0185 mov al, byte ptr [bx + 1] */
    TR(0x00188); WB(DS_, (uint16_t)(BX + 0xa), AL); /* 0000:0188 mov byte ptr [bx + 0xa], al */
L0018b:
    TR(0x0018b); SI = RW(DS_, SI); /* 0000:018b mov si, word ptr [si] */
    TR(0x0018d); WW(DS_, (uint16_t)(BX + 0x8), SI); /* 0000:018d mov word ptr [bx + 8], si */
L00190:
    TR(0x00190); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0190 ret  */
L00191:
    TR(0x00191); PUSH(0x0194); goto L00f82; /* 0000:0191 call 0xf82 */
L00194:
    TR(0x00194); PUSH(0x0197); goto L00f6b; /* 0000:0194 call 0xf6b */
L00197:
    TR(0x00197); if (!ZF) goto L00194; /* 0000:0197 jne 0x194 */
L00199:
    TR(0x00199); SI = 0x794; /* 0000:0199 mov si, 0x794 */
    TR(0x0019c); PUSH(0x019f); goto L00ff1; /* 0000:019c call 0xff1 */
L0019f:
    TR(0x0019f); DL = 0x0; /* 0000:019f mov dl, 0 */
    TR(0x001a1); PUSH(0x01a4); goto L00f8d; /* 0000:01a1 call 0xf8d */
L001a4:
    TR(0x001a4); AL &= 0xdf; /* 0000:01a4 and al, 0xdf */
    TR(0x001a6); { uint8_t a_ = AL, b_ = 0x4e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:01a6 cmp al, 0x4e */
    TR(0x001a8); if (ZF) goto L001bb; /* 0000:01a8 je 0x1bb */
L001aa:
    TR(0x001aa); { uint8_t a_ = AL, b_ = 0x59; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:01aa cmp al, 0x59 */
    TR(0x001ac); if (!ZF) goto L00199; /* 0000:01ac jne 0x199 */
L001ae:
    TR(0x001ae); WB(DS_, 0x14, 0x1); /* 0000:01ae mov byte ptr [0x14], 1 */
    TR(0x001b3); AX = 0x4; /* 0000:01b3 mov ax, 4 */
    TR(0x001b6); do_int(0x10); /* 0000:01b6 int 0x10 */
L001b8:
    TR(0x001b8); goto L001d8; /* 0000:01b8 jmp 0x1d8 */
L001bb:
    TR(0x001bb); WB(DS_, 0x14, 0x0); /* 0000:01bb mov byte ptr [0x14], 0 */
    TR(0x001c0); AX = 0x5; /* 0000:01c0 mov ax, 5 */
    TR(0x001c3); do_int(0x10); /* 0000:01c3 int 0x10 */
L001c5:
    TR(0x001c5); BX = 0x1382; /* 0000:01c5 mov bx, 0x1382 */
    TR(0x001c8); BP = 0x289c; /* 0000:01c8 mov bp, 0x289c */
    TR(0x001cb); PUSH(0x01ce); goto L0138a; /* 0000:01cb call 0x138a */
L001ce:
    TR(0x001ce); WB(DS_, 0xacb, 0x3); /* 0000:01ce mov byte ptr [0xacb], 3 */
    TR(0x001d3); WB(DS_, 0xad4, 0x3); /* 0000:01d3 mov byte ptr [0xad4], 3 */
L001d8:
    TR(0x001d8); AL = RB(DS_, 0x0); /* 0000:01d8 mov al, byte ptr [0] */
    TR(0x001db); PUSH(0x01de); goto L00ea3; /* 0000:01db call 0xea3 */
L001de:
    TR(0x001de); PUSH(0x01e1); goto L00f82; /* 0000:01de call 0xf82 */
L001e1:
    TR(0x001e1); PUSH(0x01e4); goto L00f6b; /* 0000:01e1 call 0xf6b */
L001e4:
    TR(0x001e4); if (!ZF) goto L001e1; /* 0000:01e4 jne 0x1e1 */
L001e6:
    TR(0x001e6); PUSH(0x01e9); goto L011e0; /* 0000:01e6 call 0x11e0 */
L001e9:
    TR(0x001e9); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:01e9 cmp al, 3 */
    TR(0x001eb); if (ZF) goto L00203; /* 0000:01eb je 0x203 */
L001ed:
    TR(0x001ed); PUSH(0x01f0); goto L00f82; /* 0000:01ed call 0xf82 */
L001f0:
    TR(0x001f0); SI = 0x7bf; /* 0000:01f0 mov si, 0x7bf */
    TR(0x001f3); PUSH(0x01f6); goto L00ff1; /* 0000:01f3 call 0xff1 */
L001f6:
    TR(0x001f6); PUSH(0x01f9); goto L00938; /* 0000:01f6 call 0x938 */
L001f9:
    TR(0x001f9); AX = 0; /* 0000:01f9 xor ax, ax */
    TR(0x001fb); PUSH(0x01fe); goto L008cb; /* 0000:01fb call 0x8cb */
L001fe:
    TR(0x001fe); PUSH(0x0201); goto L00c74; /* 0000:01fe call 0xc74 */
L00201:
    TR(0x00201); if (!CF) goto L00206; /* 0000:0201 jae 0x206 */
L00203:
    TR(0x00203); goto L002ad; /* 0000:0203 jmp 0x2ad */
L00206:
    TR(0x00206); PUSH(0x0209); goto L00f82; /* 0000:0206 call 0xf82 */
L00209:
    TR(0x00209); PUSH(0x020c); goto L00118; /* 0000:0209 call 0x118 */
L0020c:
    TR(0x0020c); AX = 0; /* 0000:020c xor ax, ax */
    TR(0x0020e); PUSH(0x0211); goto L008cb; /* 0000:020e call 0x8cb */
L00211:
    TR(0x00211); PUSH(0x0214); goto L00938; /* 0000:0211 call 0x938 */
L00214:
    TR(0x00214); /* 0000:0214 test byte ptr [0x28d2], 0x20 */
    TR(0x00219); if ((uint8_t)(RB(DS_, 0x28d2) & 0x20) != 0) goto L00289; /* 0000:0219 jne 0x289 */
L0021b:
    TR(0x0021b); /* 0000:021b test byte ptr [0x28d1], 0x80 */
    TR(0x00220); if ((uint8_t)(RB(DS_, 0x28d1) & 0x80) != 0) goto L001d8; /* 0000:0220 jne 0x1d8 */
L00222:
    TR(0x00222); /* 0000:0222 cmp byte ptr [0x28d9], 0 */
    TR(0x00227); if (RB(DS_, 0x28d9) != 0x0) goto L00239; /* 0000:0227 jne 0x239 */
L00229:
    TR(0x00229); PUSH(0x022c); goto L0066f; /* 0000:0229 call 0x66f */
L0022c:
    TR(0x0022c); PUSH(0x022f); goto L00529; /* 0000:022c call 0x529 */
L0022f:
    TR(0x0022f); if (CF) goto L0026e; /* 0000:022f jb 0x26e */
L00231:
    TR(0x00231); PUSH(0x0234); goto L0074d; /* 0000:0231 call 0x74d */
L00234:
    TR(0x00234); PUSH(0x0237); goto L00948; /* 0000:0234 call 0x948 */
L00237:
    TR(0x00237); if (CF) goto L00259; /* 0000:0237 jb 0x259 */
L00239:
    TR(0x00239); PUSH(0x023c); goto L00572; /* 0000:0239 call 0x572 */
L0023c:
    TR(0x0023c); PUSH(0x023f); goto L003a3; /* 0000:023c call 0x3a3 */
L0023f:
    TR(0x0023f); PUSH(0x0242); goto L005e3; /* 0000:023f call 0x5e3 */
L00242:
    TR(0x00242); PUSH(0x0245); goto L00bdc; /* 0000:0242 call 0xbdc */
L00245:
    TR(0x00245); PUSH(0x0248); goto L007be; /* 0000:0245 call 0x7be */
L00248:
    TR(0x00248); PUSH(0x024b); goto L00adc; /* 0000:0248 call 0xadc */
L0024b:
    TR(0x0024b); PUSH(0x024e); goto L00f6b; /* 0000:024b call 0xf6b */
L0024e:
    TR(0x0024e); if (ZF) goto L00254; /* 0000:024e je 0x254 */
L00250:
    TR(0x00250); /* 0000:0250 cmp al, 3 */
    TR(0x00252); if (AL == 0x3) goto L002ad; /* 0000:0252 je 0x2ad */
L00254:
    TR(0x00254); PUSH(0x0257); goto L002ee; /* 0000:0254 call 0x2ee */
L00257:
    TR(0x00257); goto L00214; /* 0000:0257 jmp 0x214 */
L00259:
    TR(0x00259); PUSH(0x025c); goto L004e3; /* 0000:0259 call 0x4e3 */
L0025c:
    TR(0x0025c); PUSH(0x025f); goto L003a3; /* 0000:025c call 0x3a3 */
L0025f:
    TR(0x0025f); PUSH(0x0262); goto L00f6b; /* 0000:025f call 0xf6b */
L00262:
    TR(0x00262); /* 0000:0262 cmp byte ptr [0x28e], 0 */
    TR(0x00267); if (RB(DS_, 0x28e) != 0x0) goto L0025c; /* 0000:0267 jne 0x25c */
    TR(0x00269); PUSH(0x026c); goto L00529; /* 0000:0269 call 0x529 */
L0026c:
    TR(0x0026c); if (!CF) goto L00259; /* 0000:026c jae 0x259 */
L0026e:
    TR(0x0026e); WW(DS_, 0x2902, 0x1f4); /* 0000:026e mov word ptr [0x2902], 0x1f4 */
L00274:
    TR(0x00274); { uint16_t a_ = RW(DS_, 0x2902), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0274 cmp word ptr [0x2902], 0 */
    TR(0x00279); if (!ZF) { POLL_POINT(0x0274); goto L00274; } /* 0000:0279 jne 0x274 */
L0027b:
    TR(0x0027b); AX = 0; /* 0000:027b xor ax, ax */
    TR(0x0027d); PUSH(0x0280); goto L008cb; /* 0000:027d call 0x8cb */
L00280:
    TR(0x00280); PUSH(0x0283); goto L00938; /* 0000:0280 call 0x938 */
L00283:
    TR(0x00283); PUSH(0x0286); goto L008de; /* 0000:0283 call 0x8de */
L00286:
    TR(0x00286); goto L001d8; /* 0000:0286 jmp 0x1d8 */
L00289:
    TR(0x00289); CX = 0x7; /* 0000:0289 mov cx, 7 */
    TR(0x0028c); SI = 0x2902; /* 0000:028c mov si, 0x2902 */
L0028f:
    TR(0x0028f); PUSH(RW(DS_, SI)); /* 0000:028f push word ptr [si] */
    TR(0x00291); { uint16_t a_ = SI, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0291 add si, 2 */
    TR(0x00294); if (--CX) goto L0028f; /* 0000:0294 loop 0x28f */
L00296:
    TR(0x00296); PUSH(0x0299); goto L00f6b; /* 0000:0296 call 0xf6b */
L00299:
    TR(0x00299); { uint8_t a_ = RB(DS_, 0x28d2), b_ = 0x20; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0299 test byte ptr [0x28d2], 0x20 */
    TR(0x0029e); if (!ZF) goto L00296; /* 0000:029e jne 0x296 */
L002a0:
    TR(0x002a0); CX = 0x7; /* 0000:02a0 mov cx, 7 */
L002a3:
    TR(0x002a3); SI -= 0x2; /* 0000:02a3 sub si, 2 */
    TR(0x002a6); { uint16_t t_ = POP(); WW(DS_, SI, t_); } /* 0000:02a6 pop word ptr [si] */
    TR(0x002a8); if (--CX) goto L002a3; /* 0000:02a8 loop 0x2a3 */
L002aa:
    TR(0x002aa); goto L00214; /* 0000:02aa jmp 0x214 */
L002ad:
    TR(0x002ad); AX = 0x2; /* 0000:02ad mov ax, 2 */
    TR(0x002b0); do_int(0x10); /* 0000:02b0 int 0x10 */
L002b2:
    TR(0x002b2); /* 0000:02b2 nop  */
    TR(0x002b3); /* 0000:02b3 nop  */
    TR(0x002b4); IF_ = 0; /* 0000:02b4 cli  */
    TR(0x002b5); AX = 0; /* 0000:02b5 xor ax, ax */
    TR(0x002b7); DS_ = AX; /* 0000:02b7 mov ds, ax */
    TR(0x002b9); DI = 0x24; /* 0000:02b9 mov di, 0x24 */
    TR(0x002bc); AX = RW(CS_, 0x36a); /* 0000:02bc mov ax, word ptr cs:[0x36a] */
    TR(0x002c0); WW(DS_, DI, AX); /* 0000:02c0 mov word ptr [di], ax */
    TR(0x002c2); AX = RW(CS_, 0x36c); /* 0000:02c2 mov ax, word ptr cs:[0x36c] */
    TR(0x002c6); WW(DS_, (uint16_t)(DI + 0x2), AX); /* 0000:02c6 mov word ptr [di + 2], ax */
    TR(0x002c9); AL = 0x36; /* 0000:02c9 mov al, 0x36 */
    TR(0x002cb); io_out(0x43, AL); /* 0000:02cb out 0x43, al */
    TR(0x002cd); AX = 0x0; /* 0000:02cd mov ax, 0 */
    TR(0x002d0); io_out(0x40, AL); /* 0000:02d0 out 0x40, al */
    TR(0x002d2); AL = AH; /* 0000:02d2 mov al, ah */
    TR(0x002d4); io_out(0x40, AL); /* 0000:02d4 out 0x40, al */
    TR(0x002d6); DI = 0x20; /* 0000:02d6 mov di, 0x20 */
    TR(0x002d9); AX = RW(CS_, 0x114); /* 0000:02d9 mov ax, word ptr cs:[0x114] */
    TR(0x002dd); WW(DS_, DI, AX); /* 0000:02dd mov word ptr [di], ax */
    TR(0x002df); AX = RW(CS_, 0x116); /* 0000:02df mov ax, word ptr cs:[0x116] */
    TR(0x002e3); WW(DS_, (uint16_t)(DI + 0x2), AX); /* 0000:02e3 mov word ptr [di + 2], ax */
    TR(0x002e6); AL = io_in(0x61); /* 0000:02e6 in al, 0x61 */
    TR(0x002e8); { uint8_t a_ = AL, b_ = 0xfc; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:02e8 and al, 0xfc */
    TR(0x002ea); io_out(0x61, AL); /* 0000:02ea out 0x61, al */
    TR(0x002ec); IF_ = 1; /* 0000:02ec sti  */
L002ed:
    TR(0x002ed); { uint16_t o_ = POP(); CS_ = POP(); jkey = KEY(CS_, o_); goto dispatch; } /* 0000:02ed retf  */

/* ---- f_0000_02ee */
L002ee:
    TR(0x002ee); { uint16_t a_ = RW(DS_, 0x28fd), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:02ee cmp word ptr [0x28fd], 0 */
L002f3:
    TR(0x002f3); if (!ZF) goto L00314; /* 0000:02f3 jne 0x314 */
L002f5:
    TR(0x002f5); { uint8_t a_ = RB(DS_, 0x28d9), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:02f5 cmp byte ptr [0x28d9], 0 */
    TR(0x002fa); if (ZF) goto L00313; /* 0000:02fa je 0x313 */
L002fc:
    TR(0x002fc); AL = RB(DS_, 0x2a5); /* 0000:02fc mov al, byte ptr [0x2a5] */
    TR(0x002ff); AL |= RB(DS_, 0x28ff); /* 0000:02ff or al, byte ptr [0x28ff] */
    TR(0x00303); AL |= RB(DS_, 0x70c); /* 0000:0303 or al, byte ptr [0x70c] */
    TR(0x00307); AH = RB(DS_, 0x28e); /* 0000:0307 mov ah, byte ptr [0x28e] */
    TR(0x0030b); AH &= 0x2; /* 0000:030b and ah, 2 */
    TR(0x0030e); { uint8_t a_ = AL, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:030e or al, ah */
    TR(0x00310); WB(DS_, 0x28d9, AL); /* 0000:0310 mov byte ptr [0x28d9], al */
L00313:
    TR(0x00313); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0313 ret  */
L00314:
    TR(0x00314); { uint16_t a_ = RW(DS_, 0x28fd), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x28fd, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0314 dec word ptr [0x28fd] */
    TR(0x00318); if (!ZF) goto L00326; /* 0000:0318 jne 0x326 */
L0031a:
    TR(0x0031a); WW(DS_, 0x28fd, 0x7d0); /* 0000:031a mov word ptr [0x28fd], 0x7d0 */
    TR(0x00320); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:0320 xor al, al */
    TR(0x00322); WB(DS_, 0x28d9, AL); /* 0000:0322 mov byte ptr [0x28d9], al */
    TR(0x00325); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0325 ret  */

/* ---- f_0000_0326 */
L00326:
    TR(0x00326); WB(DS_, 0x28d9, 0x1); /* 0000:0326 mov byte ptr [0x28d9], 1 */
    TR(0x0032b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:032b ret  */

/* ---- f_0000_032c */
L0032c:
    TR(0x0032c); PUSH(ES_); /* 0000:032c push es */
    TR(0x0032d); PUSH(DI); /* 0000:032d push di */
    TR(0x0032e); PUSH(CX); /* 0000:032e push cx */
    TR(0x0032f); PUSH(AX); /* 0000:032f push ax */
    TR(0x00330); AL = io_in(0x60); /* 0000:0330 in al, 0x60 */
    TR(0x00332); AH = AL; /* 0000:0332 mov ah, al */
    TR(0x00334); { uint8_t a_ = AL, b_ = 0x7f; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0334 and al, 0x7f */
    TR(0x00336); CX = SEG(0x13d); /* 0000:0336 mov cx, 0x13d */
    TR(0x00339); ES_ = CX; /* 0000:0339 mov es, cx */
    TR(0x0033b); CX = 0x8; /* 0000:033b mov cx, 8 */
    TR(0x0033e); DI = 0x63; /* 0000:033e mov di, 0x63 */
L00341:
    TR(0x00341); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:0341 repne scasb al, byte ptr es:[di] */
L00343:
    TR(0x00343); if (!ZF) goto L00361; /* 0000:0343 jne 0x361 */
L00345:
    TR(0x00345); { uint8_t a_ = AH, b_ = 0x80; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:0345 test ah, 0x80 */
    TR(0x00348); AH = RB(ES_, (uint16_t)(DI + 0x7)); /* 0000:0348 mov ah, byte ptr es:[di + 7] */
    TR(0x0034c); if (!ZF) goto L0035a; /* 0000:034c jne 0x35a */
L0034e:
    TR(0x0034e); WB(ES_, 0x28d1, (uint8_t)(RB(ES_, 0x28d1) | AH)); /* 0000:034e or byte ptr es:[0x28d1], ah */
    TR(0x00353); { uint8_t a_ = RB(ES_, 0x28d2), b_ = AH; unsigned r_ = (unsigned)(a_ ^ b_);   WB(ES_, 0x28d2, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0353 xor byte ptr es:[0x28d2], ah */
    TR(0x00358); goto L00361; /* 0000:0358 jmp 0x361 */
L0035a:
    TR(0x0035a); AH = (uint8_t)~AH; /* 0000:035a not ah */
    TR(0x0035c); { uint8_t a_ = RB(ES_, 0x28d1), b_ = AH; unsigned r_ = (unsigned)(a_ & b_);   WB(ES_, 0x28d1, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:035c and byte ptr es:[0x28d1], ah */
L00361:
    TR(0x00361); AX = POP(); /* 0000:0361 pop ax */
    TR(0x00362); CX = POP(); /* 0000:0362 pop cx */
    TR(0x00363); DI = POP(); /* 0000:0363 pop di */
    TR(0x00364); ES_ = POP(); /* 0000:0364 pop es */
    TR(0x00365); { uint16_t o_ = RW(CS_, 0x36a), s_ = RW(CS_, (uint16_t)(0x36a + 2)); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 0000:0365 ljmp cs:[0x36a] */

/* ---- f_0000_036e */
L0036e:
    TR(0x0036e); { uint8_t a_ = RB(DS_, 0x28e4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:036e cmp byte ptr [0x28e4], 0 */
    TR(0x00373); if (!ZF) goto L00397; /* 0000:0373 jne 0x397 */

/* ---- f_0000_0375 */
L00375:
    TR(0x00375); { uint8_t a_ = RB(DS_, 0x28d2), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0375 test byte ptr [0x28d2], 0x40 */
    TR(0x0037a); if (!ZF) goto L00397; /* 0000:037a jne 0x397 */
L0037c:
    TR(0x0037c); IF_ = 0; /* 0000:037c cli  */
    TR(0x0037d); AL = RB(DS_, SI); /* 0000:037d mov al, byte ptr [si] */
    TR(0x0037f); WB(DS_, 0x28e9, AL); /* 0000:037f mov byte ptr [0x28e9], al */
    TR(0x00382); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0382 inc si */
    TR(0x00383); WW(DS_, 0x28e5, SI); /* 0000:0383 mov word ptr [0x28e5], si */
    TR(0x00387); WW(DS_, 0x28e7, SI); /* 0000:0387 mov word ptr [0x28e7], si */
    TR(0x0038b); WW(DS_, 0x290e, 0x1); /* 0000:038b mov word ptr [0x290e], 1 */
    TR(0x00391); WB(DS_, 0x28e4, 0x1); /* 0000:0391 mov byte ptr [0x28e4], 1 */
    TR(0x00396); IF_ = 1; /* 0000:0396 sti  */
L00397:
    TR(0x00397); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0397 ret  */

/* ---- f_0000_0398 */
L00398:
    TR(0x00398); PUSH(0x039b); goto L00375; /* 0000:0398 call 0x375 */
L0039b:
    TR(0x0039b); { uint8_t a_ = RB(DS_, 0x28e4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:039b cmp byte ptr [0x28e4], 0 */
    TR(0x003a0); if (!ZF) { POLL_POINT(0x039b); goto L0039b; } /* 0000:03a0 jne 0x39b */
L003a2:
    TR(0x003a2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:03a2 ret  */

/* ---- f_0000_03a3 */
L003a3:
    TR(0x003a3); { uint16_t a_ = RW(DS_, 0x2902), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:03a3 cmp word ptr [0x2902], 0 */
    TR(0x003a8); if (ZF || SF != OF) goto L003ab; /* 0000:03a8 jle 0x3ab */
L003aa:
    TR(0x003aa); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:03aa ret  */
L003ab:
    TR(0x003ab); BX = 0x28c; /* 0000:03ab mov bx, 0x28c */
    TR(0x003ae); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:03ae mov di, word ptr [bx + 4] */
    TR(0x003b1); PUSH(0x03b4); goto L0017d; /* 0000:03b1 call 0x17d */
L003b4:
    TR(0x003b4); /* 0000:03b4 test byte ptr [bx + 2], 2 */
    TR(0x003b8); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) & 0x2) == 0) goto L003bd; /* 0000:03b8 je 0x3bd */
L003ba:
    TR(0x003ba); goto L00493; /* 0000:03ba jmp 0x493 */
L003bd:
    TR(0x003bd); AX = RW(DS_, 0x18); /* 0000:03bd mov ax, word ptr [0x18] */
    TR(0x003c0); WW(DS_, 0x2902, AX); /* 0000:03c0 mov word ptr [0x2902], ax */
    TR(0x003c3); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x2)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:03c3 test byte ptr [bx + 2], 1 */
    TR(0x003c7); if (!ZF) goto L003cc; /* 0000:03c7 jne 0x3cc */
L003c9:
    TR(0x003c9); goto L004cc; /* 0000:03c9 jmp 0x4cc */
L003cc:
    TR(0x003cc); AX = RW(DS_, (uint16_t)(BX + 0x6)); /* 0000:03cc mov ax, word ptr [bx + 6] */
    TR(0x003cf); WW(DS_, (uint16_t)(BX + 0x11), AX); /* 0000:03cf mov word ptr [bx + 0x11], ax */
    TR(0x003d2); /* 0000:03d2 test byte ptr [0x28d1], 1 */
    TR(0x003d7); if ((uint8_t)(RB(DS_, 0x28d1) & 0x1) == 0) goto L003ec; /* 0000:03d7 je 0x3ec */
L003d9:
    TR(0x003d9); /* 0000:03d9 cmp byte ptr [bx + 7], 0 */
    TR(0x003dd); if ((int8_t)RB(DS_, (uint16_t)(BX + 0x7)) <= (int8_t)0x0) goto L003ec; /* 0000:03dd jle 0x3ec */
L003df:
    TR(0x003df); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) - 1)); /* 0000:03df dec byte ptr [bx + 7] */
    TR(0x003e2); PUSH(SI); /* 0000:03e2 push si */
    TR(0x003e3); PUSH(0x03e6); goto L010de; /* 0000:03e3 call 0x10de */
L003e6:
    TR(0x003e6); SI = POP(); /* 0000:03e6 pop si */
    TR(0x003e7); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:03e7 mov word ptr [bx + 4], di */
    TR(0x003ea); if (!ZF) goto L00450; /* 0000:03ea jne 0x450 */
L003ec:
    TR(0x003ec); /* 0000:03ec test byte ptr [0x28d1], 2 */
    TR(0x003f1); if ((uint8_t)(RB(DS_, 0x28d1) & 0x2) == 0) goto L00406; /* 0000:03f1 je 0x406 */
L003f3:
    TR(0x003f3); /* 0000:03f3 cmp byte ptr [bx + 7], 0x4a */
    TR(0x003f7); if ((int8_t)RB(DS_, (uint16_t)(BX + 0x7)) >= (int8_t)0x4a) goto L00406; /* 0000:03f7 jge 0x406 */
L003f9:
    TR(0x003f9); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) + 1)); /* 0000:03f9 inc byte ptr [bx + 7] */
    TR(0x003fc); PUSH(SI); /* 0000:03fc push si */
    TR(0x003fd); PUSH(0x0400); goto L0110a; /* 0000:03fd call 0x110a */
L00400:
    TR(0x00400); SI = POP(); /* 0000:0400 pop si */
    TR(0x00401); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:0401 mov word ptr [bx + 4], di */
    TR(0x00404); if (!ZF) goto L00450; /* 0000:0404 jne 0x450 */
L00406:
    TR(0x00406); { uint8_t a_ = RB(DS_, 0x28d1), b_ = 0x4; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:0406 test byte ptr [0x28d1], 4 */
L0040b:
    TR(0x0040b); if (ZF) goto L00424; /* 0000:040b je 0x424 */
L0040d:
    TR(0x0040d); /* 0000:040d cmp byte ptr [bx + 6], 0x12 */
    TR(0x00411); if (RB(DS_, (uint16_t)(BX + 0x6)) <= 0x12) goto L00424; /* 0000:0411 jbe 0x424 */
L00413:
    TR(0x00413); { uint16_t a_ = RW(DS_, 0x2902); unsigned n_ = 1 & 0x1f; WW(DS_, 0x2902, (uint16_t)(a_ >> n_)); } /* 0000:0413 shr word ptr [0x2902], 1 */
    TR(0x00417); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) - 1)); /* 0000:0417 dec byte ptr [bx + 6] */
    TR(0x0041a); PUSH(SI); /* 0000:041a push si */
    TR(0x0041b); PUSH(0x041e); goto L01090; /* 0000:041b call 0x1090 */
L0041e:
    TR(0x0041e); SI = POP(); /* 0000:041e pop si */
    TR(0x0041f); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:041f mov word ptr [bx + 4], di */
    TR(0x00422); if (!ZF) goto L00450; /* 0000:0422 jne 0x450 */
L00424:
    TR(0x00424); /* 0000:0424 test byte ptr [0x28d1], 8 */
    TR(0x00429); if ((uint8_t)(RB(DS_, 0x28d1) & 0x8) == 0) goto L00442; /* 0000:0429 je 0x442 */
L0042b:
    TR(0x0042b); /* 0000:042b cmp byte ptr [bx + 6], 0xb7 */
    TR(0x0042f); if (RB(DS_, (uint16_t)(BX + 0x6)) >= 0xb7) goto L00442; /* 0000:042f jae 0x442 */
L00431:
    TR(0x00431); { uint16_t a_ = RW(DS_, 0x2902); unsigned n_ = 1 & 0x1f; WW(DS_, 0x2902, (uint16_t)(a_ >> n_)); } /* 0000:0431 shr word ptr [0x2902], 1 */
    TR(0x00435); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) + 1)); /* 0000:0435 inc byte ptr [bx + 6] */
    TR(0x00438); PUSH(SI); /* 0000:0438 push si */
    TR(0x00439); PUSH(0x043c); goto L010b5; /* 0000:0439 call 0x10b5 */
L0043c:
    TR(0x0043c); SI = POP(); /* 0000:043c pop si */
    TR(0x0043d); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:043d mov word ptr [bx + 4], di */
    TR(0x00440); if (!ZF) goto L00450; /* 0000:0440 jne 0x450 */
L00442:
    TR(0x00442); AX = RW(DS_, (uint16_t)(BX + 0x11)); /* 0000:0442 mov ax, word ptr [bx + 0x11] */
    TR(0x00445); { uint16_t a_ = AX, b_ = RW(DS_, (uint16_t)(BX + 0x6)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0445 cmp ax, word ptr [bx + 6] */
    TR(0x00448); if (!ZF) goto L0044d; /* 0000:0448 jne 0x44d */
L0044a:
    TR(0x0044a); PUSH(0x044d); goto L01152; /* 0000:044a call 0x1152 */
L0044d:
    TR(0x0044d); goto L004cc; /* 0000:044d jmp 0x4cc */
L00450:
    TR(0x00450); PUSH(0x0453); goto L00152; /* 0000:0450 call 0x152 */
L00453:
    TR(0x00453); PUSH(0x0456); goto L00f54; /* 0000:0453 call 0xf54 */
L00464:
    TR(0x00464); PUSH(0x0467); goto L00c5e; /* 0000:0464 call 0xc5e */
L00467:
    TR(0x00467); PUSH(0x046a); goto L004e3; /* 0000:0467 call 0x4e3 */
L0046a:
    TR(0x0046a); goto L004cc; /* 0000:046a jmp 0x4cc */
L0046d:
    TR(0x0046d); PUSH(0x0470); goto L00a8c; /* 0000:046d call 0xa8c */
L00470:
    TR(0x00470); PUSH(0x0473); goto L004e3; /* 0000:0470 call 0x4e3 */
L00473:
    TR(0x00473); goto L004cc; /* 0000:0473 jmp 0x4cc */
L00476:
    TR(0x00476); PUSH(0x0479); goto L0087d; /* 0000:0476 call 0x87d */
L00479:
    TR(0x00479); PUSH(0x047c); goto L004e3; /* 0000:0479 call 0x4e3 */
L0047c:
    TR(0x0047c); goto L004cc; /* 0000:047c jmp 0x4cc */
L0047f:
    TR(0x0047f); AX = RW(DS_, 0x18); /* 0000:047f mov ax, word ptr [0x18] */
    TR(0x00482); AX <<= 1; /* 0000:0482 shl ax, 1 */
    TR(0x00484); AX <<= 1; /* 0000:0484 shl ax, 1 */
    TR(0x00486); WW(DS_, 0x2902, (uint16_t)(RW(DS_, 0x2902) + AX)); /* 0000:0486 add word ptr [0x2902], ax */
    TR(0x0048a); SI = 0x190; /* 0000:048a mov si, 0x190 */
    TR(0x0048d); PUSH(0x0490); goto L00375; /* 0000:048d call 0x375 */
L00490:
    TR(0x00490); goto L004cc; /* 0000:0490 jmp 0x4cc */
L00493:
    TR(0x00493); WW(DS_, 0x2902, 0x2d); /* 0000:0493 mov word ptr [0x2902], 0x2d */
    TR(0x00499); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x14)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(BX + 0x14), (uint8_t)r_);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0499 dec byte ptr [bx + 0x14] */
    TR(0x0049c); if (SF != OF) goto L004be; /* 0000:049c jl 0x4be */
L0049e:
    TR(0x0049e); PUSH(BX); /* 0000:049e push bx */
    TR(0x0049f); BL = RB(DS_, (uint16_t)(BX + 0x14)); /* 0000:049f mov bl, byte ptr [bx + 0x14] */
    TR(0x004a2); PUSH(0x04a5); goto L00e77; /* 0000:04a2 call 0xe77 */
L004a5:
    TR(0x004a5); BX = POP(); /* 0000:04a5 pop bx */
    TR(0x004a6); /* 0000:04a6 test byte ptr [bx + 0x14], 1 */
    TR(0x004aa); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x14)) & 0x1) != 0) goto L004b2; /* 0000:04aa jne 0x4b2 */
L004ac:
    TR(0x004ac); PUSH(0x04af); goto L01137; /* 0000:04ac call 0x1137 */
L004af:
    TR(0x004af); goto L004cc; /* 0000:04af jmp 0x4cc */
L004b2:
    TR(0x004b2); PUSH(0x04b5); goto L01152; /* 0000:04b2 call 0x1152 */
L004b5:
    TR(0x004b5); SI = 0x14f; /* 0000:04b5 mov si, 0x14f */
    TR(0x004b8); PUSH(0x04bb); goto L00375; /* 0000:04b8 call 0x375 */
L004bb:
    TR(0x004bb); goto L004cc; /* 0000:04bb jmp 0x4cc */
L004be:
    TR(0x004be); WB(DS_, (uint16_t)(BX + 0x2), 0x0); /* 0000:04be mov byte ptr [bx + 2], 0 */
    TR(0x004c2); BL = RB(DS_, 0x28fb); /* 0000:04c2 mov bl, byte ptr [0x28fb] */
    TR(0x004c6); BL &= 0x1; /* 0000:04c6 and bl, 1 */
    TR(0x004c9); PUSH(0x04cc); goto L00e77; /* 0000:04c9 call 0xe77 */
L004cc:
    TR(0x004cc); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:04cc ret  */

/* ---- f_0000_04cd */
L004cd:
    TR(0x004cd); BX = 0x28c; /* 0000:04cd mov bx, 0x28c */
    TR(0x004d0); WB(DS_, (uint16_t)(BX + 0x2), 0x0); /* 0000:04d0 mov byte ptr [bx + 2], 0 */
    TR(0x004d4); WW(DS_, (uint16_t)(BX + 0x15), 0x19); /* 0000:04d4 mov word ptr [bx + 0x15], 0x19 */
    TR(0x004d9); WW(DS_, (uint16_t)(BX + 0x8), 0x131e); /* 0000:04d9 mov word ptr [bx + 8], 0x131e */
    TR(0x004de); WB(DS_, (uint16_t)(BX + 0x13), 0x0); /* 0000:04de mov byte ptr [bx + 0x13], 0 */
    TR(0x004e2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:04e2 ret  */

/* ---- f_0000_04e3 */
L004e3:
    TR(0x004e3); SI = 0x14f; /* 0000:04e3 mov si, 0x14f */
    TR(0x004e6); PUSH(0x04e9); goto L00375; /* 0000:04e6 call 0x375 */
L004e9:
    TR(0x004e9); WB(DS_, 0x28e, (uint8_t)(RB(DS_, 0x28e) | 0x2)); /* 0000:04e9 or byte ptr [0x28e], 2 */
    TR(0x004ee); WB(DS_, 0x2a0, 0x16); /* 0000:04ee mov byte ptr [0x2a0], 0x16 */
    TR(0x004f3); WW(DS_, 0x28fd, 0x0); /* 0000:04f3 mov word ptr [0x28fd], 0 */
    TR(0x004f9); AX = RW(DS_, 0x28ee); /* 0000:04f9 mov ax, word ptr [0x28ee] */
    TR(0x004fc); AX += 0xc; /* 0000:04fc add ax, 0xc */
    TR(0x004ff); { uint16_t a_ = AX, b_ = 0x1f4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:04ff cmp ax, 0x1f4 */
    TR(0x00502); if (ZF || SF != OF) goto L00507; /* 0000:0502 jle 0x507 */
L00504:
    TR(0x00504); AX = 0x1f4; /* 0000:0504 mov ax, 0x1f4 */
L00507:
    TR(0x00507); WW(DS_, 0x28ee, AX); /* 0000:0507 mov word ptr [0x28ee], ax */
    TR(0x0050a); PUSH(0x050d); goto L00326; /* 0000:050a call 0x326 */
L0050d:
    TR(0x0050d); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:050d ret  */

/* ---- f_0000_050e */
L0050e:
    TR(0x0050e); BX = 0x28c; /* 0000:050e mov bx, 0x28c */
    TR(0x00511); AL = RB(DS_, (uint16_t)(BX + 0x13)); /* 0000:0511 mov al, byte ptr [bx + 0x13] */
    TR(0x00514); { uint8_t a_ = AL, b_ = 0x6; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0514 cmp al, 6 */
    TR(0x00516); if (SF == OF) goto L00528; /* 0000:0516 jge 0x528 */
L00518:
    TR(0x00518); WB(DS_, (uint16_t)(BX + 0x13), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x13)) + 1)); /* 0000:0518 inc byte ptr [bx + 0x13] */
    TR(0x0051b); SI = 0x131e; /* 0000:051b mov si, 0x131e */
    TR(0x0051e); DI = RW(DS_, (uint16_t)(BX + 0x15)); /* 0000:051e mov di, word ptr [bx + 0x15] */
    TR(0x00521); PUSH(0x0524); goto L01152; /* 0000:0521 call 0x1152 */
L00524:
    TR(0x00524); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x15)), b_ = 0x7; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, (uint16_t)(BX + 0x15), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0524 add word ptr [bx + 0x15], 7 */
L00528:
    TR(0x00528); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0528 ret  */

/* ---- f_0000_0529 */
L00529:
    TR(0x00529); BX = 0x28c; /* 0000:0529 mov bx, 0x28c */
    TR(0x0052c); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x2)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:052c cmp byte ptr [bx + 2], 0 */
    TR(0x00530); if (!ZF) goto L0056e; /* 0000:0530 jne 0x56e */
L00532:
    TR(0x00532); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x13)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(BX + 0x13), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0532 dec byte ptr [bx + 0x13] */
    TR(0x00535); if (SF != OF) goto L00570; /* 0000:0535 jl 0x570 */
L00537:
    TR(0x00537); WW(DS_, (uint16_t)(BX + 0x15), (uint16_t)(RW(DS_, (uint16_t)(BX + 0x15)) - 0x7)); /* 0000:0537 sub word ptr [bx + 0x15], 7 */
    TR(0x0053b); DI = RW(DS_, (uint16_t)(BX + 0x15)); /* 0000:053b mov di, word ptr [bx + 0x15] */
    TR(0x0053e); PUSH(0x0541); goto L00f78; /* 0000:053e call 0xf78 */
L00541:
    TR(0x00541); CX = 0x12; /* 0000:0541 mov cx, 0x12 */
L00544:
    TR(0x00544); { uint16_t a_ = RW(DS_, 0x2902), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0544 cmp word ptr [0x2902], 0 */
    TR(0x00549); if (SF == OF) { POLL_POINT(0x0544); goto L00544; } /* 0000:0549 jge 0x544 */
L0054b:
    TR(0x0054b); WW(DS_, 0x2902, 0xf); /* 0000:054b mov word ptr [0x2902], 0xf */
    TR(0x00551); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) + 1)); /* 0000:0551 inc byte ptr [bx + 6] */
    TR(0x00554); PUSH(CX); /* 0000:0554 push cx */
    TR(0x00555); PUSH(0x0558); goto L0017d; /* 0000:0555 call 0x17d */
L00558:
    TR(0x00558); PUSH(0x055b); goto L010b5; /* 0000:0558 call 0x10b5 */
L0055b:
    TR(0x0055b); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:055b mov word ptr [bx + 4], di */
    TR(0x0055e); CX = POP(); /* 0000:055e pop cx */
    TR(0x0055f); if (--CX) goto L00544; /* 0000:055f loop 0x544 */
L00561:
    TR(0x00561); WB(DS_, (uint16_t)(BX + 0x2), 0x1); /* 0000:0561 mov byte ptr [bx + 2], 1 */
    TR(0x00565); WW(DS_, 0x28fd, 0x1); /* 0000:0565 mov word ptr [0x28fd], 1 */
    TR(0x0056b); PUSH(0x056e); goto L00326; /* 0000:056b call 0x326 */
L0056e:
    TR(0x0056e); CF = 0; /* 0000:056e clc  */
    TR(0x0056f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:056f ret  */
L00570:
    TR(0x00570); CF = 1; /* 0000:0570 stc  */
    TR(0x00571); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0571 ret  */

/* ---- f_0000_0572 */
L00572:
    TR(0x00572); BX = 0x2a3; /* 0000:0572 mov bx, 0x2a3 */
    TR(0x00575); AL = RB(DS_, 0x28d1); /* 0000:0575 mov al, byte ptr [0x28d1] */
    TR(0x00578); AL &= 0x10; /* 0000:0578 and al, 0x10 */
    TR(0x0057a); AH = AL; /* 0000:057a mov ah, al */
    TR(0x0057c); AL ^= RB(DS_, (uint16_t)(BX + 0x13)); /* 0000:057c xor al, byte ptr [bx + 0x13] */
    TR(0x0057f); if ((uint8_t)AL == 0) goto L00596; /* 0000:057f je 0x596 */
L00581:
    TR(0x00581); WW(DS_, (uint16_t)(BX + 0x11), 0x0); /* 0000:0581 mov word ptr [bx + 0x11], 0 */
    TR(0x00586); WB(DS_, (uint16_t)(BX + 0x13), AH); /* 0000:0586 mov byte ptr [bx + 0x13], ah */
    TR(0x00589); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ & b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0589 and ah, ah */
    TR(0x0058b); if (ZF) goto L005e2; /* 0000:058b je 0x5e2 */
L0058d:
    TR(0x0058d); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x2)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:058d test byte ptr [bx + 2], 1 */
    TR(0x00591); if (ZF) goto L005a5; /* 0000:0591 je 0x5a5 */
    TR(0x00593); goto L005e2; /* 0000:0593 jmp 0x5e2 */
L00596:
    TR(0x00596); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0596 or ah, ah */
L00598:
    TR(0x00598); if (ZF) goto L005e2; /* 0000:0598 je 0x5e2 */
L0059a:
    TR(0x0059a); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x11)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:059a cmp word ptr [bx + 0x11], 0 */
    TR(0x0059e); if (ZF) goto L005e2; /* 0000:059e je 0x5e2 */
L005a0:
    TR(0x005a0); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x11)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(BX + 0x11), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:05a0 dec word ptr [bx + 0x11] */
    TR(0x005a3); if (!ZF) goto L005e2; /* 0000:05a3 jne 0x5e2 */
L005a5:
    TR(0x005a5); DI = 0x28c; /* 0000:05a5 mov di, 0x28c */
    TR(0x005a8); AL = RB(DS_, (uint16_t)(DI + 0x2)); /* 0000:05a8 mov al, byte ptr [di + 2] */
    TR(0x005ab); AL &= 0x3; /* 0000:05ab and al, 3 */
    TR(0x005ad); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:05ad cmp al, 1 */
    TR(0x005af); if (!ZF) goto L005e2; /* 0000:05af jne 0x5e2 */
L005b1:
    TR(0x005b1); { uint8_t a_ = RB(DS_, (uint16_t)(DI + 0x6)), b_ = 0x23; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:05b1 cmp byte ptr [di + 6], 0x23 */
    TR(0x005b5); if (CF) goto L005e2; /* 0000:05b5 jb 0x5e2 */
L005b7:
    TR(0x005b7); WW(DS_, 0x28fd, 0x0); /* 0000:05b7 mov word ptr [0x28fd], 0 */
    TR(0x005bd); PUSH(0x05c0); goto L002ee; /* 0000:05bd call 0x2ee */
L005c0:
    TR(0x005c0); WW(DS_, (uint16_t)(BX + 0x11), 0x0); /* 0000:05c0 mov word ptr [bx + 0x11], 0 */
    TR(0x005c5); WB(DS_, (uint16_t)(BX + 0x2), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) | 0x1)); /* 0000:05c5 or byte ptr [bx + 2], 1 */
    TR(0x005c9); DI = RW(DS_, (uint16_t)(DI + 0x4)); /* 0000:05c9 mov di, word ptr [di + 4] */
    TR(0x005cc); DI -= 0x18d; /* 0000:05cc sub di, 0x18d */
    TR(0x005d0); PUSH(0x05d3); goto L00f78; /* 0000:05d0 call 0xf78 */
L005d3:
    TR(0x005d3); PUSH(0x05d6); goto L0017d; /* 0000:05d3 call 0x17d */
L005d6:
    TR(0x005d6); PUSH(0x05d9); goto L01152; /* 0000:05d6 call 0x1152 */
L005d9:
    TR(0x005d9); SI = 0x73; /* 0000:05d9 mov si, 0x73 */
    TR(0x005dc); PUSH(0x05df); goto L00375; /* 0000:05dc call 0x375 */
L005df:
    TR(0x005df); goto L005e2; /* 0000:05df jmp 0x5e2 */
L005e2:
    TR(0x005e2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:05e2 ret  */

/* ---- f_0000_05e3 */
L005e3:
    TR(0x005e3); { uint16_t a_ = RW(DS_, 0x2906), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:05e3 cmp word ptr [0x2906], 0 */
    TR(0x005e8); if (ZF || SF != OF) goto L005eb; /* 0000:05e8 jle 0x5eb */
L005ea:
    TR(0x005ea); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:05ea ret  */
L005eb:
    TR(0x005eb); AX = RW(DS_, 0x1e); /* 0000:05eb mov ax, word ptr [0x1e] */
    TR(0x005ee); WW(DS_, 0x2906, AX); /* 0000:05ee mov word ptr [0x2906], ax */
    TR(0x005f1); BX = 0x2a3; /* 0000:05f1 mov bx, 0x2a3 */
    TR(0x005f4); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x2)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:05f4 test byte ptr [bx + 2], 1 */
    TR(0x005f8); if (ZF) goto L00640; /* 0000:05f8 je 0x640 */
L005fa:
    TR(0x005fa); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:05fa mov di, word ptr [bx + 4] */
    TR(0x005fd); PUSH(0x0600); goto L0017d; /* 0000:05fd call 0x17d */
L00600:
    TR(0x00600); /* 0000:0600 cmp di, 0x320 */
    TR(0x00604); if (DI <= 0x320) goto L0063a; /* 0000:0604 jbe 0x63a */
L00606:
    TR(0x00606); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) - 1)); /* 0000:0606 dec byte ptr [bx + 6] */
    TR(0x00609); PUSH(0x060c); goto L01090; /* 0000:0609 call 0x1090 */
L0060c:
    TR(0x0060c); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:060c mov word ptr [bx + 4], di */
    TR(0x0060f); if (ZF) goto L00640; /* 0000:060f je 0x640 */
L00611:
    TR(0x00611); PUSH(0x0614); goto L00152; /* 0000:0611 call 0x152 */
L00614:
    TR(0x00614); PUSH(0x0617); goto L00f54; /* 0000:0614 call 0xf54 */
L00625:
    TR(0x00625); PUSH(0x0628); goto L00a8c; /* 0000:0625 call 0xa8c */
L00628:
    TR(0x00628); goto L0063a; /* 0000:0628 jmp 0x63a */
L0062b:
    TR(0x0062b); PUSH(0x062e); goto L0087d; /* 0000:062b call 0x87d */
L0062e:
    TR(0x0062e); goto L0063a; /* 0000:062e jmp 0x63a */
L00631:
    TR(0x00631); PUSH(0x0634); goto L00c5e; /* 0000:0631 call 0xc5e */
L00634:
    TR(0x00634); SI = 0xa0; /* 0000:0634 mov si, 0xa0 */
    TR(0x00637); PUSH(0x063a); goto L00375; /* 0000:0637 call 0x375 */
L0063a:
    TR(0x0063a); PUSH(0x063d); goto L00641; /* 0000:063a call 0x641 */
L0063d:
    TR(0x0063d); goto L00640; /* 0000:063d jmp 0x640 */
L00640:
    TR(0x00640); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0640 ret  */

/* ---- f_0000_0641 */
L00641:
    TR(0x00641); SI = RW(DS_, 0x2ab); /* 0000:0641 mov si, word ptr [0x2ab] */
    TR(0x00645); DI = RW(DS_, 0x2a7); /* 0000:0645 mov di, word ptr [0x2a7] */
    TR(0x00649); PUSH(0x064c); goto L01137; /* 0000:0649 call 0x1137 */
L0064c:
    TR(0x0064c); { uint8_t a_ = RB(DS_, 0x2a5), b_ = 0xfe; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, 0x2a5, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:064c and byte ptr [0x2a5], 0xfe */
    TR(0x00651); WW(DS_, 0x2b4, 0x258); /* 0000:0651 mov word ptr [0x2b4], 0x258 */
    TR(0x00657); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0657 ret  */

/* ---- f_0000_0658 */
L00658:
    TR(0x00658); WB(DS_, 0x2a5, 0x0); /* 0000:0658 mov byte ptr [0x2a5], 0 */
    TR(0x0065d); WB(DS_, 0x2b6, 0x0); /* 0000:065d mov byte ptr [0x2b6], 0 */
    TR(0x00662); WW(DS_, 0x2b4, 0x0); /* 0000:0662 mov word ptr [0x2b4], 0 */
    TR(0x00668); WW(DS_, 0x2ab, 0xfe6); /* 0000:0668 mov word ptr [0x2ab], 0xfe6 */
    TR(0x0066e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:066e ret  */

/* ---- f_0000_066f */
L0066f:
    TR(0x0066f); { uint8_t a_ = RB(DS_, 0x28f6), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:066f cmp byte ptr [0x28f6], 0 */
    TR(0x00674); if (ZF) goto L00677; /* 0000:0674 je 0x677 */
L00676:
    TR(0x00676); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0676 ret  */
L00677:
    TR(0x00677); WB(DS_, 0x28fb, (uint8_t)(RB(DS_, 0x28fb) + 1)); /* 0000:0677 inc byte ptr [0x28fb] */
    TR(0x0067b); AL = RB(DS_, 0x28fb); /* 0000:067b mov al, byte ptr [0x28fb] */
    TR(0x0067e); PUSH(0x0681); goto L00ea3; /* 0000:067e call 0xea3 */
L00681:
    TR(0x00681); BX = 0x2ba; /* 0000:0681 mov bx, 0x2ba */
    TR(0x00684); WW(DS_, 0x28f0, BX); /* 0000:0684 mov word ptr [0x28f0], bx */
    TR(0x00688); WB(DS_, 0x28f7, 0x0); /* 0000:0688 mov byte ptr [0x28f7], 0 */
    TR(0x0068d); WW(DS_, 0x28ee, 0x1f4); /* 0000:068d mov word ptr [0x28ee], 0x1f4 */
    TR(0x00693); WW(DS_, 0x28f2, 0x0); /* 0000:0693 mov word ptr [0x28f2], 0 */
    TR(0x00699); WW(DS_, 0x28f4, 0x0); /* 0000:0699 mov word ptr [0x28f4], 0 */
    TR(0x0069f); WB(DS_, 0x28f8, 0x85); /* 0000:069f mov byte ptr [0x28f8], 0x85 */
    TR(0x006a4); WB(DS_, 0x28f9, 0x0); /* 0000:06a4 mov byte ptr [0x28f9], 0 */
    TR(0x006a9); WB(DS_, 0x28f6, 0x2d); /* 0000:06a9 mov byte ptr [0x28f6], 0x2d */
    TR(0x006ae); AL = RB(DS_, 0x28fc); /* 0000:06ae mov al, byte ptr [0x28fc] */
    TR(0x006b1); /* 0000:06b1 cmp al, 0x42 */
    TR(0x006b3); if (AL >= 0x42) goto L006ba; /* 0000:06b3 jae 0x6ba */
L006b5:
    TR(0x006b5); AL += 0x5; /* 0000:06b5 add al, 5 */
    TR(0x006b7); WB(DS_, 0x28fc, AL); /* 0000:06b7 mov byte ptr [0x28fc], al */
L006ba:
    TR(0x006ba); WB(DS_, 0x28fa, AL); /* 0000:06ba mov byte ptr [0x28fa], al */
    TR(0x006bd); BP = 0x282; /* 0000:06bd mov bp, 0x282 */
    TR(0x006c0); DI = 0x5aa; /* 0000:06c0 mov di, 0x5aa */
    TR(0x006c3); CX = 0x5; /* 0000:06c3 mov cx, 5 */
L006c6:
    TR(0x006c6); PUSH(DI); /* 0000:06c6 push di */
    TR(0x006c7); PUSH(CX); /* 0000:06c7 push cx */
    TR(0x006c8); SI = CX; /* 0000:06c8 mov si, cx */
    TR(0x006ca); DH = CL; /* 0000:06ca mov dh, cl */
    TR(0x006cc); DL = RB(DS_, (uint16_t)(SI + 0x5d)); /* 0000:06cc mov dl, byte ptr [si + 0x5d] */
    TR(0x006d0); CX = 0x9; /* 0000:06d0 mov cx, 9 */
    TR(0x006d3); SI = RW(SS_, BP); /* 0000:06d3 mov si, word ptr [bp] */
    TR(0x006d6); BP += 0x2; /* 0000:06d6 add bp, 2 */
L006d9:
    TR(0x006d9); PUSH(DI); /* 0000:06d9 push di */
    TR(0x006da); PUSH(SI); /* 0000:06da push si */
    TR(0x006db); PUSH(0x06de); goto L01152; /* 0000:06db call 0x1152 */
L006de:
    TR(0x006de); SI = POP(); /* 0000:06de pop si */
    TR(0x006df); DI = POP(); /* 0000:06df pop di */
    TR(0x006e0); AL = 0x1; /* 0000:06e0 mov al, 1 */
    TR(0x006e2); /* 0000:06e2 cmp dh, 1 */
    TR(0x006e5); if (DH != 0x1) goto L006e9; /* 0000:06e5 jne 0x6e9 */
L006e7:
    TR(0x006e7); AL |= 0x4; /* 0000:06e7 or al, 4 */
L006e9:
    TR(0x006e9); WB(DS_, (uint16_t)(BX + 0x2), AL); /* 0000:06e9 mov byte ptr [bx + 2], al */
    TR(0x006ec); AL = DL; /* 0000:06ec mov al, dl */
    TR(0x006ee); AH = 0; /* 0000:06ee xor ah, ah */
    TR(0x006f0); WW(DS_, (uint16_t)(BX + 0xb), AX); /* 0000:06f0 mov word ptr [bx + 0xb], ax */
    TR(0x006f3); WW(DS_, (uint16_t)(BX + 0x15), 0x0); /* 0000:06f3 mov word ptr [bx + 0x15], 0 */
    TR(0x006f8); WW(DS_, (uint16_t)(BX + 0x8), SI); /* 0000:06f8 mov word ptr [bx + 8], si */
    TR(0x006fb); PUSH(0x06fe); goto L00f78; /* 0000:06fb call 0xf78 */
L006fe:
    TR(0x006fe); BX += 0x17; /* 0000:06fe add bx, 0x17 */
    TR(0x00701); SI = RW(DS_, SI); /* 0000:0701 mov si, word ptr [si] */
    TR(0x00703); DI += 0x7; /* 0000:0703 add di, 7 */
    TR(0x00706); if (--CX) goto L006d9; /* 0000:0706 loop 0x6d9 */
L00708:
    TR(0x00708); CX = POP(); /* 0000:0708 pop cx */
    TR(0x00709); DI = POP(); /* 0000:0709 pop di */
    TR(0x0070a); DI += 0x2d0; /* 0000:070a add di, 0x2d0 */
    TR(0x0070e); if (--CX) goto L006c6; /* 0000:070e loop 0x6c6 */
L00710:
    TR(0x00710); BX = 0x721; /* 0000:0710 mov bx, 0x721 */
    TR(0x00713); DI = 0x190c; /* 0000:0713 mov di, 0x190c */
    TR(0x00716); CX = 0x5; /* 0000:0716 mov cx, 5 */
L00719:
    TR(0x00719); WB(DS_, (uint16_t)(BX + 0x2), 0x1); /* 0000:0719 mov byte ptr [bx + 2], 1 */
    TR(0x0071d); PUSH(0x0720); goto L00f78; /* 0000:071d call 0xf78 */
L00720:
    TR(0x00720); SI = 0xed8; /* 0000:0720 mov si, 0xed8 */
    TR(0x00723); WW(DS_, (uint16_t)(BX + 0x8), SI); /* 0000:0723 mov word ptr [bx + 8], si */
    TR(0x00726); PUSH(DI); /* 0000:0726 push di */
    TR(0x00727); PUSH(0x072a); goto L01152; /* 0000:0727 call 0x1152 */
L0072a:
    TR(0x0072a); DI = POP(); /* 0000:072a pop di */
    TR(0x0072b); DI += 0xd; /* 0000:072b add di, 0xd */
    TR(0x0072e); { uint16_t a_ = BX, b_ = 0x17; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:072e add bx, 0x17 */
    TR(0x00731); if (--CX) goto L00719; /* 0000:0731 loop 0x719 */
L00733:
    TR(0x00733); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0733 ret  */

/* ---- f_0000_0734 */
L00734:
    TR(0x00734); BP = 0x721; /* 0000:0734 mov bp, 0x721 */
    TR(0x00737); CX = 0x5; /* 0000:0737 mov cx, 5 */
L0073a:
    TR(0x0073a); WB(SS_, (uint16_t)(BP + 0x2), 0x0); /* 0000:073a mov byte ptr [bp + 2], 0 */
    TR(0x0073e); SI = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:073e mov si, word ptr [bp + 8] */
    TR(0x00741); DI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:0741 mov di, word ptr [bp + 4] */
    TR(0x00744); PUSH(0x0747); goto L01137; /* 0000:0744 call 0x1137 */
L00747:
    TR(0x00747); { uint16_t a_ = BP, b_ = 0x17; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0747 add bp, 0x17 */
    TR(0x0074a); if (--CX) goto L0073a; /* 0000:074a loop 0x73a */
    TR(0x0074c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:074c ret  */

/* ---- f_0000_074d */
L0074d:
    TR(0x0074d); BX = 0x70a; /* 0000:074d mov bx, 0x70a */
    TR(0x00750); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x2)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0750 cmp byte ptr [bx + 2], 0 */
    TR(0x00754); if (!ZF) goto L007ab; /* 0000:0754 jne 0x7ab */
L00756:
    TR(0x00756); WB(DS_, (uint16_t)(BX + 0x13), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x13)) - 1)); /* 0000:0756 dec byte ptr [bx + 0x13] */
    TR(0x00759); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x13)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0759 test byte ptr [bx + 0x13], 1 */
    TR(0x0075d); if (!ZF) goto L007ab; /* 0000:075d jne 0x7ab */
L0075f:
    TR(0x0075f); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0xf)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(BX + 0xf), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:075f dec word ptr [bx + 0xf] */
    TR(0x00762); if (!ZF) goto L007ab; /* 0000:0762 jne 0x7ab */
    TR(0x00764); AX = 0x2af8; /* 0000:0764 mov ax, 0x2af8 */
    TR(0x00767); DX = 0x9c40; /* 0000:0767 mov dx, 0x9c40 */
    TR(0x0076a); PUSH(0x076d); goto L00eed; /* 0000:076a call 0xeed */
L0076d:
    TR(0x0076d); WW(DS_, (uint16_t)(BX + 0xf), AX); /* 0000:076d mov word ptr [bx + 0xf], ax */
    TR(0x00770); WB(DS_, (uint16_t)(BX + 0x2), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) | 0x1)); /* 0000:0770 or byte ptr [bx + 2], 1 */
    TR(0x00774); PUSH(0x0777); goto L00ed0; /* 0000:0774 call 0xed0 */
L00777:
    TR(0x00777); AH = 0x1; /* 0000:0777 mov ah, 1 */
    TR(0x00779); DI = 0x2d0; /* 0000:0779 mov di, 0x2d0 */
    TR(0x0077c); /* 0000:077c test al, 1 */
    TR(0x0077e); if ((uint8_t)(AL & 0x1) != 0) goto L00785; /* 0000:077e jne 0x785 */
    TR(0x00780); AH = 0xff; /* 0000:0780 mov ah, 0xff */
    TR(0x00782); DI = 0x31a; /* 0000:0782 mov di, 0x31a */
L00785:
    TR(0x00785); WB(DS_, (uint16_t)(BX + 0x3), AH); /* 0000:0785 mov byte ptr [bx + 3], ah */
    TR(0x00788); PUSH(0x078b); goto L00f78; /* 0000:0788 call 0xf78 */
L0078b:
    TR(0x0078b); PUSH(0x078e); goto L00ed0; /* 0000:078b call 0xed0 */
L0078e:
    TR(0x0078e); DX = 0xf3c; /* 0000:078e mov dx, 0xf3c */
    TR(0x00791); /* 0000:0791 test al, 4 */
    TR(0x00793); if ((uint8_t)(AL & 0x4) != 0) goto L00798; /* 0000:0793 jne 0x798 */
    TR(0x00795); DX = 0xf94; /* 0000:0795 mov dx, 0xf94 */
L00798:
    TR(0x00798); WW(DS_, (uint16_t)(BX + 0x8), DX); /* 0000:0798 mov word ptr [bx + 8], dx */
    TR(0x0079b); WB(DS_, (uint16_t)(BX + 0x13), 0xa); /* 0000:079b mov byte ptr [bx + 0x13], 0xa */
    TR(0x0079f); AX = 0x28; /* 0000:079f mov ax, 0x28 */
    TR(0x007a2); DX = 0xb4; /* 0000:07a2 mov dx, 0xb4 */
    TR(0x007a5); PUSH(0x07a8); goto L00eed; /* 0000:07a5 call 0xeed */
L007a8:
    TR(0x007a8); WW(DS_, (uint16_t)(BX + 0xb), AX); /* 0000:07a8 mov word ptr [bx + 0xb], ax */
L007ab:
    TR(0x007ab); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:07ab ret  */

/* ---- f_0000_07ac */
L007ac:
    TR(0x007ac); WB(DS_, 0x70c, 0x0); /* 0000:07ac mov byte ptr [0x70c], 0 */
    TR(0x007b1); AX = 0x2af8; /* 0000:07b1 mov ax, 0x2af8 */
    TR(0x007b4); DX = 0x9c40; /* 0000:07b4 mov dx, 0x9c40 */
    TR(0x007b7); PUSH(0x07ba); goto L00eed; /* 0000:07b7 call 0xeed */
L007ba:
    TR(0x007ba); WW(DS_, 0x719, AX); /* 0000:07ba mov word ptr [0x719], ax */
    TR(0x007bd); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:07bd ret  */

/* ---- f_0000_07be */
L007be:
    TR(0x007be); { uint16_t a_ = RW(DS_, 0x290c), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:07be cmp word ptr [0x290c], 0 */
    TR(0x007c3); if (ZF || SF != OF) goto L007c6; /* 0000:07c3 jle 0x7c6 */
L007c5:
    TR(0x007c5); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:07c5 ret  */
L007c6:
    TR(0x007c6); BX = 0x70a; /* 0000:07c6 mov bx, 0x70a */
    TR(0x007c9); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:07c9 mov di, word ptr [bx + 4] */
    TR(0x007cc); AL = RB(DS_, (uint16_t)(BX + 0x2)); /* 0000:07cc mov al, byte ptr [bx + 2] */
    TR(0x007cf); { uint8_t a_ = AL, b_ = 0x2; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:07cf test al, 2 */
    TR(0x007d1); if (!ZF) goto L0083f; /* 0000:07d1 jne 0x83f */
L007d3:
    TR(0x007d3); PUSH(AX); /* 0000:07d3 push ax */
    TR(0x007d4); PUSH(0x07d7); goto L0017d; /* 0000:07d4 call 0x17d */
L007d7:
    TR(0x007d7); AX = POP(); /* 0000:07d7 pop ax */
    TR(0x007d8); WW(DS_, 0x290c, 0x28); /* 0000:07d8 mov word ptr [0x290c], 0x28 */
    TR(0x007de); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:07de test al, 1 */
    TR(0x007e0); if (!ZF) goto L007e5; /* 0000:07e0 jne 0x7e5 */
L007e2:
    TR(0x007e2); goto L0087c; /* 0000:07e2 jmp 0x87c */
L007e5:
    TR(0x007e5); /* 0000:07e5 cmp byte ptr [bx + 3], 0 */
    TR(0x007e9); if ((int8_t)(RB(DS_, (uint16_t)(BX + 0x3)) - 0x0) >= 0) goto L007ff; /* 0000:07e9 jns 0x7ff */
    TR(0x007eb); /* 0000:07eb cmp di, 0x2d0 */
    TR(0x007ef); if (DI <= 0x2d0) goto L0086f; /* 0000:07ef jbe 0x86f */
    TR(0x007f1); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) - 1)); /* 0000:07f1 dec byte ptr [bx + 7] */
    TR(0x007f4); PUSH(0x07f7); goto L010de; /* 0000:07f4 call 0x10de */
L007f7:
    TR(0x007f7); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:07f7 mov word ptr [bx + 4], di */
    TR(0x007fa); if (!ZF) goto L00819; /* 0000:07fa jne 0x819 */
    TR(0x007fc); goto L00810; /* 0000:07fc jmp 0x810 */
L007ff:
    TR(0x007ff); /* 0000:07ff cmp di, 0x31a */
    TR(0x00803); if (DI >= 0x31a) goto L0086f; /* 0000:0803 jae 0x86f */
    TR(0x00805); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) + 1)); /* 0000:0805 inc byte ptr [bx + 7] */
    TR(0x00808); PUSH(0x080b); goto L0110a; /* 0000:0808 call 0x110a */
L0080b:
    TR(0x0080b); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:080b mov word ptr [bx + 4], di */
    TR(0x0080e); if (!ZF) goto L00819; /* 0000:080e jne 0x819 */
L00810:
    TR(0x00810); SI = 0x101; /* 0000:0810 mov si, 0x101 */
    TR(0x00813); PUSH(0x0816); goto L0036e; /* 0000:0813 call 0x36e */
L00816:
    TR(0x00816); goto L0087c; /* 0000:0816 jmp 0x87c */
L00819:
    TR(0x00819); PUSH(0x081c); goto L00152; /* 0000:0819 call 0x152 */
L0081c:
    TR(0x0081c); PUSH(0x081f); goto L00f54; /* 0000:081c call 0xf54 */
L0082d:
    TR(0x0082d); PUSH(0x0830); goto L0087d; /* 0000:082d call 0x87d */
L00830:
    TR(0x00830); PUSH(0x0833); goto L00641; /* 0000:0830 call 0x641 */
L00833:
    TR(0x00833); goto L0087c; /* 0000:0833 jmp 0x87c */
L00836:
    TR(0x00836); PUSH(0x0839); goto L004e3; /* 0000:0836 call 0x4e3 */
L00839:
    TR(0x00839); PUSH(0x083c); goto L0087d; /* 0000:0839 call 0x87d */
L0083c:
    TR(0x0083c); goto L0087c; /* 0000:083c jmp 0x87c */
L0083f:
    TR(0x0083f); WW(DS_, 0x290c, 0x4b); /* 0000:083f mov word ptr [0x290c], 0x4b */
    TR(0x00845); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x11)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(BX + 0x11), (uint16_t)r_);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0845 dec word ptr [bx + 0x11] */
    TR(0x00848); if (SF != OF) goto L00869; /* 0000:0848 jl 0x869 */
    TR(0x0084a); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0x11)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:084a test word ptr [bx + 0x11], 1 */
    TR(0x0084f); if (!ZF) goto L0085a; /* 0000:084f jne 0x85a */
    TR(0x00851); PUSH(0x0854); goto L00178; /* 0000:0851 call 0x178 */
L00854:
    TR(0x00854); PUSH(0x0857); goto L01152; /* 0000:0854 call 0x1152 */
L00857:
    TR(0x00857); goto L0087c; /* 0000:0857 jmp 0x87c */
L0085a:
    TR(0x0085a); AX = RW(DS_, (uint16_t)(BX + 0xb)); /* 0000:085a mov ax, word ptr [bx + 0xb] */
    TR(0x0085d); PUSH(0x0860); goto L00fa1; /* 0000:085d call 0xfa1 */
L00860:
    TR(0x00860); SI = 0x12a; /* 0000:0860 mov si, 0x12a */
    TR(0x00863); PUSH(0x0866); goto L00375; /* 0000:0863 call 0x375 */
L00866:
    TR(0x00866); goto L0087c; /* 0000:0866 jmp 0x87c */
L00869:
    TR(0x00869); AX = RW(DS_, (uint16_t)(BX + 0xb)); /* 0000:0869 mov ax, word ptr [bx + 0xb] */
    TR(0x0086c); PUSH(0x086f); goto L008cb; /* 0000:086c call 0x8cb */
L0086f:
    TR(0x0086f); WB(DS_, (uint16_t)(BX + 0x2), 0x0); /* 0000:086f mov byte ptr [bx + 2], 0 */
    TR(0x00873); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:0873 mov di, word ptr [bx + 4] */
    TR(0x00876); SI = RW(DS_, (uint16_t)(BX + 0x8)); /* 0000:0876 mov si, word ptr [bx + 8] */
    TR(0x00879); PUSH(0x087c); goto L01137; /* 0000:0879 call 0x1137 */
L0087c:
    TR(0x0087c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:087c ret  */

/* ---- f_0000_087d */
L0087d:
    TR(0x0087d); PUSH(BX); /* 0000:087d push bx */
    TR(0x0087e); SI = 0x12a; /* 0000:087e mov si, 0x12a */
    TR(0x00881); PUSH(0x0884); goto L00375; /* 0000:0881 call 0x375 */
L00884:
    TR(0x00884); BX = 0x70a; /* 0000:0884 mov bx, 0x70a */
    TR(0x00887); WW(DS_, 0x290c, 0xa0); /* 0000:0887 mov word ptr [0x290c], 0xa0 */
    TR(0x0088d); AL = RB(DS_, (uint16_t)(BX + 0x2)); /* 0000:088d mov al, byte ptr [bx + 2] */
    TR(0x00890); AL &= 0xfe; /* 0000:0890 and al, 0xfe */
    TR(0x00892); AL |= 0x2; /* 0000:0892 or al, 2 */
    TR(0x00894); WB(DS_, (uint16_t)(BX + 0x2), AL); /* 0000:0894 mov byte ptr [bx + 2], al */
    TR(0x00897); WW(DS_, (uint16_t)(BX + 0x11), 0x14); /* 0000:0897 mov word ptr [bx + 0x11], 0x14 */
    TR(0x0089c); SI = 0x105b; /* 0000:089c mov si, 0x105b */
    TR(0x0089f); WW(DS_, (uint16_t)(BX + 0x8), SI); /* 0000:089f mov word ptr [bx + 8], si */
    TR(0x008a2); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:08a2 mov di, word ptr [bx + 4] */
    TR(0x008a5); PUSH(0x08a8); goto L01152; /* 0000:08a5 call 0x1152 */
L008a8:
    TR(0x008a8); BX = POP(); /* 0000:08a8 pop bx */
    TR(0x008a9); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:08a9 ret  */

/* ---- f_0000_08aa */
L008aa:
    TR(0x008aa); PUSH(BX); /* 0000:08aa push bx */
    TR(0x008ab); AX += RW(DS_, 0x28ec); /* 0000:08ab add ax, word ptr [0x28ec] */
    TR(0x008af); WW(DS_, 0x28ec, AX); /* 0000:08af mov word ptr [0x28ec], ax */
    TR(0x008b2); { uint16_t a_ = AX, b_ = 0x7d0; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:08b2 sub ax, 0x7d0 */
    TR(0x008b5); if (CF) goto L008c9; /* 0000:08b5 jb 0x8c9 */
    TR(0x008b7); WW(DS_, 0x28ec, AX); /* 0000:08b7 mov word ptr [0x28ec], ax */
    TR(0x008ba); CX = 0x12; /* 0000:08ba mov cx, 0x12 */
    TR(0x008bd); SI = 0xacb; /* 0000:08bd mov si, 0xacb */
    TR(0x008c0); DI = 0x207; /* 0000:08c0 mov di, 0x207 */
    TR(0x008c3); PUSH(0x08c6); goto L00eb4; /* 0000:08c3 call 0xeb4 */
L008c6:
    TR(0x008c6); PUSH(0x08c9); goto L0050e; /* 0000:08c6 call 0x50e */
L008c9:
    TR(0x008c9); BX = POP(); /* 0000:08c9 pop bx */
    TR(0x008ca); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:08ca ret  */

/* ---- f_0000_08cb */
L008cb:
    TR(0x008cb); PUSH(AX); /* 0000:08cb push ax */
    TR(0x008cc); AX += RW(DS_, 0x28ea); /* 0000:08cc add ax, word ptr [0x28ea] */
    TR(0x008d0); WW(DS_, 0x28ea, AX); /* 0000:08d0 mov word ptr [0x28ea], ax */
    TR(0x008d3); DI = 0xa0; /* 0000:08d3 mov di, 0xa0 */
    TR(0x008d6); PUSH(0x08d9); goto L00fa1; /* 0000:08d6 call 0xfa1 */
L008d9:
    TR(0x008d9); AX = POP(); /* 0000:08d9 pop ax */
    TR(0x008da); PUSH(0x08dd); goto L008aa; /* 0000:08da call 0x8aa */
L008dd:
    TR(0x008dd); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:08dd ret  */

/* ---- f_0000_08de */
L008de:
    TR(0x008de); AX = RW(DS_, 0x28ea); /* 0000:08de mov ax, word ptr [0x28ea] */
    TR(0x008e1); { uint16_t a_ = AX, b_ = RW(DS_, 0xb); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:08e1 cmp ax, word ptr [0xb] */
    TR(0x008e5); if (CF || ZF) goto L0091e; /* 0000:08e5 jbe 0x91e */
L008e7:
    TR(0x008e7); WW(DS_, 0xb, AX); /* 0000:08e7 mov word ptr [0xb], ax */
    TR(0x008ea); SI = 0xa6b; /* 0000:08ea mov si, 0xa6b */
    TR(0x008ed); CX = 0x5; /* 0000:08ed mov cx, 5 */
    TR(0x008f0); DI = 0x244; /* 0000:08f0 mov di, 0x244 */
    TR(0x008f3); PUSH(0x08f6); goto L00eb4; /* 0000:08f3 call 0xeb4 */
L008f6:
    TR(0x008f6); PUSH(0x08f9); goto L00938; /* 0000:08f6 call 0x938 */
L008f9:
    TR(0x008f9); SI = 0xa80; /* 0000:08f9 mov si, 0xa80 */
    TR(0x008fc); PUSH(0x08ff); goto L00ff1; /* 0000:08fc call 0xff1 */
L008ff:
    TR(0x008ff); DH = 0x1; /* 0000:08ff mov dh, 1 */
    TR(0x00901); DL = 0x4d; /* 0000:0901 mov dl, 0x4d */
    TR(0x00903); CX = 0x3; /* 0000:0903 mov cx, 3 */
    TR(0x00906); SI = 0x10; /* 0000:0906 mov si, 0x10 */
    TR(0x00909); DI = 0x1de; /* 0000:0909 mov di, 0x1de */
    TR(0x0090c); /* 0000:090c cmp byte ptr [7], 0 */
    TR(0x00911); if (RB(DS_, 0x7) == 0x0) goto L00918; /* 0000:0911 je 0x918 */
    TR(0x00913); PUSH(0x0916); goto L00e36; /* 0000:0913 call 0xe36 */
L00916:
    TR(0x00916); goto L00937; /* 0000:0916 jmp 0x937 */
L00918:
    TR(0x00918); PUSH(0x091b); goto L01023; /* 0000:0918 call 0x1023 */
L0091b:
    TR(0x0091b); goto L00937; /* 0000:091b jmp 0x937 */
L0091e:
    TR(0x0091e); SI = 0xad4; /* 0000:091e mov si, 0xad4 */
    TR(0x00921); DI = 0x26d; /* 0000:0921 mov di, 0x26d */
    TR(0x00924); CX = 0x3; /* 0000:0924 mov cx, 3 */
    TR(0x00927); PUSH(0x092a); goto L00eb4; /* 0000:0927 call 0xeb4 */
L0092a:
    TR(0x0092a); WW(DS_, 0x2902, 0x1004); /* 0000:092a mov word ptr [0x2902], 0x1004 */
L00930:
    TR(0x00930); { uint16_t a_ = RW(DS_, 0x2902), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0930 cmp word ptr [0x2902], 0 */
    TR(0x00935); if (!ZF) { POLL_POINT(0x0930); goto L00930; } /* 0000:0935 jne 0x930 */
L00937:
    TR(0x00937); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0937 ret  */

/* ---- f_0000_0938 */
L00938:
    TR(0x00938); AX = RW(DS_, 0xb); /* 0000:0938 mov ax, word ptr [0xb] */
    TR(0x0093b); DI = 0xe0; /* 0000:093b mov di, 0xe0 */
    TR(0x0093e); PUSH(0x0941); goto L00fa1; /* 0000:093e call 0xfa1 */
L00941:
    TR(0x00941); SI = 0xd; /* 0000:0941 mov si, 0xd */
    TR(0x00944); PUSH(0x0947); goto L00ff1; /* 0000:0944 call 0xff1 */
L00947:
    TR(0x00947); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0947 ret  */

/* ---- f_0000_0948 */
L00948:
    TR(0x00948); /* 0000:0948 test byte ptr [0x28f8], 0x80 */
    TR(0x0094d); if ((uint8_t)(RB(DS_, 0x28f8) & 0x80) != 0) goto L00959; /* 0000:094d jne 0x959 */
L0094f:
    TR(0x0094f); { uint16_t a_ = RW(DS_, 0x2904), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:094f cmp word ptr [0x2904], 0 */
    TR(0x00954); if (ZF || SF != OF) goto L00959; /* 0000:0954 jle 0x959 */
L00956:
    TR(0x00956); goto L00a82; /* 0000:0956 jmp 0xa82 */
L00959:
    TR(0x00959); BX = RW(DS_, 0x28f0); /* 0000:0959 mov bx, word ptr [0x28f0] */
    TR(0x0095d); { uint8_t a_ = RB(DS_, 0x28f7), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28f7, (uint8_t)r_);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:095d dec byte ptr [0x28f7] */
    TR(0x00961); if (SF == OF) goto L009c3; /* 0000:0961 jge 0x9c3 */
L00963:
    TR(0x00963); AX = RW(DS_, 0x28f8); /* 0000:0963 mov ax, word ptr [0x28f8] */
    TR(0x00966); /* 0000:0966 test al, 4 */
    TR(0x00968); if ((uint8_t)(AL & 0x4) == 0) goto L00987; /* 0000:0968 je 0x987 */
L0096a:
    TR(0x0096a); /* 0000:096a test ah, 8 */
    TR(0x0096d); if ((uint8_t)(AH & 0x8) == 0) goto L00972; /* 0000:096d je 0x972 */
    TR(0x0096f); goto L00a84; /* 0000:096f jmp 0xa84 */
L00972:
    TR(0x00972); /* 0000:0972 test ah, 4 */
    TR(0x00975); if ((uint8_t)(AH & 0x4) != 0) goto L0097d; /* 0000:0975 jne 0x97d */
L00977:
    TR(0x00977); { uint8_t a_ = RB(DS_, 0x28fa), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28fa, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0977 dec byte ptr [0x28fa] */
    TR(0x0097b); if (!ZF && SF == OF) goto L009a9; /* 0000:097b jg 0x9a9 */
L0097d:
    TR(0x0097d); AL &= 0x7f; /* 0000:097d and al, 0x7f */
    TR(0x0097f); AL ^= 0x7; /* 0000:097f xor al, 7 */
    TR(0x00981); WB(DS_, 0x28f8, AL); /* 0000:0981 mov byte ptr [0x28f8], al */
    TR(0x00984); goto L009a9; /* 0000:0984 jmp 0x9a9 */
L00987:
    TR(0x00987); /* 0000:0987 test ah, 3 */
    TR(0x0098a); if ((uint8_t)(AH & 0x3) == 0) goto L009a9; /* 0000:098a je 0x9a9 */
    TR(0x0098c); DL = 0x8; /* 0000:098c mov dl, 8 */
    TR(0x0098e); AH &= 0xfc; /* 0000:098e and ah, 0xfc */
    TR(0x00991); /* 0000:0991 test ah, 4 */
    TR(0x00994); if ((uint8_t)(AH & 0x4) == 0) goto L0099c; /* 0000:0994 je 0x99c */
    TR(0x00996); AH &= 0xfb; /* 0000:0996 and ah, 0xfb */
    TR(0x00999); DL += 0x18; /* 0000:0999 add dl, 0x18 */
L0099c:
    TR(0x0099c); WB(DS_, 0x28f9, AH); /* 0000:099c mov byte ptr [0x28f9], ah */
    TR(0x009a0); AL |= 0x4; /* 0000:09a0 or al, 4 */
    TR(0x009a2); WB(DS_, 0x28f8, AL); /* 0000:09a2 mov byte ptr [0x28f8], al */
    TR(0x009a5); WB(DS_, 0x28fa, DL); /* 0000:09a5 mov byte ptr [0x28fa], dl */
L009a9:
    TR(0x009a9); WW(DS_, 0x28f0, 0x2ba); /* 0000:09a9 mov word ptr [0x28f0], 0x2ba */
    TR(0x009af); AX = RW(DS_, 0x28ee); /* 0000:09af mov ax, word ptr [0x28ee] */
    TR(0x009b2); WW(DS_, 0x2904, AX); /* 0000:09b2 mov word ptr [0x2904], ax */
    TR(0x009b5); WB(DS_, 0x28f7, 0x2d); /* 0000:09b5 mov byte ptr [0x28f7], 0x2d */
    TR(0x009ba); SI = 0xc1; /* 0000:09ba mov si, 0xc1 */
    TR(0x009bd); PUSH(0x09c0); goto L0036e; /* 0000:09bd call 0x36e */
L009c0:
    TR(0x009c0); goto L00a82; /* 0000:09c0 jmp 0xa82 */
L009c3:
    TR(0x009c3); AL = RB(DS_, (uint16_t)(BX + 0x2)); /* 0000:09c3 mov al, byte ptr [bx + 2] */
    TR(0x009c6); AL &= 0x3; /* 0000:09c6 and al, 3 */
    TR(0x009c8); { uint8_t a_ = AL, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:09c8 cmp al, 1 */
    TR(0x009ca); if (ZF) goto L009d8; /* 0000:09ca je 0x9d8 */
L009cc:
    TR(0x009cc); BX += 0x17; /* 0000:09cc add bx, 0x17 */
    TR(0x009cf); { uint8_t a_ = RB(DS_, 0x28f7), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28f7, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:09cf dec byte ptr [0x28f7] */
    TR(0x009d3); if (SF == OF) goto L009c3; /* 0000:09d3 jge 0x9c3 */
    TR(0x009d5); goto L00a82; /* 0000:09d5 jmp 0xa82 */
L009d8:
    TR(0x009d8); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:09d8 mov di, word ptr [bx + 4] */
    TR(0x009db); PUSH(0x09de); goto L00178; /* 0000:09db call 0x178 */
L009de:
    TR(0x009de); AL = RB(DS_, 0x28f8); /* 0000:09de mov al, byte ptr [0x28f8] */
    TR(0x009e1); /* 0000:09e1 test al, 4 */
    TR(0x009e3); if ((uint8_t)(AL & 0x4) == 0) goto L00a08; /* 0000:09e3 je 0xa08 */
L009e5:
    TR(0x009e5); PUSH(0x09e8); goto L010b5; /* 0000:09e5 call 0x10b5 */
L009e8:
    TR(0x009e8); PUSH(GETFLAGS()); /* 0000:09e8 pushf  */
    TR(0x009e9); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) + 1)); /* 0000:09e9 inc byte ptr [bx + 6] */
    TR(0x009ec); /* 0000:09ec cmp byte ptr [bx + 6], 0xa4 */
    TR(0x009f0); if (RB(DS_, (uint16_t)(BX + 0x6)) != 0xa4) goto L009fa; /* 0000:09f0 jne 0x9fa */
    TR(0x009f2); WB(DS_, 0x28f9, 0x4); /* 0000:09f2 mov byte ptr [0x28f9], 4 */
    TR(0x009f7); goto L00a3a; /* 0000:09f7 jmp 0xa3a */
L009fa:
    TR(0x009fa); /* 0000:09fa cmp byte ptr [bx + 6], 0xb6 */
    TR(0x009fe); if (RB(DS_, (uint16_t)(BX + 0x6)) < 0xb6) goto L00a3a; /* 0000:09fe jb 0xa3a */
    TR(0x00a00); WB(DS_, 0x28f9, 0x8); /* 0000:0a00 mov byte ptr [0x28f9], 8 */
    TR(0x00a05); goto L00a3a; /* 0000:0a05 jmp 0xa3a */
L00a08:
    TR(0x00a08); /* 0000:0a08 test al, 2 */
    TR(0x00a0a); if ((uint8_t)(AL & 0x2) != 0) goto L00a25; /* 0000:0a0a jne 0xa25 */
    TR(0x00a0c); /* 0000:0a0c test al, 1 */
    TR(0x00a0e); if ((uint8_t)(AL & 0x1) == 0) goto L00a7b; /* 0000:0a0e je 0xa7b */
    TR(0x00a10); PUSH(0x0a13); goto L0110a; /* 0000:0a10 call 0x110a */
L00a13:
    TR(0x00a13); PUSH(GETFLAGS()); /* 0000:0a13 pushf  */
    TR(0x00a14); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) + 1)); /* 0000:0a14 inc byte ptr [bx + 7] */
    TR(0x00a17); /* 0000:0a17 cmp byte ptr [bx + 7], 0x49 */
    TR(0x00a1b); if (RB(DS_, (uint16_t)(BX + 0x7)) < 0x49) goto L00a3a; /* 0000:0a1b jb 0xa3a */
    TR(0x00a1d); WB(DS_, 0x28f9, (uint8_t)(RB(DS_, 0x28f9) | 0x1)); /* 0000:0a1d or byte ptr [0x28f9], 1 */
    TR(0x00a22); goto L00a3a; /* 0000:0a22 jmp 0xa3a */
L00a25:
    TR(0x00a25); PUSH(0x0a28); goto L010de; /* 0000:0a25 call 0x10de */
L00a28:
    TR(0x00a28); PUSH(GETFLAGS()); /* 0000:0a28 pushf  */
    TR(0x00a29); WB(DS_, (uint16_t)(BX + 0x7), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x7)) - 1)); /* 0000:0a29 dec byte ptr [bx + 7] */
    TR(0x00a2c); /* 0000:0a2c cmp byte ptr [bx + 7], 0 */
    TR(0x00a30); if (RB(DS_, (uint16_t)(BX + 0x7)) > 0x0) goto L00a3a; /* 0000:0a30 ja 0xa3a */
    TR(0x00a32); WB(DS_, 0x28f9, (uint8_t)(RB(DS_, 0x28f9) | 0x2)); /* 0000:0a32 or byte ptr [0x28f9], 2 */
    TR(0x00a37); goto L00a3a; /* 0000:0a37 jmp 0xa3a */
L00a3a:
    TR(0x00a3a); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:0a3a mov word ptr [bx + 4], di */
    TR(0x00a3d); /* 0000:0a3d test byte ptr [bx + 2], 4 */
    TR(0x00a41); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) & 0x4) == 0) goto L00a48; /* 0000:0a41 je 0xa48 */
L00a43:
    TR(0x00a43); PUSH(DX); /* 0000:0a43 push dx */
    TR(0x00a44); PUSH(0x0a47); goto L00b6b; /* 0000:0a44 call 0xb6b */
L00a47:
    TR(0x00a47); DX = POP(); /* 0000:0a47 pop dx */
L00a48:
    TR(0x00a48); SETFLAGS(POP()); /* 0000:0a48 popf  */
L00a49:
    TR(0x00a49); if (ZF) goto L00a7b; /* 0000:0a49 je 0xa7b */
L00a4b:
    TR(0x00a4b); PUSH(0x0a4e); goto L00152; /* 0000:0a4b call 0x152 */
L00a4e:
    TR(0x00a4e); PUSH(0x0a51); goto L00f54; /* 0000:0a4e call 0xf54 */
L00a5f:
    TR(0x00a5f); PUSH(0x0a62); goto L004e3; /* 0000:0a5f call 0x4e3 */
L00a62:
    TR(0x00a62); BP = BX; /* 0000:0a62 mov bp, bx */
    TR(0x00a64); PUSH(0x0a67); goto L00a8c; /* 0000:0a64 call 0xa8c */
L00a67:
    TR(0x00a67); goto L00a7b; /* 0000:0a67 jmp 0xa7b */
L00a6a:
    TR(0x00a6a); PUSH(0x0a6d); goto L00641; /* 0000:0a6a call 0x641 */
L00a6d:
    TR(0x00a6d); BP = BX; /* 0000:0a6d mov bp, bx */
    TR(0x00a6f); PUSH(0x0a72); goto L00a8c; /* 0000:0a6f call 0xa8c */
L00a72:
    TR(0x00a72); goto L00a7b; /* 0000:0a72 jmp 0xa7b */
L00a75:
    TR(0x00a75); PUSH(0x0a78); goto L00734; /* 0000:0a75 call 0x734 */
L00a78:
    TR(0x00a78); goto L00a7b; /* 0000:0a78 jmp 0xa7b */
L00a7b:
    TR(0x00a7b); { uint16_t a_ = BX, b_ = 0x17; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0a7b add bx, 0x17 */
    TR(0x00a7e); WW(DS_, 0x28f0, BX); /* 0000:0a7e mov word ptr [0x28f0], bx */
L00a82:
    TR(0x00a82); CF = 0; /* 0000:0a82 clc  */
    TR(0x00a83); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0a83 ret  */
L00a84:
    TR(0x00a84); SI = 0x1b5; /* 0000:0a84 mov si, 0x1b5 */
    TR(0x00a87); PUSH(0x0a8a); goto L00375; /* 0000:0a87 call 0x375 */
L00a8a:
    TR(0x00a8a); CF = 1; /* 0000:0a8a stc  */
    TR(0x00a8b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0a8b ret  */

/* ---- f_0000_0a8c */
L00a8c:
    TR(0x00a8c); { uint8_t a_ = RB(SS_, (uint16_t)(BP + 0x2)), b_ = 0x2; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0a8c test byte ptr [bp + 2], 2 */
    TR(0x00a90); if (!ZF) goto L00adb; /* 0000:0a90 jne 0xadb */
L00a92:
    TR(0x00a92); AX = RW(DS_, 0x28ee); /* 0000:0a92 mov ax, word ptr [0x28ee] */
    TR(0x00a95); AX -= 0xc; /* 0000:0a95 sub ax, 0xc */
    TR(0x00a98); /* 0000:0a98 cmp ax, word ptr [0x20] */
    TR(0x00a9c); if ((int16_t)AX >= (int16_t)RW(DS_, 0x20)) goto L00aa1; /* 0000:0a9c jge 0xaa1 */
    TR(0x00a9e); AX = RW(DS_, 0x20); /* 0000:0a9e mov ax, word ptr [0x20] */
L00aa1:
    TR(0x00aa1); WW(DS_, 0x28ee, AX); /* 0000:0aa1 mov word ptr [0x28ee], ax */
    TR(0x00aa4); /* 0000:0aa4 cmp word ptr [0x28f2], 0 */
    TR(0x00aa9); if (RW(DS_, 0x28f2) != 0x0) goto L00ab2; /* 0000:0aa9 jne 0xab2 */
L00aab:
    TR(0x00aab); WW(DS_, 0x28f2, BP); /* 0000:0aab mov word ptr [0x28f2], bp */
    TR(0x00aaf); goto L00ab9; /* 0000:0aaf jmp 0xab9 */
L00ab2:
    TR(0x00ab2); SI = RW(DS_, 0x28f4); /* 0000:0ab2 mov si, word ptr [0x28f4] */
    TR(0x00ab6); WW(DS_, (uint16_t)(SI + 0x15), BP); /* 0000:0ab6 mov word ptr [si + 0x15], bp */
L00ab9:
    TR(0x00ab9); WW(DS_, 0x28f4, BP); /* 0000:0ab9 mov word ptr [0x28f4], bp */
    TR(0x00abd); WW(SS_, (uint16_t)(BP + 0x15), 0x0); /* 0000:0abd mov word ptr [bp + 0x15], 0 */
    TR(0x00ac2); SI = 0xd4; /* 0000:0ac2 mov si, 0xd4 */
    TR(0x00ac5); PUSH(0x0ac8); goto L00375; /* 0000:0ac5 call 0x375 */
L00ac8:
    TR(0x00ac8); WW(SS_, (uint16_t)(BP + 0xf), 0x37); /* 0000:0ac8 mov word ptr [bp + 0xf], 0x37 */
    TR(0x00acd); WB(SS_, (uint16_t)(BP + 0x14), 0x7); /* 0000:0acd mov byte ptr [bp + 0x14], 7 */
    TR(0x00ad1); WB(SS_, (uint16_t)(BP + 0x2), (uint8_t)(RB(SS_, (uint16_t)(BP + 0x2)) | 0x2)); /* 0000:0ad1 or byte ptr [bp + 2], 2 */
    TR(0x00ad5); AX = RW(SS_, (uint16_t)(BP + 0xb)); /* 0000:0ad5 mov ax, word ptr [bp + 0xb] */
    TR(0x00ad8); PUSH(0x0adb); goto L008cb; /* 0000:0ad8 call 0x8cb */
L00adb:
    TR(0x00adb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0adb ret  */

/* ---- f_0000_0adc */
L00adc:
    TR(0x00adc); BX = RW(DS_, 0x28f2); /* 0000:0adc mov bx, word ptr [0x28f2] */
    TR(0x00ae0); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0ae0 or bx, bx */
    TR(0x00ae2); if (!ZF) goto L00ae5; /* 0000:0ae2 jne 0xae5 */
L00ae4:
    TR(0x00ae4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0ae4 ret  */
L00ae5:
    TR(0x00ae5); { uint16_t a_ = RW(DS_, (uint16_t)(BX + 0xf)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(BX + 0xf), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0ae5 dec word ptr [bx + 0xf] */
    TR(0x00ae8); if (!ZF && SF == OF) goto L00b60; /* 0000:0ae8 jg 0xb60 */
L00aea:
    TR(0x00aea); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x14)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, (uint16_t)(BX + 0x14), (uint8_t)r_);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0aea dec byte ptr [bx + 0x14] */
    TR(0x00aed); if (SF != OF) goto L00b22; /* 0000:0aed jl 0xb22 */
L00aef:
    TR(0x00aef); SI = RW(DS_, (uint16_t)(BX + 0x8)); /* 0000:0aef mov si, word ptr [bx + 8] */
    TR(0x00af2); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x14)), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0af2 cmp byte ptr [bx + 0x14], 4 */
    TR(0x00af6); if (!ZF && SF == OF) goto L00b02; /* 0000:0af6 jg 0xb02 */
L00af8:
    TR(0x00af8); if (SF != OF) goto L00aff; /* 0000:0af8 jl 0xaff */
L00afa:
    TR(0x00afa); WW(DS_, (uint16_t)(BX + 0x8), 0x105b); /* 0000:0afa mov word ptr [bx + 8], 0x105b */
L00aff:
    TR(0x00aff); PUSH(0x0b02); goto L00178; /* 0000:0aff call 0x178 */
L00b02:
    TR(0x00b02); WW(DS_, (uint16_t)(BX + 0xf), 0x37); /* 0000:0b02 mov word ptr [bx + 0xf], 0x37 */
    TR(0x00b07); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:0b07 mov di, word ptr [bx + 4] */
    TR(0x00b0a); /* 0000:0b0a test byte ptr [bx + 0x14], 1 */
    TR(0x00b0e); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x14)) & 0x1) != 0) goto L00b16; /* 0000:0b0e jne 0xb16 */
L00b10:
    TR(0x00b10); PUSH(0x0b13); goto L01137; /* 0000:0b10 call 0x1137 */
L00b13:
    TR(0x00b13); goto L00b60; /* 0000:0b13 jmp 0xb60 */
L00b16:
    TR(0x00b16); PUSH(0x0b19); goto L01152; /* 0000:0b16 call 0x1152 */
L00b19:
    TR(0x00b19); SI = 0xd4; /* 0000:0b19 mov si, 0xd4 */
    TR(0x00b1c); PUSH(0x0b1f); goto L00375; /* 0000:0b1c call 0x375 */
L00b1f:
    TR(0x00b1f); goto L00b60; /* 0000:0b1f jmp 0xb60 */
L00b22:
    TR(0x00b22); AX = 0; /* 0000:0b22 xor ax, ax */
    TR(0x00b24); /* 0000:0b24 cmp word ptr [bx + 0x15], ax */
    TR(0x00b27); if (RW(DS_, (uint16_t)(BX + 0x15)) == AX) goto L00b32; /* 0000:0b27 je 0xb32 */
    TR(0x00b29); { uint16_t t_ = RW(DS_, (uint16_t)(BX + 0x15)); WW(DS_, (uint16_t)(BX + 0x15), AX); AX = t_; } /* 0000:0b29 xchg word ptr [bx + 0x15], ax */
    TR(0x00b2c); WW(DS_, 0x28f2, AX); /* 0000:0b2c mov word ptr [0x28f2], ax */
    TR(0x00b2f); goto L00b38; /* 0000:0b2f jmp 0xb38 */
L00b32:
    TR(0x00b32); WW(DS_, 0x28f2, AX); /* 0000:0b32 mov word ptr [0x28f2], ax */
    TR(0x00b35); WW(DS_, 0x28f4, AX); /* 0000:0b35 mov word ptr [0x28f4], ax */
L00b38:
    TR(0x00b38); AL = 0x0; /* 0000:0b38 mov al, 0 */
    TR(0x00b3a); { uint8_t t_ = RB(DS_, (uint16_t)(BX + 0x2)); WB(DS_, (uint16_t)(BX + 0x2), AL); AL = t_; } /* 0000:0b3a xchg byte ptr [bx + 2], al */
    TR(0x00b3d); { uint8_t a_ = AL, b_ = 0x4; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:0b3d test al, 4 */
    TR(0x00b3f); if (ZF) goto L00b57; /* 0000:0b3f je 0xb57 */
L00b41:
    TR(0x00b41); BP = BX; /* 0000:0b41 mov bp, bx */
L00b43:
    TR(0x00b43); BP -= 0xcf; /* 0000:0b43 sub bp, 0xcf */
    TR(0x00b47); { uint16_t a_ = BP, b_ = 0x2ba; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 16) & 1); } /* 0000:0b47 cmp bp, 0x2ba */
    TR(0x00b4b); if (CF) goto L00b57; /* 0000:0b4b jb 0xb57 */
L00b4d:
    TR(0x00b4d); /* 0000:0b4d test byte ptr [bp + 2], 1 */
    TR(0x00b51); if ((uint8_t)(RB(SS_, (uint16_t)(BP + 0x2)) & 0x1) == 0) goto L00b43; /* 0000:0b51 je 0xb43 */
L00b53:
    TR(0x00b53); { uint8_t a_ = RB(SS_, (uint16_t)(BP + 0x2)), b_ = 0x4; unsigned r_ = (unsigned)(a_ | b_);   WB(SS_, (uint16_t)(BP + 0x2), (uint8_t)r_);   CF = 0; } /* 0000:0b53 or byte ptr [bp + 2], 4 */
L00b57:
    TR(0x00b57); { uint8_t a_ = RB(DS_, 0x28f6), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x28f6, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0b57 dec byte ptr [0x28f6] */
    TR(0x00b5b); if (!ZF) goto L00b60; /* 0000:0b5b jne 0xb60 */
    TR(0x00b5d); PUSH(0x0b60); goto L00326; /* 0000:0b5d call 0x326 */
L00b60:
    TR(0x00b60); BX = RW(DS_, (uint16_t)(BX + 0x15)); /* 0000:0b60 mov bx, word ptr [bx + 0x15] */
    TR(0x00b63); { uint16_t a_ = BX, b_ = BX; unsigned r_ = (unsigned)(a_ | b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0b63 or bx, bx */
    TR(0x00b65); if (ZF) goto L00b6a; /* 0000:0b65 je 0xb6a */
    TR(0x00b67); goto L00ae5; /* 0000:0b67 jmp 0xae5 */
L00b6a:
    TR(0x00b6a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0b6a ret  */

/* ---- f_0000_0b6b */
L00b6b:
    TR(0x00b6b); { uint16_t a_ = RW(DS_, 0x290a), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0b6b cmp word ptr [0x290a], 0 */
    TR(0x00b70); if (!ZF && SF == OF) goto L00bdb; /* 0000:0b70 jg 0xbdb */
L00b72:
    TR(0x00b72); PUSH(0x0b75); goto L00c51; /* 0000:0b72 call 0xc51 */
L00b75:
    TR(0x00b75); { uint8_t a_ = RB(DS_, 0x28ff), b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0b75 cmp byte ptr [0x28ff], 3 */
    TR(0x00b7a); if (SF == OF) goto L00bdb; /* 0000:0b7a jge 0xbdb */
L00b7c:
    TR(0x00b7c); AH = RB(DS_, 0x293); /* 0000:0b7c mov ah, byte ptr [0x293] */
    TR(0x00b80); AL = RB(DS_, (uint16_t)(BX + 0x7)); /* 0000:0b80 mov al, byte ptr [bx + 7] */
    TR(0x00b83); AL -= 0x19; /* 0000:0b83 sub al, 0x19 */
    TR(0x00b85); if ((int8_t)AL >= 0) goto L00b89; /* 0000:0b85 jns 0xb89 */
L00b87:
    TR(0x00b87); AL = 0x0; /* 0000:0b87 mov al, 0 */
L00b89:
    TR(0x00b89); { uint8_t a_ = AH, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0b89 cmp ah, al */
    TR(0x00b8b); if (SF != OF) goto L00bdb; /* 0000:0b8b jl 0xbdb */
L00b8d:
    TR(0x00b8d); AL = RB(DS_, (uint16_t)(BX + 0x7)); /* 0000:0b8d mov al, byte ptr [bx + 7] */
    TR(0x00b90); AL += 0x19; /* 0000:0b90 add al, 0x19 */
    TR(0x00b92); /* 0000:0b92 cmp al, 0x50 */
    TR(0x00b94); if ((int8_t)AL <= (int8_t)0x50) goto L00b98; /* 0000:0b94 jle 0xb98 */
L00b96:
    TR(0x00b96); AL = 0x50; /* 0000:0b96 mov al, 0x50 */
L00b98:
    TR(0x00b98); { uint8_t a_ = AH, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0b98 cmp ah, al */
    TR(0x00b9a); if (!ZF && SF == OF) goto L00bdb; /* 0000:0b9a jg 0xbdb */
L00b9c:
    TR(0x00b9c); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x6)), b_ = 0xa4; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0b9c cmp byte ptr [bx + 6], 0xa4 */
    TR(0x00ba0); if (!CF) goto L00bdb; /* 0000:0ba0 jae 0xbdb */
L00ba2:
    TR(0x00ba2); BP = 0x6c5; /* 0000:0ba2 mov bp, 0x6c5 */
    TR(0x00ba5); CX = 0x3; /* 0000:0ba5 mov cx, 3 */
L00ba8:
    TR(0x00ba8); /* 0000:0ba8 test byte ptr [bp + 2], 1 */
    TR(0x00bac); if ((uint8_t)(RB(SS_, (uint16_t)(BP + 0x2)) & 0x1) == 0) goto L00bb6; /* 0000:0bac je 0xbb6 */
L00bae:
    TR(0x00bae); { uint16_t a_ = BP, b_ = 0x17; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0bae add bp, 0x17 */
    TR(0x00bb1); if (--CX) goto L00ba8; /* 0000:0bb1 loop 0xba8 */
    TR(0x00bb3); goto L00bdb; /* 0000:0bb3 jmp 0xbdb */
L00bb6:
    TR(0x00bb6); AX = 0x0; /* 0000:0bb6 mov ax, 0 */
    TR(0x00bb9); DX = 0x5; /* 0000:0bb9 mov dx, 5 */
    TR(0x00bbc); PUSH(0x0bbf); goto L00eed; /* 0000:0bbc call 0xeed */
L00bbf:
    TR(0x00bbf); AX += RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:0bbf add ax, word ptr [bx + 4] */
    TR(0x00bc2); AX += 0x280; /* 0000:0bc2 add ax, 0x280 */
    TR(0x00bc5); DI = AX; /* 0000:0bc5 mov di, ax */
    TR(0x00bc7); { uint16_t t_ = BP; BP = BX; BX = t_; } /* 0000:0bc7 xchg bp, bx */
    TR(0x00bc9); PUSH(0x0bcc); goto L00f78; /* 0000:0bc9 call 0xf78 */
L00bcc:
    TR(0x00bcc); { uint16_t t_ = BP; BP = BX; BX = t_; } /* 0000:0bcc xchg bp, bx */
    TR(0x00bce); WW(SS_, (uint16_t)(BP + 0x8), 0xfd4); /* 0000:0bce mov word ptr [bp + 8], 0xfd4 */
    TR(0x00bd3); { uint8_t a_ = RB(SS_, (uint16_t)(BP + 0x2)), b_ = 0x1; unsigned r_ = (unsigned)(a_ | b_);   WB(SS_, (uint16_t)(BP + 0x2), (uint8_t)r_);   CF = 0; } /* 0000:0bd3 or byte ptr [bp + 2], 1 */
    TR(0x00bd7); { uint8_t a_ = RB(DS_, 0x28ff), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, 0x28ff, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:0bd7 inc byte ptr [0x28ff] */
L00bdb:
    TR(0x00bdb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0bdb ret  */

/* ---- f_0000_0bdc */
L00bdc:
    TR(0x00bdc); { uint16_t a_ = RW(DS_, 0x2908), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0bdc cmp word ptr [0x2908], 0 */
L00be1:
    TR(0x00be1); if (ZF || SF != OF) goto L00be4; /* 0000:0be1 jle 0xbe4 */
L00be3:
    TR(0x00be3); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0be3 ret  */
L00be4:
    TR(0x00be4); PUSH(0x0be7); goto L00cc3; /* 0000:0be4 call 0xcc3 */
L00be7:
    TR(0x00be7); AX = RW(DS_, 0x1a); /* 0000:0be7 mov ax, word ptr [0x1a] */
    TR(0x00bea); WW(DS_, 0x2908, AX); /* 0000:0bea mov word ptr [0x2908], ax */
    TR(0x00bed); CX = 0x3; /* 0000:0bed mov cx, 3 */
    TR(0x00bf0); BX = 0x6c5; /* 0000:0bf0 mov bx, 0x6c5 */
L00bf3:
    TR(0x00bf3); /* 0000:0bf3 test byte ptr [bx + 2], 1 */
    TR(0x00bf7); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) & 0x1) == 0) goto L00c37; /* 0000:0bf7 je 0xc37 */
L00bf9:
    TR(0x00bf9); PUSH(CX); /* 0000:0bf9 push cx */
    TR(0x00bfa); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x6)), b_ = 0xc1; unsigned r_ = (unsigned)a_ - b_;   CF = ((r_ >> 8) & 1); } /* 0000:0bfa cmp byte ptr [bx + 6], 0xc1 */
    TR(0x00bfe); if (!CF) goto L00c31; /* 0000:0bfe jae 0xc31 */
L00c00:
    TR(0x00c00); DI = RW(DS_, (uint16_t)(BX + 0x4)); /* 0000:0c00 mov di, word ptr [bx + 4] */
    TR(0x00c03); PUSH(0x0c06); goto L0017d; /* 0000:0c03 call 0x17d */
L00c06:
    TR(0x00c06); WB(DS_, (uint16_t)(BX + 0x6), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x6)) + 1)); /* 0000:0c06 inc byte ptr [bx + 6] */
    TR(0x00c09); PUSH(0x0c0c); goto L010b5; /* 0000:0c09 call 0x10b5 */
L00c0c:
    TR(0x00c0c); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:0c0c mov word ptr [bx + 4], di */
    TR(0x00c0f); if (ZF) goto L00c36; /* 0000:0c0f je 0xc36 */
L00c11:
    TR(0x00c11); PUSH(0x0c14); goto L00152; /* 0000:0c11 call 0x152 */
L00c14:
    TR(0x00c14); PUSH(0x0c17); goto L00f54; /* 0000:0c14 call 0xf54 */
L00c25:
    TR(0x00c25); PUSH(0x0c28); goto L004e3; /* 0000:0c25 call 0x4e3 */
L00c28:
    TR(0x00c28); goto L00c31; /* 0000:0c28 jmp 0xc31 */
L00c2b:
    TR(0x00c2b); PUSH(0x0c2e); goto L00641; /* 0000:0c2b call 0x641 */
L00c2e:
    TR(0x00c2e); goto L00c31; /* 0000:0c2e jmp 0xc31 */
L00c31:
    TR(0x00c31); BP = BX; /* 0000:0c31 mov bp, bx */
    TR(0x00c33); PUSH(0x0c36); goto L00c5e; /* 0000:0c33 call 0xc5e */
L00c36:
    TR(0x00c36); CX = POP(); /* 0000:0c36 pop cx */
L00c37:
    TR(0x00c37); { uint16_t a_ = BX, b_ = 0x17; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0c37 add bx, 0x17 */
    TR(0x00c3a); if (--CX) goto L00bf3; /* 0000:0c3a loop 0xbf3 */
L00c3c:
    TR(0x00c3c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0c3c ret  */

/* ---- f_0000_0c3d */
L00c3d:
    TR(0x00c3d); CX = 0x3; /* 0000:0c3d mov cx, 3 */
    TR(0x00c40); BX = 0x6c5; /* 0000:0c40 mov bx, 0x6c5 */
L00c43:
    TR(0x00c43); WB(DS_, (uint16_t)(BX + 0x2), 0x0); /* 0000:0c43 mov byte ptr [bx + 2], 0 */
    TR(0x00c47); BX += 0x17; /* 0000:0c47 add bx, 0x17 */
    TR(0x00c4a); if (--CX) goto L00c43; /* 0000:0c4a loop 0xc43 */
L00c4c:
    TR(0x00c4c); WB(DS_, 0x28ff, 0x0); /* 0000:0c4c mov byte ptr [0x28ff], 0 */

/* ---- f_0000_0c51 */
L00c51:
    TR(0x00c51); PUSH(0x0c54); goto L00ed0; /* 0000:0c51 call 0xed0 */
L00c54:
    TR(0x00c54); DX = RW(DS_, 0x1c); /* 0000:0c54 mov dx, word ptr [0x1c] */
    TR(0x00c58); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0c58 and ax, dx */
    TR(0x00c5a); WW(DS_, 0x290a, AX); /* 0000:0c5a mov word ptr [0x290a], ax */
    TR(0x00c5d); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0c5d ret  */

/* ---- f_0000_0c5e */
L00c5e:
    TR(0x00c5e); PUSH(SI); /* 0000:0c5e push si */
    TR(0x00c5f); PUSH(DI); /* 0000:0c5f push di */
    TR(0x00c60); WB(SS_, (uint16_t)(BP + 0x2), 0x0); /* 0000:0c60 mov byte ptr [bp + 2], 0 */
    TR(0x00c64); WB(DS_, 0x28ff, (uint8_t)(RB(DS_, 0x28ff) - 1)); /* 0000:0c64 dec byte ptr [0x28ff] */
    TR(0x00c68); SI = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:0c68 mov si, word ptr [bp + 8] */
    TR(0x00c6b); DI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:0c6b mov di, word ptr [bp + 4] */
    TR(0x00c6e); PUSH(0x0c71); goto L01137; /* 0000:0c6e call 0x1137 */
L00c71:
    TR(0x00c71); DI = POP(); /* 0000:0c71 pop di */
    TR(0x00c72); SI = POP(); /* 0000:0c72 pop si */
    TR(0x00c73); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0c73 ret  */

/* ---- f_0000_0c74 */
L00c74:
    TR(0x00c74); WB(DS_, 0x7, 0x0); /* 0000:0c74 mov byte ptr [7], 0 */
    TR(0x00c79); CX = 0x0; /* 0000:0c79 mov cx, 0 */
L00c7c:
    TR(0x00c7c); PUSH(0x0c7f); goto L00f6b; /* 0000:0c7c call 0xf6b */
L00c7f:
    TR(0x00c7f); if (!ZF) goto L00c91; /* 0000:0c7f jne 0xc91 */
L00c81:
    TR(0x00c81); sc_delay(600); AL = 0x14; /* 0000:0c81 mov al, 0x14 */
L00c83:
    TR(0x00c83); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0c83 dec al */
    TR(0x00c85); if (!ZF) goto L00c83; /* 0000:0c85 jne 0xc83 */
L00c87:
    TR(0x00c87); if (--CX) goto L00c7c; /* 0000:0c87 loop 0xc7c */
    TR(0x00c89); WB(DS_, 0x7, 0x1); /* 0000:0c89 mov byte ptr [7], 1 */
    TR(0x00c8e); goto L00cbf; /* 0000:0c8e jmp 0xcbf */
L00c91:
    TR(0x00c91); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0c91 cmp al, 3 */
    TR(0x00c93); if (ZF) goto L00cc1; /* 0000:0c93 je 0xcc1 */
L00c95:
    TR(0x00c95); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0c95 cmp al, 0xd */
    TR(0x00c97); if (ZF) goto L00cbf; /* 0000:0c97 je 0xcbf */
L00c99:
    TR(0x00c99); { uint8_t a_ = AL, b_ = 0x31; unsigned r_ = (unsigned)a_ - b_;   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0c99 cmp al, 0x31 */
    TR(0x00c9b); if (CF) goto L00c74; /* 0000:0c9b jb 0xc74 */
L00c9d:
    TR(0x00c9d); { uint8_t a_ = AL, b_ = 0x35; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0c9d cmp al, 0x35 */
    TR(0x00c9f); if (!CF && !ZF) goto L00c74; /* 0000:0c9f ja 0xc74 */
L00ca1:
    TR(0x00ca1); AL &= 0xf; /* 0000:0ca1 and al, 0xf */
    TR(0x00ca3); WB(DS_, 0x15, AL); /* 0000:0ca3 mov byte ptr [0x15], al */
    TR(0x00ca6); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1); } /* 0000:0ca6 dec al */
    TR(0x00ca8); CX = 0xc; /* 0000:0ca8 mov cx, 0xc */
    TR(0x00cab); AX = (uint16_t)(AL * CL); CF = OF = (AH != 0); /* 0000:0cab mul cl */
    TR(0x00cad); SI = AX; /* 0000:0cad mov si, ax */
    TR(0x00caf); SI = (uint16_t)(SI + 0x22); /* 0000:0caf lea si, [si + 0x22] */
    TR(0x00cb3); PUSH(ES_); /* 0000:0cb3 push es */
    TR(0x00cb4); AX = DS_; /* 0000:0cb4 mov ax, ds */
    TR(0x00cb6); ES_ = AX; /* 0000:0cb6 mov es, ax */
    TR(0x00cb8); DI = 0x16; /* 0000:0cb8 mov di, 0x16 */
    TR(0x00cbb); DF = 0; /* 0000:0cbb cld  */
L00cbc:
    TR(0x00cbc); REP_MOVSB(DS_); /* 0000:0cbc rep movsb byte ptr es:[di], byte ptr [si] */
L00cbe:
    TR(0x00cbe); ES_ = POP(); /* 0000:0cbe pop es */
L00cbf:
    TR(0x00cbf); CF = 0; /* 0000:0cbf clc  */
    TR(0x00cc0); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0cc0 ret  */
L00cc1:
    TR(0x00cc1); CF = 1; /* 0000:0cc1 stc  */
    TR(0x00cc2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0cc2 ret  */

/* ---- f_0000_0cc3 */
L00cc3:
    TR(0x00cc3); { uint8_t a_ = RB(DS_, 0x7), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0cc3 cmp byte ptr [7], 0 */
    TR(0x00cc8); if (!ZF) goto L00ccb; /* 0000:0cc8 jne 0xccb */
L00cca:
    TR(0x00cca); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0cca ret  */
L00ccb:
    TR(0x00ccb); WB(DS_, 0x7, 0x1); /* 0000:0ccb mov byte ptr [7], 1 */
    TR(0x00cd0); AL = 0; /* 0000:0cd0 xor al, al */
    TR(0x00cd2); /* 0000:0cd2 cmp word ptr [0x28fd], 0 */
    TR(0x00cd7); if (RW(DS_, 0x28fd) == 0x0) goto L00d4e; /* 0000:0cd7 je 0xd4e */
    TR(0x00cd9); BX = 0x28dc; /* 0000:0cd9 mov bx, 0x28dc */
    TR(0x00cdc); AX = RW(DS_, BX); /* 0000:0cdc mov ax, word ptr [bx] */
    TR(0x00cde); AX |= AX; /* 0000:0cde or ax, ax */
    TR(0x00ce0); if ((uint16_t)AX != 0) goto L00d03; /* 0000:0ce0 jne 0xd03 */
    TR(0x00ce2); CX = 0x53; /* 0000:0ce2 mov cx, 0x53 */
    TR(0x00ce5); DI = 0x5a4; /* 0000:0ce5 mov di, 0x5a4 */
    TR(0x00ce8); AX = 0; /* 0000:0ce8 xor ax, ax */
L00cea:
    TR(0x00cea); { uint16_t a_ = AX, b_ = RW(ES_, DI); unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0cea or ax, word ptr es:[di] */
    TR(0x00ced); if (!ZF) goto L00cfa; /* 0000:0ced jne 0xcfa */
    TR(0x00cef); { uint16_t a_ = DI, b_ = 0x50; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0cef add di, 0x50 */
    TR(0x00cf2); if (--CX) goto L00cea; /* 0000:0cf2 loop 0xcea */
    TR(0x00cf4); AL = 0x1; /* 0000:0cf4 mov al, 1 */
    TR(0x00cf6); AH = 0x0; /* 0000:0cf6 mov ah, 0 */
    TR(0x00cf8); goto L00cfe; /* 0000:0cf8 jmp 0xcfe */
L00cfa:
    TR(0x00cfa); AL = 0x2; /* 0000:0cfa mov al, 2 */
    TR(0x00cfc); AH = 0x4a; /* 0000:0cfc mov ah, 0x4a */
L00cfe:
    TR(0x00cfe); WW(DS_, BX, AX); /* 0000:0cfe mov word ptr [bx], ax */
    TR(0x00d00); goto L00e32; /* 0000:0d00 jmp 0xe32 */
L00d03:
    TR(0x00d03); { uint8_t a_ = RB(DS_, 0x293), b_ = AH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0d03 cmp byte ptr [0x293], ah */
    TR(0x00d07); if (!ZF) goto L00d4b; /* 0000:0d07 jne 0xd4b */
    TR(0x00d09); AL = 0x8; /* 0000:0d09 mov al, 8 */
    TR(0x00d0b); { uint8_t a_ = RB(DS_, 0x292), b_ = 0xb7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0d0b cmp byte ptr [0x292], 0xb7 */
    TR(0x00d10); if (!ZF) goto L00d4b; /* 0000:0d10 jne 0xd4b */
    TR(0x00d12); AX = RW(DS_, BX); /* 0000:0d12 mov ax, word ptr [bx] */
    TR(0x00d14); DL = AL; /* 0000:0d14 mov dl, al */
    TR(0x00d16); AL ^= 0x13; /* 0000:0d16 xor al, 0x13 */
    TR(0x00d18); WW(DS_, BX, 0x0); /* 0000:0d18 mov word ptr [bx], 0 */
    TR(0x00d1c); BX = 0x2ba; /* 0000:0d1c mov bx, 0x2ba */
    TR(0x00d1f); CX = BX; /* 0000:0d1f mov cx, bx */
    TR(0x00d21); DI = 0x17; /* 0000:0d21 mov di, 0x17 */
    TR(0x00d24); { uint8_t a_ = DL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0d24 test dl, 1 */
    TR(0x00d27); if (!ZF) goto L00d33; /* 0000:0d27 jne 0xd33 */
    TR(0x00d29); BX += 0xb8; /* 0000:0d29 add bx, 0xb8 */
    TR(0x00d2d); CX += 0x3f4; /* 0000:0d2d add cx, 0x3f4 */
    TR(0x00d31); { uint16_t a_ = DI, b_ = 1; unsigned r_ = 0u - a_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (a_ != 0);   OF = (a_ == 0x8000); } /* 0000:0d31 neg di */
L00d33:
    TR(0x00d33); WW(DS_, 0x28de, BX); /* 0000:0d33 mov word ptr [0x28de], bx */
    TR(0x00d37); WW(DS_, 0x28e2, CX); /* 0000:0d37 mov word ptr [0x28e2], cx */
    TR(0x00d3b); WW(DS_, 0x28e0, DI); /* 0000:0d3b mov word ptr [0x28e0], di */
    TR(0x00d3f); DL = RB(DS_, (uint16_t)(BX + 0x7)); /* 0000:0d3f mov dl, byte ptr [bx + 7] */
    TR(0x00d42); WB(DS_, 0x28db, DL); /* 0000:0d42 mov byte ptr [0x28db], dl */
    TR(0x00d46); WB(DS_, 0x28da, 0x1); /* 0000:0d46 mov byte ptr [0x28da], 1 */
L00d4b:
    TR(0x00d4b); goto L00e32; /* 0000:0d4b jmp 0xe32 */
L00d4e:
    TR(0x00d4e); AH = RB(DS_, 0x28db); /* 0000:0d4e mov ah, byte ptr [0x28db] */
    TR(0x00d52); DH = RB(DS_, 0x293); /* 0000:0d52 mov dh, byte ptr [0x293] */
    TR(0x00d56); /* 0000:0d56 cmp ah, dh */
    TR(0x00d58); if (AH != DH) goto L00dcb; /* 0000:0d58 jne 0xdcb */
    TR(0x00d5a); BX = 0x6c5; /* 0000:0d5a mov bx, 0x6c5 */
    TR(0x00d5d); CX = 0x3; /* 0000:0d5d mov cx, 3 */
L00d60:
    TR(0x00d60); /* 0000:0d60 test byte ptr [bx + 2], 1 */
    TR(0x00d64); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) & 0x1) == 0) goto L00d79; /* 0000:0d64 je 0xd79 */
    TR(0x00d66); /* 0000:0d66 cmp byte ptr [bx + 6], 0xac */
    TR(0x00d6a); if (RB(DS_, (uint16_t)(BX + 0x6)) < 0xac) goto L00d79; /* 0000:0d6a jb 0xd79 */
    TR(0x00d6c); AL = RB(DS_, (uint16_t)(BX + 0x7)); /* 0000:0d6c mov al, byte ptr [bx + 7] */
    TR(0x00d6f); AL++; /* 0000:0d6f inc al */
    TR(0x00d71); AL -= DH; /* 0000:0d71 sub al, dh */
    TR(0x00d73); if ((int8_t)AL < 0) goto L00d79; /* 0000:0d73 js 0xd79 */
    TR(0x00d75); /* 0000:0d75 cmp al, 7 */
    TR(0x00d77); if ((int8_t)AL < (int8_t)0x7) goto L00d80; /* 0000:0d77 jl 0xd80 */
L00d79:
    TR(0x00d79); BX += 0x17; /* 0000:0d79 add bx, 0x17 */
    TR(0x00d7c); if (--CX) goto L00d60; /* 0000:0d7c loop 0xd60 */
    TR(0x00d7e); goto L00d9d; /* 0000:0d7e jmp 0xd9d */
L00d80:
    TR(0x00d80); WB(DS_, 0x28da, 0x0); /* 0000:0d80 mov byte ptr [0x28da], 0 */
    TR(0x00d85); AH = DH; /* 0000:0d85 mov ah, dh */
    TR(0x00d87); AH -= 0x3; /* 0000:0d87 sub ah, 3 */
    TR(0x00d8a); if ((int8_t)AH < 0) goto L00d90; /* 0000:0d8a js 0xd90 */
    TR(0x00d8c); /* 0000:0d8c cmp al, 3 */
    TR(0x00d8e); if ((int8_t)AL >= (int8_t)0x3) goto L00d9a; /* 0000:0d8e jge 0xd9a */
L00d90:
    TR(0x00d90); AH += 0x6; /* 0000:0d90 add ah, 6 */
    TR(0x00d93); /* 0000:0d93 cmp ah, 0x4b */
    TR(0x00d96); if ((int8_t)AH < (int8_t)0x4b) goto L00e12; /* 0000:0d96 jl 0xe12 */
    TR(0x00d98); AH = 0x48; /* 0000:0d98 mov ah, 0x48 */
L00d9a:
    TR(0x00d9a); goto L00e12; /* 0000:0d9a jmp 0xe12 */
L00d9d:
    TR(0x00d9d); /* 0000:0d9d test byte ptr [0x2a5], 1 */
    TR(0x00da2); if ((uint8_t)(RB(DS_, 0x2a5) & 0x1) != 0) goto L00e10; /* 0000:0da2 jne 0xe10 */
    TR(0x00da4); /* 0000:0da4 cmp word ptr [0x28f2], 0 */
    TR(0x00da9); if (RW(DS_, 0x28f2) == 0x0) goto L00dc6; /* 0000:0da9 je 0xdc6 */
    TR(0x00dab); /* 0000:0dab cmp byte ptr [0x28f6], 0xf */
    TR(0x00db0); if (RB(DS_, 0x28f6) != 0xf) goto L00e10; /* 0000:0db0 jne 0xe10 */
    TR(0x00db2); WW(DS_, 0x28e0, 0xffe9); /* 0000:0db2 mov word ptr [0x28e0], 0xffe9 */
    TR(0x00db8); BX = 0x6ae; /* 0000:0db8 mov bx, 0x6ae */
    TR(0x00dbb); WW(DS_, 0x28e2, BX); /* 0000:0dbb mov word ptr [0x28e2], bx */
    TR(0x00dbf); WW(DS_, 0x28de, BX); /* 0000:0dbf mov word ptr [0x28de], bx */
    TR(0x00dc3); goto L00e10; /* 0000:0dc3 jmp 0xe10 */
L00dc6:
    TR(0x00dc6); WB(DS_, 0x28da, 0x1); /* 0000:0dc6 mov byte ptr [0x28da], 1 */
L00dcb:
    TR(0x00dcb); /* 0000:0dcb cmp byte ptr [0x28da], 0 */
    TR(0x00dd0); if (RB(DS_, 0x28da) == 0x0) goto L00df0; /* 0000:0dd0 je 0xdf0 */
    TR(0x00dd2); BX = RW(DS_, 0x28de); /* 0000:0dd2 mov bx, word ptr [0x28de] */
L00dd6:
    TR(0x00dd6); /* 0000:0dd6 test byte ptr [bx + 2], 1 */
    TR(0x00dda); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x2)) & 0x1) != 0) goto L00de9; /* 0000:0dda jne 0xde9 */
    TR(0x00ddc); BX += RW(DS_, 0x28e0); /* 0000:0ddc add bx, word ptr [0x28e0] */
    TR(0x00de0); /* 0000:0de0 cmp byte ptr [bx], 3 */
    TR(0x00de3); if (RB(DS_, BX) == 0x3) goto L00dd6; /* 0000:0de3 je 0xdd6 */
    TR(0x00de5); BX = RW(DS_, 0x28e2); /* 0000:0de5 mov bx, word ptr [0x28e2] */
L00de9:
    TR(0x00de9); WW(DS_, 0x28de, BX); /* 0000:0de9 mov word ptr [0x28de], bx */
    TR(0x00ded); AH = RB(DS_, (uint16_t)(BX + 0x7)); /* 0000:0ded mov ah, byte ptr [bx + 7] */
L00df0:
    TR(0x00df0); DI = RW(DS_, 0x290); /* 0000:0df0 mov di, word ptr [0x290] */
    TR(0x00df4); /* 0000:0df4 cmp ah, dh */
    TR(0x00df6); if ((int8_t)(AH - DH) >= 0) goto L00dfc; /* 0000:0df6 jns 0xdfc */
    TR(0x00df8); DI -= 0xf7; /* 0000:0df8 sub di, 0xf7 */
L00dfc:
    TR(0x00dfc); DI += 0x6; /* 0000:0dfc add di, 6 */
    TR(0x00dff); CX = 0xb; /* 0000:0dff mov cx, 0xb */
    TR(0x00e02); AL = 0; /* 0000:0e02 xor al, al */
L00e04:
    TR(0x00e04); AL |= RB(ES_, DI); /* 0000:0e04 or al, byte ptr es:[di] */
    TR(0x00e07); DI += 0x50; /* 0000:0e07 add di, 0x50 */
    TR(0x00e0a); if (--CX) goto L00e04; /* 0000:0e0a loop 0xe04 */
    TR(0x00e0c); AL |= AL; /* 0000:0e0c or al, al */
    TR(0x00e0e); if ((uint8_t)AL == 0) goto L00e12; /* 0000:0e0e je 0xe12 */
L00e10:
    TR(0x00e10); AH = DH; /* 0000:0e10 mov ah, dh */
L00e12:
    TR(0x00e12); WB(DS_, 0x28db, AH); /* 0000:0e12 mov byte ptr [0x28db], ah */
    TR(0x00e16); { uint8_t a_ = AH, b_ = DH; unsigned r_ = (unsigned)a_ - b_;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1); } /* 0000:0e16 sub ah, dh */
    TR(0x00e18); AL = AH; /* 0000:0e18 mov al, ah */
    TR(0x00e1a); if (ZF) goto L00e24; /* 0000:0e1a je 0xe24 */
    TR(0x00e1c); AL = 0x2; /* 0000:0e1c mov al, 2 */
    TR(0x00e1e); if (!SF) goto L00e24; /* 0000:0e1e jns 0xe24 */
    TR(0x00e20); AL = 0x1; /* 0000:0e20 mov al, 1 */
    TR(0x00e22); AH = (uint8_t)(0u - AH); /* 0000:0e22 neg ah */
L00e24:
    TR(0x00e24); { uint8_t a_ = RB(DS_, 0x2a5), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0e24 test byte ptr [0x2a5], 1 */
    TR(0x00e29); if (!ZF) goto L00e32; /* 0000:0e29 jne 0xe32 */
    TR(0x00e2b); { uint8_t a_ = AH, b_ = 0xfc; unsigned r_ = (unsigned)(a_ & b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0e2b and ah, 0xfc */
    TR(0x00e2e); if (!ZF) goto L00e32; /* 0000:0e2e jne 0xe32 */
    TR(0x00e30); { uint8_t a_ = AL, b_ = 0x10; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0e30 or al, 0x10 */
L00e32:
    TR(0x00e32); WB(DS_, 0x28d1, AL); /* 0000:0e32 mov byte ptr [0x28d1], al */
    TR(0x00e35); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0e35 ret  */

/* ---- f_0000_0e36 */
L00e36:
    TR(0x00e36); PUSH(BX); /* 0000:0e36 push bx */
    TR(0x00e37); PUSH(DX); /* 0000:0e37 push dx */
    TR(0x00e38); PUSH(CX); /* 0000:0e38 push cx */
    TR(0x00e39); BH = 0x0; /* 0000:0e39 mov bh, 0 */
    TR(0x00e3b); AH = 0x2; /* 0000:0e3b mov ah, 2 */
    TR(0x00e3d); do_int(0x10); /* 0000:0e3d int 0x10 */
L00e3f:
    TR(0x00e3f); AL = 0x20; /* 0000:0e3f mov al, 0x20 */
    TR(0x00e41); BX = 0x3; /* 0000:0e41 mov bx, 3 */
    TR(0x00e44); AH = 0xe; /* 0000:0e44 mov ah, 0xe */
    TR(0x00e46); do_int(0x10); /* 0000:0e46 int 0x10 */
    TR(0x00e48); if (--CX) goto L00e3f; /* 0000:0e48 loop 0xe3f */
    TR(0x00e4a); CX = POP(); /* 0000:0e4a pop cx */
    TR(0x00e4b); DX = POP(); /* 0000:0e4b pop dx */
    TR(0x00e4c); BH = 0x0; /* 0000:0e4c mov bh, 0 */
    TR(0x00e4e); AH = 0x2; /* 0000:0e4e mov ah, 2 */
    TR(0x00e50); do_int(0x10); /* 0000:0e50 int 0x10 */
    TR(0x00e52); BX = 0x8; /* 0000:0e52 mov bx, 8 */
L00e55:
    TR(0x00e55); AL = RB(DS_, BX); /* 0000:0e55 mov al, byte ptr [bx] */
    TR(0x00e57); WB(DS_, SI, AL); /* 0000:0e57 mov byte ptr [si], al */
    TR(0x00e59); PUSH(BX); /* 0000:0e59 push bx */
    TR(0x00e5a); PUSH(SI); /* 0000:0e5a push si */
    TR(0x00e5b); BX = 0x3; /* 0000:0e5b mov bx, 3 */
    TR(0x00e5e); AH = 0xe; /* 0000:0e5e mov ah, 0xe */
    TR(0x00e60); do_int(0x10); /* 0000:0e60 int 0x10 */
    TR(0x00e62); SI = DI; /* 0000:0e62 mov si, di */
    TR(0x00e64); PUSH(0x0e67); goto L00398; /* 0000:0e64 call 0x398 */
L00e67:
    TR(0x00e67); sc_delay(2949120); AX = 0x0; /* 0000:0e67 mov ax, 0 */
L00e6a:
    TR(0x00e6a); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0e6a dec ax */
    TR(0x00e6b); PUSH(AX); /* 0000:0e6b push ax */
    TR(0x00e6c); AX = POP(); /* 0000:0e6c pop ax */
    TR(0x00e6d); if (!ZF) goto L00e6a; /* 0000:0e6d jne 0xe6a */
    TR(0x00e6f); SI = POP(); /* 0000:0e6f pop si */
    TR(0x00e70); BX = POP(); /* 0000:0e70 pop bx */
    TR(0x00e71); SI++; /* 0000:0e71 inc si */
    TR(0x00e72); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0e72 inc bx */
    TR(0x00e73); if (--CX) goto L00e55; /* 0000:0e73 loop 0xe55 */
    TR(0x00e75); BX = POP(); /* 0000:0e75 pop bx */
    TR(0x00e76); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0e76 ret  */

/* ---- f_0000_0e77 */
L00e77:
    TR(0x00e77); { uint8_t a_ = RB(DS_, 0x14), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0e77 cmp byte ptr [0x14], 0 */
    TR(0x00e7c); if (ZF) goto L00e91; /* 0000:0e7c je 0xe91 */
L00e7e:
    TR(0x00e7e); AH = 0xb; /* 0000:0e7e mov ah, 0xb */
    TR(0x00e80); BH = 0x0; /* 0000:0e80 mov bh, 0 */
    TR(0x00e82); BL &= 0xf; /* 0000:0e82 and bl, 0xf */
    TR(0x00e85); PUSH(DX); /* 0000:0e85 push dx */
    TR(0x00e86); DX = 0x3da; /* 0000:0e86 mov dx, 0x3da */
L00e89:
    TR(0x00e89); AL = io_in(DX); /* 0000:0e89 in al, dx */
    TR(0x00e8a); { uint8_t a_ = AL, b_ = 0x8; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0e8a test al, 8 */
    TR(0x00e8c); if (ZF) goto L00e89; /* 0000:0e8c je 0xe89 */
L00e8e:
    TR(0x00e8e); do_int(0x10); /* 0000:0e8e int 0x10 */
L00e90:
    TR(0x00e90); DX = POP(); /* 0000:0e90 pop dx */
L00e91:
    TR(0x00e91); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0e91 ret  */

/* ---- f_0000_0e92 */
L00e92:
    TR(0x00e92); { uint8_t a_ = RB(DS_, 0x14), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0e92 cmp byte ptr [0x14], 0 */
    TR(0x00e97); if (ZF) goto L00ea2; /* 0000:0e97 je 0xea2 */
L00e99:
    TR(0x00e99); AH = 0xb; /* 0000:0e99 mov ah, 0xb */
    TR(0x00e9b); { uint8_t a_ = BL, b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   BL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = 0;   OF = 0; } /* 0000:0e9b and bl, 1 */
    TR(0x00e9e); BH = 0x1; /* 0000:0e9e mov bh, 1 */
    TR(0x00ea0); do_int(0x10); /* 0000:0ea0 int 0x10 */
L00ea2:
    TR(0x00ea2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0ea2 ret  */

/* ---- f_0000_0ea3 */
L00ea3:
    TR(0x00ea3); BL = AL; /* 0000:0ea3 mov bl, al */
    TR(0x00ea5); BL &= 0x1; /* 0000:0ea5 and bl, 1 */
    TR(0x00ea8); PUSH(BX); /* 0000:0ea8 push bx */
    TR(0x00ea9); PUSH(0x0eac); goto L00e77; /* 0000:0ea9 call 0xe77 */
L00eac:
    TR(0x00eac); BX = POP(); /* 0000:0eac pop bx */
    TR(0x00ead); BL ^= 0x1; /* 0000:0ead xor bl, 1 */
    TR(0x00eb0); PUSH(0x0eb3); goto L00e92; /* 0000:0eb0 call 0xe92 */
L00eb3:
    TR(0x00eb3); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0eb3 ret  */

/* ---- f_0000_0eb4 */
L00eb4:
    TR(0x00eb4); CF = 1; /* 0000:0eb4 stc  */
L00eb5:
    TR(0x00eb5); PUSH(GETFLAGS()); /* 0000:0eb5 pushf  */
    TR(0x00eb6); PUSH(CX); /* 0000:0eb6 push cx */
    TR(0x00eb7); PUSH(SI); /* 0000:0eb7 push si */
    TR(0x00eb8); PUSH(DI); /* 0000:0eb8 push di */
    TR(0x00eb9); PUSH(0x0ebc); goto L00ff2; /* 0000:0eb9 call 0xff2 */
L00ebc:
    TR(0x00ebc); SI = POP(); /* 0000:0ebc pop si */
    TR(0x00ebd); PUSH(SI); /* 0000:0ebd push si */
    TR(0x00ebe); PUSH(0x0ec1); goto L00398; /* 0000:0ebe call 0x398 */
L00ec1:
    TR(0x00ec1); DI = POP(); /* 0000:0ec1 pop di */
    TR(0x00ec2); SI = POP(); /* 0000:0ec2 pop si */
    TR(0x00ec3); CX = POP(); /* 0000:0ec3 pop cx */
    TR(0x00ec4); SETFLAGS(POP()); /* 0000:0ec4 popf  */
L00ec5:
    TR(0x00ec5); CF = !CF; /* 0000:0ec5 cmc  */
    TR(0x00ec6); if (--CX) goto L00eb5; /* 0000:0ec6 loop 0xeb5 */
L00ec8:
    TR(0x00ec8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0ec8 ret  */

/* ---- f_0000_0ed0 */
L00ed0:
    TR(0x00ed0); AX = RW(DS_, 0x1); /* 0000:0ed0 mov ax, word ptr [1] */
    TR(0x00ed3); AX <<= 1; /* 0000:0ed3 shl ax, 1 */
    TR(0x00ed5); AX <<= 1; /* 0000:0ed5 shl ax, 1 */
    TR(0x00ed7); { uint16_t a_ = AX, b_ = RW(DS_, 0x1); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0ed7 add ax, word ptr [1] */
    TR(0x00edb); { uint8_t t_ = AH; AH = AL; AL = t_; } /* 0000:0edb xchg ah, al */
    TR(0x00edd); if (!ZF) goto L00ee9; /* 0000:0edd jne 0xee9 */
    TR(0x00edf); AX = RW(DS_, 0x5); /* 0000:0edf mov ax, word ptr [5] */
    TR(0x00ee2); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0ee2 inc ax */
    TR(0x00ee3); WW(DS_, 0x5, AX); /* 0000:0ee3 mov word ptr [5], ax */
    TR(0x00ee6); WW(DS_, 0x3, AX); /* 0000:0ee6 mov word ptr [3], ax */
L00ee9:
    TR(0x00ee9); WW(DS_, 0x1, AX); /* 0000:0ee9 mov word ptr [1], ax */
    TR(0x00eec); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0eec ret  */

/* ---- f_0000_0eed */
L00eed:
    TR(0x00eed); PUSH(CX); /* 0000:0eed push cx */
    TR(0x00eee); PUSH(AX); /* 0000:0eee push ax */
    TR(0x00eef); DX -= AX; /* 0000:0eef sub dx, ax */
    TR(0x00ef1); DX++; /* 0000:0ef1 inc dx */
    TR(0x00ef2); PUSH(0x0ef5); goto L00ed0; /* 0000:0ef2 call 0xed0 */
L00ef5:
    TR(0x00ef5); CX = DX; /* 0000:0ef5 mov cx, dx */
    TR(0x00ef7); DX = 0; /* 0000:0ef7 xor dx, dx */
    TR(0x00ef9); { uint16_t d_ = CX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) sc_fault(0x00ef9, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 0000:0ef9 div cx */
    TR(0x00efb); AX = POP(); /* 0000:0efb pop ax */
    TR(0x00efc); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0efc add ax, dx */
    TR(0x00efe); CX = POP(); /* 0000:0efe pop cx */
    TR(0x00eff); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0eff ret  */

/* ---- f_0000_0f00 */
L00f00:
    TR(0x00f00); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:0f00 mov dx, word ptr [bp + 6] */
    TR(0x00f03); { uint8_t a_ = DH, b_ = AH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f03 cmp dh, ah */
    TR(0x00f05); if (!CF && !ZF) goto L00f20; /* 0000:0f05 ja 0xf20 */
L00f07:
    TR(0x00f07); { uint8_t a_ = DL, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f07 cmp dl, al */
    TR(0x00f09); if (!CF && !ZF) goto L00f20; /* 0000:0f09 ja 0xf20 */
L00f0b:
    TR(0x00f0b); PUSH(BX); /* 0000:0f0b push bx */
    TR(0x00f0c); BX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:0f0c mov bx, word ptr [bp + 8] */
    TR(0x00f0f); DL += RB(DS_, (uint16_t)(BX + 0x2)); /* 0000:0f0f add dl, byte ptr [bx + 2] */
    TR(0x00f12); DH += RB(DS_, (uint16_t)(BX + 0x3)); /* 0000:0f12 add dh, byte ptr [bx + 3] */
    TR(0x00f15); BX = POP(); /* 0000:0f15 pop bx */
    TR(0x00f16); { uint8_t a_ = DH, b_ = AH; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f16 cmp dh, ah */
    TR(0x00f18); if (CF || ZF) goto L00f20; /* 0000:0f18 jbe 0xf20 */
L00f1a:
    TR(0x00f1a); { uint8_t a_ = DL, b_ = AL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f1a cmp dl, al */
    TR(0x00f1c); if (CF || ZF) goto L00f20; /* 0000:0f1c jbe 0xf20 */
L00f1e:
    TR(0x00f1e); CF = 1; /* 0000:0f1e stc  */
    TR(0x00f1f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f1f ret  */
L00f20:
    TR(0x00f20); CF = 0; /* 0000:0f20 clc  */
    TR(0x00f21); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f21 ret  */

/* ---- f_0000_0f22 */
L00f22:
    TR(0x00f22); PUSH(CX); /* 0000:0f22 push cx */
    TR(0x00f23); PUSH(DX); /* 0000:0f23 push dx */
    TR(0x00f24); PUSH(DI); /* 0000:0f24 push di */
    TR(0x00f25); PUSH(SI); /* 0000:0f25 push si */
    TR(0x00f26); DF = 0; /* 0000:0f26 cld  */
    TR(0x00f27); CX--; /* 0000:0f27 dec cx */
    TR(0x00f28); SI = CX; /* 0000:0f28 mov si, cx */
    TR(0x00f2a); SI <<= 1; /* 0000:0f2a shl si, 1 */
L00f2c:
    TR(0x00f2c); DX = 0; /* 0000:0f2c xor dx, dx */
    TR(0x00f2e); { uint16_t d_ = RW(CS_, (uint16_t)(SI + 0xf4a)); uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) sc_fault(0x00f2e, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 0000:0f2e div word ptr cs:[si + 0xf4a] */
    TR(0x00f33); WB(DS_, DI, AL); /* 0000:0f33 mov byte ptr [di], al */
    TR(0x00f35); DI++; /* 0000:0f35 inc di */
    TR(0x00f36); SI -= 0x2; /* 0000:0f36 sub si, 2 */
    TR(0x00f39); AX = DX; /* 0000:0f39 mov ax, dx */
    TR(0x00f3b); if (--CX) goto L00f2c; /* 0000:0f3b loop 0xf2c */
L00f3d:
    TR(0x00f3d); AH = AL; /* 0000:0f3d mov ah, al */
    TR(0x00f3f); AL <<= 1; /* 0000:0f3f shl al, 1 */
    TR(0x00f41); AL <<= 1; /* 0000:0f41 shl al, 1 */
    TR(0x00f43); { uint8_t a_ = AL, b_ = AH; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:0f43 add al, ah */
    TR(0x00f45); WB(DS_, DI, AL); /* 0000:0f45 mov byte ptr [di], al */
    TR(0x00f47); SI = POP(); /* 0000:0f47 pop si */
    TR(0x00f48); DI = POP(); /* 0000:0f48 pop di */
    TR(0x00f49); DX = POP(); /* 0000:0f49 pop dx */
    TR(0x00f4a); CX = POP(); /* 0000:0f4a pop cx */
    TR(0x00f4b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f4b ret  */

/* ---- f_0000_0f54 */
L00f54:
    TR(0x00f54); PUSH(BP); /* 0000:0f54 push bp */
    TR(0x00f55); BP = SP; /* 0000:0f55 mov bp, sp */
    TR(0x00f57); BP = RW(SS_, (uint16_t)(BP + 0x2)); /* 0000:0f57 mov bp, word ptr [bp + 2] */
    TR(0x00f5a); AH = 0; /* 0000:0f5a xor ah, ah */
    TR(0x00f5c); AX <<= 1; /* 0000:0f5c shl ax, 1 */
    TR(0x00f5e); { uint16_t a_ = BP, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0f5e add bp, ax */
    TR(0x00f60); AX = RW(CS_, BP); /* 0000:0f60 mov ax, word ptr cs:[bp] */
    TR(0x00f64); BP = SP; /* 0000:0f64 mov bp, sp */
    TR(0x00f66); WW(SS_, (uint16_t)(BP + 0x2), AX); /* 0000:0f66 mov word ptr [bp + 2], ax */
    TR(0x00f69); BP = POP(); /* 0000:0f69 pop bp */
    TR(0x00f6a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f6a ret  */

/* ---- f_0000_0f6b */
L00f6b:
    TR(0x00f6b); AH = 0x1; /* 0000:0f6b mov ah, 1 */
L00f6d:
    TR(0x00f6d); if (sc_int16_poll()) { POLL_POINT(0x0f6d); goto L00f6d; } do_int(0x16); /* 0000:0f6d int 0x16 */
L00f6f:
    TR(0x00f6f); if (ZF) goto L00f77; /* 0000:0f6f je 0xf77 */
L00f71:
    TR(0x00f71); PUSH(GETFLAGS()); /* 0000:0f71 pushf  */
    TR(0x00f72); AH = 0x0; /* 0000:0f72 mov ah, 0 */
L00f74:
    TR(0x00f74); if (sc_int16_poll()) { POLL_POINT(0x0f74); goto L00f74; } do_int(0x16); /* 0000:0f74 int 0x16 */
L00f76:
    TR(0x00f76); SETFLAGS(POP()); /* 0000:0f76 popf  */
L00f77:
    TR(0x00f77); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f77 ret  */

/* ---- f_0000_0f78 */
L00f78:
    TR(0x00f78); WW(DS_, (uint16_t)(BX + 0x4), DI); /* 0000:0f78 mov word ptr [bx + 4], di */
    TR(0x00f7b); PUSH(0x0f7e); goto L00fd7; /* 0000:0f7b call 0xfd7 */
L00f7e:
    TR(0x00f7e); WW(DS_, (uint16_t)(BX + 0x6), AX); /* 0000:0f7e mov word ptr [bx + 6], ax */
    TR(0x00f81); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f81 ret  */

/* ---- f_0000_0f82 */
L00f82:
    TR(0x00f82); DI = 0x0; /* 0000:0f82 mov di, 0 */
    TR(0x00f85); CX = 0x4000; /* 0000:0f85 mov cx, 0x4000 */
    TR(0x00f88); AL = 0x0; /* 0000:0f88 mov al, 0 */
L00f8a:
    TR(0x00f8a); while (CX) { STOSB(); CX--; } /* 0000:0f8a rep stosb byte ptr es:[di], al */
L00f8c:
    TR(0x00f8c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f8c ret  */

/* ---- f_0000_0f8d */
L00f8d:
    TR(0x00f8d); AH = 0x0; /* 0000:0f8d mov ah, 0 */
L00f8f:
    TR(0x00f8f); if (sc_int16_poll()) { POLL_POINT(0x0f8f); goto L00f8f; } do_int(0x16); /* 0000:0f8f int 0x16 */
L00f91:
    TR(0x00f91); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f91 cmp al, 3 */
    TR(0x00f93); if (ZF) goto L00f9f; /* 0000:0f93 je 0xf9f */
L00f95:
    TR(0x00f95); { uint8_t a_ = DL, b_ = DL; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = 0; } /* 0000:0f95 test dl, dl */
    TR(0x00f97); if (ZF) goto L00f9d; /* 0000:0f97 je 0xf9d */
    TR(0x00f99); { uint8_t a_ = AL, b_ = DL; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0f99 cmp al, dl */
    TR(0x00f9b); if (!ZF) goto L00f8d; /* 0000:0f9b jne 0xf8d */
L00f9d:
    TR(0x00f9d); CF = 0; /* 0000:0f9d clc  */
    TR(0x00f9e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f9e ret  */
L00f9f:
    TR(0x00f9f); CF = 1; /* 0000:0f9f stc  */
    TR(0x00fa0); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0fa0 ret  */

/* ---- f_0000_0fa1 */
L00fa1:
    TR(0x00fa1); PUSH(BX); /* 0000:0fa1 push bx */
    TR(0x00fa2); PUSH(DI); /* 0000:0fa2 push di */
    TR(0x00fa3); DI = 0x28d3; /* 0000:0fa3 mov di, 0x28d3 */
    TR(0x00fa6); CX = 0x5; /* 0000:0fa6 mov cx, 5 */
    TR(0x00fa9); PUSH(0x0fac); goto L00f22; /* 0000:0fa9 call 0xf22 */
L00fac:
    TR(0x00fac); BX = DI; /* 0000:0fac mov bx, di */
    TR(0x00fae); DI = POP(); /* 0000:0fae pop di */
    TR(0x00faf); DL = 0; /* 0000:0faf xor dl, dl */
L00fb1:
    TR(0x00fb1); AL = RB(DS_, BX); /* 0000:0fb1 mov al, byte ptr [bx] */
    TR(0x00fb3); DL |= AL; /* 0000:0fb3 or dl, al */
    TR(0x00fb5); BX++; /* 0000:0fb5 inc bx */
    TR(0x00fb6); AL <<= 1; /* 0000:0fb6 shl al, 1 */
    TR(0x00fb8); AH = 0; /* 0000:0fb8 xor ah, ah */
    TR(0x00fba); SI = AX; /* 0000:0fba mov si, ax */
    TR(0x00fbc); SI = RW(DS_, (uint16_t)(SI + 0x124f)); /* 0000:0fbc mov si, word ptr [si + 0x124f] */
    TR(0x00fc0); /* 0000:0fc0 cmp cx, 1 */
    TR(0x00fc3); if (CX == 0x1) goto L00fca; /* 0000:0fc3 je 0xfca */
L00fc5:
    TR(0x00fc5); { uint8_t a_ = DL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:0fc5 cmp dl, 0 */
    TR(0x00fc8); if (ZF) goto L00fd3; /* 0000:0fc8 je 0xfd3 */
L00fca:
    TR(0x00fca); PUSH(DI); /* 0000:0fca push di */
    TR(0x00fcb); PUSH(CX); /* 0000:0fcb push cx */
    TR(0x00fcc); PUSH(0x0fcf); goto L01152; /* 0000:0fcc call 0x1152 */
L00fcf:
    TR(0x00fcf); CX = POP(); /* 0000:0fcf pop cx */
    TR(0x00fd0); DI = POP(); /* 0000:0fd0 pop di */
    TR(0x00fd1); { uint16_t a_ = DI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:0fd1 add di, ax */
L00fd3:
    TR(0x00fd3); if (--CX) goto L00fb1; /* 0000:0fd3 loop 0xfb1 */
L00fd5:
    TR(0x00fd5); BX = POP(); /* 0000:0fd5 pop bx */
    TR(0x00fd6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0fd6 ret  */

/* ---- f_0000_0fd7 */
L00fd7:
    TR(0x00fd7); PUSH(DX); /* 0000:0fd7 push dx */
    TR(0x00fd8); AX = DI; /* 0000:0fd8 mov ax, di */
    TR(0x00fda); AX &= 0xdfff; /* 0000:0fda and ax, 0xdfff */
    TR(0x00fdd); DL = 0x50; /* 0000:0fdd mov dl, 0x50 */
    TR(0x00fdf); { uint8_t d_ = DL; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) sc_fault(0x00fdf, 1); AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ % d_); } /* 0000:0fdf div dl */
    TR(0x00fe1); AL <<= 1; /* 0000:0fe1 shl al, 1 */
    TR(0x00fe3); { uint16_t a_ = DI, b_ = 0x2000; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:0fe3 test di, 0x2000 */
    TR(0x00fe7); if (ZF) goto L00feb; /* 0000:0fe7 je 0xfeb */
L00fe9:
    TR(0x00fe9); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:0fe9 inc al */
L00feb:
    TR(0x00feb); DX = POP(); /* 0000:0feb pop dx */
    TR(0x00fec); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0fec ret  */

/* ---- f_0000_0ff1 */
L00ff1:
    TR(0x00ff1); CF = 1; /* 0000:0ff1 stc  */

/* ---- f_0000_0ff2 */
L00ff2:
    TR(0x00ff2); PUSH(BX); /* 0000:0ff2 push bx */
    TR(0x00ff3); PUSH(DX); /* 0000:0ff3 push dx */
    TR(0x00ff4); PUSH(GETFLAGS()); /* 0000:0ff4 pushf  */
    TR(0x00ff5); BH = 0; /* 0000:0ff5 xor bh, bh */
    TR(0x00ff7); BL = RB(DS_, SI); /* 0000:0ff7 mov bl, byte ptr [si] */
    TR(0x00ff9); PUSH(BX); /* 0000:0ff9 push bx */
    TR(0x00ffa); DH = RB(DS_, (uint16_t)(SI + 0x1)); /* 0000:0ffa mov dh, byte ptr [si + 1] */
    TR(0x00ffd); DL = RB(DS_, (uint16_t)(SI + 0x2)); /* 0000:0ffd mov dl, byte ptr [si + 2] */
    TR(0x01000); AH = 0x2; /* 0000:1000 mov ah, 2 */
    TR(0x01002); do_int(0x10); /* 0000:1002 int 0x10 */
L01004:
    TR(0x01004); BX = POP(); /* 0000:1004 pop bx */
    TR(0x01005); SI += 0x3; /* 0000:1005 add si, 3 */
L01008:
    TR(0x01008); AL = RB(DS_, SI); /* 0000:1008 mov al, byte ptr [si] */
    TR(0x0100a); SI++; /* 0000:100a inc si */
    TR(0x0100b); AL |= AL; /* 0000:100b or al, al */
    TR(0x0100d); if ((uint8_t)AL == 0) goto L0101f; /* 0000:100d je 0x101f */
L0100f:
    TR(0x0100f); SETFLAGS(POP()); /* 0000:100f popf  */
L01010:
    TR(0x01010); PUSH(GETFLAGS()); /* 0000:1010 pushf  */
    TR(0x01011); if (CF) goto L01019; /* 0000:1011 jb 0x1019 */
L01013:
    TR(0x01013); /* 0000:1013 cmp al, 0x20 */
    TR(0x01015); if (AL <= 0x20) goto L01019; /* 0000:1015 jbe 0x1019 */
L01017:
    TR(0x01017); AL = 0x20; /* 0000:1017 mov al, 0x20 */
L01019:
    TR(0x01019); AH = 0xe; /* 0000:1019 mov ah, 0xe */
    TR(0x0101b); do_int(0x10); /* 0000:101b int 0x10 */
L0101d:
    TR(0x0101d); goto L01008; /* 0000:101d jmp 0x1008 */
L0101f:
    TR(0x0101f); SETFLAGS(POP()); /* 0000:101f popf  */
L01020:
    TR(0x01020); DX = POP(); /* 0000:1020 pop dx */
    TR(0x01021); BX = POP(); /* 0000:1021 pop bx */
    TR(0x01022); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1022 ret  */

/* ---- f_0000_1023 */
L01023:
    TR(0x01023); PUSH(BX); /* 0000:1023 push bx */
L01024:
    TR(0x01024); PUSH(SI); /* 0000:1024 push si */
    TR(0x01025); PUSH(DX); /* 0000:1025 push dx */
    TR(0x01026); PUSH(CX); /* 0000:1026 push cx */
    TR(0x01027); BH = 0x0; /* 0000:1027 mov bh, 0 */
    TR(0x01029); AH = 0x2; /* 0000:1029 mov ah, 2 */
    TR(0x0102b); do_int(0x10); /* 0000:102b int 0x10 */
L0102d:
    TR(0x0102d); BX = 0x3; /* 0000:102d mov bx, 3 */
    TR(0x01030); AX = 0xe5f; /* 0000:1030 mov ax, 0xe5f */
    TR(0x01033); do_int(0x10); /* 0000:1033 int 0x10 */
L01035:
    TR(0x01035); BX = 0x3; /* 0000:1035 mov bx, 3 */
    TR(0x01038); AX = 0xe08; /* 0000:1038 mov ax, 0xe08 */
    TR(0x0103b); do_int(0x10); /* 0000:103b int 0x10 */
L0103d:
    TR(0x0103d); DL = 0; CF = 0; SF = 0; OF = 0; /* 0000:103d xor dl, dl */
    TR(0x0103f); PUSH(0x1042); goto L00f8d; /* 0000:103f call 0xf8d */
L01042:
    TR(0x01042); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:1042 cmp al, 0xd */
    TR(0x01044); if (ZF) goto L0107a; /* 0000:1044 je 0x107a */
L01046:
    TR(0x01046); /* 0000:1046 cmp al, 8 */
    TR(0x01048); if (AL == 0x8) goto L0106e; /* 0000:1048 je 0x106e */
L0104a:
    TR(0x0104a); WB(DS_, SI, AL); /* 0000:104a mov byte ptr [si], al */
    TR(0x0104c); SI++; /* 0000:104c inc si */
    TR(0x0104d); PUSH(AX); /* 0000:104d push ax */
    TR(0x0104e); PUSH(SI); /* 0000:104e push si */
    TR(0x0104f); SI = DI; /* 0000:104f mov si, di */
    TR(0x01051); PUSH(0x1054); goto L00398; /* 0000:1051 call 0x398 */
L01054:
    TR(0x01054); SI = POP(); /* 0000:1054 pop si */
    TR(0x01055); AX = POP(); /* 0000:1055 pop ax */
L01056:
    TR(0x01056); BX = 0x3; /* 0000:1056 mov bx, 3 */
    TR(0x01059); AH = 0xe; /* 0000:1059 mov ah, 0xe */
    TR(0x0105b); do_int(0x10); /* 0000:105b int 0x10 */
L0105d:
    TR(0x0105d); if (--CX) goto L0102d; /* 0000:105d loop 0x102d */
L0105f:
    TR(0x0105f); AH = 0x1; /* 0000:105f mov ah, 1 */
L01061:
    TR(0x01061); if (sc_int16_poll()) { POLL_POINT(0x1061); goto L01061; } do_int(0x16); /* 0000:1061 int 0x16 */
L01063:
    TR(0x01063); if (ZF) goto L0105f; /* 0000:1063 je 0x105f */
L01065:
    TR(0x01065); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = ((r_ >> 8) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:1065 cmp al, 0xd */
    TR(0x01067); if (ZF) goto L0107a; /* 0000:1067 je 0x107a */
L01069:
    TR(0x01069); CX = POP(); /* 0000:1069 pop cx */
    TR(0x0106a); DX = POP(); /* 0000:106a pop dx */
    TR(0x0106b); SI = POP(); /* 0000:106b pop si */
    TR(0x0106c); goto L01024; /* 0000:106c jmp 0x1024 */
L0106e:
    TR(0x0106e); BX = POP(); /* 0000:106e pop bx */
    TR(0x0106f); PUSH(BX); /* 0000:106f push bx */
    TR(0x01070); /* 0000:1070 cmp cx, bx */
    TR(0x01072); if (CX == BX) goto L0102d; /* 0000:1072 je 0x102d */
    TR(0x01074); { uint16_t a_ = CX, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   CX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:1074 add cx, 2 */
    TR(0x01077); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   SI = (uint16_t)r_;   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1077 dec si */
    TR(0x01078); goto L01056; /* 0000:1078 jmp 0x1056 */
L0107a:
    TR(0x0107a); PUSH(0x107d); goto L00f6b; /* 0000:107a call 0xf6b */
L0107d:
    TR(0x0107d); CX = POP(); /* 0000:107d pop cx */
    TR(0x0107e); DX = POP(); /* 0000:107e pop dx */
    TR(0x0107f); SI = POP(); /* 0000:107f pop si */
    TR(0x01080); BX = POP(); /* 0000:1080 pop bx */
    TR(0x01081); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1081 ret  */

/* ---- f_0000_1090 */
L01090:
    TR(0x01090); PUSH(0x1093); goto L011ac; /* 0000:1090 call 0x11ac */
L01093:
    TR(0x01093); PUSH(0x1096); goto L011c7; /* 0000:1093 call 0x11c7 */
L01096:
    TR(0x01096); PUSH(DI); /* 0000:1096 push di */
    TR(0x01097); PUSH(CX); /* 0000:1097 push cx */
    TR(0x01098); DX = 0; /* 0000:1098 xor dx, dx */
L0109a:
    TR(0x0109a); /* 0000:109a cmp byte ptr es:[di], 0 */
    TR(0x0109e); if (RB(ES_, DI) == 0x0) goto L010a2; /* 0000:109e je 0x10a2 */
L010a0:
    TR(0x010a0); DX = DI; /* 0000:10a0 mov dx, di */
L010a2:
    TR(0x010a2); DI++; /* 0000:10a2 inc di */
    TR(0x010a3); if (--CX) goto L0109a; /* 0000:10a3 loop 0x109a */
L010a5:
    TR(0x010a5); CX = POP(); /* 0000:10a5 pop cx */
    TR(0x010a6); DI = POP(); /* 0000:10a6 pop di */
    TR(0x010a7); PUSH(DI); /* 0000:10a7 push di */
    TR(0x010a8); PUSH(0x10ab); goto L0115b; /* 0000:10a8 call 0x115b */
L010ab:
    TR(0x010ab); CX = AX; /* 0000:10ab mov cx, ax */
    TR(0x010ad); AL = 0x0; /* 0000:10ad mov al, 0 */
L010af:
    TR(0x010af); while (CX) { STOSB(); CX--; } /* 0000:10af rep stosb byte ptr es:[di], al */
L010b1:
    TR(0x010b1); DI = POP(); /* 0000:10b1 pop di */
    TR(0x010b2); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:10b2 or dx, dx */
    TR(0x010b4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:10b4 ret  */

/* ---- f_0000_10b5 */
L010b5:
    TR(0x010b5); PUSH(0x10b8); goto L011ac; /* 0000:10b5 call 0x11ac */
L010b8:
    TR(0x010b8); DX = CX; /* 0000:10b8 mov dx, cx */
    TR(0x010ba); AL = 0x0; /* 0000:10ba mov al, 0 */
    TR(0x010bc); PUSH(DI); /* 0000:10bc push di */
L010bd:
    TR(0x010bd); while (CX) { STOSB(); CX--; } /* 0000:10bd rep stosb byte ptr es:[di], al */
L010bf:
    TR(0x010bf); DI = POP(); /* 0000:10bf pop di */
    TR(0x010c0); PUSH(0x10c3); goto L011b9; /* 0000:10c0 call 0x11b9 */
L010c3:
    TR(0x010c3); PUSH(DI); /* 0000:10c3 push di */
    TR(0x010c4); CX = DX; /* 0000:10c4 mov cx, dx */
    TR(0x010c6); AH--; /* 0000:10c6 dec ah */
    TR(0x010c8); PUSH(0x10cb); goto L0115b; /* 0000:10c8 call 0x115b */
L010cb:
    TR(0x010cb); CX = AX; /* 0000:10cb mov cx, ax */
    TR(0x010cd); DX = 0; /* 0000:10cd xor dx, dx */
L010cf:
    TR(0x010cf); /* 0000:10cf cmp byte ptr es:[di], 0 */
    TR(0x010d3); if (RB(ES_, DI) == 0x0) goto L010d7; /* 0000:10d3 je 0x10d7 */
L010d5:
    TR(0x010d5); DX = DI; /* 0000:10d5 mov dx, di */
L010d7:
    TR(0x010d7); MOVSB(DS_); /* 0000:10d7 movsb byte ptr es:[di], byte ptr [si] */
    TR(0x010d8); if (--CX) goto L010cf; /* 0000:10d8 loop 0x10cf */
L010da:
    TR(0x010da); DI = POP(); /* 0000:10da pop di */
    TR(0x010db); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:10db or dx, dx */
    TR(0x010dd); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:10dd ret  */

/* ---- f_0000_10de */
L010de:
    TR(0x010de); PUSH(BX); /* 0000:10de push bx */
    TR(0x010df); PUSH(BP); /* 0000:10df push bp */
    TR(0x010e0); PUSH(0x10e3); goto L011ac; /* 0000:10e0 call 0x11ac */
L010e3:
    TR(0x010e3); DX = 0; /* 0000:10e3 xor dx, dx */
    TR(0x010e5); BP = CX; /* 0000:10e5 mov bp, cx */
    TR(0x010e7); DI--; /* 0000:10e7 dec di */
    TR(0x010e8); PUSH(DI); /* 0000:10e8 push di */
L010e9:
    TR(0x010e9); WB(ES_, (uint16_t)(BP + DI), 0x0); /* 0000:10e9 mov byte ptr es:[bp + di], 0 */
    TR(0x010ed); /* 0000:10ed cmp byte ptr es:[di], 0 */
    TR(0x010f1); if (RB(ES_, DI) == 0x0) goto L010f5; /* 0000:10f1 je 0x10f5 */
L010f3:
    TR(0x010f3); DX = DI; /* 0000:10f3 mov dx, di */
L010f5:
    TR(0x010f5); BX = DI; /* 0000:10f5 mov bx, di */
L010f7:
    TR(0x010f7); REP_MOVSB(DS_); /* 0000:10f7 rep movsb byte ptr es:[di], byte ptr [si] */
L010f9:
    TR(0x010f9); DI = BX; /* 0000:10f9 mov di, bx */
    TR(0x010fb); CX = BP; /* 0000:10fb mov cx, bp */
    TR(0x010fd); PUSH(0x1100); goto L011b9; /* 0000:10fd call 0x11b9 */
L01100:
    TR(0x01100); AH--; /* 0000:1100 dec ah */
    TR(0x01102); if ((uint8_t)AH != 0) goto L010e9; /* 0000:1102 jne 0x10e9 */
L01104:
    TR(0x01104); DI = POP(); /* 0000:1104 pop di */
    TR(0x01105); BP = POP(); /* 0000:1105 pop bp */
    TR(0x01106); BX = POP(); /* 0000:1106 pop bx */
    TR(0x01107); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:1107 or dx, dx */
    TR(0x01109); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1109 ret  */

/* ---- f_0000_110a */
L0110a:
    TR(0x0110a); PUSH(BX); /* 0000:110a push bx */
    TR(0x0110b); PUSH(DI); /* 0000:110b push di */
    TR(0x0110c); PUSH(BP); /* 0000:110c push bp */
    TR(0x0110d); PUSH(0x1110); goto L011ac; /* 0000:110d call 0x11ac */
L01110:
    TR(0x01110); DX = 0; /* 0000:1110 xor dx, dx */
    TR(0x01112); BP = CX; /* 0000:1112 mov bp, cx */
L01114:
    TR(0x01114); WB(ES_, DI, 0x0); /* 0000:1114 mov byte ptr es:[di], 0 */
    TR(0x01118); /* 0000:1118 cmp byte ptr es:[bp + di], 0 */
    TR(0x0111c); if (RB(ES_, (uint16_t)(BP + DI)) == 0x0) goto L01120; /* 0000:111c je 0x1120 */
L0111e:
    TR(0x0111e); DX = (uint16_t)(BP + DI); /* 0000:111e lea dx, [bp + di] */
L01120:
    TR(0x01120); BX = DI; /* 0000:1120 mov bx, di */
    TR(0x01122); DI++; /* 0000:1122 inc di */
L01123:
    TR(0x01123); REP_MOVSB(DS_); /* 0000:1123 rep movsb byte ptr es:[di], byte ptr [si] */
L01125:
    TR(0x01125); DI = BX; /* 0000:1125 mov di, bx */
    TR(0x01127); CX = BP; /* 0000:1127 mov cx, bp */
    TR(0x01129); PUSH(0x112c); goto L011b9; /* 0000:1129 call 0x11b9 */
L0112c:
    TR(0x0112c); AH--; /* 0000:112c dec ah */
    TR(0x0112e); if ((uint8_t)AH != 0) goto L01114; /* 0000:112e jne 0x1114 */
L01130:
    TR(0x01130); BP = POP(); /* 0000:1130 pop bp */
    TR(0x01131); DI = POP(); /* 0000:1131 pop di */
    TR(0x01132); BX = POP(); /* 0000:1132 pop bx */
    TR(0x01133); DI++; /* 0000:1133 inc di */
    TR(0x01134); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:1134 or dx, dx */
    TR(0x01136); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1136 ret  */

/* ---- f_0000_1137 */
L01137:
    TR(0x01137); PUSH(DI); /* 0000:1137 push di */
    TR(0x01138); PUSH(DX); /* 0000:1138 push dx */
    TR(0x01139); PUSH(CX); /* 0000:1139 push cx */
    TR(0x0113a); PUSH(0x113d); goto L011ac; /* 0000:113a call 0x11ac */
L0113d:
    TR(0x0113d); AL = 0x0; /* 0000:113d mov al, 0 */
L0113f:
    TR(0x0113f); DX = CX; /* 0000:113f mov dx, cx */
L01141:
    TR(0x01141); while (CX) { STOSB(); CX--; } /* 0000:1141 rep stosb byte ptr es:[di], al */
L01143:
    TR(0x01143); CX = DX; /* 0000:1143 mov cx, dx */
    TR(0x01145); DI -= CX; /* 0000:1145 sub di, cx */
    TR(0x01147); PUSH(0x114a); goto L011b9; /* 0000:1147 call 0x11b9 */
L0114a:
    TR(0x0114a); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:114a dec ah */
    TR(0x0114c); if (!ZF) goto L0113f; /* 0000:114c jne 0x113f */
L0114e:
    TR(0x0114e); CX = POP(); /* 0000:114e pop cx */
    TR(0x0114f); DX = POP(); /* 0000:114f pop dx */
    TR(0x01150); DI = POP(); /* 0000:1150 pop di */
    TR(0x01151); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1151 ret  */

/* ---- f_0000_1152 */
L01152:
    TR(0x01152); PUSH(CX); /* 0000:1152 push cx */
    TR(0x01153); PUSH(0x1156); goto L011ac; /* 0000:1153 call 0x11ac */
L01156:
    TR(0x01156); PUSH(0x1159); goto L0115b; /* 0000:1156 call 0x115b */
L01159:
    TR(0x01159); CX = POP(); /* 0000:1159 pop cx */
    TR(0x0115a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:115a ret  */

/* ---- f_0000_115b */
L0115b:
    TR(0x0115b); PUSH(BX); /* 0000:115b push bx */
L0115c:
    TR(0x0115c); BX = DI; /* 0000:115c mov bx, di */
    TR(0x0115e); AL = CL; /* 0000:115e mov al, cl */
L01160:
    TR(0x01160); REP_MOVSB(DS_); /* 0000:1160 rep movsb byte ptr es:[di], byte ptr [si] */
L01162:
    TR(0x01162); CL = AL; /* 0000:1162 mov cl, al */
    TR(0x01164); DI = BX; /* 0000:1164 mov di, bx */
    TR(0x01166); PUSH(0x1169); goto L011b9; /* 0000:1166 call 0x11b9 */
L01169:
    TR(0x01169); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:1169 dec ah */
    TR(0x0116b); if (!ZF) goto L0115c; /* 0000:116b jne 0x115c */
L0116d:
    TR(0x0116d); BX = POP(); /* 0000:116d pop bx */
    TR(0x0116e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:116e ret  */

/* ---- f_0000_116f */
L0116f:
    TR(0x0116f); PUSH(BP); /* 0000:116f push bp */
    TR(0x01170); PUSH(BX); /* 0000:1170 push bx */
    TR(0x01171); PUSH(SI); /* 0000:1171 push si */
    TR(0x01172); PUSH(DI); /* 0000:1172 push di */
    TR(0x01173); PUSH(CX); /* 0000:1173 push cx */
    TR(0x01174); PUSH(0x1177); goto L011ac; /* 0000:1174 call 0x11ac */
L01177:
    TR(0x01177); SI = CX; /* 0000:1177 mov si, cx */
    TR(0x01179); BP = DI; /* 0000:1179 mov bp, di */
L0117b:
    TR(0x0117b); AL = RB(ES_, DI); /* 0000:117b mov al, byte ptr es:[di] */
    TR(0x0117e); BH = 0x4; /* 0000:117e mov bh, 4 */
L01180:
    TR(0x01180); BL = AL; /* 0000:1180 mov bl, al */
    TR(0x01182); BL &= 0x3; /* 0000:1182 and bl, 3 */
L01185:
    TR(0x01185); /* 0000:1185 cmp bl, dl */
    TR(0x01187); if (BL != DL) goto L0118d; /* 0000:1187 jne 0x118d */
L01189:
    TR(0x01189); AL &= 0xfc; /* 0000:1189 and al, 0xfc */
    TR(0x0118b); AL |= DH; /* 0000:118b or al, dh */
L0118d:
    TR(0x0118d); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 0000:118d ror al, 1 */
    TR(0x0118f); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 0000:118f ror al, 1 */
L01191:
    TR(0x01191); { uint8_t a_ = BH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:1191 dec bh */
L01193:
    TR(0x01193); if (!ZF) goto L01180; /* 0000:1193 jne 0x1180 */
L01195:
    TR(0x01195); VH(0x01195); WB(ES_, DI, AL); /* 0000:1195 mov byte ptr es:[di], al */
    TR(0x01198); VH(0x01198); DI++; /* 0000:1198 inc di */
    TR(0x01199); if (--CX) goto L0117b; /* 0000:1199 loop 0x117b */
L0119b:
    TR(0x0119b); DI = BP; /* 0000:119b mov di, bp */
    TR(0x0119d); CX = SI; /* 0000:119d mov cx, si */
    TR(0x0119f); PUSH(0x11a2); goto L011b9; /* 0000:119f call 0x11b9 */
L011a2:
    TR(0x011a2); { uint8_t a_ = AH, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:11a2 dec ah */
    TR(0x011a4); if (!ZF) goto L01177; /* 0000:11a4 jne 0x1177 */
L011a6:
    TR(0x011a6); CX = POP(); /* 0000:11a6 pop cx */
    TR(0x011a7); DI = POP(); /* 0000:11a7 pop di */
    TR(0x011a8); SI = POP(); /* 0000:11a8 pop si */
    TR(0x011a9); BX = POP(); /* 0000:11a9 pop bx */
    TR(0x011aa); BP = POP(); /* 0000:11aa pop bp */
    TR(0x011ab); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:11ab ret  */

/* ---- f_0000_11ac */
L011ac:
    TR(0x011ac); DF = 0; /* 0000:11ac cld  */
    TR(0x011ad); AH = RB(DS_, (uint16_t)(SI + 0x2)); /* 0000:11ad mov ah, byte ptr [si + 2] */
    TR(0x011b0); CH = 0; /* 0000:11b0 xor ch, ch */
    TR(0x011b2); CL = RB(DS_, (uint16_t)(SI + 0x3)); /* 0000:11b2 mov cl, byte ptr [si + 3] */
    TR(0x011b5); { uint16_t a_ = SI, b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:11b5 add si, 4 */
    TR(0x011b8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:11b8 ret  */

/* ---- f_0000_11b9 */
L011b9:
    TR(0x011b9); DI ^= 0x2000; /* 0000:11b9 xor di, 0x2000 */
    TR(0x011bd); { uint16_t a_ = DI, b_ = 0x2000; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:11bd test di, 0x2000 */
    TR(0x011c1); if (!ZF) goto L011c6; /* 0000:11c1 jne 0x11c6 */
L011c3:
    TR(0x011c3); { uint16_t a_ = DI, b_ = 0x50; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:11c3 add di, 0x50 */
L011c6:
    TR(0x011c6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:11c6 ret  */

/* ---- f_0000_11c7 */
L011c7:
    TR(0x011c7); DI ^= 0x2000; /* 0000:11c7 xor di, 0x2000 */
    TR(0x011cb); { uint16_t a_ = DI, b_ = 0x2000; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:11cb test di, 0x2000 */
    TR(0x011cf); if (ZF) goto L011d4; /* 0000:11cf je 0x11d4 */
L011d1:
    TR(0x011d1); { uint16_t a_ = DI, b_ = 0x50; unsigned r_ = (unsigned)a_ - b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:11d1 sub di, 0x50 */
L011d4:
    TR(0x011d4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:11d4 ret  */

/* ---- f_0000_11e0 */
L011e0:
    TR(0x011e0); SI = 0x1bfa; /* 0000:11e0 mov si, 0x1bfa */
    TR(0x011e3); DI = 0x10; /* 0000:11e3 mov di, 0x10 */
    TR(0x011e6); DL = 0x0; /* 0000:11e6 mov dl, 0 */
    TR(0x011e8); DH = 0x3; /* 0000:11e8 mov dh, 3 */
    TR(0x011ea); PUSH(0x11ed); goto L0116f; /* 0000:11ea call 0x116f */
L011ed:
    TR(0x011ed); goto L01248; /* 0000:11ed jmp 0x1248 */

/* ---- f_0000_11f0 */
L011f0:
    TR(0x011f0); SI = 0x1bfe; /* 0000:11f0 mov si, 0x1bfe */
    TR(0x011f3); DI = 0xb1; /* 0000:11f3 mov di, 0xb1 */
    TR(0x011f6); PUSH(0x11f9); goto L01137; /* 0000:11f6 call 0x1137 */
L011f9:
    TR(0x011f9); SI = 0x1c02; /* 0000:11f9 mov si, 0x1c02 */
    TR(0x011fc); DI = 0x472; /* 0000:11fc mov di, 0x472 */
    TR(0x011ff); PUSH(0x1202); goto L0116f; /* 0000:11ff call 0x116f */
L01202:
    TR(0x01202); BX = 0x1c4a; /* 0000:1202 mov bx, 0x1c4a */
    TR(0x01205); SI = 0x13c0; /* 0000:1205 mov si, 0x13c0 */
    TR(0x01208); DI = 0x156; /* 0000:1208 mov di, 0x156 */
L0120b:
    TR(0x0120b); PUSH(SI); /* 0000:120b push si */
    TR(0x0120c); PUSH(DI); /* 0000:120c push di */
    TR(0x0120d); PUSH(0x1210); goto L01152; /* 0000:120d call 0x1152 */
L01210:
    TR(0x01210); DI = POP(); /* 0000:1210 pop di */
    TR(0x01211); SI = POP(); /* 0000:1211 pop si */
    TR(0x01212); DL = 0x1; /* 0000:1212 mov dl, 1 */
    TR(0x01214); DH = 0x3; /* 0000:1214 mov dh, 3 */
    TR(0x01216); PUSH(0x1219); goto L0116f; /* 0000:1216 call 0x116f */
L01219:
    TR(0x01219); AL = RB(DS_, (uint16_t)(SI + 0x3)); /* 0000:1219 mov al, byte ptr [si + 3] */
    TR(0x0121c); AL += RB(DS_, BX); /* 0000:121c add al, byte ptr [bx] */
    TR(0x0121e); BX++; /* 0000:121e inc bx */
    TR(0x0121f); AH = 0; /* 0000:121f xor ah, ah */
    TR(0x01221); DI += AX; /* 0000:1221 add di, ax */
    TR(0x01223); SI = RW(DS_, SI); /* 0000:1223 mov si, word ptr [si] */
    TR(0x01225); { uint16_t a_ = SI, b_ = SI; unsigned r_ = (unsigned)(a_ | b_);   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = 0; } /* 0000:1225 or si, si */
    TR(0x01227); if (!ZF) goto L0120b; /* 0000:1227 jne 0x120b */
L01229:
    TR(0x01229); SI = 0x1c26; /* 0000:1229 mov si, 0x1c26 */
    TR(0x0122c); PUSH(0x122f); goto L00ff1; /* 0000:122c call 0xff1 */
L0122f:
    TR(0x0122f); SI = 0x1c02; /* 0000:122f mov si, 0x1c02 */
    TR(0x01232); DI = 0x472; /* 0000:1232 mov di, 0x472 */
    TR(0x01235); DL = 0x0; /* 0000:1235 mov dl, 0 */
    TR(0x01237); DH = 0x3; /* 0000:1237 mov dh, 3 */
    TR(0x01239); PUSH(DI); /* 0000:1239 push di */
    TR(0x0123a); PUSH(SI); /* 0000:123a push si */
    TR(0x0123b); PUSH(0x123e); goto L0116f; /* 0000:123b call 0x116f */
L0123e:
    TR(0x0123e); SI = POP(); /* 0000:123e pop si */
    TR(0x0123f); DI = POP(); /* 0000:123f pop di */
    TR(0x01240); DL = 0x1; /* 0000:1240 mov dl, 1 */
    TR(0x01242); DH = 0x0; /* 0000:1242 mov dh, 0 */
    TR(0x01244); PUSH(0x1247); goto L0116f; /* 0000:1244 call 0x116f */
L01247:
    TR(0x01247); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1247 ret  */
L01248:
    TR(0x01248); SI = 0x13c0; /* 0000:1248 mov si, 0x13c0 */
    TR(0x0124b); CX = 0x83a; /* 0000:124b mov cx, 0x83a */
    TR(0x0124e); AX = 0; /* 0000:124e xor ax, ax */
    TR(0x01250); DH = AL; /* 0000:1250 mov dh, al */
L01252:
    TR(0x01252); DL = RB(DS_, SI); /* 0000:1252 mov dl, byte ptr [si] */
    TR(0x01254); AX += DX; /* 0000:1254 add ax, dx */
    TR(0x01256); SI++; /* 0000:1256 inc si */
    TR(0x01257); if (--CX) goto L01252; /* 0000:1257 loop 0x1252 */
L01259:
    TR(0x01259); AX |= AX; /* 0000:1259 or ax, ax */
    TR(0x0125b); if ((uint16_t)AX != 0) goto L0125e; /* 0000:125b jne 0x125e */
    TR(0x0125d); AX++; /* 0000:125d inc ax */
L0125e:
    TR(0x0125e); WW(DS_, 0x2900, AX); /* 0000:125e mov word ptr [0x2900], ax */
    TR(0x01261); { uint16_t a_ = AX, b_ = 0x9550; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:1261 cmp ax, 0x9550 */
    TR(0x01264); if (ZF) goto L01268; /* 0000:1264 je 0x1268 */
    TR(0x01266); sc_fault(0x01266, 4); /* 0000:1266 int 0x19 */
L01268:
    TR(0x01268); SI = 0x1c3e; /* 0000:1268 mov si, 0x1c3e */
    TR(0x0126b); PUSH(0x126e); goto L00ff1; /* 0000:126b call 0xff1 */
L0126e:
    TR(0x0126e); BX = 0x1c06; /* 0000:126e mov bx, 0x1c06 */
    TR(0x01271); DI = 0xbf8; /* 0000:1271 mov di, 0xbf8 */
    TR(0x01274); CX = 0x5; /* 0000:1274 mov cx, 5 */
    TR(0x01277); DX = 0x7; /* 0000:1277 mov dx, 7 */
L0127a:
    TR(0x0127a); SI = RW(DS_, BX); /* 0000:127a mov si, word ptr [bx] */
    TR(0x0127c); SI |= SI; /* 0000:127c or si, si */
    TR(0x0127e); if ((uint16_t)SI == 0) goto L012a6; /* 0000:127e je 0x12a6 */
L01280:
    TR(0x01280); PUSH(DI); /* 0000:1280 push di */
    TR(0x01281); PUSH(0x1284); goto L01152; /* 0000:1281 call 0x1152 */
L01284:
    TR(0x01284); DI = POP(); /* 0000:1284 pop di */
    TR(0x01285); PUSH(DI); /* 0000:1285 push di */
    TR(0x01286); PUSH(DX); /* 0000:1286 push dx */
    TR(0x01287); DX = 0x201; /* 0000:1287 mov dx, 0x201 */
    TR(0x0128a); SI = RW(DS_, BX); /* 0000:128a mov si, word ptr [bx] */
    TR(0x0128c); PUSH(0x128f); goto L0116f; /* 0000:128c call 0x116f */
L0128f:
    TR(0x0128f); DX = POP(); /* 0000:128f pop dx */
    TR(0x01290); DI += 0x1; /* 0000:1290 add di, 1 */
    TR(0x01293); PUSH(0x1296); goto L01152; /* 0000:1293 call 0x1152 */
L01296:
    TR(0x01296); DI = POP(); /* 0000:1296 pop di */
    TR(0x01297); DI += DX; /* 0000:1297 add di, dx */
    TR(0x01299); BX += 0x2; /* 0000:1299 add bx, 2 */
    TR(0x0129c); if (--CX) goto L0127a; /* 0000:129c loop 0x127a */
L0129e:
    TR(0x0129e); DI = 0x12cb; /* 0000:129e mov di, 0x12cb */
    TR(0x012a1); DX = 0x6; /* 0000:12a1 mov dx, 6 */
    TR(0x012a4); goto L0127a; /* 0000:12a4 jmp 0x127a */
L012a6:
    TR(0x012a6); AL = 0xaa; /* 0000:12a6 mov al, 0xaa */
    TR(0x012a8); BL = 0xc; /* 0000:12a8 mov bl, 0xc */
    TR(0x012aa); BH = 0xfe; /* 0000:12aa mov bh, 0xfe */
    TR(0x012ac); DL = 0x13; /* 0000:12ac mov dl, 0x13 */
    TR(0x012ae); DH = 0x0; /* 0000:12ae mov dh, 0 */
    TR(0x012b0); DI = 0x186b; /* 0000:12b0 mov di, 0x186b */
    TR(0x012b3); SI = 0x5; /* 0000:12b3 mov si, 5 */
    TR(0x012b6); CX = 0x5; /* 0000:12b6 mov cx, 5 */
    TR(0x012b9); PUSH(0x12bc); goto L01346; /* 0000:12b9 call 0x1346 */
L012bc:
    TR(0x012bc); SI = 0x15c0; /* 0000:12bc mov si, 0x15c0 */
    TR(0x012bf); DI = 0x1b2a; /* 0000:12bf mov di, 0x1b2a */
    TR(0x012c2); PUSH(SI); /* 0000:12c2 push si */
    TR(0x012c3); PUSH(DI); /* 0000:12c3 push di */
    TR(0x012c4); PUSH(0x12c7); goto L01152; /* 0000:12c4 call 0x1152 */
L012c7:
    TR(0x012c7); DI = POP(); /* 0000:12c7 pop di */
    TR(0x012c8); SI = POP(); /* 0000:12c8 pop si */
    TR(0x012c9); /* 0000:12c9 cmp byte ptr [0x14], 0 */
    TR(0x012ce); if (RB(DS_, 0x14) == 0x0) goto L012d6; /* 0000:12ce je 0x12d6 */
L012d0:
    TR(0x012d0); DX = 0x103; /* 0000:12d0 mov dx, 0x103 */
    TR(0x012d3); PUSH(0x12d6); goto L0116f; /* 0000:12d3 call 0x116f */
L012d6:
    TR(0x012d6); CX = 0x190; /* 0000:12d6 mov cx, 0x190 */
    TR(0x012d9); PUSH(0x12dc); goto L012fc; /* 0000:12d9 call 0x12fc */
L012dc:
    TR(0x012dc); PUSH(0x12df); goto L011f0; /* 0000:12dc call 0x11f0 */
L012df:
    TR(0x012df); CX = 0x0; /* 0000:12df mov cx, 0 */
    TR(0x012e2); BX = 0x1c52; /* 0000:12e2 mov bx, 0x1c52 */
L012e5:
    TR(0x012e5); PUSH(CX); /* 0000:12e5 push cx */
    TR(0x012e6); PUSH(0x12e9); goto L0132a; /* 0000:12e6 call 0x132a */
L012e9:
    TR(0x012e9); sc_delay(3680); AL = 0xaa; /* 0000:12e9 mov al, 0xaa */
L012eb:
    TR(0x012eb); { uint8_t a_ = AL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:12eb dec al */
    TR(0x012ed); if (!ZF) goto L012eb; /* 0000:12ed jne 0x12eb */
L012ef:
    TR(0x012ef); PUSH(BX); /* 0000:12ef push bx */
    TR(0x012f0); PUSH(0x12f3); goto L00f6b; /* 0000:12f0 call 0xf6b */
L012f3:
    TR(0x012f3); BX = POP(); /* 0000:12f3 pop bx */
    TR(0x012f4); CX = POP(); /* 0000:12f4 pop cx */
    TR(0x012f5); if (!ZF) goto L012fb; /* 0000:12f5 jne 0x12fb */
L012f7:
    TR(0x012f7); if (--CX) goto L012e5; /* 0000:12f7 loop 0x12e5 */
    TR(0x012f9); AL = 0; CF = 0; ZF = 1; SF = 0; OF = 0; /* 0000:12f9 xor al, al */
L012fb:
    TR(0x012fb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:12fb ret  */

/* ---- f_0000_12fc */
L012fc:
    TR(0x012fc); BX = 0x1c52; /* 0000:12fc mov bx, 0x1c52 */
    TR(0x012ff); DL = 0x3; /* 0000:12ff mov dl, 3 */
L01301:
    TR(0x01301); PUSH(0x1304); goto L00ed0; /* 0000:1301 call 0xed0 */
L01304:
    TR(0x01304); DI = AX; /* 0000:1304 mov di, ax */
    TR(0x01306); { uint16_t a_ = DI, b_ = 0x3fff; unsigned r_ = (unsigned)(a_ & b_);   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:1306 and di, 0x3fff */
    TR(0x0130a); if (ZF) goto L01323; /* 0000:130a je 0x1323 */
L0130c:
    TR(0x0130c); { uint16_t a_ = RW(ES_, DI), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:130c cmp word ptr es:[di], 0 */
    TR(0x01310); if (!ZF) goto L01323; /* 0000:1310 jne 0x1323 */
L01312:
    TR(0x01312); { uint8_t a_ = DL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ << k_) | (a_ >> (8 - k_))) : a_;     DL = r_;   } } /* 0000:1312 rol dl, 1 */
    TR(0x01314); { uint8_t a_ = DL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ << k_) | (a_ >> (8 - k_))) : a_;     DL = r_;   } } /* 0000:1314 rol dl, 1 */
    TR(0x01316); AL &= DL; /* 0000:1316 and al, dl */
    TR(0x01318); VH(0x01318); WB(ES_, DI, AL); /* 0000:1318 mov byte ptr es:[di], al */
    TR(0x0131b); VH(0x0131b); WW(DS_, BX, DI); /* 0000:131b mov word ptr [bx], di */
    TR(0x0131d); WB(DS_, (uint16_t)(BX + 0x2), DL); /* 0000:131d mov byte ptr [bx + 2], dl */
    TR(0x01320); { uint16_t a_ = BX, b_ = 0x3; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:1320 add bx, 3 */
L01323:
    TR(0x01323); if (--CX) goto L01301; /* 0000:1323 loop 0x1301 */
L01325:
    TR(0x01325); WW(DS_, BX, 0x0); /* 0000:1325 mov word ptr [bx], 0 */
    TR(0x01329); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1329 ret  */

/* ---- f_0000_132a */
L0132a:
    TR(0x0132a); DI = RW(DS_, BX); /* 0000:132a mov di, word ptr [bx] */
    TR(0x0132c); { uint16_t a_ = DI, b_ = DI; unsigned r_ = (unsigned)(a_ | b_);   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:132c or di, di */
    TR(0x0132e); if (ZF) goto L01342; /* 0000:132e je 0x1342 */
L01330:
    TR(0x01330); PUSH(0x1333); goto L00ed0; /* 0000:1330 call 0xed0 */
L01333:
    TR(0x01333); AL = RB(ES_, DI); /* 0000:1333 mov al, byte ptr es:[di] */
    TR(0x01336); AL += AH; /* 0000:1336 add al, ah */
    TR(0x01338); AL &= RB(DS_, (uint16_t)(BX + 0x2)); /* 0000:1338 and al, byte ptr [bx + 2] */
    TR(0x0133b); VH(0x0133b); WB(ES_, DI, AL); /* 0000:133b mov byte ptr es:[di], al */
    TR(0x0133e); VH(0x0133e); { uint16_t a_ = BX, b_ = 0x3; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = (r_ > 0xffff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:133e add bx, 3 */
    TR(0x01341); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1341 ret  */
L01342:
    TR(0x01342); BX = 0x1c52; /* 0000:1342 mov bx, 0x1c52 */
    TR(0x01345); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1345 ret  */

/* ---- f_0000_1346 */
L01346:
    TR(0x01346); SI++; /* 0000:1346 inc si */
L01347:
    TR(0x01347); PUSH(CX); /* 0000:1347 push cx */
    TR(0x01348); PUSH(BX); /* 0000:1348 push bx */
    TR(0x01349); PUSH(SI); /* 0000:1349 push si */
    TR(0x0134a); PUSH(DI); /* 0000:134a push di */
    TR(0x0134b); CH = 0; /* 0000:134b xor ch, ch */
L0134d:
    TR(0x0134d); CL = DL; /* 0000:134d mov cl, dl */
    TR(0x0134f); SI = DI; /* 0000:134f mov si, di */
L01351:
    TR(0x01351); VH(0x01351); while (CX) { STOSB(); CX--; } /* 0000:1351 rep stosb byte ptr es:[di], al */
L01353:
    TR(0x01353); VH(0x01353); DI = SI; /* 0000:1353 mov di, si */
    TR(0x01355); DI--; /* 0000:1355 dec di */
    TR(0x01356); PUSH(0x1359); goto L011b9; /* 0000:1356 call 0x11b9 */
L01359:
    TR(0x01359); BL--; /* 0000:1359 dec bl */
    TR(0x0135b); if ((uint8_t)BL != 0) goto L0134d; /* 0000:135b jne 0x134d */
L0135d:
    TR(0x0135d); PUSH(AX); /* 0000:135d push ax */
    TR(0x0135e); SI = 0x2105; /* 0000:135e mov si, 0x2105 */
    TR(0x01361); PUSH(0x1364); goto L00398; /* 0000:1361 call 0x398 */
L01364:
    TR(0x01364); AX = POP(); /* 0000:1364 pop ax */
    TR(0x01365); DI = POP(); /* 0000:1365 pop di */
    TR(0x01366); SI = POP(); /* 0000:1366 pop si */
    TR(0x01367); BH = 0; /* 0000:1367 xor bh, bh */
    TR(0x01369); BL = DL; /* 0000:1369 mov bl, dl */
    TR(0x0136b); DI += BX; /* 0000:136b add di, bx */
    TR(0x0136d); DI -= SI; /* 0000:136d sub di, si */
    TR(0x0136f); DI -= 0x2; /* 0000:136f sub di, 2 */
    TR(0x01372); SI |= SI; /* 0000:1372 or si, si */
    TR(0x01374); if ((uint16_t)SI == 0) goto L0137d; /* 0000:1374 je 0x137d */
L01376:
    TR(0x01376); CX = SI; /* 0000:1376 mov cx, si */
L01378:
    TR(0x01378); PUSH(0x137b); goto L011b9; /* 0000:1378 call 0x11b9 */
L0137b:
    TR(0x0137b); if (--CX) goto L01378; /* 0000:137b loop 0x1378 */
L0137d:
    TR(0x0137d); BX = POP(); /* 0000:137d pop bx */
    TR(0x0137e); CX = POP(); /* 0000:137e pop cx */
    TR(0x0137f); { uint8_t a_ = BL, b_ = BH; unsigned r_ = (unsigned)a_ + b_;   BL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:137f add bl, bh */
    TR(0x01381); if (ZF || SF != OF) goto L01389; /* 0000:1381 jle 0x1389 */
L01383:
    TR(0x01383); { uint8_t a_ = DL, b_ = DH; unsigned r_ = (unsigned)a_ + b_;   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   SF = ((r_ >> 7) & 1);   CF = (r_ > 0xff);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 7) & 1; } /* 0000:1383 add dl, dh */
    TR(0x01385); if (ZF || SF != OF) goto L01389; /* 0000:1385 jle 0x1389 */
L01387:
    TR(0x01387); if (--CX) goto L01347; /* 0000:1387 loop 0x1347 */
L01389:
    TR(0x01389); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1389 ret  */

/* ---- f_0000_138a */
L0138a:
    TR(0x0138a); DL = 0x3; /* 0000:138a mov dl, 3 */
L0138c:
    TR(0x0138c); AX = RW(DS_, BX); /* 0000:138c mov ax, word ptr [bx] */
    TR(0x0138e); SI = AX; /* 0000:138e mov si, ax */
    TR(0x01390); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ r_) & (b_ ^ r_)) >> 15) & 1; } /* 0000:1390 inc ax */
    TR(0x01391); if (ZF) goto L013c2; /* 0000:1391 je 0x13c2 */
L01393:
    TR(0x01393); PUSH(0x1396); goto L011ac; /* 0000:1393 call 0x11ac */
L01396:
    TR(0x01396); DI = RW(SS_, BP); /* 0000:1396 mov di, word ptr [bp] */
    TR(0x01399); DI += 0x4; /* 0000:1399 add di, 4 */
L0139c:
    TR(0x0139c); PUSH(CX); /* 0000:139c push cx */
L0139d:
    TR(0x0139d); DH = 0x4; /* 0000:139d mov dh, 4 */
    TR(0x0139f); AL = RB(DS_, DI); /* 0000:139f mov al, byte ptr [di] */
L013a1:
    TR(0x013a1); /* 0000:13a1 test dl, al */
    TR(0x013a3); if ((uint8_t)(DL & AL) == 0) goto L013a7; /* 0000:13a3 je 0x13a7 */
L013a5:
    TR(0x013a5); AL |= DL; /* 0000:13a5 or al, dl */
L013a7:
    TR(0x013a7); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 0000:13a7 ror al, 1 */
    TR(0x013a9); { uint8_t a_ = AL; unsigned n_ = 1 & 0x1f, k_ = n_ % 8;   if (n_) { uint8_t r_ = k_ ? (uint8_t)((a_ >> k_) | (a_ << (8 - k_))) : a_;     AL = r_;   } } /* 0000:13a9 ror al, 1 */
    TR(0x013ab); DH--; /* 0000:13ab dec dh */
    TR(0x013ad); if ((uint8_t)DH != 0) goto L013a1; /* 0000:13ad jne 0x13a1 */
L013af:
    TR(0x013af); WB(DS_, SI, AL); /* 0000:13af mov byte ptr [si], al */
    TR(0x013b1); SI++; /* 0000:13b1 inc si */
    TR(0x013b2); DI++; /* 0000:13b2 inc di */
    TR(0x013b3); if (--CX) goto L0139d; /* 0000:13b3 loop 0x139d */
L013b5:
    TR(0x013b5); CX = POP(); /* 0000:13b5 pop cx */
    TR(0x013b6); AH--; /* 0000:13b6 dec ah */
    TR(0x013b8); if ((uint8_t)AH != 0) goto L0139c; /* 0000:13b8 jne 0x139c */
L013ba:
    TR(0x013ba); BP += 0x2; /* 0000:13ba add bp, 2 */
    TR(0x013bd); { uint16_t a_ = BX, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:13bd add bx, 2 */
    TR(0x013c0); goto L0138c; /* 0000:13c0 jmp 0x138c */
L013c2:
    TR(0x013c2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:13c2 ret  */

dispatch:
    switch (jkey) {
    case 0x00000: goto L00000;
    case 0x00006: goto L00006;
    case 0x00009: goto L00009;
    case 0x00017: goto L00017;
    case 0x00019: goto L00019;
    case 0x00090: goto L00090;
    case 0x00091: goto L00091;
    case 0x00094: goto L00094;
    case 0x000a7: goto L000a7;
    case 0x000b9: goto L000b9;
    case 0x000bf: goto L000bf;
    case 0x000c4: goto L000c4;
    case 0x000c5: goto L000c5;
    case 0x000c6: goto L000c6;
    case 0x000cd: goto L000cd;
    case 0x000d2: goto L000d2;
    case 0x000d8: goto L000d8;
    case 0x000ee: goto L000ee;
    case 0x000f4: goto L000f4;
    case 0x000fa: goto L000fa;
    case 0x00108: goto L00108;
    case 0x00118: goto L00118;
    case 0x00127: goto L00127;
    case 0x00135: goto L00135;
    case 0x00137: goto L00137;
    case 0x0013b: goto L0013b;
    case 0x0013e: goto L0013e;
    case 0x00141: goto L00141;
    case 0x00144: goto L00144;
    case 0x00148: goto L00148;
    case 0x0014b: goto L0014b;
    case 0x0014d: goto L0014d;
    case 0x00152: goto L00152;
    case 0x00157: goto L00157;
    case 0x0015d: goto L0015d;
    case 0x00161: goto L00161;
    case 0x00167: goto L00167;
    case 0x0016a: goto L0016a;
    case 0x0016c: goto L0016c;
    case 0x00171: goto L00171;
    case 0x00174: goto L00174;
    case 0x00178: goto L00178;
    case 0x0017d: goto L0017d;
    case 0x00185: goto L00185;
    case 0x0018b: goto L0018b;
    case 0x00190: goto L00190;
    case 0x00191: goto L00191;
    case 0x00194: goto L00194;
    case 0x00197: goto L00197;
    case 0x00199: goto L00199;
    case 0x0019f: goto L0019f;
    case 0x001a4: goto L001a4;
    case 0x001aa: goto L001aa;
    case 0x001ae: goto L001ae;
    case 0x001b8: goto L001b8;
    case 0x001bb: goto L001bb;
    case 0x001c5: goto L001c5;
    case 0x001ce: goto L001ce;
    case 0x001d8: goto L001d8;
    case 0x001de: goto L001de;
    case 0x001e1: goto L001e1;
    case 0x001e4: goto L001e4;
    case 0x001e6: goto L001e6;
    case 0x001e9: goto L001e9;
    case 0x001ed: goto L001ed;
    case 0x001f0: goto L001f0;
    case 0x001f6: goto L001f6;
    case 0x001f9: goto L001f9;
    case 0x001fe: goto L001fe;
    case 0x00201: goto L00201;
    case 0x00206: goto L00206;
    case 0x00209: goto L00209;
    case 0x0020c: goto L0020c;
    case 0x00211: goto L00211;
    case 0x00214: goto L00214;
    case 0x0021b: goto L0021b;
    case 0x00222: goto L00222;
    case 0x00229: goto L00229;
    case 0x0022c: goto L0022c;
    case 0x0022f: goto L0022f;
    case 0x00231: goto L00231;
    case 0x00234: goto L00234;
    case 0x00237: goto L00237;
    case 0x00239: goto L00239;
    case 0x0023c: goto L0023c;
    case 0x0023f: goto L0023f;
    case 0x00242: goto L00242;
    case 0x00245: goto L00245;
    case 0x00248: goto L00248;
    case 0x0024b: goto L0024b;
    case 0x0024e: goto L0024e;
    case 0x00250: goto L00250;
    case 0x00254: goto L00254;
    case 0x00257: goto L00257;
    case 0x0025c: goto L0025c;
    case 0x0025f: goto L0025f;
    case 0x00262: goto L00262;
    case 0x0026c: goto L0026c;
    case 0x0026e: goto L0026e;
    case 0x00274: goto L00274;
    case 0x0027b: goto L0027b;
    case 0x00280: goto L00280;
    case 0x00283: goto L00283;
    case 0x00286: goto L00286;
    case 0x00289: goto L00289;
    case 0x0028f: goto L0028f;
    case 0x00296: goto L00296;
    case 0x00299: goto L00299;
    case 0x002a0: goto L002a0;
    case 0x002a3: goto L002a3;
    case 0x002aa: goto L002aa;
    case 0x002ad: goto L002ad;
    case 0x002b2: goto L002b2;
    case 0x002ed: goto L002ed;
    case 0x002ee: goto L002ee;
    case 0x002f3: goto L002f3;
    case 0x002f5: goto L002f5;
    case 0x002fc: goto L002fc;
    case 0x00313: goto L00313;
    case 0x00314: goto L00314;
    case 0x0031a: goto L0031a;
    case 0x00326: goto L00326;
    case 0x0032c: goto L0032c;
    case 0x00341: goto L00341;
    case 0x00343: goto L00343;
    case 0x00345: goto L00345;
    case 0x0034e: goto L0034e;
    case 0x0035a: goto L0035a;
    case 0x00361: goto L00361;
    case 0x0036e: goto L0036e;
    case 0x00375: goto L00375;
    case 0x0037c: goto L0037c;
    case 0x00397: goto L00397;
    case 0x00398: goto L00398;
    case 0x0039b: goto L0039b;
    case 0x003a2: goto L003a2;
    case 0x003a3: goto L003a3;
    case 0x003aa: goto L003aa;
    case 0x003ab: goto L003ab;
    case 0x003b4: goto L003b4;
    case 0x003ba: goto L003ba;
    case 0x003bd: goto L003bd;
    case 0x003c9: goto L003c9;
    case 0x003cc: goto L003cc;
    case 0x003d9: goto L003d9;
    case 0x003df: goto L003df;
    case 0x003e6: goto L003e6;
    case 0x003ec: goto L003ec;
    case 0x003f3: goto L003f3;
    case 0x003f9: goto L003f9;
    case 0x00400: goto L00400;
    case 0x00406: goto L00406;
    case 0x0040b: goto L0040b;
    case 0x0040d: goto L0040d;
    case 0x00413: goto L00413;
    case 0x0041e: goto L0041e;
    case 0x00424: goto L00424;
    case 0x0042b: goto L0042b;
    case 0x00431: goto L00431;
    case 0x0043c: goto L0043c;
    case 0x00442: goto L00442;
    case 0x0044a: goto L0044a;
    case 0x0044d: goto L0044d;
    case 0x00450: goto L00450;
    case 0x00453: goto L00453;
    case 0x00464: goto L00464;
    case 0x00467: goto L00467;
    case 0x0046a: goto L0046a;
    case 0x0046d: goto L0046d;
    case 0x00470: goto L00470;
    case 0x00473: goto L00473;
    case 0x00476: goto L00476;
    case 0x00479: goto L00479;
    case 0x0047c: goto L0047c;
    case 0x0047f: goto L0047f;
    case 0x00490: goto L00490;
    case 0x00493: goto L00493;
    case 0x0049e: goto L0049e;
    case 0x004a5: goto L004a5;
    case 0x004ac: goto L004ac;
    case 0x004af: goto L004af;
    case 0x004b2: goto L004b2;
    case 0x004b5: goto L004b5;
    case 0x004bb: goto L004bb;
    case 0x004be: goto L004be;
    case 0x004cc: goto L004cc;
    case 0x004cd: goto L004cd;
    case 0x004e3: goto L004e3;
    case 0x004e9: goto L004e9;
    case 0x00504: goto L00504;
    case 0x00507: goto L00507;
    case 0x0050d: goto L0050d;
    case 0x0050e: goto L0050e;
    case 0x00518: goto L00518;
    case 0x00524: goto L00524;
    case 0x00529: goto L00529;
    case 0x00532: goto L00532;
    case 0x00537: goto L00537;
    case 0x00541: goto L00541;
    case 0x00544: goto L00544;
    case 0x0054b: goto L0054b;
    case 0x00558: goto L00558;
    case 0x0055b: goto L0055b;
    case 0x00561: goto L00561;
    case 0x0056e: goto L0056e;
    case 0x00570: goto L00570;
    case 0x00572: goto L00572;
    case 0x00581: goto L00581;
    case 0x0058d: goto L0058d;
    case 0x00596: goto L00596;
    case 0x00598: goto L00598;
    case 0x0059a: goto L0059a;
    case 0x005a0: goto L005a0;
    case 0x005a5: goto L005a5;
    case 0x005b1: goto L005b1;
    case 0x005b7: goto L005b7;
    case 0x005c0: goto L005c0;
    case 0x005d3: goto L005d3;
    case 0x005d6: goto L005d6;
    case 0x005d9: goto L005d9;
    case 0x005df: goto L005df;
    case 0x005e2: goto L005e2;
    case 0x005e3: goto L005e3;
    case 0x005ea: goto L005ea;
    case 0x005eb: goto L005eb;
    case 0x005fa: goto L005fa;
    case 0x00600: goto L00600;
    case 0x00606: goto L00606;
    case 0x0060c: goto L0060c;
    case 0x00611: goto L00611;
    case 0x00614: goto L00614;
    case 0x00625: goto L00625;
    case 0x00628: goto L00628;
    case 0x0062b: goto L0062b;
    case 0x0062e: goto L0062e;
    case 0x00631: goto L00631;
    case 0x00634: goto L00634;
    case 0x0063a: goto L0063a;
    case 0x0063d: goto L0063d;
    case 0x00640: goto L00640;
    case 0x00641: goto L00641;
    case 0x0064c: goto L0064c;
    case 0x00658: goto L00658;
    case 0x0066f: goto L0066f;
    case 0x00676: goto L00676;
    case 0x00677: goto L00677;
    case 0x00681: goto L00681;
    case 0x006b5: goto L006b5;
    case 0x006c6: goto L006c6;
    case 0x006d9: goto L006d9;
    case 0x006de: goto L006de;
    case 0x006e7: goto L006e7;
    case 0x006e9: goto L006e9;
    case 0x006fe: goto L006fe;
    case 0x00708: goto L00708;
    case 0x00710: goto L00710;
    case 0x00719: goto L00719;
    case 0x00720: goto L00720;
    case 0x0072a: goto L0072a;
    case 0x00733: goto L00733;
    case 0x00734: goto L00734;
    case 0x00747: goto L00747;
    case 0x0074d: goto L0074d;
    case 0x00756: goto L00756;
    case 0x0075f: goto L0075f;
    case 0x0076d: goto L0076d;
    case 0x00777: goto L00777;
    case 0x0078b: goto L0078b;
    case 0x0078e: goto L0078e;
    case 0x007a8: goto L007a8;
    case 0x007ab: goto L007ab;
    case 0x007ac: goto L007ac;
    case 0x007ba: goto L007ba;
    case 0x007be: goto L007be;
    case 0x007c5: goto L007c5;
    case 0x007c6: goto L007c6;
    case 0x007d3: goto L007d3;
    case 0x007d7: goto L007d7;
    case 0x007e2: goto L007e2;
    case 0x007f7: goto L007f7;
    case 0x0080b: goto L0080b;
    case 0x00816: goto L00816;
    case 0x0081c: goto L0081c;
    case 0x0082d: goto L0082d;
    case 0x00830: goto L00830;
    case 0x00833: goto L00833;
    case 0x00836: goto L00836;
    case 0x00839: goto L00839;
    case 0x0083c: goto L0083c;
    case 0x00854: goto L00854;
    case 0x00857: goto L00857;
    case 0x00860: goto L00860;
    case 0x00866: goto L00866;
    case 0x0086f: goto L0086f;
    case 0x0087c: goto L0087c;
    case 0x0087d: goto L0087d;
    case 0x00884: goto L00884;
    case 0x008a8: goto L008a8;
    case 0x008aa: goto L008aa;
    case 0x008c6: goto L008c6;
    case 0x008c9: goto L008c9;
    case 0x008cb: goto L008cb;
    case 0x008d9: goto L008d9;
    case 0x008dd: goto L008dd;
    case 0x008de: goto L008de;
    case 0x008e7: goto L008e7;
    case 0x008f6: goto L008f6;
    case 0x008f9: goto L008f9;
    case 0x008ff: goto L008ff;
    case 0x00916: goto L00916;
    case 0x00918: goto L00918;
    case 0x0091b: goto L0091b;
    case 0x0091e: goto L0091e;
    case 0x0092a: goto L0092a;
    case 0x00930: goto L00930;
    case 0x00937: goto L00937;
    case 0x00938: goto L00938;
    case 0x00941: goto L00941;
    case 0x00947: goto L00947;
    case 0x00948: goto L00948;
    case 0x0094f: goto L0094f;
    case 0x00956: goto L00956;
    case 0x00959: goto L00959;
    case 0x00963: goto L00963;
    case 0x0096a: goto L0096a;
    case 0x00972: goto L00972;
    case 0x00977: goto L00977;
    case 0x0097d: goto L0097d;
    case 0x00987: goto L00987;
    case 0x009a9: goto L009a9;
    case 0x009c0: goto L009c0;
    case 0x009c3: goto L009c3;
    case 0x009cc: goto L009cc;
    case 0x009d8: goto L009d8;
    case 0x009de: goto L009de;
    case 0x009e5: goto L009e5;
    case 0x009e8: goto L009e8;
    case 0x009fa: goto L009fa;
    case 0x00a08: goto L00a08;
    case 0x00a13: goto L00a13;
    case 0x00a25: goto L00a25;
    case 0x00a28: goto L00a28;
    case 0x00a3a: goto L00a3a;
    case 0x00a43: goto L00a43;
    case 0x00a47: goto L00a47;
    case 0x00a48: goto L00a48;
    case 0x00a49: goto L00a49;
    case 0x00a4b: goto L00a4b;
    case 0x00a4e: goto L00a4e;
    case 0x00a5f: goto L00a5f;
    case 0x00a62: goto L00a62;
    case 0x00a67: goto L00a67;
    case 0x00a6a: goto L00a6a;
    case 0x00a6d: goto L00a6d;
    case 0x00a72: goto L00a72;
    case 0x00a75: goto L00a75;
    case 0x00a78: goto L00a78;
    case 0x00a7b: goto L00a7b;
    case 0x00a82: goto L00a82;
    case 0x00a8a: goto L00a8a;
    case 0x00a8c: goto L00a8c;
    case 0x00a92: goto L00a92;
    case 0x00aa1: goto L00aa1;
    case 0x00aab: goto L00aab;
    case 0x00ab9: goto L00ab9;
    case 0x00ac8: goto L00ac8;
    case 0x00adb: goto L00adb;
    case 0x00adc: goto L00adc;
    case 0x00ae4: goto L00ae4;
    case 0x00ae5: goto L00ae5;
    case 0x00aea: goto L00aea;
    case 0x00aef: goto L00aef;
    case 0x00af8: goto L00af8;
    case 0x00afa: goto L00afa;
    case 0x00aff: goto L00aff;
    case 0x00b02: goto L00b02;
    case 0x00b10: goto L00b10;
    case 0x00b13: goto L00b13;
    case 0x00b16: goto L00b16;
    case 0x00b19: goto L00b19;
    case 0x00b1f: goto L00b1f;
    case 0x00b22: goto L00b22;
    case 0x00b32: goto L00b32;
    case 0x00b41: goto L00b41;
    case 0x00b4d: goto L00b4d;
    case 0x00b53: goto L00b53;
    case 0x00b57: goto L00b57;
    case 0x00b60: goto L00b60;
    case 0x00b6a: goto L00b6a;
    case 0x00b6b: goto L00b6b;
    case 0x00b72: goto L00b72;
    case 0x00b75: goto L00b75;
    case 0x00b7c: goto L00b7c;
    case 0x00b87: goto L00b87;
    case 0x00b89: goto L00b89;
    case 0x00b8d: goto L00b8d;
    case 0x00b96: goto L00b96;
    case 0x00b98: goto L00b98;
    case 0x00b9c: goto L00b9c;
    case 0x00ba2: goto L00ba2;
    case 0x00ba8: goto L00ba8;
    case 0x00bae: goto L00bae;
    case 0x00bb6: goto L00bb6;
    case 0x00bbf: goto L00bbf;
    case 0x00bcc: goto L00bcc;
    case 0x00bdb: goto L00bdb;
    case 0x00bdc: goto L00bdc;
    case 0x00be1: goto L00be1;
    case 0x00be3: goto L00be3;
    case 0x00be4: goto L00be4;
    case 0x00be7: goto L00be7;
    case 0x00bf3: goto L00bf3;
    case 0x00bf9: goto L00bf9;
    case 0x00c00: goto L00c00;
    case 0x00c06: goto L00c06;
    case 0x00c0c: goto L00c0c;
    case 0x00c11: goto L00c11;
    case 0x00c14: goto L00c14;
    case 0x00c25: goto L00c25;
    case 0x00c28: goto L00c28;
    case 0x00c2b: goto L00c2b;
    case 0x00c2e: goto L00c2e;
    case 0x00c31: goto L00c31;
    case 0x00c36: goto L00c36;
    case 0x00c37: goto L00c37;
    case 0x00c3c: goto L00c3c;
    case 0x00c3d: goto L00c3d;
    case 0x00c43: goto L00c43;
    case 0x00c4c: goto L00c4c;
    case 0x00c51: goto L00c51;
    case 0x00c54: goto L00c54;
    case 0x00c5e: goto L00c5e;
    case 0x00c71: goto L00c71;
    case 0x00c74: goto L00c74;
    case 0x00c7c: goto L00c7c;
    case 0x00c7f: goto L00c7f;
    case 0x00c81: goto L00c81;
    case 0x00c83: goto L00c83;
    case 0x00c87: goto L00c87;
    case 0x00c91: goto L00c91;
    case 0x00c95: goto L00c95;
    case 0x00c99: goto L00c99;
    case 0x00c9d: goto L00c9d;
    case 0x00ca1: goto L00ca1;
    case 0x00cbc: goto L00cbc;
    case 0x00cbe: goto L00cbe;
    case 0x00cbf: goto L00cbf;
    case 0x00cc3: goto L00cc3;
    case 0x00cca: goto L00cca;
    case 0x00e36: goto L00e36;
    case 0x00e67: goto L00e67;
    case 0x00e77: goto L00e77;
    case 0x00e7e: goto L00e7e;
    case 0x00e89: goto L00e89;
    case 0x00e8e: goto L00e8e;
    case 0x00e90: goto L00e90;
    case 0x00e91: goto L00e91;
    case 0x00e92: goto L00e92;
    case 0x00e99: goto L00e99;
    case 0x00ea2: goto L00ea2;
    case 0x00ea3: goto L00ea3;
    case 0x00eac: goto L00eac;
    case 0x00eb3: goto L00eb3;
    case 0x00eb4: goto L00eb4;
    case 0x00eb5: goto L00eb5;
    case 0x00ebc: goto L00ebc;
    case 0x00ec1: goto L00ec1;
    case 0x00ec5: goto L00ec5;
    case 0x00ec8: goto L00ec8;
    case 0x00ed0: goto L00ed0;
    case 0x00ee9: goto L00ee9;
    case 0x00eed: goto L00eed;
    case 0x00ef5: goto L00ef5;
    case 0x00f00: goto L00f00;
    case 0x00f07: goto L00f07;
    case 0x00f0b: goto L00f0b;
    case 0x00f1a: goto L00f1a;
    case 0x00f1e: goto L00f1e;
    case 0x00f20: goto L00f20;
    case 0x00f22: goto L00f22;
    case 0x00f2c: goto L00f2c;
    case 0x00f3d: goto L00f3d;
    case 0x00f54: goto L00f54;
    case 0x00f6b: goto L00f6b;
    case 0x00f6d: goto L00f6d;
    case 0x00f6f: goto L00f6f;
    case 0x00f71: goto L00f71;
    case 0x00f74: goto L00f74;
    case 0x00f76: goto L00f76;
    case 0x00f77: goto L00f77;
    case 0x00f78: goto L00f78;
    case 0x00f7e: goto L00f7e;
    case 0x00f82: goto L00f82;
    case 0x00f8a: goto L00f8a;
    case 0x00f8c: goto L00f8c;
    case 0x00f8d: goto L00f8d;
    case 0x00f8f: goto L00f8f;
    case 0x00f91: goto L00f91;
    case 0x00f95: goto L00f95;
    case 0x00f9d: goto L00f9d;
    case 0x00fa1: goto L00fa1;
    case 0x00fac: goto L00fac;
    case 0x00fb1: goto L00fb1;
    case 0x00fc5: goto L00fc5;
    case 0x00fca: goto L00fca;
    case 0x00fcf: goto L00fcf;
    case 0x00fd3: goto L00fd3;
    case 0x00fd5: goto L00fd5;
    case 0x00fd7: goto L00fd7;
    case 0x00fe9: goto L00fe9;
    case 0x00feb: goto L00feb;
    case 0x00ff1: goto L00ff1;
    case 0x00ff2: goto L00ff2;
    case 0x01004: goto L01004;
    case 0x01008: goto L01008;
    case 0x0100f: goto L0100f;
    case 0x01010: goto L01010;
    case 0x01013: goto L01013;
    case 0x01017: goto L01017;
    case 0x01019: goto L01019;
    case 0x0101d: goto L0101d;
    case 0x0101f: goto L0101f;
    case 0x01020: goto L01020;
    case 0x01023: goto L01023;
    case 0x01024: goto L01024;
    case 0x0102d: goto L0102d;
    case 0x01035: goto L01035;
    case 0x0103d: goto L0103d;
    case 0x01042: goto L01042;
    case 0x01046: goto L01046;
    case 0x0104a: goto L0104a;
    case 0x01054: goto L01054;
    case 0x0105d: goto L0105d;
    case 0x0105f: goto L0105f;
    case 0x01061: goto L01061;
    case 0x01063: goto L01063;
    case 0x01065: goto L01065;
    case 0x01069: goto L01069;
    case 0x0107a: goto L0107a;
    case 0x0107d: goto L0107d;
    case 0x01090: goto L01090;
    case 0x01093: goto L01093;
    case 0x01096: goto L01096;
    case 0x0109a: goto L0109a;
    case 0x010a0: goto L010a0;
    case 0x010a2: goto L010a2;
    case 0x010a5: goto L010a5;
    case 0x010ab: goto L010ab;
    case 0x010af: goto L010af;
    case 0x010b1: goto L010b1;
    case 0x010b5: goto L010b5;
    case 0x010b8: goto L010b8;
    case 0x010bd: goto L010bd;
    case 0x010bf: goto L010bf;
    case 0x010c3: goto L010c3;
    case 0x010cb: goto L010cb;
    case 0x010cf: goto L010cf;
    case 0x010d5: goto L010d5;
    case 0x010d7: goto L010d7;
    case 0x010da: goto L010da;
    case 0x010de: goto L010de;
    case 0x010e3: goto L010e3;
    case 0x010e9: goto L010e9;
    case 0x010f3: goto L010f3;
    case 0x010f5: goto L010f5;
    case 0x010f7: goto L010f7;
    case 0x010f9: goto L010f9;
    case 0x01100: goto L01100;
    case 0x01104: goto L01104;
    case 0x0110a: goto L0110a;
    case 0x01110: goto L01110;
    case 0x01114: goto L01114;
    case 0x0111e: goto L0111e;
    case 0x01120: goto L01120;
    case 0x01123: goto L01123;
    case 0x01125: goto L01125;
    case 0x0112c: goto L0112c;
    case 0x01130: goto L01130;
    case 0x01137: goto L01137;
    case 0x0113d: goto L0113d;
    case 0x0113f: goto L0113f;
    case 0x01141: goto L01141;
    case 0x01143: goto L01143;
    case 0x0114a: goto L0114a;
    case 0x0114e: goto L0114e;
    case 0x01152: goto L01152;
    case 0x01156: goto L01156;
    case 0x01159: goto L01159;
    case 0x0115b: goto L0115b;
    case 0x0115c: goto L0115c;
    case 0x01160: goto L01160;
    case 0x01162: goto L01162;
    case 0x01169: goto L01169;
    case 0x0116d: goto L0116d;
    case 0x0116f: goto L0116f;
    case 0x01177: goto L01177;
    case 0x0117b: goto L0117b;
    case 0x01180: goto L01180;
    case 0x01185: goto L01185;
    case 0x01189: goto L01189;
    case 0x0118d: goto L0118d;
    case 0x01191: goto L01191;
    case 0x01193: goto L01193;
    case 0x01195: goto L01195;
    case 0x0119b: goto L0119b;
    case 0x011a2: goto L011a2;
    case 0x011a6: goto L011a6;
    case 0x011ac: goto L011ac;
    case 0x011b9: goto L011b9;
    case 0x011c3: goto L011c3;
    case 0x011c6: goto L011c6;
    case 0x011c7: goto L011c7;
    case 0x011d1: goto L011d1;
    case 0x011d4: goto L011d4;
    case 0x011e0: goto L011e0;
    case 0x011ed: goto L011ed;
    case 0x011f0: goto L011f0;
    case 0x011f9: goto L011f9;
    case 0x01202: goto L01202;
    case 0x0120b: goto L0120b;
    case 0x01210: goto L01210;
    case 0x01219: goto L01219;
    case 0x01229: goto L01229;
    case 0x0122f: goto L0122f;
    case 0x0123e: goto L0123e;
    case 0x01247: goto L01247;
    case 0x01248: goto L01248;
    case 0x01252: goto L01252;
    case 0x01259: goto L01259;
    case 0x0125e: goto L0125e;
    case 0x01268: goto L01268;
    case 0x0126e: goto L0126e;
    case 0x0127a: goto L0127a;
    case 0x01280: goto L01280;
    case 0x01284: goto L01284;
    case 0x0128f: goto L0128f;
    case 0x01296: goto L01296;
    case 0x0129e: goto L0129e;
    case 0x012a6: goto L012a6;
    case 0x012bc: goto L012bc;
    case 0x012c7: goto L012c7;
    case 0x012d0: goto L012d0;
    case 0x012d6: goto L012d6;
    case 0x012dc: goto L012dc;
    case 0x012df: goto L012df;
    case 0x012e5: goto L012e5;
    case 0x012e9: goto L012e9;
    case 0x012eb: goto L012eb;
    case 0x012ef: goto L012ef;
    case 0x012f3: goto L012f3;
    case 0x012f7: goto L012f7;
    case 0x012fb: goto L012fb;
    case 0x012fc: goto L012fc;
    case 0x01301: goto L01301;
    case 0x01304: goto L01304;
    case 0x0130c: goto L0130c;
    case 0x01312: goto L01312;
    case 0x01323: goto L01323;
    case 0x01325: goto L01325;
    case 0x0132a: goto L0132a;
    case 0x01330: goto L01330;
    case 0x01333: goto L01333;
    case 0x01342: goto L01342;
    case 0x01346: goto L01346;
    case 0x01347: goto L01347;
    case 0x0134d: goto L0134d;
    case 0x01351: goto L01351;
    case 0x01353: goto L01353;
    case 0x01359: goto L01359;
    case 0x0135d: goto L0135d;
    case 0x01364: goto L01364;
    case 0x01376: goto L01376;
    case 0x01378: goto L01378;
    case 0x0137b: goto L0137b;
    case 0x0137d: goto L0137d;
    case 0x01383: goto L01383;
    case 0x01387: goto L01387;
    case 0x01389: goto L01389;
    case 0x0138a: goto L0138a;
    case 0x0138c: goto L0138c;
    case 0x01393: goto L01393;
    case 0x01396: goto L01396;
    case 0x0139c: goto L0139c;
    case 0x0139d: goto L0139d;
    case 0x013a1: goto L013a1;
    case 0x013a5: goto L013a5;
    case 0x013a7: goto L013a7;
    case 0x013af: goto L013af;
    case 0x013b5: goto L013b5;
    case 0x013ba: goto L013ba;
    case 0x013c2: goto L013c2;
    }
    if (jkey == KEY(PSPSEG, 0)) return;          /* retf to PSP:0000 (int 20h) */
    jkey = sc_unknown(jkey);
    goto dispatch;
}
