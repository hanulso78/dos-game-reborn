/* ttcode.c - CTETRIS.EXE code segment translated by tools/asm2c.py (do not edit) */
#include "cpu.h"
#include "ttcode.h"
#include "ttvars.h"

/* 0014 tt_main: start: joystick question, load pictures, title -> play */
void tt_main(void)
{
    FTRACE(0x0014);
    CYC(148);
    PUSH(DS_);                                                   /* 0014 push ds */
    AX = 0;                                                      /* 0015 xor ax, ax */
    PUSH(AX);                                                    /* 0017 push ax */
    PUSH(DS_);                                                   /* 0018 push ds */
    AX = SEG(SEG_DATA);                                          /* 0019 mov ax, 0xd */
    DS_ = AX;                                                    /* 001c mov ds, ax */
    CX = 0;                                                      /* 001e xor cx, cx */
    DH = 0x18;                                                   /* 0020 mov dh, 0x18 */
    DL = 0x4f;                                                   /* 0022 mov dl, 0x4f */
    BH = 0;                                                      /* 0024 xor bh, bh */
    AL = 0;                                                      /* 0026 xor al, al */
    AH = 0x6;                                                    /* 0028 mov ah, 6 */
    int10();                                                     /* 002a int 0x10 */
    CYC(75);
    AX = 0x1;                                                    /* 002c mov ax, 1 */
    int10();                                                     /* 002f int 0x10 */
    CYC(79);
    DX = 0xd;                                                    /* 0031 mov dx, 0xd */
    AH = 0x9;                                                    /* 0034 mov ah, 9 */
    int21();                                                     /* 0036 int 0x21 */
    CYC(79);
    DX = 0x9;                                                    /* 0038 mov dx, 9 */
    AH = 0xa;                                                    /* 003b mov ah, 0xa */
    int21();                                                     /* 003d int 0x21 */
    CYC(29);
    AH = RB(DS_, 0xb);                                           /* 003f mov ah, byte ptr [0xb] */
                                                                 /* 0043 cmp ah, 0x79 */
    if (AH != 0x79) goto L004b;                                  /* 0046 jne 0x4b */
    CYC(15);
    goto L0058;                                                  /* 0048 jmp 0x58 */
L004b:
    CYC(15);                                                     /* 004b cmp ah, 0x59 */
    if (AH == 0x59) goto L0058;                                  /* 004e je 0x58 */
    CYC(29);
    WB(DS_, 0x8, 0x0);                                           /* 0050 mov byte ptr [8], 0 */
    goto L005d;                                                  /* 0055 jmp 0x5d */
L0058:
    CYC(14);
    WB(DS_, 0x8, 0x1);                                           /* 0058 mov byte ptr [8], 1 */
L005d:
    CYC(23);
    PUSH(0x0060); measure_cpu();                                 /* 005d call 0x42e */
    CYC(79);
    BX = 0xa8c;                                                  /* 0060 mov bx, 0xa8c */
    AH = 0x4a;                                                   /* 0063 mov ah, 0x4a */
    int21();                                                     /* 0065 int 0x21 */
    CYC(37);
    WB(DS_, 0x5de4, 0x0);                                        /* 0067 mov byte ptr [0x5de4], 0 */
    PUSH(0x006f); alloc_blocks();                                /* 006c call 0x4cf */
    CYC(36);                                                     /* 006f cmp byte ptr [0x5d48], 1 */
    if (RB(DS_, 0x5d48) != 0x1) goto L0079;                      /* 0074 jne 0x79 */
    CYC(15);
    goto L0233;                                                  /* 0076 jmp 0x233 */
L0079:
    CYC(23);
    PUSH(0x007c); load_backgrounds();                            /* 0079 call 0x46d */
    CYC(99);
    AX = SEG(SEG_CMDL);                                          /* 007c mov ax, 5 */
    ES_ = AX;                                                    /* 007f mov es, ax */
    DS_ = POP();                                                 /* 0081 pop ds */
    SI = 0x80;                                                   /* 0082 mov si, 0x80 */
    DI = 0x0;                                                    /* 0085 mov di, 0 */
    CX = 0x80;                                                   /* 0088 mov cx, 0x80 */
    rep_movsb(DS_);                                              /* 008b rep movsb byte ptr es:[di], byte ptr [si] */
    AX = SEG(SEG_DATA);                                          /* 008d mov ax, 0xd */
    DS_ = AX;                                                    /* 0090 mov ds, ax */
    WB(CS_, 0x0, 0x0);                                           /* 0092 mov byte ptr cs:[0], 0 */
                                                                 /* 0098 cmp byte ptr es:[0], 2 */
    if (RB(ES_, 0x0) != 0x2) goto L00bc;                         /* 009e jne 0xbc */
    CYC(36);                                                     /* 00a0 cmp byte ptr es:[2], 0x48 */
    if (RB(ES_, 0x2) == 0x48) goto L00b0;                        /* 00a6 je 0xb0 */
    CYC(36);                                                     /* 00a8 cmp byte ptr es:[2], 0x68 */
    if (RB(ES_, 0x2) != 0x68) goto L00bc;                        /* 00ae jne 0xbc */
L00b0:
    CYC(37);
    WB(CS_, 0x0, 0x1);                                           /* 00b0 mov byte ptr cs:[0], 1 */
    PUSH(0x00b9); hercules_init();                               /* 00b6 call 0x618 */
    CYC(15);
    goto L00db;                                                  /* 00b9 jmp 0xdb */
L00bc:
    CYC(65);
    WB(DS_, 0x5d47, 0x0);                                        /* 00bc mov byte ptr [0x5d47], 0 */
    WB(DS_, 0x5d48, 0x0);                                        /* 00c1 mov byte ptr [0x5d48], 0 */
    AX = 0xf000;                                                 /* 00c6 mov ax, 0xf000 */
    ES_ = AX;                                                    /* 00c9 mov es, ax */
    AL = RB(ES_, 0xfffe);                                        /* 00cb mov al, byte ptr es:[0xfffe] */
                                                                 /* 00cf cmp al, 0xfd */
    if (AL != 0xfd) goto L00d8;                                  /* 00d1 jne 0xd8 */
    CYC(14);
    WB(DS_, 0x5d47, 0x1);                                        /* 00d3 mov byte ptr [0x5d47], 1 */
L00d8:
    CYC(23);
    PUSH(0x00db); video_init();                                  /* 00d8 call 0x1cea */
L00db:
    CYC(23);
    PUSH(0x00de); numlock_on();                                  /* 00db call 0x13fd */
    CYC(48);
    AX = SEG(SEG_DATA);                                          /* 00de mov ax, 0xd */
    ES_ = AX;                                                    /* 00e1 mov es, ax */
    DS_ = AX;                                                    /* 00e3 mov ds, ax */
                                                                 /* 00e5 cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L015a;                         /* 00ea je 0x15a */
    CYC(15);
    DX = 0x201;                                                  /* 00ec mov dx, 0x201 */
    SI = 0x8;                                                    /* 00ef mov si, 8 */
    BX = 0;                                                      /* 00f2 xor bx, bx */
    AH = 0x1;                                                    /* 00f4 mov ah, 1 */
L00f6:
    CYC(23);
    PUSH(0x00f9); joy_axis();                                    /* 00f6 call 0x25a */
    CYC(18);
    BX += CX;                                                    /* 00f9 add bx, cx */
    SI--;                                                        /* 00fb dec si */
    if ((uint16_t)SI != 0) goto L00f6;                           /* 00fc jne 0xf6 */
    CYC(38);
    BX >>= 1;                                                    /* 00fe shr bx, 1 */
    BX >>= 1;                                                    /* 0100 shr bx, 1 */
    { uint16_t a_ = BX; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ >> n_;
        BX = (uint16_t)r_;
        CF = (a_ >> (n_ - 1)) & 1;
      }
    }                                                            /* 0102 shr bx, 1 */
    { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;
      BX = (uint16_t)r_;
    }                                                            /* 0104 adc bx, 0 */
    WW(DS_, 0x4, BX);                                            /* 0107 mov word ptr [4], bx */
    SI = 0x8;                                                    /* 010b mov si, 8 */
    BX = 0;                                                      /* 010e xor bx, bx */
    AH = 0x2;                                                    /* 0110 mov ah, 2 */
L0112:
    CYC(23);
    PUSH(0x0115); joy_axis();                                    /* 0112 call 0x25a */
    CYC(18);
    BX += CX;                                                    /* 0115 add bx, cx */
    SI--;                                                        /* 0117 dec si */
    if ((uint16_t)SI != 0) goto L0112;                           /* 0118 jne 0x112 */
    CYC(104);
    BX >>= 1;                                                    /* 011a shr bx, 1 */
    BX >>= 1;                                                    /* 011c shr bx, 1 */
    { uint16_t a_ = BX; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ >> n_;
        BX = (uint16_t)r_;
        CF = (a_ >> (n_ - 1)) & 1;
      }
    }                                                            /* 011e shr bx, 1 */
    { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;
      BX = (uint16_t)r_;
    }                                                            /* 0120 adc bx, 0 */
    WW(DS_, 0x6, BX);                                            /* 0123 mov word ptr [6], bx */
    PUSH(ES_);                                                   /* 0127 push es */
    WW(DS_, 0x2, 0x37);                                          /* 0128 mov word ptr [2], 0x37 */
    AX = 0xf000;                                                 /* 012e mov ax, 0xf000 */
    ES_ = AX;                                                    /* 0131 mov es, ax */
                                                                 /* 0133 cmp byte ptr es:[0xfffe], 0xfc */
    if (RB(ES_, 0xfffe) == 0xfc) goto L0153;                     /* 0139 je 0x153 */
    CYC(76);
    AX = 0x2d;                                                   /* 013b mov ax, 0x2d */
    WW(DS_, 0x641c, AX);                                         /* 013e mov word ptr [0x641c], ax */
    WW(DS_, 0x0, AX);                                            /* 0141 mov word ptr [0], ax */
                                                                 /* 0144 cmp word ptr [0x5dec], 1 */
    if (RW(DS_, speed_ticks) == 0x1) goto L0159;                 /* 0149 je 0x159 */
    CYC(39);
    WW(DS_, 0x641c, (uint16_t)(RW(DS_, 0x641c) + 0x5));          /* 014b add word ptr [0x641c], 5 */
    goto L0159;                                                  /* 0150 jmp 0x159 */
L0153:
    CYC(18);
    WW(DS_, 0x641c, 0x41);                                       /* 0153 mov word ptr [0x641c], 0x41 */
L0159:
    CYC(12);
    ES_ = POP();                                                 /* 0159 pop es */
L015a:
    CYC(63);
    WB(DS_, 0x5cbc, 0x0);                                        /* 015a mov byte ptr [0x5cbc], 0 */
    DX = 0x45be;                                                 /* 015f mov dx, 0x45be */
    CX = 0x3e84;                                                 /* 0162 mov cx, 0x3e84 */
    WW(DS_, read_buf, 0x1ee);                                    /* 0165 mov word ptr [0x45bc], 0x1ee */
    PUSH(0x016e); file_load();                                   /* 016b call 0xa74 */
    CYC(23);
    PUSH(0x0171); f_085c();                                      /* 016e call 0x85c */
    CYC(36);                                                     /* 0171 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L017b;                      /* 0176 jne 0x17b */
    CYC(15);
    goto L0233;                                                  /* 0178 jmp 0x233 */
L017b:
    CYC(75);
    AH = 0x2c;                                                   /* 017b mov ah, 0x2c */
    int21();                                                     /* 017d int 0x21 */
    CYC(131);
    WB(DS_, 0x641e, CL);                                         /* 017f mov byte ptr [0x641e], cl */
    WB(DS_, 0x641f, CH);                                         /* 0183 mov byte ptr [0x641f], ch */
    WB(DS_, 0x6420, DL);                                         /* 0187 mov byte ptr [0x6420], dl */
    WB(DS_, 0x6421, DH);                                         /* 018b mov byte ptr [0x6421], dh */
    AX = 0;                                                      /* 018f xor ax, ax */
    AL = CH;                                                     /* 0191 mov al, ch */
    CH = 0;                                                      /* 0193 xor ch, ch */
    AX += CX;                                                    /* 0195 add ax, cx */
    AX += DX;                                                    /* 0197 add ax, dx */
    WB(DS_, 0x6422, AL);                                         /* 0199 mov byte ptr [0x6422], al */
    WB(DS_, 0x6423, AH);                                         /* 019c mov byte ptr [0x6423], ah */
    AX += 0x4321;                                                /* 01a0 add ax, 0x4321 */
    WB(DS_, 0x6424, AL);                                         /* 01a3 mov byte ptr [0x6424], al */
    WB(DS_, 0x6425, AH);                                         /* 01a6 mov byte ptr [0x6425], ah */
L01aa:
    CYC(23);
    PUSH(0x01ad); f_0f15();                                      /* 01aa call 0xf15 */
    CYC(55);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 01ad mov word ptr [0x5cd0], 0xffff */
    WB(CS_, 0x4, 0x5);                                           /* 01b3 mov byte ptr cs:[4], 5 */
    PUSH(0x01bc); f_0c4f();                                      /* 01b9 call 0xc4f */
    CYC(36);                                                     /* 01bc cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L01c6;                      /* 01c1 jne 0x1c6 */
    CYC(15);
    goto L0233;                                                  /* 01c3 jmp 0x233 */
L01c6:
    CYC(33);
    BX = RW(DS_, 0x4078);                                        /* 01c6 mov bx, word ptr [0x4078] */
    BX |= BX;                                                    /* 01ca or bx, bx */
    if ((uint16_t)BX != 0) goto L01e0;                           /* 01cc jne 0x1e0 */
    CYC(49);
    DX = 0x5d49;                                                 /* 01ce mov dx, 0x5d49 */
    CX = 0x3e82;                                                 /* 01d1 mov cx, 0x3e82 */
    WW(DS_, read_buf, 0x1f0);                                    /* 01d4 mov word ptr [0x45bc], 0x1f0 */
    PUSH(0x01dd); file_load();                                   /* 01da call 0xa74 */
    CYC(15);
    goto L01ef;                                                  /* 01dd jmp 0x1ef */
L01e0:
    CYC(46);
    BX--;                                                        /* 01e0 dec bx */
    BX <<= 1;                                                    /* 01e1 shl bx, 1 */
    DS_ = RW(DS_, (uint16_t)(BX + bkgr_segs));                   /* 01e3 mov ds, word ptr [bx + 0x5d9b] */
    PUSH(0x01ea); pic_to_screen();                               /* 01e7 call 0x548 */
    CYC(8);
    AX = SEG(SEG_DATA);                                          /* 01ea mov ax, 0xd */
    DS_ = AX;                                                    /* 01ed mov ds, ax */
L01ef:
    CYC(37);
    WB(CS_, 0x4, 0x5);                                           /* 01ef mov byte ptr cs:[4], 5 */
    PUSH(0x01f8); game_loop();                                   /* 01f5 call 0x145f */
    CYC(36);                                                     /* 01f8 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) == 0x1) goto L0233;                      /* 01fd je 0x233 */
    CYC(23);
    PUSH(0x0202); sound_off();                                   /* 01ff call 0xae4 */
    CYC(23);
    PUSH(0x0205); f_121a();                                      /* 0202 call 0x121a */
    CYC(23);
    PUSH(0x0208); f_0f65();                                      /* 0205 call 0xf65 */
    CYC(63);
    BP = 0x445d;                                                 /* 0208 mov bp, 0x445d */
    WW(DS_, 0x4291, 0x7);                                        /* 020b mov word ptr [0x4291], 7 */
    WW(DS_, 0x4293, 0xbe);                                       /* 0211 mov word ptr [0x4293], 0xbe */
    PUSH(0x021a); f_1e3c();                                      /* 0217 call 0x1e3c */
L021a:
    CYC(23);
    PUSH(0x021d); speed_delay();                                 /* 021a call 0x13c1 */
    CYC(23);
    PUSH(0x0220); screen_flip();                                 /* 021d call 0x1385 */
    CYC(23);
    PUSH(0x0223); wait_key();                                    /* 0220 call 0x13d2 */
    CYC(15);                                                     /* 0223 cmp ah, 0x31 */
    if (AH == 0x31) goto L0233;                                  /* 0226 je 0x233 */
    CYC(15);                                                     /* 0228 cmp ah, 0x15 */
    if (AH != 0x15) goto L021a;                                  /* 022b jne 0x21a */
    CYC(23);
    PUSH(0x0230); clear_screen_buf();                            /* 022d call 0x13f2 */
    CYC(15);
    goto L01aa;                                                  /* 0230 jmp 0x1aa */
L0233:
    CYC(23);
    PUSH(0x0236); free_blocks();                                 /* 0233 call 0x531 */
    CYC(115);
    AX = 0x40;                                                   /* 0236 mov ax, 0x40 */
    ES_ = AX;                                                    /* 0239 mov es, ax */
    WB(ES_, 0x17, (uint8_t)(RB(ES_, 0x17) & 0xdf));
    bios_kbflags();                                              /* 023b and byte ptr es:[0x17], 0xdf */
    AX = SEG(SEG_DATA);                                          /* 0241 mov ax, 0xd */
    ES_ = AX;                                                    /* 0244 mov es, ax */
    AX = 0x3;                                                    /* 0246 mov ax, 3 */
    int10();                                                     /* 0249 int 0x10 */
    CYC(36);                                                     /* 024b cmp byte ptr [0x5d48], 0 */
    if (RB(DS_, 0x5d48) == 0x0) goto L0259;                      /* 0250 je 0x259 */
    CYC(79);
    AH = 0x9;                                                    /* 0252 mov ah, 9 */
    DX = 0x5d10;                                                 /* 0254 mov dx, 0x5d10 */
    int21();                                                     /* 0257 int 0x21 */
L0259:
    CYC(34);
    far_return(); return;                                        /* 0259 retf  */
}

/* 025a joy_axis: measure one joystick axis (port 201h) */
void joy_axis(void)
{
    FTRACE(0x025a);
    CYC(8);
    DX = 0x201;                                                  /* 025a mov dx, 0x201 */
    CX = 0x400;                                                  /* 025d mov cx, 0x400 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 0260 loop 0x260 */
    CYC(10);
    port_out(DX, AL);                                            /* 0262 out dx, al */
L0263:
    CYC(30);
    AL = port_in(DX);                                            /* 0263 in al, dx */
    { uint8_t a_ = AL, b_ = AH; unsigned r_ = (unsigned)(a_ & b_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 0264 test al, ah */
    if (--CX && !ZF) goto L0263;                                 /* 0266 loopne 0x263 */
    CYC(23);
    CX = (uint16_t)(0u - CX);                                    /* 0268 neg cx */
    SP += 2; return;                                             /* 026a ret  */
}

/* 026b joy_buttons: joystick buttons */
void joy_buttons(void)
{
    FTRACE(0x026b);
    CYC(136);
    PUSH(BX);                                                    /* 026b push bx */
    PUSH(CX);                                                    /* 026c push cx */
    PUSH(DX);                                                    /* 026d push dx */
    PUSH(BP);                                                    /* 026e push bp */
    PUSH(SI);                                                    /* 026f push si */
    PUSH(DI);                                                    /* 0270 push di */
    PUSH(DS_);                                                   /* 0271 push ds */
    PUSH(ES_);                                                   /* 0272 push es */
    AX = SEG(SEG_DATA);                                          /* 0273 mov ax, 0xd */
    DS_ = AX;                                                    /* 0276 mov ds, ax */
    DX = 0x201;                                                  /* 0278 mov dx, 0x201 */
    CX = 0x400;                                                  /* 027b mov cx, 0x400 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 027e loop 0x27e */
    CYC(25);
    AL = port_in(DX);                                            /* 0280 in al, dx */
                                                                 /* 0281 test al, 0x10 */
    if ((uint8_t)(AL & 0x10) != 0) goto L02ad;                   /* 0283 jne 0x2ad */
    CYC(36);                                                     /* 0285 cmp byte ptr cs:[3], 1 */
    if (RB(CS_, 0x3) == 0x1) goto L029b;                         /* 028b je 0x29b */
    CYC(29);
    WB(CS_, 0x3, 0x1);                                           /* 028d mov byte ptr cs:[3], 1 */
    goto L02bd;                                                  /* 0293 jmp 0x2bd */
L029b:
    CYC(25);
    AL = port_in(DX);                                            /* 029b in al, dx */
                                                                 /* 029c test al, 0x10 */
    if ((uint8_t)(AL & 0x10) != 0) goto L02ad;                   /* 029e jne 0x2ad */
    CYC(59);
    WW(CS_, 0x1, (uint16_t)(RW(CS_, 0x1) + 1));                  /* 02a0 inc word ptr cs:[1] */
                                                                 /* 02a5 cmp word ptr cs:[1], 2 */
    if (RW(CS_, 0x1) != 0x2) goto L02c2;                         /* 02ab jne 0x2c2 */
L02ad:
    CYC(47);
    WW(CS_, 0x1, 0x0);                                           /* 02ad mov word ptr cs:[1], 0 */
    WB(CS_, 0x3, 0x0);                                           /* 02b4 mov byte ptr cs:[3], 0 */
    goto L02c2;                                                  /* 02ba jmp 0x2c2 */
L02bd:
    CYC(19);
    AH = 0x1c;                                                   /* 02bd mov ah, 0x1c */
    goto L034f;                                                  /* 02bf jmp 0x34f */
L02c2:
    CYC(65);
    AX = RW(DS_, 0x641c);                                        /* 02c2 mov ax, word ptr [0x641c] */
    WW(DS_, 0x0, AX);                                            /* 02c5 mov word ptr [0], ax */
    AX = 0;                                                      /* 02c8 xor ax, ax */
    AH++;                                                        /* 02ca inc ah */
    PUSH(0x02cf); joy_axis();                                    /* 02cc call 0x25a */
    CYC(30);
    SI = CX;                                                     /* 02cf mov si, cx */
    AH++;                                                        /* 02d1 inc ah */
    PUSH(0x02d6); joy_axis();                                    /* 02d3 call 0x25a */
    CYC(42);
    DX = CX;                                                     /* 02d6 mov dx, cx */
    BP = 0;                                                      /* 02d8 xor bp, bp */
    DI = 0;                                                      /* 02da xor di, di */
    SI -= RW(DS_, 0x4);                                          /* 02dc sub si, word ptr [4] */
    BP = SI;                                                     /* 02e0 mov bp, si */
                                                                 /* 02e2 cmp si, 0 */
    if ((int16_t)SI >= (int16_t)0x0) goto L02e9;                 /* 02e5 jge 0x2e9 */
    CYC(3);
    SI = (uint16_t)(0u - SI);                                    /* 02e7 neg si */
L02e9:
    CYC(32);
    DX -= RW(DS_, 0x6);                                          /* 02e9 sub dx, word ptr [6] */
    DI = DX;                                                     /* 02ed mov di, dx */
                                                                 /* 02ef cmp dx, 0 */
    if ((int16_t)DX >= (int16_t)0x0) goto L02f6;                 /* 02f2 jge 0x2f6 */
    CYC(3);
    DX = (uint16_t)(0u - DX);                                    /* 02f4 neg dx */
L02f6:
    CYC(15);                                                     /* 02f6 cmp si, dx */
    if ((int16_t)SI < (int16_t)DX) goto L030f;                   /* 02f8 jl 0x30f */
    CYC(25);                                                     /* 02fa cmp si, word ptr [0] */
    if ((int16_t)SI < (int16_t)RW(DS_, 0x0)) goto L0340;         /* 02fe jl 0x340 */
    CYC(15);                                                     /* 0300 cmp bp, 0 */
    if ((int16_t)BP < (int16_t)0x0) goto L030a;                  /* 0303 jl 0x30a */
    CYC(19);
    AH = 0x4d;                                                   /* 0305 mov ah, 0x4d */
    goto L034f;                                                  /* 0307 jmp 0x34f */
L030a:
    CYC(19);
    AH = 0x4b;                                                   /* 030a mov ah, 0x4b */
    goto L034f;                                                  /* 030c jmp 0x34f */
L030f:
    CYC(25);                                                     /* 030f cmp dx, word ptr [2] */
    if ((int16_t)DX < (int16_t)RW(DS_, 0x2)) goto L0340;         /* 0313 jl 0x340 */
    CYC(15);                                                     /* 0315 cmp di, 0 */
    if ((int16_t)DI < (int16_t)0x0) goto L032d;                  /* 0318 jl 0x32d */
    CYC(40);
    AH = 0x50;                                                   /* 031a mov ah, 0x50 */
                                                                 /* 031c cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0340;                         /* 0322 jne 0x340 */
    CYC(29);
    WB(CS_, 0x4, 0x0);                                           /* 0324 mov byte ptr cs:[4], 0 */
    goto L034f;                                                  /* 032a jmp 0x34f */
L032d:
    CYC(36);                                                     /* 032d cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0340;                         /* 0333 jne 0x340 */
    CYC(33);
    AH = 0x48;                                                   /* 0335 mov ah, 0x48 */
    WB(CS_, 0x4, 0x0);                                           /* 0337 mov byte ptr cs:[4], 0 */
    goto L034f;                                                  /* 033d jmp 0x34f */
L0340:
    CYC(36);                                                     /* 0340 cmp byte ptr cs:[4], 5 */
    if ((int8_t)RB(CS_, 0x4) >= (int8_t)0x5) goto L034d;         /* 0346 jge 0x34d */
    CYC(23);
    WB(CS_, 0x4, (uint8_t)(RB(CS_, 0x4) + 1));                   /* 0348 inc byte ptr cs:[4] */
L034d:
    CYC(3);
    AH = 0;                                                      /* 034d xor ah, ah */
L034f:
    CYC(116);
    ES_ = POP();                                                 /* 034f pop es */
    DS_ = POP();                                                 /* 0350 pop ds */
    DI = POP();                                                  /* 0351 pop di */
    SI = POP();                                                  /* 0352 pop si */
    BP = POP();                                                  /* 0353 pop bp */
    DX = POP();                                                  /* 0354 pop dx */
    CX = POP();                                                  /* 0355 pop cx */
    BX = POP();                                                  /* 0356 pop bx */
    SP += 2; return;                                             /* 0357 ret  */
}

/* 0358 joy_calibrate: joystick centering */
void joy_calibrate(void)
{
    FTRACE(0x0358);
    CYC(136);
    PUSH(BX);                                                    /* 0358 push bx */
    PUSH(CX);                                                    /* 0359 push cx */
    PUSH(DX);                                                    /* 035a push dx */
    PUSH(BP);                                                    /* 035b push bp */
    PUSH(SI);                                                    /* 035c push si */
    PUSH(DI);                                                    /* 035d push di */
    PUSH(DS_);                                                   /* 035e push ds */
    PUSH(ES_);                                                   /* 035f push es */
    AX = SEG(SEG_DATA);                                          /* 0360 mov ax, 0xd */
    DS_ = AX;                                                    /* 0363 mov ds, ax */
    DX = 0x201;                                                  /* 0365 mov dx, 0x201 */
    CX = 0x400;                                                  /* 0368 mov cx, 0x400 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 036b loop 0x36b */
    CYC(25);
    AL = port_in(DX);                                            /* 036d in al, dx */
                                                                 /* 036e test al, 0x10 */
    if ((uint8_t)(AL & 0x10) != 0) goto L037c;                   /* 0370 jne 0x37c */
L0372:
    CYC(25);
    AL = port_in(DX);                                            /* 0372 in al, dx */
                                                                 /* 0373 test al, 0x10 */
    if ((uint8_t)(AL & 0x10) == 0) goto L0372;                   /* 0375 je 0x372 */
    CYC(19);
    AH = 0x1c;                                                   /* 0377 mov ah, 0x1c */
    goto L0425;                                                  /* 0379 jmp 0x425 */
L037c:
    CYC(65);
    AX = RW(DS_, 0x641c);                                        /* 037c mov ax, word ptr [0x641c] */
    WW(DS_, 0x0, AX);                                            /* 037f mov word ptr [0], ax */
    AX = 0;                                                      /* 0382 xor ax, ax */
    AH++;                                                        /* 0384 inc ah */
    PUSH(0x0389); joy_axis();                                    /* 0386 call 0x25a */
    CYC(30);
    SI = CX;                                                     /* 0389 mov si, cx */
    AH++;                                                        /* 038b inc ah */
    PUSH(0x0390); joy_axis();                                    /* 038d call 0x25a */
    CYC(42);
    DX = CX;                                                     /* 0390 mov dx, cx */
    BP = 0;                                                      /* 0392 xor bp, bp */
    DI = 0;                                                      /* 0394 xor di, di */
    SI -= RW(DS_, 0x4);                                          /* 0396 sub si, word ptr [4] */
    BP = SI;                                                     /* 039a mov bp, si */
                                                                 /* 039c cmp si, 0 */
    if ((int16_t)SI >= (int16_t)0x0) goto L03a3;                 /* 039f jge 0x3a3 */
    CYC(3);
    SI = (uint16_t)(0u - SI);                                    /* 03a1 neg si */
L03a3:
    CYC(32);
    DX -= RW(DS_, 0x6);                                          /* 03a3 sub dx, word ptr [6] */
    DI = DX;                                                     /* 03a7 mov di, dx */
                                                                 /* 03a9 cmp dx, 0 */
    if ((int16_t)DX >= (int16_t)0x0) goto L03b0;                 /* 03ac jge 0x3b0 */
    CYC(3);
    DX = (uint16_t)(0u - DX);                                    /* 03ae neg dx */
L03b0:
    CYC(15);                                                     /* 03b0 cmp si, dx */
    if ((int16_t)SI < (int16_t)DX) goto L03e5;                   /* 03b2 jl 0x3e5 */
    CYC(25);                                                     /* 03b4 cmp si, word ptr [0] */
    if ((int16_t)SI < (int16_t)RW(DS_, 0x0)) goto L0416;         /* 03b8 jl 0x416 */
    CYC(15);                                                     /* 03ba cmp bp, 0 */
    if ((int16_t)BP < (int16_t)0x0) goto L03d2;                  /* 03bd jl 0x3d2 */
    CYC(40);
    AH = 0x4d;                                                   /* 03bf mov ah, 0x4d */
                                                                 /* 03c1 cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0416;                         /* 03c7 jne 0x416 */
    CYC(29);
    WB(CS_, 0x4, 0x0);                                           /* 03c9 mov byte ptr cs:[4], 0 */
    goto L0425;                                                  /* 03cf jmp 0x425 */
L03d2:
    CYC(40);
    AH = 0x4b;                                                   /* 03d2 mov ah, 0x4b */
                                                                 /* 03d4 cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0416;                         /* 03da jne 0x416 */
    CYC(29);
    WB(CS_, 0x4, 0x0);                                           /* 03dc mov byte ptr cs:[4], 0 */
    goto L0425;                                                  /* 03e2 jmp 0x425 */
L03e5:
    CYC(25);                                                     /* 03e5 cmp dx, word ptr [2] */
    if ((int16_t)DX < (int16_t)RW(DS_, 0x2)) goto L0416;         /* 03e9 jl 0x416 */
    CYC(15);                                                     /* 03eb cmp di, 0 */
    if ((int16_t)DI < (int16_t)0x0) goto L0403;                  /* 03ee jl 0x403 */
    CYC(40);
    AH = 0x50;                                                   /* 03f0 mov ah, 0x50 */
                                                                 /* 03f2 cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0416;                         /* 03f8 jne 0x416 */
    CYC(29);
    WB(CS_, 0x4, 0x0);                                           /* 03fa mov byte ptr cs:[4], 0 */
    goto L0425;                                                  /* 0400 jmp 0x425 */
L0403:
    CYC(40);
    AH = 0x48;                                                   /* 0403 mov ah, 0x48 */
                                                                 /* 0405 cmp byte ptr cs:[4], 5 */
    if (RB(CS_, 0x4) != 0x5) goto L0416;                         /* 040b jne 0x416 */
    CYC(29);
    WB(CS_, 0x4, 0x0);                                           /* 040d mov byte ptr cs:[4], 0 */
    goto L0425;                                                  /* 0413 jmp 0x425 */
L0416:
    CYC(36);                                                     /* 0416 cmp byte ptr cs:[4], 5 */
    if ((int8_t)RB(CS_, 0x4) >= (int8_t)0x5) goto L0423;         /* 041c jge 0x423 */
    CYC(23);
    WB(CS_, 0x4, (uint8_t)(RB(CS_, 0x4) + 1));                   /* 041e inc byte ptr cs:[4] */
L0423:
    CYC(3);
    AH = 0;                                                      /* 0423 xor ah, ah */
L0425:
    CYC(116);
    ES_ = POP();                                                 /* 0425 pop es */
    DS_ = POP();                                                 /* 0426 pop ds */
    DI = POP();                                                  /* 0427 pop di */
    SI = POP();                                                  /* 0428 pop si */
    BP = POP();                                                  /* 0429 pop bp */
    DX = POP();                                                  /* 042a pop dx */
    CX = POP();                                                  /* 042b pop cx */
    BX = POP();                                                  /* 042c pop bx */
    SP += 2; return;                                             /* 042d ret  */
}

/* 042e measure_cpu: measure machine speed (reads 0040:006C twice) */
void measure_cpu(void)
{
    FTRACE(0x042e);
    CYC(52);
    PUSH(ES_);                                                   /* 042e push es */
    AX = 0x40;                                                   /* 042f mov ax, 0x40 */
    ES_ = AX;                                                    /* 0432 mov es, ax */
    bios_sync(0x046C);
    BX = RW(ES_, 0x6c);                                          /* 0434 mov bx, word ptr es:[0x6c] */
    CX = 0;                                                      /* 0439 xor cx, cx */
    AX = 0xa;                                                    /* 043b mov ax, 0xa */
    /* nop */                                                    /* 043e nop  */
L043f:
    CYC(15);
    goto L0441;                                                  /* 043f jmp 0x441 */
L0441:
    CYC(17);
    if (--CX) goto L043f;                                        /* 0441 loop 0x43f */
    CYC(15);
    AX--;
    bios_spin(8);                                                /* 0443 dec ax */
    if ((uint16_t)AX != 0) goto L043f;                           /* 0444 jne 0x43f */
    CYC(207);
    bios_sync(0x046C);
    AX = RW(ES_, 0x6c);                                          /* 0446 mov ax, word ptr es:[0x6c] */
    AX -= BX;                                                    /* 044a sub ax, bx */
    BX = 0x53;                                                   /* 044c mov bx, 0x53 */
    { uint16_t t_ = BX; BX = AX; AX = t_; }                      /* 044f xchg bx, ax */
    DX = 0;                                                      /* 0450 xor dx, dx */
    { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) div_error(0x0452); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); }  /* 0452 div bx */
    AX |= AX;                                                    /* 0454 or ax, ax */
    if ((uint16_t)AX != 0) goto L0461;                           /* 0456 jne 0x461 */
    CYC(33);
    WW(DS_, speed_ticks, 0x1);                                   /* 0458 mov word ptr [0x5dec], 1 */
    goto L046b;                                                  /* 045e jmp 0x46b */
L0461:
    CYC(158);
    BX = 0xbb8;                                                  /* 0461 mov bx, 0xbb8 */
    DX = 0;                                                      /* 0464 xor dx, dx */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 0466 mul bx */
    WW(DS_, speed_ticks, AX);                                    /* 0468 mov word ptr [0x5dec], ax */
L046b:
    CYC(32);
    ES_ = POP();                                                 /* 046b pop es */
    SP += 2; return;                                             /* 046c ret  */
}

/* 046d load_backgrounds: read BKGR1..9 and unpack them */
void load_backgrounds(void)
{
    FTRACE(0x046d);
    CYC(14);
    WB(DS_, counter, 0x1);                                       /* 046d mov byte ptr [0x4295], 1 */
L0472:
    CYC(89);
    BX = 0;                                                      /* 0472 xor bx, bx */
    BL = RB(DS_, counter);                                       /* 0474 mov bl, byte ptr [0x4295] */
    BX--;                                                        /* 0478 dec bx */
    BX <<= 1;                                                    /* 0479 shl bx, 1 */
    BP = BX;                                                     /* 047b mov bp, bx */
    DX = RW(DS_, (uint16_t)(BX + bkgr_names));                   /* 047d mov dx, word ptr [bx + 0x5d89] */
    CX = 0x3e82;                                                 /* 0481 mov cx, 0x3e82 */
    WW(DS_, read_buf, 0x1f0);                                    /* 0484 mov word ptr [0x45bc], 0x1f0 */
    PUSH(0x048d); file_load();                                   /* 048a call 0xa74 */
    CYC(70);
    DI = 0;                                                      /* 048d xor di, di */
    DX = RW(DS_, 0x5daf);                                        /* 048f mov dx, word ptr [0x5daf] */
    AX = RW(DS_, (uint16_t)(BP + bkgr_segs));                    /* 0493 mov ax, word ptr ds:[bp + 0x5d9b] */
    ES_ = AX;                                                    /* 0498 mov es, ax */
    SI = screen_buf;                                             /* 049a mov si, 0x1f2 */
    PUSH(0x04a0); unpack_rle();                                  /* 049d call 0x4b1 */
    CYC(65);
    WB(DS_, counter, (uint8_t)(RB(DS_, counter) + 1));           /* 04a0 inc byte ptr [0x4295] */
    BX = 0;                                                      /* 04a4 xor bx, bx */
    BL = RB(DS_, counter);                                       /* 04a6 mov bl, byte ptr [0x4295] */
                                                                 /* 04aa cmp bx, word ptr [0x5dad] */
    if ((int16_t)BX <= (int16_t)RW(DS_, bkgr_count)) goto L0472;  /* 04ae jle 0x472 */
    CYC(20);
    SP += 2; return;                                             /* 04b0 ret  */
}

/* 04b1 unpack_rle: run-length unpack (to ES:0) */
void unpack_rle(void)
{
    FTRACE(0x04b1);
    VGA_ENTER(0x04b1);
    CYC(3);
    DX -= 0x2;                                                   /* 04b1 sub dx, 2 */
L04b4:
    CYC(38);
    CX = 0x1;                                                    /* 04b4 mov cx, 1 */
    LODSB(DS_);                                                  /* 04b7 lodsb al, byte ptr [si] */
    AH = 0xc0;                                                   /* 04b8 mov ah, 0xc0 */
    AH &= AL;                                                    /* 04ba and ah, al */
                                                                 /* 04bc cmp ah, 0xc0 */
    if (AH != 0xc0) goto L04c9;                                  /* 04bf jne 0x4c9 */
    CYC(25);
    AH = 0;                                                      /* 04c1 sub ah, ah */
    AL &= 0x3f;                                                  /* 04c3 and al, 0x3f */
    CX = AX;                                                     /* 04c5 mov cx, ax */
    DX--;                                                        /* 04c7 dec dx */
    LODSB(DS_);                                                  /* 04c8 lodsb al, byte ptr [si] */
L04c9:
    CYC(24);
    rep_stosb();                                                 /* 04c9 rep stosb byte ptr es:[di], al */
    DX--;                                                        /* 04cb dec dx */
    if ((uint16_t)DX != 0) goto L04b4;                           /* 04cc jne 0x4b4 */
    CYC(20);
    VGA_LEAVE(0x04b1); SP += 2; return;                          /* 04ce ret  */
}

/* 04cf alloc_blocks: allocate nine background picture blocks */
void alloc_blocks(void)
{
    FTRACE(0x04cf);
    CYC(3);
    CX = 0;                                                      /* 04cf xor cx, cx */
L04d1:
    CYC(82);
    AL = 0;                                                      /* 04d1 xor al, al */
    AH = 0x48;                                                   /* 04d3 mov ah, 0x48 */
    BX = 0x3e8;                                                  /* 04d5 mov bx, 0x3e8 */
    int21();                                                     /* 04d8 int 0x21 */
    CYC(12);
    if (CF) goto L04ef;                                          /* 04da jb 0x4ef */
    CYC(42);
    BX = CX;                                                     /* 04dc mov bx, cx */
    BX <<= 1;                                                    /* 04de shl bx, 1 */
    WW(DS_, (uint16_t)(BX + bkgr_segs), AX);                     /* 04e0 mov word ptr [bx + 0x5d9b], ax */
    CX++;                                                        /* 04e4 inc cx */
                                                                 /* 04e5 cmp cx, 9 */
    if (CX != 0x9) goto L04d1;                                   /* 04e8 jne 0x4d1 */
    CYC(38);
    WW(DS_, bkgr_count, CX);                                     /* 04ea mov word ptr [0x5dad], cx */
    SP += 2; return;                                             /* 04ee ret  */
L04ef:
    CYC(15);                                                     /* 04ef cmp ax, 8 */
    if (AX == 0x8) goto L04fa;                                   /* 04f2 je 0x4fa */
    CYC(34);
    WB(DS_, 0x5d48, 0x1);                                        /* 04f4 mov byte ptr [0x5d48], 1 */
    SP += 2; return;                                             /* 04f9 ret  */
L04fa:
    CYC(87);
    WW(DS_, bkgr_count, CX);                                     /* 04fa mov word ptr [0x5dad], cx */
    BX = CX;                                                     /* 04fe mov bx, cx */
    BP = BX;                                                     /* 0500 mov bp, bx */
    BP <<= 1;                                                    /* 0502 shl bp, 1 */
    DX = RW(DS_, (uint16_t)(BP + 0x5db3));                       /* 0504 mov dx, word ptr ds:[bp + 0x5db3] */
    BP = RW(DS_, (uint16_t)(BP + 0x6408));                       /* 0509 mov bp, word ptr ds:[bp + 0x6408] */
    BX--;                                                        /* 050e dec bx */
    BX <<= 1;                                                    /* 050f shl bx, 1 */
    AX = RW(DS_, (uint16_t)(BX + bkgr_segs));                    /* 0511 mov ax, word ptr [bx + 0x5d9b] */
L0515:
    CYC(87);
    BX = CX;                                                     /* 0515 mov bx, cx */
    SI = BX;                                                     /* 0517 mov si, bx */
    SI++;                                                        /* 0519 inc si */
    SI <<= 1;                                                    /* 051a shl si, 1 */
    BX <<= 1;                                                    /* 051c shl bx, 1 */
    WW(DS_, (uint16_t)(BX + bkgr_segs), AX);                     /* 051e mov word ptr [bx + 0x5d9b], ax */
    WW(DS_, (uint16_t)(SI + 0x5db3), DX);                        /* 0522 mov word ptr [si + 0x5db3], dx */
    WW(DS_, (uint16_t)(SI + 0x6408), BP);                        /* 0526 mov word ptr [si + 0x6408], bp */
    CX++;                                                        /* 052a inc cx */
                                                                 /* 052b cmp cx, 9 */
    if (CX != 0x9) goto L0515;                                   /* 052e jne 0x515 */
    CYC(20);
    SP += 2; return;                                             /* 0530 ret  */
}

/* 0531 free_blocks */
void free_blocks(void)
{
    FTRACE(0x0531);
    CYC(18);
    CX = RW(DS_, bkgr_count);                                    /* 0531 mov cx, word ptr [0x5dad] */
L0535:
    CYC(106);
    BX = CX;                                                     /* 0535 mov bx, cx */
    BX--;                                                        /* 0537 dec bx */
    BX <<= 1;                                                    /* 0538 shl bx, 1 */
    AX = RW(DS_, (uint16_t)(BX + bkgr_segs));                    /* 053a mov ax, word ptr [bx + 0x5d9b] */
    ES_ = AX;                                                    /* 053e mov es, ax */
    AH = 0x49;                                                   /* 0540 mov ah, 0x49 */
    int21();                                                     /* 0542 int 0x21 */
    CYC(15);
    CX--;                                                        /* 0544 dec cx */
    if ((uint16_t)CX != 0) goto L0535;                           /* 0545 jne 0x535 */
    CYC(20);
    SP += 2; return;                                             /* 0547 ret  */
}

/* 0548 pic_to_screen: 16000-byte background to the drawing buffer (DS:01F2) */
void pic_to_screen(void)
{
    FTRACE(0x0548);
    CYC(40);
    DI = screen_buf;                                             /* 0548 mov di, 0x1f2 */
    SI = 0;                                                      /* 054b xor si, si */
    CX = 0x1f40;                                                 /* 054d mov cx, 0x1f40 */
    rep_movsw(DS_);                                              /* 0550 rep movsw word ptr es:[di], word ptr [si] */
    SP += 2; return;                                             /* 0552 ret  */
}

/* 0553 fill_rect: fill a rectangle */
void fill_rect(void)
{
    FTRACE(0x0553);
    CYC(14);
    DX = 0x50;                                                   /* 0553 mov dx, 0x50 */
    DL -= BL;                                                    /* 0556 sub dl, bl */
    CX = 0;                                                      /* 0558 xor cx, cx */
    AH = AL;                                                     /* 055a mov ah, al */
L055c:
    CYC(18);
    CL = BL;                                                     /* 055c mov cl, bl */
    { uint16_t a_ = CX; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ >> n_;
        CX = (uint16_t)r_;
        CF = (a_ >> (n_ - 1)) & 1;
      }
    }                                                            /* 055e shr cx, 1 */
    if (!CF) goto L0563;                                         /* 0560 jae 0x563 */
    CYC(11);
    STOSB();                                                     /* 0562 stosb byte ptr es:[di], al */
L0563:
    CYC(27);
    rep_stosw();                                                 /* 0563 rep stosw word ptr es:[di], ax */
    DI += DX;                                                    /* 0565 add di, dx */
    BH--;                                                        /* 0567 dec bh */
    if ((uint8_t)BH != 0) goto L055c;                            /* 0569 jne 0x55c */
    CYC(20);
    SP += 2; return;                                             /* 056b ret  */
}

/* 056c save_rect: save a rectangle */
void save_rect(void)
{
    FTRACE(0x056c);
    CYC(75);
    WW(ES_, DI, SI);                                             /* 056c mov word ptr es:[di], si */
    CX = 0;                                                      /* 056f xor cx, cx */
    CL = BL;                                                     /* 0571 mov cl, bl */
    WW(ES_, (uint16_t)(DI + 0x2), CX);                           /* 0573 mov word ptr es:[di + 2], cx */
    CL = BH;                                                     /* 0577 mov cl, bh */
    WW(ES_, (uint16_t)(DI + 0x4), CX);                           /* 0579 mov word ptr es:[di + 4], cx */
    DI += 0x6;                                                   /* 057d add di, 6 */
    DX = 0x50;                                                   /* 0580 mov dx, 0x50 */
    DL -= BL;                                                    /* 0583 sub dl, bl */
L0585:
    CYC(18);
    CL = BL;                                                     /* 0585 mov cl, bl */
    { uint16_t a_ = CX; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ >> n_;
        CX = (uint16_t)r_;
        CF = (a_ >> (n_ - 1)) & 1;
      }
    }                                                            /* 0587 shr cx, 1 */
    if (!CF) goto L058c;                                         /* 0589 jae 0x58c */
    CYC(18);
    MOVSB(DS_);                                                  /* 058b movsb byte ptr es:[di], byte ptr [si] */
L058c:
    CYC(27);
    rep_movsw(DS_);                                              /* 058c rep movsw word ptr es:[di], word ptr [si] */
    SI += DX;                                                    /* 058e add si, dx */
    BH--;                                                        /* 0590 dec bh */
    if ((uint8_t)BH != 0) goto L0585;                            /* 0592 jne 0x585 */
    CYC(20);
    SP += 2; return;                                             /* 0594 ret  */
}

/* 0595 restore_rect: draw a saved rectangle back */
void restore_rect(void)
{
    FTRACE(0x0595);
    CYC(70);
    DX = DI;                                                     /* 0595 mov dx, di */
    AL = 0x2a;                                                   /* 0597 mov al, 0x2a */
    STOSB();                                                     /* 0599 stosb byte ptr es:[di], al */
    AL = 0xaa;                                                   /* 059a mov al, 0xaa */
    CX = 0;                                                      /* 059c xor cx, cx */
    CL = BL;                                                     /* 059e mov cl, bl */
    CX -= 0x2;                                                   /* 05a0 sub cx, 2 */
    rep_stosb();                                                 /* 05a3 rep stosb byte ptr es:[di], al */
    CL = BL;                                                     /* 05a5 mov cl, bl */
    CL--;                                                        /* 05a7 dec cl */
    AL = 0xa8;                                                   /* 05a9 mov al, 0xa8 */
    STOSB();                                                     /* 05ab stosb byte ptr es:[di], al */
    BH -= 0x2;                                                   /* 05ac sub bh, 2 */
    DX += 0x50;                                                  /* 05af add dx, 0x50 */
L05b2:
    CYC(53);
    DI = DX;                                                     /* 05b2 mov di, dx */
    WB(ES_, DI, 0x20);                                           /* 05b4 mov byte ptr es:[di], 0x20 */
    DI += CX;                                                    /* 05b8 add di, cx */
    WB(ES_, DI, 0x8);                                            /* 05ba mov byte ptr es:[di], 8 */
    DX += 0x50;                                                  /* 05be add dx, 0x50 */
    BH--;                                                        /* 05c1 dec bh */
    if ((uint8_t)BH != 0) goto L05b2;                            /* 05c3 jne 0x5b2 */
    CYC(84);
    DI = DX;                                                     /* 05c5 mov di, dx */
    AL = 0x2a;                                                   /* 05c7 mov al, 0x2a */
    STOSB();                                                     /* 05c9 stosb byte ptr es:[di], al */
    AL = 0xaa;                                                   /* 05ca mov al, 0xaa */
    CX = 0;                                                      /* 05cc xor cx, cx */
    CL = BL;                                                     /* 05ce mov cl, bl */
    CX -= 0x2;                                                   /* 05d0 sub cx, 2 */
    rep_stosb();                                                 /* 05d3 rep stosb byte ptr es:[di], al */
    CL = BL;                                                     /* 05d5 mov cl, bl */
    CL--;                                                        /* 05d7 dec cl */
    AL = 0xa8;                                                   /* 05d9 mov al, 0xa8 */
    STOSB();                                                     /* 05db stosb byte ptr es:[di], al */
    SP += 2; return;                                             /* 05dc ret  */
}

/* 05dd next_random: random number */
void next_random(void)
{
    FTRACE(0x05dd);
    CYC(66);
    DX = RW(DS_, rng_state);                                     /* 05dd mov dx, word ptr [0x4238] */
    { uint16_t a_ = DX, b_ = 0x8249; unsigned r_ = (unsigned)a_ + b_ + CF;
      DX = (uint16_t)r_;
    }                                                            /* 05e1 adc dx, 0x8249 */
    CX = RW(DS_, rng_state);                                     /* 05e5 mov cx, word ptr [0x4238] */
    { uint16_t a_ = CX, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);
      CX = (uint16_t)r_;
      CF = 0;
    }                                                            /* 05e9 and cx, 0xf */
    { uint16_t v_ = DX; unsigned n_ = (CL) % 17;
      while (n_--) { int c_ = v_ & 1; v_ = (uint16_t)((v_ >> 1) | (CF << 15)); CF = c_; }
      DX = (uint16_t)v_;
    }                                                            /* 05ed rcr dx, cl */
L05ef:
    CYC(67);
    CX = RW(DS_, rng_state);                                     /* 05ef mov cx, word ptr [0x4238] */
    CX &= 0x1fff;                                                /* 05f3 and cx, 0x1fff */
    DX += CX;                                                    /* 05f7 add dx, cx */
    AX = DX;                                                     /* 05f9 mov ax, dx */
    AX &= 0x3f;                                                  /* 05fb and ax, 0x3f */
    CX = RW(DS_, rng_state);                                     /* 05fe mov cx, word ptr [0x4238] */
    CX &= 0x3f;                                                  /* 0602 and cx, 0x3f */
                                                                 /* 0606 cmp cx, ax */
    if (CX != AX) goto L0613;                                    /* 0608 jne 0x613 */
    CYC(44);
    CL &= 0xf;                                                   /* 060a and cl, 0xf */
    { uint8_t a_ = CL; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ >> n_;
        CL = (uint8_t)r_;
        CF = (a_ >> (n_ - 1)) & 1;
      }
    }                                                            /* 060d shr cl, 1 */
    { uint16_t v_ = DX; unsigned n_ = (CL) % 17;
      while (n_--) { int c_ = (v_ >> 15) & 1; v_ = (uint16_t)((v_ << 1) | CF); CF = c_; }
      DX = (uint16_t)v_;
    }                                                            /* 060f rcl dx, cl */
    goto L05ef;                                                  /* 0611 jmp 0x5ef */
L0613:
    CYC(38);
    WW(DS_, rng_state, DX);                                      /* 0613 mov word ptr [0x4238], dx */
    SP += 2; return;                                             /* 0617 ret  */
}

/* 0618 hercules_init */
void hercules_init(void)
{
    FTRACE(0x0618);
    CYC(39);
    CX = 0;                                                      /* 0618 xor cx, cx */
    DX = 0x3bf;                                                  /* 061a mov dx, 0x3bf */
    AX = 0x3;                                                    /* 061d mov ax, 3 */
    port_out(DX, AX);                                            /* 0620 out dx, ax */
    CL = RB(CS_, 0x5);                                           /* 0621 mov cl, byte ptr cs:[5] */
    DX = 0x3b4;                                                  /* 0626 mov dx, 0x3b4 */
L0629:
    CYC(68);
    DI = CX;                                                     /* 0629 mov di, cx */
    AL = CL;                                                     /* 062b mov al, cl */
    AL--;                                                        /* 062d dec al */
    port_out(DX, AL);                                            /* 062f out dx, al */
    DX++;                                                        /* 0630 inc dx */
    AL = RB(CS_, (uint16_t)(DI + 0x5));                          /* 0631 mov al, byte ptr cs:[di + 5] */
    port_out(DX, AL);                                            /* 0636 out dx, al */
    DX--;                                                        /* 0637 dec dx */
    if (--CX) goto L0629;                                        /* 0638 loop 0x629 */
    CYC(73);
    BX = ES_;                                                    /* 063a mov bx, es */
    DI = 0;                                                      /* 063c xor di, di */
    AX = 0;                                                      /* 063e xor ax, ax */
    CX = 0xb000;                                                 /* 0640 mov cx, 0xb000 */
    ES_ = CX;                                                    /* 0643 mov es, cx */
    CX = 0x4000;                                                 /* 0645 mov cx, 0x4000 */
    rep_stosw();                                                 /* 0648 rep stosw word ptr es:[di], ax */
    ES_ = BX;                                                    /* 064a mov es, bx */
    DX = 0x3b8;                                                  /* 064c mov dx, 0x3b8 */
    AL = 0xa;                                                    /* 064f mov al, 0xa */
    port_out(DX, AL);                                            /* 0651 out dx, al */
    SP += 2; return;                                             /* 0652 ret  */
}

/* 0653 hercules_present */
void hercules_present(void)
{
    FTRACE(0x0653);
    CYC(72);
    PUSH(ES_);                                                   /* 0653 push es */
    PUSH(DS_);                                                   /* 0654 push ds */
    AX = SEG(SEG_DATA);                                          /* 0655 mov ax, 0xd */
    DS_ = AX;                                                    /* 0658 mov ds, ax */
    AX = 0xb000;                                                 /* 065a mov ax, 0xb000 */
    ES_ = AX;                                                    /* 065d mov es, ax */
    DI = 0;                                                      /* 065f xor di, di */
    SI = screen_buf;                                             /* 0661 mov si, 0x1f2 */
    BP = 0x64;                                                   /* 0664 mov bp, 0x64 */
    CX = 0;                                                      /* 0667 xor cx, cx */
    DL = 0x28;                                                   /* 0669 mov dl, 0x28 */
    BX = 0x50;                                                   /* 066b mov bx, 0x50 */
    AX = 0x1fb0;                                                 /* 066e mov ax, 0x1fb0 */
L0671:
    CYC(85);
    CL = DL;                                                     /* 0671 mov cl, dl */
    rep_movsw(DS_);                                              /* 0673 rep movsw word ptr es:[di], word ptr [si] */
    SI -= BX;                                                    /* 0675 sub si, bx */
    DI += AX;                                                    /* 0677 add di, ax */
    CL = DL;                                                     /* 0679 mov cl, dl */
    rep_movsw(DS_);                                              /* 067b rep movsw word ptr es:[di], word ptr [si] */
    DI += AX;                                                    /* 067d add di, ax */
    CL = DL;                                                     /* 067f mov cl, dl */
    rep_movsw(DS_);                                              /* 0681 rep movsw word ptr es:[di], word ptr [si] */
    SI -= BX;                                                    /* 0683 sub si, bx */
    DI += AX;                                                    /* 0685 add di, ax */
    CL = DL;                                                     /* 0687 mov cl, dl */
    rep_movsw(DS_);                                              /* 0689 rep movsw word ptr es:[di], word ptr [si] */
    DI -= 0x6000;                                                /* 068b sub di, 0x6000 */
    BP--;                                                        /* 068f dec bp */
    if ((uint16_t)BP != 0) goto L0671;                           /* 0690 jne 0x671 */
    CYC(44);
    DS_ = POP();                                                 /* 0692 pop ds */
    ES_ = POP();                                                 /* 0693 pop es */
    SP += 2; return;                                             /* 0694 ret  */
}

/* 07b1 f_07b1 */
void f_07b1(void)
{
    FTRACE(0x07b1);
    CYC(36);                                                     /* 07b1 cmp word ptr [0x5cbe], 5 */
    if (RW(DS_, 0x5cbe) != 0x5) goto L07bb;                      /* 07b6 jne 0x7bb */
    CYC(15);
    goto L0828;                                                  /* 07b8 jmp 0x828 */
L07bb:
    CYC(56);
    AX = 0;                                                      /* 07bb xor ax, ax */
    CX = 0x64;                                                   /* 07bd mov cx, 0x64 */
    DI = 0x4169;                                                 /* 07c0 mov di, 0x4169 */
    rep_stosw();                                                 /* 07c3 rep stosw word ptr es:[di], ax */
    { uint16_t a_ = RW(DS_, 0x5cbe), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;
      ZF = ((r_ & 0xffff) == 0);
      CF = (a_ < b_);
    }                                                            /* 07c5 cmp word ptr [0x5cbe], 0 */
    if (!ZF) goto L07cf;                                         /* 07ca jne 0x7cf */
    CYC(15);
    goto L0828;                                                  /* 07cc jmp 0x828 */
L07cf:
    CYC(71);
    BX = RW(DS_, 0x5cbe);                                        /* 07cf mov bx, word ptr [0x5cbe] */
    BX--;                                                        /* 07d3 dec bx */
    BL = RB(DS_, (uint16_t)(BX + 0x5ccc));                       /* 07d4 mov bl, byte ptr [bx + 0x5ccc] */
    DI = 0x4227;                                                 /* 07d8 mov di, 0x4227 */
    WW(DS_, 0x42b5, DI);                                         /* 07db mov word ptr [0x42b5], di */
    WB(DS_, counter, BL);                                        /* 07df mov byte ptr [0x4295], bl */
L07e3:
    CYC(14);
    WB(DS_, 0x5cbd, 0x0);                                        /* 07e3 mov byte ptr [0x5cbd], 0 */
L07e8:
    CYC(41);
    DI = RW(DS_, 0x42b5);                                        /* 07e8 mov di, word ptr [0x42b5] */
    PUSH(0x07ef); next_random();                                 /* 07ec call 0x5dd */
    CYC(18);
    AX &= 0xf;                                                   /* 07ef and ax, 0xf */
                                                                 /* 07f2 cmp ax, 9 */
    if ((int16_t)AX <= (int16_t)0x9) goto L07fa;                 /* 07f5 jle 0x7fa */
    CYC(3);
    AX -= 0x6;                                                   /* 07f7 sub ax, 6 */
L07fa:
    CYC(39);
    DI += AX;                                                    /* 07fa add di, ax */
    { uint8_t a_ = RB(DS_, DI), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;
      ZF = ((r_ & 0xff) == 0);
      CF = (a_ < b_);
    }                                                            /* 07fc cmp byte ptr [di], 0 */
    if (!ZF) goto L07e8;                                         /* 07ff jne 0x7e8 */
    CYC(23);
    PUSH(0x0804); f_1f84();                                      /* 0801 call 0x1f84 */
    CYC(18);
    AX &= 0x7;                                                   /* 0804 and ax, 7 */
    AX |= AX;                                                    /* 0807 or ax, ax */
    if ((uint16_t)AX != 0) goto L080c;                           /* 0809 jne 0x80c */
    CYC(3);
    AX++;                                                        /* 080b inc ax */
L080c:
    CYC(73);
    WB(DS_, DI, AL);                                             /* 080c mov byte ptr [di], al */
    WB(DS_, 0x5cbd, (uint8_t)(RB(DS_, 0x5cbd) + 1));             /* 080e inc byte ptr [0x5cbd] */
    { uint8_t a_ = RB(DS_, 0x5cbd), b_ = 0x4; unsigned r_ = (unsigned)a_ - b_;
      ZF = ((r_ & 0xff) == 0);
      CF = (a_ < b_);
    }                                                            /* 0812 cmp byte ptr [0x5cbd], 4 */
    if (ZF) goto L081b;                                          /* 0817 je 0x81b */
    CYC(15);
    goto L07e8;                                                  /* 0819 jmp 0x7e8 */
L081b:
    CYC(59);
    { uint16_t a_ = RW(DS_, 0x42b5), b_ = 0xa; unsigned r_ = (unsigned)a_ - b_;
      WW(DS_, 0x42b5, (uint16_t)r_);
      CF = (a_ < b_);
    }                                                            /* 081b sub word ptr [0x42b5], 0xa */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 0820 dec byte ptr [0x4295] */
    if (ZF) goto L0828;                                          /* 0824 je 0x828 */
    CYC(15);
    goto L07e3;                                                  /* 0826 jmp 0x7e3 */
L0828:
    CYC(41);
    SI = 0x4169;                                                 /* 0828 mov si, 0x4169 */
    DI = 0x40a1;                                                 /* 082b mov di, 0x40a1 */
    CX = 0x64;                                                   /* 082e mov cx, 0x64 */
    rep_movsw(DS_);                                              /* 0831 rep movsw word ptr es:[di], word ptr [si] */
    SP += 2; return;                                             /* 0833 ret  */
}

/* 085c f_085c */
void f_085c(void)
{
    FTRACE(0x085c);
    CYC(70);
    WW(DS_, 0x58da, 0x0);                                        /* 085c mov word ptr [0x58da], 0 */
    WW(DS_, 0x58dc, 0x0);                                        /* 0862 mov word ptr [0x58dc], 0 */
    SI = screen_buf;                                             /* 0868 mov si, 0x1f2 */
    DX = 0;                                                      /* 086b xor dx, dx */
    BX = 0xc850;                                                 /* 086d mov bx, 0xc850 */
    PUSH(0x0873); blit_sprite();                                 /* 0870 call 0x1359 */
    CYC(23);
    PUSH(0x0876); f_12b4();                                      /* 0873 call 0x12b4 */
    CYC(4);
    CX = 0x7;                                                    /* 0876 mov cx, 7 */
L0879:
    CYC(38);
    PUSH(CX);                                                    /* 0879 push cx */
    PUSH(0x087d); f_09eb();                                      /* 087a call 0x9eb */
    CYC(29);
    CX = POP();                                                  /* 087d pop cx */
    if (--CX) goto L0879;                                        /* 087e loop 0x879 */
    CYC(36);
    WB(DS_, counter, 0xd);                                       /* 0880 mov byte ptr [0x4295], 0xd */
    BP = 0x58e6;                                                 /* 0885 mov bp, 0x58e6 */
    WW(DS_, 0x42b5, 0x0);                                        /* 0888 mov word ptr [0x42b5], 0 */
L088e:
    CYC(80);
    DI = 0x3da2;                                                 /* 088e mov di, 0x3da2 */
    CX = 0x168;                                                  /* 0891 mov cx, 0x168 */
    AX = 0xffff;                                                 /* 0894 mov ax, 0xffff */
    rep_stosw();                                                 /* 0897 rep stosw word ptr es:[di], ax */
    WW(DS_, 0x4291, 0x1);                                        /* 0899 mov word ptr [0x4291], 1 */
    WW(DS_, 0x4293, 0xbf);                                       /* 089f mov word ptr [0x4293], 0xbf */
    PUSH(0x08a8); f_1eb0();                                      /* 08a5 call 0x1eb0 */
    CYC(36);                                                     /* 08a8 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L08b0;                      /* 08ad jne 0x8b0 */
    CYC(20);
    SP += 2; return;                                             /* 08af ret  */
L08b0:
    CYC(36);                                                     /* 08b0 cmp word ptr [0x42b5], 0 */
    if (RW(DS_, 0x42b5) == 0x0) goto L08ba;                      /* 08b5 je 0x8ba */
    CYC(15);
    goto L09e7;                                                  /* 08b7 jmp 0x9e7 */
L08ba:
    CYC(36);                                                     /* 08ba cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L08c9;                         /* 08bf je 0x8c9 */
    CYC(23);
    PUSH(0x08c4); joy_calibrate();                               /* 08c1 call 0x358 */
    CYC(15);                                                     /* 08c4 cmp ah, 0 */
    if (AH != 0x0) goto L08cc;                                   /* 08c7 jne 0x8cc */
L08c9:
    CYC(23);
    PUSH(0x08cc); wait_key();                                    /* 08c9 call 0x13d2 */
L08cc:
    CYC(15);                                                     /* 08cc cmp ah, 0x1c */
    if (AH != 0x1c) goto L08d4;                                  /* 08cf jne 0x8d4 */
    CYC(15);
    goto L09e7;                                                  /* 08d1 jmp 0x9e7 */
L08d4:
    CYC(15);                                                     /* 08d4 cmp ah, 0x10 */
    if (AH != 0x10) goto L08df;                                  /* 08d7 jne 0x8df */
    CYC(34);
    WB(DS_, 0x5de4, 0x1);                                        /* 08d9 mov byte ptr [0x5de4], 1 */
    SP += 2; return;                                             /* 08de ret  */
L08df:
    CYC(15);                                                     /* 08df cmp ah, 0x1f */
    if (AH != 0x1f) goto L08e9;                                  /* 08e2 jne 0x8e9 */
    CYC(24);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 08e4 xor byte ptr [0x5cbc], 1 */
L08e9:
    CYC(36);                                                     /* 08e9 cmp byte ptr [0x4295], 1 */
    if (RB(DS_, counter) == 0x1) goto L08fb;                     /* 08ee je 0x8fb */
    CYC(21);
    SI = 0x3da2;                                                 /* 08f0 mov si, 0x3da2 */
    DI = 0x3ad2;                                                 /* 08f3 mov di, 0x3ad2 */
    CX = 0x168;                                                  /* 08f6 mov cx, 0x168 */
    rep_movsw(DS_);                                              /* 08f9 rep movsw word ptr es:[di], word ptr [si] */
L08fb:
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 08fb dec byte ptr [0x4295] */
    if (!ZF) goto L088e;                                         /* 08ff jne 0x88e */
    CYC(23);
    PUSH(0x0904); f_09eb();                                      /* 0901 call 0x9eb */
    CYC(54);
    SI = 0x24f2;                                                 /* 0904 mov si, 0x24f2 */
    WW(DS_, 0x407a, SI);                                         /* 0907 mov word ptr [0x407a], si */
    WW(DS_, 0x1ec, 0xc80);                                       /* 090b mov word ptr [0x1ec], 0xc80 */
    WB(DS_, counter, 0xa);                                       /* 0911 mov byte ptr [0x4295], 0xa */
L0916:
    CYC(100);
    DF = 1;                                                      /* 0916 std  */
    DI = 0x4071;                                                 /* 0917 mov di, 0x4071 */
    SI = 0x3df1;                                                 /* 091a mov si, 0x3df1 */
    CX = RW(DS_, 0x1ec);                                         /* 091d mov cx, word ptr [0x1ec] */
    rep_movsw(DS_);                                              /* 0921 rep movsw word ptr es:[di], word ptr [si] */
    DF = 0;                                                      /* 0923 cld  */
    DI = RW(DS_, 0x407a);                                        /* 0924 mov di, word ptr [0x407a] */
    CX = 0x140;                                                  /* 0928 mov cx, 0x140 */
    AX = 0;                                                      /* 092b xor ax, ax */
    rep_stosw();                                                 /* 092d rep stosw word ptr es:[di], ax */
    PUSH(0x0932); speed_delay();                                 /* 092f call 0x13c1 */
    CYC(4);
    CX = 0x1000;                                                 /* 0932 mov cx, 0x1000 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 0935 loop 0x935 */
    CYC(23);
    PUSH(0x093a); screen_flip();                                 /* 0937 call 0x1385 */
    CYC(83);
    WW(DS_, 0x407a, (uint16_t)(RW(DS_, 0x407a) + 0x280));        /* 093a add word ptr [0x407a], 0x280 */
    WW(DS_, 0x1ec, (uint16_t)(RW(DS_, 0x1ec) - 0x140));          /* 0940 sub word ptr [0x1ec], 0x140 */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 0946 dec byte ptr [0x4295] */
    if (!ZF) goto L0916;                                         /* 094a jne 0x916 */
    CYC(57);
    DI = RW(DS_, 0x407a);                                        /* 094c mov di, word ptr [0x407a] */
    AX = 0;                                                      /* 0950 xor ax, ax */
    CX = 0x140;                                                  /* 0952 mov cx, 0x140 */
    rep_stosw();                                                 /* 0955 rep stosw word ptr es:[di], ax */
    PUSH(0x095a); speed_delay();                                 /* 0957 call 0x13c1 */
    CYC(23);
    PUSH(0x095d); screen_flip();                                 /* 095a call 0x1385 */
    CYC(102);
    WB(DS_, 0x4235, 0xbb);                                       /* 095d mov byte ptr [0x4235], 0xbb */
    WB(DS_, 0x1f1, 0x2);                                         /* 0962 mov byte ptr [0x1f1], 2 */
    WB(DS_, 0x4233, 0x28);                                       /* 0967 mov byte ptr [0x4233], 0x28 */
    WB(DS_, 0x1f0, 0x26);                                        /* 096c mov byte ptr [0x1f0], 0x26 */
    WB(DS_, 0x4236, 0xd);                                        /* 0971 mov byte ptr [0x4236], 0xd */
    WB(DS_, counter, 0x7);                                       /* 0976 mov byte ptr [0x4295], 7 */
    WW(DS_, 0x1ec, 0x208);                                       /* 097b mov word ptr [0x1ec], 0x208 */
L0981:
    CYC(83);
    BL = RB(DS_, 0x1f0);                                         /* 0981 mov bl, byte ptr [0x1f0] */
    DH = RB(DS_, 0x4235);                                        /* 0985 mov dh, byte ptr [0x4235] */
    DL = RB(DS_, 0x1f1);                                         /* 0989 mov dl, byte ptr [0x1f1] */
    BH = RB(DS_, 0x4236);                                        /* 098d mov bh, byte ptr [0x4236] */
    SI = 0x67c8;                                                 /* 0991 mov si, 0x67c8 */
    PUSH(0x0997); blit_sprite();                                 /* 0994 call 0x1359 */
    CYC(55);
    BH = RB(DS_, 0x4236);                                        /* 0997 mov bh, byte ptr [0x4236] */
    DL = RB(DS_, 0x4233);                                        /* 099b mov dl, byte ptr [0x4233] */
    SI = 0x6d92;                                                 /* 099f mov si, 0x6d92 */
    PUSH(0x09a5); blit_sprite();                                 /* 09a2 call 0x1359 */
    CYC(23);
    PUSH(0x09a8); speed_delay();                                 /* 09a5 call 0x13c1 */
    CYC(23);
    PUSH(0x09ab); screen_flip();                                 /* 09a8 call 0x1385 */
    CYC(36);                                                     /* 09ab cmp byte ptr [0x4295], 1 */
    if (RB(DS_, counter) == 0x1) goto L09de;                     /* 09b0 je 0x9de */
    CYC(59);
    DH = RB(DS_, 0x4235);                                        /* 09b2 mov dh, byte ptr [0x4235] */
    DL = 0x2;                                                    /* 09b6 mov dl, 2 */
    BH = RB(DS_, 0x4236);                                        /* 09b8 mov bh, byte ptr [0x4236] */
    BL = 0x4c;                                                   /* 09bc mov bl, 0x4c */
    PUSH(0x09c1); f_1e0b();                                      /* 09be call 0x1e0b */
    CYC(60);
    WB(DS_, 0x4235, (uint8_t)(RB(DS_, 0x4235) - 0xd));           /* 09c1 sub byte ptr [0x4235], 0xd */
                                                                 /* 09c6 cmp byte ptr [0x4295], 2 */
    if (RB(DS_, counter) != 0x2) goto L09d2;                     /* 09cb jne 0x9d2 */
    CYC(24);
    WB(DS_, 0x4235, (uint8_t)(RB(DS_, 0x4235) + 0x2));           /* 09cd add byte ptr [0x4235], 2 */
L09d2:
    CYC(36);                                                     /* 09d2 cmp byte ptr [0x4295], 5 */
    if ((int8_t)RB(DS_, counter) <= (int8_t)0x5) goto L09de;     /* 09d7 jle 0x9de */
    CYC(24);
    WB(DS_, 0x4236, (uint8_t)(RB(DS_, 0x4236) + 0xd));           /* 09d9 add byte ptr [0x4236], 0xd */
L09de:
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 09de dec byte ptr [0x4295] */
    if (!ZF) goto L0981;                                         /* 09e2 jne 0x981 */
    CYC(23);
    PUSH(0x09e7); f_09eb();                                      /* 09e4 call 0x9eb */
L09e7:
    CYC(23);
    PUSH(0x09ea); f_0bdd();                                      /* 09e7 call 0xbdd */
    CYC(20);
    SP += 2; return;                                             /* 09ea ret  */
}

/* 09eb f_09eb */
void f_09eb(void)
{
    FTRACE(0x09eb);
    CYC(74);
    AH = 0;                                                      /* 09eb xor ah, ah */
    int1a();                                                     /* 09ed int 0x1a */
    CYC(7);
    BX = DX;                                                     /* 09ef mov bx, dx */
    BX += 0x8;                                                   /* 09f1 add bx, 8 */
L09f4:
    CYC(74);
    AH = 0;                                                      /* 09f4 xor ah, ah */
    int1a();                                                     /* 09f6 int 0x1a */
    CYC(15);                                                     /* 09f8 cmp dx, bx */
    if (DX < BX) goto L09f4;                                     /* 09fa jb 0x9f4 */
    CYC(20);
    SP += 2; return;                                             /* 09fc ret  */
}

/* 0a59 blit_list: draw from a (position, width, height, picture) list */
void blit_list(void)
{
    FTRACE(0x0a59);
    CYC(70);
    LODSW(DS_);                                                  /* 0a59 lodsw ax, word ptr [si] */
    DI = AX;                                                     /* 0a5a mov di, ax */
    DX = 0x50;                                                   /* 0a5c mov dx, 0x50 */
    LODSW(DS_);                                                  /* 0a5f lodsw ax, word ptr [si] */
    DX -= AX;                                                    /* 0a60 sub dx, ax */
    BL = AL;                                                     /* 0a62 mov bl, al */
    LODSW(DS_);                                                  /* 0a64 lodsw ax, word ptr [si] */
    BH = AL;                                                     /* 0a65 mov bh, al */
    CH = 0;                                                      /* 0a67 xor ch, ch */
L0a69:
    CYC(31);
    CL = BL;                                                     /* 0a69 mov cl, bl */
    rep_movsb(DS_);                                              /* 0a6b rep movsb byte ptr es:[di], byte ptr [si] */
    DI += DX;                                                    /* 0a6d add di, dx */
    BH--;                                                        /* 0a6f dec bh */
    if ((uint8_t)BH != 0) goto L0a69;                            /* 0a71 jne 0xa69 */
    CYC(20);
    SP += 2; return;                                             /* 0a73 ret  */
}

/* 0a74 file_load: open -> read -> close */
void file_load(void)
{
    FTRACE(0x0a74);
    CYC(78);
    AL = 0;                                                      /* 0a74 xor al, al */
    AH = 0x3d;                                                   /* 0a76 mov ah, 0x3d */
    int21();                                                     /* 0a78 int 0x21 */
    CYC(129);
    WW(DS_, file_handle, AX);                                    /* 0a7a mov word ptr [0x45ba], ax */
    BX = RW(DS_, file_handle);                                   /* 0a7d mov bx, word ptr [0x45ba] */
    DX = RW(DS_, read_buf);                                      /* 0a81 mov dx, word ptr [0x45bc] */
    AH = 0x3f;                                                   /* 0a85 mov ah, 0x3f */
    int21();                                                     /* 0a87 int 0x21 */
    CYC(111);
    WW(DS_, 0x5daf, AX);                                         /* 0a89 mov word ptr [0x5daf], ax */
    BX = RW(DS_, file_handle);                                   /* 0a8c mov bx, word ptr [0x45ba] */
    AH = 0x3e;                                                   /* 0a90 mov ah, 0x3e */
    int21();                                                     /* 0a92 int 0x21 */
    CYC(20);
    SP += 2; return;                                             /* 0a94 ret  */
}

/* 0a95 cga_palette: mode 5 palette via 3D8/3D9 */
void cga_palette(void)
{
    FTRACE(0x0a95);
    CYC(36);                                                     /* 0a95 cmp byte ptr cs:[0], 1 */
    if (RB(CS_, 0x0) != 0x1) goto L0a9e;                         /* 0a9b jne 0xa9e */
    CYC(20);
    SP += 2; return;                                             /* 0a9d ret  */
L0a9e:
    CYC(55);
    DX = 0x3d8;                                                  /* 0a9e mov dx, 0x3d8 */
    AL = 0xe;                                                    /* 0aa1 mov al, 0xe */
    port_out(DX, AL);                                            /* 0aa3 out dx, al */
    DX++;                                                        /* 0aa4 inc dx */
    AL = 0x0;                                                    /* 0aa5 mov al, 0 */
    port_out(DX, AL);                                            /* 0aa7 out dx, al */
    SP += 2; return;                                             /* 0aa8 ret  */
}

/* 0ab4 sound_tone */
void sound_tone(void)
{
    FTRACE(0x0ab4);
    CYC(36);                                                     /* 0ab4 cmp byte ptr [0x5cbc], 1 */
    if (RB(DS_, 0x5cbc) != 0x1) goto L0abc;                      /* 0ab9 jne 0xabc */
    CYC(20);
    SP += 2; return;                                             /* 0abb ret  */
L0abc:
    CYC(112);
    PUSH(BP);                                                    /* 0abc push bp */
    PUSH(BX);                                                    /* 0abd push bx */
    PUSH(DX);                                                    /* 0abe push dx */
    BX = RW(DS_, SI);                                            /* 0abf mov bx, word ptr [si] */
    DX = RW(DS_, (uint16_t)(SI + 0x2));                          /* 0ac1 mov dx, word ptr [si + 2] */
    BP = RW(DS_, (uint16_t)(SI + 0x4));                          /* 0ac4 mov bp, word ptr [si + 4] */
    AL = port_in(0x61);                                          /* 0ac7 in al, 0x61 */
    AL &= 0xfe;                                                  /* 0ac9 and al, 0xfe */
L0acb:
    CYC(17);
    AL |= 0x2;                                                   /* 0acb or al, 2 */
    port_out(0x61, AL);                                          /* 0acd out 0x61, al */
    CX = BX;                                                     /* 0acf mov cx, bx */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 0ad1 loop 0xad1 */
    CYC(20);
    AL &= 0xfd;                                                  /* 0ad3 and al, 0xfd */
    port_out(0x61, AL);                                          /* 0ad5 out 0x61, al */
    BX += BP;                                                    /* 0ad7 add bx, bp */
    CX = BX;                                                     /* 0ad9 mov cx, bx */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 0adb loop 0xadb */
    CYC(15);
    DX--;                                                        /* 0add dec dx */
    if ((int16_t)DX >= 0) goto L0acb;                            /* 0ade jns 0xacb */
    CYC(56);
    DX = POP();                                                  /* 0ae0 pop dx */
    BX = POP();                                                  /* 0ae1 pop bx */
    BP = POP();                                                  /* 0ae2 pop bp */
    SP += 2; return;                                             /* 0ae3 ret  */
}

/* 0ae4 sound_off */
void sound_off(void)
{
    FTRACE(0x0ae4);
    CYC(27);
    SI = 0x457c;                                                 /* 0ae4 mov si, 0x457c */
    PUSH(0x0aea); sound_tone();                                  /* 0ae7 call 0xab4 */
    CYC(4);
    CX = 0x600;                                                  /* 0aea mov cx, 0x600 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 0aed loop 0xaed */
    CYC(27);
    SI = 0x4582;                                                 /* 0aef mov si, 0x4582 */
    PUSH(0x0af5); sound_tone();                                  /* 0af2 call 0xab4 */
    CYC(54);
    DI = 0x530;                                                  /* 0af5 mov di, 0x530 */
    WW(DS_, 0x1ec, DI);                                          /* 0af8 mov word ptr [0x1ec], di */
    WW(DS_, 0x42b5, 0x36e0);                                     /* 0afc mov word ptr [0x42b5], 0x36e0 */
    WB(DS_, counter, 0x6);                                       /* 0b02 mov byte ptr [0x4295], 6 */
L0b07:
    CYC(4);
    BX = 0x2;                                                    /* 0b07 mov bx, 2 */
L0b0a:
    CYC(50);
    AX = 0xffff;                                                 /* 0b0a mov ax, 0xffff */
    CX = 0xa;                                                    /* 0b0d mov cx, 0xa */
    DI = RW(DS_, 0x1ec);                                         /* 0b10 mov di, word ptr [0x1ec] */
    SI = DI;                                                     /* 0b14 mov si, di */
    rep_stosw();                                                 /* 0b16 rep stosw word ptr es:[di], ax */
    SI += 0x50;                                                  /* 0b18 add si, 0x50 */
    AX = 0x57d5;                                                 /* 0b1b mov ax, 0x57d5 */
    DX = 0x6;                                                    /* 0b1e mov dx, 6 */
L0b21:
    CYC(35);
    CX = 0xa;                                                    /* 0b21 mov cx, 0xa */
    DI = SI;                                                     /* 0b24 mov di, si */
    rep_stosw();                                                 /* 0b26 rep stosw word ptr es:[di], ax */
    SI += 0x50;                                                  /* 0b28 add si, 0x50 */
    DX--;                                                        /* 0b2b dec dx */
    if ((uint16_t)DX != 0) goto L0b21;                           /* 0b2c jne 0xb21 */
    CYC(54);
    DI = SI;                                                     /* 0b2e mov di, si */
    AX = 0xffff;                                                 /* 0b30 mov ax, 0xffff */
    CX = 0xa;                                                    /* 0b33 mov cx, 0xa */
    rep_stosw();                                                 /* 0b36 rep stosw word ptr es:[di], ax */
    WW(DS_, 0x1ec, SI);                                          /* 0b38 mov word ptr [0x1ec], si */
    BX--;                                                        /* 0b3c dec bx */
    if ((uint16_t)BX == 0) goto L0b46;                           /* 0b3d je 0xb46 */
    CYC(39);
    WW(DS_, 0x1ec, (uint16_t)(RW(DS_, 0x1ec) + 0x50));           /* 0b3f add word ptr [0x1ec], 0x50 */
    goto L0b0a;                                                  /* 0b44 jmp 0xb0a */
L0b46:
    CYC(4);
    BX = 0x2;                                                    /* 0b46 mov bx, 2 */
L0b49:
    CYC(50);
    AX = 0xffff;                                                 /* 0b49 mov ax, 0xffff */
    CX = 0xa;                                                    /* 0b4c mov cx, 0xa */
    DI = RW(DS_, 0x42b5);                                        /* 0b4f mov di, word ptr [0x42b5] */
    SI = DI;                                                     /* 0b53 mov si, di */
    rep_stosw();                                                 /* 0b55 rep stosw word ptr es:[di], ax */
    SI -= 0x50;                                                  /* 0b57 sub si, 0x50 */
    AX = 0x57d5;                                                 /* 0b5a mov ax, 0x57d5 */
    DX = 0x6;                                                    /* 0b5d mov dx, 6 */
L0b60:
    CYC(35);
    CX = 0xa;                                                    /* 0b60 mov cx, 0xa */
    DI = SI;                                                     /* 0b63 mov di, si */
    rep_stosw();                                                 /* 0b65 rep stosw word ptr es:[di], ax */
    SI -= 0x50;                                                  /* 0b67 sub si, 0x50 */
    DX--;                                                        /* 0b6a dec dx */
    if ((uint16_t)DX != 0) goto L0b60;                           /* 0b6b jne 0xb60 */
    CYC(78);
    DI = SI;                                                     /* 0b6d mov di, si */
    AX = 0xffff;                                                 /* 0b6f mov ax, 0xffff */
    CX = 0xa;                                                    /* 0b72 mov cx, 0xa */
    rep_stosw();                                                 /* 0b75 rep stosw word ptr es:[di], ax */
    WW(DS_, 0x42b5, SI);                                         /* 0b77 mov word ptr [0x42b5], si */
    WW(DS_, 0x42b5, (uint16_t)(RW(DS_, 0x42b5) - 0x50));         /* 0b7b sub word ptr [0x42b5], 0x50 */
    BX--;                                                        /* 0b80 dec bx */
    if ((uint16_t)BX == 0) goto L0b85;                           /* 0b81 je 0xb85 */
    CYC(15);
    goto L0b49;                                                  /* 0b83 jmp 0xb49 */
L0b85:
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 0b85 dec byte ptr [0x4295] */
    if (ZF) goto L0b99;                                          /* 0b89 je 0xb99 */
    CYC(23);
    PUSH(0x0b8e); speed_delay();                                 /* 0b8b call 0x13c1 */
    CYC(23);
    PUSH(0x0b91); screen_flip();                                 /* 0b8e call 0x1385 */
    CYC(39);
    WW(DS_, 0x1ec, (uint16_t)(RW(DS_, 0x1ec) + 0x50));           /* 0b91 add word ptr [0x1ec], 0x50 */
    goto L0b07;                                                  /* 0b96 jmp 0xb07 */
L0b99:
    CYC(15);
    DI = 0x1b60;                                                 /* 0b99 mov di, 0x1b60 */
    DX = 0x3c;                                                   /* 0b9c mov dx, 0x3c */
    AX = 0;                                                      /* 0b9f xor ax, ax */
    BX = 0xa;                                                    /* 0ba1 mov bx, 0xa */
L0ba4:
    CYC(31);
    CX = 0xa;                                                    /* 0ba4 mov cx, 0xa */
    rep_stosw();                                                 /* 0ba7 rep stosw word ptr es:[di], ax */
    DI += DX;                                                    /* 0ba9 add di, dx */
    BX--;                                                        /* 0bab dec bx */
    if ((uint16_t)BX != 0) goto L0ba4;                           /* 0bac jne 0xba4 */
    CYC(81);
    WW(DS_, 0x4293, 0x52);                                       /* 0bae mov word ptr [0x4293], 0x52 */
    WW(DS_, 0x4291, 0x1f);                                       /* 0bb4 mov word ptr [0x4291], 0x1f */
    BP = 0x437f;                                                 /* 0bba mov bp, 0x437f */
    WW(DS_, 0x5cd0, 0xffff);                                     /* 0bbd mov word ptr [0x5cd0], 0xffff */
    PUSH(0x0bc6); f_1e3c();                                      /* 0bc3 call 0x1e3c */
    CYC(23);
    PUSH(0x0bc9); speed_delay();                                 /* 0bc6 call 0x13c1 */
    CYC(23);
    PUSH(0x0bcc); screen_flip();                                 /* 0bc9 call 0x1385 */
    CYC(23);
    PUSH(0x0bcf); f_0bd0();                                      /* 0bcc call 0xbd0 */
    CYC(20);
    SP += 2; return;                                             /* 0bcf ret  */
}

/* 0bd0 f_0bd0 */
void f_0bd0(void)
{
    FTRACE(0x0bd0);
    CYC(4);
    DX = 0x5a;                                                   /* 0bd0 mov dx, 0x5a */
L0bd3:
    CYC(4);
    AX = 0x1fff;                                                 /* 0bd3 mov ax, 0x1fff */
L0bd6:
    CYC(15);
    AX--;                                                        /* 0bd6 dec ax */
    if ((uint16_t)AX != 0) goto L0bd6;                           /* 0bd7 jne 0xbd6 */
    CYC(15);
    DX--;                                                        /* 0bd9 dec dx */
    if ((uint16_t)DX != 0) goto L0bd3;                           /* 0bda jne 0xbd3 */
    CYC(20);
    SP += 2; return;                                             /* 0bdc ret  */
}

/* 0bdd f_0bdd */
void f_0bdd(void)
{
    FTRACE(0x0bdd);
    CYC(135);
    PUSH(DS_);                                                   /* 0bdd push ds */
    PUSH(ES_);                                                   /* 0bde push es */
    AX = SEG(SEG_DATA);                                          /* 0bdf mov ax, 0xd */
    DS_ = AX;                                                    /* 0be2 mov ds, ax */
    ES_ = AX;                                                    /* 0be4 mov es, ax */
    CX = 0x1f40;                                                 /* 0be6 mov cx, 0x1f40 */
    AX = 0x0;                                                    /* 0be9 mov ax, 0 */
    DI = screen_buf;                                             /* 0bec mov di, 0x1f2 */
    rep_stosw();                                                 /* 0bef rep stosw word ptr es:[di], ax */
    WW(DS_, 0x5cd0, 0xaaaa);                                     /* 0bf1 mov word ptr [0x5cd0], 0xaaaa */
    BP = 0x5a9a;                                                 /* 0bf7 mov bp, 0x5a9a */
    WW(DS_, 0x4291, 0x6);                                        /* 0bfa mov word ptr [0x4291], 6 */
    WB(DS_, counter, 0x12);                                      /* 0c00 mov byte ptr [0x4295], 0x12 */
    WW(DS_, 0x4293, 0x18);                                       /* 0c05 mov word ptr [0x4293], 0x18 */
L0c0b:
    CYC(23);
    PUSH(0x0c0e); f_1e3c();                                      /* 0c0b call 0x1e3c */
    CYC(68);
    PUSH(BP);                                                    /* 0c0e push bp */
    PUSH(DS_);                                                   /* 0c0f push ds */
    PUSH(ES_);                                                   /* 0c10 push es */
    PUSH(0x0c14); speed_delay();                                 /* 0c11 call 0x13c1 */
    CYC(23);
    PUSH(0x0c17); screen_flip();                                 /* 0c14 call 0x1385 */
    CYC(51);
    ES_ = POP();                                                 /* 0c17 pop es */
    DS_ = POP();                                                 /* 0c18 pop ds */
    SI = 0x4570;                                                 /* 0c19 mov si, 0x4570 */
    PUSH(0x0c1f); sound_tone();                                  /* 0c1c call 0xab4 */
    CYC(71);
    BP = POP();                                                  /* 0c1f pop bp */
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0x8));          /* 0c20 add word ptr [0x4293], 8 */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 0c25 dec byte ptr [0x4295] */
    if (!ZF) goto L0c0b;                                         /* 0c29 jne 0xc0b */
L0c2b:
    CYC(53);
    PUSH(DS_);                                                   /* 0c2b push ds */
    PUSH(ES_);                                                   /* 0c2c push es */
    PUSH(0x0c30); speed_delay();                                 /* 0c2d call 0x13c1 */
    CYC(23);
    PUSH(0x0c33); screen_flip();                                 /* 0c30 call 0x1385 */
    CYC(60);
    ES_ = POP();                                                 /* 0c33 pop es */
    DS_ = POP();                                                 /* 0c34 pop ds */
                                                                 /* 0c35 cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L0c44;                         /* 0c3a je 0xc44 */
    CYC(23);
    PUSH(0x0c3f); joy_calibrate();                               /* 0c3c call 0x358 */
    CYC(15);                                                     /* 0c3f cmp ah, 0 */
    if (AH != 0x0) goto L0c47;                                   /* 0c42 jne 0xc47 */
L0c44:
    CYC(23);
    PUSH(0x0c47); wait_key();                                    /* 0c44 call 0x13d2 */
L0c47:
    CYC(15);                                                     /* 0c47 cmp ah, 0x1c */
    if (AH != 0x1c) goto L0c2b;                                  /* 0c4a jne 0xc2b */
    CYC(44);
    ES_ = POP();                                                 /* 0c4c pop es */
    DS_ = POP();                                                 /* 0c4d pop ds */
    SP += 2; return;                                             /* 0c4e ret  */
}

/* 0c4f f_0c4f */
void f_0c4f(void)
{
    FTRACE(0x0c4f);
    CYC(49);
    DX = 0x5d85;                                                 /* 0c4f mov dx, 0x5d85 */
    CX = 0x3e82;                                                 /* 0c52 mov cx, 0x3e82 */
    WW(DS_, read_buf, 0x1f0);                                    /* 0c55 mov word ptr [0x45bc], 0x1f0 */
    PUSH(0x0c5e); file_load();                                   /* 0c5b call 0xa74 */
    CYC(23);
    PUSH(0x0c61); f_0e61();                                      /* 0c5e call 0xe61 */
L0c61:
    CYC(23);
    PUSH(0x0c64); speed_delay();                                 /* 0c61 call 0x13c1 */
    CYC(23);
    PUSH(0x0c67); screen_flip();                                 /* 0c64 call 0x1385 */
    CYC(36);                                                     /* 0c67 cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L0c76;                         /* 0c6c je 0xc76 */
    CYC(23);
    PUSH(0x0c71); joy_calibrate();                               /* 0c6e call 0x358 */
    CYC(15);                                                     /* 0c71 cmp ah, 0 */
    if (AH != 0x0) goto L0c79;                                   /* 0c74 jne 0xc79 */
L0c76:
    CYC(23);
    PUSH(0x0c79); wait_key();                                    /* 0c76 call 0x13d2 */
L0c79:
    CYC(15);                                                     /* 0c79 cmp ah, 0xff */
    if (AH == 0xff) goto L0c61;                                  /* 0c7c je 0xc61 */
    CYC(15);                                                     /* 0c7e cmp ah, 0x10 */
    if (AH != 0x10) goto L0c89;                                  /* 0c81 jne 0xc89 */
    CYC(34);
    WB(DS_, 0x5de4, 0x1);                                        /* 0c83 mov byte ptr [0x5de4], 1 */
    SP += 2; return;                                             /* 0c88 ret  */
L0c89:
    CYC(15);                                                     /* 0c89 cmp ah, 0x1f */
    if (AH != 0x1f) goto L0c95;                                  /* 0c8c jne 0xc95 */
    CYC(39);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 0c8e xor byte ptr [0x5cbc], 1 */
    goto L0c61;                                                  /* 0c93 jmp 0xc61 */
L0c95:
    CYC(15);                                                     /* 0c95 cmp ah, 0x13 */
    if (AH != 0x13) goto L0c9f;                                  /* 0c98 jne 0xc9f */
    CYC(23);
    PUSH(0x0c9d); f_0e8a();                                      /* 0c9a call 0xe8a */
    CYC(15);
    goto L0c61;                                                  /* 0c9d jmp 0xc61 */
L0c9f:
    CYC(15);                                                     /* 0c9f cmp ah, 1 */
    if (AH != 0x1) goto L0cb1;                                   /* 0ca2 jne 0xcb1 */
    CYC(23);
    PUSH(0x0ca7); text_screen();                                 /* 0ca4 call 0x1b76 */
    CYC(36);                                                     /* 0ca7 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L0caf;                      /* 0cac jne 0xcaf */
    CYC(20);
    SP += 2; return;                                             /* 0cae ret  */
L0caf:
    CYC(15);
    goto L0c61;                                                  /* 0caf jmp 0xc61 */
L0cb1:
    CYC(37);
    WB(DS_, 0x1f0, AH);                                          /* 0cb1 mov byte ptr [0x1f0], ah */
    PUSH(0x0cb8); f_0e61();                                      /* 0cb5 call 0xe61 */
    CYC(29);
    AH = RB(DS_, 0x1f0);                                         /* 0cb8 mov ah, byte ptr [0x1f0] */
                                                                 /* 0cbc cmp ah, 0x4b */
    if (AH != 0x4b) goto L0cd8;                                  /* 0cbf jne 0xcd8 */
L0cc1:
    CYC(36);                                                     /* 0cc1 cmp word ptr [0x4078], 0 */
    if ((int16_t)RW(DS_, 0x4078) > (int16_t)0x0) goto L0cd1;     /* 0cc6 jg 0xcd1 */
    CYC(33);
    WW(DS_, 0x4078, 0x9);                                        /* 0cc8 mov word ptr [0x4078], 9 */
    goto L0d56;                                                  /* 0cce jmp 0xd56 */
L0cd1:
    CYC(38);
    WW(DS_, 0x4078, (uint16_t)(RW(DS_, 0x4078) - 1));            /* 0cd1 dec word ptr [0x4078] */
    goto L0d56;                                                  /* 0cd5 jmp 0xd56 */
L0cd8:
    CYC(15);                                                     /* 0cd8 cmp ah, 0x24 */
    if (AH == 0x24) goto L0cc1;                                  /* 0cdb je 0xcc1 */
    CYC(15);                                                     /* 0cdd cmp ah, 0x4d */
    if (AH != 0x4d) goto L0cf9;                                  /* 0ce0 jne 0xcf9 */
L0ce2:
    CYC(36);                                                     /* 0ce2 cmp word ptr [0x4078], 9 */
    if ((int16_t)RW(DS_, 0x4078) < (int16_t)0x9) goto L0cf2;     /* 0ce7 jl 0xcf2 */
    CYC(33);
    WW(DS_, 0x4078, 0x0);                                        /* 0ce9 mov word ptr [0x4078], 0 */
    goto L0d56;                                                  /* 0cef jmp 0xd56 */
L0cf2:
    CYC(38);
    WW(DS_, 0x4078, (uint16_t)(RW(DS_, 0x4078) + 1));            /* 0cf2 inc word ptr [0x4078] */
    goto L0d56;                                                  /* 0cf6 jmp 0xd56 */
L0cf9:
    CYC(15);                                                     /* 0cf9 cmp ah, 0x26 */
    if (AH == 0x26) goto L0ce2;                                  /* 0cfc je 0xce2 */
    CYC(15);                                                     /* 0cfe cmp ah, 0x48 */
    if (AH == 0x48) goto L0d0d;                                  /* 0d01 je 0xd0d */
    CYC(15);                                                     /* 0d03 cmp ah, 0x17 */
    if (AH == 0x17) goto L0d0d;                                  /* 0d06 je 0xd0d */
    CYC(15);                                                     /* 0d08 cmp ah, 0x50 */
    if (AH != 0x50) goto L0d21;                                  /* 0d0b jne 0xd21 */
L0d0d:
    CYC(36);
    AX = RW(DS_, 0x4078);                                        /* 0d0d mov ax, word ptr [0x4078] */
    AX -= 0x5;                                                   /* 0d10 sub ax, 5 */
                                                                 /* 0d13 test ax, 0x8000 */
    if ((uint16_t)(AX & 0x8000) == 0) goto L0d1b;                /* 0d16 je 0xd1b */
    CYC(3);
    AX += 0xa;                                                   /* 0d18 add ax, 0xa */
L0d1b:
    CYC(33);
    WW(DS_, 0x4078, AX);                                         /* 0d1b mov word ptr [0x4078], ax */
    goto L0d56;                                                  /* 0d1e jmp 0xd56 */
L0d21:
    CYC(15);                                                     /* 0d21 cmp ah, 0x32 */
    if (AH == 0x32) goto L0d0d;                                  /* 0d24 je 0xd0d */
    CYC(15);                                                     /* 0d26 cmp ah, 0xb */
    if (AH != 0xb) goto L0d34;                                   /* 0d29 jne 0xd34 */
    CYC(33);
    WW(DS_, 0x4078, 0x0);                                        /* 0d2b mov word ptr [0x4078], 0 */
    goto L0d56;                                                  /* 0d31 jmp 0xd56 */
L0d34:
    CYC(15);                                                     /* 0d34 cmp ah, 0x1c */
    if (AH == 0x1c) goto L0d5c;                                  /* 0d37 je 0xd5c */
    CYC(15);                                                     /* 0d39 cmp ah, 0x39 */
    if (AH == 0x39) goto L0d5c;                                  /* 0d3c je 0xd5c */
    CYC(15);                                                     /* 0d3e cmp ah, 2 */
    if ((int8_t)AH >= (int8_t)0x2) goto L0d46;                   /* 0d41 jge 0xd46 */
    CYC(15);
    goto L0d56;                                                  /* 0d43 jmp 0xd56 */
L0d46:
    CYC(15);                                                     /* 0d46 cmp ah, 0xa */
    if ((int8_t)AH <= (int8_t)0xa) goto L0d4e;                   /* 0d49 jle 0xd4e */
    CYC(15);
    goto L0d56;                                                  /* 0d4b jmp 0xd56 */
L0d4e:
    CYC(28);
    AL = AH;                                                     /* 0d4e mov al, ah */
    AH = 0;                                                      /* 0d50 xor ah, ah */
    AX--;                                                        /* 0d52 dec ax */
    WW(DS_, 0x4078, AX);                                         /* 0d53 mov word ptr [0x4078], ax */
L0d56:
    CYC(23);
    PUSH(0x0d59); f_0e61();                                      /* 0d56 call 0xe61 */
    CYC(15);
    goto L0c61;                                                  /* 0d59 jmp 0xc61 */
L0d5c:
    CYC(23);
    PUSH(0x0d5f); f_0e61();                                      /* 0d5c call 0xe61 */
    CYC(23);
    PUSH(0x0d62); f_0e3b();                                      /* 0d5f call 0xe3b */
L0d62:
    CYC(23);
    PUSH(0x0d65); speed_delay();                                 /* 0d62 call 0x13c1 */
    CYC(23);
    PUSH(0x0d68); screen_flip();                                 /* 0d65 call 0x1385 */
    CYC(36);                                                     /* 0d68 cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L0d77;                         /* 0d6d je 0xd77 */
    CYC(23);
    PUSH(0x0d72); joy_calibrate();                               /* 0d6f call 0x358 */
    CYC(15);                                                     /* 0d72 cmp ah, 0 */
    if (AH != 0x0) goto L0d7a;                                   /* 0d75 jne 0xd7a */
L0d77:
    CYC(23);
    PUSH(0x0d7a); wait_key();                                    /* 0d77 call 0x13d2 */
L0d7a:
    CYC(15);                                                     /* 0d7a cmp ah, 0xff */
    if (AH == 0xff) goto L0d62;                                  /* 0d7d je 0xd62 */
    CYC(15);                                                     /* 0d7f cmp ah, 0x10 */
    if (AH != 0x10) goto L0d8a;                                  /* 0d82 jne 0xd8a */
    CYC(34);
    WB(DS_, 0x5de4, 0x1);                                        /* 0d84 mov byte ptr [0x5de4], 1 */
    SP += 2; return;                                             /* 0d89 ret  */
L0d8a:
    CYC(15);                                                     /* 0d8a cmp ah, 0x1f */
    if (AH != 0x1f) goto L0d96;                                  /* 0d8d jne 0xd96 */
    CYC(39);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 0d8f xor byte ptr [0x5cbc], 1 */
    goto L0d62;                                                  /* 0d94 jmp 0xd62 */
L0d96:
    CYC(15);                                                     /* 0d96 cmp ah, 0x13 */
    if (AH != 0x13) goto L0da0;                                  /* 0d99 jne 0xda0 */
    CYC(23);
    PUSH(0x0d9e); f_0e8a();                                      /* 0d9b call 0xe8a */
    CYC(15);
    goto L0d62;                                                  /* 0d9e jmp 0xd62 */
L0da0:
    CYC(15);                                                     /* 0da0 cmp ah, 1 */
    if (AH != 0x1) goto L0db2;                                   /* 0da3 jne 0xdb2 */
    CYC(23);
    PUSH(0x0da8); text_screen();                                 /* 0da5 call 0x1b76 */
    CYC(36);                                                     /* 0da8 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L0db0;                      /* 0dad jne 0xdb0 */
    CYC(20);
    SP += 2; return;                                             /* 0daf ret  */
L0db0:
    CYC(15);
    goto L0d62;                                                  /* 0db0 jmp 0xd62 */
L0db2:
    CYC(37);
    WB(DS_, 0x1f0, AH);                                          /* 0db2 mov byte ptr [0x1f0], ah */
    PUSH(0x0db9); f_0e3b();                                      /* 0db6 call 0xe3b */
    CYC(29);
    AH = RB(DS_, 0x1f0);                                         /* 0db9 mov ah, byte ptr [0x1f0] */
                                                                 /* 0dbd cmp ah, 0x4b */
    if (AH != 0x4b) goto L0dd9;                                  /* 0dc0 jne 0xdd9 */
L0dc2:
    CYC(36);                                                     /* 0dc2 cmp word ptr [0x5cbe], 0 */
    if ((int16_t)RW(DS_, 0x5cbe) > (int16_t)0x0) goto L0dd2;     /* 0dc7 jg 0xdd2 */
    CYC(33);
    WW(DS_, 0x5cbe, 0x5);                                        /* 0dc9 mov word ptr [0x5cbe], 5 */
    goto L0e31;                                                  /* 0dcf jmp 0xe31 */
L0dd2:
    CYC(38);
    WW(DS_, 0x5cbe, (uint16_t)(RW(DS_, 0x5cbe) - 1));            /* 0dd2 dec word ptr [0x5cbe] */
    goto L0e31;                                                  /* 0dd6 jmp 0xe31 */
L0dd9:
    CYC(15);                                                     /* 0dd9 cmp ah, 0x24 */
    if (AH == 0x24) goto L0dc2;                                  /* 0ddc je 0xdc2 */
    CYC(15);                                                     /* 0dde cmp ah, 0x4d */
    if (AH != 0x4d) goto L0dfa;                                  /* 0de1 jne 0xdfa */
L0de3:
    CYC(36);                                                     /* 0de3 cmp word ptr [0x5cbe], 5 */
    if ((int16_t)RW(DS_, 0x5cbe) < (int16_t)0x5) goto L0df3;     /* 0de8 jl 0xdf3 */
    CYC(33);
    WW(DS_, 0x5cbe, 0x0);                                        /* 0dea mov word ptr [0x5cbe], 0 */
    goto L0e31;                                                  /* 0df0 jmp 0xe31 */
L0df3:
    CYC(38);
    WW(DS_, 0x5cbe, (uint16_t)(RW(DS_, 0x5cbe) + 1));            /* 0df3 inc word ptr [0x5cbe] */
    goto L0e31;                                                  /* 0df7 jmp 0xe31 */
L0dfa:
    CYC(15);                                                     /* 0dfa cmp ah, 0x26 */
    if (AH == 0x26) goto L0de3;                                  /* 0dfd je 0xde3 */
    CYC(15);                                                     /* 0dff cmp ah, 0x48 */
    if (AH == 0x48) goto L0e0e;                                  /* 0e02 je 0xe0e */
    CYC(15);                                                     /* 0e04 cmp ah, 0x17 */
    if (AH == 0x17) goto L0e0e;                                  /* 0e07 je 0xe0e */
    CYC(15);                                                     /* 0e09 cmp ah, 0x50 */
    if (AH != 0x50) goto L0e22;                                  /* 0e0c jne 0xe22 */
L0e0e:
    CYC(36);
    AX = RW(DS_, 0x5cbe);                                        /* 0e0e mov ax, word ptr [0x5cbe] */
    AX -= 0x3;                                                   /* 0e11 sub ax, 3 */
                                                                 /* 0e14 test ax, 0x8000 */
    if ((uint16_t)(AX & 0x8000) == 0) goto L0e1c;                /* 0e17 je 0xe1c */
    CYC(3);
    AX += 0x6;                                                   /* 0e19 add ax, 6 */
L0e1c:
    CYC(33);
    WW(DS_, 0x5cbe, AX);                                         /* 0e1c mov word ptr [0x5cbe], ax */
    goto L0e31;                                                  /* 0e1f jmp 0xe31 */
L0e22:
    CYC(15);                                                     /* 0e22 cmp ah, 0x32 */
    if (AH == 0x32) goto L0e0e;                                  /* 0e25 je 0xe0e */
    CYC(15);                                                     /* 0e27 cmp ah, 0x1c */
    if (AH == 0x1c) goto L0e37;                                  /* 0e2a je 0xe37 */
    CYC(15);                                                     /* 0e2c cmp ah, 0x39 */
    if (AH == 0x39) goto L0e37;                                  /* 0e2f je 0xe37 */
L0e31:
    CYC(23);
    PUSH(0x0e34); f_0e3b();                                      /* 0e31 call 0xe3b */
    CYC(15);
    goto L0d62;                                                  /* 0e34 jmp 0xd62 */
L0e37:
    CYC(23);
    PUSH(0x0e3a); f_07b1();                                      /* 0e37 call 0x7b1 */
    CYC(20);
    SP += 2; return;                                             /* 0e3a ret  */
}

/* 0e3b f_0e3b */
void f_0e3b(void)
{
    FTRACE(0x0e3b);
    CYC(46);
    BX = RW(DS_, 0x5cbe);                                        /* 0e3b mov bx, word ptr [0x5cbe] */
    BX <<= 1;                                                    /* 0e3f shl bx, 1 */
    DI = RW(DS_, (uint16_t)(BX + 0x5cc0));                       /* 0e41 mov di, word ptr [bx + 0x5cc0] */
    BX = 0x14;                                                   /* 0e45 mov bx, 0x14 */
    AX = 0xff3f;                                                 /* 0e48 mov ax, 0xff3f */
L0e4b:
    CYC(90);
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ AX));                   /* 0e4b xor word ptr es:[di], ax */
    WW(ES_, (uint16_t)(DI + 0x2), (uint16_t)(RW(ES_, (uint16_t)(DI + 0x2)) ^ 0xffff));  /* 0e4e xor word ptr es:[di + 2], 0xffff */
    WW(ES_, (uint16_t)(DI + 0x4), (uint16_t)(RW(ES_, (uint16_t)(DI + 0x4)) ^ 0xffff));  /* 0e54 xor word ptr es:[di + 4], 0xffff */
    DI += 0x50;                                                  /* 0e5a add di, 0x50 */
    BX--;                                                        /* 0e5d dec bx */
    if ((uint16_t)BX != 0) goto L0e4b;                           /* 0e5e jne 0xe4b */
    CYC(20);
    SP += 2; return;                                             /* 0e60 ret  */
}

/* 0e61 f_0e61 */
void f_0e61(void)
{
    FTRACE(0x0e61);
    CYC(45);
    BX = RW(DS_, 0x4078);                                        /* 0e61 mov bx, word ptr [0x4078] */
    BX <<= 1;                                                    /* 0e65 shl bx, 1 */
    DI = screen_buf;                                             /* 0e67 mov di, 0x1f2 */
    DI += RW(DS_, (uint16_t)(BX + 0x42bc));                      /* 0e6a add di, word ptr [bx + 0x42bc] */
    BX = 0x14;                                                   /* 0e6e mov bx, 0x14 */
    AX = 0xff3f;                                                 /* 0e71 mov ax, 0xff3f */
L0e74:
    CYC(90);
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ AX));                   /* 0e74 xor word ptr es:[di], ax */
    WW(ES_, (uint16_t)(DI + 0x2), (uint16_t)(RW(ES_, (uint16_t)(DI + 0x2)) ^ 0xffff));  /* 0e77 xor word ptr es:[di + 2], 0xffff */
    WW(ES_, (uint16_t)(DI + 0x4), (uint16_t)(RW(ES_, (uint16_t)(DI + 0x4)) ^ 0xffff));  /* 0e7d xor word ptr es:[di + 4], 0xffff */
    DI += 0x50;                                                  /* 0e83 add di, 0x50 */
    BX--;                                                        /* 0e86 dec bx */
    if ((uint16_t)BX != 0) goto L0e74;                           /* 0e87 jne 0xe74 */
    CYC(20);
    SP += 2; return;                                             /* 0e89 ret  */
}

/* 0e8a f_0e8a */
void f_0e8a(void)
{
    FTRACE(0x0e8a);
    CYC(39);
    DI = 0x45ef;                                                 /* 0e8a mov di, 0x45ef */
    SI = 0x27ce;                                                 /* 0e8d mov si, 0x27ce */
    BL = 0x38;                                                   /* 0e90 mov bl, 0x38 */
    BH = 0xf;                                                    /* 0e92 mov bh, 0xf */
    PUSH(0x0e97); save_rect();                                   /* 0e94 call 0x56c */
    CYC(56);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 0e97 mov word ptr [0x5cd0], 0xffff */
    DI = 0x27ce;                                                 /* 0e9d mov di, 0x27ce */
    BL = 0x38;                                                   /* 0ea0 mov bl, 0x38 */
    BH = 0xf;                                                    /* 0ea2 mov bh, 0xf */
    AL = 0;                                                      /* 0ea4 xor al, al */
    PUSH(0x0ea9); fill_rect();                                   /* 0ea6 call 0x553 */
    CYC(35);
    DI = 0x281e;                                                 /* 0ea9 mov di, 0x281e */
    BL = 0x38;                                                   /* 0eac mov bl, 0x38 */
    BH = 0xd;                                                    /* 0eae mov bh, 0xd */
    PUSH(0x0eb3); restore_rect();                                /* 0eb0 call 0x595 */
    CYC(63);
    WW(DS_, 0x4291, 0xf);                                        /* 0eb3 mov word ptr [0x4291], 0xf */
    WW(DS_, 0x4293, 0x7c);                                       /* 0eb9 mov word ptr [0x4293], 0x7c */
    BP = 0x5dc9;                                                 /* 0ebf mov bp, 0x5dc9 */
    PUSH(0x0ec5); f_1e3c();                                      /* 0ec2 call 0x1e3c */
L0ec5:
    CYC(23);
    PUSH(0x0ec8); speed_delay();                                 /* 0ec5 call 0x13c1 */
    CYC(23);
    PUSH(0x0ecb); screen_flip();                                 /* 0ec8 call 0x1385 */
    CYC(23);
    PUSH(0x0ece); wait_key();                                    /* 0ecb call 0x13d2 */
    CYC(15);                                                     /* 0ece cmp ah, 0x31 */
    if (AH != 0x31) goto L0ed6;                                  /* 0ed1 jne 0xed6 */
    CYC(15);
    goto L0f0e;                                                  /* 0ed3 jmp 0xf0e */
L0ed6:
    CYC(15);                                                     /* 0ed6 cmp ah, 0x15 */
    if (AH == 0x15) goto L0edd;                                  /* 0ed9 je 0xedd */
    CYC(15);
    goto L0ec5;                                                  /* 0edb jmp 0xec5 */
L0edd:
    CYC(8);
    DI = 0x449c;                                                 /* 0edd mov di, 0x449c */
    BX = 0xa;                                                    /* 0ee0 mov bx, 0xa */
L0ee3:
    CYC(68);
    CX = 0xf;                                                    /* 0ee3 mov cx, 0xf */
    SI = 0x448c;                                                 /* 0ee6 mov si, 0x448c */
    rep_movsb(DS_);                                              /* 0ee9 rep movsb byte ptr es:[di], byte ptr [si] */
    AX = 0;                                                      /* 0eeb xor ax, ax */
    STOSW();                                                     /* 0eed stosw word ptr es:[di], ax */
    STOSW();                                                     /* 0eee stosw word ptr es:[di], ax */
    DI++;                                                        /* 0eef inc di */
    BX--;                                                        /* 0ef0 dec bx */
    if ((uint16_t)BX != 0) goto L0ee3;                           /* 0ef1 jne 0xee3 */
    CYC(83);
    DX = 0x4483;                                                 /* 0ef3 mov dx, 0x4483 */
    AL = 0x2;                                                    /* 0ef6 mov al, 2 */
    AH = 0x3d;                                                   /* 0ef8 mov ah, 0x3d */
    int21();                                                     /* 0efa int 0x21 */
    CYC(90);
    BX = AX;                                                     /* 0efc mov bx, ax */
    DX = 0x449b;                                                 /* 0efe mov dx, 0x449b */
    CX = 0xc8;                                                   /* 0f01 mov cx, 0xc8 */
    AL = 0;                                                      /* 0f04 xor al, al */
    AH = 0x40;                                                   /* 0f06 mov ah, 0x40 */
    int21();                                                     /* 0f08 int 0x21 */
    CYC(75);
    AH = 0x3e;                                                   /* 0f0a mov ah, 0x3e */
    int21();                                                     /* 0f0c int 0x21 */
L0f0e:
    CYC(27);
    SI = 0x45ef;                                                 /* 0f0e mov si, 0x45ef */
    PUSH(0x0f14); blit_list();                                   /* 0f11 call 0xa59 */
    CYC(20);
    SP += 2; return;                                             /* 0f14 ret  */
}

/* 0f15 f_0f15 */
void f_0f15(void)
{
    FTRACE(0x0f15);
    CYC(295);
    AX = 0;                                                      /* 0f15 xor ax, ax */
    WB(DS_, 0x5de5, AL);                                         /* 0f17 mov byte ptr [0x5de5], al */
    WB(DS_, 0x629a, AL);                                         /* 0f1a mov byte ptr [0x629a], al */
    WB(DS_, 0x4297, AL);                                         /* 0f1d mov byte ptr [0x4297], al */
    WW(DS_, tile_flip, AX);                                      /* 0f20 mov word ptr [0xef], ax */
    WW(DS_, 0x5cbe, AX);                                         /* 0f23 mov word ptr [0x5cbe], ax */
    WW(DS_, 0x4097, AX);                                         /* 0f26 mov word ptr [0x4097], ax */
    WW(DS_, 0x409f, AX);                                         /* 0f29 mov word ptr [0x409f], ax */
    WW(DS_, 0x4078, 0x5);                                        /* 0f2c mov word ptr [0x4078], 5 */
    CX = 0x7;                                                    /* 0f32 mov cx, 7 */
    DI = 0x4082;                                                 /* 0f35 mov di, 0x4082 */
    rep_stosw();                                                 /* 0f38 rep stosw word ptr es:[di], ax */
    CX = 0x7;                                                    /* 0f3a mov cx, 7 */
    DI = 0x4090;                                                 /* 0f3d mov di, 0x4090 */
    rep_stosb();                                                 /* 0f40 rep stosb byte ptr es:[di], al */
    WB(DS_, 0x4237, AL);                                         /* 0f42 mov byte ptr [0x4237], al */
    WW(DS_, 0x407a, AX);                                         /* 0f45 mov word ptr [0x407a], ax */
    WB(DS_, 0x5cbb, 0x0);                                        /* 0f48 mov byte ptr [0x5cbb], 0 */
    WB(DS_, 0x5db1, 0x0);                                        /* 0f4d mov byte ptr [0x5db1], 0 */
    WB(DS_, 0x5db2, 0x0);                                        /* 0f52 mov byte ptr [0x5db2], 0 */
    WW(CS_, 0x1, 0x0);                                           /* 0f57 mov word ptr cs:[1], 0 */
    WB(CS_, 0x3, 0x0);                                           /* 0f5e mov byte ptr cs:[3], 0 */
    SP += 2; return;                                             /* 0f64 ret  */
}

/* 0f65 f_0f65 */
void f_0f65(void)
{
    FTRACE(0x0f65);
    CYC(82);
    DX = 0x4483;                                                 /* 0f65 mov dx, 0x4483 */
    AL = 0;                                                      /* 0f68 xor al, al */
    AH = 0x3d;                                                   /* 0f6a mov ah, 0x3d */
    int21();                                                     /* 0f6c int 0x21 */
    CYC(87);
    BX = AX;                                                     /* 0f6e mov bx, ax */
    CX = 0xc8;                                                   /* 0f70 mov cx, 0xc8 */
    DX = 0x449b;                                                 /* 0f73 mov dx, 0x449b */
    AH = 0x3f;                                                   /* 0f76 mov ah, 0x3f */
    int21();                                                     /* 0f78 int 0x21 */
    CYC(75);
    AH = 0x3e;                                                   /* 0f7a mov ah, 0x3e */
    int21();                                                     /* 0f7c int 0x21 */
    CYC(41);
    WW(DS_, 0x4563, 0x0);                                        /* 0f7e mov word ptr [0x4563], 0 */
    PUSH(0x0f87); clear_screen_buf();                            /* 0f84 call 0x13f2 */
    CYC(81);
    WW(DS_, 0x5cd0, 0xaaaa);                                     /* 0f87 mov word ptr [0x5cd0], 0xaaaa */
    WW(DS_, 0x4291, 0x18);                                       /* 0f8d mov word ptr [0x4291], 0x18 */
    WW(DS_, 0x4293, 0x17);                                       /* 0f93 mov word ptr [0x4293], 0x17 */
    BP = 0x43ae;                                                 /* 0f99 mov bp, 0x43ae */
    PUSH(0x0f9f); f_1e3c();                                      /* 0f9c call 0x1e3c */
    CYC(82);
    DI = 0x1008;                                                 /* 0f9f mov di, 0x1008 */
    AX = 0xaaaa;                                                 /* 0fa2 mov ax, 0xaaaa */
    CX = 0x22;                                                   /* 0fa5 mov cx, 0x22 */
    rep_stosw();                                                 /* 0fa8 rep stosw word ptr es:[di], ax */
    DI = 0x39e8;                                                 /* 0faa mov di, 0x39e8 */
    CX = 0x22;                                                   /* 0fad mov cx, 0x22 */
    rep_stosw();                                                 /* 0fb0 rep stosw word ptr es:[di], ax */
    AX = RW(DS_, 0x407a);                                        /* 0fb2 mov ax, word ptr [0x407a] */
    WW(DS_, 0x448a, AX);                                         /* 0fb5 mov word ptr [0x448a], ax */
    CX = 0xa;                                                    /* 0fb8 mov cx, 0xa */
    SI = 0x44ab;                                                 /* 0fbb mov si, 0x44ab */
L0fbe:
    CYC(25);                                                     /* 0fbe cmp ax, word ptr [si] */
    if (AX >= RW(DS_, SI)) goto L0fca;                           /* 0fc0 jae 0xfca */
    CYC(20);
    SI += 0x14;                                                  /* 0fc2 add si, 0x14 */
    if (--CX) goto L0fbe;                                        /* 0fc5 loop 0xfbe */
    CYC(15);
    goto L1004;                                                  /* 0fc7 jmp 0x1004 */
L0fca:
    CYC(51);
    PUSH(SI);                                                    /* 0fca push si */
    DL = 0xa;                                                    /* 0fcb mov dl, 0xa */
    DL -= CL;                                                    /* 0fcd sub dl, cl */
    WB(DS_, 0x4565, DL);                                         /* 0fcf mov byte ptr [0x4565], dl */
    CX--;                                                        /* 0fd3 dec cx */
    if ((uint16_t)CX == 0) goto L0fec;                           /* 0fd4 je 0xfec */
    CYC(11);
    SI = 0x454e;                                                 /* 0fd6 mov si, 0x454e */
    DI = SI;                                                     /* 0fd9 mov di, si */
    DI += 0x14;                                                  /* 0fdb add di, 0x14 */
L0fde:
    CYC(4);
    DL = 0x14;                                                   /* 0fde mov dl, 0x14 */
L0fe0:
    CYC(49);
    DH = RB(DS_, SI);                                            /* 0fe0 mov dh, byte ptr [si] */
    WB(DS_, DI, DH);                                             /* 0fe2 mov byte ptr [di], dh */
    SI--;                                                        /* 0fe4 dec si */
    DI--;                                                        /* 0fe5 dec di */
    DL--;                                                        /* 0fe6 dec dl */
    if ((uint8_t)DL != 0) goto L0fe0;                            /* 0fe8 jne 0xfe0 */
    CYC(17);
    if (--CX) goto L0fde;                                        /* 0fea loop 0xfde */
L0fec:
    CYC(74);
    SI = POP();                                                  /* 0fec pop si */
    WW(DS_, SI, AX);                                             /* 0fed mov word ptr [si], ax */
    CX = RW(DS_, 0x4078);                                        /* 0fef mov cx, word ptr [0x4078] */
    WW(DS_, (uint16_t)(SI + 0x2), CX);                           /* 0ff3 mov word ptr [si + 2], cx */
    CX = 0xf;                                                    /* 0ff6 mov cx, 0xf */
    DH = 0x20;                                                   /* 0ff9 mov dh, 0x20 */
L0ffb:
    CYC(34);
    SI--;                                                        /* 0ffb dec si */
    WB(DS_, SI, DH);                                             /* 0ffc mov byte ptr [si], dh */
    if (--CX) goto L0ffb;                                        /* 0ffe loop 0xffb */
    CYC(18);
    WW(DS_, 0x4563, SI);                                         /* 1000 mov word ptr [0x4563], si */
L1004:
    CYC(54);
    WB(DS_, 0x4566, 0x0);                                        /* 1004 mov byte ptr [0x4566], 0 */
    WB(DS_, 0x4567, 0xe);                                        /* 1009 mov byte ptr [0x4567], 0xe */
    WW(ES_, 0x4293, 0x37);                                       /* 100e mov word ptr es:[0x4293], 0x37 */
    CX = 0xa;                                                    /* 1015 mov cx, 0xa */
    BP = 0x449b;                                                 /* 1018 mov bp, 0x449b */
L101b:
    CYC(56);
    PUSH(CX);                                                    /* 101b push cx */
    WW(ES_, 0x4291, 0xe);                                        /* 101c mov word ptr es:[0x4291], 0xe */
    PUSH(0x1026); f_1e3c();                                      /* 1023 call 0x1e3c */
    CYC(34);
    SI = BP;                                                     /* 1026 mov si, bp */
    BP += 0x2;                                                   /* 1028 add bp, 2 */
    PUSH(BP);                                                    /* 102b push bp */
    DI = 0x4082;                                                 /* 102c mov di, 0x4082 */
    DL = 0x5;                                                    /* 102f mov dl, 5 */
    DH = 0x20;                                                   /* 1031 mov dh, 0x20 */
L1033:
    CYC(32);
    DI--;                                                        /* 1033 dec di */
    WB(DS_, DI, DH);                                             /* 1034 mov byte ptr [di], dh */
    DL--;                                                        /* 1036 dec dl */
    if ((uint8_t)DL != 0) goto L1033;                            /* 1038 jne 0x1033 */
    CYC(41);
    WW(DS_, 0x1ec, 0x5);                                         /* 103a mov word ptr [0x1ec], 5 */
    PUSH(0x1043); f_1ddb();                                      /* 1040 call 0x1ddb */
    CYC(51);
    WW(ES_, 0x4291, (uint16_t)(RW(ES_, 0x4291) + 0x2e));         /* 1043 add word ptr es:[0x4291], 0x2e */
    BP = 0x407c;                                                 /* 1049 mov bp, 0x407c */
    PUSH(0x104f); f_1e3c();                                      /* 104c call 0x1e3c */
    CYC(93);
    BP = POP();                                                  /* 104f pop bp */
    SI = BP;                                                     /* 1050 mov si, bp */
    BP += 0x2;                                                   /* 1052 add bp, 2 */
    PUSH(BP);                                                    /* 1055 push bp */
    DI = 0x4569;                                                 /* 1056 mov di, 0x4569 */
    WB(DS_, DI, 0x20);                                           /* 1059 mov byte ptr [di], 0x20 */
    WW(DS_, 0x1ec, 0x1);                                         /* 105c mov word ptr [0x1ec], 1 */
    PUSH(0x1065); f_1ddb();                                      /* 1062 call 0x1ddb */
    CYC(51);
    WW(DS_, 0x4291, (uint16_t)(RW(DS_, 0x4291) - 0x7));          /* 1065 sub word ptr [0x4291], 7 */
    BP = 0x4568;                                                 /* 106a mov bp, 0x4568 */
    PUSH(0x1070); f_1e3c();                                      /* 106d call 0x1e3c */
    CYC(65);
    WW(ES_, 0x4293, (uint16_t)(RW(ES_, 0x4293) + 0xc));          /* 1070 add word ptr es:[0x4293], 0xc */
    BP = POP();                                                  /* 1076 pop bp */
    CX = POP();                                                  /* 1077 pop cx */
    if (--CX) goto L101b;                                        /* 1078 loop 0x101b */
    CYC(68);
    WW(DS_, 0x4293, 0x37);                                       /* 107a mov word ptr [0x4293], 0x37 */
    WW(DS_, 0x4291, 0x8);                                        /* 1080 mov word ptr [0x4291], 8 */
    WB(DS_, counter, 0x1);                                       /* 1086 mov byte ptr [0x4295], 1 */
    WW(DS_, 0x1ec, 0x2);                                         /* 108b mov word ptr [0x1ec], 2 */
L1091:
    CYC(31);
    SI = counter;                                                /* 1091 mov si, 0x4295 */
    DI = 0x4480;                                                 /* 1094 mov di, 0x4480 */
    PUSH(0x109a); f_1ddb();                                      /* 1097 call 0x1ddb */
    CYC(27);
    BP = 0x447f;                                                 /* 109a mov bp, 0x447f */
    PUSH(0x10a0); f_1e3c();                                      /* 109d call 0x1e3c */
    CYC(83);
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0xc));          /* 10a0 add word ptr [0x4293], 0xc */
    WB(DS_, counter, (uint8_t)(RB(DS_, counter) + 1));           /* 10a5 inc byte ptr [0x4295] */
                                                                 /* 10a9 cmp byte ptr [0x4295], 0xb */
    if (RB(DS_, counter) != 0xb) goto L1091;                     /* 10ae jne 0x1091 */
L10b0:
    CYC(72);
    WW(ES_, 0x4293, 0x37);                                       /* 10b0 mov word ptr es:[0x4293], 0x37 */
    CX = 0;                                                      /* 10b7 xor cx, cx */
    CL = RB(DS_, 0x4565);                                        /* 10b9 mov cl, byte ptr [0x4565] */
    BP = 0x449b;                                                 /* 10bd mov bp, 0x449b */
    WW(ES_, 0x4291, 0xe);                                        /* 10c0 mov word ptr es:[0x4291], 0xe */
                                                                 /* 10c7 cmp cl, 0 */
    if (CL == 0x0) goto L10d7;                                   /* 10ca je 0x10d7 */
L10cc:
    CYC(44);
    BP += 0x14;                                                  /* 10cc add bp, 0x14 */
    WW(ES_, 0x4293, (uint16_t)(RW(ES_, 0x4293) + 0xc));          /* 10cf add word ptr es:[0x4293], 0xc */
    if (--CX) goto L10cc;                                        /* 10d5 loop 0x10cc */
L10d7:
    CYC(80);
    AX = RW(ES_, 0x4293);                                        /* 10d7 mov ax, word ptr es:[0x4293] */
    CL = 0x4;                                                    /* 10db mov cl, 4 */
    AX <<= CL;                                                   /* 10dd shl ax, cl */
    DI = AX;                                                     /* 10df mov di, ax */
    AX <<= 1;                                                    /* 10e1 shl ax, 1 */
    AX <<= 1;                                                    /* 10e3 shl ax, 1 */
    DI += AX;                                                    /* 10e5 add di, ax */
    DI += RW(ES_, 0x4291);                                       /* 10e7 add di, word ptr es:[0x4291] */
    DI += 0x1f2;                                                 /* 10ec add di, 0x1f2 */
    BX = 0x8;                                                    /* 10f0 mov bx, 8 */
    AX = 0;                                                      /* 10f3 xor ax, ax */
L10f5:
    CYC(31);
    CX = 0x10;                                                   /* 10f5 mov cx, 0x10 */
    rep_stosw();                                                 /* 10f8 rep stosw word ptr es:[di], ax */
    DI += 0x30;                                                  /* 10fa add di, 0x30 */
    BX--;                                                        /* 10fd dec bx */
    if ((uint16_t)BX != 0) goto L10f5;                           /* 10fe jne 0x10f5 */
    CYC(23);
    PUSH(0x1103); f_1e3c();                                      /* 1100 call 0x1e3c */
    CYC(36);                                                     /* 1103 cmp word ptr [0x4563], 0 */
    if (RW(DS_, 0x4563) != 0x0) goto L110d;                      /* 1108 jne 0x110d */
    CYC(15);
    goto L11bb;                                                  /* 110a jmp 0x11bb */
L110d:
    CYC(36);
    AX = 0x37;                                                   /* 110d mov ax, 0x37 */
    CX = 0;                                                      /* 1110 xor cx, cx */
    CL = RB(DS_, 0x4565);                                        /* 1112 mov cl, byte ptr [0x4565] */
                                                                 /* 1116 cmp cl, 0 */
    if (CL == 0x0) goto L1120;                                   /* 1119 je 0x1120 */
L111b:
    CYC(20);
    AX += 0xc;                                                   /* 111b add ax, 0xc */
    if (--CX) goto L111b;                                        /* 111e loop 0x111b */
L1120:
    CYC(81);
    CL = 0x4;                                                    /* 1120 mov cl, 4 */
    DX = 0;                                                      /* 1122 xor dx, dx */
    DL = RB(DS_, 0x4567);                                        /* 1124 mov dl, byte ptr [0x4567] */
    AX <<= CL;                                                   /* 1128 shl ax, cl */
    DI = AX;                                                     /* 112a mov di, ax */
    AX <<= 1;                                                    /* 112c shl ax, 1 */
    AX <<= 1;                                                    /* 112e shl ax, 1 */
    DI += AX;                                                    /* 1130 add di, ax */
    DI += DX;                                                    /* 1132 add di, dx */
    DI += 0x1f2;                                                 /* 1134 add di, 0x1f2 */
    PUSH(DI);                                                    /* 1138 push di */
    CX = 0x8;                                                    /* 1139 mov cx, 8 */
L113c:
    CYC(44);
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ 0xffff));               /* 113c xor word ptr es:[di], 0xffff */
    DI += 0x50;                                                  /* 1141 add di, 0x50 */
    if (--CX) goto L113c;                                        /* 1144 loop 0x113c */
    CYC(53);
    PUSH(DS_);                                                   /* 1146 push ds */
    PUSH(ES_);                                                   /* 1147 push es */
    PUSH(0x114b); speed_delay();                                 /* 1148 call 0x13c1 */
    CYC(23);
    PUSH(0x114e); screen_flip();                                 /* 114b call 0x1385 */
    CYC(40);
    ES_ = POP();                                                 /* 114e pop es */
    DS_ = POP();                                                 /* 114f pop ds */
    DI = POP();                                                  /* 1150 pop di */
    CX = 0x8;                                                    /* 1151 mov cx, 8 */
L1154:
    CYC(44);
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ 0xffff));               /* 1154 xor word ptr es:[di], 0xffff */
    DI += 0x50;                                                  /* 1159 add di, 0x50 */
    if (--CX) goto L1154;                                        /* 115c loop 0x1154 */
    CYC(53);
    PUSH(DS_);                                                   /* 115e push ds */
    PUSH(ES_);                                                   /* 115f push es */
    PUSH(0x1163); speed_delay();                                 /* 1160 call 0x13c1 */
    CYC(23);
    PUSH(0x1166); screen_flip();                                 /* 1163 call 0x1385 */
    CYC(23);
    PUSH(0x1169); wait_key();                                    /* 1166 call 0x13d2 */
    CYC(57);
    ES_ = POP();                                                 /* 1169 pop es */
    DS_ = POP();                                                 /* 116a pop ds */
    SI = RW(DS_, 0x4563);                                        /* 116b mov si, word ptr [0x4563] */
                                                                 /* 116f cmp ah, 0xff */
    if (AH == 0xff) goto L1196;                                  /* 1172 je 0x1196 */
    CYC(15);                                                     /* 1174 cmp ah, 0x4b */
    if (AH == 0x4b) goto L117e;                                  /* 1177 je 0x117e */
    CYC(15);                                                     /* 1179 cmp ah, 0xe */
    if (AH != 0xe) goto L1199;                                   /* 117c jne 0x1199 */
L117e:
    CYC(36);                                                     /* 117e cmp byte ptr [0x4567], 0xe */
    if (RB(DS_, 0x4567) == 0xe) goto L1196;                      /* 1183 je 0x1196 */
    CYC(82);
    SI--;                                                        /* 1185 dec si */
    WB(DS_, 0x4566, (uint8_t)(RB(DS_, 0x4566) - 1));             /* 1186 dec byte ptr [0x4566] */
    WB(DS_, SI, 0x20);                                           /* 118a mov byte ptr [si], 0x20 */
    WB(DS_, 0x4567, (uint8_t)(RB(DS_, 0x4567) - 0x2));           /* 118d sub byte ptr [0x4567], 2 */
    WW(DS_, 0x4563, SI);                                         /* 1192 mov word ptr [0x4563], si */
L1196:
    CYC(15);
    goto L10b0;                                                  /* 1196 jmp 0x10b0 */
L1199:
    CYC(15);                                                     /* 1199 cmp ah, 0x1c */
    if (AH == 0x1c) goto L11bb;                                  /* 119c je 0x11bb */
    CYC(36);                                                     /* 119e cmp byte ptr [0x4566], 0xf */
    if ((int8_t)RB(DS_, 0x4566) >= (int8_t)0xf) goto L11b8;      /* 11a3 jge 0x11b8 */
    CYC(97);
    WB(DS_, SI, AL);                                             /* 11a5 mov byte ptr [si], al */
    WB(DS_, 0x4566, (uint8_t)(RB(DS_, 0x4566) + 1));             /* 11a7 inc byte ptr [0x4566] */
    SI++;                                                        /* 11ab inc si */
    WW(DS_, 0x4563, SI);                                         /* 11ac mov word ptr [0x4563], si */
    WB(DS_, 0x4567, (uint8_t)(RB(DS_, 0x4567) + 0x2));           /* 11b0 add byte ptr [0x4567], 2 */
    goto L10b0;                                                  /* 11b5 jmp 0x10b0 */
L11b8:
    CYC(15);
    goto L110d;                                                  /* 11b8 jmp 0x110d */
L11bb:
    CYC(83);
    DX = 0x4483;                                                 /* 11bb mov dx, 0x4483 */
    AL = 0x2;                                                    /* 11be mov al, 2 */
    AH = 0x3d;                                                   /* 11c0 mov ah, 0x3d */
    int21();                                                     /* 11c2 int 0x21 */
    CYC(90);
    BX = AX;                                                     /* 11c4 mov bx, ax */
    DX = 0x449b;                                                 /* 11c6 mov dx, 0x449b */
    CX = 0xc8;                                                   /* 11c9 mov cx, 0xc8 */
    AL = 0;                                                      /* 11cc xor al, al */
    AH = 0x40;                                                   /* 11ce mov ah, 0x40 */
    int21();                                                     /* 11d0 int 0x21 */
    CYC(75);
    AH = 0x3e;                                                   /* 11d2 mov ah, 0x3e */
    int21();                                                     /* 11d4 int 0x21 */
    CYC(20);
    SP += 2; return;                                             /* 11d6 ret  */
}

/* 121a f_121a */
void f_121a(void)
{
    FTRACE(0x121a);
    CYC(90);
    PUSH(ES_);                                                   /* 121a push es */
    BX = 0;                                                      /* 121b xor bx, bx */
    ES_ = BX;                                                    /* 121d mov es, bx */
    BX = RW(ES_, 0x41a);                                         /* 121f mov bx, word ptr es:[0x41a] */
    WW(ES_, 0x41c, BX);
    kbd_flush_hook();                                            /* 1224 mov word ptr es:[0x41c], bx */
    ES_ = POP();                                                 /* 1229 pop es */
    SP += 2; return;                                             /* 122a ret  */
}

/* 122b f_122b */
void f_122b(void)
{
    FTRACE(0x122b);
    CYC(75);
    WB(DS_, 0x5d42, 0x1);                                        /* 122b mov byte ptr [0x5d42], 1 */
    AX = 0xb000;                                                 /* 1230 mov ax, 0xb000 */
    ES_ = AX;                                                    /* 1233 mov es, ax */
    CH = 0;                                                      /* 1235 xor ch, ch */
    WB(DS_, 0x5d44, 0x50);                                       /* 1237 mov byte ptr [0x5d44], 0x50 */
    WW(DS_, read_buf, 0x291);                                    /* 123c mov word ptr [0x45bc], 0x291 */
    WW(DS_, 0x5d45, 0x4f);                                       /* 1242 mov word ptr [0x5d45], 0x4f */
L1248:
    CYC(58);
    BX = 0x1f2;                                                  /* 1248 mov bx, 0x1f2 */
    BP = RW(DS_, read_buf);                                      /* 124b mov bp, word ptr [0x45bc] */
    DI = RW(DS_, 0x5d45);                                        /* 124f mov di, word ptr [0x5d45] */
    AX = 0x4000;                                                 /* 1253 mov ax, 0x4000 */
    WB(DS_, 0x5d43, 0x64);                                       /* 1256 mov byte ptr [0x5d43], 0x64 */
L125b:
    CYC(222);
    PUSH(DI);                                                    /* 125b push di */
    PUSH(DI);                                                    /* 125c push di */
    SI = BX;                                                     /* 125d mov si, bx */
    CL = RB(DS_, 0x5d42);                                        /* 125f mov cl, byte ptr [0x5d42] */
    rep_movsb(DS_);                                              /* 1263 rep movsb byte ptr es:[di], byte ptr [si] */
    CL = RB(DS_, 0x5d42);                                        /* 1265 mov cl, byte ptr [0x5d42] */
    SI -= CX;                                                    /* 1269 sub si, cx */
    DI = POP();                                                  /* 126b pop di */
    DI += 0x2000;                                                /* 126c add di, 0x2000 */
    rep_movsb(DS_);                                              /* 1270 rep movsb byte ptr es:[di], byte ptr [si] */
    SI = BP;                                                     /* 1272 mov si, bp */
    DI = AX;                                                     /* 1274 mov di, ax */
    CL = RB(DS_, 0x5d42);                                        /* 1276 mov cl, byte ptr [0x5d42] */
    rep_movsb(DS_);                                              /* 127a rep movsb byte ptr es:[di], byte ptr [si] */
    SI = BP;                                                     /* 127c mov si, bp */
    DI = AX;                                                     /* 127e mov di, ax */
    DI += 0x2000;                                                /* 1280 add di, 0x2000 */
    CL = RB(DS_, 0x5d42);                                        /* 1284 mov cl, byte ptr [0x5d42] */
    rep_movsb(DS_);                                              /* 1288 rep movsb byte ptr es:[di], byte ptr [si] */
    BX += 0xa0;                                                  /* 128a add bx, 0xa0 */
    BP += 0xa0;                                                  /* 128e add bp, 0xa0 */
    DI = POP();                                                  /* 1292 pop di */
    AX += 0x50;                                                  /* 1293 add ax, 0x50 */
    DI += 0x50;                                                  /* 1296 add di, 0x50 */
    { uint8_t a_ = RB(DS_, 0x5d43), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, 0x5d43, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1299 dec byte ptr [0x5d43] */
    if (!ZF) goto L125b;                                         /* 129d jne 0x125b */
    CYC(58);
    WB(DS_, 0x5d42, (uint8_t)(RB(DS_, 0x5d42) + 1));             /* 129f inc byte ptr [0x5d42] */
    { uint8_t a_ = RB(DS_, 0x5d44), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, 0x5d44, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 12a3 dec byte ptr [0x5d44] */
    if (ZF) goto L12b3;                                          /* 12a7 je 0x12b3 */
    CYC(61);
    WW(DS_, 0x5d45, (uint16_t)(RW(DS_, 0x5d45) - 1));            /* 12a9 dec word ptr [0x5d45] */
    WW(DS_, read_buf, (uint16_t)(RW(DS_, read_buf) - 1));        /* 12ad dec word ptr [0x45bc] */
    goto L1248;                                                  /* 12b1 jmp 0x1248 */
L12b3:
    CYC(20);
    SP += 2; return;                                             /* 12b3 ret  */
}

/* 12b4 f_12b4 */
void f_12b4(void)
{
    FTRACE(0x12b4);
    CYC(51);
    PUSH(ES_);                                                   /* 12b4 push es */
                                                                 /* 12b5 cmp byte ptr cs:[0], 1 */
    if (RB(CS_, 0x0) != 0x1) goto L12c2;                         /* 12bb jne 0x12c2 */
    CYC(23);
    PUSH(0x12c0); f_122b();                                      /* 12bd call 0x122b */
    CYC(32);
    ES_ = POP();                                                 /* 12c0 pop es */
    SP += 2; return;                                             /* 12c1 ret  */
L12c2:
    CYC(75);
    WB(DS_, 0x5d42, 0x1);                                        /* 12c2 mov byte ptr [0x5d42], 1 */
    AX = 0xb800;                                                 /* 12c7 mov ax, 0xb800 */
    ES_ = AX;                                                    /* 12ca mov es, ax */
    CH = 0;                                                      /* 12cc xor ch, ch */
    WB(DS_, 0x5d44, 0x50);                                       /* 12ce mov byte ptr [0x5d44], 0x50 */
    WW(DS_, read_buf, 0x291);                                    /* 12d3 mov word ptr [0x45bc], 0x291 */
    WW(DS_, 0x5d45, 0x4f);                                       /* 12d9 mov word ptr [0x5d45], 0x4f */
L12df:
    CYC(58);
    BX = 0x1f2;                                                  /* 12df mov bx, 0x1f2 */
    BP = RW(DS_, read_buf);                                      /* 12e2 mov bp, word ptr [0x45bc] */
    DI = RW(DS_, 0x5d45);                                        /* 12e6 mov di, word ptr [0x5d45] */
    AX = 0x2000;                                                 /* 12ea mov ax, 0x2000 */
    WB(DS_, 0x5d43, 0x64);                                       /* 12ed mov byte ptr [0x5d43], 0x64 */
L12f2:
    CYC(132);
    PUSH(DI);                                                    /* 12f2 push di */
    SI = BX;                                                     /* 12f3 mov si, bx */
    CL = RB(DS_, 0x5d42);                                        /* 12f5 mov cl, byte ptr [0x5d42] */
    rep_movsb(DS_);                                              /* 12f9 rep movsb byte ptr es:[di], byte ptr [si] */
    SI = BP;                                                     /* 12fb mov si, bp */
    DI = AX;                                                     /* 12fd mov di, ax */
    CL = RB(DS_, 0x5d42);                                        /* 12ff mov cl, byte ptr [0x5d42] */
    rep_movsb(DS_);                                              /* 1303 rep movsb byte ptr es:[di], byte ptr [si] */
    BX += 0xa0;                                                  /* 1305 add bx, 0xa0 */
    BP += 0xa0;                                                  /* 1309 add bp, 0xa0 */
    DI = POP();                                                  /* 130d pop di */
    AX += 0x50;                                                  /* 130e add ax, 0x50 */
    DI += 0x50;                                                  /* 1311 add di, 0x50 */
    { uint8_t a_ = RB(DS_, 0x5d43), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, 0x5d43, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1314 dec byte ptr [0x5d43] */
    if (!ZF) goto L12f2;                                         /* 1318 jne 0x12f2 */
    CYC(58);
    WB(DS_, 0x5d42, (uint8_t)(RB(DS_, 0x5d42) + 1));             /* 131a inc byte ptr [0x5d42] */
    { uint8_t a_ = RB(DS_, 0x5d44), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, 0x5d44, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 131e dec byte ptr [0x5d44] */
    if (ZF) goto L132e;                                          /* 1322 je 0x132e */
    CYC(61);
    WW(DS_, 0x5d45, (uint16_t)(RW(DS_, 0x5d45) - 1));            /* 1324 dec word ptr [0x5d45] */
    WW(DS_, read_buf, (uint16_t)(RW(DS_, read_buf) - 1));        /* 1328 dec word ptr [0x45bc] */
    goto L12df;                                                  /* 132c jmp 0x12df */
L132e:
    CYC(32);
    ES_ = POP();                                                 /* 132e pop es */
    SP += 2; return;                                             /* 132f ret  */
}

/* 1330 blit_sprite_hdr: draw a picture with a (width,height) header */
void blit_sprite_hdr(void)
{
    FTRACE(0x1330);
    CYC(86);
    CL = 0x4;                                                    /* 1330 mov cl, 4 */
    DX <<= CL;                                                   /* 1332 shl dx, cl */
    DI = DX;                                                     /* 1334 mov di, dx */
    DX <<= 1;                                                    /* 1336 shl dx, 1 */
    DX <<= 1;                                                    /* 1338 shl dx, 1 */
    DI += DX;                                                    /* 133a add di, dx */
    DI += BX;                                                    /* 133c add di, bx */
    DI += 0x1f2;                                                 /* 133e add di, 0x1f2 */
    BX = 0;                                                      /* 1342 xor bx, bx */
    AX = 0;                                                      /* 1344 xor ax, ax */
    LODSB(DS_);                                                  /* 1346 lodsb al, byte ptr [si] */
    BL = AL;                                                     /* 1347 mov bl, al */
    LODSB(DS_);                                                  /* 1349 lodsb al, byte ptr [si] */
    DX = 0x50;                                                   /* 134a mov dx, 0x50 */
    DX -= BX;                                                    /* 134d sub dx, bx */
L134f:
    CYC(31);
    CX = BX;                                                     /* 134f mov cx, bx */
    rep_movsb(DS_);                                              /* 1351 rep movsb byte ptr es:[di], byte ptr [si] */
    DI += DX;                                                    /* 1353 add di, dx */
    AX--;                                                        /* 1355 dec ax */
    if ((uint16_t)AX != 0) goto L134f;                           /* 1356 jne 0x134f */
    CYC(20);
    SP += 2; return;                                             /* 1358 ret  */
}

/* 1359 blit_sprite: draw a picture with separately given width/height */
void blit_sprite(void)
{
    FTRACE(0x1359);
    CYC(70);
    AX = 0;                                                      /* 1359 xor ax, ax */
    AL = DL;                                                     /* 135b mov al, dl */
    DI = AX;                                                     /* 135d mov di, ax */
    AL = DH;                                                     /* 135f mov al, dh */
    CL = 0x4;                                                    /* 1361 mov cl, 4 */
    AX <<= CL;                                                   /* 1363 shl ax, cl */
    DI += AX;                                                    /* 1365 add di, ax */
    AX <<= 1;                                                    /* 1367 shl ax, 1 */
    AX <<= 1;                                                    /* 1369 shl ax, 1 */
    DI += AX;                                                    /* 136b add di, ax */
    DI += 0x1f2;                                                 /* 136d add di, 0x1f2 */
    CX = 0;                                                      /* 1371 xor cx, cx */
    CL = BL;                                                     /* 1373 mov cl, bl */
    BP = 0x50;                                                   /* 1375 mov bp, 0x50 */
    BP -= CX;                                                    /* 1378 sub bp, cx */
L137a:
    CYC(31);
    CL = BL;                                                     /* 137a mov cl, bl */
    rep_movsb(DS_);                                              /* 137c rep movsb byte ptr es:[di], byte ptr [si] */
    DI += BP;                                                    /* 137e add di, bp */
    BH--;                                                        /* 1380 dec bh */
    if ((uint8_t)BH != 0) goto L137a;                            /* 1382 jne 0x137a */
    CYC(20);
    SP += 2; return;                                             /* 1384 ret  */
}

/* 1385 screen_flip: drawing buffer (DS:01F2) -> B800 (both CGA banks) */
void screen_flip(void)
{
    FTRACE(0x1385);
    CYC(51);
    PUSH(ES_);                                                   /* 1385 push es */
                                                                 /* 1386 cmp byte ptr cs:[0], 1 */
    if (RB(CS_, 0x0) != 0x1) goto L1393;                         /* 138c jne 0x1393 */
    CYC(23);
    PUSH(0x1391); hercules_present();                            /* 138e call 0x653 */
    CYC(32);
    ES_ = POP();                                                 /* 1391 pop es */
    SP += 2; return;                                             /* 1392 ret  */
L1393:
    CYC(35);
    DX = DS_;                                                    /* 1393 mov dx, ds */
    AX = SEG(SEG_DATA);                                          /* 1395 mov ax, 0xd */
    DS_ = AX;                                                    /* 1398 mov ds, ax */
    SI = screen_buf;                                             /* 139a mov si, 0x1f2 */
    DI = 0;                                                      /* 139d xor di, di */
    AX = 0xb800;                                                 /* 139f mov ax, 0xb800 */
    ES_ = AX;                                                    /* 13a2 mov es, ax */
    BP = 0x28;                                                   /* 13a4 mov bp, 0x28 */
    BX = 0x64;                                                   /* 13a7 mov bx, 0x64 */
L13aa:
    CYC(47);
    CX = BP;                                                     /* 13aa mov cx, bp */
    rep_movsw(DS_);                                              /* 13ac rep movsw word ptr es:[di], word ptr [si] */
    CX = BP;                                                     /* 13ae mov cx, bp */
    DI += 0x1fb0;                                                /* 13b0 add di, 0x1fb0 */
    rep_movsw(DS_);                                              /* 13b4 rep movsw word ptr es:[di], word ptr [si] */
    DI -= 0x2000;                                                /* 13b6 sub di, 0x2000 */
    BX--;                                                        /* 13ba dec bx */
    if ((uint16_t)BX != 0) goto L13aa;                           /* 13bb jne 0x13aa */
    CYC(36);
    DS_ = DX;                                                    /* 13bd mov ds, dx */
    ES_ = POP();                                                 /* 13bf pop es */
    SP += 2; return;                                             /* 13c0 ret  */
}

/* 13c1 speed_delay: delay scaled to machine speed */
void speed_delay(void)
{
    FTRACE(0x13c1);
    CYC(36);                                                     /* 13c1 cmp word ptr [0x5dec], 1 */
    if (RW(DS_, speed_ticks) == 0x1) goto L13d1;                 /* 13c6 je 0x13d1 */
    CYC(22);
    CX = RW(DS_, speed_ticks);                                   /* 13c8 mov cx, word ptr [0x5dec] */
    /* nop */                                                    /* 13cc nop  */
L13cd:
    CYC(15);
    goto L13cf;                                                  /* 13cd jmp 0x13cf */
L13cf:
    CYC(17);
    if (--CX) goto L13cd;                                        /* 13cf loop 0x13cd */
L13d1:
    CYC(20);
    SP += 2; return;                                             /* 13d1 ret  */
}

/* 13d2 wait_key: one key (after flushing the buffer) */
void wait_key(void)
{
    FTRACE(0x13d2);
    CYC(90);
    PUSH(ES_);                                                   /* 13d2 push es */
    AH = 0x1;                                                    /* 13d3 mov ah, 1 */
    int16();                                                     /* 13d5 int 0x16 */
    CYC(12);
    if (!ZF) goto L13de;                                         /* 13d7 jne 0x13de */
    CYC(19);
    AH = 0xff;                                                   /* 13d9 mov ah, 0xff */
    goto L13e2;                                                  /* 13db jmp 0x13e2 */
L13de:
    CYC(74);
    AH = 0;                                                      /* 13de xor ah, ah */
    int16();                                                     /* 13e0 int 0x16 */
L13e2:
    CYC(75);
    BX = 0;                                                      /* 13e2 xor bx, bx */
    ES_ = BX;                                                    /* 13e4 mov es, bx */
    bios_sync(0x041A);
    BX = RW(ES_, 0x41a);                                         /* 13e6 mov bx, word ptr es:[0x41a] */
    WW(ES_, 0x41c, BX);
    kbd_flush_hook();                                            /* 13eb mov word ptr es:[0x41c], bx */
    ES_ = POP();                                                 /* 13f0 pop es */
    SP += 2; return;                                             /* 13f1 ret  */
}

/* 13f2 clear_screen_buf */
void clear_screen_buf(void)
{
    FTRACE(0x13f2);
    CYC(40);
    CX = 0x1f40;                                                 /* 13f2 mov cx, 0x1f40 */
    AX = 0;                                                      /* 13f5 xor ax, ax */
    DI = screen_buf;                                             /* 13f7 mov di, 0x1f2 */
    rep_stosw();                                                 /* 13fa rep stosw word ptr es:[di], ax */
    SP += 2; return;                                             /* 13fc ret  */
}

/* 13fd numlock_on */
void numlock_on(void)
{
    FTRACE(0x13fd);
    CYC(59);
    PUSH(ES_);                                                   /* 13fd push es */
    AX = 0x40;                                                   /* 13fe mov ax, 0x40 */
    ES_ = AX;                                                    /* 1401 mov es, ax */
    bios_sync(0x0417);                                           /* 1403 test byte ptr es:[0x17], 0x20 */
    if ((uint8_t)(RB(ES_, 0x17) & 0x20) != 0) goto L1411;        /* 1409 jne 0x1411 */
    CYC(24);
    WB(ES_, 0x17, (uint8_t)(RB(ES_, 0x17) | 0x20));
    bios_kbflags();                                              /* 140b or byte ptr es:[0x17], 0x20 */
L1411:
    CYC(32);
    ES_ = POP();                                                 /* 1411 pop es */
    SP += 2; return;                                             /* 1412 ret  */
}

/* 1413 f_1413 */
void f_1413(void)
{
    FTRACE(0x1413);
L1413:
    CYC(50);
    AL = RB(DS_, 0x641e);                                        /* 1413 mov al, byte ptr [0x641e] */
    WB(DS_, 0x6426, AL);                                         /* 1416 mov byte ptr [0x6426], al */
    WW(DS_, 0x6427, 0x0);                                        /* 1419 mov word ptr [0x6427], 0 */
    CX = 0x1;                                                    /* 141f mov cx, 1 */
L1422:
    CYC(110);
    BX = CX;                                                     /* 1422 mov bx, cx */
    AL = RB(DS_, (uint16_t)(BX + 0x641e));                       /* 1424 mov al, byte ptr [bx + 0x641e] */
    BX = RW(DS_, 0x6427);                                        /* 1428 mov bx, word ptr [0x6427] */
    WB(DS_, (uint16_t)(BX + 0x641e), AL);                        /* 142c mov byte ptr [bx + 0x641e], al */
    WB(DS_, 0x6426, (uint8_t)(RB(DS_, 0x6426) + AL));            /* 1430 add byte ptr [0x6426], al */
                                                                 /* 1434 cmp byte ptr [0x6426], 0x1d */
    if ((int8_t)RB(DS_, 0x6426) <= (int8_t)0x1d) goto L1440;     /* 1439 jle 0x1440 */
    CYC(24);
    WB(DS_, 0x6426, (uint8_t)(RB(DS_, 0x6426) - 0x1d));          /* 143b sub byte ptr [0x6426], 0x1d */
L1440:
    CYC(33);
    WW(DS_, 0x6427, CX);                                         /* 1440 mov word ptr [0x6427], cx */
                                                                 /* 1444 cmp cx, 7 */
    if (CX == 0x7) goto L144c;                                   /* 1447 je 0x144c */
    CYC(18);
    CX++;                                                        /* 1449 inc cx */
    goto L1422;                                                  /* 144a jmp 0x1422 */
L144c:
    CYC(64);
    AL = RB(DS_, 0x6426);                                        /* 144c mov al, byte ptr [0x6426] */
    WB(DS_, 0x6425, AL);                                         /* 144f mov byte ptr [0x6425], al */
                                                                 /* 1452 cmp byte ptr [0x6426], 0x18 */
    if ((int8_t)RB(DS_, 0x6426) < (int8_t)0x18) goto L145b;      /* 1457 jl 0x145b */
    CYC(15);
    goto L1413;                                                  /* 1459 jmp 0x1413 */
L145b:
    CYC(34);
    AL = RB(DS_, 0x6426);                                        /* 145b mov al, byte ptr [0x6426] */
    SP += 2; return;                                             /* 145e ret  */
}

/* 145f game_loop: one game (remaster: where the background music is swapped) */
void game_loop(void)
{
    FTRACE(0x145f);
    VGA_ENTER(0x145f);
    CYC(73);
    WW(CS_, 0x1, 0x0);                                           /* 145f mov word ptr cs:[1], 0 */
    WB(CS_, 0x3, 0x0);                                           /* 1466 mov byte ptr cs:[3], 0 */
    WW(DS_, 0x5cd0, 0xffff);                                     /* 146c mov word ptr [0x5cd0], 0xffff */
    PUSH(0x1475); f_17db();                                      /* 1472 call 0x17db */
    CYC(23);
    PUSH(0x1478); f_17e8();                                      /* 1475 call 0x17e8 */
L1478:
    CYC(23);
    PUSH(0x147b); f_1413();                                      /* 1478 call 0x1413 */
    CYC(21);
    AH = 0;                                                      /* 147b xor ah, ah */
    AX &= 0x7;                                                   /* 147d and ax, 7 */
    AX |= AX;                                                    /* 1480 or ax, ax */
    if ((uint16_t)AX != 0) goto L1486;                           /* 1482 jne 0x1486 */
    CYC(15);
    goto L1478;                                                  /* 1484 jmp 0x1478 */
L1486:
    CYC(197);
    BX = 0;                                                      /* 1486 xor bx, bx */
    WB(DS_, 0x4232, BL);                                         /* 1488 mov byte ptr [0x4232], bl */
    WB(DS_, 0x4231, 0x3);                                        /* 148c mov byte ptr [0x4231], 3 */
    WB(DS_, 0x4234, BL);                                         /* 1491 mov byte ptr [0x4234], bl */
    WB(DS_, 0x4253, BL);                                         /* 1495 mov byte ptr [0x4253], bl */
    WB(DS_, 0x4290, BL);                                         /* 1499 mov byte ptr [0x4290], bl */
    WB(DS_, 0x1ef, BL);                                          /* 149d mov byte ptr [0x1ef], bl */
    WB(DS_, 0xf1, BL);                                           /* 14a1 mov byte ptr [0xf1], bl */
    WW(DS_, 0x423a, AX);                                         /* 14a5 mov word ptr [0x423a], ax */
    AX--;                                                        /* 14a8 dec ax */
    BX = AX;                                                     /* 14a9 mov bx, ax */
    BX <<= 1;                                                    /* 14ab shl bx, 1 */
    WW(DS_, (uint16_t)(BX + 0x4082), (uint16_t)(RW(DS_, (uint16_t)(BX + 0x4082)) + 1));  /* 14ad inc word ptr [bx + 0x4082] */
    WW(DS_, 0x409f, (uint16_t)(RW(DS_, 0x409f) + 1));            /* 14b1 inc word ptr [0x409f] */
    PUSH(0x14b8); f_1a7e();                                      /* 14b5 call 0x1a7e */
    CYC(36);                                                     /* 14b8 cmp byte ptr [0x5db2], 0 */
    if (RB(DS_, 0x5db2) == 0x0) goto L14c2;                      /* 14bd je 0x14c2 */
    CYC(23);
    PUSH(0x14c2); f_1898();                                      /* 14bf call 0x1898 */
L14c2:
    CYC(14);
    WB(DS_, 0x1ee, 0x1);                                         /* 14c2 mov byte ptr [0x1ee], 1 */
L14c7:
    CYC(23);
    PUSH(0x14ca); f_1413();                                      /* 14c7 call 0x1413 */
    CYC(21);
    AH = 0;                                                      /* 14ca xor ah, ah */
    AX &= 0x7;                                                   /* 14cc and ax, 7 */
    AX |= AX;                                                    /* 14cf or ax, ax */
    if ((uint16_t)AX != 0) goto L14d5;                           /* 14d1 jne 0x14d5 */
    CYC(15);
    goto L14c7;                                                  /* 14d3 jmp 0x14c7 */
L14d5:
    CYC(45);
    WW(DS_, 0x423c, AX);                                         /* 14d5 mov word ptr [0x423c], ax */
    SI = 0x46bd;                                                 /* 14d8 mov si, 0x46bd */
    PUSH(0x14de); blit_list();                                   /* 14db call 0xa59 */
    CYC(36);                                                     /* 14de cmp byte ptr [0x4297], 0 */
    if (RB(DS_, 0x4297) == 0x0) goto L14e8;                      /* 14e3 je 0x14e8 */
    CYC(23);
    PUSH(0x14e8); f_1a56();                                      /* 14e5 call 0x1a56 */
L14e8:
    CYC(29);
    AL = RB(DS_, 0xf1);                                          /* 14e8 mov al, byte ptr [0xf1] */
    AL |= AL;                                                    /* 14eb or al, al */
    if ((uint8_t)AL != 0) goto L14f2;                            /* 14ed jne 0x14f2 */
    CYC(23);
    PUSH(0x14f2); f_232b();                                      /* 14ef call 0x232b */
L14f2:
    CYC(23);
    PUSH(0x14f5); f_234f();                                      /* 14f2 call 0x234f */
    CYC(136);
    BP = RW(DS_, 0x4255);                                        /* 14f5 mov bp, word ptr [0x4255] */
    AL = RB(DS_, BP);                                            /* 14f9 mov al, byte ptr ds:[bp] */
    AH = RB(DS_, (uint16_t)(BP + 0x1));                          /* 14fd mov ah, byte ptr ds:[bp + 1] */
    BP += 0x2;                                                   /* 1501 add bp, 2 */
    BH = 0;                                                      /* 1504 xor bh, bh */
    BL = RB(DS_, 0x4231);                                        /* 1506 mov bl, byte ptr [0x4231] */
    BL = RB(DS_, (uint16_t)(BX + 0x4257));                       /* 150a mov bl, byte ptr [bx + 0x4257] */
    DI = BX;                                                     /* 150e mov di, bx */
    BL = RB(DS_, 0x4232);                                        /* 1510 mov bl, byte ptr [0x4232] */
    BX <<= 1;                                                    /* 1514 shl bx, 1 */
    DI += RW(DS_, (uint16_t)(BX + 0x4261));                      /* 1516 add di, word ptr [bx + 0x4261] */
    PUSH(0x151d); draw_piece();                                  /* 151a call 0x20f4 */
    CYC(23);
    PUSH(0x1520); speed_delay();                                 /* 151d call 0x13c1 */
    CYC(23);
    PUSH(0x1523); screen_flip();                                 /* 1520 call 0x1385 */
    CYC(85);
    BP = RW(DS_, 0x4255);                                        /* 1523 mov bp, word ptr [0x4255] */
    AL = RB(DS_, BP);                                            /* 1527 mov al, byte ptr ds:[bp] */
    AH = RB(DS_, (uint16_t)(BP + 0x1));                          /* 152b mov ah, byte ptr ds:[bp + 1] */
    BP += 0x2;                                                   /* 152f add bp, 2 */
                                                                 /* 1532 cmp byte ptr [0x4232], 0 */
    if (RB(DS_, 0x4232) != 0x0) goto L1583;                      /* 1537 jne 0x1583 */
    CYC(36);                                                     /* 1539 cmp byte ptr [0x4231], 3 */
    if (RB(DS_, 0x4231) != 0x3) goto L1583;                      /* 153e jne 0x1583 */
    CYC(19);
    BX = BP;                                                     /* 1540 mov bx, bp */
                                                                 /* 1542 cmp ah, 1 */
    if (AH == 0x1) goto L1549;                                   /* 1545 je 0x1549 */
    CYC(3);
    BL += AL;                                                    /* 1547 add bl, al */
L1549:
    CYC(8);
    DX = 0x40a4;                                                 /* 1549 mov dx, 0x40a4 */
    CH = AH;                                                     /* 154c mov ch, ah */
L154e:
    CYC(18);
    CH--;                                                        /* 154e dec ch */
    CH |= CH;                                                    /* 1550 or ch, ch */
    if ((uint8_t)CH == 0) goto L1559;                            /* 1552 je 0x1559 */
    CYC(18);
    DX += 0xa;                                                   /* 1554 add dx, 0xa */
    goto L154e;                                                  /* 1557 jmp 0x154e */
L1559:
    CYC(4);
    CH = AH;                                                     /* 1559 mov ch, ah */
L155b:
    CYC(12);
    DI = DX;                                                     /* 155b mov di, dx */
    SI = BX;                                                     /* 155d mov si, bx */
    CL = AL;                                                     /* 155f mov cl, al */
L1561:
    CYC(36);                                                     /* 1561 cmp byte ptr es:[di], 0 */
    if (RB(ES_, DI) == 0x0) goto L1574;                          /* 1565 je 0x1574 */
    CYC(36);                                                     /* 1567 cmp byte ptr [si], 0 */
    if (RB(DS_, SI) == 0x0) goto L1574;                          /* 156a je 0x1574 */
    CYC(29);
    WB(DS_, 0x5cbb, 0x1);                                        /* 156c mov byte ptr [0x5cbb], 1 */
    goto L1747;                                                  /* 1571 jmp 0x1747 */
L1574:
    CYC(21);
    DI++;                                                        /* 1574 inc di */
    SI++;                                                        /* 1575 inc si */
    CL--;                                                        /* 1576 dec cl */
    if ((uint8_t)CL != 0) goto L1561;                            /* 1578 jne 0x1561 */
    CYC(21);
    DX -= 0xa;                                                   /* 157a sub dx, 0xa */
    BL -= AL;                                                    /* 157d sub bl, al */
    CH--;                                                        /* 157f dec ch */
    if ((uint8_t)CH != 0) goto L155b;                            /* 1581 jne 0x155b */
L1583:
    CYC(41);
    DI = RW(DS_, 0x42b5);                                        /* 1583 mov di, word ptr [0x42b5] */
    PUSH(0x158a); draw_piece();                                  /* 1587 call 0x20f4 */
    CYC(36);                                                     /* 158a cmp byte ptr [0x423e], 1 */
    if (RB(DS_, 0x423e) != 0x1) goto L15a9;                      /* 158f jne 0x15a9 */
    CYC(59);
    WB(DS_, 0x4290, (uint8_t)(RB(DS_, 0x4290) + 1));             /* 1591 inc byte ptr [0x4290] */
                                                                 /* 1595 cmp byte ptr [0x4290], 7 */
    if ((int8_t)RB(DS_, 0x4290) <= (int8_t)0x7) goto L15a9;      /* 159a jle 0x15a9 */
    CYC(43);
    WB(DS_, 0x4290, 0x0);                                        /* 159c mov byte ptr [0x4290], 0 */
    WB(DS_, 0x4253, 0x0);                                        /* 15a1 mov byte ptr [0x4253], 0 */
    goto L1719;                                                  /* 15a6 jmp 0x1719 */
L15a9:
    CYC(51);
    AH = RB(DS_, 0x4232);                                        /* 15a9 mov ah, byte ptr [0x4232] */
    WB(DS_, 0x4233, AH);                                         /* 15ad mov byte ptr [0x4233], ah */
    PUSH(0x15b4); numlock_on();                                  /* 15b1 call 0x13fd */
    CYC(36);
    { uint8_t a_ = RB(DS_, 0x8), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;
      ZF = ((r_ & 0xff) == 0);
      CF = (a_ < b_);
    }                                                            /* 15b4 cmp byte ptr [8], 0 */
    if (ZF) goto L15c3;                                          /* 15b9 je 0x15c3 */
    CYC(23);
    PUSH(0x15be); joy_buttons();                                 /* 15bb call 0x26b */
    CYC(15);
    { uint8_t a_ = AH, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;
      ZF = ((r_ & 0xff) == 0);
      CF = (a_ < b_);
    }                                                            /* 15be cmp ah, 0 */
    if (!ZF) goto L15c8;                                         /* 15c1 jne 0x15c8 */
L15c3:
    CYC(23);
    PUSH(0x15c6); key_peek();                                    /* 15c3 call 0x1ac9 */
    CYC(12);
    if (!CF) goto L15de;                                         /* 15c6 jae 0x15de */
L15c8:
    CYC(35);
    AL = AH;                                                     /* 15c8 mov al, ah */
    DI = key_table;                                              /* 15ca mov di, 0x5c76 */
    CX = 0x18;                                                   /* 15cd mov cx, 0x18 */
    while (CX) { uint8_t b_ = RB(ES_, DI); unsigned r_ = (unsigned)AL - b_; DI += DF ? -1 : 1; CX--;
      ZF = ((uint8_t)r_ == 0); CF = (AL < b_); SF = (r_ >> 7) & 1; OF = (((AL ^ b_) & (AL ^ r_)) >> 7) & 1;
      if (!(!ZF)) break; }                                       /* 15d0 repne scasb al, byte ptr es:[di] */
    if (CX == 0) goto L15de;                                     /* 15d2 jcxz 0x15de */
    CYC(20);
    DI -= 0x5c77;                                                /* 15d4 sub di, 0x5c77 */
    DI <<= 1;                                                    /* 15d8 shl di, 1 */
    switch (RW(DS_, (uint16_t)(DI + key_jump))) {
        case 0x15e1: goto L15e1;
        case 0x15e7: goto L15e7;
        case 0x15ed: goto L15ed;
        case 0x15f3: goto L15f3;
        case 0x15fb: goto L15fb;
        case 0x1616: goto L1616;
        case 0x1631: goto L1631;
        case 0x164c: goto L164c;
        case 0x1667: goto L1667;
        case 0x1684: goto L1684;
        case 0x1692: goto L1692;
        case 0x16ad: goto L16ad;
        case 0x1708: goto L1708;
        case 0x1713: goto L1713;
        default: jump_error(0x15da);
    }                                                            /* 15da jmp word ptr [di + 0x5c8d] */
L15de:
    CYC(15);
    goto L16e0;                                                  /* 15de jmp 0x16e0 */
L15e1:
    CYC(23);
    PUSH(0x15e4); f_2042();                                      /* 15e1 call 0x2042 */
    CYC(15);
    goto L16b3;                                                  /* 15e4 jmp 0x16b3 */
L15e7:
    CYC(23);
    PUSH(0x15ea); f_21cc();                                      /* 15e7 call 0x21cc */
    CYC(15);
    goto L16b3;                                                  /* 15ea jmp 0x16b3 */
L15ed:
    CYC(23);
    PUSH(0x15f0); f_2231();                                      /* 15ed call 0x2231 */
    CYC(15);
    goto L16b3;                                                  /* 15f0 jmp 0x16b3 */
L15f3:
    CYC(39);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 15f3 xor byte ptr [0x5cbc], 1 */
    goto L16e0;                                                  /* 15f8 jmp 0x16e0 */
L15fb:
    CYC(60);
    WB(DS_, 0x5db1, (uint8_t)(RB(DS_, 0x5db1) ^ 0x1));           /* 15fb xor byte ptr [0x5db1], 1 */
                                                                 /* 1600 cmp byte ptr [0x5db1], 0 */
    if (RB(DS_, 0x5db1) == 0x0) goto L160d;                      /* 1605 je 0x160d */
    CYC(23);
    PUSH(0x160a); f_1865();                                      /* 1607 call 0x1865 */
    CYC(15);
    goto L16e0;                                                  /* 160a jmp 0x16e0 */
L160d:
    CYC(27);
    SI = 0x4f5f;                                                 /* 160d mov si, 0x4f5f */
    PUSH(0x1613); blit_list();                                   /* 1610 call 0xa59 */
    CYC(15);
    goto L16e0;                                                  /* 1613 jmp 0x16e0 */
L1616:
    CYC(60);
    WB(DS_, 0x5db2, (uint8_t)(RB(DS_, 0x5db2) ^ 0x1));           /* 1616 xor byte ptr [0x5db2], 1 */
                                                                 /* 161b cmp byte ptr [0x5db2], 0 */
    if (RB(DS_, 0x5db2) == 0x0) goto L1628;                      /* 1620 je 0x1628 */
    CYC(23);
    PUSH(0x1625); f_1885();                                      /* 1622 call 0x1885 */
    CYC(15);
    goto L16e0;                                                  /* 1625 jmp 0x16e0 */
L1628:
    CYC(27);
    SI = 0x4743;                                                 /* 1628 mov si, 0x4743 */
    PUSH(0x162e); blit_list();                                   /* 162b call 0xa59 */
    CYC(15);
    goto L16e0;                                                  /* 162e jmp 0x16e0 */
L1631:
    CYC(60);
    WB(DS_, 0x5de5, (uint8_t)(RB(DS_, 0x5de5) ^ 0x1));           /* 1631 xor byte ptr [0x5de5], 1 */
                                                                 /* 1636 cmp byte ptr [0x5de5], 0 */
    if (RB(DS_, 0x5de5) == 0x0) goto L1643;                      /* 163b je 0x1643 */
    CYC(23);
    PUSH(0x1640); f_1855();                                      /* 163d call 0x1855 */
    CYC(15);
    goto L16e0;                                                  /* 1640 jmp 0x16e0 */
L1643:
    CYC(27);
    SI = 0x5dee;                                                 /* 1643 mov si, 0x5dee */
    PUSH(0x1649); blit_list();                                   /* 1646 call 0xa59 */
    CYC(15);
    goto L16e0;                                                  /* 1649 jmp 0x16e0 */
L164c:
    CYC(60);
    WB(DS_, 0x629a, (uint8_t)(RB(DS_, 0x629a) ^ 0x1));           /* 164c xor byte ptr [0x629a], 1 */
                                                                 /* 1651 cmp byte ptr [0x629a], 0 */
    if (RB(DS_, 0x629a) == 0x0) goto L165e;                      /* 1656 je 0x165e */
    CYC(23);
    PUSH(0x165b); f_1875();                                      /* 1658 call 0x1875 */
    CYC(15);
    goto L16e0;                                                  /* 165b jmp 0x16e0 */
L165e:
    CYC(27);
    SI = 0x5fc4;                                                 /* 165e mov si, 0x5fc4 */
    PUSH(0x1664); blit_list();                                   /* 1661 call 0xa59 */
    CYC(15);
    goto L16e0;                                                  /* 1664 jmp 0x16e0 */
L1667:
    CYC(36);                                                     /* 1667 cmp word ptr [0x4078], 9 */
    if ((int16_t)RW(DS_, 0x4078) >= (int16_t)0x9) goto L1681;    /* 166c jge 0x1681 */
    CYC(23);
    PUSH(0x1671); f_1801();                                      /* 166e call 0x1801 */
    CYC(23);
    PUSH(0x1674); f_1a7e();                                      /* 1671 call 0x1a7e */
    CYC(23);
    PUSH(0x1677); f_17db();                                      /* 1674 call 0x17db */
    CYC(36);                                                     /* 1677 cmp byte ptr [0x4297], 0 */
    if (RB(DS_, 0x4297) == 0x0) goto L1681;                      /* 167c je 0x1681 */
    CYC(23);
    PUSH(0x1681); f_1a56();                                      /* 167e call 0x1a56 */
L1681:
    CYC(15);
    goto L16b3;                                                  /* 1681 jmp 0x16b3 */
L1684:
    CYC(23);
    PUSH(0x1687); text_screen();                                 /* 1684 call 0x1b76 */
    CYC(36);                                                     /* 1687 cmp byte ptr [0x5de4], 1 */
    if (RB(DS_, 0x5de4) != 0x1) goto L168f;                      /* 168c jne 0x168f */
    CYC(20);
    VGA_LEAVE(0x145f); SP += 2; return;                          /* 168e ret  */
L168f:
    CYC(15);
    goto L16e0;                                                  /* 168f jmp 0x16e0 */
L1692:
    CYC(60);
    WB(DS_, 0x4297, (uint8_t)(RB(DS_, 0x4297) ^ 0x1));           /* 1692 xor byte ptr [0x4297], 1 */
                                                                 /* 1697 cmp byte ptr [0x4297], 0 */
    if (RB(DS_, 0x4297) == 0x0) goto L16a4;                      /* 169c je 0x16a4 */
    CYC(23);
    PUSH(0x16a1); f_1a56();                                      /* 169e call 0x1a56 */
    CYC(15);
    goto L16aa;                                                  /* 16a1 jmp 0x16aa */
L16a4:
    CYC(27);
    SI = 0x46bd;                                                 /* 16a4 mov si, 0x46bd */
    PUSH(0x16aa); blit_list();                                   /* 16a7 call 0xa59 */
L16aa:
    CYC(15);
    goto L16e0;                                                  /* 16aa jmp 0x16e0 */
L16ad:
    CYC(23);
    PUSH(0x16b0); f_22e5();                                      /* 16ad call 0x22e5 */
    CYC(15);
    goto L1719;                                                  /* 16b0 jmp 0x1719 */
L16b3:
    CYC(59);
    WB(DS_, 0x1ef, (uint8_t)(RB(DS_, 0x1ef) + 1));               /* 16b3 inc byte ptr [0x1ef] */
                                                                 /* 16b7 cmp byte ptr [0x1ef], 5 */
    if ((int8_t)RB(DS_, 0x1ef) <= (int8_t)0x5) goto L16e0;       /* 16bc jle 0x16e0 */
    CYC(36);                                                     /* 16be cmp byte ptr [0xf1], 0 */
    if (RB(DS_, 0xf1) != 0x0) goto L16c8;                        /* 16c3 jne 0x16c8 */
    CYC(23);
    PUSH(0x16c8); f_232b();                                      /* 16c5 call 0x232b */
L16c8:
    CYC(23);
    PUSH(0x16cb); f_234f();                                      /* 16c8 call 0x234f */
    CYC(36);                                                     /* 16cb cmp byte ptr [0x423e], 1 */
    if (RB(DS_, 0x423e) == 0x1) goto L16e7;                      /* 16d0 je 0x16e7 */
    CYC(51);
    WB(DS_, 0x4232, (uint8_t)(RB(DS_, 0x4232) + 1));             /* 16d2 inc byte ptr [0x4232] */
    WB(DS_, 0x1ef, 0x0);                                         /* 16d6 mov byte ptr [0x1ef], 0 */
    WB(DS_, 0x4253, 0x0);                                        /* 16db mov byte ptr [0x4253], 0 */
L16e0:
    CYC(36);                                                     /* 16e0 cmp byte ptr [0x423e], 1 */
    if (RB(DS_, 0x423e) != 0x1) goto L16ee;                      /* 16e5 jne 0x16ee */
L16e7:
    CYC(38);
    WB(DS_, 0x4253, (uint8_t)(RB(DS_, 0x4253) + 1));             /* 16e7 inc byte ptr [0x4253] */
    goto L14e8;                                                  /* 16eb jmp 0x14e8 */
L16ee:
    CYC(36);                                                     /* 16ee cmp byte ptr [0xf1], 0 */
    if (RB(DS_, 0xf1) != 0x0) goto L16f8;                        /* 16f3 jne 0x16f8 */
    CYC(23);
    PUSH(0x16f8); f_232b();                                      /* 16f5 call 0x232b */
L16f8:
    CYC(23);
    PUSH(0x16fb); f_234f();                                      /* 16f8 call 0x234f */
    CYC(36);                                                     /* 16fb cmp byte ptr [0x423e], 1 */
    if (RB(DS_, 0x423e) == 0x1) goto L1705;                      /* 1700 je 0x1705 */
    CYC(23);
    PUSH(0x1705); f_22f6();                                      /* 1702 call 0x22f6 */
L1705:
    CYC(15);
    goto L14e8;                                                  /* 1705 jmp 0x14e8 */
L1708:
    CYC(74);
    AH = 0;                                                      /* 1708 xor ah, ah */
    int16();                                                     /* 170a int 0x16 */
    CYC(15);                                                     /* 170c cmp ah, 0x19 */
    if (AH != 0x19) goto L1708;                                  /* 170f jne 0x1708 */
    CYC(15);
    goto L16e0;                                                  /* 1711 jmp 0x16e0 */
L1713:
    CYC(34);
    WB(DS_, 0x5de4, 0x1);                                        /* 1713 mov byte ptr [0x5de4], 1 */
    VGA_LEAVE(0x145f); SP += 2; return;                          /* 1718 ret  */
L1719:
    CYC(136);
    BP = RW(DS_, 0x4255);                                        /* 1719 mov bp, word ptr [0x4255] */
    AL = RB(DS_, BP);                                            /* 171d mov al, byte ptr ds:[bp] */
    AH = RB(DS_, (uint16_t)(BP + 0x1));                          /* 1721 mov ah, byte ptr ds:[bp + 1] */
    BP += 0x2;                                                   /* 1725 add bp, 2 */
    BH = 0;                                                      /* 1728 xor bh, bh */
    BL = RB(DS_, 0x4231);                                        /* 172a mov bl, byte ptr [0x4231] */
    BL = RB(DS_, (uint16_t)(BX + 0x4257));                       /* 172e mov bl, byte ptr [bx + 0x4257] */
    DI = BX;                                                     /* 1732 mov di, bx */
    BL = RB(DS_, 0x4232);                                        /* 1734 mov bl, byte ptr [0x4232] */
    BX <<= 1;                                                    /* 1738 shl bx, 1 */
    DI += RW(DS_, (uint16_t)(BX + 0x4261));                      /* 173a add di, word ptr [bx + 0x4261] */
    PUSH(0x1741); draw_piece();                                  /* 173e call 0x20f4 */
    CYC(24);
    WW(DS_, tile_flip, (uint16_t)(RW(DS_, tile_flip) ^ 0x1));    /* 1741 xor word ptr [0xef], 1 */
L1747:
    CYC(36);                                                     /* 1747 cmp word ptr [0x407a], 0xff14 */
    if (RW(DS_, 0x407a) < 0xff14) goto L1758;                    /* 174d jb 0x1758 */
    CYC(33);
    WW(DS_, 0x407a, 0xff14);                                     /* 174f mov word ptr [0x407a], 0xff14 */
    goto L177d;                                                  /* 1755 jmp 0x177d */
L1758:
    CYC(94);
    BX = RW(DS_, 0x4078);                                        /* 1758 mov bx, word ptr [0x4078] */
    BX <<= 1;                                                    /* 175c shl bx, 1 */
    AX = RW(DS_, (uint16_t)(BX + 0x42a1));                       /* 175e mov ax, word ptr [bx + 0x42a1] */
    BX = 0;                                                      /* 1762 xor bx, bx */
    BL = RB(DS_, 0x4233);                                        /* 1764 mov bl, byte ptr [0x4233] */
    AX -= BX;                                                    /* 1768 sub ax, bx */
                                                                 /* 176a cmp byte ptr [0x4297], 0 */
    if (RB(DS_, 0x4297) == 0x0) goto L1779;                      /* 176f je 0x1779 */
    CYC(28);
    AX >>= 1;                                                    /* 1771 shr ax, 1 */
    WW(DS_, 0x407a, (uint16_t)(RW(DS_, 0x407a) + AX));           /* 1773 add word ptr [0x407a], ax */
    AX >>= 1;                                                    /* 1777 shr ax, 1 */
L1779:
    CYC(24);
    WW(DS_, 0x407a, (uint16_t)(RW(DS_, 0x407a) + AX));           /* 1779 add word ptr [0x407a], ax */
L177d:
    CYC(36);                                                     /* 177d cmp byte ptr [0x5cbb], 1 */
    if (RB(DS_, 0x5cbb) != 0x1) goto L1790;                      /* 1782 jne 0x1790 */
    CYC(23);
    PUSH(0x1787); f_1a7e();                                      /* 1784 call 0x1a7e */
    CYC(23);
    PUSH(0x178a); speed_delay();                                 /* 1787 call 0x13c1 */
    CYC(23);
    PUSH(0x178d); screen_flip();                                 /* 178a call 0x1385 */
    CYC(15);
    goto L17da;                                                  /* 178d jmp 0x17da */
L1790:
    CYC(23);
    PUSH(0x1793); lock_piece();                                  /* 1790 call 0x2147 */
    CYC(23);
    PUSH(0x1796); f_1fa7();                                      /* 1793 call 0x1fa7 */
    CYC(23);
    PUSH(0x1799); f_1a7e();                                      /* 1796 call 0x1a7e */
    CYC(23);
    PUSH(0x179c); speed_delay();                                 /* 1799 call 0x13c1 */
    CYC(23);
    PUSH(0x179f); screen_flip();                                 /* 179c call 0x1385 */
    CYC(36);                                                     /* 179f cmp word ptr [0x45b0], 0 */
    if (RW(DS_, 0x45b0) == 0x0) goto L17b2;                      /* 17a4 je 0x17b2 */
    CYC(23);
    PUSH(0x17a9); key_wait();                                    /* 17a6 call 0x1af9 */
    CYC(23);
    PUSH(0x17ac); f_17db();                                      /* 17a9 call 0x17db */
    CYC(23);
    PUSH(0x17af); speed_delay();                                 /* 17ac call 0x13c1 */
    CYC(23);
    PUSH(0x17b2); screen_flip();                                 /* 17af call 0x1385 */
L17b2:
    CYC(65);
    BX = RW(DS_, 0x4078);                                        /* 17b2 mov bx, word ptr [0x4078] */
    AX = RW(DS_, 0x4097);                                        /* 17b6 mov ax, word ptr [0x4097] */
    BL = RB(DS_, (uint16_t)(BX + 0x4298));                       /* 17b9 mov bl, byte ptr [bx + 0x4298] */
                                                                 /* 17bd cmp ax, bx */
    if ((int16_t)AX < (int16_t)BX) goto L17d4;                   /* 17bf jl 0x17d4 */
    CYC(36);                                                     /* 17c1 cmp word ptr [0x4078], 9 */
    if ((int16_t)RW(DS_, 0x4078) >= (int16_t)0x9) goto L17d4;    /* 17c6 jge 0x17d4 */
    CYC(23);
    PUSH(0x17cb); f_1801();                                      /* 17c8 call 0x1801 */
    CYC(23);
    PUSH(0x17ce); f_17db();                                      /* 17cb call 0x17db */
    CYC(27);
    SI = 0x4576;                                                 /* 17ce mov si, 0x4576 */
    PUSH(0x17d4); sound_tone();                                  /* 17d1 call 0xab4 */
L17d4:
    CYC(33);
    AX = RW(DS_, 0x423c);                                        /* 17d4 mov ax, word ptr [0x423c] */
    goto L1486;                                                  /* 17d7 jmp 0x1486 */
L17da:
    CYC(20);
    VGA_LEAVE(0x145f); SP += 2; return;                          /* 17da ret  */
}

/* 17db f_17db */
void f_17db(void)
{
    FTRACE(0x17db);
    CYC(35);
    AX = 0x140a;                                                 /* 17db mov ax, 0x140a */
    DX = 0xa1e;                                                  /* 17de mov dx, 0xa1e */
    BP = 0x40a1;                                                 /* 17e1 mov bp, 0x40a1 */
    PUSH(0x17e7); f_20a0();                                      /* 17e4 call 0x20a0 */
    CYC(20);
    SP += 2; return;                                             /* 17e7 ret  */
}

/* 17e8 f_17e8 */
void f_17e8(void)
{
    FTRACE(0x17e8);
    CYC(35);
    DI = 0x45ef;                                                 /* 17e8 mov di, 0x45ef */
    SI = 0x430;                                                  /* 17eb mov si, 0x430 */
    BX = 0x140a;                                                 /* 17ee mov bx, 0x140a */
    PUSH(0x17f4); save_rect();                                   /* 17f1 call 0x56c */
    CYC(35);
    DI = 0x46bd;                                                 /* 17f4 mov di, 0x46bd */
    SI = 0xbb0;                                                  /* 17f7 mov si, 0xbb0 */
    BX = 0x1008;                                                 /* 17fa mov bx, 0x1008 */
    PUSH(0x1800); save_rect();                                   /* 17fd call 0x56c */
    CYC(20);
    SP += 2; return;                                             /* 1800 ret  */
}

/* 1801 f_1801 */
void f_1801(void)
{
    FTRACE(0x1801);
    CYC(66);
    WW(DS_, 0x4078, (uint16_t)(RW(DS_, 0x4078) + 1));            /* 1801 inc word ptr [0x4078] */
    BX = RW(DS_, 0x4078);                                        /* 1805 mov bx, word ptr [0x4078] */
                                                                 /* 1809 cmp bx, word ptr [0x5dad] */
    if ((int16_t)BX <= (int16_t)RW(DS_, bkgr_count)) goto L181a;  /* 180d jle 0x181a */
    CYC(36);                                                     /* 180f cmp byte ptr [0x5de5], 1 */
    if (RB(DS_, 0x5de5) != 0x1) goto L1819;                      /* 1814 jne 0x1819 */
    CYC(23);
    PUSH(0x1819); f_192e();                                      /* 1816 call 0x192e */
L1819:
    CYC(20);
    SP += 2; return;                                             /* 1819 ret  */
L181a:
    CYC(46);
    BX--;                                                        /* 181a dec bx */
    BX <<= 1;                                                    /* 181b shl bx, 1 */
    DS_ = RW(DS_, (uint16_t)(BX + bkgr_segs));                   /* 181d mov ds, word ptr [bx + 0x5d9b] */
    PUSH(0x1824); pic_to_screen();                               /* 1821 call 0x548 */
    CYC(44);
    AX = SEG(SEG_DATA);                                          /* 1824 mov ax, 0xd */
    DS_ = AX;                                                    /* 1827 mov ds, ax */
                                                                 /* 1829 cmp byte ptr [0x5db1], 1 */
    if (RB(DS_, 0x5db1) != 0x1) goto L1833;                      /* 182e jne 0x1833 */
    CYC(23);
    PUSH(0x1833); f_1865();                                      /* 1830 call 0x1865 */
L1833:
    CYC(36);                                                     /* 1833 cmp byte ptr [0x5db2], 1 */
    if (RB(DS_, 0x5db2) != 0x1) goto L183d;                      /* 1838 jne 0x183d */
    CYC(23);
    PUSH(0x183d); f_1885();                                      /* 183a call 0x1885 */
L183d:
    CYC(36);                                                     /* 183d cmp byte ptr [0x5de5], 1 */
    if (RB(DS_, 0x5de5) != 0x1) goto L1847;                      /* 1842 jne 0x1847 */
    CYC(23);
    PUSH(0x1847); f_1855();                                      /* 1844 call 0x1855 */
L1847:
    CYC(36);                                                     /* 1847 cmp byte ptr [0x629a], 1 */
    if (RB(DS_, 0x629a) != 0x1) goto L1851;                      /* 184c jne 0x1851 */
    CYC(23);
    PUSH(0x1851); f_1875();                                      /* 184e call 0x1875 */
L1851:
    CYC(23);
    PUSH(0x1854); f_17e8();                                      /* 1851 call 0x17e8 */
    CYC(20);
    SP += 2; return;                                             /* 1854 ret  */
}

/* 1855 f_1855 */
void f_1855(void)
{
    FTRACE(0x1855);
    CYC(35);
    DI = 0x5dee;                                                 /* 1855 mov di, 0x5dee */
    SI = 0x3be;                                                  /* 1858 mov si, 0x3be */
    BX = 0x250c;                                                 /* 185b mov bx, 0x250c */
    PUSH(0x1861); save_rect();                                   /* 185e call 0x56c */
    CYC(23);
    PUSH(0x1864); f_192e();                                      /* 1861 call 0x192e */
    CYC(20);
    SP += 2; return;                                             /* 1864 ret  */
}

/* 1865 f_1865 */
void f_1865(void)
{
    FTRACE(0x1865);
    CYC(35);
    DI = 0x4f5f;                                                 /* 1865 mov di, 0x4f5f */
    SI = 0x1eb2;                                                 /* 1868 mov si, 0x1eb2 */
    BX = 0x5f19;                                                 /* 186b mov bx, 0x5f19 */
    PUSH(0x1871); save_rect();                                   /* 186e call 0x56c */
    CYC(23);
    PUSH(0x1874); f_196e();                                      /* 1871 call 0x196e */
    CYC(20);
    SP += 2; return;                                             /* 1874 ret  */
}

/* 1875 f_1875 */
void f_1875(void)
{
    FTRACE(0x1875);
    CYC(35);
    DI = 0x5fc4;                                                 /* 1875 mov di, 0x5fc4 */
    SI = 0x3da2;                                                 /* 1878 mov si, 0x3da2 */
    BX = 0x950;                                                  /* 187b mov bx, 0x950 */
    PUSH(0x1881); save_rect();                                   /* 187e call 0x56c */
    CYC(23);
    PUSH(0x1884); f_1903();                                      /* 1881 call 0x1903 */
    CYC(20);
    SP += 2; return;                                             /* 1884 ret  */
}

/* 1885 f_1885 */
void f_1885(void)
{
    FTRACE(0x1885);
    CYC(35);
    DI = 0x4743;                                                 /* 1885 mov di, 0x4743 */
    SI = 0x1eea;                                                 /* 1888 mov si, 0x1eea */
    BX = 0x5e16;                                                 /* 188b mov bx, 0x5e16 */
    PUSH(0x1891); save_rect();                                   /* 188e call 0x56c */
    CYC(23);
    PUSH(0x1894); f_19cb();                                      /* 1891 call 0x19cb */
    CYC(23);
    PUSH(0x1897); f_1898();                                      /* 1894 call 0x1898 */
    CYC(20);
    SP += 2; return;                                             /* 1897 ret  */
}

/* 1898 f_1898 */
void f_1898(void)
{
    FTRACE(0x1898);
    CYC(79);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 1898 mov word ptr [0x5cd0], 0xffff */
    WB(DS_, counter, 0x7);                                       /* 189e mov byte ptr [0x4295], 7 */
    BX = 0;                                                      /* 18a3 xor bx, bx */
    WW(DS_, 0x4291, 0x42);                                       /* 18a5 mov word ptr [0x4291], 0x42 */
    WW(DS_, 0x4293, 0x6b);                                       /* 18ab mov word ptr [0x4293], 0x6b */
    DH = 0x6b;                                                   /* 18b1 mov dh, 0x6b */
    DL = 0x42;                                                   /* 18b3 mov dl, 0x42 */
L18b5:
    CYC(42);
    PUSH(BX);                                                    /* 18b5 push bx */
    BX = 0x80a;                                                  /* 18b6 mov bx, 0x80a */
    PUSH(0x18bc); f_1e0b();                                      /* 18b9 call 0x1e0b */
    CYC(67);
    BX = POP();                                                  /* 18bc pop bx */
    AX = BX;                                                     /* 18bd mov ax, bx */
    AX <<= 1;                                                    /* 18bf shl ax, 1 */
    SI = 0x4082;                                                 /* 18c1 mov si, 0x4082 */
    SI += AX;                                                    /* 18c4 add si, ax */
    DI = 0x407d;                                                 /* 18c6 mov di, 0x407d */
    PUSH(BX);                                                    /* 18c9 push bx */
    PUSH(0x18cd); f_1ddb();                                      /* 18ca call 0x1ddb */
    CYC(42);
    BP = 0x407c;                                                 /* 18cd mov bp, 0x407c */
    PUSH(DX);                                                    /* 18d0 push dx */
    PUSH(0x18d4); f_1e3c();                                      /* 18d1 call 0x1e3c */
    CYC(89);
    DX = POP();                                                  /* 18d4 pop dx */
    DH += 0x9;                                                   /* 18d5 add dh, 9 */
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0x9));          /* 18d8 add word ptr [0x4293], 9 */
    BX = POP();                                                  /* 18dd pop bx */
    BX++;                                                        /* 18de inc bx */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 18df dec byte ptr [0x4295] */
    if (!ZF) goto L18b5;                                         /* 18e3 jne 0x18b5 */
    CYC(54);
    DH += 0x5;                                                   /* 18e5 add dh, 5 */
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0x5));          /* 18e8 add word ptr [0x4293], 5 */
    BX = 0x80a;                                                  /* 18ed mov bx, 0x80a */
    PUSH(0x18f3); f_1e0b();                                      /* 18f0 call 0x1e0b */
    CYC(31);
    SI = 0x409f;                                                 /* 18f3 mov si, 0x409f */
    DI = 0x407d;                                                 /* 18f6 mov di, 0x407d */
    PUSH(0x18fc); f_1ddb();                                      /* 18f9 call 0x1ddb */
    CYC(27);
    BP = 0x407c;                                                 /* 18fc mov bp, 0x407c */
    PUSH(0x1902); f_1e3c();                                      /* 18ff call 0x1e3c */
    CYC(20);
    SP += 2; return;                                             /* 1902 ret  */
}

/* 1903 f_1903 */
void f_1903(void)
{
    FTRACE(0x1903);
    CYC(53);
    WW(DS_, 0x5cd0, 0xaaaa);                                     /* 1903 mov word ptr [0x5cd0], 0xaaaa */
    DI = 0x3da2;                                                 /* 1909 mov di, 0x3da2 */
    BX = 0x950;                                                  /* 190c mov bx, 0x950 */
    AL = 0xff;                                                   /* 190f mov al, 0xff */
    PUSH(0x1914); fill_rect();                                   /* 1911 call 0x553 */
    CYC(97);
    WW(DS_, 0x4291, 0x1);                                        /* 1914 mov word ptr [0x4291], 1 */
    WW(DS_, 0x4293, 0xbf);                                       /* 191a mov word ptr [0x4293], 0xbf */
    BX = RW(DS_, 0x4078);                                        /* 1920 mov bx, word ptr [0x4078] */
    BX <<= 1;                                                    /* 1924 shl bx, 1 */
    BP = RW(DS_, (uint16_t)(BX + 0x6408));                       /* 1926 mov bp, word ptr [bx + 0x6408] */
    PUSH(0x192d); f_1e3c();                                      /* 192a call 0x1e3c */
    CYC(20);
    SP += 2; return;                                             /* 192d ret  */
}

/* 192e f_192e */
void f_192e(void)
{
    FTRACE(0x192e);
    CYC(52);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 192e mov word ptr [0x5cd0], 0xffff */
    DI = 0x3be;                                                  /* 1934 mov di, 0x3be */
    BX = 0x250c;                                                 /* 1937 mov bx, 0x250c */
    AL = 0;                                                      /* 193a xor al, al */
    PUSH(0x193f); fill_rect();                                   /* 193c call 0x553 */
    CYC(31);
    DI = 0x40e;                                                  /* 193f mov di, 0x40e */
    BX = 0x230c;                                                 /* 1942 mov bx, 0x230c */
    PUSH(0x1948); restore_rect();                                /* 1945 call 0x595 */
    CYC(63);
    WW(DS_, 0x4291, 0x3d);                                       /* 1948 mov word ptr [0x4291], 0x3d */
    WW(DS_, 0x4293, 0x9);                                        /* 194e mov word ptr [0x4293], 9 */
    BP = 0x5de6;                                                 /* 1954 mov bp, 0x5de6 */
    PUSH(0x195a); f_1e3c();                                      /* 1957 call 0x1e3c */
    CYC(69);
    BX = RW(DS_, 0x4078);                                        /* 195a mov bx, word ptr [0x4078] */
    BX <<= 1;                                                    /* 195e shl bx, 1 */
    SI = RW(DS_, (uint16_t)(BX + 0x5fb0));                       /* 1960 mov si, word ptr [bx + 0x5fb0] */
    BX = 0x3f;                                                   /* 1964 mov bx, 0x3f */
    DX = 0x15;                                                   /* 1967 mov dx, 0x15 */
    PUSH(0x196d); blit_sprite_hdr();                             /* 196a call 0x1330 */
    CYC(20);
    SP += 2; return;                                             /* 196d ret  */
}

/* 196e f_196e */
void f_196e(void)
{
    FTRACE(0x196e);
    CYC(52);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 196e mov word ptr [0x5cd0], 0xffff */
    DI = 0x1eb2;                                                 /* 1974 mov di, 0x1eb2 */
    BX = 0x5f19;                                                 /* 1977 mov bx, 0x5f19 */
    AL = 0;                                                      /* 197a xor al, al */
    PUSH(0x197f); fill_rect();                                   /* 197c call 0x553 */
    CYC(35);
    DI = 0x1f02;                                                 /* 197f mov di, 0x1f02 */
    BL = 0x19;                                                   /* 1982 mov bl, 0x19 */
    BH = 0x5d;                                                   /* 1984 mov bh, 0x5d */
    PUSH(0x1989); restore_rect();                                /* 1986 call 0x595 */
    CYC(63);
    WW(DS_, 0x4291, 0x5);                                        /* 1989 mov word ptr [0x4291], 5 */
    WW(DS_, 0x4293, 0x5f);                                       /* 198f mov word ptr [0x4293], 0x5f */
    BP = 0x42d8;                                                 /* 1995 mov bp, 0x42d8 */
    PUSH(0x199b); f_1e3c();                                      /* 1998 call 0x1e3c */
    CYC(86);
    WB(DS_, counter, 0x7);                                       /* 199b mov byte ptr [0x4295], 7 */
    WW(DS_, 0x4291, 0x2);                                        /* 19a0 mov word ptr [0x4291], 2 */
    WW(DS_, 0x4293, 0x6d);                                       /* 19a6 mov word ptr [0x4293], 0x6d */
                                                                 /* 19ac cmp byte ptr [0x5d47], 1 */
    if (RB(DS_, 0x5d47) != 0x1) goto L19b9;                      /* 19b1 jne 0x19b9 */
    CYC(19);
    BP = 0x433e;                                                 /* 19b3 mov bp, 0x433e */
    goto L19bc;                                                  /* 19b6 jmp 0x19bc */
L19b9:
    CYC(4);
    BP = 0x42e0;                                                 /* 19b9 mov bp, 0x42e0 */
L19bc:
    CYC(23);
    PUSH(0x19bf); f_1e3c();                                      /* 19bc call 0x1e3c */
    CYC(59);
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0xb));          /* 19bf add word ptr [0x4293], 0xb */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 19c4 dec byte ptr [0x4295] */
    if (!ZF) goto L19bc;                                         /* 19c8 jne 0x19bc */
    CYC(20);
    SP += 2; return;                                             /* 19ca ret  */
}

/* 19cb f_19cb */
void f_19cb(void)
{
    FTRACE(0x19cb);
    CYC(56);
    WW(DS_, 0x5cd0, 0xffff);                                     /* 19cb mov word ptr [0x5cd0], 0xffff */
    DI = 0x1eea;                                                 /* 19d1 mov di, 0x1eea */
    BH = 0x5e;                                                   /* 19d4 mov bh, 0x5e */
    BL = 0x16;                                                   /* 19d6 mov bl, 0x16 */
    AL = 0;                                                      /* 19d8 xor al, al */
    PUSH(0x19dd); fill_rect();                                   /* 19da call 0x553 */
    CYC(35);
    DI = 0x1f3a;                                                 /* 19dd mov di, 0x1f3a */
    BH = 0x5c;                                                   /* 19e0 mov bh, 0x5c */
    BL = 0x16;                                                   /* 19e2 mov bl, 0x16 */
    PUSH(0x19e7); restore_rect();                                /* 19e4 call 0x595 */
    CYC(63);
    BP = 0x4332;                                                 /* 19e7 mov bp, 0x4332 */
    WW(DS_, 0x4291, 0x3b);                                       /* 19ea mov word ptr [0x4291], 0x3b */
    WW(DS_, 0x4293, 0x5e);                                       /* 19f0 mov word ptr [0x4293], 0x5e */
    PUSH(0x19f9); f_1e3c();                                      /* 19f6 call 0x1e3c */
    CYC(26);
    DL = 0x3b;                                                   /* 19f9 mov dl, 0x3b */
    DH = 0x6b;                                                   /* 19fb mov dh, 0x6b */
    SI = 0x4f;                                                   /* 19fd mov si, 0x4f */
    WB(DS_, counter, 0x7);                                       /* 1a00 mov byte ptr [0x4295], 7 */
L1a05:
    CYC(27);
    BX = 0x802;                                                  /* 1a05 mov bx, 0x802 */
    PUSH(0x1a0b); blit_sprite();                                 /* 1a08 call 0x1359 */
    CYC(38);
    DH += 0x9;                                                   /* 1a0b add dh, 9 */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1a0e dec byte ptr [0x4295] */
    if (!ZF) goto L1a05;                                         /* 1a12 jne 0x1a05 */
    CYC(30);
    DH += 0x5;                                                   /* 1a14 add dh, 5 */
    BX = 0x802;                                                  /* 1a17 mov bx, 0x802 */
    PUSH(0x1a1d); blit_sprite();                                 /* 1a1a call 0x1359 */
    CYC(50);
    WB(DS_, counter, 0x7);                                       /* 1a1d mov byte ptr [0x4295], 7 */
    WW(DS_, 0x4291, 0x3f);                                       /* 1a22 mov word ptr [0x4291], 0x3f */
    WW(DS_, 0x4293, 0x6b);                                       /* 1a28 mov word ptr [0x4293], 0x6b */
L1a2e:
    CYC(27);
    BP = 0x433c;                                                 /* 1a2e mov bp, 0x433c */
    PUSH(0x1a34); f_1e3c();                                      /* 1a31 call 0x1e3c */
    CYC(59);
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0x9));          /* 1a34 add word ptr [0x4293], 9 */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1a39 dec byte ptr [0x4295] */
    if (!ZF) goto L1a2e;                                         /* 1a3d jne 0x1a2e */
    CYC(51);
    BP = 0x433c;                                                 /* 1a3f mov bp, 0x433c */
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) + 0x5));          /* 1a42 add word ptr [0x4293], 5 */
    PUSH(0x1a4a); f_1e3c();                                      /* 1a47 call 0x1e3c */
    CYC(41);
    DI = 0x37ed;                                                 /* 1a4a mov di, 0x37ed */
    AX = 0xffff;                                                 /* 1a4d mov ax, 0xffff */
    CX = 0x11;                                                   /* 1a50 mov cx, 0x11 */
    rep_stosb();                                                 /* 1a53 rep stosb byte ptr es:[di], al */
    SP += 2; return;                                             /* 1a55 ret  */
}

/* 1a56 f_1a56 */
void f_1a56(void)
{
    FTRACE(0x1a56);
    CYC(117);
    BP = RW(DS_, 0x423c);                                        /* 1a56 mov bp, word ptr [0x423c] */
    BP--;                                                        /* 1a5a dec bp */
    BP <<= 1;                                                    /* 1a5b shl bp, 1 */
    BP = RW(DS_, (uint16_t)(BP + 0x1ae));                        /* 1a5d mov bp, word ptr ds:[bp + 0x1ae] */
    BP = RW(DS_, BP);                                            /* 1a62 mov bp, word ptr ds:[bp] */
    AH = RB(DS_, (uint16_t)(BP + 0x1));                          /* 1a66 mov ah, byte ptr ds:[bp + 1] */
    AL = RB(DS_, BP);                                            /* 1a6a mov al, byte ptr ds:[bp] */
    BP += 0x2;                                                   /* 1a6e add bp, 2 */
    DI = 0xbb0;                                                  /* 1a71 mov di, 0xbb0 */
    PUSH(0x1a77); draw_piece();                                  /* 1a74 call 0x20f4 */
    CYC(44);
    WW(DS_, tile_flip, (uint16_t)(RW(DS_, tile_flip) ^ 0x1));    /* 1a77 xor word ptr [0xef], 1 */
    SP += 2; return;                                             /* 1a7d ret  */
}

/* 1a7e f_1a7e */
void f_1a7e(void)
{
    FTRACE(0x1a7e);
    CYC(83);
    BX = RW(DS_, 0x4078);                                        /* 1a7e mov bx, word ptr [0x4078] */
    BX <<= 1;                                                    /* 1a82 shl bx, 1 */
    BX = RW(DS_, (uint16_t)(BX + 0x5db3));                       /* 1a84 mov bx, word ptr [bx + 0x5db3] */
    WW(DS_, 0x5cd0, BX);                                         /* 1a88 mov word ptr [0x5cd0], bx */
    SI = 0x45ef;                                                 /* 1a8c mov si, 0x45ef */
    PUSH(0x1a92); blit_list();                                   /* 1a8f call 0xa59 */
    CYC(49);
    SI = 0x407a;                                                 /* 1a92 mov si, 0x407a */
    DI = 0x407d;                                                 /* 1a95 mov di, 0x407d */
    WW(DS_, 0x1ec, 0x5);                                         /* 1a98 mov word ptr [0x1ec], 5 */
    PUSH(0x1aa1); f_1ddb();                                      /* 1a9e call 0x1ddb */
    CYC(63);
    BP = 0x407c;                                                 /* 1aa1 mov bp, 0x407c */
    WW(DS_, 0x4291, 0xe);                                        /* 1aa4 mov word ptr [0x4291], 0xe */
    WW(DS_, 0x4293, 0x7);                                        /* 1aaa mov word ptr [0x4293], 7 */
    PUSH(0x1ab3); f_1e3c();                                      /* 1ab0 call 0x1e3c */
    CYC(31);
    SI = 0x4097;                                                 /* 1ab3 mov si, 0x4097 */
    DI = 0x409a;                                                 /* 1ab6 mov di, 0x409a */
    PUSH(0x1abc); f_1ddb();                                      /* 1ab9 call 0x1ddb */
    CYC(45);
    BP = 0x4099;                                                 /* 1abc mov bp, 0x4099 */
    WW(DS_, 0x4293, 0x13);                                       /* 1abf mov word ptr [0x4293], 0x13 */
    PUSH(0x1ac8); f_1e3c();                                      /* 1ac5 call 0x1e3c */
    CYC(20);
    SP += 2; return;                                             /* 1ac8 ret  */
}

/* 1ac9 key_peek  (returned flags: C) */
void key_peek(void)
{
    FTRACE(0x1ac9);
    CYC(79);
    DX = ES_;                                                    /* 1ac9 mov dx, es */
    AH = 0x1;                                                    /* 1acb mov ah, 1 */
    int16();                                                     /* 1acd int 0x16 */
    CYC(12);
    if (!ZF) goto L1ae3;                                         /* 1acf jne 0x1ae3 */
    CYC(71);
    BX = 0;                                                      /* 1ad1 xor bx, bx */
    ES_ = BX;                                                    /* 1ad3 mov es, bx */
    bios_sync(0x041A);
    BX = RW(ES_, 0x41a);                                         /* 1ad5 mov bx, word ptr es:[0x41a] */
    WW(ES_, 0x41c, BX);
    kbd_flush_hook();                                            /* 1ada mov word ptr es:[0x41c], bx */
    CF = 0;                                                      /* 1adf clc  */
    ES_ = DX;                                                    /* 1ae0 mov es, dx */
    SP += 2; return;                                             /* 1ae2 ret  */
L1ae3:
    CYC(74);
    AH = 0;                                                      /* 1ae3 xor ah, ah */
    int16();                                                     /* 1ae5 int 0x16 */
    CYC(71);
    BX = 0;                                                      /* 1ae7 xor bx, bx */
    ES_ = BX;                                                    /* 1ae9 mov es, bx */
    bios_sync(0x041A);
    BX = RW(ES_, 0x41a);                                         /* 1aeb mov bx, word ptr es:[0x41a] */
    WW(ES_, 0x41c, BX);
    kbd_flush_hook();                                            /* 1af0 mov word ptr es:[0x41c], bx */
    CF = 1;                                                      /* 1af5 stc  */
    ES_ = DX;                                                    /* 1af6 mov es, dx */
    SP += 2; return;                                             /* 1af8 ret  */
}

/* 1af9 key_wait */
void key_wait(void)
{
    FTRACE(0x1af9);
    CYC(14);
    WB(DS_, counter, 0x9);                                       /* 1af9 mov byte ptr [0x4295], 9 */
L1afe:
    CYC(3);
    AX = 0;                                                      /* 1afe xor ax, ax */
L1b00:
    CYC(84);
    BX = AX;                                                     /* 1b00 mov bx, ax */
    BX <<= 1;                                                    /* 1b02 shl bx, 1 */
    BP = RW(DS_, (uint16_t)(BX + 0x45b2));                       /* 1b04 mov bp, word ptr [bx + 0x45b2] */
    BP <<= 1;                                                    /* 1b08 shl bp, 1 */
    DI = RW(DS_, (uint16_t)(BP + 0x4588));                       /* 1b0a mov di, word ptr ds:[bp + 0x4588] */
    DX = 0x8;                                                    /* 1b0f mov dx, 8 */
                                                                 /* 1b12 cmp byte ptr [0x4295], 1 */
    if (RB(DS_, counter) == 0x1) goto L1b30;                     /* 1b17 je 0x1b30 */
L1b19:
    CYC(4);
    CX = 0xa;                                                    /* 1b19 mov cx, 0xa */
L1b1c:
    CYC(42);
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ 0xffff));               /* 1b1c xor word ptr es:[di], 0xffff */
    DI += 0x2;                                                   /* 1b21 add di, 2 */
    CX--;                                                        /* 1b24 dec cx */
    if ((uint16_t)CX != 0) goto L1b1c;                           /* 1b25 jne 0x1b1c */
    CYC(18);
    DI += 0x3c;                                                  /* 1b27 add di, 0x3c */
    DX--;                                                        /* 1b2a dec dx */
    if ((uint16_t)DX != 0) goto L1b19;                           /* 1b2b jne 0x1b19 */
    CYC(15);
    goto L1b44;                                                  /* 1b2d jmp 0x1b44 */
L1b30:
    CYC(4);
    CX = 0xa;                                                    /* 1b30 mov cx, 0xa */
L1b33:
    CYC(36);
    WW(ES_, DI, 0x0);                                            /* 1b33 mov word ptr es:[di], 0 */
    DI += 0x2;                                                   /* 1b38 add di, 2 */
    CX--;                                                        /* 1b3b dec cx */
    if ((uint16_t)CX != 0) goto L1b33;                           /* 1b3c jne 0x1b33 */
    CYC(18);
    DI += 0x3c;                                                  /* 1b3e add di, 0x3c */
    DX--;                                                        /* 1b41 dec dx */
    if ((uint16_t)DX != 0) goto L1b30;                           /* 1b42 jne 0x1b30 */
L1b44:
    CYC(28);
    AX++;                                                        /* 1b44 inc ax */
                                                                 /* 1b45 cmp ax, word ptr [0x45b0] */
    if (AX == RW(DS_, 0x45b0)) goto L1b4d;                       /* 1b49 je 0x1b4d */
    CYC(15);
    goto L1b00;                                                  /* 1b4b jmp 0x1b00 */
L1b4d:
    CYC(23);
    PUSH(0x1b50); speed_delay();                                 /* 1b4d call 0x13c1 */
    CYC(23);
    PUSH(0x1b53); screen_flip();                                 /* 1b50 call 0x1385 */
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1b53 dec byte ptr [0x4295] */
    if (ZF) goto L1b5b;                                          /* 1b57 je 0x1b5b */
    CYC(15);
    goto L1afe;                                                  /* 1b59 jmp 0x1afe */
L1b5b:
    CYC(23);
    PUSH(0x1b5e); speed_delay();                                 /* 1b5b call 0x13c1 */
    CYC(23);
    PUSH(0x1b61); screen_flip();                                 /* 1b5e call 0x1385 */
    CYC(32);
    BX = RW(DS_, 0x45b0);                                        /* 1b61 mov bx, word ptr [0x45b0] */
    WB(DS_, counter, BL);                                        /* 1b65 mov byte ptr [0x4295], bl */
L1b69:
    CYC(27);
    SI = 0x456a;                                                 /* 1b69 mov si, 0x456a */
    PUSH(0x1b6f); sound_tone();                                  /* 1b6c call 0xab4 */
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1b6f dec byte ptr [0x4295] */
    if (!ZF) goto L1b69;                                         /* 1b73 jne 0x1b69 */
    CYC(20);
    SP += 2; return;                                             /* 1b75 ret  */
}

/* 1b76 text_screen: text screen (mode 3) */
void text_screen(void)
{
    FTRACE(0x1b76);
    CYC(90);
    PUSH(ES_);                                                   /* 1b76 push es */
    AX = 0x3;                                                    /* 1b77 mov ax, 3 */
    int10();                                                     /* 1b7a int 0x10 */
    CYC(36);                                                     /* 1b7c cmp byte ptr cs:[0], 1 */
    if (RB(CS_, 0x0) != 0x1) goto L1b8a;                         /* 1b82 jne 0x1b8a */
    CYC(19);
    AX = 0xb000;                                                 /* 1b84 mov ax, 0xb000 */
    goto L1b8d;                                                  /* 1b87 jmp 0x1b8d */
L1b8a:
    CYC(4);
    AX = 0xb800;                                                 /* 1b8a mov ax, 0xb800 */
L1b8d:
    CYC(39);
    ES_ = AX;                                                    /* 1b8d mov es, ax */
    DI = 0x96;                                                   /* 1b8f mov di, 0x96 */
    SI = 0x4389;                                                 /* 1b92 mov si, 0x4389 */
    AH = 0x30;                                                   /* 1b95 mov ah, 0x30 */
    PUSH(0x1b9a); text_fill();                                   /* 1b97 call 0x1d24 */
    CYC(33);
    DI = 0x140;                                                  /* 1b9a mov di, 0x140 */
    AX = 0x3f20;                                                 /* 1b9d mov ax, 0x3f20 */
    CX = 0x4b;                                                   /* 1ba0 mov cx, 0x4b */
    rep_stosw();                                                 /* 1ba3 rep stosw word ptr es:[di], ax */
    CX = 0x8;                                                    /* 1ba5 mov cx, 8 */
    DI = 0x14e;                                                  /* 1ba8 mov di, 0x14e */
    AX = 0x3041;                                                 /* 1bab mov ax, 0x3041 */
L1bae:
    CYC(39);
    WW(ES_, DI, AX);                                             /* 1bae mov word ptr es:[di], ax */
    AL++;                                                        /* 1bb1 inc al */
    DI += 0x12;                                                  /* 1bb3 add di, 0x12 */
    CX--;                                                        /* 1bb6 dec cx */
    if ((uint16_t)CX != 0) goto L1bae;                           /* 1bb7 jne 0x1bae */
    CYC(26);
    WB(DS_, counter, 0x2);                                       /* 1bb9 mov byte ptr [0x4295], 2 */
    DI = 0x1e0;                                                  /* 1bbe mov di, 0x1e0 */
    AX = 0x3020;                                                 /* 1bc1 mov ax, 0x3020 */
    DX = AX;                                                     /* 1bc4 mov dx, ax */
L1bc6:
    CYC(8);
    BX = 0x3030;                                                 /* 1bc6 mov bx, 0x3030 */
    CX = 0xa;                                                    /* 1bc9 mov cx, 0xa */
L1bcc:
    CYC(75);
    WW(ES_, DI, AX);                                             /* 1bcc mov word ptr es:[di], ax */
    WW(ES_, (uint16_t)(DI + 0x2), DX);                           /* 1bcf mov word ptr es:[di + 2], dx */
    WW(ES_, (uint16_t)(DI + 0x4), BX);                           /* 1bd3 mov word ptr es:[di + 4], bx */
    BL++;                                                        /* 1bd7 inc bl */
    DI += 0xa0;                                                  /* 1bd9 add di, 0xa0 */
    CX--;                                                        /* 1bdd dec cx */
    if ((uint16_t)CX != 0) goto L1bcc;                           /* 1bde jne 0x1bcc */
    CYC(35);
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1be0 dec byte ptr [0x4295] */
    if (ZF) goto L1beb;                                          /* 1be4 je 0x1beb */
    CYC(19);
    DX = 0x3031;                                                 /* 1be6 mov dx, 0x3031 */
    goto L1bc6;                                                  /* 1be9 jmp 0x1bc6 */
L1beb:
    CYC(89);
    WW(ES_, DI, 0x3020);                                         /* 1beb mov word ptr es:[di], 0x3020 */
    WW(ES_, (uint16_t)(DI + 0x2), 0x3032);                       /* 1bf0 mov word ptr es:[di + 2], 0x3032 */
    WW(ES_, (uint16_t)(DI + 0x4), 0x3030);                       /* 1bf6 mov word ptr es:[di + 4], 0x3030 */
    SI = 0x438f;                                                 /* 1bfc mov si, 0x438f */
    DI = 0x2ba;                                                  /* 1bff mov di, 0x2ba */
    AH = 0xf;                                                    /* 1c02 mov ah, 0xf */
    PUSH(0x1c07); text_fill();                                   /* 1c04 call 0x1d24 */
    CYC(16);
    DI = 0x3ea;                                                  /* 1c07 mov di, 0x3ea */
    SI = 0x43bf;                                                 /* 1c0a mov si, 0x43bf */
    DX = DI;                                                     /* 1c0d mov dx, di */
    BX = 0x6;                                                    /* 1c0f mov bx, 6 */
L1c12:
    CYC(23);
    PUSH(0x1c15); text_fill();                                   /* 1c12 call 0x1d24 */
    CYC(22);
    DX += 0x12;                                                  /* 1c15 add dx, 0x12 */
    DI = DX;                                                     /* 1c18 mov di, dx */
    BX--;                                                        /* 1c1a dec bx */
    if ((uint16_t)BX != 0) goto L1c12;                           /* 1c1b jne 0x1c12 */
    CYC(16);
    DI = 0x506;                                                  /* 1c1d mov di, 0x506 */
    SI = 0x43ee;                                                 /* 1c20 mov si, 0x43ee */
    DX = DI;                                                     /* 1c23 mov dx, di */
    BX = 0xc;                                                    /* 1c25 mov bx, 0xc */
L1c28:
    CYC(23);
    PUSH(0x1c2b); text_fill();                                   /* 1c28 call 0x1d24 */
    CYC(22);
    DX += 0xa0;                                                  /* 1c2b add dx, 0xa0 */
    DI = DX;                                                     /* 1c2f mov di, dx */
    BX--;                                                        /* 1c31 dec bx */
    if ((uint16_t)BX != 0) goto L1c28;                           /* 1c32 jne 0x1c28 */
    CYC(54);
    WB(DS_, counter, 0xc);                                       /* 1c34 mov byte ptr [0x4295], 0xc */
    DI = 0x52a;                                                  /* 1c39 mov di, 0x52a */
    WW(DS_, 0x42b5, DI);                                         /* 1c3c mov word ptr [0x42b5], di */
    WW(DS_, 0x4293, DI);                                         /* 1c40 mov word ptr [0x4293], di */
L1c44:
    CYC(23);
    PUSH(0x1c47); f_1f6d();                                      /* 1c44 call 0x1f6d */
    CYC(47);
    { uint16_t a_ = RW(DS_, rng_state), b_ = CX; unsigned r_ = (unsigned)a_ + b_;
      WW(DS_, rng_state, (uint16_t)r_);
      CF = (r_ > 0xffff);
    }                                                            /* 1c47 add word ptr [0x4238], cx */
    PUSH(0x1c4e); f_1f84();                                      /* 1c4b call 0x1f84 */
    CYC(45);
    AX |= CX;                                                    /* 1c4e or ax, cx */
    AX &= 0x7f;                                                  /* 1c50 and ax, 0x7f */
    { uint16_t a_ = AX, b_ = 0x80; unsigned r_ = (unsigned)(a_ | b_);
      AX = (uint16_t)r_;
      CF = 0;
    }                                                            /* 1c53 or ax, 0x80 */
    WW(DS_, 0x1ea, AX);                                          /* 1c56 mov word ptr [0x1ea], ax */
    WW(DS_, 0x4291, 0x6);                                        /* 1c59 mov word ptr [0x4291], 6 */
L1c5f:
    CYC(23);
    PUSH(0x1c62); f_1f84();                                      /* 1c5f call 0x1f84 */
    CYC(76);
    AX &= 0x3f;                                                  /* 1c62 and ax, 0x3f */
    WW(DS_, 0x1ea, (uint16_t)(RW(DS_, 0x1ea) + AX));             /* 1c65 add word ptr [0x1ea], ax */
    SI = 0x1ea;                                                  /* 1c69 mov si, 0x1ea */
    DI = 0x407d;                                                 /* 1c6c mov di, 0x407d */
    WW(DS_, 0x1ec, 0x5);                                         /* 1c6f mov word ptr [0x1ec], 5 */
    PUSH(0x1c78); f_1ddb();                                      /* 1c75 call 0x1ddb */
    CYC(49);
    DI = RW(DS_, 0x4293);                                        /* 1c78 mov di, word ptr [0x4293] */
    AH = 0xf;                                                    /* 1c7c mov ah, 0xf */
    SI = 0x407c;                                                 /* 1c7e mov si, 0x407c */
    PUSH(0x1c84); text_fill();                                   /* 1c81 call 0x1d24 */
    CYC(27);
    SI = 0x4458;                                                 /* 1c84 mov si, 0x4458 */
    PUSH(0x1c8a); text_fill();                                   /* 1c87 call 0x1d24 */
    CYC(59);
    { uint16_t a_ = RW(DS_, 0x4293), b_ = 0x12; unsigned r_ = (unsigned)a_ + b_;
      WW(DS_, 0x4293, (uint16_t)r_);
      CF = (r_ > 0xffff);
    }                                                            /* 1c8a add word ptr [0x4293], 0x12 */
    { uint16_t a_ = RW(DS_, 0x4291), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WW(DS_, 0x4291, (uint16_t)r_);
      ZF = ((r_ & 0xffff) == 0);
    }                                                            /* 1c8f dec word ptr [0x4291] */
    if (!ZF) goto L1c5f;                                         /* 1c93 jne 0x1c5f */
    CYC(95);
    WW(DS_, 0x42b5, (uint16_t)(RW(DS_, 0x42b5) + 0xa0));         /* 1c95 add word ptr [0x42b5], 0xa0 */
    CX = RW(DS_, 0x42b5);                                        /* 1c9b mov cx, word ptr [0x42b5] */
    WW(DS_, 0x4293, CX);                                         /* 1c9f mov word ptr [0x4293], cx */
    { uint8_t a_ = RB(DS_, counter), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(DS_, counter, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1ca3 dec byte ptr [0x4295] */
    if (ZF) goto L1cab;                                          /* 1ca7 je 0x1cab */
    CYC(15);
    goto L1c44;                                                  /* 1ca9 jmp 0x1c44 */
L1cab:
    CYC(23);
    PUSH(0x1cae); wait_key();                                    /* 1cab call 0x13d2 */
    CYC(15);                                                     /* 1cae cmp ah, 1 */
    if (AH == 0x1) goto L1cd1;                                   /* 1cb1 je 0x1cd1 */
    CYC(15);                                                     /* 1cb3 cmp ah, 0x10 */
    if (AH != 0x10) goto L1cc0;                                  /* 1cb6 jne 0x1cc0 */
    CYC(29);
    WB(DS_, 0x5de4, 0x1);                                        /* 1cb8 mov byte ptr [0x5de4], 1 */
    goto L1ce8;                                                  /* 1cbd jmp 0x1ce8 */
L1cc0:
    CYC(15);                                                     /* 1cc0 cmp ah, 0x1f */
    if (AH != 0x1f) goto L1ccd;                                  /* 1cc3 jne 0x1ccd */
    CYC(28);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 1cc5 xor byte ptr [0x5cbc], 1 */
    CX = 0x900;                                                  /* 1cca mov cx, 0x900 */
L1ccd:
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 1ccd loop 0x1ccd */
    CYC(15);
    goto L1cab;                                                  /* 1ccf jmp 0x1cab */
L1cd1:
    CYC(36);                                                     /* 1cd1 cmp byte ptr cs:[0], 1 */
    if (RB(CS_, 0x0) != 0x1) goto L1cdf;                         /* 1cd7 jne 0x1cdf */
    CYC(23);
    PUSH(0x1cdc); hercules_init();                               /* 1cd9 call 0x618 */
    CYC(15);
    goto L1ce2;                                                  /* 1cdc jmp 0x1ce2 */
L1cdf:
    CYC(23);
    PUSH(0x1ce2); video_init();                                  /* 1cdf call 0x1cea */
L1ce2:
    CYC(23);
    PUSH(0x1ce5); speed_delay();                                 /* 1ce2 call 0x13c1 */
    CYC(23);
    PUSH(0x1ce8); screen_flip();                                 /* 1ce5 call 0x1385 */
L1ce8:
    CYC(32);
    ES_ = POP();                                                 /* 1ce8 pop es */
    SP += 2; return;                                             /* 1ce9 ret  */
}

/* 1cea video_init: choose mode 4 / 5 */
void video_init(void)
{
    FTRACE(0x1cea);
    CYC(52);
    PUSH(ES_);                                                   /* 1cea push es */
    AX = 0x40;                                                   /* 1ceb mov ax, 0x40 */
    ES_ = AX;                                                    /* 1cee mov es, ax */
    bios_sync(0x0487);
    BL = RB(ES_, 0x87);                                          /* 1cf0 mov bl, byte ptr es:[0x87] */
    BL |= BL;                                                    /* 1cf5 or bl, bl */
    if ((uint8_t)BL == 0) goto L1d1a;                            /* 1cf7 je 0x1d1a */
    CYC(15);                                                     /* 1cf9 test bl, 8 */
    if ((uint8_t)(BL & 0x8) != 0) goto L1d1a;                    /* 1cfc jne 0x1d1a */
    CYC(75);
    AX = 0x5;                                                    /* 1cfe mov ax, 5 */
    int10();                                                     /* 1d01 int 0x10 */
    CYC(4);
    DX = 0x3da;                                                  /* 1d03 mov dx, 0x3da */
L1d06:
    CYC(25);
    AL = port_in(DX);                                            /* 1d06 in al, dx */
                                                                 /* 1d07 test al, 8 */
    if ((uint8_t)(AL & 0x8) == 0) goto L1d06;                    /* 1d09 je 0x1d06 */
    CYC(61);
    DX = 0x3c0;                                                  /* 1d0b mov dx, 0x3c0 */
    AL = 0x2;                                                    /* 1d0e mov al, 2 */
    port_out(DX, AL);                                            /* 1d10 out dx, al */
    AL = 0x2c;                                                   /* 1d11 mov al, 0x2c */
    port_out(DX, AL);                                            /* 1d13 out dx, al */
    AL = 0x20;                                                   /* 1d14 mov al, 0x20 */
    port_out(DX, AL);                                            /* 1d16 out dx, al */
    goto L1d22;                                                  /* 1d17 jmp 0x1d22 */
L1d1a:
    CYC(75);
    AX = 0x4;                                                    /* 1d1a mov ax, 4 */
    int10();                                                     /* 1d1d int 0x10 */
    CYC(23);
    PUSH(0x1d22); cga_palette();                                 /* 1d1f call 0xa95 */
L1d22:
    CYC(32);
    ES_ = POP();                                                 /* 1d22 pop es */
    SP += 2; return;                                             /* 1d23 ret  */
}

/* 1d24 text_fill */
void text_fill(void)
{
    FTRACE(0x1d24);
    CYC(16);
    LODSB(DS_);                                                  /* 1d24 lodsb al, byte ptr [si] */
    CL = AL;                                                     /* 1d25 mov cl, al */
L1d27:
    CYC(42);
    LODSB(DS_);                                                  /* 1d27 lodsb al, byte ptr [si] */
    STOSW();                                                     /* 1d28 stosw word ptr es:[di], ax */
    CL--;                                                        /* 1d29 dec cl */
    if ((uint8_t)CL != 0) goto L1d27;                            /* 1d2b jne 0x1d27 */
    CYC(20);
    SP += 2; return;                                             /* 1d2d ret  */
}

/* 1ddb f_1ddb */
void f_1ddb(void)
{
    FTRACE(0x1ddb);
    CYC(40);
    PUSH(DX);                                                    /* 1ddb push dx */
    BP = 0;                                                      /* 1ddc xor bp, bp */
    AL = 0x20;                                                   /* 1dde mov al, 0x20 */
    CX = RW(DS_, 0x1ec);                                         /* 1de0 mov cx, word ptr [0x1ec] */
L1de4:
    CYC(32);
    WB(DS_, (uint16_t)(BP + DI), AL);                            /* 1de4 mov byte ptr ds:[bp + di], al */
    BP++;                                                        /* 1de7 inc bp */
    CX--;                                                        /* 1de8 dec cx */
    if ((uint16_t)CX != 0) goto L1de4;                           /* 1de9 jne 0x1de4 */
    CYC(46);
    BP--;                                                        /* 1deb dec bp */
    BX = 0xa;                                                    /* 1dec mov bx, 0xa */
    CX = RW(DS_, 0x1ec);                                         /* 1def mov cx, word ptr [0x1ec] */
    CX++;                                                        /* 1df3 inc cx */
    AX = RW(DS_, SI);                                            /* 1df4 mov ax, word ptr [si] */
L1df6:
    CYC(195);
    DX = 0;                                                      /* 1df6 xor dx, dx */
    { uint16_t d_ = BX; uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) div_error(0x1df8); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); }  /* 1df8 div bx */
    DL += 0x30;                                                  /* 1dfa add dl, 0x30 */
    WB(DS_, (uint16_t)(BP + DI), DL);                            /* 1dfd mov byte ptr ds:[bp + di], dl */
                                                                 /* 1e00 cmp ax, 0 */
    if (AX == 0x0) goto L1e09;                                   /* 1e03 je 0x1e09 */
    CYC(18);
    BP--;                                                        /* 1e05 dec bp */
    CX--;                                                        /* 1e06 dec cx */
    if ((uint16_t)CX != 0) goto L1df6;                           /* 1e07 jne 0x1df6 */
L1e09:
    CYC(32);
    DX = POP();                                                  /* 1e09 pop dx */
    SP += 2; return;                                             /* 1e0a ret  */
}

/* 1e0b f_1e0b */
void f_1e0b(void)
{
    FTRACE(0x1e0b);
    CYC(53);
    DI = screen_buf;                                             /* 1e0b mov di, 0x1f2 */
    AX = 0;                                                      /* 1e0e xor ax, ax */
    AL = DL;                                                     /* 1e10 mov al, dl */
    DI += AX;                                                    /* 1e12 add di, ax */
    AL = DH;                                                     /* 1e14 mov al, dh */
    AX <<= 1;                                                    /* 1e16 shl ax, 1 */
    AX <<= 1;                                                    /* 1e18 shl ax, 1 */
    AX <<= 1;                                                    /* 1e1a shl ax, 1 */
    AX <<= 1;                                                    /* 1e1c shl ax, 1 */
    DI += AX;                                                    /* 1e1e add di, ax */
    AX <<= 1;                                                    /* 1e20 shl ax, 1 */
    AX <<= 1;                                                    /* 1e22 shl ax, 1 */
    DI += AX;                                                    /* 1e24 add di, ax */
    CX = 0;                                                      /* 1e26 xor cx, cx */
    CL = BL;                                                     /* 1e28 mov cl, bl */
    SI = 0x50;                                                   /* 1e2a mov si, 0x50 */
    SI -= CX;                                                    /* 1e2d sub si, cx */
    AL = 0;                                                      /* 1e2f xor al, al */
L1e31:
    CYC(31);
    CL = BL;                                                     /* 1e31 mov cl, bl */
    rep_stosb();                                                 /* 1e33 rep stosb byte ptr es:[di], al */
    DI += SI;                                                    /* 1e35 add di, si */
    BH--;                                                        /* 1e37 dec bh */
    if ((uint8_t)BH != 0) goto L1e31;                            /* 1e39 jne 0x1e31 */
    CYC(20);
    SP += 2; return;                                             /* 1e3b ret  */
}

/* 1e3c f_1e3c */
void f_1e3c(void)
{
    FTRACE(0x1e3c);
    CYC(46);
    DX = RW(ES_, 0x4291);                                        /* 1e3c mov dx, word ptr es:[0x4291] */
    AL = RB(DS_, BP);                                            /* 1e41 mov al, byte ptr ds:[bp] */
    WB(ES_, 0x4296, AL);                                         /* 1e45 mov byte ptr es:[0x4296], al */
L1e49:
    CYC(35);
    BP++;                                                        /* 1e49 inc bp */
    BH = 0;                                                      /* 1e4a xor bh, bh */
    BL = RB(DS_, BP);                                            /* 1e4c mov bl, byte ptr ds:[bp] */
                                                                 /* 1e50 cmp bl, 0x7a */
    if ((int8_t)BL > (int8_t)0x7a) goto L1e6a;                   /* 1e53 jg 0x1e6a */
    CYC(15);                                                     /* 1e55 cmp bl, 0x5a */
    if ((int8_t)BL <= (int8_t)0x5a) goto L1e5d;                  /* 1e58 jle 0x1e5d */
    CYC(3);
    BL -= 0x20;                                                  /* 1e5a sub bl, 0x20 */
L1e5d:
    CYC(15);
    { uint8_t a_ = BL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;
      BL = (uint8_t)r_;
      SF = ((r_ >> 7) & 1);
      OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1;
    }                                                            /* 1e5d sub bl, 0x20 */
    if (SF != OF) goto L1e6a;                                    /* 1e60 jl 0x1e6a */
    CYC(15);                                                     /* 1e62 cmp bl, 0x5a */
    if ((int8_t)BL > (int8_t)0x5a) goto L1e6a;                   /* 1e65 jg 0x1e6a */
    CYC(15);
    goto L1e6c;                                                  /* 1e67 jmp 0x1e6c */
L1e6a:
    CYC(3);
    BL = 0;                                                      /* 1e6a xor bl, bl */
L1e6c:
    CYC(102);
    CL = 0x4;                                                    /* 1e6c mov cl, 4 */
    BX <<= CL;                                                   /* 1e6e shl bx, cl */
    SI = 0x7c6c;                                                 /* 1e70 mov si, 0x7c6c */
    SI += BX;                                                    /* 1e73 add si, bx */
    AX = RW(ES_, 0x4293);                                        /* 1e75 mov ax, word ptr es:[0x4293] */
    CL = 0x4;                                                    /* 1e79 mov cl, 4 */
    AX <<= CL;                                                   /* 1e7b shl ax, cl */
    DI = AX;                                                     /* 1e7d mov di, ax */
    AX <<= 1;                                                    /* 1e7f shl ax, 1 */
    AX <<= 1;                                                    /* 1e81 shl ax, 1 */
    DI += AX;                                                    /* 1e83 add di, ax */
    DI += DX;                                                    /* 1e85 add di, dx */
    DI += 0x1f2;                                                 /* 1e87 add di, 0x1f2 */
    CX = 0x8;                                                    /* 1e8b mov cx, 8 */
L1e8e:
    CYC(104);
    LODSW(DS_);                                                  /* 1e8e lodsw ax, word ptr [si] */
    BX = AX;                                                     /* 1e8f mov bx, ax */
    BX = (uint16_t)~BX;                                          /* 1e91 not bx */
    AX &= RW(DS_, 0x5cd0);                                       /* 1e93 and ax, word ptr [0x5cd0] */
    VGA_TEXT_SAVE();
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) & BX));                   /* 1e97 and word ptr es:[di], bx */
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) | AX));
    VGA_TEXT();                                                  /* 1e9a or word ptr es:[di], ax */
    DI += 0x50;                                                  /* 1e9d add di, 0x50 */
    if (--CX) goto L1e8e;                                        /* 1ea0 loop 0x1e8e */
    CYC(35);
    { uint8_t a_ = RB(ES_, 0x4296), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(ES_, 0x4296, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1ea2 dec byte ptr es:[0x4296] */
    if (ZF) goto L1eae;                                          /* 1ea7 je 0x1eae */
    CYC(18);
    DX += 0x2;                                                   /* 1ea9 add dx, 2 */
    goto L1e49;                                                  /* 1eac jmp 0x1e49 */
L1eae:
    CYC(23);
    BP++;                                                        /* 1eae inc bp */
    SP += 2; return;                                             /* 1eaf ret  */
}

/* 1eb0 f_1eb0 */
void f_1eb0(void)
{
    FTRACE(0x1eb0);
    CYC(46);
    DX = RW(ES_, 0x4291);                                        /* 1eb0 mov dx, word ptr es:[0x4291] */
    AL = RB(DS_, BP);                                            /* 1eb5 mov al, byte ptr ds:[bp] */
    WB(ES_, 0x4296, AL);                                         /* 1eb9 mov byte ptr es:[0x4296], al */
L1ebd:
    CYC(35);
    BP++;                                                        /* 1ebd inc bp */
    BH = 0;                                                      /* 1ebe xor bh, bh */
    BL = RB(DS_, BP);                                            /* 1ec0 mov bl, byte ptr ds:[bp] */
                                                                 /* 1ec4 cmp bl, 0x7a */
    if ((int8_t)BL > (int8_t)0x7a) goto L1ede;                   /* 1ec7 jg 0x1ede */
    CYC(15);                                                     /* 1ec9 cmp bl, 0x5a */
    if ((int8_t)BL <= (int8_t)0x5a) goto L1ed1;                  /* 1ecc jle 0x1ed1 */
    CYC(3);
    BL -= 0x20;                                                  /* 1ece sub bl, 0x20 */
L1ed1:
    CYC(15);
    { uint8_t a_ = BL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;
      BL = (uint8_t)r_;
      SF = ((r_ >> 7) & 1);
      OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1;
    }                                                            /* 1ed1 sub bl, 0x20 */
    if (SF != OF) goto L1ede;                                    /* 1ed4 jl 0x1ede */
    CYC(15);                                                     /* 1ed6 cmp bl, 0x5a */
    if ((int8_t)BL > (int8_t)0x5a) goto L1ede;                   /* 1ed9 jg 0x1ede */
    CYC(15);
    goto L1ee0;                                                  /* 1edb jmp 0x1ee0 */
L1ede:
    CYC(3);
    BL = 0;                                                      /* 1ede xor bl, bl */
L1ee0:
    CYC(15);
    BL |= BL;                                                    /* 1ee0 or bl, bl */
    if ((uint8_t)BL == 0) goto L1eea;                            /* 1ee2 je 0x1eea */
    CYC(27);
    SI = 0x4570;                                                 /* 1ee4 mov si, 0x4570 */
    PUSH(0x1eea); sound_tone();                                  /* 1ee7 call 0xab4 */
L1eea:
    CYC(102);
    CL = 0x4;                                                    /* 1eea mov cl, 4 */
    BX <<= CL;                                                   /* 1eec shl bx, cl */
    SI = 0x7c6c;                                                 /* 1eee mov si, 0x7c6c */
    SI += BX;                                                    /* 1ef1 add si, bx */
    AX = RW(ES_, 0x4293);                                        /* 1ef3 mov ax, word ptr es:[0x4293] */
    CL = 0x4;                                                    /* 1ef7 mov cl, 4 */
    AX <<= CL;                                                   /* 1ef9 shl ax, cl */
    DI = AX;                                                     /* 1efb mov di, ax */
    AX <<= 1;                                                    /* 1efd shl ax, 1 */
    AX <<= 1;                                                    /* 1eff shl ax, 1 */
    DI += AX;                                                    /* 1f01 add di, ax */
    DI += DX;                                                    /* 1f03 add di, dx */
    DI += 0x1f2;                                                 /* 1f05 add di, 0x1f2 */
    CX = 0x8;                                                    /* 1f09 mov cx, 8 */
L1f0c:
    CYC(60);
    LODSW(DS_);                                                  /* 1f0c lodsw ax, word ptr [si] */
    WW(ES_, DI, (uint16_t)(RW(ES_, DI) ^ AX));                   /* 1f0d xor word ptr es:[di], ax */
    DI += 0x50;                                                  /* 1f10 add di, 0x50 */
    if (--CX) goto L1f0c;                                        /* 1f13 loop 0x1f0c */
    CYC(53);
    PUSH(BP);                                                    /* 1f15 push bp */
    PUSH(DX);                                                    /* 1f16 push dx */
    PUSH(0x1f1a); speed_delay();                                 /* 1f17 call 0x13c1 */
    CYC(23);
    PUSH(0x1f1d); screen_flip();                                 /* 1f1a call 0x1385 */
    CYC(36);                                                     /* 1f1d cmp byte ptr [8], 0 */
    if (RB(DS_, 0x8) == 0x0) goto L1f2c;                         /* 1f22 je 0x1f2c */
    CYC(23);
    PUSH(0x1f27); joy_buttons();                                 /* 1f24 call 0x26b */
    CYC(15);                                                     /* 1f27 cmp ah, 0 */
    if (AH != 0x0) goto L1f2f;                                   /* 1f2a jne 0x1f2f */
L1f2c:
    CYC(23);
    PUSH(0x1f2f); wait_key();                                    /* 1f2c call 0x13d2 */
L1f2f:
    CYC(15);                                                     /* 1f2f cmp ah, 0x1f */
    if (AH != 0x1f) goto L1f3c;                                  /* 1f32 jne 0x1f3c */
    CYC(39);
    WB(DS_, 0x5cbc, (uint8_t)(RB(DS_, 0x5cbc) ^ 0x1));           /* 1f34 xor byte ptr [0x5cbc], 1 */
    goto L1f57;                                                  /* 1f39 jmp 0x1f57 */
L1f3c:
    CYC(15);                                                     /* 1f3c cmp ah, 0x10 */
    if (AH != 0x10) goto L1f49;                                  /* 1f3f jne 0x1f49 */
    CYC(58);
    DX = POP();                                                  /* 1f41 pop dx */
    BP = POP();                                                  /* 1f42 pop bp */
    WB(DS_, 0x5de4, 0x1);                                        /* 1f43 mov byte ptr [0x5de4], 1 */
    SP += 2; return;                                             /* 1f48 ret  */
L1f49:
    CYC(15);                                                     /* 1f49 cmp ah, 0xff */
    if (AH == 0xff) goto L1f57;                                  /* 1f4c je 0x1f57 */
    CYC(62);
    DX = POP();                                                  /* 1f4e pop dx */
    BP = POP();                                                  /* 1f4f pop bp */
    WW(DS_, 0x42b5, 0x1);                                        /* 1f50 mov word ptr [0x42b5], 1 */
    SP += 2; return;                                             /* 1f56 ret  */
L1f57:
    CYC(4);
    CX = 0x3f80;                                                 /* 1f57 mov cx, 0x3f80 */
    CYC(17);
    delay_loop(CX); CX = 0;                                      /* 1f5a loop 0x1f5a */
    CYC(59);
    DX = POP();                                                  /* 1f5c pop dx */
    BP = POP();                                                  /* 1f5d pop bp */
    { uint8_t a_ = RB(ES_, 0x4296), b_ = 1; unsigned r_ = (unsigned)a_ - 1;
      WB(ES_, 0x4296, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 1f5e dec byte ptr es:[0x4296] */
    if (ZF) goto L1f6b;                                          /* 1f63 je 0x1f6b */
    CYC(18);
    DX += 0x2;                                                   /* 1f65 add dx, 2 */
    goto L1ebd;                                                  /* 1f68 jmp 0x1ebd */
L1f6b:
    CYC(23);
    BP++;                                                        /* 1f6b inc bp */
    SP += 2; return;                                             /* 1f6c ret  */
}

/* 1f6d f_1f6d */
void f_1f6d(void)
{
    FTRACE(0x1f6d);
    CYC(74);
    AH = 0;                                                      /* 1f6d xor ah, ah */
    int1a();                                                     /* 1f6f int 0x1a */
    CYC(61);
    { uint16_t a_ = DX, b_ = 0x9428; unsigned r_ = (unsigned)a_ + b_;
      DX = (uint16_t)r_;
      CF = (r_ > 0xffff);
    }                                                            /* 1f71 add dx, 0x9428 */
    CL = 0x3;                                                    /* 1f75 mov cl, 3 */
    { uint16_t v_ = DX; unsigned n_ = (CL) % 17;
      while (n_--) { int c_ = v_ & 1; v_ = (uint16_t)((v_ >> 1) | (CF << 15)); CF = c_; }
      DX = (uint16_t)v_;
    }                                                            /* 1f77 rcr dx, cl */
    DX += 0xf123;                                                /* 1f79 add dx, 0xf123 */
    CX = DX;                                                     /* 1f7d mov cx, dx */
    CX &= 0x3ff;                                                 /* 1f7f and cx, 0x3ff */
    SP += 2; return;                                             /* 1f83 ret  */
}

/* 1f84 f_1f84 */
void f_1f84(void)
{
    FTRACE(0x1f84);
    CYC(99);
    DX = RW(DS_, rng_state);                                     /* 1f84 mov dx, word ptr [0x4238] */
    { uint16_t a_ = DX, b_ = 0x9428; unsigned r_ = (unsigned)a_ + b_ + CF;
      DX = (uint16_t)r_;
      CF = (r_ > 0xffff);
    }                                                            /* 1f88 adc dx, 0x9428 */
    CL = 0x3;                                                    /* 1f8c mov cl, 3 */
    { uint16_t v_ = DX; unsigned n_ = (CL) % 17;
      while (n_--) { int c_ = v_ & 1; v_ = (uint16_t)((v_ >> 1) | (CF << 15)); CF = c_; }
      DX = (uint16_t)v_;
    }                                                            /* 1f8e rcr dx, cl */
    DX += 0x1357;                                                /* 1f90 add dx, 0x1357 */
    AX = DX;                                                     /* 1f94 mov ax, dx */
    AX &= 0x7ff;                                                 /* 1f96 and ax, 0x7ff */
    AL = AH;                                                     /* 1f99 mov al, ah */
    AX = (uint16_t)(int16_t)(int8_t)AL;                          /* 1f9b cwde  */
    WW(DS_, rng_state, DX);                                      /* 1f9c mov word ptr [0x4238], dx */
    { uint8_t a_ = DL; unsigned n_ = 1;
      if (n_) { unsigned r_ = (unsigned)a_ << n_;
        DL = (uint8_t)r_;
        CF = n_ <= 8 ? (a_ >> (8 - n_)) & 1 : 0;
      }
    }                                                            /* 1fa0 shl dl, 1 */
    if (!CF) goto L1fa6;                                         /* 1fa2 jae 0x1fa6 */
    CYC(3);
    AX = (uint16_t)(0u - AX);                                    /* 1fa4 neg ax */
L1fa6:
    CYC(20);
    SP += 2; return;                                             /* 1fa6 ret  */
}

/* 1fa7 f_1fa7 */
void f_1fa7(void)
{
    FTRACE(0x1fa7);
    CYC(44);
    DX = 0x40a1;                                                 /* 1fa7 mov dx, 0x40a1 */
    BP = 0x415f;                                                 /* 1faa mov bp, 0x415f */
    WW(DS_, 0x45b0, 0x0);                                        /* 1fad mov word ptr [0x45b0], 0 */
    WW(DS_, 0x4293, 0x14);                                       /* 1fb3 mov word ptr [0x4293], 0x14 */
L1fb9:
    CYC(34);
    SI = BP;                                                     /* 1fb9 mov si, bp */
    CX = 0xa;                                                    /* 1fbb mov cx, 0xa */
    AH = 0;                                                      /* 1fbe xor ah, ah */
    WW(DS_, 0x4293, (uint16_t)(RW(DS_, 0x4293) - 1));            /* 1fc0 dec word ptr [0x4293] */
L1fc4:
    CYC(27);
    LODSB(DS_);                                                  /* 1fc4 lodsb al, byte ptr [si] */
    AL |= AH;                                                    /* 1fc5 or al, ah */
    if ((uint8_t)AL == 0) goto L1fcf;                            /* 1fc7 je 0x1fcf */
    CYC(15);
    CX--;                                                        /* 1fc9 dec cx */
    if ((uint16_t)CX != 0) goto L1fc4;                           /* 1fca jne 0x1fc4 */
    CYC(15);
    goto L1fed;                                                  /* 1fcc jmp 0x1fed */
L1fcf:
    CYC(18);
    BP -= 0xa;                                                   /* 1fcf sub bp, 0xa */
                                                                 /* 1fd2 cmp bp, dx */
    if ((int16_t)BP >= (int16_t)DX) goto L1fb9;                  /* 1fd4 jge 0x1fb9 */
    CYC(15);                                                     /* 1fd6 cmp dx, 0x40a1 */
    if (DX != 0x40a1) goto L1fdf;                                /* 1fda jne 0x1fdf */
    CYC(15);
    goto L2041;                                                  /* 1fdc jmp 0x2041 */
L1fdf:
    CYC(38);
    CX = DX;                                                     /* 1fdf mov cx, dx */
    DI = 0x40a1;                                                 /* 1fe1 mov di, 0x40a1 */
    CX -= DI;                                                    /* 1fe4 sub cx, di */
    AX = 0;                                                      /* 1fe6 xor ax, ax */
    rep_stosw();                                                 /* 1fe8 rep stosw word ptr es:[di], ax */
    goto L2041;                                                  /* 1fea jmp 0x2041 */
L1fed:
    CYC(117);
    CX = RW(DS_, 0x4293);                                        /* 1fed mov cx, word ptr [0x4293] */
    BX = RW(DS_, 0x45b0);                                        /* 1ff1 mov bx, word ptr [0x45b0] */
    BX <<= 1;                                                    /* 1ff5 shl bx, 1 */
    WW(DS_, (uint16_t)(BX + 0x45b2), CX);                        /* 1ff7 mov word ptr [bx + 0x45b2], cx */
    WW(DS_, 0x45b0, (uint16_t)(RW(DS_, 0x45b0) + 1));            /* 1ffb inc word ptr [0x45b0] */
    WW(DS_, 0x4097, (uint16_t)(RW(DS_, 0x4097) + 1));            /* 1fff inc word ptr [0x4097] */
                                                                 /* 2003 cmp bp, dx */
    if (BP != DX) goto L2022;                                    /* 2005 jne 0x2022 */
    CYC(39);
    AX = 0;                                                      /* 2007 xor ax, ax */
    DI = BP;                                                     /* 2009 mov di, bp */
    CX = 0x5;                                                    /* 200b mov cx, 5 */
    rep_stosw();                                                 /* 200e rep stosw word ptr es:[di], ax */
    DX = 0x40a1;                                                 /* 2010 mov dx, 0x40a1 */
                                                                 /* 2013 cmp dx, bp */
    if (DX == BP) goto L2041;                                    /* 2015 je 0x2041 */
    CYC(35);
    DI = DX;                                                     /* 2017 mov di, dx */
    CX = BP;                                                     /* 2019 mov cx, bp */
    CX -= DX;                                                    /* 201b sub cx, dx */
    rep_stosw();                                                 /* 201d rep stosw word ptr es:[di], ax */
    goto L2041;                                                  /* 201f jmp 0x2041 */
L2022:
    CYC(8);
    BX = BP;                                                     /* 2022 mov bx, bp */
    AX = BP;                                                     /* 2024 mov ax, bp */
L2026:
    CYC(39);
    AX -= 0xa;                                                   /* 2026 sub ax, 0xa */
    SI = AX;                                                     /* 2029 mov si, ax */
    DI = BX;                                                     /* 202b mov di, bx */
    CX = 0x5;                                                    /* 202d mov cx, 5 */
    rep_movsw(DS_);                                              /* 2030 rep movsw word ptr es:[di], word ptr [si] */
                                                                 /* 2032 cmp ax, dx */
    if ((int16_t)AX <= (int16_t)DX) goto L203b;                  /* 2034 jle 0x203b */
    CYC(18);
    BX -= 0xa;                                                   /* 2036 sub bx, 0xa */
    goto L2026;                                                  /* 2039 jmp 0x2026 */
L203b:
    CYC(18);
    DX += 0xa;                                                   /* 203b add dx, 0xa */
    goto L1fb9;                                                  /* 203e jmp 0x1fb9 */
L2041:
    CYC(20);
    SP += 2; return;                                             /* 2041 ret  */
}

/* 2042 f_2042 */
void f_2042(void)
{
    FTRACE(0x2042);
    CYC(36);                                                     /* 2042 cmp byte ptr [0x4231], 0 */
    if (RB(DS_, 0x4231) != 0x0) goto L204a;                      /* 2047 jne 0x204a */
    CYC(20);
    SP += 2; return;                                             /* 2049 ret  */
L204a:
    CYC(259);
    SI = RW(DS_, 0x4255);                                        /* 204a mov si, word ptr [0x4255] */
    DI = 0x40a1;                                                 /* 204e mov di, 0x40a1 */
    AX = 0;                                                      /* 2051 xor ax, ax */
    AL = RB(DS_, 0x4231);                                        /* 2053 mov al, byte ptr [0x4231] */
    AL--;                                                        /* 2056 dec al */
    DI += AX;                                                    /* 2058 add di, ax */
    AL = RB(DS_, 0x4232);                                        /* 205a mov al, byte ptr [0x4232] */
    BX = 0xa;                                                    /* 205d mov bx, 0xa */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 2060 mul bx */
    DI += AX;                                                    /* 2062 add di, ax */
    BX = DI;                                                     /* 2064 mov bx, di */
    DH = 0;                                                      /* 2066 xor dh, dh */
    DL = RB(DS_, SI);                                            /* 2068 mov dl, byte ptr [si] */
    WW(DS_, 0x1ea, DX);                                          /* 206a mov word ptr [0x1ea], dx */
    DH = RB(DS_, (uint16_t)(SI + 0x1));                          /* 206e mov dh, byte ptr [si + 1] */
    SI += 0x2;                                                   /* 2071 add si, 2 */
    BP = SI;                                                     /* 2074 mov bp, si */
L2076:
    CYC(4);
    CL = DH;                                                     /* 2076 mov cl, dh */
L2078:
    CYC(36);                                                     /* 2078 cmp byte ptr es:[di], 0 */
    if (RB(ES_, DI) == 0x0) goto L2086;                          /* 207c je 0x2086 */
    CYC(36);                                                     /* 207e cmp byte ptr [si], 0 */
    if (RB(DS_, SI) == 0x0) goto L2086;                          /* 2081 je 0x2086 */
    CYC(15);
    goto L209f;                                                  /* 2083 jmp 0x209f */
L2086:
    CYC(31);
    SI += RW(DS_, 0x1ea);                                        /* 2086 add si, word ptr [0x1ea] */
    DI += 0xa;                                                   /* 208a add di, 0xa */
    CL--;                                                        /* 208d dec cl */
    if ((uint8_t)CL != 0) goto L2078;                            /* 208f jne 0x2078 */
    CYC(29);
    BX++;                                                        /* 2091 inc bx */
    BP++;                                                        /* 2092 inc bp */
    SI = BP;                                                     /* 2093 mov si, bp */
    DI = BX;                                                     /* 2095 mov di, bx */
    DL--;                                                        /* 2097 dec dl */
    if ((uint8_t)DL != 0) goto L2076;                            /* 2099 jne 0x2076 */
    CYC(23);
    WB(DS_, 0x4231, (uint8_t)(RB(DS_, 0x4231) - 1));             /* 209b dec byte ptr [0x4231] */
L209f:
    CYC(20);
    SP += 2; return;                                             /* 209f ret  */
}

/* 20a0 f_20a0 */
void f_20a0(void)
{
    FTRACE(0x20a0);
    CYC(54);
    DI = screen_buf;                                             /* 20a0 mov di, 0x1f2 */
    CX = 0;                                                      /* 20a3 xor cx, cx */
    CL = DL;                                                     /* 20a5 mov cl, dl */
    DI += CX;                                                    /* 20a7 add di, cx */
    CL = DH;                                                     /* 20a9 mov cl, dh */
    CX <<= 1;                                                    /* 20ab shl cx, 1 */
    CX <<= 1;                                                    /* 20ad shl cx, 1 */
    CX <<= 1;                                                    /* 20af shl cx, 1 */
    CX <<= 1;                                                    /* 20b1 shl cx, 1 */
    DI += CX;                                                    /* 20b3 add di, cx */
    CX <<= 1;                                                    /* 20b5 shl cx, 1 */
    CX <<= 1;                                                    /* 20b7 shl cx, 1 */
    DI += CX;                                                    /* 20b9 add di, cx */
    CH = AH;                                                     /* 20bb mov ch, ah */
    WB(DS_, 0x4254, AL);                                         /* 20bd mov byte ptr [0x4254], al */
L20c0:
    CYC(32);
    PUSH(DI);                                                    /* 20c0 push di */
    CL = RB(DS_, 0x4254);                                        /* 20c1 mov cl, byte ptr [0x4254] */
    BX = 0;                                                      /* 20c5 xor bx, bx */
L20c7:
    CYC(68);
    PUSH(CX);                                                    /* 20c7 push cx */
    PUSH(DI);                                                    /* 20c8 push di */
    BL = RB(DS_, BP);                                            /* 20c9 mov bl, byte ptr ds:[bp] */
    BX <<= 1;                                                    /* 20cd shl bx, 1 */
    SI = RW(DS_, (uint16_t)(BX + tile_table));                   /* 20cf mov si, word ptr [bx + 0xcf] */
    CH = 0x8;                                                    /* 20d3 mov ch, 8 */
L20d5:
    CYC(49);
    LODSW(DS_);                                                  /* 20d5 lodsw ax, word ptr [si] */
    STOSW();                                                     /* 20d6 stosw word ptr es:[di], ax */
    DI += 0x4e;                                                  /* 20d7 add di, 0x4e */
    CH--;                                                        /* 20da dec ch */
    if ((uint8_t)CH != 0) goto L20d5;                            /* 20dc jne 0x20d5 */
    CYC(45);
    DI = POP();                                                  /* 20de pop di */
    DI += 0x2;                                                   /* 20df add di, 2 */
    CX = POP();                                                  /* 20e2 pop cx */
    BP++;                                                        /* 20e3 inc bp */
    CL--;                                                        /* 20e4 dec cl */
    if ((uint8_t)CL != 0) goto L20c7;                            /* 20e6 jne 0x20c7 */
    CYC(30);
    DI = POP();                                                  /* 20e8 pop di */
    DI += 0x280;                                                 /* 20e9 add di, 0x280 */
    CH--;                                                        /* 20ed dec ch */
    if ((uint8_t)CH == 0) goto L20f3;                            /* 20ef je 0x20f3 */
    CYC(15);
    goto L20c0;                                                  /* 20f1 jmp 0x20c0 */
L20f3:
    CYC(20);
    SP += 2; return;                                             /* 20f3 ret  */
}

/* 20f4 draw_piece: draw/erase the falling piece (8x8 cells) */
void draw_piece(void)
{
    FTRACE(0x20f4);
    CYC(43);
    CX = 0;                                                      /* 20f4 xor cx, cx */
    WW(DS_, 0x42b5, DI);                                         /* 20f6 mov word ptr [0x42b5], di */
    CH = AH;                                                     /* 20fa mov ch, ah */
    WB(DS_, 0x4254, AL);                                         /* 20fc mov byte ptr [0x4254], al */
    DX = DI;                                                     /* 20ff mov dx, di */
L2101:
    CYC(21);
    DI = DX;                                                     /* 2101 mov di, dx */
    CL = RB(DS_, 0x4254);                                        /* 2103 mov cl, byte ptr [0x4254] */
    BX = 0;                                                      /* 2107 xor bx, bx */
L2109:
    CYC(59);
    PUSH(CX);                                                    /* 2109 push cx */
    PUSH(DI);                                                    /* 210a push di */
    BL = RB(DS_, BP);                                            /* 210b mov bl, byte ptr ds:[bp] */
    BL |= BL;                                                    /* 210f or bl, bl */
    if ((uint8_t)BL == 0) goto L212c;                            /* 2111 je 0x212c */
    CYC(62);
    BX <<= 1;                                                    /* 2113 shl bx, 1 */
    SI = RW(DS_, tile_flip);                                     /* 2115 mov si, word ptr [0xef] */
    SI <<= 1;                                                    /* 2119 shl si, 1 */
    SI = RW(DS_, (uint16_t)(SI + tile_sets));                    /* 211b mov si, word ptr [si + 0xf2] */
    SI = RW(DS_, (uint16_t)(BX + SI));                           /* 211f mov si, word ptr [bx + si] */
    CH = 0x8;                                                    /* 2121 mov ch, 8 */
L2123:
    CYC(49);
    LODSW(DS_);                                                  /* 2123 lodsw ax, word ptr [si] */
    STOSW();                                                     /* 2124 stosw word ptr es:[di], ax */
    DI += 0x4e;                                                  /* 2125 add di, 0x4e */
    CH--;                                                        /* 2128 dec ch */
    if ((uint8_t)CH != 0) goto L2123;                            /* 212a jne 0x2123 */
L212c:
    CYC(45);
    DI = POP();                                                  /* 212c pop di */
    DI += 0x2;                                                   /* 212d add di, 2 */
    CX = POP();                                                  /* 2130 pop cx */
    BP++;                                                        /* 2131 inc bp */
    CL--;                                                        /* 2132 dec cl */
    if ((uint8_t)CL != 0) goto L2109;                            /* 2134 jne 0x2109 */
    CYC(18);
    DX += 0x280;                                                 /* 2136 add dx, 0x280 */
    CH--;                                                        /* 213a dec ch */
    if ((uint8_t)CH == 0) goto L2140;                            /* 213c je 0x2140 */
    CYC(15);
    goto L2101;                                                  /* 213e jmp 0x2101 */
L2140:
    CYC(44);
    WW(DS_, tile_flip, (uint16_t)(RW(DS_, tile_flip) ^ 0x1));    /* 2140 xor word ptr [0xef], 1 */
    SP += 2; return;                                             /* 2146 ret  */
}

/* 2147 lock_piece */
void lock_piece(void)
{
    FTRACE(0x2147);
    CYC(74);
    SI = RW(DS_, 0x4255);                                        /* 2147 mov si, word ptr [0x4255] */
    CH = 0;                                                      /* 214b xor ch, ch */
    CL = RB(DS_, 0x4231);                                        /* 214d mov cl, byte ptr [0x4231] */
    DI = 0x40a1;                                                 /* 2151 mov di, 0x40a1 */
    DI += CX;                                                    /* 2154 add di, cx */
    AH = 0;                                                      /* 2156 xor ah, ah */
    AL = RB(DS_, 0x4232);                                        /* 2158 mov al, byte ptr [0x4232] */
                                                                 /* 215b cmp al, 0x13 */
    if (AL != 0x13) goto L2167;                                  /* 215d jne 0x2167 */
    CYC(36);                                                     /* 215f cmp byte ptr [si + 1], 1 */
    if (RB(DS_, (uint16_t)(SI + 0x1)) == 0x1) goto L2167;        /* 2163 je 0x2167 */
    CYC(3);
    AL--;                                                        /* 2165 dec al */
L2167:
    CYC(254);
    BX = 0xa;                                                    /* 2167 mov bx, 0xa */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 216a mul bx */
    DI += AX;                                                    /* 216c add di, ax */
    LODSB(DS_);                                                  /* 216e lodsb al, byte ptr [si] */
    DH = AL;                                                     /* 216f mov dh, al */
    LODSB(DS_);                                                  /* 2171 lodsb al, byte ptr [si] */
    DL = AL;                                                     /* 2172 mov dl, al */
    CL = DH;                                                     /* 2174 mov cl, dh */
    WW(DS_, 0x1ea, 0xa);                                         /* 2176 mov word ptr [0x1ea], 0xa */
    WW(DS_, 0x1ea, (uint16_t)(RW(DS_, 0x1ea) - CX));             /* 217c sub word ptr [0x1ea], cx */
                                                                 /* 2180 cmp byte ptr [0x4232], 0 */
    if (RB(DS_, 0x4232) != 0x0) goto L218a;                      /* 2185 jne 0x218a */
    CYC(15);
    goto L21a8;                                                  /* 2187 jmp 0x21a8 */
L218a:
    CYC(4);
    CL = DH;                                                     /* 218a mov cl, dh */
L218c:
    CYC(36);                                                     /* 218c cmp byte ptr es:[di], 0 */
    if (RB(ES_, DI) != 0x0) goto L2197;                          /* 2190 jne 0x2197 */
    CYC(28);
    AL = RB(DS_, SI);                                            /* 2192 mov al, byte ptr [si] */
    WB(ES_, DI, AL);                                             /* 2194 mov byte ptr es:[di], al */
L2197:
    CYC(21);
    SI++;                                                        /* 2197 inc si */
    DI++;                                                        /* 2198 inc di */
    CL--;                                                        /* 2199 dec cl */
    if ((uint8_t)CL != 0) goto L218c;                            /* 219b jne 0x218c */
    CYC(28);
    DI += RW(DS_, 0x1ea);                                        /* 219d add di, word ptr [0x1ea] */
    DL--;                                                        /* 21a1 dec dl */
    if ((uint8_t)DL != 0) goto L218a;                            /* 21a3 jne 0x218a */
    CYC(15);
    goto L21cb;                                                  /* 21a5 jmp 0x21cb */
L21a8:
    CYC(4);
    CL = DH;                                                     /* 21a8 mov cl, dh */
L21aa:
    CYC(36);                                                     /* 21aa cmp byte ptr es:[di], 0 */
    if (RB(ES_, DI) == 0x0) goto L21b8;                          /* 21ae je 0x21b8 */
    CYC(36);                                                     /* 21b0 cmp byte ptr [si], 0 */
    if (RB(DS_, SI) != 0x0) goto L21b8;                          /* 21b3 jne 0x21b8 */
    CYC(15);
    goto L21bd;                                                  /* 21b5 jmp 0x21bd */
L21b8:
    CYC(28);
    AL = RB(DS_, SI);                                            /* 21b8 mov al, byte ptr [si] */
    WB(ES_, DI, AL);                                             /* 21ba mov byte ptr es:[di], al */
L21bd:
    CYC(21);
    SI++;                                                        /* 21bd inc si */
    DI++;                                                        /* 21be inc di */
    CL--;                                                        /* 21bf dec cl */
    if ((uint8_t)CL != 0) goto L21aa;                            /* 21c1 jne 0x21aa */
    CYC(28);
    DI += RW(DS_, 0x1ea);                                        /* 21c3 add di, word ptr [0x1ea] */
    DL--;                                                        /* 21c7 dec dl */
    if ((uint8_t)DL != 0) goto L21a8;                            /* 21c9 jne 0x21a8 */
L21cb:
    CYC(20);
    SP += 2; return;                                             /* 21cb ret  */
}

/* 21cc f_21cc */
void f_21cc(void)
{
    FTRACE(0x21cc);
    CYC(60);
    SI = RW(DS_, 0x4255);                                        /* 21cc mov si, word ptr [0x4255] */
    AL = RB(DS_, SI);                                            /* 21d0 mov al, byte ptr [si] */
    AL += RB(DS_, 0x4231);                                       /* 21d2 add al, byte ptr [0x4231] */
                                                                 /* 21d6 cmp al, 9 */
    if ((int8_t)AL <= (int8_t)0x9) goto L21db;                   /* 21d8 jle 0x21db */
    CYC(20);
    SP += 2; return;                                             /* 21da ret  */
L21db:
    CYC(254);
    DI = 0x40a1;                                                 /* 21db mov di, 0x40a1 */
    AX = 0;                                                      /* 21de xor ax, ax */
    AL = RB(DS_, 0x4232);                                        /* 21e0 mov al, byte ptr [0x4232] */
    BX = 0xa;                                                    /* 21e3 mov bx, 0xa */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 21e6 mul bx */
    DI += AX;                                                    /* 21e8 add di, ax */
    DX = 0;                                                      /* 21ea xor dx, dx */
    DL = RB(DS_, 0x4231);                                        /* 21ec mov dl, byte ptr [0x4231] */
    DI += DX;                                                    /* 21f0 add di, dx */
    DL = RB(DS_, SI);                                            /* 21f2 mov dl, byte ptr [si] */
    DI += DX;                                                    /* 21f4 add di, dx */
    WW(DS_, 0x1ea, DX);                                          /* 21f6 mov word ptr [0x1ea], dx */
    BX = DI;                                                     /* 21fa mov bx, di */
    DH = RB(DS_, (uint16_t)(SI + 0x1));                          /* 21fc mov dh, byte ptr [si + 1] */
    SI += 0x1;                                                   /* 21ff add si, 1 */
    SI += RW(DS_, 0x1ea);                                        /* 2202 add si, word ptr [0x1ea] */
    BP = SI;                                                     /* 2206 mov bp, si */
L2208:
    CYC(4);
    CL = DH;                                                     /* 2208 mov cl, dh */
L220a:
    CYC(36);                                                     /* 220a cmp byte ptr [di], 0 */
    if (RB(DS_, DI) == 0x0) goto L2217;                          /* 220d je 0x2217 */
    CYC(36);                                                     /* 220f cmp byte ptr [si], 0 */
    if (RB(DS_, SI) == 0x0) goto L2217;                          /* 2212 je 0x2217 */
    CYC(15);
    goto L2230;                                                  /* 2214 jmp 0x2230 */
L2217:
    CYC(31);
    SI += RW(DS_, 0x1ea);                                        /* 2217 add si, word ptr [0x1ea] */
    DI += 0xa;                                                   /* 221b add di, 0xa */
    CL--;                                                        /* 221e dec cl */
    if ((uint8_t)CL != 0) goto L220a;                            /* 2220 jne 0x220a */
    CYC(29);
    BX--;                                                        /* 2222 dec bx */
    BP--;                                                        /* 2223 dec bp */
    DI = BX;                                                     /* 2224 mov di, bx */
    SI = BP;                                                     /* 2226 mov si, bp */
    DL--;                                                        /* 2228 dec dl */
    if ((uint8_t)DL != 0) goto L2208;                            /* 222a jne 0x2208 */
    CYC(23);
    WB(DS_, 0x4231, (uint8_t)(RB(DS_, 0x4231) + 1));             /* 222c inc byte ptr [0x4231] */
L2230:
    CYC(20);
    SP += 2; return;                                             /* 2230 ret  */
}

/* 2231 f_2231 */
void f_2231(void)
{
    FTRACE(0x2231);
    CYC(36);                                                     /* 2231 cmp byte ptr [0x1ee], 1 */
    if (RB(DS_, 0x1ee) != 0x1) goto L2239;                       /* 2236 jne 0x2239 */
    CYC(20);
    SP += 2; return;                                             /* 2238 ret  */
L2239:
    CYC(66);
    AX = 0;                                                      /* 2239 xor ax, ax */
    BX = RW(DS_, 0x423a);                                        /* 223b mov bx, word ptr [0x423a] */
    BX--;                                                        /* 223f dec bx */
    AL = RB(DS_, 0x4234);                                        /* 2240 mov al, byte ptr [0x4234] */
    AL++;                                                        /* 2243 inc al */
                                                                 /* 2245 cmp al, byte ptr [bx + 0x4289] */
    if ((int8_t)AL <= (int8_t)RB(DS_, (uint16_t)(BX + 0x4289))) goto L224d;  /* 2249 jle 0x224d */
    CYC(3);
    AL = 0;                                                      /* 224b xor al, al */
L224d:
    CYC(86);
    BX <<= 1;                                                    /* 224d shl bx, 1 */
    BP = RW(DS_, (uint16_t)(BX + 0x1ce));                        /* 224f mov bp, word ptr [bx + 0x1ce] */
    SI = RW(DS_, (uint16_t)(BX + 0x1dc));                        /* 2253 mov si, word ptr [bx + 0x1dc] */
    BP += AX;                                                    /* 2257 add bp, ax */
    SI += AX;                                                    /* 2259 add si, ax */
    CL = RB(DS_, 0x4231);                                        /* 225b mov cl, byte ptr [0x4231] */
    CL += RB(DS_, SI);                                           /* 225f add cl, byte ptr [si] */
                                                                 /* 2261 cmp cl, 0 */
    if ((int8_t)CL >= (int8_t)0x0) goto L2267;                   /* 2264 jge 0x2267 */
    CYC(20);
    SP += 2; return;                                             /* 2266 ret  */
L2267:
    CYC(100);
    WB(DS_, 0x1f1, CL);                                          /* 2267 mov byte ptr [0x1f1], cl */
    SI = RW(DS_, (uint16_t)(BX + 0x1ae));                        /* 226b mov si, word ptr [bx + 0x1ae] */
    WB(DS_, 0x1f0, AL);                                          /* 226f mov byte ptr [0x1f0], al */
    AX <<= 1;                                                    /* 2272 shl ax, 1 */
    SI += AX;                                                    /* 2274 add si, ax */
    SI = RW(DS_, SI);                                            /* 2276 mov si, word ptr [si] */
    CL += RB(DS_, SI);                                           /* 2278 add cl, byte ptr [si] */
    CL--;                                                        /* 227a dec cl */
                                                                 /* 227c cmp cl, 9 */
    if ((int8_t)CL <= (int8_t)0x9) goto L2282;                   /* 227f jle 0x2282 */
    CYC(20);
    SP += 2; return;                                             /* 2281 ret  */
L2282:
    CYC(69);
    CH = RB(DS_, 0x4232);                                        /* 2282 mov ch, byte ptr [0x4232] */
    CH += RB(DS_, BP);                                           /* 2286 add ch, byte ptr ds:[bp] */
    WB(DS_, 0x4235, CH);                                         /* 228a mov byte ptr [0x4235], ch */
    CH += RB(DS_, (uint16_t)(SI + 0x1));                         /* 228e add ch, byte ptr [si + 1] */
                                                                 /* 2291 cmp ch, 0x13 */
    if ((int8_t)CH <= (int8_t)0x13) goto L2297;                  /* 2294 jle 0x2297 */
    CYC(20);
    SP += 2; return;                                             /* 2296 ret  */
L2297:
    CYC(211);
    DI = 0x40a1;                                                 /* 2297 mov di, 0x40a1 */
    AL = RB(DS_, 0x1f1);                                         /* 229a mov al, byte ptr [0x1f1] */
    DI += AX;                                                    /* 229d add di, ax */
    AL = RB(DS_, 0x4235);                                        /* 229f mov al, byte ptr [0x4235] */
    BX = 0xa;                                                    /* 22a2 mov bx, 0xa */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 22a5 mul bx */
    DI += AX;                                                    /* 22a7 add di, ax */
    LODSB(DS_);                                                  /* 22a9 lodsb al, byte ptr [si] */
    AH = RB(DS_, SI);                                            /* 22aa mov ah, byte ptr [si] */
    SI++;                                                        /* 22ac inc si */
    DX = 0xa;                                                    /* 22ad mov dx, 0xa */
    DL -= AL;                                                    /* 22b0 sub dl, al */
L22b2:
    CYC(4);
    CL = AL;                                                     /* 22b2 mov cl, al */
L22b4:
    CYC(36);                                                     /* 22b4 cmp byte ptr [di], 0 */
    if (RB(DS_, DI) == 0x0) goto L22c1;                          /* 22b7 je 0x22c1 */
    CYC(36);                                                     /* 22b9 cmp byte ptr [si], 0 */
    if (RB(DS_, SI) == 0x0) goto L22c1;                          /* 22bc je 0x22c1 */
    CYC(15);
    goto L22e4;                                                  /* 22be jmp 0x22e4 */
L22c1:
    CYC(21);
    SI++;                                                        /* 22c1 inc si */
    DI++;                                                        /* 22c2 inc di */
    CL--;                                                        /* 22c3 dec cl */
    if ((uint8_t)CL != 0) goto L22b4;                            /* 22c5 jne 0x22b4 */
    CYC(18);
    DI += DX;                                                    /* 22c7 add di, dx */
    AH--;                                                        /* 22c9 dec ah */
    if ((uint8_t)AH != 0) goto L22b2;                            /* 22cb jne 0x22b2 */
    CYC(98);
    AL = RB(DS_, 0x1f0);                                         /* 22cd mov al, byte ptr [0x1f0] */
    WB(DS_, 0x4234, AL);                                         /* 22d0 mov byte ptr [0x4234], al */
    AL = RB(DS_, 0x4235);                                        /* 22d3 mov al, byte ptr [0x4235] */
    WB(DS_, 0x4232, AL);                                         /* 22d6 mov byte ptr [0x4232], al */
    AL = RB(DS_, 0x1f1);                                         /* 22d9 mov al, byte ptr [0x1f1] */
    WB(DS_, 0x4231, AL);                                         /* 22dc mov byte ptr [0x4231], al */
    WB(DS_, 0xf1, 0x0);                                          /* 22df mov byte ptr [0xf1], 0 */
L22e4:
    CYC(20);
    SP += 2; return;                                             /* 22e4 ret  */
}

/* 22e5 f_22e5 */
void f_22e5(void)
{
    FTRACE(0x22e5);
L22e5:
    CYC(36);                                                     /* 22e5 cmp byte ptr [0x423e], 1 */
    if (RB(DS_, 0x423e) == 0x1) goto L22f5;                      /* 22ea je 0x22f5 */
    CYC(46);
    WB(DS_, 0x4232, (uint8_t)(RB(DS_, 0x4232) + 1));             /* 22ec inc byte ptr [0x4232] */
    PUSH(0x22f3); f_234f();                                      /* 22f0 call 0x234f */
    CYC(15);
    goto L22e5;                                                  /* 22f3 jmp 0x22e5 */
L22f5:
    CYC(20);
    SP += 2; return;                                             /* 22f5 ret  */
}

/* 22f6 f_22f6 */
void f_22f6(void)
{
    FTRACE(0x22f6);
    CYC(91);
    WB(DS_, 0x4253, (uint8_t)(RB(DS_, 0x4253) + 1));             /* 22f6 inc byte ptr [0x4253] */
    AL = RB(DS_, 0x4253);                                        /* 22fa mov al, byte ptr [0x4253] */
    BX = RW(DS_, 0x4078);                                        /* 22fd mov bx, word ptr [0x4078] */
                                                                 /* 2301 cmp byte ptr [0x1ee], 1 */
    if (RB(DS_, 0x1ee) != 0x1) goto L2311;                       /* 2306 jne 0x2311 */
    CYC(25);                                                     /* 2308 cmp al, byte ptr [bx + 0x4249] */
    if ((int8_t)AL < (int8_t)RB(DS_, (uint16_t)(BX + 0x4249))) goto L232a;  /* 230c jl 0x232a */
    CYC(15);
    goto L2317;                                                  /* 230e jmp 0x2317 */
L2311:
    CYC(25);                                                     /* 2311 cmp al, byte ptr [bx + 0x423f] */
    if ((int8_t)AL < (int8_t)RB(DS_, (uint16_t)(BX + 0x423f))) goto L232a;  /* 2315 jl 0x232a */
L2317:
    CYC(65);
    WB(DS_, 0x4253, 0x0);                                        /* 2317 mov byte ptr [0x4253], 0 */
    WB(DS_, 0x4232, (uint8_t)(RB(DS_, 0x4232) + 1));             /* 231c inc byte ptr [0x4232] */
    WB(DS_, 0x1ef, 0x0);                                         /* 2320 mov byte ptr [0x1ef], 0 */
    WB(DS_, 0x1ee, 0x0);                                         /* 2325 mov byte ptr [0x1ee], 0 */
L232a:
    CYC(20);
    SP += 2; return;                                             /* 232a ret  */
}

/* 232b f_232b */
void f_232b(void)
{
    FTRACE(0x232b);
    CYC(133);
    BP = RW(DS_, 0x423a);                                        /* 232b mov bp, word ptr [0x423a] */
    BP--;                                                        /* 232f dec bp */
    BP <<= 1;                                                    /* 2330 shl bp, 1 */
    BP = RW(DS_, (uint16_t)(BP + 0x1ae));                        /* 2332 mov bp, word ptr ds:[bp + 0x1ae] */
    BX = 0;                                                      /* 2337 xor bx, bx */
    BL = RB(DS_, 0x4234);                                        /* 2339 mov bl, byte ptr [0x4234] */
    BX <<= 1;                                                    /* 233d shl bx, 1 */
    BP += BX;                                                    /* 233f add bp, bx */
    BP = RW(DS_, BP);                                            /* 2341 mov bp, word ptr ds:[bp] */
    WW(DS_, 0x4255, BP);                                         /* 2345 mov word ptr [0x4255], bp */
    WB(DS_, 0xf1, 0x1);                                          /* 2349 mov byte ptr [0xf1], 1 */
    SP += 2; return;                                             /* 234e ret  */
}

/* 234f f_234f */
void f_234f(void)
{
    FTRACE(0x234f);
    CYC(63);
    BP = RW(DS_, 0x4255);                                        /* 234f mov bp, word ptr [0x4255] */
    AX = 0;                                                      /* 2353 xor ax, ax */
    AL = RB(DS_, 0x4232);                                        /* 2355 mov al, byte ptr [0x4232] */
    AL += RB(DS_, (uint16_t)(BP + 0x1));                         /* 2358 add al, byte ptr ds:[bp + 1] */
                                                                 /* 235c cmp al, 0x13 */
    if ((int8_t)AL <= (int8_t)0x13) goto L2366;                  /* 235e jle 0x2366 */
L2360:
    CYC(34);
    WB(DS_, 0x423e, 0x1);                                        /* 2360 mov byte ptr [0x423e], 1 */
    SP += 2; return;                                             /* 2365 ret  */
L2366:
    CYC(185);
    BX = 0xa;                                                    /* 2366 mov bx, 0xa */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 2369 mul bx */
    CX = 0;                                                      /* 236b xor cx, cx */
    CL = RB(DS_, 0x4231);                                        /* 236d mov cl, byte ptr [0x4231] */
    AX += CX;                                                    /* 2371 add ax, cx */
    DI = 0x40a1;                                                 /* 2373 mov di, 0x40a1 */
    DI += AX;                                                    /* 2376 add di, ax */
    DX = DI;                                                     /* 2378 mov dx, di */
    CX = 0;                                                      /* 237a xor cx, cx */
    CL = RB(DS_, BP);                                            /* 237c mov cl, byte ptr ds:[bp] */
L2380:
    CYC(36);
    { uint8_t a_ = RB(ES_, DI), b_ = 0x0; unsigned r_ = (unsigned)(a_ | b_);
      WB(ES_, DI, (uint8_t)r_);
      ZF = ((r_ & 0xff) == 0);
    }                                                            /* 2380 or byte ptr es:[di], 0 */
    if (ZF) goto L238c;                                          /* 2384 je 0x238c */
    CYC(18);
    DI++;                                                        /* 2386 inc di */
    CX--;                                                        /* 2387 dec cx */
    if ((uint16_t)CX != 0) goto L2380;                           /* 2388 jne 0x2380 */
    CYC(15);
    goto L2360;                                                  /* 238a jmp 0x2360 */
L238c:
    CYC(216);
    DI = DX;                                                     /* 238c mov di, dx */
    BX = 0;                                                      /* 238e xor bx, bx */
    AX = 0;                                                      /* 2390 xor ax, ax */
    AL = RB(DS_, BP);                                            /* 2392 mov al, byte ptr ds:[bp] */
    WW(DS_, 0x1ea, AX);                                          /* 2396 mov word ptr [0x1ea], ax */
    BL = RB(DS_, (uint16_t)(BP + 0x1));                          /* 2399 mov bl, byte ptr ds:[bp + 1] */
    BL--;                                                        /* 239d dec bl */
    { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }  /* 239f mul bx */
    SI = 0x2;                                                    /* 23a1 mov si, 2 */
    SI += BP;                                                    /* 23a4 add si, bp */
    SI += AX;                                                    /* 23a6 add si, ax */
    DL = RB(DS_, (uint16_t)(BP + 0x1));                          /* 23a8 mov dl, byte ptr ds:[bp + 1] */
L23ac:
    CYC(14);
    CL = RB(DS_, BP);                                            /* 23ac mov cl, byte ptr ds:[bp] */
L23b0:
    CYC(36);                                                     /* 23b0 cmp byte ptr [di], 0 */
    if (RB(DS_, DI) == 0x0) goto L23bc;                          /* 23b3 je 0x23bc */
    CYC(36);                                                     /* 23b5 cmp byte ptr [si], 0 */
    if (RB(DS_, SI) == 0x0) goto L23bc;                          /* 23b8 je 0x23bc */
    CYC(15);
    goto L2360;                                                  /* 23ba jmp 0x2360 */
L23bc:
    CYC(21);
    SI++;                                                        /* 23bc inc si */
    DI++;                                                        /* 23bd inc di */
    CL--;                                                        /* 23be dec cl */
    if ((uint8_t)CL != 0) goto L23b0;                            /* 23c0 jne 0x23b0 */
    CYC(57);
    DI -= RW(DS_, 0x1ea);                                        /* 23c2 sub di, word ptr [0x1ea] */
    DI -= 0xa;                                                   /* 23c6 sub di, 0xa */
    SI -= RW(DS_, 0x1ea);                                        /* 23c9 sub si, word ptr [0x1ea] */
    SI -= RW(DS_, 0x1ea);                                        /* 23cd sub si, word ptr [0x1ea] */
    DL--;                                                        /* 23d1 dec dl */
    if ((uint8_t)DL != 0) goto L23ac;                            /* 23d3 jne 0x23ac */
    CYC(34);
    WB(DS_, 0x423e, 0x0);                                        /* 23d5 mov byte ptr [0x423e], 0 */
    SP += 2; return;                                             /* 23da ret  */
}

