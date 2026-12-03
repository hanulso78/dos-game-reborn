/* bb_sel.c - Street Sports Baseball (SELECT.EXE) translated by tools/asm2c.py.  Do not edit. */
#include "cpu.h"
#include "bbvga.h"

void bb_run_sel(void)
{
    uint32_t jkey;
    CS_ = SEG(0x0);
    goto L02656;

/* ---- f_0000_008c */
L0008c:
    TR(0x0008c); /* 0000:008c nop  */
    TR(0x0008d); /* 0000:008d nop  */
    TR(0x0008e); /* 0000:008e nop  */
    TR(0x0008f); PUSH(0x0092); goto L0165e; /* 0000:008f call 0x165e */
L00092:
    TR(0x00092); /* 0000:0092 nop  */
    TR(0x00093); /* 0000:0093 nop  */
    TR(0x00094); /* 0000:0094 nop  */
    TR(0x00095); AX = 0x40; /* 0000:0095 mov ax, 0x40 */
    TR(0x00098); ES_ = AX; /* 0000:0098 mov es, ax */
    TR(0x0009a); AX = SEG(0x1767); /* 0000:009a mov ax, 0x1767 */
    TR(0x0009d); DS_ = AX; /* 0000:009d mov ds, ax */
    TR(0x0009f); AX = RW(CS_, 0x1601); /* 0000:009f mov ax, word ptr cs:[0x1601] */
    TR(0x000a3); PUSH(0x00a6); goto L01190; /* 0000:00a3 call 0x1190 */
L000a6:
    TR(0x000a6); AH = 0xf; /* 0000:00a6 mov ah, 0xf */
    TR(0x000a8); do_int(0x10); /* 0000:00a8 int 0x10 */
L000aa:
    TR(0x000aa); WB(DS_, 0x135, AL); /* 0000:00aa mov byte ptr [0x135], al */
    TR(0x000ad); WB(DS_, 0x136, BH); /* 0000:00ad mov byte ptr [0x136], bh */
    TR(0x000b1); AX = RW(ES_, 0x10); /* 0000:00b1 mov ax, word ptr es:[0x10] */
    TR(0x000b5); WW(DS_, 0x137, AX); /* 0000:00b5 mov word ptr [0x137], ax */
    TR(0x000b8); AL &= 0xcf; /* 0000:00b8 and al, 0xcf */
    TR(0x000ba); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:00ba or al, 0x20 */
    TR(0x000bc); WW(ES_, 0x10, AX); /* 0000:00bc mov word ptr es:[0x10], ax */
    TR(0x000c0); AX = 0x4; /* 0000:00c0 mov ax, 4 */
    TR(0x000c3); do_int(0x10); /* 0000:00c3 int 0x10 */
L000c5:
    TR(0x000c5); AH = 0xb; /* 0000:00c5 mov ah, 0xb */
    TR(0x000c7); BH = 0x1; /* 0000:00c7 mov bh, 1 */
    TR(0x000c9); BL = 0x0; /* 0000:00c9 mov bl, 0 */
    TR(0x000cb); do_int(0x10); /* 0000:00cb int 0x10 */
L000cd:
    TR(0x000cd); PUSH(0x00d0); goto L01183; /* 0000:00cd call 0x1183 */
L000d0:
    TR(0x000d0); PUSH(0x00d3); goto L0228c; /* 0000:00d0 call 0x228c */
L000d3:
    TR(0x000d3); PUSH(0x00d6); goto L02325; /* 0000:00d3 call 0x2325 */
L000d6:
    TR(0x000d6); PUSH(0x00d9); goto L01c56; /* 0000:00d6 call 0x1c56 */
L000d9:
    TR(0x000d9); WB(DS_, 0x11b4, AL); /* 0000:00d9 mov byte ptr [0x11b4], al */
    TR(0x000dc); PUSH(0x00df); goto L023a1; /* 0000:00dc call 0x23a1 */
L000df:
    TR(0x000df); PUSH(0x00e2); goto L017c0; /* 0000:00df call 0x17c0 */
L000e2:
    TR(0x000e2); PUSH(0x00e5); goto L023c5; /* 0000:00e2 call 0x23c5 */
L000e5:
    TR(0x000e5); PUSH(0x00e8); goto L023e9; /* 0000:00e5 call 0x23e9 */
L000e8:
    TR(0x000e8); PUSH(0x00eb); goto L021e5; /* 0000:00e8 call 0x21e5 */
L000eb:
    TR(0x000eb); PUSH(0x00ee); goto L0240d; /* 0000:00eb call 0x240d */
L000ee:
    TR(0x000ee); PUSH(0x00f1); goto L0013e; /* 0000:00ee call 0x13e */
L000f1:
    TR(0x000f1); PUSH(0x00f4); goto L002b4; /* 0000:00f1 call 0x2b4 */
L000f4:
    TR(0x000f4); PUSH(0x00f7); goto L00308; /* 0000:00f4 call 0x308 */
L000f7:
    TR(0x000f7); /* 0000:00f7 cmp byte ptr cs:[0x16], 1 */
    TR(0x000fd); if (RB(CS_, 0x16) == 0x1) goto L000ee; /* 0000:00fd je 0xee */
L000ff:
    TR(0x000ff); { uint8_t a_ = RB(CS_, 0x14), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:00ff cmp byte ptr cs:[0x14], 1 */
    TR(0x00105); if (ZF) goto L0010a; /* 0000:0105 je 0x10a */
    TR(0x00107); PUSH(0x010a); goto L00752; /* 0000:0107 call 0x752 */
L0010a:
    TR(0x0010a); PUSH(0x010d); goto L0121d; /* 0000:010a call 0x121d */
L0010d:
    TR(0x0010d); PUSH(0x0110); goto L00115; /* 0000:010d call 0x115 */
L00110:
    TR(0x00110); AX = 0x4c00; /* 0000:0110 mov ax, 0x4c00 */
    TR(0x00113); do_int(0x21); /* 0000:0113 int 0x21 */

/* ---- f_0000_0115 */
L00115:
    TR(0x00115); AX = 0x40; /* 0000:0115 mov ax, 0x40 */
    TR(0x00118); ES_ = AX; /* 0000:0118 mov es, ax */
    TR(0x0011a); AX = RW(DS_, 0x137); /* 0000:011a mov ax, word ptr [0x137] */
    TR(0x0011d); WW(ES_, 0x10, AX); /* 0000:011d mov word ptr es:[0x10], ax */
    TR(0x00121); AL = RB(DS_, 0x135); /* 0000:0121 mov al, byte ptr [0x135] */
    TR(0x00124); AH = 0x0; /* 0000:0124 mov ah, 0 */
    TR(0x00126); do_int(0x10); /* 0000:0126 int 0x10 */
L00128:
    TR(0x00128); AH = 0x2; /* 0000:0128 mov ah, 2 */
    TR(0x0012a); DX = 0x0; /* 0000:012a mov dx, 0 */
    TR(0x0012d); BH = RB(DS_, 0x136); /* 0000:012d mov bh, byte ptr [0x136] */
    TR(0x00131); do_int(0x10); /* 0000:0131 int 0x10 */
L00133:
    TR(0x00133); AH = 0x1; /* 0000:0133 mov ah, 1 */
    TR(0x00135); CX = 0x80a; /* 0000:0135 mov cx, 0x80a */
    TR(0x00138); do_int(0x10); /* 0000:0138 int 0x10 */
L0013a:
    TR(0x0013a); PUSH(0x013d); goto L0230e; /* 0000:013a call 0x230e */
L0013d:
    TR(0x0013d); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:013d ret  */

/* ---- f_0000_013e */
L0013e:
    TR(0x0013e); PUSH(0x0141); goto L023e9; /* 0000:013e call 0x23e9 */
L00141:
    TR(0x00141); WW(CS_, 0x21, 0x0); /* 0000:0141 mov word ptr cs:[0x21], 0 */
    TR(0x00148); WW(CS_, 0x23, 0x1); /* 0000:0148 mov word ptr cs:[0x23], 1 */
    TR(0x0014f); AX = 0x157; /* 0000:014f lea ax, [0x157] */
    TR(0x00153); WW(CS_, 0x25, AX); /* 0000:0153 mov word ptr cs:[0x25], ax */
    TR(0x00157); AX = 0x167; /* 0000:0157 lea ax, [0x167] */
    TR(0x0015b); WW(CS_, 0x27, AX); /* 0000:015b mov word ptr cs:[0x27], ax */
    TR(0x0015f); PUSH(0x0162); goto L01143; /* 0000:015f call 0x1143 */
L00162:
    TR(0x00162); WB(CS_, 0x13, 0x0); /* 0000:0162 mov byte ptr cs:[0x13], 0 */
    TR(0x00168); WB(CS_, 0x20, 0x4); /* 0000:0168 mov byte ptr cs:[0x20], 4 */
    TR(0x0016e); PUSH(0x0171); goto L0098a; /* 0000:016e call 0x98a */
L00171:
    TR(0x00171); AL = RB(CS_, 0x13); /* 0000:0171 mov al, byte ptr cs:[0x13] */
    TR(0x00175); WB(DS_, 0x11aa, AL); /* 0000:0175 mov byte ptr [0x11aa], al */
    TR(0x00178); PUSH(AX); /* 0000:0178 push ax */
    TR(0x00179); PUSH(CX); /* 0000:0179 push cx */
    TR(0x0017a); PUSH(DX); /* 0000:017a push dx */
    TR(0x0017b); AH = 0x0; /* 0000:017b mov ah, 0 */
    TR(0x0017d); do_int(0x1a); /* 0000:017d int 0x1a */
L0017f:
    TR(0x0017f); { uint16_t a_ = DX, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:017f and dx, 0xf */
    TR(0x00182); WW(DS_, 0x11d9, DX); /* 0000:0182 mov word ptr [0x11d9], dx */
    TR(0x00186); DX = POP(); /* 0000:0186 pop dx */
    TR(0x00187); CX = POP(); /* 0000:0187 pop cx */
    TR(0x00188); AX = POP(); /* 0000:0188 pop ax */
    TR(0x00189); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0189 ret  */

/* ---- f_0000_018a */
L0018a:
    TR(0x0018a); PUSH(AX); /* 0000:018a push ax */
    TR(0x0018b); PUSH(BX); /* 0000:018b push bx */
    TR(0x0018c); PUSH(CX); /* 0000:018c push cx */
    TR(0x0018d); PUSH(DI); /* 0000:018d push di */
    TR(0x0018e); PUSH(DS_); /* 0000:018e push ds */
    TR(0x0018f); SI = 0x2; /* 0000:018f mov si, 2 */
    TR(0x00192); PUSH(0x0195); goto L025e0; /* 0000:0192 call 0x25e0 */
L00195:
    TR(0x00195); AX = 0x3f3; /* 0000:0195 mov ax, 0x3f3 */
    TR(0x00198); WW(CS_, 0x27, AX); /* 0000:0198 mov word ptr cs:[0x27], ax */
    TR(0x0019c); PUSH(0x019f); goto L01143; /* 0000:019c call 0x1143 */
L0019f:
    TR(0x0019f); PUSH(0x01a2); goto L0104a; /* 0000:019f call 0x104a */
L001a2:
    TR(0x001a2); PUSH(AX); /* 0000:01a2 push ax */
    TR(0x001a3); PUSH(BX); /* 0000:01a3 push bx */
    TR(0x001a4); PUSH(DX); /* 0000:01a4 push dx */
    TR(0x001a5); PUSH(SI); /* 0000:01a5 push si */
    TR(0x001a6); DH = 0x7; /* 0000:01a6 mov dh, 7 */
    TR(0x001a8); DL = 0xc; /* 0000:01a8 mov dl, 0xc */
    TR(0x001aa); SI = 0xc69; /* 0000:01aa lea si, [0xc69] */
    TR(0x001ae); BL = 0x3; /* 0000:01ae mov bl, 3 */
    TR(0x001b0); PUSH(0x01b3); goto L0133c; /* 0000:01b0 call 0x133c */
L001b3:
    TR(0x001b3); SI = POP(); /* 0000:01b3 pop si */
    TR(0x001b4); DX = POP(); /* 0000:01b4 pop dx */
    TR(0x001b5); BX = POP(); /* 0000:01b5 pop bx */
    TR(0x001b6); AX = POP(); /* 0000:01b6 pop ax */
    TR(0x001b7); AX = 0xc69; /* 0000:01b7 mov ax, 0xc69 */
    TR(0x001ba); BX = 0xc7d; /* 0000:01ba mov bx, 0xc7d */
    TR(0x001bd); PUSH(0x01c0); goto L001ea; /* 0000:01bd call 0x1ea */
L001c0:
    TR(0x001c0); PUSH(0x01c3); goto L0104a; /* 0000:01c0 call 0x104a */
L001c3:
    TR(0x001c3); PUSH(AX); /* 0000:01c3 push ax */
    TR(0x001c4); PUSH(BX); /* 0000:01c4 push bx */
    TR(0x001c5); PUSH(DX); /* 0000:01c5 push dx */
    TR(0x001c6); PUSH(SI); /* 0000:01c6 push si */
    TR(0x001c7); DH = 0x7; /* 0000:01c7 mov dh, 7 */
    TR(0x001c9); DL = 0xc; /* 0000:01c9 mov dl, 0xc */
    TR(0x001cb); SI = 0xc73; /* 0000:01cb lea si, [0xc73] */
    TR(0x001cf); BL = 0x3; /* 0000:01cf mov bl, 3 */
    TR(0x001d1); PUSH(0x01d4); goto L0133c; /* 0000:01d1 call 0x133c */
L001d4:
    TR(0x001d4); SI = POP(); /* 0000:01d4 pop si */
    TR(0x001d5); DX = POP(); /* 0000:01d5 pop dx */
    TR(0x001d6); BX = POP(); /* 0000:01d6 pop bx */
    TR(0x001d7); AX = POP(); /* 0000:01d7 pop ax */
    TR(0x001d8); AX = 0xc73; /* 0000:01d8 mov ax, 0xc73 */
    TR(0x001db); BX = 0xc81; /* 0000:01db mov bx, 0xc81 */
    TR(0x001de); PUSH(0x01e1); goto L001ea; /* 0000:01de call 0x1ea */
L001e1:
    TR(0x001e1); PUSH(0x01e4); goto L00fcc; /* 0000:01e1 call 0xfcc */
L001e4:
    TR(0x001e4); DS_ = POP(); /* 0000:01e4 pop ds */
    TR(0x001e5); DI = POP(); /* 0000:01e5 pop di */
    TR(0x001e6); CX = POP(); /* 0000:01e6 pop cx */
    TR(0x001e7); BX = POP(); /* 0000:01e7 pop bx */
    TR(0x001e8); AX = POP(); /* 0000:01e8 pop ax */
    TR(0x001e9); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:01e9 ret  */

/* ---- f_0000_01ea */
L001ea:
    TR(0x001ea); PUSH(BX); /* 0000:01ea push bx */
    TR(0x001eb); PUSH(AX); /* 0000:01eb push ax */
    TR(0x001ec); AH = 0x2; /* 0000:01ec mov ah, 2 */
    TR(0x001ee); BH = 0x0; /* 0000:01ee mov bh, 0 */
    TR(0x001f0); DH = 0x7; /* 0000:01f0 mov dh, 7 */
    TR(0x001f2); DL = 0xc; /* 0000:01f2 mov dl, 0xc */
    TR(0x001f4); do_int(0x10); /* 0000:01f4 int 0x10 */
L001f6:
    TR(0x001f6); PUSH(0x01f9); goto L0212f; /* 0000:01f6 call 0x212f */
L001f9:
    TR(0x001f9); PUSH(0x01fc); goto L02184; /* 0000:01f9 call 0x2184 */
L001fc:
    TR(0x001fc); PUSH(0x01ff); goto L00219; /* 0000:01fc call 0x219 */
L001ff:
    TR(0x001ff); { uint16_t a_ = DI, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:01ff cmp di, 0 */
    TR(0x00202); if (ZF) goto L00216; /* 0000:0202 je 0x216 */
    TR(0x00204); CX = 0xa; /* 0000:0204 mov cx, 0xa */
    TR(0x00207); DI = POP(); /* 0000:0207 pop di */
    TR(0x00208); SI = 0xc5f; /* 0000:0208 mov si, 0xc5f */
    TR(0x0020b); PUSH(SI); /* 0000:020b push si */
    TR(0x0020c); REP_MOVSB(DS_); /* 0000:020c rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x0020e); SI = POP(); /* 0000:020e pop si */
    TR(0x0020f); DI = POP(); /* 0000:020f pop di */
    TR(0x00210); CX = 0x3; /* 0000:0210 mov cx, 3 */
    TR(0x00213); REP_MOVSB(DS_); /* 0000:0213 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x00215); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0215 ret  */
L00216:
    TR(0x00216); AX = POP(); /* 0000:0216 pop ax */
    TR(0x00217); BX = POP(); /* 0000:0217 pop bx */
    TR(0x00218); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0218 ret  */

/* ---- f_0000_0219 */
L00219:
    TR(0x00219); AX = SEG(0x1767); /* 0000:0219 mov ax, 0x1767 */
    TR(0x0021c); ES_ = AX; /* 0000:021c mov es, ax */
    TR(0x0021e); DI = 0xc5f; /* 0000:021e mov di, 0xc5f */
    TR(0x00221); AL = 0x20; /* 0000:0221 mov al, 0x20 */
    TR(0x00223); CX = 0x9; /* 0000:0223 mov cx, 9 */
L00226:
    TR(0x00226); while (CX) { STOSB(); CX--; } /* 0000:0226 rep stosb byte ptr es:[di], al */
L00228:
    TR(0x00228); DI = 0x0; /* 0000:0228 mov di, 0 */
L0022b:
    TR(0x0022b); { uint8_t a_ = RB(DS_, 0x11b4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:022b cmp byte ptr [0x11b4], 0 */
    TR(0x00230); if (ZF) goto L0023b; /* 0000:0230 je 0x23b */
    TR(0x00232); PUSH(0x0235); goto L01eb8; /* 0000:0232 call 0x1eb8 */
L00235:
    TR(0x00235); AL &= 0x30; /* 0000:0235 and al, 0x30 */
    TR(0x00237); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0237 cmp al, 0 */
    TR(0x00239); if (!ZF) goto L00254; /* 0000:0239 jne 0x254 */
L0023b:
    TR(0x0023b); AH = 0x1; /* 0000:023b mov ah, 1 */
    TR(0x0023d); do_int(0x16); /* 0000:023d int 0x16 */
L0023f:
    TR(0x0023f); if (ZF) goto L0022b; /* 0000:023f je 0x22b */
L00241:
    TR(0x00241); AH = 0x0; /* 0000:0241 mov ah, 0 */
    TR(0x00243); do_int(0x16); /* 0000:0243 int 0x16 */
L00245:
    TR(0x00245); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0245 cmp al, 0xd */
    TR(0x00247); if (ZF) goto L00254; /* 0000:0247 je 0x254 */
L00249:
    TR(0x00249); /* 0000:0249 cmp al, 8 */
    TR(0x0024b); if (AL == 0x8) goto L00255; /* 0000:024b je 0x255 */
L0024d:
    TR(0x0024d); { uint8_t a_ = AL, b_ = 0x1b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:024d cmp al, 0x1b */
    TR(0x0024f); if (ZF) goto L00294; /* 0000:024f je 0x294 */
L00251:
    TR(0x00251); goto L00267; /* 0000:0251 jmp 0x267 */
L00254:
    TR(0x00254); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0254 ret  */
L00255:
    TR(0x00255); /* 0000:0255 cmp di, 0 */
    TR(0x00258); if ((int16_t)DI <= (int16_t)0x0) goto L00288; /* 0000:0258 jle 0x288 */
    TR(0x0025a); DI--; /* 0000:025a dec di */
    TR(0x0025b); AL = 0x20; /* 0000:025b mov al, 0x20 */
    TR(0x0025d); PUSH(0x0260); goto L00297; /* 0000:025d call 0x297 */
L00260:
    TR(0x00260); WB(DS_, (uint16_t)(DI + 0xc5f), 0x20); /* 0000:0260 mov byte ptr [di + 0xc5f], 0x20 */
    TR(0x00265); goto L0022b; /* 0000:0265 jmp 0x22b */
L00267:
    TR(0x00267); /* 0000:0267 cmp di, 9 */
    TR(0x0026a); if ((int16_t)DI >= (int16_t)0x9) goto L00288; /* 0000:026a jge 0x288 */
L0026c:
    TR(0x0026c); /* 0000:026c cmp al, 0x20 */
    TR(0x0026e); if ((int8_t)AL < (int8_t)0x20) goto L00288; /* 0000:026e jl 0x288 */
    TR(0x00270); /* 0000:0270 cmp al, 0x5a */
    TR(0x00272); if ((int8_t)AL < (int8_t)0x5a) goto L0027e; /* 0000:0272 jl 0x27e */
    TR(0x00274); /* 0000:0274 cmp al, 0x61 */
    TR(0x00276); if ((int8_t)AL < (int8_t)0x61) goto L00288; /* 0000:0276 jl 0x288 */
    TR(0x00278); /* 0000:0278 cmp al, 0x7a */
    TR(0x0027a); if ((int8_t)AL > (int8_t)0x7a) goto L00288; /* 0000:027a jg 0x288 */
    TR(0x0027c); AL -= 0x20; /* 0000:027c sub al, 0x20 */
L0027e:
    TR(0x0027e); WB(DS_, (uint16_t)(DI + 0xc5f), AL); /* 0000:027e mov byte ptr [di + 0xc5f], al */
    TR(0x00282); PUSH(0x0285); goto L00297; /* 0000:0282 call 0x297 */
L00285:
    TR(0x00285); DI++; /* 0000:0285 inc di */
    TR(0x00286); goto L0022b; /* 0000:0286 jmp 0x22b */
L00288:
    TR(0x00288); PUSH(AX); /* 0000:0288 push ax */
    TR(0x00289); PUSH(DX); /* 0000:0289 push dx */
    TR(0x0028a); DL = 0x7; /* 0000:028a mov dl, 7 */
    TR(0x0028c); AH = 0x2; /* 0000:028c mov ah, 2 */
    TR(0x0028e); do_int(0x21); /* 0000:028e int 0x21 */
L00290:
    TR(0x00290); DX = POP(); /* 0000:0290 pop dx */
    TR(0x00291); AX = POP(); /* 0000:0291 pop ax */
    TR(0x00292); goto L0022b; /* 0000:0292 jmp 0x22b */
L00294:
    TR(0x00294); PUSH(0x0297); goto L01042; /* 0000:0294 call 0x1042 */

/* ---- f_0000_0297 */
L00297:
    TR(0x00297); PUSH(AX); /* 0000:0297 push ax */
    TR(0x00298); PUSH(BX); /* 0000:0298 push bx */
    TR(0x00299); PUSH(SI); /* 0000:0299 push si */
    TR(0x0029a); PUSH(DI); /* 0000:029a push di */
    TR(0x0029b); /* 0000:029b cmp di, 0 */
    TR(0x0029e); if (DI != 0x0) goto L002a3; /* 0000:029e jne 0x2a3 */
    TR(0x002a0); PUSH(0x02a3); goto L0104a; /* 0000:02a0 call 0x104a */
L002a3:
    TR(0x002a3); BL = 0x3; /* 0000:02a3 mov bl, 3 */
    TR(0x002a5); DX = DI; /* 0000:02a5 mov dx, di */
    TR(0x002a7); DL += 0xc; /* 0000:02a7 add dl, 0xc */
    TR(0x002aa); DH = 0x7; /* 0000:02aa mov dh, 7 */
    TR(0x002ac); PUSH(0x02af); goto L01353; /* 0000:02ac call 0x1353 */
L002af:
    TR(0x002af); DI = POP(); /* 0000:02af pop di */
    TR(0x002b0); SI = POP(); /* 0000:02b0 pop si */
    TR(0x002b1); BX = POP(); /* 0000:02b1 pop bx */
    TR(0x002b2); AX = POP(); /* 0000:02b2 pop ax */
    TR(0x002b3); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:02b3 ret  */

/* ---- f_0000_02b4 */
L002b4:
    TR(0x002b4); WW(CS_, 0x21, 0x2); /* 0000:02b4 mov word ptr cs:[0x21], 2 */
    TR(0x002bb); WW(CS_, 0x23, 0x3); /* 0000:02bb mov word ptr cs:[0x23], 3 */
    TR(0x002c2); AX = 0x232; /* 0000:02c2 lea ax, [0x232] */
    TR(0x002c6); WW(CS_, 0x25, AX); /* 0000:02c6 mov word ptr cs:[0x25], ax */
    TR(0x002ca); AX = 0x244; /* 0000:02ca lea ax, [0x244] */
    TR(0x002ce); WW(CS_, 0x27, AX); /* 0000:02ce mov word ptr cs:[0x27], ax */
    TR(0x002d2); PUSH(0x02d5); goto L01143; /* 0000:02d2 call 0x1143 */
L002d5:
    TR(0x002d5); WB(CS_, 0x20, 0x4); /* 0000:02d5 mov byte ptr cs:[0x20], 4 */
    TR(0x002db); WB(CS_, 0x13, 0x0); /* 0000:02db mov byte ptr cs:[0x13], 0 */
    TR(0x002e1); PUSH(0x02e4); goto L0098a; /* 0000:02e1 call 0x98a */
L002e4:
    TR(0x002e4); /* 0000:02e4 cmp byte ptr cs:[0x13], 0 */
    TR(0x002ea); if (RB(CS_, 0x13) == 0x0) goto L002f1; /* 0000:02ea je 0x2f1 */
L002ec:
    TR(0x002ec); AL = 0x43; /* 0000:02ec mov al, 0x43 */
    TR(0x002ee); goto L002f3; /* 0000:02ee jmp 0x2f3 */
L002f1:
    TR(0x002f1); AL = 0x50; /* 0000:02f1 mov al, 0x50 */
L002f3:
    TR(0x002f3); WB(DS_, 0x11ab, AL); /* 0000:02f3 mov byte ptr [0x11ab], al */
    TR(0x002f6); PUSH(AX); /* 0000:02f6 push ax */
    TR(0x002f7); PUSH(CX); /* 0000:02f7 push cx */
    TR(0x002f8); PUSH(DX); /* 0000:02f8 push dx */
    TR(0x002f9); AH = 0x0; /* 0000:02f9 mov ah, 0 */
    TR(0x002fb); do_int(0x1a); /* 0000:02fb int 0x1a */
L002fd:
    TR(0x002fd); { uint16_t a_ = DX, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:02fd and dx, 0xf */
    TR(0x00300); WW(DS_, 0x11db, DX); /* 0000:0300 mov word ptr [0x11db], dx */
    TR(0x00304); DX = POP(); /* 0000:0304 pop dx */
    TR(0x00305); CX = POP(); /* 0000:0305 pop cx */
    TR(0x00306); AX = POP(); /* 0000:0306 pop ax */
    TR(0x00307); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0307 ret  */

/* ---- f_0000_0308 */
L00308:
    TR(0x00308); SI = 0x2; /* 0000:0308 mov si, 2 */
    TR(0x0030b); AX = 0x328; /* 0000:030b lea ax, [0x328] */
    TR(0x0030f); WW(CS_, 0x27, AX); /* 0000:030f mov word ptr cs:[0x27], ax */
    TR(0x00313); BX = 0x0; /* 0000:0313 mov bx, 0 */
    TR(0x00316); WB(CS_, (uint16_t)(BX + 0x17), 0x2); /* 0000:0316 mov byte ptr cs:[bx + 0x17], 2 */
    TR(0x0031c); BX++; /* 0000:031c inc bx */
    TR(0x0031d); WB(CS_, (uint16_t)(BX + 0x17), 0x3); /* 0000:031d mov byte ptr cs:[bx + 0x17], 3 */
    TR(0x00323); BX++; /* 0000:0323 inc bx */
    TR(0x00324); WB(CS_, (uint16_t)(BX + 0x17), 0x3); /* 0000:0324 mov byte ptr cs:[bx + 0x17], 3 */
    TR(0x0032a); WB(CS_, 0x13, 0x0); /* 0000:032a mov byte ptr cs:[0x13], 0 */
    TR(0x00330); PUSH(0x0333); goto L01143; /* 0000:0330 call 0x1143 */
L00333:
    TR(0x00333); PUSH(0x0336); goto L025e0; /* 0000:0333 call 0x25e0 */
L00336:
    TR(0x00336); WB(CS_, 0x20, 0x4); /* 0000:0336 mov byte ptr cs:[0x20], 4 */
    TR(0x0033c); goto L0039f; /* 0000:033c jmp 0x39f */
L0033f:
    TR(0x0033f); PUSH(0x0342); goto L00fed; /* 0000:033f call 0xfed */
L00342:
    TR(0x00342); /* 0000:0342 cmp byte ptr cs:[0x1d], 0 */
    TR(0x00348); if (RB(CS_, 0x1d) == 0x0) goto L0034d; /* 0000:0348 je 0x34d */
L0034a:
    TR(0x0034a); goto L003ed; /* 0000:034a jmp 0x3ed */
L0034d:
    TR(0x0034d); /* 0000:034d cmp byte ptr cs:[0x1e], 8 */
    TR(0x00353); if (RB(CS_, 0x1e) != 0x8) goto L00377; /* 0000:0353 jne 0x377 */
L00355:
    TR(0x00355); /* 0000:0355 cmp byte ptr cs:[0x13], 2 */
    TR(0x0035b); if (RB(CS_, 0x13) == 0x2) goto L0033f; /* 0000:035b je 0x33f */
L0035d:
    TR(0x0035d); WB(CS_, 0x13, (uint8_t)(RB(CS_, 0x13) + 1)); /* 0000:035d inc byte ptr cs:[0x13] */
    TR(0x00362); AL = RB(CS_, 0x17); /* 0000:0362 mov al, byte ptr cs:[0x17] */
    TR(0x00366); { uint8_t t_ = RB(CS_, 0x18); WB(CS_, 0x18, AL); AL = t_; } /* 0000:0366 xchg byte ptr cs:[0x18], al */
    TR(0x0036b); { uint8_t t_ = RB(CS_, 0x19); WB(CS_, 0x19, AL); AL = t_; } /* 0000:036b xchg byte ptr cs:[0x19], al */
    TR(0x00370); { uint8_t t_ = RB(CS_, 0x17); WB(CS_, 0x17, AL); AL = t_; } /* 0000:0370 xchg byte ptr cs:[0x17], al */
    TR(0x00375); goto L0039f; /* 0000:0375 jmp 0x39f */
L00377:
    TR(0x00377); /* 0000:0377 cmp byte ptr cs:[0x1e], 4 */
    TR(0x0037d); if (RB(CS_, 0x1e) != 0x4) goto L0033f; /* 0000:037d jne 0x33f */
    TR(0x0037f); /* 0000:037f cmp byte ptr cs:[0x13], 0 */
    TR(0x00385); if (RB(CS_, 0x13) == 0x0) goto L0033f; /* 0000:0385 je 0x33f */
    TR(0x00387); WB(CS_, 0x13, (uint8_t)(RB(CS_, 0x13) - 1)); /* 0000:0387 dec byte ptr cs:[0x13] */
    TR(0x0038c); AL = RB(CS_, 0x19); /* 0000:038c mov al, byte ptr cs:[0x19] */
    TR(0x00390); { uint8_t t_ = RB(CS_, 0x18); WB(CS_, 0x18, AL); AL = t_; } /* 0000:0390 xchg byte ptr cs:[0x18], al */
    TR(0x00395); { uint8_t t_ = RB(CS_, 0x17); WB(CS_, 0x17, AL); AL = t_; } /* 0000:0395 xchg byte ptr cs:[0x17], al */
    TR(0x0039a); { uint8_t t_ = RB(CS_, 0x19); WB(CS_, 0x19, AL); AL = t_; } /* 0000:039a xchg byte ptr cs:[0x19], al */
L0039f:
    TR(0x0039f); PUSH(AX); /* 0000:039f push ax */
    TR(0x003a0); PUSH(BX); /* 0000:03a0 push bx */
    TR(0x003a1); PUSH(DX); /* 0000:03a1 push dx */
    TR(0x003a2); PUSH(SI); /* 0000:03a2 push si */
    TR(0x003a3); DH = 0x7; /* 0000:03a3 mov dh, 7 */
    TR(0x003a5); DL = 0xe; /* 0000:03a5 mov dl, 0xe */
    TR(0x003a7); SI = 0x30f; /* 0000:03a7 lea si, [0x30f] */
    TR(0x003ab); BL = RB(CS_, 0x17); /* 0000:03ab mov bl, byte ptr cs:[0x17] */
    TR(0x003b0); PUSH(0x03b3); goto L0133c; /* 0000:03b0 call 0x133c */
L003b3:
    TR(0x003b3); SI = POP(); /* 0000:03b3 pop si */
    TR(0x003b4); DX = POP(); /* 0000:03b4 pop dx */
    TR(0x003b5); BX = POP(); /* 0000:03b5 pop bx */
    TR(0x003b6); AX = POP(); /* 0000:03b6 pop ax */
    TR(0x003b7); PUSH(AX); /* 0000:03b7 push ax */
    TR(0x003b8); PUSH(BX); /* 0000:03b8 push bx */
    TR(0x003b9); PUSH(DX); /* 0000:03b9 push dx */
    TR(0x003ba); PUSH(SI); /* 0000:03ba push si */
    TR(0x003bb); DH = 0x7; /* 0000:03bb mov dh, 7 */
    TR(0x003bd); DL = 0x14; /* 0000:03bd mov dl, 0x14 */
    TR(0x003bf); SI = 0x316; /* 0000:03bf lea si, [0x316] */
    TR(0x003c3); BL = RB(CS_, 0x18); /* 0000:03c3 mov bl, byte ptr cs:[0x18] */
    TR(0x003c8); PUSH(0x03cb); goto L0133c; /* 0000:03c8 call 0x133c */
L003cb:
    TR(0x003cb); SI = POP(); /* 0000:03cb pop si */
    TR(0x003cc); DX = POP(); /* 0000:03cc pop dx */
    TR(0x003cd); BX = POP(); /* 0000:03cd pop bx */
    TR(0x003ce); AX = POP(); /* 0000:03ce pop ax */
    TR(0x003cf); PUSH(AX); /* 0000:03cf push ax */
    TR(0x003d0); PUSH(BX); /* 0000:03d0 push bx */
    TR(0x003d1); PUSH(DX); /* 0000:03d1 push dx */
    TR(0x003d2); PUSH(SI); /* 0000:03d2 push si */
    TR(0x003d3); DH = 0x7; /* 0000:03d3 mov dh, 7 */
    TR(0x003d5); DL = 0x1b; /* 0000:03d5 mov dl, 0x1b */
    TR(0x003d7); SI = 0x31f; /* 0000:03d7 lea si, [0x31f] */
    TR(0x003db); BL = RB(CS_, 0x19); /* 0000:03db mov bl, byte ptr cs:[0x19] */
    TR(0x003e0); PUSH(0x03e3); goto L0133c; /* 0000:03e0 call 0x133c */
L003e3:
    TR(0x003e3); SI = POP(); /* 0000:03e3 pop si */
    TR(0x003e4); DX = POP(); /* 0000:03e4 pop dx */
    TR(0x003e5); BX = POP(); /* 0000:03e5 pop bx */
    TR(0x003e6); AX = POP(); /* 0000:03e6 pop ax */
    TR(0x003e7); PUSH(0x03ea); goto L0212f; /* 0000:03e7 call 0x212f */
L003ea:
    TR(0x003ea); goto L0033f; /* 0000:03ea jmp 0x33f */
L003ed:
    TR(0x003ed); AL = RB(CS_, 0x13); /* 0000:03ed mov al, byte ptr cs:[0x13] */
    TR(0x003f1); WB(CS_, 0x14, AL); /* 0000:03f1 mov byte ptr cs:[0x14], al */
    TR(0x003f5); { uint8_t a_ = RB(CS_, 0x14), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:03f5 cmp byte ptr cs:[0x14], 0 */
    TR(0x003fb); if (!ZF) goto L0042e; /* 0000:03fb jne 0x42e */
    TR(0x003fd); PUSH(0x0400); goto L011c9; /* 0000:03fd call 0x11c9 */
L00400:
    TR(0x00400); PUSH(0x0403); goto L01060; /* 0000:0400 call 0x1060 */
L00403:
    TR(0x00403); PUSH(AX); /* 0000:0403 push ax */
    TR(0x00404); PUSH(BX); /* 0000:0404 push bx */
    TR(0x00405); PUSH(DX); /* 0000:0405 push dx */
    TR(0x00406); PUSH(SI); /* 0000:0406 push si */
    TR(0x00407); DH = 0x0; /* 0000:0407 mov dh, 0 */
    TR(0x00409); DL = 0xc; /* 0000:0409 mov dl, 0xc */
    TR(0x0040b); SI = 0x4be; /* 0000:040b lea si, [0x4be] */
    TR(0x0040f); BL = 0x3; /* 0000:040f mov bl, 3 */
    TR(0x00411); PUSH(0x0414); goto L0133c; /* 0000:0411 call 0x133c */
L00414:
    TR(0x00414); SI = POP(); /* 0000:0414 pop si */
    TR(0x00415); DX = POP(); /* 0000:0415 pop dx */
    TR(0x00416); BX = POP(); /* 0000:0416 pop bx */
    TR(0x00417); AX = POP(); /* 0000:0417 pop ax */
    TR(0x00418); PUSH(0x041b); goto L00453; /* 0000:0418 call 0x453 */
L0041b:
    TR(0x0041b); /* 0000:041b cmp byte ptr cs:[0x15], 0 */
    TR(0x00421); if (RB(CS_, 0x15) != 0x0) goto L00426; /* 0000:0421 jne 0x426 */
    TR(0x00423); goto L00308; /* 0000:0423 jmp 0x308 */
L00426:
    TR(0x00426); PUSH(0x0429); goto L0054c; /* 0000:0426 call 0x54c */
L00429:
    TR(0x00429); PUSH(0x042c); goto L0018a; /* 0000:0429 call 0x18a */
L0042c:
    TR(0x0042c); goto L0044c; /* 0000:042c jmp 0x44c */
L0042e:
    TR(0x0042e); /* 0000:042e cmp byte ptr cs:[0x14], 1 */
    TR(0x00434); if (RB(CS_, 0x14) != 0x1) goto L0043b; /* 0000:0434 jne 0x43b */
L00436:
    TR(0x00436); PUSH(0x0439); goto L00611; /* 0000:0436 call 0x611 */
L00439:
    TR(0x00439); goto L00452; /* 0000:0439 jmp 0x452 */
L0043b:
    TR(0x0043b); { uint8_t a_ = RB(CS_, 0x14), b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:043b cmp byte ptr cs:[0x14], 2 */
    TR(0x00441); if (!ZF) goto L00452; /* 0000:0441 jne 0x452 */
L00443:
    TR(0x00443); PUSH(0x0446); goto L0018a; /* 0000:0443 call 0x18a */
L00446:
    TR(0x00446); PUSH(0x0449); goto L0083a; /* 0000:0446 call 0x83a */
L00449:
    TR(0x00449); PUSH(0x044c); goto L009cc; /* 0000:0449 call 0x9cc */
L0044c:
    TR(0x0044c); PUSH(0x044f); goto L00c36; /* 0000:044c call 0xc36 */
L0044f:
    TR(0x0044f); PUSH(0x0452); goto L00719; /* 0000:044f call 0x719 */
L00452:
    TR(0x00452); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0452 ret  */

/* ---- f_0000_0453 */
L00453:
    TR(0x00453); PUSH(0x0456); goto L0212f; /* 0000:0453 call 0x212f */
L00456:
    TR(0x00456); WB(CS_, 0x15, 0x0); /* 0000:0456 mov byte ptr cs:[0x15], 0 */
L0045c:
    TR(0x0045c); PUSH(0x045f); goto L0049b; /* 0000:045c call 0x49b */
L0045f:
    TR(0x0045f); PUSH(0x0462); goto L00fed; /* 0000:045f call 0xfed */
L00462:
    TR(0x00462); { uint8_t a_ = RB(CS_, 0x1d), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0462 cmp byte ptr cs:[0x1d], 0 */
    TR(0x00468); if (!ZF) goto L0049a; /* 0000:0468 jne 0x49a */
    TR(0x0046a); /* 0000:046a cmp byte ptr cs:[0x1f], 1 */
    TR(0x00470); if (RB(CS_, 0x1f) == 0x1) goto L0047c; /* 0000:0470 je 0x47c */
    TR(0x00472); /* 0000:0472 cmp byte ptr cs:[0x1f], 2 */
    TR(0x00478); if (RB(CS_, 0x1f) == 0x2) goto L0048b; /* 0000:0478 je 0x48b */
    TR(0x0047a); goto L0045f; /* 0000:047a jmp 0x45f */
L0047c:
    TR(0x0047c); /* 0000:047c cmp byte ptr cs:[0x15], 0 */
    TR(0x00482); if (RB(CS_, 0x15) == 0x0) goto L0045f; /* 0000:0482 je 0x45f */
    TR(0x00484); WB(CS_, 0x15, (uint8_t)(RB(CS_, 0x15) - 1)); /* 0000:0484 dec byte ptr cs:[0x15] */
    TR(0x00489); goto L0045c; /* 0000:0489 jmp 0x45c */
L0048b:
    TR(0x0048b); /* 0000:048b cmp byte ptr cs:[0x15], 5 */
    TR(0x00491); if ((int8_t)RB(CS_, 0x15) >= (int8_t)0x5) goto L0045f; /* 0000:0491 jge 0x45f */
    TR(0x00493); WB(CS_, 0x15, (uint8_t)(RB(CS_, 0x15) + 1)); /* 0000:0493 inc byte ptr cs:[0x15] */
    TR(0x00498); goto L0045c; /* 0000:0498 jmp 0x45c */
L0049a:
    TR(0x0049a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:049a ret  */

/* ---- f_0000_049b */
L0049b:
    TR(0x0049b); PUSH(BX); /* 0000:049b push bx */
    TR(0x0049c); BX = 0x1074; /* 0000:049c mov bx, 0x1074 */
    TR(0x0049f); WB(DS_, 0x11d5, 0x2); /* 0000:049f mov byte ptr [0x11d5], 2 */
    TR(0x004a4); WB(DS_, 0x11d6, 0x3); /* 0000:04a4 mov byte ptr [0x11d6], 3 */
    TR(0x004a9); /* 0000:04a9 cmp byte ptr cs:[0x15], 0 */
    TR(0x004af); if (RB(CS_, 0x15) != 0x0) goto L004b6; /* 0000:04af jne 0x4b6 */
    TR(0x004b1); WB(DS_, 0x11d6, 0x2); /* 0000:04b1 mov byte ptr [0x11d6], 2 */
L004b6:
    TR(0x004b6); PUSH(AX); /* 0000:04b6 push ax */
    TR(0x004b7); PUSH(BX); /* 0000:04b7 push bx */
    TR(0x004b8); PUSH(DX); /* 0000:04b8 push dx */
    TR(0x004b9); PUSH(SI); /* 0000:04b9 push si */
    TR(0x004ba); DH = RB(DS_, 0x11d5); /* 0000:04ba mov dh, byte ptr [0x11d5] */
    TR(0x004be); DL = 0xe; /* 0000:04be mov dl, 0xe */
    TR(0x004c0); SI = 0xc49; /* 0000:04c0 lea si, [0xc49] */
    TR(0x004c4); BL = RB(DS_, 0x11d6); /* 0000:04c4 mov bl, byte ptr [0x11d6] */
    TR(0x004c8); PUSH(0x04cb); goto L0133c; /* 0000:04c8 call 0x133c */
L004cb:
    TR(0x004cb); SI = POP(); /* 0000:04cb pop si */
    TR(0x004cc); DX = POP(); /* 0000:04cc pop dx */
    TR(0x004cd); BX = POP(); /* 0000:04cd pop bx */
    TR(0x004ce); AX = POP(); /* 0000:04ce pop ax */
    TR(0x004cf); WB(DS_, 0x11d5, (uint8_t)(RB(DS_, 0x11d5) + 1)); /* 0000:04cf inc byte ptr [0x11d5] */
    TR(0x004d3); PUSH(0x04d6); goto L004e4; /* 0000:04d3 call 0x4e4 */
L004d6:
    TR(0x004d6); PUSH(0x04d9); goto L004e4; /* 0000:04d6 call 0x4e4 */
L004d9:
    TR(0x004d9); PUSH(0x04dc); goto L004e4; /* 0000:04d9 call 0x4e4 */
L004dc:
    TR(0x004dc); PUSH(0x04df); goto L004e4; /* 0000:04dc call 0x4e4 */
L004df:
    TR(0x004df); PUSH(0x04e2); goto L004e4; /* 0000:04df call 0x4e4 */
L004e2:
    TR(0x004e2); BX = POP(); /* 0000:04e2 pop bx */
    TR(0x004e3); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:04e3 ret  */

/* ---- f_0000_04e4 */
L004e4:
    TR(0x004e4); WB(DS_, 0x11d6, 0x3); /* 0000:04e4 mov byte ptr [0x11d6], 3 */
    TR(0x004e9); AL = RB(CS_, 0x15); /* 0000:04e9 mov al, byte ptr cs:[0x15] */
    TR(0x004ed); AL += 0x2; /* 0000:04ed add al, 2 */
    TR(0x004ef); /* 0000:04ef cmp al, byte ptr [0x11d5] */
    TR(0x004f3); if (AL != RB(DS_, 0x11d5)) goto L004fa; /* 0000:04f3 jne 0x4fa */
    TR(0x004f5); WB(DS_, 0x11d6, 0x2); /* 0000:04f5 mov byte ptr [0x11d6], 2 */
L004fa:
    TR(0x004fa); PUSH(AX); /* 0000:04fa push ax */
    TR(0x004fb); PUSH(BX); /* 0000:04fb push bx */
    TR(0x004fc); PUSH(DX); /* 0000:04fc push dx */
    TR(0x004fd); PUSH(SI); /* 0000:04fd push si */
    TR(0x004fe); DH = RB(DS_, 0x11d5); /* 0000:04fe mov dh, byte ptr [0x11d5] */
    TR(0x00502); DL = 0xe; /* 0000:0502 mov dl, 0xe */
    TR(0x00504); SI = BX; /* 0000:0504 lea si, [bx] */
    TR(0x00506); BL = RB(DS_, 0x11d6); /* 0000:0506 mov bl, byte ptr [0x11d6] */
    TR(0x0050a); PUSH(0x050d); goto L0133c; /* 0000:050a call 0x133c */
L0050d:
    TR(0x0050d); SI = POP(); /* 0000:050d pop si */
    TR(0x0050e); DX = POP(); /* 0000:050e pop dx */
    TR(0x0050f); BX = POP(); /* 0000:050f pop bx */
    TR(0x00510); AX = POP(); /* 0000:0510 pop ax */
    TR(0x00511); PUSH(AX); /* 0000:0511 push ax */
    TR(0x00512); PUSH(BX); /* 0000:0512 push bx */
    TR(0x00513); PUSH(DX); /* 0000:0513 push dx */
    TR(0x00514); PUSH(SI); /* 0000:0514 push si */
    TR(0x00515); DH = RB(DS_, 0x11d5); /* 0000:0515 mov dh, byte ptr [0x11d5] */
    TR(0x00519); DL = 0x17; /* 0000:0519 mov dl, 0x17 */
    TR(0x0051b); SI = 0xc5d; /* 0000:051b lea si, [0xc5d] */
    TR(0x0051f); BL = RB(DS_, 0x11d6); /* 0000:051f mov bl, byte ptr [0x11d6] */
    TR(0x00523); PUSH(0x0526); goto L0133c; /* 0000:0523 call 0x133c */
L00526:
    TR(0x00526); SI = POP(); /* 0000:0526 pop si */
    TR(0x00527); DX = POP(); /* 0000:0527 pop dx */
    TR(0x00528); BX = POP(); /* 0000:0528 pop bx */
    TR(0x00529); AX = POP(); /* 0000:0529 pop ax */
    TR(0x0052a); BX += 0xa; /* 0000:052a add bx, 0xa */
    TR(0x0052d); PUSH(AX); /* 0000:052d push ax */
    TR(0x0052e); PUSH(BX); /* 0000:052e push bx */
    TR(0x0052f); PUSH(DX); /* 0000:052f push dx */
    TR(0x00530); PUSH(SI); /* 0000:0530 push si */
    TR(0x00531); DH = RB(DS_, 0x11d5); /* 0000:0531 mov dh, byte ptr [0x11d5] */
    TR(0x00535); DL = 0x18; /* 0000:0535 mov dl, 0x18 */
    TR(0x00537); SI = BX; /* 0000:0537 lea si, [bx] */
    TR(0x00539); BL = RB(DS_, 0x11d6); /* 0000:0539 mov bl, byte ptr [0x11d6] */
    TR(0x0053d); PUSH(0x0540); goto L0133c; /* 0000:053d call 0x133c */
L00540:
    TR(0x00540); SI = POP(); /* 0000:0540 pop si */
    TR(0x00541); DX = POP(); /* 0000:0541 pop dx */
    TR(0x00542); BX = POP(); /* 0000:0542 pop bx */
    TR(0x00543); AX = POP(); /* 0000:0543 pop ax */
    TR(0x00544); { uint16_t a_ = BX, b_ = 0xa; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:0544 add bx, 0xa */
    TR(0x00547); { uint8_t a_ = RB(DS_, 0x11d5), b_ = 1; unsigned r_ = (unsigned)a_ + 1;   WB(DS_, 0x11d5, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 0000:0547 inc byte ptr [0x11d5] */
    TR(0x0054b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:054b ret  */

/* ---- f_0000_054c */
L0054c:
    TR(0x0054c); PUSH(BX); /* 0000:054c push bx */
    TR(0x0054d); WW(CS_, 0x21, 0x2); /* 0000:054d mov word ptr cs:[0x21], 2 */
    TR(0x00554); WW(CS_, 0x23, 0x2); /* 0000:0554 mov word ptr cs:[0x23], 2 */
    TR(0x0055b); WB(CS_, 0x20, 0x4); /* 0000:055b mov byte ptr cs:[0x20], 4 */
    TR(0x00561); AL = RB(CS_, 0x15); /* 0000:0561 mov al, byte ptr cs:[0x15] */
    TR(0x00565); AL -= 0x1; /* 0000:0565 sub al, 1 */
    TR(0x00567); AH = 0x0; /* 0000:0567 mov ah, 0 */
    TR(0x00569); PUSH(AX); /* 0000:0569 push ax */
    TR(0x0056a); BX = 0x14; /* 0000:056a mov bx, 0x14 */
    TR(0x0056d); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)BX; AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:056d imul bx */
    TR(0x0056f); BX = AX; /* 0000:056f mov bx, ax */
    TR(0x00571); AX = (uint16_t)(BX + 0x1074); /* 0000:0571 lea ax, [bx + 0x1074] */
    TR(0x00575); PUSH(AX); /* 0000:0575 push ax */
    TR(0x00576); WW(CS_, 0x25, AX); /* 0000:0576 mov word ptr cs:[0x25], ax */
    TR(0x0057a); AX = 0x4d9; /* 0000:057a lea ax, [0x4d9] */
    TR(0x0057e); WW(CS_, 0x27, AX); /* 0000:057e mov word ptr cs:[0x27], ax */
    TR(0x00582); PUSH(0x0585); goto L01143; /* 0000:0582 call 0x1143 */
L00585:
    TR(0x00585); WB(CS_, 0x13, 0x0); /* 0000:0585 mov byte ptr cs:[0x13], 0 */
    TR(0x0058b); PUSH(0x058e); goto L0098a; /* 0000:058b call 0x98a */
L0058e:
    TR(0x0058e); AX = SEG(0x1767); /* 0000:058e mov ax, 0x1767 */
    TR(0x00591); ES_ = AX; /* 0000:0591 mov es, ax */
    TR(0x00593); /* 0000:0593 cmp byte ptr cs:[0x13], 0 */
    TR(0x00599); if (RB(CS_, 0x13) == 0x0) goto L005e2; /* 0000:0599 je 0x5e2 */
    TR(0x0059b); AX = POP(); /* 0000:059b pop ax */
    TR(0x0059c); SI = AX; /* 0000:059c mov si, ax */
    TR(0x0059e); DI = 0xc73; /* 0000:059e mov di, 0xc73 */
    TR(0x005a1); CX = 0xa; /* 0000:05a1 mov cx, 0xa */
    TR(0x005a4); REP_MOVSB(DS_); /* 0000:05a4 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005a6); CX = 0xa; /* 0000:05a6 mov cx, 0xa */
    TR(0x005a9); DI = 0xc69; /* 0000:05a9 mov di, 0xc69 */
    TR(0x005ac); REP_MOVSB(DS_); /* 0000:05ac rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005ae); SI = 0x10d8; /* 0000:05ae mov si, 0x10d8 */
    TR(0x005b1); AL = RB(CS_, 0x15); /* 0000:05b1 mov al, byte ptr cs:[0x15] */
    TR(0x005b5); AL -= 0x1; /* 0000:05b5 sub al, 1 */
    TR(0x005b7); AH = 0x0; /* 0000:05b7 mov ah, 0 */
    TR(0x005b9); BX = 0x20; /* 0000:05b9 mov bx, 0x20 */
    TR(0x005bc); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)BX; AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:05bc imul bx */
    TR(0x005be); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:05be add si, ax */
    TR(0x005c0); DI = 0x1192; /* 0000:05c0 mov di, 0x1192 */
    TR(0x005c3); CX = 0x8; /* 0000:05c3 mov cx, 8 */
    TR(0x005c6); REP_MOVSB(DS_); /* 0000:05c6 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005c8); DI = 0x118a; /* 0000:05c8 mov di, 0x118a */
    TR(0x005cb); CX = 0x8; /* 0000:05cb mov cx, 8 */
    TR(0x005ce); REP_MOVSB(DS_); /* 0000:05ce rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005d0); DI = 0x11a2; /* 0000:05d0 mov di, 0x11a2 */
    TR(0x005d3); CX = 0x8; /* 0000:05d3 mov cx, 8 */
    TR(0x005d6); REP_MOVSB(DS_); /* 0000:05d6 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005d8); DI = 0x119a; /* 0000:05d8 mov di, 0x119a */
    TR(0x005db); CX = 0x8; /* 0000:05db mov cx, 8 */
    TR(0x005de); REP_MOVSB(DS_); /* 0000:05de rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005e0); goto L00607; /* 0000:05e0 jmp 0x607 */
L005e2:
    TR(0x005e2); AX = POP(); /* 0000:05e2 pop ax */
    TR(0x005e3); SI = AX; /* 0000:05e3 mov si, ax */
    TR(0x005e5); DI = 0xc69; /* 0000:05e5 mov di, 0xc69 */
    TR(0x005e8); CX = 0x14; /* 0000:05e8 mov cx, 0x14 */
    TR(0x005eb); REP_MOVSB(DS_); /* 0000:05eb rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x005ed); SI = 0x10d8; /* 0000:05ed mov si, 0x10d8 */
    TR(0x005f0); AL = RB(CS_, 0x15); /* 0000:05f0 mov al, byte ptr cs:[0x15] */
    TR(0x005f4); AL -= 0x1; /* 0000:05f4 sub al, 1 */
    TR(0x005f6); AH = 0x0; /* 0000:05f6 mov ah, 0 */
    TR(0x005f8); BX = 0x20; /* 0000:05f8 mov bx, 0x20 */
    TR(0x005fb); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)BX; AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:05fb imul bx */
    TR(0x005fd); { uint16_t a_ = SI, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:05fd add si, ax */
    TR(0x005ff); DI = 0x118a; /* 0000:05ff mov di, 0x118a */
    TR(0x00602); CX = 0x20; /* 0000:0602 mov cx, 0x20 */
    TR(0x00605); REP_MOVSB(DS_); /* 0000:0605 rep movsb byte ptr es:[di], byte ptr [si] */
L00607:
    TR(0x00607); PUSH(0x060a); goto L00fcc; /* 0000:0607 call 0xfcc */
L0060a:
    TR(0x0060a); AX = POP(); /* 0000:060a pop ax */
    TR(0x0060b); WB(CS_, 0x13, AL); /* 0000:060b mov byte ptr cs:[0x13], al */
    TR(0x0060f); BX = POP(); /* 0000:060f pop bx */
    TR(0x00610); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0610 ret  */

/* ---- f_0000_0611 */
L00611:
    TR(0x00611); PUSH(DX); /* 0000:0611 push dx */
    TR(0x00612); AH = 0x0; /* 0000:0612 mov ah, 0 */
    TR(0x00614); do_int(0x1a); /* 0000:0614 int 0x1a */
L00616:
    TR(0x00616); DX &= 0xf; /* 0000:0616 and dx, 0xf */
    TR(0x00619); WW(DS_, 0x11d7, DX); /* 0000:0619 mov word ptr [0x11d7], dx */
    TR(0x0061d); DX = POP(); /* 0000:061d pop dx */
    TR(0x0061e); WB(CS_, 0x16, 0x0); /* 0000:061e mov byte ptr cs:[0x16], 0 */
    TR(0x00624); BX = RW(DS_, 0x11db); /* 0000:0624 mov bx, word ptr [0x11db] */
    TR(0x00628); WW(CS_, 0x3c, BX); /* 0000:0628 mov word ptr cs:[0x3c], bx */
    TR(0x0062d); BX = 0x0; /* 0000:062d mov bx, 0 */
    TR(0x00630); CX = 0x10; /* 0000:0630 mov cx, 0x10 */
L00633:
    TR(0x00633); WB(CS_, (uint16_t)(BX + 0x2c), 0xff); /* 0000:0633 mov byte ptr cs:[bx + 0x2c], 0xff */
    TR(0x00639); BX++; /* 0000:0639 inc bx */
    TR(0x0063a); if (--CX) goto L00633; /* 0000:063a loop 0x633 */
L0063c:
    TR(0x0063c); WW(CS_, 0x3e, 0x1); /* 0000:063c mov word ptr cs:[0x3e], 1 */
    TR(0x00643); WB(CS_, 0x40, 0x0); /* 0000:0643 mov byte ptr cs:[0x40], 0 */
    TR(0x00649); WB(CS_, 0x41, 0x0); /* 0000:0649 mov byte ptr cs:[0x41], 0 */
    TR(0x0064f); WB(CS_, 0x42, 0x0); /* 0000:064f mov byte ptr cs:[0x42], 0 */
L00655:
    TR(0x00655); CX = RW(DS_, 0x11d7); /* 0000:0655 mov cx, word ptr [0x11d7] */
L00659:
    TR(0x00659); PUSH(0x065c); goto L00afc; /* 0000:0659 call 0xafc */
L0065c:
    TR(0x0065c); if (--CX) goto L00659; /* 0000:065c loop 0x659 */
L0065e:
    TR(0x0065e); /* 0000:065e cmp word ptr cs:[0x3c], -1 */
    TR(0x00664); if (RW(CS_, 0x3c) == 0xffff) goto L0068c; /* 0000:0664 je 0x68c */
L00666:
    TR(0x00666); BX = RW(CS_, 0x3c); /* 0000:0666 mov bx, word ptr cs:[0x3c] */
    TR(0x0066b); AL = RB(CS_, 0x40); /* 0000:066b mov al, byte ptr cs:[0x40] */
    TR(0x0066f); WB(CS_, (uint16_t)(BX + 0x2c), AL); /* 0000:066f mov byte ptr cs:[bx + 0x2c], al */
    TR(0x00674); PUSH(0x0677); goto L00abf; /* 0000:0674 call 0xabf */
L00677:
    TR(0x00677); WB(CS_, 0x40, (uint8_t)(RB(CS_, 0x40) ^ 0x1)); /* 0000:0677 xor byte ptr cs:[0x40], 1 */
    TR(0x0067d); AX = RW(DS_, 0x11d7); /* 0000:067d mov ax, word ptr [0x11d7] */
    TR(0x00680); AX += RW(DS_, 0x11d9); /* 0000:0680 add ax, word ptr [0x11d9] */
    TR(0x00684); AX &= 0xf; /* 0000:0684 and ax, 0xf */
    TR(0x00687); WW(DS_, 0x11d7, AX); /* 0000:0687 mov word ptr [0x11d7], ax */
    TR(0x0068a); goto L00655; /* 0000:068a jmp 0x655 */
L0068c:
    TR(0x0068c); WB(CS_, 0x40, 0x0); /* 0000:068c mov byte ptr cs:[0x40], 0 */
    TR(0x00692); WW(CS_, 0x47, 0x0); /* 0000:0692 mov word ptr cs:[0x47], 0 */
    TR(0x00699); CX = 0x4; /* 0000:0699 mov cx, 4 */
    TR(0x0069c); AX = 0x0; /* 0000:069c mov ax, 0 */
L0069f:
    TR(0x0069f); AX += 0x3; /* 0000:069f add ax, 3 */
    TR(0x006a2); AX &= 0x7; /* 0000:06a2 and ax, 7 */
    TR(0x006a5); WW(CS_, 0x49, AX); /* 0000:06a5 mov word ptr cs:[0x49], ax */
    TR(0x006a9); PUSH(0x06ac); goto L00f14; /* 0000:06a9 call 0xf14 */
L006ac:
    TR(0x006ac); WW(CS_, 0x47, AX); /* 0000:06ac mov word ptr cs:[0x47], ax */
    TR(0x006b0); if (--CX) goto L0069f; /* 0000:06b0 loop 0x69f */
L006b2:
    TR(0x006b2); WW(CS_, 0x47, 0x0); /* 0000:06b2 mov word ptr cs:[0x47], 0 */
    TR(0x006b9); CX = 0x4; /* 0000:06b9 mov cx, 4 */
    TR(0x006bc); AX = 0x0; /* 0000:06bc mov ax, 0 */
L006bf:
    TR(0x006bf); AX += 0x5; /* 0000:06bf add ax, 5 */
    TR(0x006c2); AX &= 0x7; /* 0000:06c2 and ax, 7 */
    TR(0x006c5); WW(CS_, 0x49, AX); /* 0000:06c5 mov word ptr cs:[0x49], ax */
    TR(0x006c9); PUSH(0x06cc); goto L00f42; /* 0000:06c9 call 0xf42 */
L006cc:
    TR(0x006cc); WW(CS_, 0x47, AX); /* 0000:06cc mov word ptr cs:[0x47], ax */
    TR(0x006d0); if (--CX) goto L006bf; /* 0000:06d0 loop 0x6bf */
L006d2:
    TR(0x006d2); WB(CS_, 0x40, 0x1); /* 0000:06d2 mov byte ptr cs:[0x40], 1 */
    TR(0x006d8); WW(CS_, 0x47, 0x0); /* 0000:06d8 mov word ptr cs:[0x47], 0 */
    TR(0x006df); CX = 0x4; /* 0000:06df mov cx, 4 */
    TR(0x006e2); AX = 0x0; /* 0000:06e2 mov ax, 0 */
L006e5:
    TR(0x006e5); AX += 0x7; /* 0000:06e5 add ax, 7 */
    TR(0x006e8); AX &= 0x7; /* 0000:06e8 and ax, 7 */
    TR(0x006eb); WW(CS_, 0x49, AX); /* 0000:06eb mov word ptr cs:[0x49], ax */
    TR(0x006ef); PUSH(0x06f2); goto L00f14; /* 0000:06ef call 0xf14 */
L006f2:
    TR(0x006f2); WW(CS_, 0x47, AX); /* 0000:06f2 mov word ptr cs:[0x47], ax */
    TR(0x006f6); if (--CX) goto L006e5; /* 0000:06f6 loop 0x6e5 */
L006f8:
    TR(0x006f8); WW(CS_, 0x47, 0x0); /* 0000:06f8 mov word ptr cs:[0x47], 0 */
    TR(0x006ff); CX = 0x4; /* 0000:06ff mov cx, 4 */
    TR(0x00702); AX = 0x0; /* 0000:0702 mov ax, 0 */
L00705:
    TR(0x00705); AX += 0x9; /* 0000:0705 add ax, 9 */
    TR(0x00708); AX &= 0x7; /* 0000:0708 and ax, 7 */
    TR(0x0070b); WW(CS_, 0x49, AX); /* 0000:070b mov word ptr cs:[0x49], ax */
    TR(0x0070f); PUSH(0x0712); goto L00f42; /* 0000:070f call 0xf42 */
L00712:
    TR(0x00712); WW(CS_, 0x47, AX); /* 0000:0712 mov word ptr cs:[0x47], ax */
    TR(0x00716); if (--CX) goto L00705; /* 0000:0716 loop 0x705 */
L00718:
    TR(0x00718); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0718 ret  */

/* ---- f_0000_0719 */
L00719:
    TR(0x00719); WW(CS_, 0x21, 0x2); /* 0000:0719 mov word ptr cs:[0x21], 2 */
    TR(0x00720); WW(CS_, 0x23, 0x2); /* 0000:0720 mov word ptr cs:[0x23], 2 */
    TR(0x00727); AX = 0x8e1; /* 0000:0727 lea ax, [0x8e1] */
    TR(0x0072b); WW(CS_, 0x27, AX); /* 0000:072b mov word ptr cs:[0x27], ax */
    TR(0x0072f); AX = 0xc39; /* 0000:072f lea ax, [0xc39] */
    TR(0x00733); WW(CS_, 0x25, AX); /* 0000:0733 mov word ptr cs:[0x25], ax */
    TR(0x00737); WB(CS_, 0x20, 0x4); /* 0000:0737 mov byte ptr cs:[0x20], 4 */
    TR(0x0073d); WB(CS_, 0x13, 0x0); /* 0000:073d mov byte ptr cs:[0x13], 0 */
    TR(0x00743); PUSH(0x0746); goto L01143; /* 0000:0743 call 0x1143 */
L00746:
    TR(0x00746); PUSH(0x0749); goto L0098a; /* 0000:0746 call 0x98a */
L00749:
    TR(0x00749); AL = RB(CS_, 0x13); /* 0000:0749 mov al, byte ptr cs:[0x13] */
    TR(0x0074d); WB(CS_, 0x16, AL); /* 0000:074d mov byte ptr cs:[0x16], al */
    TR(0x00751); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0751 ret  */

/* ---- f_0000_0752 */
L00752:
    TR(0x00752); PUSH(0x0755); goto L023e9; /* 0000:0752 call 0x23e9 */
L00755:
    TR(0x00755); WW(CS_, 0x21, 0x2); /* 0000:0755 mov word ptr cs:[0x21], 2 */
    TR(0x0075c); WW(CS_, 0x23, 0x2); /* 0000:075c mov word ptr cs:[0x23], 2 */
    TR(0x00763); AX = 0x9ac; /* 0000:0763 lea ax, [0x9ac] */
    TR(0x00767); WW(CS_, 0x27, AX); /* 0000:0767 mov word ptr cs:[0x27], ax */
    TR(0x0076b); AX = 0xc39; /* 0000:076b lea ax, [0xc39] */
    TR(0x0076f); WW(CS_, 0x25, AX); /* 0000:076f mov word ptr cs:[0x25], ax */
L00773:
    TR(0x00773); PUSH(0x0776); goto L01143; /* 0000:0773 call 0x1143 */
L00776:
    TR(0x00776); PUSH(AX); /* 0000:0776 push ax */
    TR(0x00777); PUSH(BX); /* 0000:0777 push bx */
    TR(0x00778); PUSH(DX); /* 0000:0778 push dx */
    TR(0x00779); PUSH(SI); /* 0000:0779 push si */
    TR(0x0077a); DH = 0x18; /* 0000:077a mov dh, 0x18 */
    TR(0x0077c); DL = 0x1; /* 0000:077c mov dl, 1 */
    TR(0x0077e); SI = 0xc69; /* 0000:077e lea si, [0xc69] */
    TR(0x00782); BL = 0x3; /* 0000:0782 mov bl, 3 */
    TR(0x00784); PUSH(0x0787); goto L0133c; /* 0000:0784 call 0x133c */
L00787:
    TR(0x00787); SI = POP(); /* 0000:0787 pop si */
    TR(0x00788); DX = POP(); /* 0000:0788 pop dx */
    TR(0x00789); BX = POP(); /* 0000:0789 pop bx */
    TR(0x0078a); AX = POP(); /* 0000:078a pop ax */
    TR(0x0078b); PUSH(AX); /* 0000:078b push ax */
    TR(0x0078c); PUSH(BX); /* 0000:078c push bx */
    TR(0x0078d); PUSH(DX); /* 0000:078d push dx */
    TR(0x0078e); PUSH(SI); /* 0000:078e push si */
    TR(0x0078f); DH = 0x18; /* 0000:078f mov dh, 0x18 */
    TR(0x00791); DL = 0xb; /* 0000:0791 mov dl, 0xb */
    TR(0x00793); SI = 0xc5d; /* 0000:0793 lea si, [0xc5d] */
    TR(0x00797); BL = 0x3; /* 0000:0797 mov bl, 3 */
    TR(0x00799); PUSH(0x079c); goto L0133c; /* 0000:0799 call 0x133c */
L0079c:
    TR(0x0079c); SI = POP(); /* 0000:079c pop si */
    TR(0x0079d); DX = POP(); /* 0000:079d pop dx */
    TR(0x0079e); BX = POP(); /* 0000:079e pop bx */
    TR(0x0079f); AX = POP(); /* 0000:079f pop ax */
    TR(0x007a0); PUSH(AX); /* 0000:07a0 push ax */
    TR(0x007a1); PUSH(BX); /* 0000:07a1 push bx */
    TR(0x007a2); PUSH(DX); /* 0000:07a2 push dx */
    TR(0x007a3); PUSH(SI); /* 0000:07a3 push si */
    TR(0x007a4); DH = 0x18; /* 0000:07a4 mov dh, 0x18 */
    TR(0x007a6); DL = 0xc; /* 0000:07a6 mov dl, 0xc */
    TR(0x007a8); SI = 0xc73; /* 0000:07a8 lea si, [0xc73] */
    TR(0x007ac); BL = 0x3; /* 0000:07ac mov bl, 3 */
    TR(0x007ae); PUSH(0x07b1); goto L0133c; /* 0000:07ae call 0x133c */
L007b1:
    TR(0x007b1); SI = POP(); /* 0000:07b1 pop si */
    TR(0x007b2); DX = POP(); /* 0000:07b2 pop dx */
    TR(0x007b3); BX = POP(); /* 0000:07b3 pop bx */
    TR(0x007b4); AX = POP(); /* 0000:07b4 pop ax */
    TR(0x007b5); WB(CS_, 0x20, 0x4); /* 0000:07b5 mov byte ptr cs:[0x20], 4 */
    TR(0x007bb); WB(CS_, 0x13, 0x0); /* 0000:07bb mov byte ptr cs:[0x13], 0 */
    TR(0x007c1); PUSH(0x07c4); goto L0098a; /* 0000:07c1 call 0x98a */
L007c4:
    TR(0x007c4); { uint8_t a_ = RB(CS_, 0x13), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:07c4 cmp byte ptr cs:[0x13], 0 */
    TR(0x007ca); if (ZF) goto L007d7; /* 0000:07ca je 0x7d7 */
    TR(0x007cc); PUSH(0x07cf); goto L007d8; /* 0000:07cc call 0x7d8 */
L007cf:
    TR(0x007cf); { uint8_t a_ = RB(CS_, 0x15), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:07cf cmp byte ptr cs:[0x15], 0 */
    TR(0x007d5); if (ZF) goto L00773; /* 0000:07d5 je 0x773 */
L007d7:
    TR(0x007d7); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:07d7 ret  */

/* ---- f_0000_07d8 */
L007d8:
    TR(0x007d8); AX = SEG(0x1767); /* 0000:07d8 mov ax, 0x1767 */
    TR(0x007db); ES_ = AX; /* 0000:07db mov es, ax */
    TR(0x007dd); WB(CS_, 0x15, 0x0); /* 0000:07dd mov byte ptr cs:[0x15], 0 */
    TR(0x007e3); PUSH(0x07e6); goto L011c9; /* 0000:07e3 call 0x11c9 */
L007e6:
    TR(0x007e6); PUSH(0x07e9); goto L01060; /* 0000:07e6 call 0x1060 */
L007e9:
    TR(0x007e9); PUSH(AX); /* 0000:07e9 push ax */
    TR(0x007ea); PUSH(BX); /* 0000:07ea push bx */
    TR(0x007eb); PUSH(DX); /* 0000:07eb push dx */
    TR(0x007ec); PUSH(SI); /* 0000:07ec push si */
    TR(0x007ed); DH = 0x0; /* 0000:07ed mov dh, 0 */
    TR(0x007ef); DL = 0xc; /* 0000:07ef mov dl, 0xc */
    TR(0x007f1); SI = 0xa77; /* 0000:07f1 lea si, [0xa77] */
    TR(0x007f5); BL = 0x3; /* 0000:07f5 mov bl, 3 */
    TR(0x007f7); PUSH(0x07fa); goto L0133c; /* 0000:07f7 call 0x133c */
L007fa:
    TR(0x007fa); SI = POP(); /* 0000:07fa pop si */
    TR(0x007fb); DX = POP(); /* 0000:07fb pop dx */
    TR(0x007fc); BX = POP(); /* 0000:07fc pop bx */
    TR(0x007fd); AX = POP(); /* 0000:07fd pop ax */
    TR(0x007fe); PUSH(0x0801); goto L00453; /* 0000:07fe call 0x453 */
L00801:
    TR(0x00801); AL = RB(CS_, 0x15); /* 0000:0801 mov al, byte ptr cs:[0x15] */
    TR(0x00805); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0805 cmp al, 0 */
    TR(0x00807); if (ZF) goto L00839; /* 0000:0807 je 0x839 */
    TR(0x00809); AL -= 0x1; /* 0000:0809 sub al, 1 */
    TR(0x0080b); AH = 0x0; /* 0000:080b mov ah, 0 */
    TR(0x0080d); PUSH(AX); /* 0000:080d push ax */
    TR(0x0080e); BX = 0x14; /* 0000:080e mov bx, 0x14 */
    TR(0x00811); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)BX; AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:0811 imul bx */
    TR(0x00813); DI = 0x1074; /* 0000:0813 mov di, 0x1074 */
    TR(0x00816); DI += AX; /* 0000:0816 add di, ax */
    TR(0x00818); SI = 0xc69; /* 0000:0818 mov si, 0xc69 */
    TR(0x0081b); CX = 0x14; /* 0000:081b mov cx, 0x14 */
    TR(0x0081e); REP_MOVSB(DS_); /* 0000:081e rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x00820); AX = POP(); /* 0000:0820 pop ax */
    TR(0x00821); BX = 0x20; /* 0000:0821 mov bx, 0x20 */
    TR(0x00824); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)BX; AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:0824 imul bx */
    TR(0x00826); DI = 0x10d8; /* 0000:0826 mov di, 0x10d8 */
    TR(0x00829); DI += AX; /* 0000:0829 add di, ax */
    TR(0x0082b); SI = 0x118a; /* 0000:082b mov si, 0x118a */
    TR(0x0082e); CX = 0x20; /* 0000:082e mov cx, 0x20 */
    TR(0x00831); REP_MOVSB(DS_); /* 0000:0831 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x00833); PUSH(0x0836); goto L0049b; /* 0000:0833 call 0x49b */
L00836:
    TR(0x00836); PUSH(0x0839); goto L0119b; /* 0000:0836 call 0x119b */
L00839:
    TR(0x00839); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0839 ret  */

/* ---- f_0000_083a */
L0083a:
    TR(0x0083a); WW(CS_, 0x21, 0x4); /* 0000:083a mov word ptr cs:[0x21], 4 */
    TR(0x00841); WW(CS_, 0x23, 0x5); /* 0000:0841 mov word ptr cs:[0x23], 5 */
    TR(0x00848); WB(CS_, 0x20, 0x4); /* 0000:0848 mov byte ptr cs:[0x20], 4 */
    TR(0x0084e); AX = 0xc2a; /* 0000:084e lea ax, [0xc2a] */
    TR(0x00852); WW(CS_, 0x25, AX); /* 0000:0852 mov word ptr cs:[0x25], ax */
    TR(0x00856); AX = 0x5a4; /* 0000:0856 lea ax, [0x5a4] */
    TR(0x0085a); WW(CS_, 0x27, AX); /* 0000:085a mov word ptr cs:[0x27], ax */
    TR(0x0085e); PUSH(0x0861); goto L01143; /* 0000:085e call 0x1143 */
L00861:
    TR(0x00861); WB(CS_, 0x13, 0x0); /* 0000:0861 mov byte ptr cs:[0x13], 0 */
    TR(0x00867); PUSH(0x086a); goto L0098a; /* 0000:0867 call 0x98a */
L0086a:
    TR(0x0086a); AL = RB(CS_, 0x13); /* 0000:086a mov al, byte ptr cs:[0x13] */
    TR(0x0086e); WB(CS_, 0x1a, AL); /* 0000:086e mov byte ptr cs:[0x1a], al */
    TR(0x00872); PUSH(0x0875); goto L0088e; /* 0000:0872 call 0x88e */
L00875:
    TR(0x00875); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0875 ret  */

/* ---- f_0000_0876 */
L00876:
    TR(0x00876); PUSH(SI); /* 0000:0876 push si */
    TR(0x00877); PUSH(CX); /* 0000:0877 push cx */
    TR(0x00878); CX = 0x6; /* 0000:0878 mov cx, 6 */
L0087b:
    TR(0x0087b); PUSH(CX); /* 0000:087b push cx */
    TR(0x0087c); SI = CX; /* 0000:087c mov si, cx */
    TR(0x0087e); PUSH(0x0881); goto L025e0; /* 0000:087e call 0x25e0 */
L00881:
    TR(0x00881); PUSH(0x0884); goto L021ef; /* 0000:0881 call 0x21ef */
L00884:
    TR(0x00884); CX = POP(); /* 0000:0884 pop cx */
    TR(0x00885); CX++; /* 0000:0885 inc cx */
    TR(0x00886); { uint16_t a_ = CX, b_ = 0x14; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0886 cmp cx, 0x14 */
    TR(0x00889); if (ZF || SF != OF) goto L0087b; /* 0000:0889 jle 0x87b */
L0088b:
    TR(0x0088b); CX = POP(); /* 0000:088b pop cx */
    TR(0x0088c); SI = POP(); /* 0000:088c pop si */
    TR(0x0088d); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:088d ret  */

/* ---- f_0000_088e */
L0088e:
    TR(0x0088e); PUSH(AX); /* 0000:088e push ax */
    TR(0x0088f); PUSH(CX); /* 0000:088f push cx */
    TR(0x00890); PUSH(DX); /* 0000:0890 push dx */
    TR(0x00891); PUSH(0x0894); goto L01060; /* 0000:0891 call 0x1060 */
L00894:
    TR(0x00894); PUSH(AX); /* 0000:0894 push ax */
    TR(0x00895); PUSH(BX); /* 0000:0895 push bx */
    TR(0x00896); PUSH(DX); /* 0000:0896 push dx */
    TR(0x00897); PUSH(SI); /* 0000:0897 push si */
    TR(0x00898); DH = 0x0; /* 0000:0898 mov dh, 0 */
    TR(0x0089a); DL = 0xc; /* 0000:089a mov dl, 0xc */
    TR(0x0089c); SI = 0xc69; /* 0000:089c lea si, [0xc69] */
    TR(0x008a0); BL = 0x3; /* 0000:08a0 mov bl, 3 */
    TR(0x008a2); PUSH(0x08a5); goto L0133c; /* 0000:08a2 call 0x133c */
L008a5:
    TR(0x008a5); SI = POP(); /* 0000:08a5 pop si */
    TR(0x008a6); DX = POP(); /* 0000:08a6 pop dx */
    TR(0x008a7); BX = POP(); /* 0000:08a7 pop bx */
    TR(0x008a8); AX = POP(); /* 0000:08a8 pop ax */
    TR(0x008a9); PUSH(AX); /* 0000:08a9 push ax */
    TR(0x008aa); PUSH(BX); /* 0000:08aa push bx */
    TR(0x008ab); PUSH(DX); /* 0000:08ab push dx */
    TR(0x008ac); PUSH(SI); /* 0000:08ac push si */
    TR(0x008ad); DH = 0x0; /* 0000:08ad mov dh, 0 */
    TR(0x008af); DL = 0x17; /* 0000:08af mov dl, 0x17 */
    TR(0x008b1); SI = 0x66f; /* 0000:08b1 lea si, [0x66f] */
    TR(0x008b5); BL = 0x3; /* 0000:08b5 mov bl, 3 */
    TR(0x008b7); PUSH(0x08ba); goto L0133c; /* 0000:08b7 call 0x133c */
L008ba:
    TR(0x008ba); SI = POP(); /* 0000:08ba pop si */
    TR(0x008bb); DX = POP(); /* 0000:08bb pop dx */
    TR(0x008bc); BX = POP(); /* 0000:08bc pop bx */
    TR(0x008bd); AX = POP(); /* 0000:08bd pop ax */
    TR(0x008be); /* 0000:08be cmp byte ptr cs:[0x1a], 0 */
    TR(0x008c4); if (RB(CS_, 0x1a) != 0x0) goto L008de; /* 0000:08c4 jne 0x8de */
    TR(0x008c6); PUSH(AX); /* 0000:08c6 push ax */
    TR(0x008c7); PUSH(BX); /* 0000:08c7 push bx */
    TR(0x008c8); PUSH(DX); /* 0000:08c8 push dx */
    TR(0x008c9); PUSH(SI); /* 0000:08c9 push si */
    TR(0x008ca); DH = 0x0; /* 0000:08ca mov dh, 0 */
    TR(0x008cc); DL = 0x1d; /* 0000:08cc mov dl, 0x1d */
    TR(0x008ce); SI = 0xc2a; /* 0000:08ce lea si, [0xc2a] */
    TR(0x008d2); BL = 0x3; /* 0000:08d2 mov bl, 3 */
    TR(0x008d4); PUSH(0x08d7); goto L0133c; /* 0000:08d4 call 0x133c */
L008d7:
    TR(0x008d7); SI = POP(); /* 0000:08d7 pop si */
    TR(0x008d8); DX = POP(); /* 0000:08d8 pop dx */
    TR(0x008d9); BX = POP(); /* 0000:08d9 pop bx */
    TR(0x008da); AX = POP(); /* 0000:08da pop ax */
    TR(0x008db); goto L008f3; /* 0000:08db jmp 0x8f3 */
L008de:
    TR(0x008de); PUSH(AX); /* 0000:08de push ax */
    TR(0x008df); PUSH(BX); /* 0000:08df push bx */
    TR(0x008e0); PUSH(DX); /* 0000:08e0 push dx */
    TR(0x008e1); PUSH(SI); /* 0000:08e1 push si */
    TR(0x008e2); DH = 0x0; /* 0000:08e2 mov dh, 0 */
    TR(0x008e4); DL = 0x1d; /* 0000:08e4 mov dl, 0x1d */
    TR(0x008e6); SI = 0xc33; /* 0000:08e6 lea si, [0xc33] */
    TR(0x008ea); BL = 0x3; /* 0000:08ea mov bl, 3 */
    TR(0x008ec); PUSH(0x08ef); goto L0133c; /* 0000:08ec call 0x133c */
L008ef:
    TR(0x008ef); SI = POP(); /* 0000:08ef pop si */
    TR(0x008f0); DX = POP(); /* 0000:08f0 pop dx */
    TR(0x008f1); BX = POP(); /* 0000:08f1 pop bx */
    TR(0x008f2); AX = POP(); /* 0000:08f2 pop ax */
L008f3:
    TR(0x008f3); PUSH(0x08f6); goto L00876; /* 0000:08f3 call 0x876 */
L008f6:
    TR(0x008f6); AH = 0x0; /* 0000:08f6 mov ah, 0 */
    TR(0x008f8); do_int(0x1a); /* 0000:08f8 int 0x1a */
L008fa:
    TR(0x008fa); DX &= 0x1; /* 0000:08fa and dx, 1 */
    TR(0x008fd); /* 0000:08fd cmp dx, 0 */
    TR(0x00900); if (DX != 0x0) goto L0091a; /* 0000:0900 jne 0x91a */
L00902:
    TR(0x00902); PUSH(AX); /* 0000:0902 push ax */
    TR(0x00903); PUSH(BX); /* 0000:0903 push bx */
    TR(0x00904); PUSH(DX); /* 0000:0904 push dx */
    TR(0x00905); PUSH(SI); /* 0000:0905 push si */
    TR(0x00906); DH = 0x3; /* 0000:0906 mov dh, 3 */
    TR(0x00908); DL = 0xc; /* 0000:0908 mov dl, 0xc */
    TR(0x0090a); SI = 0xc2a; /* 0000:090a lea si, [0xc2a] */
    TR(0x0090e); BL = 0x3; /* 0000:090e mov bl, 3 */
    TR(0x00910); PUSH(0x0913); goto L0133c; /* 0000:0910 call 0x133c */
L00913:
    TR(0x00913); SI = POP(); /* 0000:0913 pop si */
    TR(0x00914); DX = POP(); /* 0000:0914 pop dx */
    TR(0x00915); BX = POP(); /* 0000:0915 pop bx */
    TR(0x00916); AX = POP(); /* 0000:0916 pop ax */
    TR(0x00917); goto L0092f; /* 0000:0917 jmp 0x92f */
L0091a:
    TR(0x0091a); PUSH(AX); /* 0000:091a push ax */
    TR(0x0091b); PUSH(BX); /* 0000:091b push bx */
    TR(0x0091c); PUSH(DX); /* 0000:091c push dx */
    TR(0x0091d); PUSH(SI); /* 0000:091d push si */
    TR(0x0091e); DH = 0x3; /* 0000:091e mov dh, 3 */
    TR(0x00920); DL = 0xc; /* 0000:0920 mov dl, 0xc */
    TR(0x00922); SI = 0xc33; /* 0000:0922 lea si, [0xc33] */
    TR(0x00926); BL = 0x3; /* 0000:0926 mov bl, 3 */
    TR(0x00928); PUSH(0x092b); goto L0133c; /* 0000:0928 call 0x133c */
L0092b:
    TR(0x0092b); SI = POP(); /* 0000:092b pop si */
    TR(0x0092c); DX = POP(); /* 0000:092c pop dx */
    TR(0x0092d); BX = POP(); /* 0000:092d pop bx */
    TR(0x0092e); AX = POP(); /* 0000:092e pop ax */
L0092f:
    TR(0x0092f); /* 0000:092f cmp dl, byte ptr cs:[0x1a] */
    TR(0x00934); if (DL != RB(CS_, 0x1a)) goto L00953; /* 0000:0934 jne 0x953 */
    TR(0x00936); PUSH(AX); /* 0000:0936 push ax */
    TR(0x00937); PUSH(BX); /* 0000:0937 push bx */
    TR(0x00938); PUSH(DX); /* 0000:0938 push dx */
    TR(0x00939); PUSH(SI); /* 0000:0939 push si */
    TR(0x0093a); DH = 0x5; /* 0000:093a mov dh, 5 */
    TR(0x0093c); DL = 0xc; /* 0000:093c mov dl, 0xc */
    TR(0x0093e); SI = 0xc69; /* 0000:093e lea si, [0xc69] */
    TR(0x00942); BL = 0x3; /* 0000:0942 mov bl, 3 */
    TR(0x00944); PUSH(0x0947); goto L0133c; /* 0000:0944 call 0x133c */
L00947:
    TR(0x00947); SI = POP(); /* 0000:0947 pop si */
    TR(0x00948); DX = POP(); /* 0000:0948 pop dx */
    TR(0x00949); BX = POP(); /* 0000:0949 pop bx */
    TR(0x0094a); AX = POP(); /* 0000:094a pop ax */
    TR(0x0094b); WB(CS_, 0x40, 0x0); /* 0000:094b mov byte ptr cs:[0x40], 0 */
    TR(0x00951); goto L0096e; /* 0000:0951 jmp 0x96e */
L00953:
    TR(0x00953); PUSH(AX); /* 0000:0953 push ax */
    TR(0x00954); PUSH(BX); /* 0000:0954 push bx */
    TR(0x00955); PUSH(DX); /* 0000:0955 push dx */
    TR(0x00956); PUSH(SI); /* 0000:0956 push si */
    TR(0x00957); DH = 0x5; /* 0000:0957 mov dh, 5 */
    TR(0x00959); DL = 0xc; /* 0000:0959 mov dl, 0xc */
    TR(0x0095b); SI = 0xc73; /* 0000:095b lea si, [0xc73] */
    TR(0x0095f); BL = 0x3; /* 0000:095f mov bl, 3 */
    TR(0x00961); PUSH(0x0964); goto L0133c; /* 0000:0961 call 0x133c */
L00964:
    TR(0x00964); SI = POP(); /* 0000:0964 pop si */
    TR(0x00965); DX = POP(); /* 0000:0965 pop dx */
    TR(0x00966); BX = POP(); /* 0000:0966 pop bx */
    TR(0x00967); AX = POP(); /* 0000:0967 pop ax */
    TR(0x00968); WB(CS_, 0x40, 0x1); /* 0000:0968 mov byte ptr cs:[0x40], 1 */
L0096e:
    TR(0x0096e); PUSH(AX); /* 0000:096e push ax */
    TR(0x0096f); PUSH(BX); /* 0000:096f push bx */
    TR(0x00970); PUSH(DX); /* 0000:0970 push dx */
    TR(0x00971); PUSH(SI); /* 0000:0971 push si */
    TR(0x00972); DH = 0x5; /* 0000:0972 mov dh, 5 */
    TR(0x00974); DL = 0x16; /* 0000:0974 mov dl, 0x16 */
    TR(0x00976); SI = 0x675; /* 0000:0976 lea si, [0x675] */
    TR(0x0097a); BL = 0x3; /* 0000:097a mov bl, 3 */
    TR(0x0097c); PUSH(0x097f); goto L0133c; /* 0000:097c call 0x133c */
L0097f:
    TR(0x0097f); SI = POP(); /* 0000:097f pop si */
    TR(0x00980); DX = POP(); /* 0000:0980 pop dx */
    TR(0x00981); BX = POP(); /* 0000:0981 pop bx */
    TR(0x00982); AX = POP(); /* 0000:0982 pop ax */
    TR(0x00983); DX = POP(); /* 0000:0983 pop dx */
    TR(0x00984); CX = POP(); /* 0000:0984 pop cx */
    TR(0x00985); AX = POP(); /* 0000:0985 pop ax */
    TR(0x00986); PUSH(0x0989); goto L021db; /* 0000:0986 call 0x21db */
L00989:
    TR(0x00989); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0989 ret  */

/* ---- f_0000_098a */
L0098a:
    TR(0x0098a); SI = RW(CS_, 0x21); /* 0000:098a mov si, word ptr cs:[0x21] */
    TR(0x0098f); PUSH(0x0992); goto L025e0; /* 0000:098f call 0x25e0 */
L00992:
    TR(0x00992); PUSH(0x0995); goto L01109; /* 0000:0992 call 0x1109 */
L00995:
    TR(0x00995); PUSH(0x0998); goto L0212f; /* 0000:0995 call 0x212f */
L00998:
    TR(0x00998); PUSH(0x099b); goto L00fed; /* 0000:0998 call 0xfed */
L0099b:
    TR(0x0099b); AL = RB(CS_, 0x1d); /* 0000:099b mov al, byte ptr cs:[0x1d] */
    TR(0x0099f); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:099f cmp al, 0 */
    TR(0x009a1); if (!ZF) goto L009cb; /* 0000:09a1 jne 0x9cb */
L009a3:
    TR(0x009a3); AL = RB(CS_, 0x1e); /* 0000:09a3 mov al, byte ptr cs:[0x1e] */
    TR(0x009a7); /* 0000:09a7 cmp al, 0 */
    TR(0x009a9); if (AL == 0x0) goto L00998; /* 0000:09a9 je 0x998 */
L009ab:
    TR(0x009ab); /* 0000:09ab cmp al, byte ptr cs:[0x20] */
    TR(0x009b0); if (AL == RB(CS_, 0x20)) goto L00998; /* 0000:09b0 je 0x998 */
L009b2:
    TR(0x009b2); WB(CS_, 0x20, AL); /* 0000:09b2 mov byte ptr cs:[0x20], al */
    TR(0x009b6); AX = RW(CS_, 0x21); /* 0000:09b6 mov ax, word ptr cs:[0x21] */
    TR(0x009ba); { uint16_t t_ = RW(CS_, 0x23); WW(CS_, 0x23, AX); AX = t_; } /* 0000:09ba xchg word ptr cs:[0x23], ax */
    TR(0x009bf); WW(CS_, 0x21, AX); /* 0000:09bf mov word ptr cs:[0x21], ax */
    TR(0x009c3); WB(CS_, 0x13, (uint8_t)(RB(CS_, 0x13) ^ 0x1)); /* 0000:09c3 xor byte ptr cs:[0x13], 1 */
    TR(0x009c9); goto L0098a; /* 0000:09c9 jmp 0x98a */
L009cb:
    TR(0x009cb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:09cb ret  */

/* ---- f_0000_09cc */
L009cc:
    TR(0x009cc); PUSH(BX); /* 0000:09cc push bx */
    TR(0x009cd); PUSH(CX); /* 0000:09cd push cx */
    TR(0x009ce); PUSH(DI); /* 0000:09ce push di */
    TR(0x009cf); PUSH(0x09d2); goto L0104a; /* 0000:09cf call 0x104a */
L009d2:
    TR(0x009d2); WB(CS_, 0x41, 0x0); /* 0000:09d2 mov byte ptr cs:[0x41], 0 */
    TR(0x009d8); WB(CS_, 0x42, 0x0); /* 0000:09d8 mov byte ptr cs:[0x42], 0 */
    TR(0x009de); WW(CS_, 0x43, 0x10); /* 0000:09de mov word ptr cs:[0x43], 0x10 */
    TR(0x009e5); BX = 0x0; /* 0000:09e5 mov bx, 0 */
    TR(0x009e8); WW(CS_, 0x3e, 0x1); /* 0000:09e8 mov word ptr cs:[0x3e], 1 */
    TR(0x009ef); CX = 0x10; /* 0000:09ef mov cx, 0x10 */
L009f2:
    TR(0x009f2); WB(CS_, (uint16_t)(BX + 0x2c), 0xff); /* 0000:09f2 mov byte ptr cs:[bx + 0x2c], 0xff */
    TR(0x009f8); BX++; /* 0000:09f8 inc bx */
    TR(0x009f9); if (--CX) goto L009f2; /* 0000:09f9 loop 0x9f2 */
L009fb:
    TR(0x009fb); WW(CS_, 0x3c, 0x0); /* 0000:09fb mov word ptr cs:[0x3c], 0 */
L00a02:
    TR(0x00a02); /* 0000:0a02 cmp byte ptr cs:[0x40], 1 */
    TR(0x00a08); if (RB(CS_, 0x40) != 0x1) goto L00a14; /* 0000:0a08 jne 0xa14 */
L00a0a:
    TR(0x00a0a); /* 0000:0a0a cmp byte ptr [0x11ab], 0x43 */
    TR(0x00a0f); if (RB(DS_, 0x11ab) != 0x43) goto L00a14; /* 0000:0a0f jne 0xa14 */
    TR(0x00a11); goto L00a83; /* 0000:0a11 jmp 0xa83 */
L00a14:
    TR(0x00a14); PUSH(0x0a17); goto L00afc; /* 0000:0a14 call 0xafc */
L00a17:
    TR(0x00a17); PUSH(0x0a1a); goto L00beb; /* 0000:0a17 call 0xbeb */
L00a1a:
    TR(0x00a1a); BX = RW(CS_, 0x3c); /* 0000:0a1a mov bx, word ptr cs:[0x3c] */
    TR(0x00a1f); { uint16_t a_ = BX, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:0a1f cmp bx, -1 */
    TR(0x00a22); if (ZF) goto L00a7f; /* 0000:0a22 je 0xa7f */
L00a24:
    TR(0x00a24); PUSH(0x0a27); goto L00fb0; /* 0000:0a24 call 0xfb0 */
L00a27:
    TR(0x00a27); PUSH(0x0a2a); goto L00fed; /* 0000:0a27 call 0xfed */
L00a2a:
    TR(0x00a2a); /* 0000:0a2a cmp byte ptr cs:[0x1d], 0 */
    TR(0x00a30); if (RB(CS_, 0x1d) != 0x0) goto L00a60; /* 0000:0a30 jne 0xa60 */
L00a32:
    TR(0x00a32); AL = RB(CS_, 0x1e); /* 0000:0a32 mov al, byte ptr cs:[0x1e] */
    TR(0x00a36); /* 0000:0a36 cmp al, 8 */
    TR(0x00a38); if (AL != 0x8) goto L00a4b; /* 0000:0a38 jne 0xa4b */
L00a3a:
    TR(0x00a3a); PUSH(0x0a3d); goto L0256a; /* 0000:0a3a call 0x256a */
L00a3d:
    TR(0x00a3d); WW(CS_, 0x3c, (uint16_t)(RW(CS_, 0x3c) + 1)); /* 0000:0a3d inc word ptr cs:[0x3c] */
    TR(0x00a42); WW(CS_, 0x3e, 0x1); /* 0000:0a42 mov word ptr cs:[0x3e], 1 */
    TR(0x00a49); goto L00a14; /* 0000:0a49 jmp 0xa14 */
L00a4b:
    TR(0x00a4b); /* 0000:0a4b cmp al, 4 */
    TR(0x00a4d); if (AL != 0x4) goto L00a27; /* 0000:0a4d jne 0xa27 */
    TR(0x00a4f); PUSH(0x0a52); goto L0256a; /* 0000:0a4f call 0x256a */
L00a52:
    TR(0x00a52); WW(CS_, 0x3c, (uint16_t)(RW(CS_, 0x3c) - 1)); /* 0000:0a52 dec word ptr cs:[0x3c] */
    TR(0x00a57); WW(CS_, 0x3e, 0xffff); /* 0000:0a57 mov word ptr cs:[0x3e], 0xffff */
    TR(0x00a5e); goto L00a14; /* 0000:0a5e jmp 0xa14 */
L00a60:
    TR(0x00a60); BX = RW(CS_, 0x3c); /* 0000:0a60 mov bx, word ptr cs:[0x3c] */
    TR(0x00a65); AL = RB(CS_, 0x40); /* 0000:0a65 mov al, byte ptr cs:[0x40] */
    TR(0x00a69); WB(CS_, (uint16_t)(BX + 0x2c), AL); /* 0000:0a69 mov byte ptr cs:[bx + 0x2c], al */
    TR(0x00a6e); PUSH(0x0a71); goto L0256a; /* 0000:0a6e call 0x256a */
L00a71:
    TR(0x00a71); PUSH(0x0a74); goto L00b30; /* 0000:0a71 call 0xb30 */
L00a74:
    TR(0x00a74); PUSH(0x0a77); goto L00abf; /* 0000:0a74 call 0xabf */
L00a77:
    TR(0x00a77); WB(CS_, 0x40, (uint8_t)(RB(CS_, 0x40) ^ 0x1)); /* 0000:0a77 xor byte ptr cs:[0x40], 1 */
    TR(0x00a7d); goto L00a02; /* 0000:0a7d jmp 0xa02 */
L00a7f:
    TR(0x00a7f); DI = POP(); /* 0000:0a7f pop di */
    TR(0x00a80); CX = POP(); /* 0000:0a80 pop cx */
    TR(0x00a81); BX = POP(); /* 0000:0a81 pop bx */
    TR(0x00a82); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0a82 ret  */
L00a83:
    TR(0x00a83); PUSH(0x0a86); goto L00beb; /* 0000:0a83 call 0xbeb */
L00a86:
    TR(0x00a86); WW(CS_, 0x43, (uint16_t)(RW(CS_, 0x43) - 1)); /* 0000:0a86 dec word ptr cs:[0x43] */
    TR(0x00a8b); BX = RW(CS_, 0x43); /* 0000:0a8b mov bx, word ptr cs:[0x43] */
    TR(0x00a90); AL = RB(DS_, (uint16_t)(BX + 0x11b5)); /* 0000:0a90 mov al, byte ptr [bx + 0x11b5] */
    TR(0x00a94); AH = 0x0; /* 0000:0a94 mov ah, 0 */
    TR(0x00a96); BX = AX; /* 0000:0a96 mov bx, ax */
    TR(0x00a98); AL = RB(CS_, (uint16_t)(BX + 0x2c)); /* 0000:0a98 mov al, byte ptr cs:[bx + 0x2c] */
    TR(0x00a9d); /* 0000:0a9d cmp al, 0xff */
    TR(0x00a9f); if (AL == 0xff) goto L00ab2; /* 0000:0a9f je 0xab2 */
    TR(0x00aa1); { uint16_t a_ = RW(CS_, 0x43), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:0aa1 cmp word ptr cs:[0x43], 0 */
    TR(0x00aa7); if (!ZF) goto L00a83; /* 0000:0aa7 jne 0xa83 */
    TR(0x00aa9); WW(CS_, 0x3c, 0xffff); /* 0000:0aa9 mov word ptr cs:[0x3c], 0xffff */
    TR(0x00ab0); goto L00a7f; /* 0000:0ab0 jmp 0xa7f */
L00ab2:
    TR(0x00ab2); WW(CS_, 0x3c, BX); /* 0000:0ab2 mov word ptr cs:[0x3c], bx */
    TR(0x00ab7); PUSH(0x0aba); goto L00fb0; /* 0000:0ab7 call 0xfb0 */
L00aba:
    TR(0x00aba); PUSH(0x0abd); goto L02141; /* 0000:0aba call 0x2141 */
L00abd:
    TR(0x00abd); goto L00a60; /* 0000:0abd jmp 0xa60 */

/* ---- f_0000_0abf */
L00abf:
    TR(0x00abf); PUSH(BX); /* 0000:0abf push bx */
    TR(0x00ac0); BH = 0x0; /* 0000:0ac0 mov bh, 0 */
    TR(0x00ac2); { uint8_t a_ = RB(CS_, 0x40), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0ac2 cmp byte ptr cs:[0x40], 0 */
    TR(0x00ac8); if (!ZF) goto L00ae3; /* 0000:0ac8 jne 0xae3 */
L00aca:
    TR(0x00aca); BL = RB(CS_, 0x41); /* 0000:0aca mov bl, byte ptr cs:[0x41] */
    TR(0x00acf); AX = RW(CS_, 0x3c); /* 0000:0acf mov ax, word ptr cs:[0x3c] */
    TR(0x00ad3); WB(DS_, (uint16_t)(BX + 0x118a), AL); /* 0000:0ad3 mov byte ptr [bx + 0x118a], al */
    TR(0x00ad7); WB(DS_, (uint16_t)(BX + 0x119a), AL); /* 0000:0ad7 mov byte ptr [bx + 0x119a], al */
    TR(0x00adb); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0adb inc bx */
    TR(0x00adc); WB(CS_, 0x41, BL); /* 0000:0adc mov byte ptr cs:[0x41], bl */
    TR(0x00ae1); goto L00afa; /* 0000:0ae1 jmp 0xafa */
L00ae3:
    TR(0x00ae3); BL = RB(CS_, 0x42); /* 0000:0ae3 mov bl, byte ptr cs:[0x42] */
    TR(0x00ae8); AX = RW(CS_, 0x3c); /* 0000:0ae8 mov ax, word ptr cs:[0x3c] */
    TR(0x00aec); WB(DS_, (uint16_t)(BX + 0x1192), AL); /* 0000:0aec mov byte ptr [bx + 0x1192], al */
    TR(0x00af0); WB(DS_, (uint16_t)(BX + 0x11a2), AL); /* 0000:0af0 mov byte ptr [bx + 0x11a2], al */
    TR(0x00af4); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0af4 inc bx */
    TR(0x00af5); WB(CS_, 0x42, BL); /* 0000:0af5 mov byte ptr cs:[0x42], bl */
L00afa:
    TR(0x00afa); BX = POP(); /* 0000:0afa pop bx */
    TR(0x00afb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0afb ret  */

/* ---- f_0000_0afc */
L00afc:
    TR(0x00afc); PUSH(AX); /* 0000:0afc push ax */
    TR(0x00afd); PUSH(BX); /* 0000:0afd push bx */
    TR(0x00afe); PUSH(CX); /* 0000:0afe push cx */
    TR(0x00aff); BX = RW(CS_, 0x3c); /* 0000:0aff mov bx, word ptr cs:[0x3c] */
    TR(0x00b04); BX &= 0xf; /* 0000:0b04 and bx, 0xf */
    TR(0x00b07); CX = 0x16; /* 0000:0b07 mov cx, 0x16 */
L00b0a:
    TR(0x00b0a); AL = RB(CS_, (uint16_t)(BX + 0x2c)); /* 0000:0b0a mov al, byte ptr cs:[bx + 0x2c] */
    TR(0x00b0f); { uint8_t a_ = AL, b_ = 0xff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0b0f cmp al, 0xff */
    TR(0x00b11); if (ZF) goto L00b27; /* 0000:0b11 je 0xb27 */
L00b13:
    TR(0x00b13); BX += RW(CS_, 0x3e); /* 0000:0b13 add bx, word ptr cs:[0x3e] */
    TR(0x00b18); { uint16_t a_ = BX, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:0b18 and bx, 0xf */
    TR(0x00b1b); if (--CX) goto L00b0a; /* 0000:0b1b loop 0xb0a */
L00b1d:
    TR(0x00b1d); WW(CS_, 0x3c, 0xffff); /* 0000:0b1d mov word ptr cs:[0x3c], 0xffff */
    TR(0x00b24); goto L00b2c; /* 0000:0b24 jmp 0xb2c */
L00b27:
    TR(0x00b27); WW(CS_, 0x3c, BX); /* 0000:0b27 mov word ptr cs:[0x3c], bx */
L00b2c:
    TR(0x00b2c); CX = POP(); /* 0000:0b2c pop cx */
    TR(0x00b2d); BX = POP(); /* 0000:0b2d pop bx */
    TR(0x00b2e); AX = POP(); /* 0000:0b2e pop ax */
    TR(0x00b2f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0b2f ret  */

/* ---- f_0000_0b30 */
L00b30:
    TR(0x00b30); PUSH(AX); /* 0000:0b30 push ax */
    TR(0x00b31); PUSH(BX); /* 0000:0b31 push bx */
    TR(0x00b32); PUSH(DX); /* 0000:0b32 push dx */
    TR(0x00b33); PUSH(SI); /* 0000:0b33 push si */
    TR(0x00b34); BX = RW(CS_, 0x3c); /* 0000:0b34 mov bx, word ptr cs:[0x3c] */
    TR(0x00b39); DL = RB(CS_, (uint16_t)(BX + 0x4c)); /* 0000:0b39 mov dl, byte ptr cs:[bx + 0x4c] */
    TR(0x00b3e); DH = RB(CS_, (uint16_t)(BX + 0x5c)); /* 0000:0b3e mov dh, byte ptr cs:[bx + 0x5c] */
    TR(0x00b43); AL = RB(CS_, 0x40); /* 0000:0b43 mov al, byte ptr cs:[0x40] */
    TR(0x00b47); /* 0000:0b47 cmp al, 0 */
    TR(0x00b49); if (AL != 0x0) goto L00b50; /* 0000:0b49 jne 0xb50 */
L00b4b:
    TR(0x00b4b); SI = 0xc7d; /* 0000:0b4b mov si, 0xc7d */
    TR(0x00b4e); goto L00b53; /* 0000:0b4e jmp 0xb53 */
L00b50:
    TR(0x00b50); SI = 0xc81; /* 0000:0b50 mov si, 0xc81 */
L00b53:
    TR(0x00b53); BL = 0x3; /* 0000:0b53 mov bl, 3 */
    TR(0x00b55); PUSH(0x0b58); goto L0133c; /* 0000:0b55 call 0x133c */
L00b58:
    TR(0x00b58); SI = POP(); /* 0000:0b58 pop si */
    TR(0x00b59); DX = POP(); /* 0000:0b59 pop dx */
    TR(0x00b5a); BX = POP(); /* 0000:0b5a pop bx */
    TR(0x00b5b); AX = POP(); /* 0000:0b5b pop ax */
    TR(0x00b5c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0b5c ret  */

/* ---- f_0000_0b5d */
L00b5d:
    TR(0x00b5d); PUSH(BX); /* 0000:0b5d push bx */
    TR(0x00b5e); PUSH(CX); /* 0000:0b5e push cx */
    TR(0x00b5f); BX = 0; /* 0000:0b5f xor bx, bx */
    TR(0x00b61); AX = 0xdb3; /* 0000:0b61 mov ax, 0xdb3 */
    TR(0x00b64); WW(CS_, 0x45, AX); /* 0000:0b64 mov word ptr cs:[0x45], ax */
    TR(0x00b68); CX = 0x8; /* 0000:0b68 mov cx, 8 */
L00b6b:
    TR(0x00b6b); AH = 0x0; /* 0000:0b6b mov ah, 0 */
    TR(0x00b6d); AL = RB(CS_, 0x40); /* 0000:0b6d mov al, byte ptr cs:[0x40] */
    TR(0x00b71); /* 0000:0b71 cmp al, 0 */
    TR(0x00b73); if (AL != 0x0) goto L00b7b; /* 0000:0b73 jne 0xb7b */
    TR(0x00b75); AL = RB(DS_, (uint16_t)(BX + 0x118a)); /* 0000:0b75 mov al, byte ptr [bx + 0x118a] */
    TR(0x00b79); goto L00b7f; /* 0000:0b79 jmp 0xb7f */
L00b7b:
    TR(0x00b7b); AL = RB(DS_, (uint16_t)(BX + 0x1192)); /* 0000:0b7b mov al, byte ptr [bx + 0x1192] */
L00b7f:
    TR(0x00b7f); WW(CS_, 0x3c, AX); /* 0000:0b7f mov word ptr cs:[0x3c], ax */
    TR(0x00b83); PUSH(0x0b86); goto L00bc7; /* 0000:0b83 call 0xbc7 */
L00b86:
    TR(0x00b86); { uint16_t a_ = RW(CS_, 0x45), b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0x45, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 0000:0b86 add word ptr cs:[0x45], 4 */
    TR(0x00b8c); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0b8c inc bx */
    TR(0x00b8d); if (--CX) goto L00b6b; /* 0000:0b8d loop 0xb6b */
    TR(0x00b8f); CX = POP(); /* 0000:0b8f pop cx */
    TR(0x00b90); BX = POP(); /* 0000:0b90 pop bx */
    TR(0x00b91); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0b91 ret  */

/* ---- f_0000_0b92 */
L00b92:
    TR(0x00b92); PUSH(BX); /* 0000:0b92 push bx */
    TR(0x00b93); PUSH(CX); /* 0000:0b93 push cx */
    TR(0x00b94); BX = 0; /* 0000:0b94 xor bx, bx */
    TR(0x00b96); AX = 0xd13; /* 0000:0b96 mov ax, 0xd13 */
    TR(0x00b99); WW(CS_, 0x45, AX); /* 0000:0b99 mov word ptr cs:[0x45], ax */
    TR(0x00b9d); CX = 0x8; /* 0000:0b9d mov cx, 8 */
L00ba0:
    TR(0x00ba0); AH = 0x0; /* 0000:0ba0 mov ah, 0 */
    TR(0x00ba2); AL = RB(CS_, 0x40); /* 0000:0ba2 mov al, byte ptr cs:[0x40] */
    TR(0x00ba6); /* 0000:0ba6 cmp al, 0 */
    TR(0x00ba8); if (AL != 0x0) goto L00bb0; /* 0000:0ba8 jne 0xbb0 */
    TR(0x00baa); AL = RB(DS_, (uint16_t)(BX + 0x119a)); /* 0000:0baa mov al, byte ptr [bx + 0x119a] */
    TR(0x00bae); goto L00bb4; /* 0000:0bae jmp 0xbb4 */
L00bb0:
    TR(0x00bb0); AL = RB(DS_, (uint16_t)(BX + 0x11a2)); /* 0000:0bb0 mov al, byte ptr [bx + 0x11a2] */
L00bb4:
    TR(0x00bb4); WW(CS_, 0x3c, AX); /* 0000:0bb4 mov word ptr cs:[0x3c], ax */
    TR(0x00bb8); PUSH(0x0bbb); goto L00bc7; /* 0000:0bb8 call 0xbc7 */
L00bbb:
    TR(0x00bbb); { uint16_t a_ = RW(CS_, 0x45), b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   WW(CS_, 0x45, (uint16_t)r_);   CF = (r_ > 0xffff); } /* 0000:0bbb add word ptr cs:[0x45], 4 */
    TR(0x00bc1); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0bc1 inc bx */
    TR(0x00bc2); if (--CX) goto L00ba0; /* 0000:0bc2 loop 0xba0 */
    TR(0x00bc4); CX = POP(); /* 0000:0bc4 pop cx */
    TR(0x00bc5); BX = POP(); /* 0000:0bc5 pop bx */
    TR(0x00bc6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0bc6 ret  */

/* ---- f_0000_0bc7 */
L00bc7:
    TR(0x00bc7); PUSH(AX); /* 0000:0bc7 push ax */
    TR(0x00bc8); PUSH(BX); /* 0000:0bc8 push bx */
    TR(0x00bc9); PUSH(CX); /* 0000:0bc9 push cx */
    TR(0x00bca); PUSH(DX); /* 0000:0bca push dx */
    TR(0x00bcb); PUSH(SI); /* 0000:0bcb push si */
    TR(0x00bcc); BX = RW(CS_, 0x3c); /* 0000:0bcc mov bx, word ptr cs:[0x3c] */
    TR(0x00bd1); DL = RB(CS_, (uint16_t)(BX + 0x4c)); /* 0000:0bd1 mov dl, byte ptr cs:[bx + 0x4c] */
    TR(0x00bd6); DH = RB(CS_, (uint16_t)(BX + 0x5c)); /* 0000:0bd6 mov dh, byte ptr cs:[bx + 0x5c] */
    TR(0x00bdb); SI = RW(CS_, 0x45); /* 0000:0bdb mov si, word ptr cs:[0x45] */
    TR(0x00be0); BL = 0x3; /* 0000:0be0 mov bl, 3 */
    TR(0x00be2); PUSH(0x0be5); goto L0133c; /* 0000:0be2 call 0x133c */
L00be5:
    TR(0x00be5); SI = POP(); /* 0000:0be5 pop si */
    TR(0x00be6); DX = POP(); /* 0000:0be6 pop dx */
    TR(0x00be7); CX = POP(); /* 0000:0be7 pop cx */
    TR(0x00be8); BX = POP(); /* 0000:0be8 pop bx */
    TR(0x00be9); AX = POP(); /* 0000:0be9 pop ax */
    TR(0x00bea); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0bea ret  */

/* ---- f_0000_0beb */
L00beb:
    TR(0x00beb); /* 0000:0beb cmp byte ptr cs:[0x40], 0 */
    TR(0x00bf1); if (RB(CS_, 0x40) != 0x0) goto L00c0b; /* 0000:0bf1 jne 0xc0b */
L00bf3:
    TR(0x00bf3); PUSH(AX); /* 0000:0bf3 push ax */
    TR(0x00bf4); PUSH(BX); /* 0000:0bf4 push bx */
    TR(0x00bf5); PUSH(DX); /* 0000:0bf5 push dx */
    TR(0x00bf6); PUSH(SI); /* 0000:0bf6 push si */
    TR(0x00bf7); DH = 0x7; /* 0000:0bf7 mov dh, 7 */
    TR(0x00bf9); DL = 0xc; /* 0000:0bf9 mov dl, 0xc */
    TR(0x00bfb); SI = 0xc69; /* 0000:0bfb lea si, [0xc69] */
    TR(0x00bff); BL = 0x3; /* 0000:0bff mov bl, 3 */
    TR(0x00c01); PUSH(0x0c04); goto L0133c; /* 0000:0c01 call 0x133c */
L00c04:
    TR(0x00c04); SI = POP(); /* 0000:0c04 pop si */
    TR(0x00c05); DX = POP(); /* 0000:0c05 pop dx */
    TR(0x00c06); BX = POP(); /* 0000:0c06 pop bx */
    TR(0x00c07); AX = POP(); /* 0000:0c07 pop ax */
    TR(0x00c08); goto L00c20; /* 0000:0c08 jmp 0xc20 */
L00c0b:
    TR(0x00c0b); PUSH(AX); /* 0000:0c0b push ax */
    TR(0x00c0c); PUSH(BX); /* 0000:0c0c push bx */
    TR(0x00c0d); PUSH(DX); /* 0000:0c0d push dx */
    TR(0x00c0e); PUSH(SI); /* 0000:0c0e push si */
    TR(0x00c0f); DH = 0x7; /* 0000:0c0f mov dh, 7 */
    TR(0x00c11); DL = 0xc; /* 0000:0c11 mov dl, 0xc */
    TR(0x00c13); SI = 0xc73; /* 0000:0c13 lea si, [0xc73] */
    TR(0x00c17); BL = 0x3; /* 0000:0c17 mov bl, 3 */
    TR(0x00c19); PUSH(0x0c1c); goto L0133c; /* 0000:0c19 call 0x133c */
L00c1c:
    TR(0x00c1c); SI = POP(); /* 0000:0c1c pop si */
    TR(0x00c1d); DX = POP(); /* 0000:0c1d pop dx */
    TR(0x00c1e); BX = POP(); /* 0000:0c1e pop bx */
    TR(0x00c1f); AX = POP(); /* 0000:0c1f pop ax */
L00c20:
    TR(0x00c20); PUSH(AX); /* 0000:0c20 push ax */
    TR(0x00c21); PUSH(BX); /* 0000:0c21 push bx */
    TR(0x00c22); PUSH(DX); /* 0000:0c22 push dx */
    TR(0x00c23); PUSH(SI); /* 0000:0c23 push si */
    TR(0x00c24); DH = 0x7; /* 0000:0c24 mov dh, 7 */
    TR(0x00c26); DL = 0x14; /* 0000:0c26 mov dl, 0x14 */
    TR(0x00c28); SI = 0xc85; /* 0000:0c28 lea si, [0xc85] */
    TR(0x00c2c); BL = 0x3; /* 0000:0c2c mov bl, 3 */
    TR(0x00c2e); PUSH(0x0c31); goto L0133c; /* 0000:0c2e call 0x133c */
L00c31:
    TR(0x00c31); SI = POP(); /* 0000:0c31 pop si */
    TR(0x00c32); DX = POP(); /* 0000:0c32 pop dx */
    TR(0x00c33); BX = POP(); /* 0000:0c33 pop bx */
    TR(0x00c34); AX = POP(); /* 0000:0c34 pop ax */
    TR(0x00c35); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0c35 ret  */

/* ---- f_0000_0c36 */
L00c36:
    TR(0x00c36); WW(CS_, 0x21, 0x2); /* 0000:0c36 mov word ptr cs:[0x21], 2 */
    TR(0x00c3d); WW(CS_, 0x23, 0x2); /* 0000:0c3d mov word ptr cs:[0x23], 2 */
    TR(0x00c44); /* 0000:0c44 cmp byte ptr [0x11ab], 0x43 */
    TR(0x00c49); if (RB(DS_, 0x11ab) != 0x43) goto L00c53; /* 0000:0c49 jne 0xc53 */
    TR(0x00c4b); WB(CS_, 0x40, 0x1); /* 0000:0c4b mov byte ptr cs:[0x40], 1 */
    TR(0x00c51); goto L00c59; /* 0000:0c51 jmp 0xc59 */
L00c53:
    TR(0x00c53); PUSH(0x0c56); goto L00c66; /* 0000:0c53 call 0xc66 */
L00c56:
    TR(0x00c56); PUSH(0x0c59); goto L00d97; /* 0000:0c56 call 0xd97 */
L00c59:
    TR(0x00c59); WB(CS_, 0x40, (uint8_t)(RB(CS_, 0x40) ^ 0x1)); /* 0000:0c59 xor byte ptr cs:[0x40], 1 */
    TR(0x00c5f); PUSH(0x0c62); goto L00c66; /* 0000:0c5f call 0xc66 */
L00c62:
    TR(0x00c62); PUSH(0x0c65); goto L00d97; /* 0000:0c62 call 0xd97 */
L00c65:
    TR(0x00c65); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0c65 ret  */

/* ---- f_0000_0c66 */
L00c66:
    TR(0x00c66); PUSH(BX); /* 0000:0c66 push bx */
    TR(0x00c67); PUSH(CX); /* 0000:0c67 push cx */
    TR(0x00c68); PUSH(0x0c6b); goto L023e9; /* 0000:0c68 call 0x23e9 */
L00c6b:
    TR(0x00c6b); AX = 0x680; /* 0000:0c6b lea ax, [0x680] */
    TR(0x00c6f); WW(CS_, 0x27, AX); /* 0000:0c6f mov word ptr cs:[0x27], ax */
    TR(0x00c73); AX = 0xc39; /* 0000:0c73 lea ax, [0xc39] */
    TR(0x00c77); WW(CS_, 0x25, AX); /* 0000:0c77 mov word ptr cs:[0x25], ax */
    TR(0x00c7b); PUSH(0x0c7e); goto L01143; /* 0000:0c7b call 0x1143 */
L00c7e:
    TR(0x00c7e); /* 0000:0c7e cmp byte ptr cs:[0x40], 0 */
    TR(0x00c84); if (RB(CS_, 0x40) != 0x0) goto L00ca0; /* 0000:0c84 jne 0xca0 */
    TR(0x00c86); PUSH(AX); /* 0000:0c86 push ax */
    TR(0x00c87); PUSH(BX); /* 0000:0c87 push bx */
    TR(0x00c88); PUSH(DX); /* 0000:0c88 push dx */
    TR(0x00c89); PUSH(SI); /* 0000:0c89 push si */
    TR(0x00c8a); DH = 0x18; /* 0000:0c8a mov dh, 0x18 */
    TR(0x00c8c); DL = 0x1; /* 0000:0c8c mov dl, 1 */
    TR(0x00c8e); SI = 0xc69; /* 0000:0c8e lea si, [0xc69] */
    TR(0x00c92); BL = RB(CS_, 0x10); /* 0000:0c92 mov bl, byte ptr cs:[0x10] */
    TR(0x00c97); PUSH(0x0c9a); goto L0133c; /* 0000:0c97 call 0x133c */
L00c9a:
    TR(0x00c9a); SI = POP(); /* 0000:0c9a pop si */
    TR(0x00c9b); DX = POP(); /* 0000:0c9b pop dx */
    TR(0x00c9c); BX = POP(); /* 0000:0c9c pop bx */
    TR(0x00c9d); AX = POP(); /* 0000:0c9d pop ax */
    TR(0x00c9e); goto L00cb8; /* 0000:0c9e jmp 0xcb8 */
L00ca0:
    TR(0x00ca0); PUSH(AX); /* 0000:0ca0 push ax */
    TR(0x00ca1); PUSH(BX); /* 0000:0ca1 push bx */
    TR(0x00ca2); PUSH(DX); /* 0000:0ca2 push dx */
    TR(0x00ca3); PUSH(SI); /* 0000:0ca3 push si */
    TR(0x00ca4); DH = 0x18; /* 0000:0ca4 mov dh, 0x18 */
    TR(0x00ca6); DL = 0x1; /* 0000:0ca6 mov dl, 1 */
    TR(0x00ca8); SI = 0xc73; /* 0000:0ca8 lea si, [0xc73] */
    TR(0x00cac); BL = RB(CS_, 0x11); /* 0000:0cac mov bl, byte ptr cs:[0x11] */
    TR(0x00cb1); PUSH(0x0cb4); goto L0133c; /* 0000:0cb1 call 0x133c */
L00cb4:
    TR(0x00cb4); SI = POP(); /* 0000:0cb4 pop si */
    TR(0x00cb5); DX = POP(); /* 0000:0cb5 pop dx */
    TR(0x00cb6); BX = POP(); /* 0000:0cb6 pop bx */
    TR(0x00cb7); AX = POP(); /* 0000:0cb7 pop ax */
L00cb8:
    TR(0x00cb8); PUSH(0x0cbb); goto L00b92; /* 0000:0cb8 call 0xb92 */
L00cbb:
    TR(0x00cbb); WB(CS_, 0x13, 0x0); /* 0000:0cbb mov byte ptr cs:[0x13], 0 */
    TR(0x00cc1); WB(CS_, 0x20, 0x4); /* 0000:0cc1 mov byte ptr cs:[0x20], 4 */
    TR(0x00cc7); PUSH(0x0cca); goto L0098a; /* 0000:0cc7 call 0x98a */
L00cca:
    TR(0x00cca); { uint8_t a_ = RB(CS_, 0x13), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0cca cmp byte ptr cs:[0x13], 0 */
    TR(0x00cd0); if (!ZF) goto L00cd5; /* 0000:0cd0 jne 0xcd5 */
    TR(0x00cd2); goto L00d94; /* 0000:0cd2 jmp 0xd94 */
L00cd5:
    TR(0x00cd5); AX = 0; /* 0000:0cd5 xor ax, ax */
    TR(0x00cd7); WW(CS_, 0x47, AX); /* 0000:0cd7 mov word ptr cs:[0x47], ax */
L00cdb:
    TR(0x00cdb); AX = 0x74b; /* 0000:0cdb lea ax, [0x74b] */
    TR(0x00cdf); WW(CS_, 0x27, AX); /* 0000:0cdf mov word ptr cs:[0x27], ax */
    TR(0x00ce3); PUSH(0x0ce6); goto L01143; /* 0000:0ce3 call 0x1143 */
L00ce6:
    TR(0x00ce6); AX = RW(CS_, 0x47); /* 0000:0ce6 mov ax, word ptr cs:[0x47] */
    TR(0x00cea); WW(CS_, 0x49, AX); /* 0000:0cea mov word ptr cs:[0x49], ax */
    TR(0x00cee); AX <<= 1; /* 0000:0cee shl ax, 1 */
    TR(0x00cf0); BX = AX; /* 0000:0cf0 mov bx, ax */
    TR(0x00cf2); AX = RW(DS_, (uint16_t)(BX + 0xc8b)); /* 0000:0cf2 mov ax, word ptr [bx + 0xc8b] */
    TR(0x00cf6); BX = AX; /* 0000:0cf6 mov bx, ax */
    TR(0x00cf8); PUSH(AX); /* 0000:0cf8 push ax */
    TR(0x00cf9); PUSH(BX); /* 0000:0cf9 push bx */
    TR(0x00cfa); PUSH(DX); /* 0000:0cfa push dx */
    TR(0x00cfb); PUSH(SI); /* 0000:0cfb push si */
    TR(0x00cfc); DH = 0x2; /* 0000:0cfc mov dh, 2 */
    TR(0x00cfe); DL = 0x10; /* 0000:0cfe mov dl, 0x10 */
    TR(0x00d00); SI = BX; /* 0000:0d00 lea si, [bx] */
    TR(0x00d02); BL = 0x3; /* 0000:0d02 mov bl, 3 */
    TR(0x00d04); PUSH(0x0d07); goto L0133c; /* 0000:0d04 call 0x133c */
L00d07:
    TR(0x00d07); SI = POP(); /* 0000:0d07 pop si */
    TR(0x00d08); DX = POP(); /* 0000:0d08 pop dx */
    TR(0x00d09); BX = POP(); /* 0000:0d09 pop bx */
    TR(0x00d0a); AX = POP(); /* 0000:0d0a pop ax */
    TR(0x00d0b); PUSH(AX); /* 0000:0d0b push ax */
    TR(0x00d0c); PUSH(BX); /* 0000:0d0c push bx */
    TR(0x00d0d); PUSH(DX); /* 0000:0d0d push dx */
    TR(0x00d0e); PUSH(SI); /* 0000:0d0e push si */
    TR(0x00d0f); DH = 0x7; /* 0000:0d0f mov dh, 7 */
    TR(0x00d11); DL = 0x1a; /* 0000:0d11 mov dl, 0x1a */
    TR(0x00d13); SI = BX; /* 0000:0d13 lea si, [bx] */
    TR(0x00d15); BL = 0x3; /* 0000:0d15 mov bl, 3 */
    TR(0x00d17); PUSH(0x0d1a); goto L0133c; /* 0000:0d17 call 0x133c */
L00d1a:
    TR(0x00d1a); SI = POP(); /* 0000:0d1a pop si */
    TR(0x00d1b); DX = POP(); /* 0000:0d1b pop dx */
    TR(0x00d1c); BX = POP(); /* 0000:0d1c pop bx */
    TR(0x00d1d); AX = POP(); /* 0000:0d1d pop ax */
    TR(0x00d1e); PUSH(0x0d21); goto L00b92; /* 0000:0d1e call 0xb92 */
L00d21:
    TR(0x00d21); PUSH(0x0d24); goto L00beb; /* 0000:0d21 call 0xbeb */
L00d24:
    TR(0x00d24); PUSH(0x0d27); goto L00ec8; /* 0000:0d24 call 0xec8 */
L00d27:
    TR(0x00d27); PUSH(0x0d2a); goto L025c7; /* 0000:0d27 call 0x25c7 */
L00d2a:
    TR(0x00d2a); PUSH(0x0d2d); goto L0242f; /* 0000:0d2a call 0x242f */
L00d2d:
    TR(0x00d2d); PUSH(0x0d30); goto L00f72; /* 0000:0d2d call 0xf72 */
L00d30:
    TR(0x00d30); goto L00d38; /* 0000:0d30 jmp 0xd38 */
L00d32:
    TR(0x00d32); PUSH(0x0d35); goto L00ec8; /* 0000:0d32 call 0xec8 */
L00d35:
    TR(0x00d35); PUSH(0x0d38); goto L00fb0; /* 0000:0d35 call 0xfb0 */
L00d38:
    TR(0x00d38); PUSH(0x0d3b); goto L00fed; /* 0000:0d38 call 0xfed */
L00d3b:
    TR(0x00d3b); /* 0000:0d3b cmp byte ptr cs:[0x1d], 0 */
    TR(0x00d41); if (RB(CS_, 0x1d) != 0x0) goto L00d7b; /* 0000:0d41 jne 0xd7b */
    TR(0x00d43); AL = RB(CS_, 0x1e); /* 0000:0d43 mov al, byte ptr cs:[0x1e] */
    TR(0x00d47); /* 0000:0d47 cmp al, 8 */
    TR(0x00d49); if (AL != 0x8) goto L00d60; /* 0000:0d49 jne 0xd60 */
    TR(0x00d4b); PUSH(0x0d4e); goto L0256a; /* 0000:0d4b call 0x256a */
L00d4e:
    TR(0x00d4e); WW(CS_, 0x49, (uint16_t)(RW(CS_, 0x49) + 1)); /* 0000:0d4e inc word ptr cs:[0x49] */
    TR(0x00d53); AX = RW(CS_, 0x49); /* 0000:0d53 mov ax, word ptr cs:[0x49] */
    TR(0x00d57); AX &= 0x7; /* 0000:0d57 and ax, 7 */
    TR(0x00d5a); WW(CS_, 0x49, AX); /* 0000:0d5a mov word ptr cs:[0x49], ax */
    TR(0x00d5e); goto L00d32; /* 0000:0d5e jmp 0xd32 */
L00d60:
    TR(0x00d60); /* 0000:0d60 cmp al, 4 */
    TR(0x00d62); if (AL != 0x4) goto L00d79; /* 0000:0d62 jne 0xd79 */
    TR(0x00d64); PUSH(0x0d67); goto L0256a; /* 0000:0d64 call 0x256a */
L00d67:
    TR(0x00d67); WW(CS_, 0x49, (uint16_t)(RW(CS_, 0x49) - 1)); /* 0000:0d67 dec word ptr cs:[0x49] */
    TR(0x00d6c); AX = RW(CS_, 0x49); /* 0000:0d6c mov ax, word ptr cs:[0x49] */
    TR(0x00d70); AX &= 0x7; /* 0000:0d70 and ax, 7 */
    TR(0x00d73); WW(CS_, 0x49, AX); /* 0000:0d73 mov word ptr cs:[0x49], ax */
    TR(0x00d77); goto L00d32; /* 0000:0d77 jmp 0xd32 */
L00d79:
    TR(0x00d79); goto L00d38; /* 0000:0d79 jmp 0xd38 */
L00d7b:
    TR(0x00d7b); PUSH(0x0d7e); goto L0256a; /* 0000:0d7b call 0x256a */
L00d7e:
    TR(0x00d7e); PUSH(0x0d81); goto L00f14; /* 0000:0d7e call 0xf14 */
L00d81:
    TR(0x00d81); PUSH(0x0d84); goto L00b92; /* 0000:0d81 call 0xb92 */
L00d84:
    TR(0x00d84); WW(CS_, 0x47, (uint16_t)(RW(CS_, 0x47) + 1)); /* 0000:0d84 inc word ptr cs:[0x47] */
    TR(0x00d89); { uint16_t a_ = RW(CS_, 0x47), b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0d89 cmp word ptr cs:[0x47], 7 */
    TR(0x00d8f); if (!ZF && SF == OF) goto L00d94; /* 0000:0d8f jg 0xd94 */
    TR(0x00d91); goto L00cdb; /* 0000:0d91 jmp 0xcdb */
L00d94:
    TR(0x00d94); CX = POP(); /* 0000:0d94 pop cx */
    TR(0x00d95); BX = POP(); /* 0000:0d95 pop bx */
    TR(0x00d96); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0d96 ret  */

/* ---- f_0000_0d97 */
L00d97:
    TR(0x00d97); PUSH(BX); /* 0000:0d97 push bx */
    TR(0x00d98); PUSH(CX); /* 0000:0d98 push cx */
    TR(0x00d99); PUSH(0x0d9c); goto L023e9; /* 0000:0d99 call 0x23e9 */
L00d9c:
    TR(0x00d9c); AX = 0x816; /* 0000:0d9c lea ax, [0x816] */
    TR(0x00da0); WW(CS_, 0x27, AX); /* 0000:0da0 mov word ptr cs:[0x27], ax */
    TR(0x00da4); AX = 0xc39; /* 0000:0da4 lea ax, [0xc39] */
    TR(0x00da8); WW(CS_, 0x25, AX); /* 0000:0da8 mov word ptr cs:[0x25], ax */
    TR(0x00dac); PUSH(0x0daf); goto L01143; /* 0000:0dac call 0x1143 */
L00daf:
    TR(0x00daf); /* 0000:0daf cmp byte ptr cs:[0x40], 0 */
    TR(0x00db5); if (RB(CS_, 0x40) != 0x0) goto L00dd1; /* 0000:0db5 jne 0xdd1 */
    TR(0x00db7); PUSH(AX); /* 0000:0db7 push ax */
    TR(0x00db8); PUSH(BX); /* 0000:0db8 push bx */
    TR(0x00db9); PUSH(DX); /* 0000:0db9 push dx */
    TR(0x00dba); PUSH(SI); /* 0000:0dba push si */
    TR(0x00dbb); DH = 0x18; /* 0000:0dbb mov dh, 0x18 */
    TR(0x00dbd); DL = 0x1; /* 0000:0dbd mov dl, 1 */
    TR(0x00dbf); SI = 0xc69; /* 0000:0dbf lea si, [0xc69] */
    TR(0x00dc3); BL = RB(CS_, 0x10); /* 0000:0dc3 mov bl, byte ptr cs:[0x10] */
    TR(0x00dc8); PUSH(0x0dcb); goto L0133c; /* 0000:0dc8 call 0x133c */
L00dcb:
    TR(0x00dcb); SI = POP(); /* 0000:0dcb pop si */
    TR(0x00dcc); DX = POP(); /* 0000:0dcc pop dx */
    TR(0x00dcd); BX = POP(); /* 0000:0dcd pop bx */
    TR(0x00dce); AX = POP(); /* 0000:0dce pop ax */
    TR(0x00dcf); goto L00de9; /* 0000:0dcf jmp 0xde9 */
L00dd1:
    TR(0x00dd1); PUSH(AX); /* 0000:0dd1 push ax */
    TR(0x00dd2); PUSH(BX); /* 0000:0dd2 push bx */
    TR(0x00dd3); PUSH(DX); /* 0000:0dd3 push dx */
    TR(0x00dd4); PUSH(SI); /* 0000:0dd4 push si */
    TR(0x00dd5); DH = 0x18; /* 0000:0dd5 mov dh, 0x18 */
    TR(0x00dd7); DL = 0x1; /* 0000:0dd7 mov dl, 1 */
    TR(0x00dd9); SI = 0xc73; /* 0000:0dd9 lea si, [0xc73] */
    TR(0x00ddd); BL = RB(CS_, 0x11); /* 0000:0ddd mov bl, byte ptr cs:[0x11] */
    TR(0x00de2); PUSH(0x0de5); goto L0133c; /* 0000:0de2 call 0x133c */
L00de5:
    TR(0x00de5); SI = POP(); /* 0000:0de5 pop si */
    TR(0x00de6); DX = POP(); /* 0000:0de6 pop dx */
    TR(0x00de7); BX = POP(); /* 0000:0de7 pop bx */
    TR(0x00de8); AX = POP(); /* 0000:0de8 pop ax */
L00de9:
    TR(0x00de9); PUSH(0x0dec); goto L00b5d; /* 0000:0de9 call 0xb5d */
L00dec:
    TR(0x00dec); WB(CS_, 0x13, 0x0); /* 0000:0dec mov byte ptr cs:[0x13], 0 */
    TR(0x00df2); WB(CS_, 0x20, 0x4); /* 0000:0df2 mov byte ptr cs:[0x20], 4 */
    TR(0x00df8); PUSH(0x0dfb); goto L0098a; /* 0000:0df8 call 0x98a */
L00dfb:
    TR(0x00dfb); { uint8_t a_ = RB(CS_, 0x13), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0dfb cmp byte ptr cs:[0x13], 0 */
    TR(0x00e01); if (!ZF) goto L00e06; /* 0000:0e01 jne 0xe06 */
    TR(0x00e03); goto L00ec5; /* 0000:0e03 jmp 0xec5 */
L00e06:
    TR(0x00e06); AX = 0; /* 0000:0e06 xor ax, ax */
    TR(0x00e08); WW(CS_, 0x47, AX); /* 0000:0e08 mov word ptr cs:[0x47], ax */
L00e0c:
    TR(0x00e0c); AX = 0x74b; /* 0000:0e0c lea ax, [0x74b] */
    TR(0x00e10); WW(CS_, 0x27, AX); /* 0000:0e10 mov word ptr cs:[0x27], ax */
    TR(0x00e14); PUSH(0x0e17); goto L01143; /* 0000:0e14 call 0x1143 */
L00e17:
    TR(0x00e17); BX = RW(CS_, 0x47); /* 0000:0e17 mov bx, word ptr cs:[0x47] */
    TR(0x00e1c); WW(CS_, 0x49, BX); /* 0000:0e1c mov word ptr cs:[0x49], bx */
    TR(0x00e21); BX <<= 1; /* 0000:0e21 shl bx, 1 */
    TR(0x00e23); BX = RW(DS_, (uint16_t)(BX + 0xd33)); /* 0000:0e23 mov bx, word ptr [bx + 0xd33] */
    TR(0x00e27); AX = BX; /* 0000:0e27 mov ax, bx */
    TR(0x00e29); PUSH(AX); /* 0000:0e29 push ax */
    TR(0x00e2a); PUSH(BX); /* 0000:0e2a push bx */
    TR(0x00e2b); PUSH(DX); /* 0000:0e2b push dx */
    TR(0x00e2c); PUSH(SI); /* 0000:0e2c push si */
    TR(0x00e2d); DH = 0x2; /* 0000:0e2d mov dh, 2 */
    TR(0x00e2f); DL = 0x10; /* 0000:0e2f mov dl, 0x10 */
    TR(0x00e31); SI = BX; /* 0000:0e31 lea si, [bx] */
    TR(0x00e33); BL = 0x3; /* 0000:0e33 mov bl, 3 */
    TR(0x00e35); PUSH(0x0e38); goto L0133c; /* 0000:0e35 call 0x133c */
L00e38:
    TR(0x00e38); SI = POP(); /* 0000:0e38 pop si */
    TR(0x00e39); DX = POP(); /* 0000:0e39 pop dx */
    TR(0x00e3a); BX = POP(); /* 0000:0e3a pop bx */
    TR(0x00e3b); AX = POP(); /* 0000:0e3b pop ax */
    TR(0x00e3c); PUSH(AX); /* 0000:0e3c push ax */
    TR(0x00e3d); PUSH(BX); /* 0000:0e3d push bx */
    TR(0x00e3e); PUSH(DX); /* 0000:0e3e push dx */
    TR(0x00e3f); PUSH(SI); /* 0000:0e3f push si */
    TR(0x00e40); DH = 0x7; /* 0000:0e40 mov dh, 7 */
    TR(0x00e42); DL = 0x1a; /* 0000:0e42 mov dl, 0x1a */
    TR(0x00e44); SI = BX; /* 0000:0e44 lea si, [bx] */
    TR(0x00e46); BL = 0x3; /* 0000:0e46 mov bl, 3 */
    TR(0x00e48); PUSH(0x0e4b); goto L0133c; /* 0000:0e48 call 0x133c */
L00e4b:
    TR(0x00e4b); SI = POP(); /* 0000:0e4b pop si */
    TR(0x00e4c); DX = POP(); /* 0000:0e4c pop dx */
    TR(0x00e4d); BX = POP(); /* 0000:0e4d pop bx */
    TR(0x00e4e); AX = POP(); /* 0000:0e4e pop ax */
    TR(0x00e4f); PUSH(0x0e52); goto L00b5d; /* 0000:0e4f call 0xb5d */
L00e52:
    TR(0x00e52); PUSH(0x0e55); goto L00beb; /* 0000:0e52 call 0xbeb */
L00e55:
    TR(0x00e55); PUSH(0x0e58); goto L00eee; /* 0000:0e55 call 0xeee */
L00e58:
    TR(0x00e58); PUSH(0x0e5b); goto L025c7; /* 0000:0e58 call 0x25c7 */
L00e5b:
    TR(0x00e5b); PUSH(0x0e5e); goto L0242f; /* 0000:0e5b call 0x242f */
L00e5e:
    TR(0x00e5e); PUSH(0x0e61); goto L00f72; /* 0000:0e5e call 0xf72 */
L00e61:
    TR(0x00e61); goto L00e69; /* 0000:0e61 jmp 0xe69 */
L00e63:
    TR(0x00e63); PUSH(0x0e66); goto L00eee; /* 0000:0e63 call 0xeee */
L00e66:
    TR(0x00e66); PUSH(0x0e69); goto L00fb0; /* 0000:0e66 call 0xfb0 */
L00e69:
    TR(0x00e69); PUSH(0x0e6c); goto L00fed; /* 0000:0e69 call 0xfed */
L00e6c:
    TR(0x00e6c); /* 0000:0e6c cmp byte ptr cs:[0x1d], 0 */
    TR(0x00e72); if (RB(CS_, 0x1d) != 0x0) goto L00eac; /* 0000:0e72 jne 0xeac */
    TR(0x00e74); AL = RB(CS_, 0x1e); /* 0000:0e74 mov al, byte ptr cs:[0x1e] */
    TR(0x00e78); /* 0000:0e78 cmp al, 8 */
    TR(0x00e7a); if (AL != 0x8) goto L00e91; /* 0000:0e7a jne 0xe91 */
    TR(0x00e7c); PUSH(0x0e7f); goto L0256a; /* 0000:0e7c call 0x256a */
L00e7f:
    TR(0x00e7f); WW(CS_, 0x49, (uint16_t)(RW(CS_, 0x49) + 1)); /* 0000:0e7f inc word ptr cs:[0x49] */
    TR(0x00e84); AX = RW(CS_, 0x49); /* 0000:0e84 mov ax, word ptr cs:[0x49] */
    TR(0x00e88); AX &= 0x7; /* 0000:0e88 and ax, 7 */
    TR(0x00e8b); WW(CS_, 0x49, AX); /* 0000:0e8b mov word ptr cs:[0x49], ax */
    TR(0x00e8f); goto L00e63; /* 0000:0e8f jmp 0xe63 */
L00e91:
    TR(0x00e91); /* 0000:0e91 cmp al, 4 */
    TR(0x00e93); if (AL != 0x4) goto L00eaa; /* 0000:0e93 jne 0xeaa */
    TR(0x00e95); PUSH(0x0e98); goto L0256a; /* 0000:0e95 call 0x256a */
L00e98:
    TR(0x00e98); WW(CS_, 0x49, (uint16_t)(RW(CS_, 0x49) - 1)); /* 0000:0e98 dec word ptr cs:[0x49] */
    TR(0x00e9d); AX = RW(CS_, 0x49); /* 0000:0e9d mov ax, word ptr cs:[0x49] */
    TR(0x00ea1); AX &= 0x7; /* 0000:0ea1 and ax, 7 */
    TR(0x00ea4); WW(CS_, 0x49, AX); /* 0000:0ea4 mov word ptr cs:[0x49], ax */
    TR(0x00ea8); goto L00e63; /* 0000:0ea8 jmp 0xe63 */
L00eaa:
    TR(0x00eaa); goto L00e69; /* 0000:0eaa jmp 0xe69 */
L00eac:
    TR(0x00eac); PUSH(0x0eaf); goto L0256a; /* 0000:0eac call 0x256a */
L00eaf:
    TR(0x00eaf); PUSH(0x0eb2); goto L00f42; /* 0000:0eaf call 0xf42 */
L00eb2:
    TR(0x00eb2); PUSH(0x0eb5); goto L00b5d; /* 0000:0eb2 call 0xb5d */
L00eb5:
    TR(0x00eb5); WW(CS_, 0x47, (uint16_t)(RW(CS_, 0x47) + 1)); /* 0000:0eb5 inc word ptr cs:[0x47] */
    TR(0x00eba); { uint16_t a_ = RW(CS_, 0x47), b_ = 0x7; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:0eba cmp word ptr cs:[0x47], 7 */
    TR(0x00ec0); if (!ZF && SF == OF) goto L00ec5; /* 0000:0ec0 jg 0xec5 */
    TR(0x00ec2); goto L00e0c; /* 0000:0ec2 jmp 0xe0c */
L00ec5:
    TR(0x00ec5); CX = POP(); /* 0000:0ec5 pop cx */
    TR(0x00ec6); BX = POP(); /* 0000:0ec6 pop bx */
    TR(0x00ec7); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0ec7 ret  */

/* ---- f_0000_0ec8 */
L00ec8:
    TR(0x00ec8); PUSH(AX); /* 0000:0ec8 push ax */
    TR(0x00ec9); PUSH(BX); /* 0000:0ec9 push bx */
    TR(0x00eca); BX = RW(CS_, 0x49); /* 0000:0eca mov bx, word ptr cs:[0x49] */
    TR(0x00ecf); { uint8_t a_ = RB(CS_, 0x40), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0ecf cmp byte ptr cs:[0x40], 1 */
    TR(0x00ed5); if (ZF) goto L00edd; /* 0000:0ed5 je 0xedd */
    TR(0x00ed7); AL = RB(DS_, (uint16_t)(BX + 0x119a)); /* 0000:0ed7 mov al, byte ptr [bx + 0x119a] */
    TR(0x00edb); goto L00ee1; /* 0000:0edb jmp 0xee1 */
L00edd:
    TR(0x00edd); AL = RB(DS_, (uint16_t)(BX + 0x11a2)); /* 0000:0edd mov al, byte ptr [bx + 0x11a2] */
L00ee1:
    TR(0x00ee1); WB(CS_, 0x4b, AL); /* 0000:0ee1 mov byte ptr cs:[0x4b], al */
    TR(0x00ee5); AH = 0x0; /* 0000:0ee5 mov ah, 0 */
    TR(0x00ee7); WW(CS_, 0x3c, AX); /* 0000:0ee7 mov word ptr cs:[0x3c], ax */
    TR(0x00eeb); BX = POP(); /* 0000:0eeb pop bx */
    TR(0x00eec); AX = POP(); /* 0000:0eec pop ax */
    TR(0x00eed); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0eed ret  */

/* ---- f_0000_0eee */
L00eee:
    TR(0x00eee); PUSH(AX); /* 0000:0eee push ax */
    TR(0x00eef); PUSH(BX); /* 0000:0eef push bx */
    TR(0x00ef0); BX = RW(CS_, 0x49); /* 0000:0ef0 mov bx, word ptr cs:[0x49] */
    TR(0x00ef5); { uint8_t a_ = RB(CS_, 0x40), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0ef5 cmp byte ptr cs:[0x40], 1 */
    TR(0x00efb); if (ZF) goto L00f03; /* 0000:0efb je 0xf03 */
    TR(0x00efd); AL = RB(DS_, (uint16_t)(BX + 0x118a)); /* 0000:0efd mov al, byte ptr [bx + 0x118a] */
    TR(0x00f01); goto L00f07; /* 0000:0f01 jmp 0xf07 */
L00f03:
    TR(0x00f03); AL = RB(DS_, (uint16_t)(BX + 0x1192)); /* 0000:0f03 mov al, byte ptr [bx + 0x1192] */
L00f07:
    TR(0x00f07); WB(CS_, 0x4b, AL); /* 0000:0f07 mov byte ptr cs:[0x4b], al */
    TR(0x00f0b); AH = 0x0; /* 0000:0f0b mov ah, 0 */
    TR(0x00f0d); WW(CS_, 0x3c, AX); /* 0000:0f0d mov word ptr cs:[0x3c], ax */
    TR(0x00f11); BX = POP(); /* 0000:0f11 pop bx */
    TR(0x00f12); AX = POP(); /* 0000:0f12 pop ax */
    TR(0x00f13); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f13 ret  */

/* ---- f_0000_0f14 */
L00f14:
    TR(0x00f14); PUSH(DX); /* 0000:0f14 push dx */
    TR(0x00f15); PUSH(SI); /* 0000:0f15 push si */
    TR(0x00f16); { uint8_t a_ = RB(CS_, 0x40), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0f16 cmp byte ptr cs:[0x40], 0 */
    TR(0x00f1c); if (!ZF) goto L00f23; /* 0000:0f1c jne 0xf23 */
L00f1e:
    TR(0x00f1e); SI = 0x119a; /* 0000:0f1e mov si, 0x119a */
    TR(0x00f21); goto L00f26; /* 0000:0f21 jmp 0xf26 */
L00f23:
    TR(0x00f23); SI = 0x11a2; /* 0000:0f23 mov si, 0x11a2 */
L00f26:
    TR(0x00f26); BX = RW(CS_, 0x47); /* 0000:0f26 mov bx, word ptr cs:[0x47] */
    TR(0x00f2b); DH = RB(DS_, (uint16_t)(BX + SI)); /* 0000:0f2b mov dh, byte ptr [bx + si] */
    TR(0x00f2d); BX = RW(CS_, 0x49); /* 0000:0f2d mov bx, word ptr cs:[0x49] */
    TR(0x00f32); DL = RB(DS_, (uint16_t)(BX + SI)); /* 0000:0f32 mov dl, byte ptr [bx + si] */
    TR(0x00f34); { uint8_t t_ = DL; DL = DH; DH = t_; } /* 0000:0f34 xchg dl, dh */
    TR(0x00f36); WB(DS_, (uint16_t)(BX + SI), DL); /* 0000:0f36 mov byte ptr [bx + si], dl */
    TR(0x00f38); BX = RW(CS_, 0x47); /* 0000:0f38 mov bx, word ptr cs:[0x47] */
    TR(0x00f3d); WB(DS_, (uint16_t)(BX + SI), DH); /* 0000:0f3d mov byte ptr [bx + si], dh */
    TR(0x00f3f); SI = POP(); /* 0000:0f3f pop si */
    TR(0x00f40); DX = POP(); /* 0000:0f40 pop dx */
    TR(0x00f41); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f41 ret  */

/* ---- f_0000_0f42 */
L00f42:
    TR(0x00f42); PUSH(BX); /* 0000:0f42 push bx */
    TR(0x00f43); PUSH(DX); /* 0000:0f43 push dx */
    TR(0x00f44); PUSH(SI); /* 0000:0f44 push si */
    TR(0x00f45); { uint8_t a_ = RB(CS_, 0x40), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:0f45 cmp byte ptr cs:[0x40], 0 */
    TR(0x00f4b); if (!ZF) goto L00f52; /* 0000:0f4b jne 0xf52 */
L00f4d:
    TR(0x00f4d); SI = 0x118a; /* 0000:0f4d mov si, 0x118a */
    TR(0x00f50); goto L00f55; /* 0000:0f50 jmp 0xf55 */
L00f52:
    TR(0x00f52); SI = 0x1192; /* 0000:0f52 mov si, 0x1192 */
L00f55:
    TR(0x00f55); BX = RW(CS_, 0x47); /* 0000:0f55 mov bx, word ptr cs:[0x47] */
    TR(0x00f5a); DH = RB(DS_, (uint16_t)(BX + SI)); /* 0000:0f5a mov dh, byte ptr [bx + si] */
    TR(0x00f5c); BX = RW(CS_, 0x49); /* 0000:0f5c mov bx, word ptr cs:[0x49] */
    TR(0x00f61); DL = RB(DS_, (uint16_t)(BX + SI)); /* 0000:0f61 mov dl, byte ptr [bx + si] */
    TR(0x00f63); { uint8_t t_ = DL; DL = DH; DH = t_; } /* 0000:0f63 xchg dl, dh */
    TR(0x00f65); WB(DS_, (uint16_t)(BX + SI), DL); /* 0000:0f65 mov byte ptr [bx + si], dl */
    TR(0x00f67); BX = RW(CS_, 0x47); /* 0000:0f67 mov bx, word ptr cs:[0x47] */
    TR(0x00f6c); WB(DS_, (uint16_t)(BX + SI), DH); /* 0000:0f6c mov byte ptr [bx + si], dh */
    TR(0x00f6e); SI = POP(); /* 0000:0f6e pop si */
    TR(0x00f6f); DX = POP(); /* 0000:0f6f pop dx */
    TR(0x00f70); BX = POP(); /* 0000:0f70 pop bx */
    TR(0x00f71); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0f71 ret  */

/* ---- f_0000_0f72 */
L00f72:
    TR(0x00f72); PUSH(BX); /* 0000:0f72 push bx */
    TR(0x00f73); BX = RW(CS_, 0x3c); /* 0000:0f73 mov bx, word ptr cs:[0x3c] */
    TR(0x00f78); BX <<= 1; /* 0000:0f78 shl bx, 1 */
    TR(0x00f7a); BX = RW(DS_, (uint16_t)(BX + 0x15be)); /* 0000:0f7a mov bx, word ptr [bx + 0x15be] */
    TR(0x00f7e); /* 0000:0f7e cmp word ptr cs:[0x3c], 9 */
    TR(0x00f84); if (RW(CS_, 0x3c) != 0x9) goto L00f9b; /* 0000:0f84 jne 0xf9b */
    TR(0x00f86); PUSH(AX); /* 0000:0f86 push ax */
    TR(0x00f87); PUSH(BX); /* 0000:0f87 push bx */
    TR(0x00f88); PUSH(DX); /* 0000:0f88 push dx */
    TR(0x00f89); PUSH(SI); /* 0000:0f89 push si */
    TR(0x00f8a); DH = 0x7; /* 0000:0f8a mov dh, 7 */
    TR(0x00f8c); DL = 0x2; /* 0000:0f8c mov dl, 2 */
    TR(0x00f8e); SI = BX; /* 0000:0f8e lea si, [bx] */
    TR(0x00f90); BL = 0x3; /* 0000:0f90 mov bl, 3 */
    TR(0x00f92); PUSH(0x0f95); goto L0133c; /* 0000:0f92 call 0x133c */
L00f95:
    TR(0x00f95); SI = POP(); /* 0000:0f95 pop si */
    TR(0x00f96); DX = POP(); /* 0000:0f96 pop dx */
    TR(0x00f97); BX = POP(); /* 0000:0f97 pop bx */
    TR(0x00f98); AX = POP(); /* 0000:0f98 pop ax */
    TR(0x00f99); goto L00fae; /* 0000:0f99 jmp 0xfae */
L00f9b:
    TR(0x00f9b); PUSH(AX); /* 0000:0f9b push ax */
    TR(0x00f9c); PUSH(BX); /* 0000:0f9c push bx */
    TR(0x00f9d); PUSH(DX); /* 0000:0f9d push dx */
    TR(0x00f9e); PUSH(SI); /* 0000:0f9e push si */
    TR(0x00f9f); DH = 0x7; /* 0000:0f9f mov dh, 7 */
    TR(0x00fa1); DL = 0x3; /* 0000:0fa1 mov dl, 3 */
    TR(0x00fa3); SI = BX; /* 0000:0fa3 lea si, [bx] */
    TR(0x00fa5); BL = 0x3; /* 0000:0fa5 mov bl, 3 */
    TR(0x00fa7); PUSH(0x0faa); goto L0133c; /* 0000:0fa7 call 0x133c */
L00faa:
    TR(0x00faa); SI = POP(); /* 0000:0faa pop si */
    TR(0x00fab); DX = POP(); /* 0000:0fab pop dx */
    TR(0x00fac); BX = POP(); /* 0000:0fac pop bx */
    TR(0x00fad); AX = POP(); /* 0000:0fad pop ax */
L00fae:
    TR(0x00fae); BX = POP(); /* 0000:0fae pop bx */
    TR(0x00faf); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0faf ret  */

/* ---- f_0000_0fb0 */
L00fb0:
    TR(0x00fb0); PUSH(BX); /* 0000:0fb0 push bx */
    TR(0x00fb1); BX = RW(CS_, 0x3c); /* 0000:0fb1 mov bx, word ptr cs:[0x3c] */
    TR(0x00fb6); BX <<= 1; /* 0000:0fb6 shl bx, 1 */
    TR(0x00fb8); BX = RW(DS_, (uint16_t)(BX + 0x159e)); /* 0000:0fb8 mov bx, word ptr [bx + 0x159e] */
    TR(0x00fbc); WW(CS_, 0x27, BX); /* 0000:0fbc mov word ptr cs:[0x27], bx */
    TR(0x00fc1); PUSH(0x0fc4); goto L01143; /* 0000:0fc1 call 0x1143 */
L00fc4:
    TR(0x00fc4); PUSH(0x0fc7); goto L025c7; /* 0000:0fc4 call 0x25c7 */
L00fc7:
    TR(0x00fc7); PUSH(0x0fca); goto L0242f; /* 0000:0fc7 call 0x242f */
L00fca:
    TR(0x00fca); BX = POP(); /* 0000:0fca pop bx */
    TR(0x00fcb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0fcb ret  */

/* ---- f_0000_0fcc */
L00fcc:
    TR(0x00fcc); PUSH(CX); /* 0000:0fcc push cx */
    TR(0x00fcd); PUSH(DI); /* 0000:0fcd push di */
    TR(0x00fce); PUSH(SI); /* 0000:0fce push si */
    TR(0x00fcf); PUSH(ES_); /* 0000:0fcf push es */
    TR(0x00fd0); PUSH(DS_); /* 0000:0fd0 push ds */
    TR(0x00fd1); AX = SEG(0x1767); /* 0000:0fd1 mov ax, 0x1767 */
    TR(0x00fd4); ES_ = AX; /* 0000:0fd4 mov es, ax */
    TR(0x00fd6); SI = 0xc69; /* 0000:0fd6 mov si, 0xc69 */
    TR(0x00fd9); DI = 0x1178; /* 0000:0fd9 mov di, 0x1178 */
    TR(0x00fdc); CX = 0x9; /* 0000:0fdc mov cx, 9 */
L00fdf:
    TR(0x00fdf); REP_MOVSB(DS_); /* 0000:0fdf rep movsb byte ptr es:[di], byte ptr [si] */
L00fe1:
    TR(0x00fe1); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:0fe1 inc si */
    TR(0x00fe2); CX = 0x9; /* 0000:0fe2 mov cx, 9 */
L00fe5:
    TR(0x00fe5); REP_MOVSB(DS_); /* 0000:0fe5 rep movsb byte ptr es:[di], byte ptr [si] */
L00fe7:
    TR(0x00fe7); DS_ = POP(); /* 0000:0fe7 pop ds */
    TR(0x00fe8); ES_ = POP(); /* 0000:0fe8 pop es */
    TR(0x00fe9); SI = POP(); /* 0000:0fe9 pop si */
    TR(0x00fea); DI = POP(); /* 0000:0fea pop di */
    TR(0x00feb); CX = POP(); /* 0000:0feb pop cx */
    TR(0x00fec); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:0fec ret  */

/* ---- f_0000_0fed */
L00fed:
    TR(0x00fed); { uint8_t a_ = RB(DS_, 0x11b4), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:0fed cmp byte ptr [0x11b4], 0 */
    TR(0x00ff2); if (ZF) goto L00ffe; /* 0000:0ff2 je 0xffe */
    TR(0x00ff4); PUSH(0x0ff7); goto L01eb8; /* 0000:0ff4 call 0x1eb8 */
L00ff7:
    TR(0x00ff7); { uint8_t a_ = AL, b_ = RB(CS_, 0x1b); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:0ff7 cmp al, byte ptr cs:[0x1b] */
    TR(0x00ffc); if (!ZF) goto L0101f; /* 0000:0ffc jne 0x101f */
L00ffe:
    TR(0x00ffe); PUSH(0x1001); goto L01f13; /* 0000:0ffe call 0x1f13 */
L01001:
    TR(0x01001); /* 0000:1001 test al, 0x80 */
    TR(0x01003); if ((uint8_t)(AL & 0x80) == 0) goto L0100d; /* 0000:1003 je 0x100d */
L01005:
    TR(0x01005); /* 0000:1005 cmp al, 0x8d */
    TR(0x01007); if (AL != 0x8d) goto L00fed; /* 0000:1007 jne 0xfed */
L01009:
    TR(0x01009); AL = 0x10; /* 0000:1009 mov al, 0x10 */
    TR(0x0100b); goto L01016; /* 0000:100b jmp 0x1016 */
L0100d:
    TR(0x0100d); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:100d cmp al, 0x20 */
    TR(0x0100f); if (!ZF) goto L01014; /* 0000:100f jne 0x1014 */
    TR(0x01011); PUSH(0x1014); goto L01042; /* 0000:1011 call 0x1042 */
L01014:
    TR(0x01014); AL &= 0xf; /* 0000:1014 and al, 0xf */
L01016:
    TR(0x01016); /* 0000:1016 cmp al, byte ptr cs:[0x1c] */
    TR(0x0101b); if (AL != RB(CS_, 0x1c)) goto L01025; /* 0000:101b jne 0x1025 */
L0101d:
    TR(0x0101d); goto L00fed; /* 0000:101d jmp 0xfed */
L0101f:
    TR(0x0101f); WB(CS_, 0x1b, AL); /* 0000:101f mov byte ptr cs:[0x1b], al */
    TR(0x01023); goto L01029; /* 0000:1023 jmp 0x1029 */
L01025:
    TR(0x01025); WB(CS_, 0x1c, AL); /* 0000:1025 mov byte ptr cs:[0x1c], al */
L01029:
    TR(0x01029); AH = AL; /* 0000:1029 mov ah, al */
    TR(0x0102b); AX &= 0x300f; /* 0000:102b and ax, 0x300f */
    TR(0x0102e); WB(CS_, 0x1d, AH); /* 0000:102e mov byte ptr cs:[0x1d], ah */
    TR(0x01033); AH = AL; /* 0000:1033 mov ah, al */
    TR(0x01035); { uint16_t a_ = AX, b_ = 0xc03; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:1035 and ax, 0xc03 */
    TR(0x01038); WB(CS_, 0x1e, AH); /* 0000:1038 mov byte ptr cs:[0x1e], ah */
    TR(0x0103d); WB(CS_, 0x1f, AL); /* 0000:103d mov byte ptr cs:[0x1f], al */
    TR(0x01041); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1041 ret  */

/* ---- f_0000_1042 */
L01042:
    TR(0x01042); PUSH(0x1045); goto L00115; /* 0000:1042 call 0x115 */
L01045:
    TR(0x01045); AX = 0x4c01; /* 0000:1045 mov ax, 0x4c01 */
    TR(0x01048); do_int(0x21); /* 0000:1048 int 0x21 */

/* ---- f_0000_104a */
L0104a:
    TR(0x0104a); PUSH(AX); /* 0000:104a push ax */
    TR(0x0104b); PUSH(BX); /* 0000:104b push bx */
    TR(0x0104c); PUSH(DX); /* 0000:104c push dx */
    TR(0x0104d); PUSH(SI); /* 0000:104d push si */
    TR(0x0104e); DH = 0x7; /* 0000:104e mov dh, 7 */
    TR(0x01050); DL = 0xb; /* 0000:1050 mov dl, 0xb */
    TR(0x01052); SI = 0x139; /* 0000:1052 lea si, [0x139] */
    TR(0x01056); BL = 0x0; /* 0000:1056 mov bl, 0 */
    TR(0x01058); PUSH(0x105b); goto L0133c; /* 0000:1058 call 0x133c */
L0105b:
    TR(0x0105b); SI = POP(); /* 0000:105b pop si */
    TR(0x0105c); DX = POP(); /* 0000:105c pop dx */
    TR(0x0105d); BX = POP(); /* 0000:105d pop bx */
    TR(0x0105e); AX = POP(); /* 0000:105e pop ax */
    TR(0x0105f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:105f ret  */

/* ---- f_0000_1060 */
L01060:
    TR(0x01060); PUSH(AX); /* 0000:1060 push ax */
    TR(0x01061); PUSH(BX); /* 0000:1061 push bx */
    TR(0x01062); PUSH(DX); /* 0000:1062 push dx */
    TR(0x01063); PUSH(SI); /* 0000:1063 push si */
    TR(0x01064); DH = 0x0; /* 0000:1064 mov dh, 0 */
    TR(0x01066); DL = 0xb; /* 0000:1066 mov dl, 0xb */
    TR(0x01068); SI = 0x139; /* 0000:1068 lea si, [0x139] */
    TR(0x0106c); BL = 0x0; /* 0000:106c mov bl, 0 */
    TR(0x0106e); PUSH(0x1071); goto L0133c; /* 0000:106e call 0x133c */
L01071:
    TR(0x01071); SI = POP(); /* 0000:1071 pop si */
    TR(0x01072); DX = POP(); /* 0000:1072 pop dx */
    TR(0x01073); BX = POP(); /* 0000:1073 pop bx */
    TR(0x01074); AX = POP(); /* 0000:1074 pop ax */
    TR(0x01075); PUSH(AX); /* 0000:1075 push ax */
    TR(0x01076); PUSH(BX); /* 0000:1076 push bx */
    TR(0x01077); PUSH(DX); /* 0000:1077 push dx */
    TR(0x01078); PUSH(SI); /* 0000:1078 push si */
    TR(0x01079); DH = 0x1; /* 0000:1079 mov dh, 1 */
    TR(0x0107b); DL = 0xb; /* 0000:107b mov dl, 0xb */
    TR(0x0107d); SI = 0x139; /* 0000:107d lea si, [0x139] */
    TR(0x01081); BL = 0x0; /* 0000:1081 mov bl, 0 */
    TR(0x01083); PUSH(0x1086); goto L0133c; /* 0000:1083 call 0x133c */
L01086:
    TR(0x01086); SI = POP(); /* 0000:1086 pop si */
    TR(0x01087); DX = POP(); /* 0000:1087 pop dx */
    TR(0x01088); BX = POP(); /* 0000:1088 pop bx */
    TR(0x01089); AX = POP(); /* 0000:1089 pop ax */
    TR(0x0108a); PUSH(AX); /* 0000:108a push ax */
    TR(0x0108b); PUSH(BX); /* 0000:108b push bx */
    TR(0x0108c); PUSH(DX); /* 0000:108c push dx */
    TR(0x0108d); PUSH(SI); /* 0000:108d push si */
    TR(0x0108e); DH = 0x2; /* 0000:108e mov dh, 2 */
    TR(0x01090); DL = 0xb; /* 0000:1090 mov dl, 0xb */
    TR(0x01092); SI = 0x139; /* 0000:1092 lea si, [0x139] */
    TR(0x01096); BL = 0x0; /* 0000:1096 mov bl, 0 */
    TR(0x01098); PUSH(0x109b); goto L0133c; /* 0000:1098 call 0x133c */
L0109b:
    TR(0x0109b); SI = POP(); /* 0000:109b pop si */
    TR(0x0109c); DX = POP(); /* 0000:109c pop dx */
    TR(0x0109d); BX = POP(); /* 0000:109d pop bx */
    TR(0x0109e); AX = POP(); /* 0000:109e pop ax */
    TR(0x0109f); PUSH(AX); /* 0000:109f push ax */
    TR(0x010a0); PUSH(BX); /* 0000:10a0 push bx */
    TR(0x010a1); PUSH(DX); /* 0000:10a1 push dx */
    TR(0x010a2); PUSH(SI); /* 0000:10a2 push si */
    TR(0x010a3); DH = 0x3; /* 0000:10a3 mov dh, 3 */
    TR(0x010a5); DL = 0xb; /* 0000:10a5 mov dl, 0xb */
    TR(0x010a7); SI = 0x139; /* 0000:10a7 lea si, [0x139] */
    TR(0x010ab); BL = 0x0; /* 0000:10ab mov bl, 0 */
    TR(0x010ad); PUSH(0x10b0); goto L0133c; /* 0000:10ad call 0x133c */
L010b0:
    TR(0x010b0); SI = POP(); /* 0000:10b0 pop si */
    TR(0x010b1); DX = POP(); /* 0000:10b1 pop dx */
    TR(0x010b2); BX = POP(); /* 0000:10b2 pop bx */
    TR(0x010b3); AX = POP(); /* 0000:10b3 pop ax */
    TR(0x010b4); PUSH(AX); /* 0000:10b4 push ax */
    TR(0x010b5); PUSH(BX); /* 0000:10b5 push bx */
    TR(0x010b6); PUSH(DX); /* 0000:10b6 push dx */
    TR(0x010b7); PUSH(SI); /* 0000:10b7 push si */
    TR(0x010b8); DH = 0x4; /* 0000:10b8 mov dh, 4 */
    TR(0x010ba); DL = 0xb; /* 0000:10ba mov dl, 0xb */
    TR(0x010bc); SI = 0x139; /* 0000:10bc lea si, [0x139] */
    TR(0x010c0); BL = 0x0; /* 0000:10c0 mov bl, 0 */
    TR(0x010c2); PUSH(0x10c5); goto L0133c; /* 0000:10c2 call 0x133c */
L010c5:
    TR(0x010c5); SI = POP(); /* 0000:10c5 pop si */
    TR(0x010c6); DX = POP(); /* 0000:10c6 pop dx */
    TR(0x010c7); BX = POP(); /* 0000:10c7 pop bx */
    TR(0x010c8); AX = POP(); /* 0000:10c8 pop ax */
    TR(0x010c9); PUSH(AX); /* 0000:10c9 push ax */
    TR(0x010ca); PUSH(BX); /* 0000:10ca push bx */
    TR(0x010cb); PUSH(DX); /* 0000:10cb push dx */
    TR(0x010cc); PUSH(SI); /* 0000:10cc push si */
    TR(0x010cd); DH = 0x5; /* 0000:10cd mov dh, 5 */
    TR(0x010cf); DL = 0xb; /* 0000:10cf mov dl, 0xb */
    TR(0x010d1); SI = 0x139; /* 0000:10d1 lea si, [0x139] */
    TR(0x010d5); BL = 0x0; /* 0000:10d5 mov bl, 0 */
    TR(0x010d7); PUSH(0x10da); goto L0133c; /* 0000:10d7 call 0x133c */
L010da:
    TR(0x010da); SI = POP(); /* 0000:10da pop si */
    TR(0x010db); DX = POP(); /* 0000:10db pop dx */
    TR(0x010dc); BX = POP(); /* 0000:10dc pop bx */
    TR(0x010dd); AX = POP(); /* 0000:10dd pop ax */
    TR(0x010de); PUSH(AX); /* 0000:10de push ax */
    TR(0x010df); PUSH(BX); /* 0000:10df push bx */
    TR(0x010e0); PUSH(DX); /* 0000:10e0 push dx */
    TR(0x010e1); PUSH(SI); /* 0000:10e1 push si */
    TR(0x010e2); DH = 0x6; /* 0000:10e2 mov dh, 6 */
    TR(0x010e4); DL = 0xb; /* 0000:10e4 mov dl, 0xb */
    TR(0x010e6); SI = 0x139; /* 0000:10e6 lea si, [0x139] */
    TR(0x010ea); BL = 0x0; /* 0000:10ea mov bl, 0 */
    TR(0x010ec); PUSH(0x10ef); goto L0133c; /* 0000:10ec call 0x133c */
L010ef:
    TR(0x010ef); SI = POP(); /* 0000:10ef pop si */
    TR(0x010f0); DX = POP(); /* 0000:10f0 pop dx */
    TR(0x010f1); BX = POP(); /* 0000:10f1 pop bx */
    TR(0x010f2); AX = POP(); /* 0000:10f2 pop ax */
    TR(0x010f3); PUSH(AX); /* 0000:10f3 push ax */
    TR(0x010f4); PUSH(BX); /* 0000:10f4 push bx */
    TR(0x010f5); PUSH(DX); /* 0000:10f5 push dx */
    TR(0x010f6); PUSH(SI); /* 0000:10f6 push si */
    TR(0x010f7); DH = 0x7; /* 0000:10f7 mov dh, 7 */
    TR(0x010f9); DL = 0xb; /* 0000:10f9 mov dl, 0xb */
    TR(0x010fb); SI = 0x139; /* 0000:10fb lea si, [0x139] */
    TR(0x010ff); BL = 0x0; /* 0000:10ff mov bl, 0 */
    TR(0x01101); PUSH(0x1104); goto L0133c; /* 0000:1101 call 0x133c */
L01104:
    TR(0x01104); SI = POP(); /* 0000:1104 pop si */
    TR(0x01105); DX = POP(); /* 0000:1105 pop dx */
    TR(0x01106); BX = POP(); /* 0000:1106 pop bx */
    TR(0x01107); AX = POP(); /* 0000:1107 pop ax */
    TR(0x01108); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1108 ret  */

/* ---- f_0000_1109 */
L01109:
    TR(0x01109); PUSH(0x110c); goto L0104a; /* 0000:1109 call 0x104a */
L0110c:
    TR(0x0110c); PUSH(AX); /* 0000:110c push ax */
    TR(0x0110d); PUSH(BX); /* 0000:110d push bx */
    TR(0x0110e); PUSH(CX); /* 0000:110e push cx */
    TR(0x0110f); PUSH(DX); /* 0000:110f push dx */
    TR(0x01110); PUSH(SI); /* 0000:1110 push si */
    TR(0x01111); DH = 0x7; /* 0000:1111 mov dh, 7 */
    TR(0x01113); DL = 0xf; /* 0000:1113 mov dl, 0xf */
    TR(0x01115); SI = RW(CS_, 0x25); /* 0000:1115 mov si, word ptr cs:[0x25] */
    TR(0x0111a); AL = RB(CS_, 0x13); /* 0000:111a mov al, byte ptr cs:[0x13] */
    TR(0x0111e); /* 0000:111e cmp al, 0 */
    TR(0x01120); if (AL != 0x0) goto L01131; /* 0000:1120 jne 0x1131 */
L01122:
    TR(0x01122); BL = 0x2; /* 0000:1122 mov bl, 2 */
    TR(0x01124); PUSH(0x1127); goto L01171; /* 0000:1124 call 0x1171 */
L01127:
    TR(0x01127); DL = 0x1b; /* 0000:1127 mov dl, 0x1b */
    TR(0x01129); BL = 0x3; /* 0000:1129 mov bl, 3 */
    TR(0x0112b); PUSH(0x112e); goto L01171; /* 0000:112b call 0x1171 */
L0112e:
    TR(0x0112e); goto L0113d; /* 0000:112e jmp 0x113d */
L01131:
    TR(0x01131); BL = 0x3; /* 0000:1131 mov bl, 3 */
    TR(0x01133); PUSH(0x1136); goto L01171; /* 0000:1133 call 0x1171 */
L01136:
    TR(0x01136); DL = 0x1b; /* 0000:1136 mov dl, 0x1b */
    TR(0x01138); BL = 0x2; /* 0000:1138 mov bl, 2 */
    TR(0x0113a); PUSH(0x113d); goto L01171; /* 0000:113a call 0x1171 */
L0113d:
    TR(0x0113d); SI = POP(); /* 0000:113d pop si */
    TR(0x0113e); DX = POP(); /* 0000:113e pop dx */
    TR(0x0113f); CX = POP(); /* 0000:113f pop cx */
    TR(0x01140); BX = POP(); /* 0000:1140 pop bx */
    TR(0x01141); AX = POP(); /* 0000:1141 pop ax */
    TR(0x01142); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1142 ret  */

/* ---- f_0000_1143 */
L01143:
    TR(0x01143); PUSH(AX); /* 0000:1143 push ax */
    TR(0x01144); PUSH(BX); /* 0000:1144 push bx */
    TR(0x01145); PUSH(CX); /* 0000:1145 push cx */
    TR(0x01146); PUSH(DX); /* 0000:1146 push dx */
    TR(0x01147); PUSH(SI); /* 0000:1147 push si */
    TR(0x01148); CX = 0x7; /* 0000:1148 mov cx, 7 */
    TR(0x0114b); DH = 0x0; /* 0000:114b mov dh, 0 */
    TR(0x0114d); SI = RW(CS_, 0x27); /* 0000:114d mov si, word ptr cs:[0x27] */
    TR(0x01152); BL = 0x3; /* 0000:1152 mov bl, 3 */
L01154:
    TR(0x01154); PUSH(CX); /* 0000:1154 push cx */
    TR(0x01155); DL = 0xc; /* 0000:1155 mov dl, 0xc */
L01157:
    TR(0x01157); AL = RB(DS_, SI); /* 0000:1157 mov al, byte ptr [si] */
    TR(0x01159); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:1159 cmp al, 0 */
    TR(0x0115b); if (ZF) goto L01165; /* 0000:115b je 0x1165 */
L0115d:
    TR(0x0115d); PUSH(0x1160); goto L01353; /* 0000:115d call 0x1353 */
L01160:
    TR(0x01160); SI++; /* 0000:1160 inc si */
    TR(0x01161); DL++; /* 0000:1161 inc dl */
    TR(0x01163); goto L01157; /* 0000:1163 jmp 0x1157 */
L01165:
    TR(0x01165); CX = POP(); /* 0000:1165 pop cx */
    TR(0x01166); SI++; /* 0000:1166 inc si */
    TR(0x01167); { uint8_t a_ = DH, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:1167 inc dh */
    TR(0x01169); if (--CX) goto L01154; /* 0000:1169 loop 0x1154 */
L0116b:
    TR(0x0116b); SI = POP(); /* 0000:116b pop si */
    TR(0x0116c); DX = POP(); /* 0000:116c pop dx */
    TR(0x0116d); CX = POP(); /* 0000:116d pop cx */
    TR(0x0116e); BX = POP(); /* 0000:116e pop bx */
    TR(0x0116f); AX = POP(); /* 0000:116f pop ax */
    TR(0x01170); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1170 ret  */

/* ---- f_0000_1171 */
L01171:
    TR(0x01171); PUSH(DX); /* 0000:1171 push dx */
L01172:
    TR(0x01172); AL = RB(DS_, SI); /* 0000:1172 mov al, byte ptr [si] */
    TR(0x01174); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:1174 cmp al, 0 */
    TR(0x01176); if (ZF) goto L01180; /* 0000:1176 je 0x1180 */
L01178:
    TR(0x01178); PUSH(0x117b); goto L01353; /* 0000:1178 call 0x1353 */
L0117b:
    TR(0x0117b); SI++; /* 0000:117b inc si */
    TR(0x0117c); DL++; /* 0000:117c inc dl */
    TR(0x0117e); goto L01172; /* 0000:117e jmp 0x1172 */
L01180:
    TR(0x01180); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:1180 inc si */
    TR(0x01181); DX = POP(); /* 0000:1181 pop dx */
    TR(0x01182); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1182 ret  */

/* ---- f_0000_1183 */
L01183:
    TR(0x01183); PUSH(DX); /* 0000:1183 push dx */
    TR(0x01184); PUSH(AX); /* 0000:1184 push ax */
    TR(0x01185); DX = 0x3d9; /* 0000:1185 mov dx, 0x3d9 */
    TR(0x01188); AL = RB(CS_, 0x12); /* 0000:1188 mov al, byte ptr cs:[0x12] */
    TR(0x0118c); io_out(DX, AL); /* 0000:118c out dx, al */
    TR(0x0118d); AX = POP(); /* 0000:118d pop ax */
    TR(0x0118e); DX = POP(); /* 0000:118e pop dx */
    TR(0x0118f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:118f ret  */

/* ---- f_0000_1190 */
L01190:
    TR(0x01190); PUSH(AX); /* 0000:1190 push ax */
    TR(0x01191); { uint8_t a_ = AL, b_ = 0x41; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = (r_ > 0xff); } /* 0000:1191 add al, 0x41 */
    TR(0x01193); WB(DS_, 0x1058, AL); /* 0000:1193 mov byte ptr [0x1058], al */
    TR(0x01196); WB(DS_, 0x1067, AL); /* 0000:1196 mov byte ptr [0x1067], al */
    TR(0x01199); AX = POP(); /* 0000:1199 pop ax */
    TR(0x0119a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:119a ret  */

/* ---- f_0000_119b */
L0119b:
    TR(0x0119b); PUSH(AX); /* 0000:119b push ax */
    TR(0x0119c); PUSH(BX); /* 0000:119c push bx */
    TR(0x0119d); PUSH(CX); /* 0000:119d push cx */
    TR(0x0119e); PUSH(DX); /* 0000:119e push dx */
    TR(0x0119f); PUSH(DS_); /* 0000:119f push ds */
    TR(0x011a0); PUSH(ES_); /* 0000:11a0 push es */
    TR(0x011a1); AX = SEG(0x1767); /* 0000:11a1 mov ax, 0x1767 */
    TR(0x011a4); ES_ = AX; /* 0000:11a4 mov es, ax */
    TR(0x011a6); SI = 0x1058; /* 0000:11a6 mov si, 0x1058 */
    TR(0x011a9); DI = 0xfd4; /* 0000:11a9 mov di, 0xfd4 */
    TR(0x011ac); CX = 0xe; /* 0000:11ac mov cx, 0xe */
    TR(0x011af); REP_MOVSB(DS_); /* 0000:11af rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x011b1); WW(DS_, 0x11dd, 0x104); /* 0000:11b1 mov word ptr [0x11dd], 0x104 */
    TR(0x011b7); WW(DS_, 0x11df, 0x1074); /* 0000:11b7 mov word ptr [0x11df], 0x1074 */
    TR(0x011bd); AL = 0x1; /* 0000:11bd mov al, 1 */
    TR(0x011bf); PUSH(0x11c2); goto L0124e; /* 0000:11bf call 0x124e */
L011c2:
    TR(0x011c2); ES_ = POP(); /* 0000:11c2 pop es */
    TR(0x011c3); DS_ = POP(); /* 0000:11c3 pop ds */
    TR(0x011c4); DX = POP(); /* 0000:11c4 pop dx */
    TR(0x011c5); CX = POP(); /* 0000:11c5 pop cx */
    TR(0x011c6); BX = POP(); /* 0000:11c6 pop bx */
    TR(0x011c7); AX = POP(); /* 0000:11c7 pop ax */
    TR(0x011c8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:11c8 ret  */

/* ---- f_0000_11c9 */
L011c9:
    TR(0x011c9); PUSH(AX); /* 0000:11c9 push ax */
    TR(0x011ca); PUSH(BX); /* 0000:11ca push bx */
    TR(0x011cb); PUSH(CX); /* 0000:11cb push cx */
    TR(0x011cc); PUSH(DX); /* 0000:11cc push dx */
    TR(0x011cd); PUSH(DS_); /* 0000:11cd push ds */
    TR(0x011ce); PUSH(ES_); /* 0000:11ce push es */
    TR(0x011cf); AX = SEG(0x1767); /* 0000:11cf mov ax, 0x1767 */
    TR(0x011d2); ES_ = AX; /* 0000:11d2 mov es, ax */
L011d4:
    TR(0x011d4); SI = 0x1058; /* 0000:11d4 mov si, 0x1058 */
    TR(0x011d7); DI = 0xf54; /* 0000:11d7 mov di, 0xf54 */
    TR(0x011da); CX = 0xe; /* 0000:11da mov cx, 0xe */
    TR(0x011dd); REP_MOVSB(DS_); /* 0000:11dd rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x011df); WW(DS_, 0x11dd, 0x104); /* 0000:11df mov word ptr [0x11dd], 0x104 */
    TR(0x011e5); AL = 0x0; /* 0000:11e5 mov al, 0 */
    TR(0x011e7); DX = 0xf54; /* 0000:11e7 mov dx, 0xf54 */
    TR(0x011ea); PUSH(0x11ed); goto L01ff8; /* 0000:11ea call 0x1ff8 */
L011ed:
    TR(0x011ed); if (!CF) goto L011f4; /* 0000:11ed jae 0x11f4 */
    TR(0x011ef); PUSH(0x11f2); goto L012a0; /* 0000:11ef call 0x12a0 */
L011f2:
    TR(0x011f2); goto L011d4; /* 0000:11f2 jmp 0x11d4 */
L011f4:
    TR(0x011f4); WW(DS_, 0x1054, AX); /* 0000:11f4 mov word ptr [0x1054], ax */
    TR(0x011f7); BX = RW(DS_, 0x1054); /* 0000:11f7 mov bx, word ptr [0x1054] */
    TR(0x011fb); AX = 0xf54; /* 0000:11fb mov ax, 0xf54 */
    TR(0x011fe); CX = 0x104; /* 0000:11fe mov cx, 0x104 */
    TR(0x01201); DX = 0x1074; /* 0000:1201 mov dx, 0x1074 */
    TR(0x01204); PUSH(0x1207); goto L0201b; /* 0000:1204 call 0x201b */
L01207:
    TR(0x01207); if (!CF) goto L0120c; /* 0000:1207 jae 0x120c */
    TR(0x01209); PUSH(0x120c); goto L02086; /* 0000:1209 call 0x2086 */
L0120c:
    TR(0x0120c); BX = RW(DS_, 0x1054); /* 0000:120c mov bx, word ptr [0x1054] */
    TR(0x01210); DX = 0xf54; /* 0000:1210 mov dx, 0xf54 */
    TR(0x01213); PUSH(0x1216); goto L02023; /* 0000:1213 call 0x2023 */
L01216:
    TR(0x01216); ES_ = POP(); /* 0000:1216 pop es */
    TR(0x01217); DS_ = POP(); /* 0000:1217 pop ds */
    TR(0x01218); DX = POP(); /* 0000:1218 pop dx */
    TR(0x01219); CX = POP(); /* 0000:1219 pop cx */
    TR(0x0121a); BX = POP(); /* 0000:121a pop bx */
    TR(0x0121b); AX = POP(); /* 0000:121b pop ax */
    TR(0x0121c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:121c ret  */

/* ---- f_0000_121d */
L0121d:
    TR(0x0121d); PUSH(AX); /* 0000:121d push ax */
    TR(0x0121e); PUSH(BX); /* 0000:121e push bx */
    TR(0x0121f); PUSH(CX); /* 0000:121f push cx */
    TR(0x01220); PUSH(DX); /* 0000:1220 push dx */
    TR(0x01221); PUSH(DS_); /* 0000:1221 push ds */
    TR(0x01222); PUSH(ES_); /* 0000:1222 push es */
    TR(0x01223); AX = SEG(0x1767); /* 0000:1223 mov ax, 0x1767 */
    TR(0x01226); ES_ = AX; /* 0000:1226 mov es, ax */
    TR(0x01228); PUSH(0x122b); goto L0127d; /* 0000:1228 call 0x127d */
L0122b:
    TR(0x0122b); SI = 0x1067; /* 0000:122b mov si, 0x1067 */
    TR(0x0122e); DI = 0xfd4; /* 0000:122e mov di, 0xfd4 */
    TR(0x01231); CX = 0xc; /* 0000:1231 mov cx, 0xc */
L01234:
    TR(0x01234); REP_MOVSB(DS_); /* 0000:1234 rep movsb byte ptr es:[di], byte ptr [si] */
L01236:
    TR(0x01236); WW(DS_, 0x11dd, 0x3d); /* 0000:1236 mov word ptr [0x11dd], 0x3d */
    TR(0x0123c); WW(DS_, 0x11df, 0x1178); /* 0000:123c mov word ptr [0x11df], 0x1178 */
    TR(0x01242); AL = 0x1; /* 0000:1242 mov al, 1 */
    TR(0x01244); PUSH(0x1247); goto L0124e; /* 0000:1244 call 0x124e */
L01247:
    TR(0x01247); ES_ = POP(); /* 0000:1247 pop es */
    TR(0x01248); DS_ = POP(); /* 0000:1248 pop ds */
    TR(0x01249); DX = POP(); /* 0000:1249 pop dx */
    TR(0x0124a); CX = POP(); /* 0000:124a pop cx */
    TR(0x0124b); BX = POP(); /* 0000:124b pop bx */
    TR(0x0124c); AX = POP(); /* 0000:124c pop ax */
    TR(0x0124d); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:124d ret  */

/* ---- f_0000_124e */
L0124e:
    TR(0x0124e); DX = 0xfd4; /* 0000:124e mov dx, 0xfd4 */
    TR(0x01251); CX = 0x0; /* 0000:1251 mov cx, 0 */
    TR(0x01254); PUSH(0x1257); goto L02004; /* 0000:1254 call 0x2004 */
L01257:
    TR(0x01257); if (!CF) goto L0125c; /* 0000:1257 jae 0x125c */
    TR(0x01259); PUSH(0x125c); goto L012a0; /* 0000:1259 call 0x12a0 */
L0125c:
    TR(0x0125c); WW(DS_, 0x1056, AX); /* 0000:125c mov word ptr [0x1056], ax */
    TR(0x0125f); AX = 0xfd4; /* 0000:125f mov ax, 0xfd4 */
    TR(0x01262); DX = RW(DS_, 0x11df); /* 0000:1262 mov dx, word ptr [0x11df] */
    TR(0x01266); BX = RW(DS_, 0x1056); /* 0000:1266 mov bx, word ptr [0x1056] */
    TR(0x0126a); CX = RW(DS_, 0x11dd); /* 0000:126a mov cx, word ptr [0x11dd] */
    TR(0x0126e); PUSH(0x1271); goto L02013; /* 0000:126e call 0x2013 */
L01271:
    TR(0x01271); if (!CF) goto L01276; /* 0000:1271 jae 0x1276 */
    TR(0x01273); PUSH(0x1276); goto L012a0; /* 0000:1273 call 0x12a0 */
L01276:
    TR(0x01276); DX = 0xfd4; /* 0000:1276 mov dx, 0xfd4 */
    TR(0x01279); PUSH(0x127c); goto L02023; /* 0000:1279 call 0x2023 */
L0127c:
    TR(0x0127c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:127c ret  */

/* ---- f_0000_127d */
L0127d:
    TR(0x0127d); PUSH(AX); /* 0000:127d push ax */
    TR(0x0127e); PUSH(BX); /* 0000:127e push bx */
    TR(0x0127f); PUSH(CX); /* 0000:127f push cx */
    TR(0x01280); PUSH(DX); /* 0000:1280 push dx */
    TR(0x01281); PUSH(SI); /* 0000:1281 push si */
    TR(0x01282); PUSH(DI); /* 0000:1282 push di */
    TR(0x01283); AX = SEG(0x1767); /* 0000:1283 mov ax, 0x1767 */
    TR(0x01286); ES_ = AX; /* 0000:1286 mov es, ax */
    TR(0x01288); DI = 0x118a; /* 0000:1288 mov di, 0x118a */
    TR(0x0128b); BX = 0x11c5; /* 0000:128b mov bx, 0x11c5 */
    TR(0x0128e); CX = 0x20; /* 0000:128e mov cx, 0x20 */
L01291:
    TR(0x01291); AL = RB(DS_, DI); /* 0000:1291 mov al, byte ptr [di] */
    TR(0x01293); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:1293 xlatb  */
    TR(0x01294); WB(DS_, DI, AL); /* 0000:1294 mov byte ptr [di], al */
    TR(0x01296); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:1296 inc di */
    TR(0x01297); if (--CX) goto L01291; /* 0000:1297 loop 0x1291 */
L01299:
    TR(0x01299); DI = POP(); /* 0000:1299 pop di */
    TR(0x0129a); SI = POP(); /* 0000:129a pop si */
    TR(0x0129b); DX = POP(); /* 0000:129b pop dx */
    TR(0x0129c); CX = POP(); /* 0000:129c pop cx */
    TR(0x0129d); BX = POP(); /* 0000:129d pop bx */
    TR(0x0129e); AX = POP(); /* 0000:129e pop ax */
    TR(0x0129f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:129f ret  */

/* ---- f_0000_12a0 */
L012a0:
    TR(0x012a0); /* 0000:12a0 cmp al, 2 */
    TR(0x012a2); if (AL != 0x2) goto L012a9; /* 0000:12a2 jne 0x12a9 */
    TR(0x012a4); PUSH(0x12a7); goto L0119b; /* 0000:12a4 call 0x119b */
L012a7:
    TR(0x012a7); goto L012bb; /* 0000:12a7 jmp 0x12bb */
L012a9:
    TR(0x012a9); PUSH(AX); /* 0000:12a9 push ax */
    TR(0x012aa); PUSH(BX); /* 0000:12aa push bx */
    TR(0x012ab); PUSH(CX); /* 0000:12ab push cx */
    TR(0x012ac); PUSH(DX); /* 0000:12ac push dx */
    TR(0x012ad); PUSH(SI); /* 0000:12ad push si */
    TR(0x012ae); PUSH(DI); /* 0000:12ae push di */
    TR(0x012af); PUSH(0x12b2); goto L012cb; /* 0000:12af call 0x12cb */
L012b2:
    TR(0x012b2); DI = POP(); /* 0000:12b2 pop di */
    TR(0x012b3); SI = POP(); /* 0000:12b3 pop si */
    TR(0x012b4); DX = POP(); /* 0000:12b4 pop dx */
    TR(0x012b5); CX = POP(); /* 0000:12b5 pop cx */
    TR(0x012b6); BX = POP(); /* 0000:12b6 pop bx */
    TR(0x012b7); AX = POP(); /* 0000:12b7 pop ax */
    TR(0x012b8); PUSH(0x12bb); goto L02086; /* 0000:12b8 call 0x2086 */
L012bb:
    TR(0x012bb); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:12bb ret  */

/* ---- f_0000_12bc */
L012bc:
    TR(0x012bc); PUSH(0x12bf); goto L0212f; /* 0000:12bc call 0x212f */
L012bf:
    TR(0x012bf); AH = 0x8; /* 0000:12bf mov ah, 8 */
    TR(0x012c1); do_int(0x21); /* 0000:12c1 int 0x21 */
    TR(0x012c3); { uint8_t a_ = AL, b_ = 0x1b; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:12c3 cmp al, 0x1b */
    TR(0x012c5); if (!ZF) goto L012ca; /* 0000:12c5 jne 0x12ca */
    TR(0x012c7); PUSH(0x12ca); goto L01042; /* 0000:12c7 call 0x1042 */
L012ca:
    TR(0x012ca); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:12ca ret  */

/* ---- f_0000_12cb */
L012cb:
    TR(0x012cb); PUSH(AX); /* 0000:12cb push ax */
    TR(0x012cc); PUSH(BX); /* 0000:12cc push bx */
    TR(0x012cd); PUSH(CX); /* 0000:12cd push cx */
    TR(0x012ce); PUSH(DX); /* 0000:12ce push dx */
    TR(0x012cf); PUSH(SI); /* 0000:12cf push si */
    TR(0x012d0); PUSH(DI); /* 0000:12d0 push di */
    TR(0x012d1); PUSH(DS_); /* 0000:12d1 push ds */
    TR(0x012d2); PUSH(AX); /* 0000:12d2 push ax */
    TR(0x012d3); AH = 0x2; /* 0000:12d3 mov ah, 2 */
    TR(0x012d5); BH = 0x0; /* 0000:12d5 mov bh, 0 */
    TR(0x012d7); DX = 0xa0a; /* 0000:12d7 mov dx, 0xa0a */
    TR(0x012da); do_int(0x10); /* 0000:12da int 0x10 */
    TR(0x012dc); AX = POP(); /* 0000:12dc pop ax */
    TR(0x012dd); PUSH(AX); /* 0000:12dd push ax */
    TR(0x012de); AL = AH; /* 0000:12de mov al, ah */
    TR(0x012e0); PUSH(AX); /* 0000:12e0 push ax */
    TR(0x012e1); BX = 0x11e1; /* 0000:12e1 mov bx, 0x11e1 */
    TR(0x012e4); AL >>= 1; /* 0000:12e4 shr al, 1 */
    TR(0x012e6); AL >>= 1; /* 0000:12e6 shr al, 1 */
    TR(0x012e8); AL >>= 1; /* 0000:12e8 shr al, 1 */
    TR(0x012ea); AL >>= 1; /* 0000:12ea shr al, 1 */
    TR(0x012ec); AL &= 0xf; /* 0000:12ec and al, 0xf */
    TR(0x012ee); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:12ee xlatb  */
    TR(0x012ef); DH = 0x18; /* 0000:12ef mov dh, 0x18 */
    TR(0x012f1); DL = 0x9; /* 0000:12f1 mov dl, 9 */
    TR(0x012f3); BL = 0x3; /* 0000:12f3 mov bl, 3 */
    TR(0x012f5); PUSH(0x12f8); goto L01353; /* 0000:12f5 call 0x1353 */
L012f8:
    TR(0x012f8); AX = POP(); /* 0000:12f8 pop ax */
    TR(0x012f9); AL &= 0xf; /* 0000:12f9 and al, 0xf */
    TR(0x012fb); BX = 0x11e1; /* 0000:12fb mov bx, 0x11e1 */
    TR(0x012fe); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:12fe xlatb  */
    TR(0x012ff); DH = 0x18; /* 0000:12ff mov dh, 0x18 */
    TR(0x01301); DL = 0xa; /* 0000:1301 mov dl, 0xa */
    TR(0x01303); BL = 0x3; /* 0000:1303 mov bl, 3 */
    TR(0x01305); PUSH(0x1308); goto L01353; /* 0000:1305 call 0x1353 */
L01308:
    TR(0x01308); AX = POP(); /* 0000:1308 pop ax */
    TR(0x01309); PUSH(AX); /* 0000:1309 push ax */
    TR(0x0130a); BX = 0x11e1; /* 0000:130a mov bx, 0x11e1 */
    TR(0x0130d); AL >>= 1; /* 0000:130d shr al, 1 */
    TR(0x0130f); AL >>= 1; /* 0000:130f shr al, 1 */
    TR(0x01311); AL >>= 1; /* 0000:1311 shr al, 1 */
    TR(0x01313); AL >>= 1; /* 0000:1313 shr al, 1 */
    TR(0x01315); AL &= 0xf; /* 0000:1315 and al, 0xf */
    TR(0x01317); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:1317 xlatb  */
    TR(0x01318); DH = 0x18; /* 0000:1318 mov dh, 0x18 */
    TR(0x0131a); DL = 0xb; /* 0000:131a mov dl, 0xb */
    TR(0x0131c); BL = 0x3; /* 0000:131c mov bl, 3 */
    TR(0x0131e); PUSH(0x1321); goto L01353; /* 0000:131e call 0x1353 */
L01321:
    TR(0x01321); AX = POP(); /* 0000:1321 pop ax */
    TR(0x01322); AL &= 0xf; /* 0000:1322 and al, 0xf */
    TR(0x01324); BX = 0x11e1; /* 0000:1324 mov bx, 0x11e1 */
    TR(0x01327); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:1327 xlatb  */
    TR(0x01328); DH = 0x18; /* 0000:1328 mov dh, 0x18 */
    TR(0x0132a); DL = 0xc; /* 0000:132a mov dl, 0xc */
    TR(0x0132c); BL = 0x3; /* 0000:132c mov bl, 3 */
    TR(0x0132e); PUSH(0x1331); goto L01353; /* 0000:132e call 0x1353 */
L01331:
    TR(0x01331); PUSH(0x1334); goto L012bc; /* 0000:1331 call 0x12bc */
L01334:
    TR(0x01334); DS_ = POP(); /* 0000:1334 pop ds */
    TR(0x01335); DI = POP(); /* 0000:1335 pop di */
    TR(0x01336); SI = POP(); /* 0000:1336 pop si */
    TR(0x01337); DX = POP(); /* 0000:1337 pop dx */
    TR(0x01338); CX = POP(); /* 0000:1338 pop cx */
    TR(0x01339); BX = POP(); /* 0000:1339 pop bx */
    TR(0x0133a); AX = POP(); /* 0000:133a pop ax */
    TR(0x0133b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:133b ret  */

/* ---- f_0000_133c */
L0133c:
    TR(0x0133c); PUSH(AX); /* 0000:133c push ax */
    TR(0x0133d); PUSH(BX); /* 0000:133d push bx */
    TR(0x0133e); PUSH(DX); /* 0000:133e push dx */
    TR(0x0133f); PUSH(SI); /* 0000:133f push si */
L01340:
    TR(0x01340); AL = RB(DS_, SI); /* 0000:1340 mov al, byte ptr [si] */
    TR(0x01342); { uint8_t a_ = AL, b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:1342 cmp al, 0 */
    TR(0x01344); if (ZF) goto L0134e; /* 0000:1344 je 0x134e */
L01346:
    TR(0x01346); PUSH(0x1349); goto L01353; /* 0000:1346 call 0x1353 */
L01349:
    TR(0x01349); SI++; /* 0000:1349 inc si */
    TR(0x0134a); DL++; /* 0000:134a inc dl */
    TR(0x0134c); goto L01340; /* 0000:134c jmp 0x1340 */
L0134e:
    TR(0x0134e); SI = POP(); /* 0000:134e pop si */
    TR(0x0134f); DX = POP(); /* 0000:134f pop dx */
    TR(0x01350); BX = POP(); /* 0000:1350 pop bx */
    TR(0x01351); AX = POP(); /* 0000:1351 pop ax */
    TR(0x01352); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1352 ret  */

/* ---- f_0000_1353 */
L01353:
    TR(0x01353); PUSH(BX); /* 0000:1353 push bx */
    TR(0x01354); PUSH(BX); /* 0000:1354 push bx */
    TR(0x01355); PUSH(AX); /* 0000:1355 push ax */
    TR(0x01356); BH = 0; /* 0000:1356 sub bh, bh */
    TR(0x01358); AH = 0x2; /* 0000:1358 mov ah, 2 */
    TR(0x0135a); do_int(0x10); /* 0000:135a int 0x10 */
L0135c:
    TR(0x0135c); AX = POP(); /* 0000:135c pop ax */
    TR(0x0135d); BX = POP(); /* 0000:135d pop bx */
    TR(0x0135e); BH = 0; CF = 0; ZF = 1; /* 0000:135e sub bh, bh */
    TR(0x01360); AH = 0x9; /* 0000:1360 mov ah, 9 */
    TR(0x01362); CX = 0x1; /* 0000:1362 mov cx, 1 */
    TR(0x01365); do_int(0x10); /* 0000:1365 int 0x10 */
L01367:
    TR(0x01367); BX = POP(); /* 0000:1367 pop bx */
    TR(0x01368); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1368 ret  */

/* ---- f_0000_165e */
L0165e:
    TR(0x0165e); PUSH(DS_); /* 0000:165e push ds */
    TR(0x0165f); AX = 0x1900; /* 0000:165f mov ax, 0x1900 */
    TR(0x01662); do_int(0x21); /* 0000:1662 int 0x21 */
L01664:
    TR(0x01664); AH = 0; /* 0000:1664 sub ah, ah */
    TR(0x01666); WW(CS_, 0x1601, AX); /* 0000:1666 mov word ptr cs:[0x1601], ax */
    TR(0x0166a); AL &= 0x1; /* 0000:166a and al, 1 */
    TR(0x0166c); WW(CS_, 0x1603, AX); /* 0000:166c mov word ptr cs:[0x1603], ax */
    TR(0x01670); { uint16_t a_ = RW(CS_, 0x1601), b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:1670 cmp word ptr cs:[0x1601], 1 */
    TR(0x01676); /* 0000:1676 nop  */
    TR(0x01677); /* 0000:1677 nop  */
    TR(0x01678); DS_ = POP(); /* 0000:1678 pop ds */
    TR(0x01679); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1679 ret  */

/* ---- f_0000_16ab */
L016ab:
    TR(0x016ab); PUSH(AX); /* 0000:16ab push ax */
    TR(0x016ac); PUSH(BX); /* 0000:16ac push bx */
    TR(0x016ad); PUSH(CX); /* 0000:16ad push cx */
    TR(0x016ae); PUSH(DX); /* 0000:16ae push dx */
    TR(0x016af); PUSH(SI); /* 0000:16af push si */
    TR(0x016b0); PUSH(DI); /* 0000:16b0 push di */
    TR(0x016b1); PUSH(ES_); /* 0000:16b1 push es */
    TR(0x016b2); DX = 0xb800; /* 0000:16b2 mov dx, 0xb800 */
    TR(0x016b5); do_int(0x11); /* 0000:16b5 int 0x11 */
L016b7:
    TR(0x016b7); AX &= 0x30; /* 0000:16b7 and ax, 0x30 */
    TR(0x016ba); /* 0000:16ba cmp ax, 0x30 */
    TR(0x016bd); if (AX != 0x30) goto L016c2; /* 0000:16bd jne 0x16c2 */
    TR(0x016bf); DX = 0xb000; /* 0000:16bf mov dx, 0xb000 */
L016c2:
    TR(0x016c2); ES_ = DX; /* 0000:16c2 mov es, dx */
    TR(0x016c4); AH = 0xf; /* 0000:16c4 mov ah, 0xf */
    TR(0x016c6); do_int(0x10); /* 0000:16c6 int 0x10 */
L016c8:
    TR(0x016c8); AL &= 0x7; /* 0000:16c8 and al, 7 */
    TR(0x016ca); /* 0000:16ca cmp al, 7 */
    TR(0x016cc); if (AL == 0x7) goto L016d2; /* 0000:16cc je 0x16d2 */
L016ce:
    TR(0x016ce); { uint8_t a_ = AL, b_ = 0x4; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:16ce test al, 4 */
    TR(0x016d0); if (!ZF) goto L016eb; /* 0000:16d0 jne 0x16eb */
L016d2:
    TR(0x016d2); BL = 0x19; /* 0000:16d2 mov bl, 0x19 */
    TR(0x016d4); AL = AH; /* 0000:16d4 mov al, ah */
    TR(0x016d6); AH = 0; CF = 0; /* 0000:16d6 xor ah, ah */
    TR(0x016d8); SI = AX; /* 0000:16d8 mov si, ax */
    TR(0x016da); AX = 0x720; /* 0000:16da mov ax, 0x720 */
    TR(0x016dd); DI = 0x0; /* 0000:16dd mov di, 0 */
L016e0:
    TR(0x016e0); CX = SI; /* 0000:16e0 mov cx, si */
    TR(0x016e2); while (CX) { STOSW(); CX--; } /* 0000:16e2 rep stosw word ptr es:[di], ax */
    TR(0x016e4); { uint8_t a_ = BL, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:16e4 dec bl */
    TR(0x016e6); if (!ZF) goto L016e0; /* 0000:16e6 jne 0x16e0 */
    TR(0x016e8); goto L016f5; /* 0000:16e8 jmp 0x16f5 */
L016eb:
    TR(0x016eb); VH(0x016eb); CX = 0x2000; /* 0000:16eb mov cx, 0x2000 */
    TR(0x016ee); AX = 0x0; /* 0000:16ee mov ax, 0 */
    TR(0x016f1); DI = AX; /* 0000:16f1 mov di, ax */
L016f3:
    TR(0x016f3); while (CX) { STOSW(); CX--; } /* 0000:16f3 rep stosw word ptr es:[di], ax */
L016f5:
    TR(0x016f5); ES_ = POP(); /* 0000:16f5 pop es */
    TR(0x016f6); DI = POP(); /* 0000:16f6 pop di */
    TR(0x016f7); SI = POP(); /* 0000:16f7 pop si */
    TR(0x016f8); DX = POP(); /* 0000:16f8 pop dx */
    TR(0x016f9); CX = POP(); /* 0000:16f9 pop cx */
    TR(0x016fa); BX = POP(); /* 0000:16fa pop bx */
    TR(0x016fb); AX = POP(); /* 0000:16fb pop ax */
    TR(0x016fc); VH(0x016fc); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:16fc ret  */

/* ---- f_0000_1708 */
L01708:
    TR(0x01708); AL = io_in(0x61); /* 0000:1708 in al, 0x61 */
    TR(0x0170a); { uint8_t a_ = AL, b_ = 0x3; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:170a or al, 3 */
    TR(0x0170c); io_out(0x61, AL); /* 0000:170c out 0x61, al */
    TR(0x0170e); AL = 0xb6; /* 0000:170e mov al, 0xb6 */
    TR(0x01710); io_out(0x43, AL); /* 0000:1710 out 0x43, al */
    TR(0x01712); AX = BX; /* 0000:1712 mov ax, bx */
    TR(0x01714); io_out(0x42, AL); /* 0000:1714 out 0x42, al */
    TR(0x01716); AL = AH; /* 0000:1716 mov al, ah */
    TR(0x01718); io_out(0x42, AL); /* 0000:1718 out 0x42, al */
    TR(0x0171a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:171a ret  */

/* ---- f_0000_1723 */
L01723:
    TR(0x01723); AL = io_in(0x61); /* 0000:1723 in al, 0x61 */
    TR(0x01725); { uint8_t a_ = AL, b_ = 0xfc; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:1725 and al, 0xfc */
    TR(0x01727); io_out(0x61, AL); /* 0000:1727 out 0x61, al */
    TR(0x01729); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1729 ret  */

/* ---- f_0000_172a */
L0172a:
    TR(0x0172a); PUSH(BP); /* 0000:172a push bp */
    TR(0x0172b); BP = SP; /* 0000:172b mov bp, sp */
    TR(0x0172d); BX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:172d mov bx, word ptr [bp + 6] */
    TR(0x01730); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:1730 mov cx, word ptr [bp + 8] */
    TR(0x01733); DX = RW(SS_, (uint16_t)(BP + 0xa)); /* 0000:1733 mov dx, word ptr [bp + 0xa] */
    TR(0x01736); /* 0000:1736 cmp bx, 0x66 */
    TR(0x01739); if (BX < 0x66) goto L01740; /* 0000:1739 jb 0x1740 */
    TR(0x0173b); PUSH(0x173e); goto L0177f; /* 0000:173b call 0x177f */
L0173e:
    TR(0x0173e); goto L01743; /* 0000:173e jmp 0x1743 */
L01740:
    TR(0x01740); PUSH(0x1743); goto L01750; /* 0000:1740 call 0x1750 */
L01743:
    TR(0x01743); BP = POP(); /* 0000:1743 pop bp */
    TR(0x01744); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1744 ret  */

/* ---- f_0000_1745 */
L01745:
    TR(0x01745); PUSH(BP); /* 0000:1745 push bp */
    TR(0x01746); BP = SP; /* 0000:1746 mov bp, sp */
    TR(0x01748); CX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:1748 mov cx, word ptr [bp + 4] */
    TR(0x0174b); PUSH(0x174e); goto L0177f; /* 0000:174b call 0x177f */
L0174e:
    TR(0x0174e); BP = POP(); /* 0000:174e pop bp */
    TR(0x0174f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:174f ret  */

/* ---- f_0000_1750 */
L01750:
    TR(0x01750); BX <<= 1; /* 0000:1750 shl bx, 1 */
    TR(0x01752); BX = RW(DS_, (uint16_t)(BX + 0x11f4)); /* 0000:1752 mov bx, word ptr [bx + 0x11f4] */
    TR(0x01756); /* 0000:1756 cmp dx, cx */
    TR(0x01758); if (DX <= CX) goto L0175c; /* 0000:1758 jbe 0x175c */
    TR(0x0175a); DX = CX; /* 0000:175a mov dx, cx */
L0175c:
    TR(0x0175c); WW(DS_, 0x11f2, DX); /* 0000:175c mov word ptr [0x11f2], dx */
    TR(0x01760); PUSH(0x1763); goto L01708; /* 0000:1760 call 0x1708 */
L01763:
    TR(0x01763); DX = 0x3da; /* 0000:1763 mov dx, 0x3da */
L01766:
    TR(0x01766); AL = io_in(DX); /* 0000:1766 in al, dx */
    TR(0x01767); AL &= 0x8; /* 0000:1767 and al, 8 */
    TR(0x01769); if ((uint8_t)AL != 0) goto L01766; /* 0000:1769 jne 0x1766 */
L0176b:
    TR(0x0176b); AL = io_in(DX); /* 0000:176b in al, dx */
    TR(0x0176c); AL &= 0x8; /* 0000:176c and al, 8 */
    TR(0x0176e); if ((uint8_t)AL == 0) goto L0176b; /* 0000:176e je 0x176b */
L01770:
    TR(0x01770); { uint16_t a_ = RW(DS_, 0x11f2), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x11f2, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:1770 dec word ptr [0x11f2] */
    TR(0x01774); if (!ZF) goto L01779; /* 0000:1774 jne 0x1779 */
L01776:
    TR(0x01776); PUSH(0x1779); goto L01723; /* 0000:1776 call 0x1723 */
L01779:
    TR(0x01779); if (--CX) goto L01766; /* 0000:1779 loop 0x1766 */
L0177b:
    TR(0x0177b); PUSH(0x177e); goto L01723; /* 0000:177b call 0x1723 */
L0177e:
    TR(0x0177e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:177e ret  */

/* ---- f_0000_177f */
L0177f:
    TR(0x0177f); DX = 0x3da; /* 0000:177f mov dx, 0x3da */
L01782:
    TR(0x01782); AL = io_in(DX); /* 0000:1782 in al, dx */
    TR(0x01783); AL &= 0x8; /* 0000:1783 and al, 8 */
    TR(0x01785); if ((uint8_t)AL != 0) goto L01782; /* 0000:1785 jne 0x1782 */
L01787:
    TR(0x01787); AL = io_in(DX); /* 0000:1787 in al, dx */
    TR(0x01788); { uint8_t a_ = AL, b_ = 0x8; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:1788 and al, 8 */
    TR(0x0178a); if (ZF) goto L01787; /* 0000:178a je 0x1787 */
L0178c:
    TR(0x0178c); if (--CX) goto L01782; /* 0000:178c loop 0x1782 */
L0178e:
    TR(0x0178e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:178e ret  */

/* ---- f_0000_1797 */
L01797:
    TR(0x01797); AH = 0x1; /* 0000:1797 mov ah, 1 */
    TR(0x01799); do_int(0x16); /* 0000:1799 int 0x16 */
L0179b:
    TR(0x0179b); if (!ZF) goto L017a1; /* 0000:179b jne 0x17a1 */
L0179d:
    TR(0x0179d); AX = 0x0; /* 0000:179d mov ax, 0 */
    TR(0x017a0); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:17a0 ret  */
L017a1:
    TR(0x017a1); AX = 0x1; /* 0000:17a1 mov ax, 1 */
    TR(0x017a4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:17a4 ret  */

/* ---- f_0000_17a5 */
L017a5:
    TR(0x017a5); AH = 0x0; /* 0000:17a5 mov ah, 0 */
    TR(0x017a7); do_int(0x16); /* 0000:17a7 int 0x16 */
    TR(0x017a9); AH = 0; CF = 0; ZF = 1; /* 0000:17a9 xor ah, ah */
    TR(0x017ab); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:17ab ret  */

/* ---- f_0000_17b1 */
L017b1:
    TR(0x017b1); PUSH(BP); /* 0000:17b1 push bp */
    TR(0x017b2); BP = SP; /* 0000:17b2 mov bp, sp */
    TR(0x017b4); AX = 0; /* 0000:17b4 xor ax, ax */
    TR(0x017b6); PUSH(0x17b9); goto L0262c; /* 0000:17b6 call 0x262c */
L017b9:
    TR(0x017b9); PUSH(0x17bc); goto L0008c; /* 0000:17b9 call 0x8c */
L017bc:
    TR(0x017bc); SP = BP; /* 0000:17bc mov sp, bp */
    TR(0x017be); BP = POP(); /* 0000:17be pop bp */
    TR(0x017bf); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:17bf ret  */

/* ---- f_0000_17c0 */
L017c0:
    TR(0x017c0); PUSH(BP); /* 0000:17c0 push bp */
    TR(0x017c1); BP = SP; /* 0000:17c1 mov bp, sp */
    TR(0x017c3); AX = 0x12; /* 0000:17c3 mov ax, 0x12 */
    TR(0x017c6); PUSH(0x17c9); goto L0262c; /* 0000:17c6 call 0x262c */
L017c9:
    TR(0x017c9); PUSH(SI); /* 0000:17c9 push si */
    TR(0x017ca); PUSH(0x17cd); goto L01797; /* 0000:17ca call 0x1797 */
L017cd:
    TR(0x017cd); AX |= AX; /* 0000:17cd or ax, ax */
    TR(0x017cf); if ((uint16_t)AX == 0) goto L017d4; /* 0000:17cf je 0x17d4 */
    TR(0x017d1); PUSH(0x17d4); goto L017a5; /* 0000:17d1 call 0x17a5 */
L017d4:
    TR(0x017d4); AX = 0x8000; /* 0000:17d4 mov ax, 0x8000 */
    TR(0x017d7); PUSH(AX); /* 0000:17d7 push ax */
    TR(0x017d8); AX = 0x12c0; /* 0000:17d8 mov ax, 0x12c0 */
    TR(0x017db); PUSH(AX); /* 0000:17db push ax */
    TR(0x017dc); PUSH(0x17df); goto L02700; /* 0000:17dc call 0x2700 */
L017df:
    TR(0x017df); SP += 0x4; /* 0000:17df add sp, 4 */
    TR(0x017e2); WW(SS_, (uint16_t)(BP + 0xfff4), AX); /* 0000:17e2 mov word ptr [bp - 0xc], ax */
    TR(0x017e5); { uint16_t a_ = AX, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:17e5 cmp ax, 0xffff */
    TR(0x017e8); if (!ZF) goto L017ed; /* 0000:17e8 jne 0x17ed */
    TR(0x017ea); goto L01c51; /* 0000:17ea jmp 0x1c51 */
L017ed:
    TR(0x017ed); AX = 0x2; /* 0000:17ed mov ax, 2 */
    TR(0x017f0); PUSH(AX); /* 0000:17f0 push ax */
    TR(0x017f1); AX = 0x4a52; /* 0000:17f1 mov ax, 0x4a52 */
    TR(0x017f4); PUSH(AX); /* 0000:17f4 push ax */
    TR(0x017f5); PUSH(RW(SS_, (uint16_t)(BP + 0xfff4))); /* 0000:17f5 push word ptr [bp - 0xc] */
    TR(0x017f8); PUSH(0x17fb); goto L028b9; /* 0000:17f8 call 0x28b9 */
L017fb:
    TR(0x017fb); SP += 0x6; /* 0000:17fb add sp, 6 */
    TR(0x017fe); /* 0000:17fe cmp word ptr [0x4a52], 0 */
    TR(0x01803); if (RW(DS_, 0x4a52) == 0x0) goto L01836; /* 0000:1803 je 0x1836 */
L01805:
    TR(0x01805); PUSH(RW(DS_, 0x4a52)); /* 0000:1805 push word ptr [0x4a52] */
    TR(0x01809); AX = 0x4a58; /* 0000:1809 mov ax, 0x4a58 */
    TR(0x0180c); PUSH(AX); /* 0000:180c push ax */
    TR(0x0180d); PUSH(RW(SS_, (uint16_t)(BP + 0xfff4))); /* 0000:180d push word ptr [bp - 0xc] */
    TR(0x01810); PUSH(0x1813); goto L028b9; /* 0000:1810 call 0x28b9 */
L01813:
    TR(0x01813); SP += 0x6; /* 0000:1813 add sp, 6 */
    TR(0x01816); WW(SS_, (uint16_t)(BP + 0xfff0), 0x0); /* 0000:1816 mov word ptr [bp - 0x10], 0 */
    TR(0x0181b); goto L0182e; /* 0000:181b jmp 0x182e */
L0181d:
    TR(0x0181d); BX = RW(SS_, (uint16_t)(BP + 0xfff0)); /* 0000:181d mov bx, word ptr [bp - 0x10] */
    TR(0x01820); AL = RB(DS_, (uint16_t)(BX + 0x4a58)); /* 0000:1820 mov al, byte ptr [bx + 0x4a58] */
    TR(0x01824); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:1824 cwde  */
    TR(0x01825); BX <<= 1; /* 0000:1825 shl bx, 1 */
    TR(0x01827); WW(DS_, (uint16_t)(BX + 0x27f4), AX); /* 0000:1827 mov word ptr [bx + 0x27f4], ax */
    TR(0x0182b); WW(SS_, (uint16_t)(BP + 0xfff0), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff0)) + 1)); /* 0000:182b inc word ptr [bp - 0x10] */
L0182e:
    TR(0x0182e); AX = RW(DS_, 0x4a52); /* 0000:182e mov ax, word ptr [0x4a52] */
    TR(0x01831); /* 0000:1831 cmp word ptr [bp - 0x10], ax */
    TR(0x01834); if ((int16_t)RW(SS_, (uint16_t)(BP + 0xfff0)) < (int16_t)AX) goto L0181d; /* 0000:1834 jl 0x181d */
L01836:
    TR(0x01836); AX = 0x2; /* 0000:1836 mov ax, 2 */
    TR(0x01839); PUSH(AX); /* 0000:1839 push ax */
    TR(0x0183a); AX = (uint16_t)(BP + 0xfffe); /* 0000:183a lea ax, [bp - 2] */
    TR(0x0183d); PUSH(AX); /* 0000:183d push ax */
    TR(0x0183e); PUSH(RW(SS_, (uint16_t)(BP + 0xfff4))); /* 0000:183e push word ptr [bp - 0xc] */
    TR(0x01841); PUSH(0x1844); goto L028b9; /* 0000:1841 call 0x28b9 */
L01844:
    TR(0x01844); SP += 0x6; /* 0000:1844 add sp, 6 */
    TR(0x01847); /* 0000:1847 cmp word ptr [bp - 2], 0x1f40 */
    TR(0x0184c); if ((int16_t)RW(SS_, (uint16_t)(BP + 0xfffe)) <= (int16_t)0x1f40) goto L01853; /* 0000:184c jle 0x1853 */
    TR(0x0184e); WW(SS_, (uint16_t)(BP + 0xfffe), 0x1f40); /* 0000:184e mov word ptr [bp - 2], 0x1f40 */
L01853:
    TR(0x01853); PUSH(RW(SS_, (uint16_t)(BP + 0xfffe))); /* 0000:1853 push word ptr [bp - 2] */
    TR(0x01856); AX = 0x2b10; /* 0000:1856 mov ax, 0x2b10 */
    TR(0x01859); PUSH(AX); /* 0000:1859 push ax */
    TR(0x0185a); PUSH(RW(SS_, (uint16_t)(BP + 0xfff4))); /* 0000:185a push word ptr [bp - 0xc] */
    TR(0x0185d); PUSH(0x1860); goto L028b9; /* 0000:185d call 0x28b9 */
L01860:
    TR(0x01860); SP += 0x6; /* 0000:1860 add sp, 6 */
    TR(0x01863); PUSH(RW(SS_, (uint16_t)(BP + 0xfff4))); /* 0000:1863 push word ptr [bp - 0xc] */
    TR(0x01866); PUSH(0x1869); goto L02642; /* 0000:1866 call 0x2642 */
L01869:
    TR(0x01869); SP += 0x2; /* 0000:1869 add sp, 2 */
    TR(0x0186c); WW(SS_, (uint16_t)(BP + 0xfff0), 0x0); /* 0000:186c mov word ptr [bp - 0x10], 0 */
L01871:
    TR(0x01871); BX = RW(SS_, (uint16_t)(BP + 0xfff0)); /* 0000:1871 mov bx, word ptr [bp - 0x10] */
    TR(0x01874); BX <<= 1; /* 0000:1874 shl bx, 1 */
    TR(0x01876); WW(DS_, (uint16_t)(BX + 0x2ae8), 0xffff); /* 0000:1876 mov word ptr [bx + 0x2ae8], 0xffff */
    TR(0x0187c); WW(SS_, (uint16_t)(BP + 0xfff0), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff0)) + 1)); /* 0000:187c inc word ptr [bp - 0x10] */
    TR(0x0187f); /* 0000:187f cmp word ptr [bp - 0x10], 0x14 */
    TR(0x01883); if ((int16_t)RW(SS_, (uint16_t)(BP + 0xfff0)) < (int16_t)0x14) goto L01871; /* 0000:1883 jl 0x1871 */
L01885:
    TR(0x01885); AX = 0; /* 0000:1885 sub ax, ax */
    TR(0x01887); WW(DS_, 0x4b60, AX); /* 0000:1887 mov word ptr [0x4b60], ax */
    TR(0x0188a); WW(SS_, (uint16_t)(BP + 0xfff6), AX); /* 0000:188a mov word ptr [bp - 0xa], ax */
    TR(0x0188d); WW(DS_, 0x2ae6, AX); /* 0000:188d mov word ptr [0x2ae6], ax */
    TR(0x01890); WW(DS_, 0x4a56, AX); /* 0000:1890 mov word ptr [0x4a56], ax */
    TR(0x01893); WW(DS_, 0x25f2, AX); /* 0000:1893 mov word ptr [0x25f2], ax */
    TR(0x01896); WW(DS_, 0x4b5c, AX); /* 0000:1896 mov word ptr [0x4b5c], ax */
    TR(0x01899); AX = 0x64; /* 0000:1899 mov ax, 0x64 */
    TR(0x0189c); WW(DS_, 0x25f0, AX); /* 0000:189c mov word ptr [0x25f0], ax */
    TR(0x0189f); WW(DS_, 0x4b5e, AX); /* 0000:189f mov word ptr [0x4b5e], ax */
    TR(0x018a2); WW(DS_, 0x4b58, AX); /* 0000:18a2 mov word ptr [0x4b58], ax */
    TR(0x018a5); WW(DS_, 0x4a54, 0x0); /* 0000:18a5 mov word ptr [0x4a54], 0 */
    TR(0x018ab); WW(SS_, (uint16_t)(BP + 0xfffa), 0x1); /* 0000:18ab mov word ptr [bp - 6], 1 */
L018b0:
    TR(0x018b0); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:18b0 mov bx, word ptr [bp - 0xa] */
    TR(0x018b3); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:18b3 inc word ptr [bp - 0xa] */
    TR(0x018b6); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:18b6 mov al, byte ptr [bx + 0x2b10] */
    TR(0x018ba); AH = 0; /* 0000:18ba sub ah, ah */
    TR(0x018bc); /* 0000:18bc cmp ax, 0x1d */
    TR(0x018bf); if (AX <= 0x1d) goto L018c4; /* 0000:18bf jbe 0x18c4 */
    TR(0x018c1); goto L01bfa; /* 0000:18c1 jmp 0x1bfa */
L018c4:
    TR(0x018c4); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:18c4 add ax, ax */
    TR(0x018c6); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:18c6 xchg bx, ax */
    TR(0x018c7); jkey = 0x00000 + RW(CS_, (uint16_t)(BX + 0x1c00)); goto dispatch; /* 0000:18c7 jmp word ptr cs:[bx + 0x1c00] */
L018cc:
    TR(0x018cc); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:18cc mov bx, word ptr [bp - 0xa] */
    TR(0x018cf); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:18cf inc word ptr [bp - 0xa] */
    TR(0x018d2); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:18d2 mov al, byte ptr [bx + 0x2b10] */
    TR(0x018d6); AH = 0; /* 0000:18d6 sub ah, ah */
    TR(0x018d8); WW(SS_, (uint16_t)(BP + 0xffee), AX); /* 0000:18d8 mov word ptr [bp - 0x12], ax */
    TR(0x018db); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:18db mov bx, word ptr [bp - 0xa] */
    TR(0x018de); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:18de inc word ptr [bp - 0xa] */
    TR(0x018e1); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:18e1 mov al, byte ptr [bx + 0x2b10] */
    TR(0x018e5); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:18e5 mov word ptr [bp - 4], ax */
    TR(0x018e8); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)RW(DS_, 0x25f0); AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:18e8 imul word ptr [0x25f0] */
    TR(0x018ec); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:18ec cdq  */
    TR(0x018ed); CX = 0x64; /* 0000:18ed mov cx, 0x64 */
    TR(0x018f0); { int16_t d_ = (int16_t)CX; int32_t n_ = (int32_t)(((uint32_t)DX << 16) | AX); int32_t q_; if (!d_) bb_fault(0x018f0, 1); q_ = n_ / d_; if (q_ > 32767 || q_ < -32768) bb_fault(0x018f0, 1); AX = (uint16_t)q_; DX = (uint16_t)(n_ % d_); } /* 0000:18f0 idiv cx */
    TR(0x018f2); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:18f2 mov word ptr [bp - 4], ax */
    TR(0x018f5); /* 0000:18f5 cmp word ptr [0x4a54], 0 */
    TR(0x018fa); if (RW(DS_, 0x4a54) == 0x0) goto L01902; /* 0000:18fa je 0x1902 */
    TR(0x018fc); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)RW(DS_, 0x4b58); AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:18fc imul word ptr [0x4b58] */
    TR(0x01900); goto L01909; /* 0000:1900 jmp 0x1909 */
L01902:
    TR(0x01902); AX = RW(SS_, (uint16_t)(BP + 0xfffc)); /* 0000:1902 mov ax, word ptr [bp - 4] */
    TR(0x01905); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)RW(DS_, 0x4b5e); AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:1905 imul word ptr [0x4b5e] */
L01909:
    TR(0x01909); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:1909 cdq  */
    TR(0x0190a); CX = 0x64; /* 0000:190a mov cx, 0x64 */
    TR(0x0190d); { int16_t d_ = (int16_t)CX; int32_t n_ = (int32_t)(((uint32_t)DX << 16) | AX); int32_t q_; if (!d_) bb_fault(0x0190d, 1); q_ = n_ / d_; if (q_ > 32767 || q_ < -32768) bb_fault(0x0190d, 1); AX = (uint16_t)q_; DX = (uint16_t)(n_ % d_); } /* 0000:190d idiv cx */
    TR(0x0190f); WW(SS_, (uint16_t)(BP + 0xfff2), AX); /* 0000:190f mov word ptr [bp - 0xe], ax */
    TR(0x01912); PUSH(AX); /* 0000:1912 push ax */
    TR(0x01913); PUSH(RW(SS_, (uint16_t)(BP + 0xfffc))); /* 0000:1913 push word ptr [bp - 4] */
    TR(0x01916); AX = RW(SS_, (uint16_t)(BP + 0xffee)); /* 0000:1916 mov ax, word ptr [bp - 0x12] */
    TR(0x01919); AX += RW(DS_, 0x2ae6); /* 0000:1919 add ax, word ptr [0x2ae6] */
    TR(0x0191d); PUSH(AX); /* 0000:191d push ax */
    TR(0x0191e); PUSH(RW(DS_, 0x25f2)); /* 0000:191e push word ptr [0x25f2] */
    TR(0x01922); PUSH(0x1925); goto L0172a; /* 0000:1922 call 0x172a */
L01925:
    TR(0x01925); { uint16_t a_ = SP, b_ = 0x8; unsigned r_ = (unsigned)a_ + b_;   SP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:1925 add sp, 8 */
    TR(0x01928); WW(DS_, 0x4a54, 0x0); /* 0000:1928 mov word ptr [0x4a54], 0 */
    TR(0x0192e); goto L01c3c; /* 0000:192e jmp 0x1c3c */
L01931:
    TR(0x01931); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:1931 mov bx, word ptr [bp - 0xa] */
    TR(0x01934); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:1934 inc word ptr [bp - 0xa] */
    TR(0x01937); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:1937 mov al, byte ptr [bx + 0x2b10] */
    TR(0x0193b); AH = 0; /* 0000:193b sub ah, ah */
    TR(0x0193d); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:193d mov word ptr [bp - 4], ax */
    TR(0x01940); { int32_t p_ = (int32_t)(int16_t)AX * (int16_t)RW(DS_, 0x25f0); AX = (uint16_t)p_; DX = (uint16_t)((uint32_t)p_ >> 16); } /* 0000:1940 imul word ptr [0x25f0] */
    TR(0x01944); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:1944 cdq  */
    TR(0x01945); CX = 0x64; /* 0000:1945 mov cx, 0x64 */
    TR(0x01948); { int16_t d_ = (int16_t)CX; int32_t n_ = (int32_t)(((uint32_t)DX << 16) | AX); int32_t q_; if (!d_) bb_fault(0x01948, 1); q_ = n_ / d_; if (q_ > 32767 || q_ < -32768) bb_fault(0x01948, 1); AX = (uint16_t)q_; DX = (uint16_t)(n_ % d_); } /* 0000:1948 idiv cx */
    TR(0x0194a); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:194a mov word ptr [bp - 4], ax */
    TR(0x0194d); PUSH(AX); /* 0000:194d push ax */
    TR(0x0194e); PUSH(0x1951); goto L01745; /* 0000:194e call 0x1745 */
L01951:
    TR(0x01951); goto L01b3c; /* 0000:1951 jmp 0x1b3c */
L01954:
    TR(0x01954); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:1954 mov bx, word ptr [bp - 0xa] */
    TR(0x01957); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:1957 inc word ptr [bp - 0xa] */
    TR(0x0195a); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:195a mov al, byte ptr [bx + 0x2b10] */
    TR(0x0195e); AH = 0; /* 0000:195e sub ah, ah */
    TR(0x01960); WW(SS_, (uint16_t)(BP + 0xfff8), AX); /* 0000:1960 mov word ptr [bp - 8], ax */
    TR(0x01963); BX = AX; /* 0000:1963 mov bx, ax */
    TR(0x01965); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);   } } /* 0000:1965 shl bx, 1 */
    TR(0x01967); AX = RW(DS_, (uint16_t)(BX + 0x27f4)); /* 0000:1967 mov ax, word ptr [bx + 0x27f4] */
    TR(0x0196b); WW(DS_, 0x25f0, AX); /* 0000:196b mov word ptr [0x25f0], ax */
    TR(0x0196e); goto L01c3c; /* 0000:196e jmp 0x1c3c */
L0198e:
    TR(0x0198e); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:198e mov bx, word ptr [bp - 0xa] */
    TR(0x01991); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:1991 inc word ptr [bp - 0xa] */
    TR(0x01994); AL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:1994 mov al, byte ptr [bx + 0x2b10] */
    TR(0x01998); AH = 0; /* 0000:1998 sub ah, ah */
    TR(0x0199a); WW(SS_, (uint16_t)(BP + 0xfff8), AX); /* 0000:199a mov word ptr [bp - 8], ax */
    TR(0x0199d); BX = AX; /* 0000:199d mov bx, ax */
    TR(0x0199f); { uint16_t a_ = BX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)((unsigned)a_ << n_);     BX = r_;     CF = n_ <= 16 ? (a_ >> (16 - n_)) & 1 : 0;     ZF = (r_ == 0);   } } /* 0000:199f shl bx, 1 */
    TR(0x019a1); AX = RW(DS_, (uint16_t)(BX + 0x27f4)); /* 0000:19a1 mov ax, word ptr [bx + 0x27f4] */
    TR(0x019a5); WW(DS_, 0x4b5e, AX); /* 0000:19a5 mov word ptr [0x4b5e], ax */
    TR(0x019a8); goto L01c3c; /* 0000:19a8 jmp 0x1c3c */
L019c8:
    TR(0x019c8); BX = RW(DS_, 0x4a56); /* 0000:19c8 mov bx, word ptr [0x4a56] */
    TR(0x019cc); WW(DS_, 0x4a56, (uint16_t)(RW(DS_, 0x4a56) + 1)); /* 0000:19cc inc word ptr [0x4a56] */
    TR(0x019d0); BX <<= 1; /* 0000:19d0 shl bx, 1 */
    TR(0x019d2); SI = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:19d2 mov si, word ptr [bp - 0xa] */
    TR(0x019d5); WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfff6)) + 1)); /* 0000:19d5 inc word ptr [bp - 0xa] */
    TR(0x019d8); AL = RB(DS_, (uint16_t)(SI + 0x2b10)); /* 0000:19d8 mov al, byte ptr [si + 0x2b10] */
    TR(0x019dc); AH = 0; CF = 0; ZF = 1; /* 0000:19dc sub ah, ah */
    TR(0x019de); WW(DS_, (uint16_t)(BX + 0x2ae8), AX); /* 0000:19de mov word ptr [bx + 0x2ae8], ax */
    TR(0x019e2); goto L01c3c; /* 0000:19e2 jmp 0x1c3c */
L019e5:
    TR(0x019e5); BX = RW(DS_, 0x4a56); /* 0000:19e5 mov bx, word ptr [0x4a56] */
    TR(0x019e9); BX <<= 1; /* 0000:19e9 shl bx, 1 */
    TR(0x019eb); AX = RW(DS_, (uint16_t)(BX + 0x2ae6)); /* 0000:19eb mov ax, word ptr [bx + 0x2ae6] */
    TR(0x019ef); WW(DS_, (uint16_t)(BX + 0x2ae6), (uint16_t)(RW(DS_, (uint16_t)(BX + 0x2ae6)) - 1)); /* 0000:19ef dec word ptr [bx + 0x2ae6] */
    TR(0x019f3); AX |= AX; /* 0000:19f3 or ax, ax */
    TR(0x019f5); if ((uint16_t)AX != 0) goto L01a63; /* 0000:19f5 jne 0x1a63 */
L019f7:
    TR(0x019f7); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0xfff6)), b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   WW(SS_, (uint16_t)(BP + 0xfff6), (uint16_t)r_);   CF = (r_ > 0xffff); } /* 0000:19f7 add word ptr [bp - 0xa], 2 */
    TR(0x019fb); { uint16_t a_ = RW(DS_, 0x4a56), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x4a56, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:19fb dec word ptr [0x4a56] */
    TR(0x019ff); goto L01c3c; /* 0000:19ff jmp 0x1c3c */
L01a63:
    TR(0x01a63); BX = RW(SS_, (uint16_t)(BP + 0xfff6)); /* 0000:1a63 mov bx, word ptr [bp - 0xa] */
    TR(0x01a66); AL = RB(DS_, (uint16_t)(BX + 0x2b11)); /* 0000:1a66 mov al, byte ptr [bx + 0x2b11] */
    TR(0x01a6a); AH = 0; /* 0000:1a6a sub ah, ah */
    TR(0x01a6c); CL = 0x8; /* 0000:1a6c mov cl, 8 */
    TR(0x01a6e); AX <<= (CL & 0x1f); /* 0000:1a6e shl ax, cl */
    TR(0x01a70); CL = RB(DS_, (uint16_t)(BX + 0x2b10)); /* 0000:1a70 mov cl, byte ptr [bx + 0x2b10] */
    TR(0x01a74); CH = 0; /* 0000:1a74 sub ch, ch */
    TR(0x01a76); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:1a76 add ax, cx */
    TR(0x01a78); WW(SS_, (uint16_t)(BP + 0xfff6), AX); /* 0000:1a78 mov word ptr [bp - 0xa], ax */
    TR(0x01a7b); goto L01c3c; /* 0000:1a7b jmp 0x1c3c */
L01b38:
    TR(0x01b38); PUSH(AX); /* 0000:1b38 push ax */
    TR(0x01b39); PUSH(0x1b3c); goto L02851; /* 0000:1b39 call 0x2851 */
L01b3c:
    TR(0x01b3c); { uint16_t a_ = SP, b_ = 0x2; unsigned r_ = (unsigned)a_ + b_;   SP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:1b3c add sp, 2 */
    TR(0x01b3f); goto L01c3c; /* 0000:1b3f jmp 0x1c3c */
L01bf5:
    TR(0x01bf5); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0xfffa)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(SS_, (uint16_t)(BP + 0xfffa), (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:1bf5 dec word ptr [bp - 6] */
    TR(0x01bf8); goto L01c3c; /* 0000:1bf8 jmp 0x1c3c */
L01bfa:
    TR(0x01bfa); AX = 0x12eb; /* 0000:1bfa mov ax, 0x12eb */
    TR(0x01bfd); goto L01b38; /* 0000:1bfd jmp 0x1b38 */
L01c3c:
    TR(0x01c3c); PUSH(0x1c3f); goto L01797; /* 0000:1c3c call 0x1797 */
L01c3f:
    TR(0x01c3f); AX |= AX; /* 0000:1c3f or ax, ax */
    TR(0x01c41); if ((uint16_t)AX == 0) goto L01c48; /* 0000:1c41 je 0x1c48 */
    TR(0x01c43); PUSH(0x1c46); goto L017a5; /* 0000:1c43 call 0x17a5 */
L01c46:
    TR(0x01c46); goto L01c51; /* 0000:1c46 jmp 0x1c51 */
L01c48:
    TR(0x01c48); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0xfffa)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:1c48 cmp word ptr [bp - 6], 0 */
    TR(0x01c4c); if (ZF) goto L01c51; /* 0000:1c4c je 0x1c51 */
L01c4e:
    TR(0x01c4e); goto L018b0; /* 0000:1c4e jmp 0x18b0 */
L01c51:
    TR(0x01c51); SI = POP(); /* 0000:1c51 pop si */
    TR(0x01c52); SP = BP; /* 0000:1c52 mov sp, bp */
    TR(0x01c54); BP = POP(); /* 0000:1c54 pop bp */
    TR(0x01c55); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1c55 ret  */

/* ---- f_0000_1c56 */
L01c56:
    TR(0x01c56); DX = 0x201; /* 0000:1c56 mov dx, 0x201 */
    TR(0x01c59); BX = 0; /* 0000:1c59 sub bx, bx */
    TR(0x01c5b); CX = 0; /* 0000:1c5b sub cx, cx */
    TR(0x01c5d); SI = 0; /* 0000:1c5d sub si, si */
    TR(0x01c5f); IF_ = 0; /* 0000:1c5f cli  */
    TR(0x01c60); io_out(DX, AL); /* 0000:1c60 out dx, al */
    TR(0x01c61); goto L01c64; /* 0000:1c61 jmp 0x1c64 */
L01c64:
    TR(0x01c64); goto L01c67; /* 0000:1c64 jmp 0x1c67 */
L01c67:
    TR(0x01c67); goto L01c6a; /* 0000:1c67 jmp 0x1c6a */
L01c6a:
    TR(0x01c6a); /* 0000:1c6a nop  */
L01c6b:
    TR(0x01c6b); AL = io_in(DX); /* 0000:1c6b in al, dx */
    TR(0x01c6c); { uint16_t a_ = AX, b_ = 0x3; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:1c6c and ax, 3 */
    TR(0x01c6f); if (ZF) goto L01c7f; /* 0000:1c6f je 0x1c7f */
L01c71:
    TR(0x01c71); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:1c71 rcr ax, 1 */
    TR(0x01c73); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 0000:1c73 adc bx, 0 */
    TR(0x01c76); CX += AX; /* 0000:1c76 add cx, ax */
    TR(0x01c78); SI++; /* 0000:1c78 inc si */
    TR(0x01c79); if ((uint16_t)SI != 0) goto L01c6b; /* 0000:1c79 jne 0x1c6b */
L01c7b:
    TR(0x01c7b); IF_ = 1; /* 0000:1c7b sti  */
L01c7c:
    TR(0x01c7c); goto L01d7e; /* 0000:1c7c jmp 0x1d7e */
L01c7f:
    TR(0x01c7f); IF_ = 1; /* 0000:1c7f sti  */
    TR(0x01c80); SI |= SI; /* 0000:1c80 or si, si */
    TR(0x01c82); if ((uint16_t)SI != 0) goto L01c87; /* 0000:1c82 jne 0x1c87 */
    TR(0x01c84); goto L01d7e; /* 0000:1c84 jmp 0x1d7e */
L01c87:
    TR(0x01c87); PUSH(0x1c8a); goto L016ab; /* 0000:1c87 call 0x16ab */
L01c8a:
    TR(0x01c8a); WB(DS_, 0x1306, 0x3); /* 0000:1c8a mov byte ptr [0x1306], 3 */
    TR(0x01c8f); PUSH(AX); /* 0000:1c8f push ax */
    TR(0x01c90); PUSH(BX); /* 0000:1c90 push bx */
    TR(0x01c91); PUSH(DX); /* 0000:1c91 push dx */
    TR(0x01c92); PUSH(SI); /* 0000:1c92 push si */
    TR(0x01c93); DH = 0x2; /* 0000:1c93 mov dh, 2 */
    TR(0x01c95); DL = 0x6; /* 0000:1c95 mov dl, 6 */
    TR(0x01c97); SI = 0x1309; /* 0000:1c97 lea si, [0x1309] */
    TR(0x01c9b); BL = 0x1; /* 0000:1c9b mov bl, 1 */
    TR(0x01c9d); PUSH(0x1ca0); goto L0133c; /* 0000:1c9d call 0x133c */
L01ca0:
    TR(0x01ca0); SI = POP(); /* 0000:1ca0 pop si */
    TR(0x01ca1); DX = POP(); /* 0000:1ca1 pop dx */
    TR(0x01ca2); BX = POP(); /* 0000:1ca2 pop bx */
    TR(0x01ca3); AX = POP(); /* 0000:1ca3 pop ax */
    TR(0x01ca4); PUSH(AX); /* 0000:1ca4 push ax */
    TR(0x01ca5); PUSH(BX); /* 0000:1ca5 push bx */
    TR(0x01ca6); PUSH(DX); /* 0000:1ca6 push dx */
    TR(0x01ca7); PUSH(SI); /* 0000:1ca7 push si */
    TR(0x01ca8); DH = 0x6; /* 0000:1ca8 mov dh, 6 */
    TR(0x01caa); DL = 0xd; /* 0000:1caa mov dl, 0xd */
    TR(0x01cac); SI = 0x1324; /* 0000:1cac lea si, [0x1324] */
    TR(0x01cb0); BL = 0x2; /* 0000:1cb0 mov bl, 2 */
    TR(0x01cb2); PUSH(0x1cb5); goto L0133c; /* 0000:1cb2 call 0x133c */
L01cb5:
    TR(0x01cb5); SI = POP(); /* 0000:1cb5 pop si */
    TR(0x01cb6); DX = POP(); /* 0000:1cb6 pop dx */
    TR(0x01cb7); BX = POP(); /* 0000:1cb7 pop bx */
    TR(0x01cb8); AX = POP(); /* 0000:1cb8 pop ax */
L01cb9:
    TR(0x01cb9); PUSH(AX); /* 0000:1cb9 push ax */
    TR(0x01cba); PUSH(BX); /* 0000:1cba push bx */
    TR(0x01cbb); PUSH(DX); /* 0000:1cbb push dx */
    TR(0x01cbc); PUSH(SI); /* 0000:1cbc push si */
    TR(0x01cbd); DH = 0xf; /* 0000:1cbd mov dh, 0xf */
    TR(0x01cbf); DL = 0x2; /* 0000:1cbf mov dl, 2 */
    TR(0x01cc1); SI = 0x1348; /* 0000:1cc1 lea si, [0x1348] */
    TR(0x01cc5); BL = 0x3; /* 0000:1cc5 mov bl, 3 */
    TR(0x01cc7); PUSH(0x1cca); goto L0133c; /* 0000:1cc7 call 0x133c */
L01cca:
    TR(0x01cca); SI = POP(); /* 0000:1cca pop si */
    TR(0x01ccb); DX = POP(); /* 0000:1ccb pop dx */
    TR(0x01ccc); BX = POP(); /* 0000:1ccc pop bx */
    TR(0x01ccd); AX = POP(); /* 0000:1ccd pop ax */
    TR(0x01cce); PUSH(AX); /* 0000:1cce push ax */
    TR(0x01ccf); PUSH(BX); /* 0000:1ccf push bx */
    TR(0x01cd0); PUSH(DX); /* 0000:1cd0 push dx */
    TR(0x01cd1); PUSH(SI); /* 0000:1cd1 push si */
    TR(0x01cd2); DH = 0x11; /* 0000:1cd2 mov dh, 0x11 */
    TR(0x01cd4); DL = 0x2; /* 0000:1cd4 mov dl, 2 */
    TR(0x01cd6); SI = 0x136d; /* 0000:1cd6 lea si, [0x136d] */
    TR(0x01cda); BL = 0x3; /* 0000:1cda mov bl, 3 */
    TR(0x01cdc); PUSH(0x1cdf); goto L0133c; /* 0000:1cdc call 0x133c */
L01cdf:
    TR(0x01cdf); SI = POP(); /* 0000:1cdf pop si */
    TR(0x01ce0); DX = POP(); /* 0000:1ce0 pop dx */
    TR(0x01ce1); BX = POP(); /* 0000:1ce1 pop bx */
    TR(0x01ce2); AX = POP(); /* 0000:1ce2 pop ax */
    TR(0x01ce3); PUSH(AX); /* 0000:1ce3 push ax */
    TR(0x01ce4); PUSH(BX); /* 0000:1ce4 push bx */
    TR(0x01ce5); PUSH(DX); /* 0000:1ce5 push dx */
    TR(0x01ce6); PUSH(SI); /* 0000:1ce6 push si */
    TR(0x01ce7); DH = 0x13; /* 0000:1ce7 mov dh, 0x13 */
    TR(0x01ce9); DL = 0x3; /* 0000:1ce9 mov dl, 3 */
    TR(0x01ceb); SI = 0x1392; /* 0000:1ceb lea si, [0x1392] */
    TR(0x01cef); BL = 0x3; /* 0000:1cef mov bl, 3 */
    TR(0x01cf1); PUSH(0x1cf4); goto L0133c; /* 0000:1cf1 call 0x133c */
L01cf4:
    TR(0x01cf4); SI = POP(); /* 0000:1cf4 pop si */
    TR(0x01cf5); DX = POP(); /* 0000:1cf5 pop dx */
    TR(0x01cf6); BX = POP(); /* 0000:1cf6 pop bx */
    TR(0x01cf7); AX = POP(); /* 0000:1cf7 pop ax */
    TR(0x01cf8); PUSH(AX); /* 0000:1cf8 push ax */
    TR(0x01cf9); PUSH(BX); /* 0000:1cf9 push bx */
    TR(0x01cfa); PUSH(DX); /* 0000:1cfa push dx */
    TR(0x01cfb); PUSH(SI); /* 0000:1cfb push si */
    TR(0x01cfc); DH = 0x15; /* 0000:1cfc mov dh, 0x15 */
    TR(0x01cfe); DL = 0x7; /* 0000:1cfe mov dl, 7 */
    TR(0x01d00); SI = 0x13b4; /* 0000:1d00 lea si, [0x13b4] */
    TR(0x01d04); BL = 0x3; /* 0000:1d04 mov bl, 3 */
    TR(0x01d06); PUSH(0x1d09); goto L0133c; /* 0000:1d06 call 0x133c */
L01d09:
    TR(0x01d09); SI = POP(); /* 0000:1d09 pop si */
    TR(0x01d0a); DX = POP(); /* 0000:1d0a pop dx */
    TR(0x01d0b); BX = POP(); /* 0000:1d0b pop bx */
    TR(0x01d0c); AX = POP(); /* 0000:1d0c pop ax */
    TR(0x01d0d); PUSH(AX); /* 0000:1d0d push ax */
    TR(0x01d0e); PUSH(BX); /* 0000:1d0e push bx */
    TR(0x01d0f); PUSH(DX); /* 0000:1d0f push dx */
    TR(0x01d10); PUSH(SI); /* 0000:1d10 push si */
    TR(0x01d11); DH = 0x15; /* 0000:1d11 mov dh, 0x15 */
    TR(0x01d13); DL = 0x18; /* 0000:1d13 mov dl, 0x18 */
    TR(0x01d15); SI = 0x13c5; /* 0000:1d15 lea si, [0x13c5] */
    TR(0x01d19); BL = 0x3; /* 0000:1d19 mov bl, 3 */
    TR(0x01d1b); PUSH(0x1d1e); goto L0133c; /* 0000:1d1b call 0x133c */
L01d1e:
    TR(0x01d1e); SI = POP(); /* 0000:1d1e pop si */
    TR(0x01d1f); DX = POP(); /* 0000:1d1f pop dx */
    TR(0x01d20); BX = POP(); /* 0000:1d20 pop bx */
    TR(0x01d21); AX = POP(); /* 0000:1d21 pop ax */
    TR(0x01d22); PUSH(AX); /* 0000:1d22 push ax */
    TR(0x01d23); PUSH(BX); /* 0000:1d23 push bx */
    TR(0x01d24); PUSH(DX); /* 0000:1d24 push dx */
    TR(0x01d25); PUSH(SI); /* 0000:1d25 push si */
    TR(0x01d26); DH = 0x17; /* 0000:1d26 mov dh, 0x17 */
    TR(0x01d28); DL = 0x2; /* 0000:1d28 mov dl, 2 */
    TR(0x01d2a); SI = 0x1434; /* 0000:1d2a lea si, [0x1434] */
    TR(0x01d2e); BL = 0x2; /* 0000:1d2e mov bl, 2 */
    TR(0x01d30); PUSH(0x1d33); goto L0133c; /* 0000:1d30 call 0x133c */
L01d33:
    TR(0x01d33); SI = POP(); /* 0000:1d33 pop si */
    TR(0x01d34); DX = POP(); /* 0000:1d34 pop dx */
    TR(0x01d35); BX = POP(); /* 0000:1d35 pop bx */
    TR(0x01d36); AX = POP(); /* 0000:1d36 pop ax */
    TR(0x01d37); PUSH(0x1d3a); goto L01d8b; /* 0000:1d37 call 0x1d8b */
L01d3a:
    TR(0x01d3a); /* 0000:1d3a cmp word ptr [0x1307], 0 */
    TR(0x01d3f); if (RW(DS_, 0x1307) == 0x0) goto L01d7e; /* 0000:1d3f je 0x1d7e */
    TR(0x01d41); { uint8_t a_ = RB(DS_, 0x1306), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(DS_, 0x1306, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 0000:1d41 dec byte ptr [0x1306] */
    TR(0x01d45); if (ZF) goto L01d82; /* 0000:1d45 je 0x1d82 */
    TR(0x01d47); /* 0000:1d47 cmp byte ptr [0x1306], 1 */
    TR(0x01d4c); if (RB(DS_, 0x1306) == 0x1) goto L01d66; /* 0000:1d4c je 0x1d66 */
    TR(0x01d4e); PUSH(AX); /* 0000:1d4e push ax */
    TR(0x01d4f); PUSH(BX); /* 0000:1d4f push bx */
    TR(0x01d50); PUSH(DX); /* 0000:1d50 push dx */
    TR(0x01d51); PUSH(SI); /* 0000:1d51 push si */
    TR(0x01d52); DH = 0x6; /* 0000:1d52 mov dh, 6 */
    TR(0x01d54); DL = 0xd; /* 0000:1d54 mov dl, 0xd */
    TR(0x01d56); SI = 0x1330; /* 0000:1d56 lea si, [0x1330] */
    TR(0x01d5a); BL = 0x2; /* 0000:1d5a mov bl, 2 */
    TR(0x01d5c); PUSH(0x1d5f); goto L0133c; /* 0000:1d5c call 0x133c */
L01d5f:
    TR(0x01d5f); SI = POP(); /* 0000:1d5f pop si */
    TR(0x01d60); DX = POP(); /* 0000:1d60 pop dx */
    TR(0x01d61); BX = POP(); /* 0000:1d61 pop bx */
    TR(0x01d62); AX = POP(); /* 0000:1d62 pop ax */
    TR(0x01d63); goto L01cb9; /* 0000:1d63 jmp 0x1cb9 */
L01d66:
    TR(0x01d66); PUSH(AX); /* 0000:1d66 push ax */
    TR(0x01d67); PUSH(BX); /* 0000:1d67 push bx */
    TR(0x01d68); PUSH(DX); /* 0000:1d68 push dx */
    TR(0x01d69); PUSH(SI); /* 0000:1d69 push si */
    TR(0x01d6a); DH = 0x6; /* 0000:1d6a mov dh, 6 */
    TR(0x01d6c); DL = 0xd; /* 0000:1d6c mov dl, 0xd */
    TR(0x01d6e); SI = 0x133b; /* 0000:1d6e lea si, [0x133b] */
    TR(0x01d72); BL = 0x2; /* 0000:1d72 mov bl, 2 */
    TR(0x01d74); PUSH(0x1d77); goto L0133c; /* 0000:1d74 call 0x133c */
L01d77:
    TR(0x01d77); SI = POP(); /* 0000:1d77 pop si */
    TR(0x01d78); DX = POP(); /* 0000:1d78 pop dx */
    TR(0x01d79); BX = POP(); /* 0000:1d79 pop bx */
    TR(0x01d7a); AX = POP(); /* 0000:1d7a pop ax */
    TR(0x01d7b); goto L01cb9; /* 0000:1d7b jmp 0x1cb9 */
L01d7e:
    TR(0x01d7e); AX = 0; /* 0000:1d7e xor ax, ax */
    TR(0x01d80); goto L01d85; /* 0000:1d80 jmp 0x1d85 */
L01d82:
    TR(0x01d82); AX = 0xffff; /* 0000:1d82 mov ax, 0xffff */
L01d85:
    TR(0x01d85); PUSH(AX); /* 0000:1d85 push ax */
    TR(0x01d86); PUSH(0x1d89); goto L016ab; /* 0000:1d86 call 0x16ab */
L01d89:
    TR(0x01d89); AX = POP(); /* 0000:1d89 pop ax */
    TR(0x01d8a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1d8a ret  */

/* ---- f_0000_1d8b */
L01d8b:
    TR(0x01d8b); WW(DS_, 0x1307, 0x1c20); /* 0000:1d8b mov word ptr [0x1307], 0x1c20 */
L01d91:
    TR(0x01d91); DX = 0x201; /* 0000:1d91 mov dx, 0x201 */
    TR(0x01d94); AL = io_in(DX); /* 0000:1d94 in al, dx */
    TR(0x01d95); /* 0000:1d95 test al, 0x10 */
    TR(0x01d97); if ((uint8_t)(AL & 0x10) == 0) goto L01d91; /* 0000:1d97 je 0x1d91 */
L01d99:
    TR(0x01d99); AX = 0x1; /* 0000:1d99 mov ax, 1 */
    TR(0x01d9c); PUSH(0x1d9f); goto L01ea5; /* 0000:1d9c call 0x1ea5 */
L01d9f:
    TR(0x01d9f); AH = 0x1; /* 0000:1d9f mov ah, 1 */
    TR(0x01da1); do_int(0x16); /* 0000:1da1 int 0x16 */
    TR(0x01da3); if (ZF) goto L01daf; /* 0000:1da3 je 0x1daf */
    TR(0x01da5); AX = 0; CF = 0; /* 0000:1da5 sub ax, ax */
    TR(0x01da7); do_int(0x16); /* 0000:1da7 int 0x16 */
    TR(0x01da9); WW(DS_, 0x1307, 0x1); /* 0000:1da9 mov word ptr [0x1307], 1 */
L01daf:
    TR(0x01daf); { uint16_t a_ = RW(DS_, 0x1307), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, 0x1307, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:1daf dec word ptr [0x1307] */
    TR(0x01db3); if (!ZF) goto L01db8; /* 0000:1db3 jne 0x1db8 */
    TR(0x01db5); goto L01ea4; /* 0000:1db5 jmp 0x1ea4 */
L01db8:
    TR(0x01db8); DX = 0x201; /* 0000:1db8 mov dx, 0x201 */
    TR(0x01dbb); AL = io_in(DX); /* 0000:1dbb in al, dx */
    TR(0x01dbc); AL = (uint8_t)~AL; /* 0000:1dbc not al */
    TR(0x01dbe); /* 0000:1dbe test al, 0xf0 */
    TR(0x01dc0); if ((uint8_t)(AL & 0xf0) == 0) goto L01d99; /* 0000:1dc0 je 0x1d99 */
    TR(0x01dc2); PUSH(AX); /* 0000:1dc2 push ax */
    TR(0x01dc3); PUSH(BX); /* 0000:1dc3 push bx */
    TR(0x01dc4); PUSH(DX); /* 0000:1dc4 push dx */
    TR(0x01dc5); PUSH(SI); /* 0000:1dc5 push si */
    TR(0x01dc6); DH = 0xc; /* 0000:1dc6 mov dh, 0xc */
    TR(0x01dc8); DL = 0x3; /* 0000:1dc8 mov dl, 3 */
    TR(0x01dca); SI = 0x13cd; /* 0000:1dca lea si, [0x13cd] */
    TR(0x01dce); BL = 0x2; /* 0000:1dce mov bl, 2 */
    TR(0x01dd0); PUSH(0x1dd3); goto L0133c; /* 0000:1dd0 call 0x133c */
L01dd3:
    TR(0x01dd3); SI = POP(); /* 0000:1dd3 pop si */
    TR(0x01dd4); DX = POP(); /* 0000:1dd4 pop dx */
    TR(0x01dd5); BX = POP(); /* 0000:1dd5 pop bx */
    TR(0x01dd6); AX = POP(); /* 0000:1dd6 pop ax */
    TR(0x01dd7); DX = 0x201; /* 0000:1dd7 mov dx, 0x201 */
    TR(0x01dda); BX = 0; /* 0000:1dda sub bx, bx */
    TR(0x01ddc); CX = 0; /* 0000:1ddc sub cx, cx */
    TR(0x01dde); IF_ = 0; /* 0000:1dde cli  */
    TR(0x01ddf); io_out(DX, AL); /* 0000:1ddf out dx, al */
    TR(0x01de0); goto L01de3; /* 0000:1de0 jmp 0x1de3 */
L01de3:
    TR(0x01de3); goto L01de6; /* 0000:1de3 jmp 0x1de6 */
L01de6:
    TR(0x01de6); goto L01de9; /* 0000:1de6 jmp 0x1de9 */
L01de9:
    TR(0x01de9); /* 0000:1de9 nop  */
L01dea:
    TR(0x01dea); AL = io_in(DX); /* 0000:1dea in al, dx */
    TR(0x01deb); { uint16_t a_ = AX, b_ = 0x3; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:1deb and ax, 3 */
    TR(0x01dee); if (ZF) goto L01df9; /* 0000:1dee je 0x1df9 */
    TR(0x01df0); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:1df0 rcr ax, 1 */
    TR(0x01df2); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 0000:1df2 adc bx, 0 */
    TR(0x01df5); CX += AX; /* 0000:1df5 add cx, ax */
    TR(0x01df7); goto L01dea; /* 0000:1df7 jmp 0x1dea */
L01df9:
    TR(0x01df9); IF_ = 1; /* 0000:1df9 sti  */
    TR(0x01dfa); /* 0000:1dfa cmp byte ptr [0x1306], 3 */
    TR(0x01dff); if (RB(DS_, 0x1306) != 0x3) goto L01e0c; /* 0000:1dff jne 0x1e0c */
    TR(0x01e01); WW(DS_, 0x11ae, BX); /* 0000:1e01 mov word ptr [0x11ae], bx */
    TR(0x01e05); WW(DS_, 0x11b2, CX); /* 0000:1e05 mov word ptr [0x11b2], cx */
    TR(0x01e09); goto L01e26; /* 0000:1e09 jmp 0x1e26 */
L01e0c:
    TR(0x01e0c); /* 0000:1e0c cmp byte ptr [0x1306], 2 */
    TR(0x01e11); if (RB(DS_, 0x1306) != 0x2) goto L01e1e; /* 0000:1e11 jne 0x1e1e */
    TR(0x01e13); WW(DS_, 0x1458, BX); /* 0000:1e13 mov word ptr [0x1458], bx */
    TR(0x01e17); WW(DS_, 0x145a, CX); /* 0000:1e17 mov word ptr [0x145a], cx */
    TR(0x01e1b); goto L01e26; /* 0000:1e1b jmp 0x1e26 */
L01e1e:
    TR(0x01e1e); WW(DS_, 0x11ac, BX); /* 0000:1e1e mov word ptr [0x11ac], bx */
    TR(0x01e22); WW(DS_, 0x11b0, CX); /* 0000:1e22 mov word ptr [0x11b0], cx */
L01e26:
    TR(0x01e26); AX = 0x1e; /* 0000:1e26 mov ax, 0x1e */
    TR(0x01e29); PUSH(0x1e2c); goto L01ea5; /* 0000:1e29 call 0x1ea5 */
L01e2c:
    TR(0x01e2c); /* 0000:1e2c cmp byte ptr [0x1306], 1 */
    TR(0x01e31); if (RB(DS_, 0x1306) != 0x1) goto L01e8f; /* 0000:1e31 jne 0x1e8f */
    TR(0x01e33); DX = RW(DS_, 0x11ae); /* 0000:1e33 mov dx, word ptr [0x11ae] */
    TR(0x01e37); AX = RW(DS_, 0x1458); /* 0000:1e37 mov ax, word ptr [0x1458] */
    TR(0x01e3a); AX -= DX; /* 0000:1e3a sub ax, dx */
    TR(0x01e3c); AX >>= 1; /* 0000:1e3c shr ax, 1 */
    TR(0x01e3e); WW(DS_, 0x11ae, (uint16_t)(RW(DS_, 0x11ae) + AX)); /* 0000:1e3e add word ptr [0x11ae], ax */
    TR(0x01e42); DX = RW(DS_, 0x11b2); /* 0000:1e42 mov dx, word ptr [0x11b2] */
    TR(0x01e46); AX = RW(DS_, 0x145a); /* 0000:1e46 mov ax, word ptr [0x145a] */
    TR(0x01e49); AX -= DX; /* 0000:1e49 sub ax, dx */
    TR(0x01e4b); AX >>= 1; /* 0000:1e4b shr ax, 1 */
    TR(0x01e4d); WW(DS_, 0x11b2, (uint16_t)(RW(DS_, 0x11b2) + AX)); /* 0000:1e4d add word ptr [0x11b2], ax */
    TR(0x01e51); AX = RW(DS_, 0x1458); /* 0000:1e51 mov ax, word ptr [0x1458] */
    TR(0x01e54); DX = RW(DS_, 0x11ac); /* 0000:1e54 mov dx, word ptr [0x11ac] */
    TR(0x01e58); DX -= AX; /* 0000:1e58 sub dx, ax */
    TR(0x01e5a); DX >>= 1; /* 0000:1e5a shr dx, 1 */
    TR(0x01e5c); AX += DX; /* 0000:1e5c add ax, dx */
    TR(0x01e5e); WW(DS_, 0x11ac, AX); /* 0000:1e5e mov word ptr [0x11ac], ax */
    TR(0x01e61); AX = RW(DS_, 0x145a); /* 0000:1e61 mov ax, word ptr [0x145a] */
    TR(0x01e64); DX = RW(DS_, 0x11b0); /* 0000:1e64 mov dx, word ptr [0x11b0] */
    TR(0x01e68); DX -= AX; /* 0000:1e68 sub dx, ax */
    TR(0x01e6a); DX >>= 1; /* 0000:1e6a shr dx, 1 */
    TR(0x01e6c); AX += DX; /* 0000:1e6c add ax, dx */
    TR(0x01e6e); WW(DS_, 0x11b0, AX); /* 0000:1e6e mov word ptr [0x11b0], ax */
    TR(0x01e71); PUSH(AX); /* 0000:1e71 push ax */
    TR(0x01e72); PUSH(BX); /* 0000:1e72 push bx */
    TR(0x01e73); PUSH(DX); /* 0000:1e73 push dx */
    TR(0x01e74); PUSH(SI); /* 0000:1e74 push si */
    TR(0x01e75); DH = 0xc; /* 0000:1e75 mov dh, 0xc */
    TR(0x01e77); DL = 0x3; /* 0000:1e77 mov dl, 3 */
    TR(0x01e79); SI = 0x13ef; /* 0000:1e79 lea si, [0x13ef] */
    TR(0x01e7d); BL = 0x1; /* 0000:1e7d mov bl, 1 */
    TR(0x01e7f); PUSH(0x1e82); goto L0133c; /* 0000:1e7f call 0x133c */
L01e82:
    TR(0x01e82); SI = POP(); /* 0000:1e82 pop si */
    TR(0x01e83); DX = POP(); /* 0000:1e83 pop dx */
    TR(0x01e84); BX = POP(); /* 0000:1e84 pop bx */
    TR(0x01e85); AX = POP(); /* 0000:1e85 pop ax */
    TR(0x01e86); AX = 0x1e; /* 0000:1e86 mov ax, 0x1e */
    TR(0x01e89); PUSH(0x1e8c); goto L01ea5; /* 0000:1e89 call 0x1ea5 */
L01e8c:
    TR(0x01e8c); goto L01ea4; /* 0000:1e8c jmp 0x1ea4 */
L01e8f:
    TR(0x01e8f); PUSH(AX); /* 0000:1e8f push ax */
    TR(0x01e90); PUSH(BX); /* 0000:1e90 push bx */
    TR(0x01e91); PUSH(DX); /* 0000:1e91 push dx */
    TR(0x01e92); PUSH(SI); /* 0000:1e92 push si */
    TR(0x01e93); DH = 0xc; /* 0000:1e93 mov dh, 0xc */
    TR(0x01e95); DL = 0x3; /* 0000:1e95 mov dl, 3 */
    TR(0x01e97); SI = 0x1411; /* 0000:1e97 lea si, [0x1411] */
    TR(0x01e9b); BL = 0x2; /* 0000:1e9b mov bl, 2 */
    TR(0x01e9d); PUSH(0x1ea0); goto L0133c; /* 0000:1e9d call 0x133c */
L01ea0:
    TR(0x01ea0); SI = POP(); /* 0000:1ea0 pop si */
    TR(0x01ea1); DX = POP(); /* 0000:1ea1 pop dx */
    TR(0x01ea2); BX = POP(); /* 0000:1ea2 pop bx */
    TR(0x01ea3); AX = POP(); /* 0000:1ea3 pop ax */
L01ea4:
    TR(0x01ea4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1ea4 ret  */

/* ---- f_0000_1ea5 */
L01ea5:
    TR(0x01ea5); DX = 0x3da; /* 0000:1ea5 mov dx, 0x3da */
L01ea8:
    TR(0x01ea8); PUSH(AX); /* 0000:1ea8 push ax */
L01ea9:
    TR(0x01ea9); AL = io_in(DX); /* 0000:1ea9 in al, dx */
    TR(0x01eaa); AL &= 0x8; /* 0000:1eaa and al, 8 */
    TR(0x01eac); if ((uint8_t)AL == 0) goto L01ea9; /* 0000:1eac je 0x1ea9 */
L01eae:
    TR(0x01eae); AL = io_in(DX); /* 0000:1eae in al, dx */
    TR(0x01eaf); { uint8_t a_ = AL, b_ = 0x8; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:1eaf and al, 8 */
    TR(0x01eb1); if (!ZF) goto L01eae; /* 0000:1eb1 jne 0x1eae */
    TR(0x01eb3); AX = POP(); /* 0000:1eb3 pop ax */
    TR(0x01eb4); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:1eb4 dec ax */
    TR(0x01eb5); if (!ZF) goto L01ea8; /* 0000:1eb5 jne 0x1ea8 */
    TR(0x01eb7); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1eb7 ret  */

/* ---- f_0000_1eb8 */
L01eb8:
    TR(0x01eb8); PUSH(BX); /* 0000:1eb8 push bx */
    TR(0x01eb9); PUSH(CX); /* 0000:1eb9 push cx */
    TR(0x01eba); PUSH(DX); /* 0000:1eba push dx */
    TR(0x01ebb); DX = 0x201; /* 0000:1ebb mov dx, 0x201 */
    TR(0x01ebe); BX = 0; /* 0000:1ebe xor bx, bx */
    TR(0x01ec0); CX = 0; /* 0000:1ec0 xor cx, cx */
    TR(0x01ec2); IF_ = 0; /* 0000:1ec2 cli  */
    TR(0x01ec3); io_out(DX, AL); /* 0000:1ec3 out dx, al */
    TR(0x01ec4); goto L01ec7; /* 0000:1ec4 jmp 0x1ec7 */
L01ec7:
    TR(0x01ec7); goto L01eca; /* 0000:1ec7 jmp 0x1eca */
L01eca:
    TR(0x01eca); goto L01ecd; /* 0000:1eca jmp 0x1ecd */
L01ecd:
    TR(0x01ecd); /* 0000:1ecd nop  */
L01ece:
    TR(0x01ece); AL = io_in(DX); /* 0000:1ece in al, dx */
    TR(0x01ecf); PUSH(AX); /* 0000:1ecf push ax */
    TR(0x01ed0); { uint16_t a_ = AX, b_ = 0x3; unsigned r_ = (unsigned)(a_ & b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:1ed0 and ax, 3 */
    TR(0x01ed3); if (ZF) goto L01edf; /* 0000:1ed3 je 0x1edf */
    TR(0x01ed5); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:1ed5 rcr ax, 1 */
    TR(0x01ed7); { uint16_t a_ = BX, b_ = 0x0; unsigned r_ = (unsigned)a_ + b_ + CF;   BX = (uint16_t)r_; } /* 0000:1ed7 adc bx, 0 */
    TR(0x01eda); CX += AX; /* 0000:1eda add cx, ax */
    TR(0x01edc); AX = POP(); /* 0000:1edc pop ax */
    TR(0x01edd); goto L01ece; /* 0000:1edd jmp 0x1ece */
L01edf:
    TR(0x01edf); IF_ = 1; /* 0000:1edf sti  */
    TR(0x01ee0); DL = 0x0; /* 0000:1ee0 mov dl, 0 */
    TR(0x01ee2); /* 0000:1ee2 cmp bx, word ptr [0x11ae] */
    TR(0x01ee6); if (BX >= RW(DS_, 0x11ae)) goto L01eeb; /* 0000:1ee6 jae 0x1eeb */
    TR(0x01ee8); DL |= 0x4; /* 0000:1ee8 or dl, 4 */
L01eeb:
    TR(0x01eeb); /* 0000:1eeb cmp bx, word ptr [0x11ac] */
    TR(0x01eef); if (BX < RW(DS_, 0x11ac)) goto L01ef4; /* 0000:1eef jb 0x1ef4 */
    TR(0x01ef1); DL |= 0x8; /* 0000:1ef1 or dl, 8 */
L01ef4:
    TR(0x01ef4); /* 0000:1ef4 cmp cx, word ptr [0x11b2] */
    TR(0x01ef8); if (CX >= RW(DS_, 0x11b2)) goto L01efd; /* 0000:1ef8 jae 0x1efd */
    TR(0x01efa); DL |= 0x1; /* 0000:1efa or dl, 1 */
L01efd:
    TR(0x01efd); /* 0000:1efd cmp cx, word ptr [0x11b0] */
    TR(0x01f01); if (CX < RW(DS_, 0x11b0)) goto L01f06; /* 0000:1f01 jb 0x1f06 */
    TR(0x01f03); DL |= 0x2; /* 0000:1f03 or dl, 2 */
L01f06:
    TR(0x01f06); AX = POP(); /* 0000:1f06 pop ax */
    TR(0x01f07); AL = (uint8_t)~AL; /* 0000:1f07 not al */
    TR(0x01f09); AL &= 0x30; /* 0000:1f09 and al, 0x30 */
    TR(0x01f0b); { uint8_t a_ = DL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   DL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:1f0b or dl, al */
    TR(0x01f0d); AL = DL; /* 0000:1f0d mov al, dl */
    TR(0x01f0f); DX = POP(); /* 0000:1f0f pop dx */
    TR(0x01f10); CX = POP(); /* 0000:1f10 pop cx */
    TR(0x01f11); BX = POP(); /* 0000:1f11 pop bx */
    TR(0x01f12); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1f12 ret  */

/* ---- f_0000_1f13 */
L01f13:
    TR(0x01f13); PUSH(DX); /* 0000:1f13 push dx */
    TR(0x01f14); DL = 0x0; /* 0000:1f14 mov dl, 0 */
    TR(0x01f16); AH = 0x1; /* 0000:1f16 mov ah, 1 */
    TR(0x01f18); do_int(0x16); /* 0000:1f18 int 0x16 */
L01f1a:
    TR(0x01f1a); if (!ZF) goto L01f1f; /* 0000:1f1a jne 0x1f1f */
L01f1c:
    TR(0x01f1c); goto L01fa1; /* 0000:1f1c jmp 0x1fa1 */
L01f1f:
    TR(0x01f1f); AH = 0x0; /* 0000:1f1f mov ah, 0 */
    TR(0x01f21); do_int(0x16); /* 0000:1f21 int 0x16 */
L01f23:
    TR(0x01f23); AL |= AL; /* 0000:1f23 or al, al */
    TR(0x01f25); if ((uint8_t)AL == 0) goto L01f2a; /* 0000:1f25 je 0x1f2a */
L01f27:
    TR(0x01f27); goto L01f88; /* 0000:1f27 jmp 0x1f88 */
L01f2a:
    TR(0x01f2a); AL = AH; /* 0000:1f2a mov al, ah */
    TR(0x01f2c); /* 0000:1f2c cmp al, 0x4b */
    TR(0x01f2e); if (AL != 0x4b) goto L01f36; /* 0000:1f2e jne 0x1f36 */
    TR(0x01f30); DL |= 0x4; /* 0000:1f30 or dl, 4 */
    TR(0x01f33); goto L01fa1; /* 0000:1f33 jmp 0x1fa1 */
L01f36:
    TR(0x01f36); /* 0000:1f36 cmp al, 0x4d */
    TR(0x01f38); if (AL != 0x4d) goto L01f40; /* 0000:1f38 jne 0x1f40 */
L01f3a:
    TR(0x01f3a); DL |= 0x8; /* 0000:1f3a or dl, 8 */
    TR(0x01f3d); goto L01fa1; /* 0000:1f3d jmp 0x1fa1 */
L01f40:
    TR(0x01f40); /* 0000:1f40 cmp al, 0x48 */
    TR(0x01f42); if (AL != 0x48) goto L01f4a; /* 0000:1f42 jne 0x1f4a */
    TR(0x01f44); DL |= 0x1; /* 0000:1f44 or dl, 1 */
    TR(0x01f47); goto L01fa1; /* 0000:1f47 jmp 0x1fa1 */
L01f4a:
    TR(0x01f4a); /* 0000:1f4a cmp al, 0x50 */
    TR(0x01f4c); if (AL != 0x50) goto L01f54; /* 0000:1f4c jne 0x1f54 */
    TR(0x01f4e); DL |= 0x2; /* 0000:1f4e or dl, 2 */
    TR(0x01f51); goto L01fa1; /* 0000:1f51 jmp 0x1fa1 */
L01f54:
    TR(0x01f54); /* 0000:1f54 cmp al, 0x49 */
    TR(0x01f56); if (AL != 0x49) goto L01f61; /* 0000:1f56 jne 0x1f61 */
    TR(0x01f58); DL |= 0x1; /* 0000:1f58 or dl, 1 */
    TR(0x01f5b); DL |= 0x8; /* 0000:1f5b or dl, 8 */
    TR(0x01f5e); goto L01fa1; /* 0000:1f5e jmp 0x1fa1 */
L01f61:
    TR(0x01f61); /* 0000:1f61 cmp al, 0x51 */
    TR(0x01f63); if (AL != 0x51) goto L01f6e; /* 0000:1f63 jne 0x1f6e */
    TR(0x01f65); DL |= 0x2; /* 0000:1f65 or dl, 2 */
    TR(0x01f68); DL |= 0x8; /* 0000:1f68 or dl, 8 */
    TR(0x01f6b); goto L01fa1; /* 0000:1f6b jmp 0x1fa1 */
L01f6e:
    TR(0x01f6e); /* 0000:1f6e cmp al, 0x47 */
    TR(0x01f70); if (AL != 0x47) goto L01f7b; /* 0000:1f70 jne 0x1f7b */
    TR(0x01f72); DL |= 0x1; /* 0000:1f72 or dl, 1 */
    TR(0x01f75); DL |= 0x4; /* 0000:1f75 or dl, 4 */
    TR(0x01f78); goto L01fa1; /* 0000:1f78 jmp 0x1fa1 */
L01f7b:
    TR(0x01f7b); /* 0000:1f7b cmp al, 0x4f */
    TR(0x01f7d); if (AL != 0x4f) goto L01fa1; /* 0000:1f7d jne 0x1fa1 */
    TR(0x01f7f); DL |= 0x2; /* 0000:1f7f or dl, 2 */
    TR(0x01f82); DL |= 0x4; /* 0000:1f82 or dl, 4 */
    TR(0x01f85); goto L01fa1; /* 0000:1f85 jmp 0x1fa1 */
L01f88:
    TR(0x01f88); /* 0000:1f88 cmp al, 0x20 */
    TR(0x01f8a); if (AL != 0x20) goto L01f92; /* 0000:1f8a jne 0x1f92 */
    TR(0x01f8c); DL |= 0x10; /* 0000:1f8c or dl, 0x10 */
    TR(0x01f8f); goto L01fa1; /* 0000:1f8f jmp 0x1fa1 */
L01f92:
    TR(0x01f92); /* 0000:1f92 cmp al, 0x1b */
    TR(0x01f94); if (AL != 0x1b) goto L01f9c; /* 0000:1f94 jne 0x1f9c */
    TR(0x01f96); DL |= 0x20; /* 0000:1f96 or dl, 0x20 */
    TR(0x01f99); goto L01fa1; /* 0000:1f99 jmp 0x1fa1 */
L01f9c:
    TR(0x01f9c); DL = AL; /* 0000:1f9c mov dl, al */
    TR(0x01f9e); DL |= 0x80; /* 0000:1f9e or dl, 0x80 */
L01fa1:
    TR(0x01fa1); AL = DL; /* 0000:1fa1 mov al, dl */
    TR(0x01fa3); AH = 0; CF = 0; ZF = 1; /* 0000:1fa3 xor ah, ah */
    TR(0x01fa5); DX = POP(); /* 0000:1fa5 pop dx */
    TR(0x01fa6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:1fa6 ret  */

/* ---- f_0000_1ff8 */
L01ff8:
    TR(0x01ff8); PUSH(DX); /* 0000:1ff8 push dx */
    TR(0x01ff9); AH = 0x3d; /* 0000:1ff9 mov ah, 0x3d */
    TR(0x01ffb); do_int(0x21); /* 0000:1ffb int 0x21 */
    TR(0x01ffd); DX = POP(); /* 0000:1ffd pop dx */
    TR(0x01ffe); if (!CF) goto L02003; /* 0000:1ffe jae 0x2003 */
    TR(0x02000); DX = 0x145e; /* 0000:2000 mov dx, 0x145e */
L02003:
    TR(0x02003); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2003 ret  */

/* ---- f_0000_2004 */
L02004:
    TR(0x02004); PUSH(DX); /* 0000:2004 push dx */
    TR(0x02005); AH = 0x3c; /* 0000:2005 mov ah, 0x3c */
    TR(0x02007); { uint16_t a_ = CX, b_ = 0x20; unsigned r_ = (unsigned)(a_ | b_);   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2007 or cx, 0x20 */
    TR(0x0200a); do_int(0x21); /* 0000:200a int 0x21 */
L0200c:
    TR(0x0200c); DX = POP(); /* 0000:200c pop dx */
    TR(0x0200d); if (!CF) goto L02012; /* 0000:200d jae 0x2012 */
    TR(0x0200f); DX = 0x14a6; /* 0000:200f mov dx, 0x14a6 */
L02012:
    TR(0x02012); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2012 ret  */

/* ---- f_0000_2013 */
L02013:
    TR(0x02013); AH = 0x40; /* 0000:2013 mov ah, 0x40 */
    TR(0x02015); do_int(0x21); /* 0000:2015 int 0x21 */
L02017:
    TR(0x02017); DX = 0x148e; /* 0000:2017 mov dx, 0x148e */
    TR(0x0201a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:201a ret  */

/* ---- f_0000_201b */
L0201b:
    TR(0x0201b); AH = 0x3f; /* 0000:201b mov ah, 0x3f */
    TR(0x0201d); do_int(0x21); /* 0000:201d int 0x21 */
    TR(0x0201f); DX = 0x1476; /* 0000:201f mov dx, 0x1476 */
    TR(0x02022); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2022 ret  */

/* ---- f_0000_2023 */
L02023:
    TR(0x02023); PUSH(DX); /* 0000:2023 push dx */
    TR(0x02024); AH = 0x3e; /* 0000:2024 mov ah, 0x3e */
    TR(0x02026); do_int(0x21); /* 0000:2026 int 0x21 */
L02028:
    TR(0x02028); DX = POP(); /* 0000:2028 pop dx */
    TR(0x02029); if (!CF) goto L0202e; /* 0000:2029 jae 0x202e */
    TR(0x0202b); DX = 0x14bf; /* 0000:202b mov dx, 0x14bf */
L0202e:
    TR(0x0202e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:202e ret  */

/* ---- f_0000_2086 */
L02086:
    TR(0x02086); PUSH(AX); /* 0000:2086 push ax */
    TR(0x02087); PUSH(DS_); /* 0000:2087 push ds */
    TR(0x02088); ES_ = POP(); /* 0000:2088 pop es */
    TR(0x02089); DI = DX; /* 0000:2089 mov di, dx */
    TR(0x0208b); CX = 0xffff; /* 0000:208b mov cx, 0xffff */
    TR(0x0208e); AL = 0x0; /* 0000:208e mov al, 0 */
    TR(0x02090); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2090 repne scasb al, byte ptr es:[di] */
    TR(0x02092); DI--; /* 0000:2092 dec di */
    TR(0x02093); WB(DS_, DI, 0x24); /* 0000:2093 mov byte ptr [di], 0x24 */
    TR(0x02096); AH = 0x9; /* 0000:2096 mov ah, 9 */
    TR(0x02098); do_int(0x21); /* 0000:2098 int 0x21 */
    TR(0x0209a); DX = POP(); /* 0000:209a pop dx */
    TR(0x0209b); DX |= DX; /* 0000:209b or dx, dx */
    TR(0x0209d); if ((uint16_t)DX == 0) goto L02101; /* 0000:209d je 0x2101 */
    TR(0x0209f); /* 0000:209f cmp dl, 2 */
    TR(0x020a2); if (DL != 0x2) goto L020aa; /* 0000:20a2 jne 0x20aa */
    TR(0x020a4); DX = 0x1507; /* 0000:20a4 mov dx, 0x1507 */
    TR(0x020a7); goto L020f6; /* 0000:20a7 jmp 0x20f6 */
L020aa:
    TR(0x020aa); /* 0000:20aa cmp dl, 3 */
    TR(0x020ad); if (DL != 0x3) goto L020b5; /* 0000:20ad jne 0x20b5 */
    TR(0x020af); DX = 0x1519; /* 0000:20af mov dx, 0x1519 */
    TR(0x020b2); goto L020f6; /* 0000:20b2 jmp 0x20f6 */
L020b5:
    TR(0x020b5); /* 0000:20b5 cmp dl, 4 */
    TR(0x020b8); if (DL != 0x4) goto L020c0; /* 0000:20b8 jne 0x20c0 */
    TR(0x020ba); DX = 0x152b; /* 0000:20ba mov dx, 0x152b */
    TR(0x020bd); goto L020f6; /* 0000:20bd jmp 0x20f6 */
L020c0:
    TR(0x020c0); /* 0000:20c0 cmp dl, 5 */
    TR(0x020c3); if (DL != 0x5) goto L020cb; /* 0000:20c3 jne 0x20cb */
    TR(0x020c5); DX = 0x154f; /* 0000:20c5 mov dx, 0x154f */
    TR(0x020c8); goto L020f6; /* 0000:20c8 jmp 0x20f6 */
L020cb:
    TR(0x020cb); /* 0000:20cb cmp dl, 6 */
    TR(0x020ce); if (DL != 0x6) goto L020d6; /* 0000:20ce jne 0x20d6 */
    TR(0x020d0); DX = 0x153d; /* 0000:20d0 mov dx, 0x153d */
    TR(0x020d3); goto L020f6; /* 0000:20d3 jmp 0x20f6 */
L020d6:
    TR(0x020d6); /* 0000:20d6 cmp dl, 0xc */
    TR(0x020d9); if (DL != 0xc) goto L020e1; /* 0000:20d9 jne 0x20e1 */
    TR(0x020db); DX = 0x1560; /* 0000:20db mov dx, 0x1560 */
    TR(0x020de); goto L020f6; /* 0000:20de jmp 0x20f6 */
L020e1:
    TR(0x020e1); PUSH(DX); /* 0000:20e1 push dx */
    TR(0x020e2); DX = 0x1571; /* 0000:20e2 mov dx, 0x1571 */
    TR(0x020e5); AH = 0x9; /* 0000:20e5 mov ah, 9 */
    TR(0x020e7); do_int(0x21); /* 0000:20e7 int 0x21 */
    TR(0x020e9); DX = POP(); /* 0000:20e9 pop dx */
    TR(0x020ea); DI = 0x158c; /* 0000:20ea mov di, 0x158c */
    TR(0x020ed); PUSH(0x20f0); goto L02106; /* 0000:20ed call 0x2106 */
L020f0:
    TR(0x020f0); DI = 0x1590; /* 0000:20f0 mov di, 0x1590 */
    TR(0x020f3); WB(DS_, DI, 0x24); /* 0000:20f3 mov byte ptr [di], 0x24 */
L020f6:
    TR(0x020f6); AH = 0x9; /* 0000:20f6 mov ah, 9 */
    TR(0x020f8); do_int(0x21); /* 0000:20f8 int 0x21 */
    TR(0x020fa); DX = 0x1558; /* 0000:20fa mov dx, 0x1558 */
    TR(0x020fd); AH = 0x9; /* 0000:20fd mov ah, 9 */
    TR(0x020ff); do_int(0x21); /* 0000:20ff int 0x21 */
L02101:
    TR(0x02101); AX = 0x4c01; /* 0000:2101 mov ax, 0x4c01 */
    TR(0x02104); do_int(0x21); /* 0000:2104 int 0x21 */

/* ---- f_0000_2106 */
L02106:
    TR(0x02106); PUSH(CX); /* 0000:2106 push cx */
    TR(0x02107); PUSH(AX); /* 0000:2107 push ax */
    TR(0x02108); PUSH(DI); /* 0000:2108 push di */
    TR(0x02109); CX = 0x4; /* 0000:2109 mov cx, 4 */
L0210c:
    TR(0x0210c); PUSH(CX); /* 0000:210c push cx */
    TR(0x0210d); CL = 0x4; /* 0000:210d mov cl, 4 */
    TR(0x0210f); { uint16_t a_ = DX; unsigned n_ = CL & 0x1f, k_ = n_ % 16;   if (n_) { uint16_t r_ = k_ ? (uint16_t)((a_ << k_) | (a_ >> (16 - k_))) : a_;     DX = r_;   } } /* 0000:210f rol dx, cl */
    TR(0x02111); AL = DL; /* 0000:2111 mov al, dl */
    TR(0x02113); { uint8_t a_ = AL, b_ = 0xf; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   CF = 0; } /* 0000:2113 and al, 0xf */
    TR(0x02115); { uint8_t o_ = AL; int c_ = CF; if ((AL & 0xf) > 9) AL += 6; if (o_ > 0x99 || c_) { AL += 0x60; CF = 1; } else CF = 0; ZF = (AL == 0); SF = AL >> 7; } /* 0000:2115 daa  */
    TR(0x02116); { uint8_t a_ = AL, b_ = 0xf0; unsigned r_ = (unsigned)a_ + b_;   AL = (uint8_t)r_;   CF = (r_ > 0xff); } /* 0000:2116 add al, 0xf0 */
    TR(0x02118); { uint8_t a_ = AL, b_ = 0x40; unsigned r_ = (unsigned)a_ + b_ + CF;   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = (r_ > 0xff); } /* 0000:2118 adc al, 0x40 */
    TR(0x0211a); STOSB(); /* 0000:211a stosb byte ptr es:[di], al */
    TR(0x0211b); CX = POP(); /* 0000:211b pop cx */
    TR(0x0211c); if (--CX) goto L0210c; /* 0000:211c loop 0x210c */
    TR(0x0211e); WB(DS_, DI, 0x0); /* 0000:211e mov byte ptr [di], 0 */
    TR(0x02121); DI = POP(); /* 0000:2121 pop di */
    TR(0x02122); DX = DI; /* 0000:2122 mov dx, di */
    TR(0x02124); AX = POP(); /* 0000:2124 pop ax */
    TR(0x02125); CX = POP(); /* 0000:2125 pop cx */
    TR(0x02126); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2126 ret  */

/* ---- f_0000_212f */
L0212f:
    TR(0x0212f); PUSH(AX); /* 0000:212f push ax */
    TR(0x02130); AX = 0x1770; /* 0000:2130 mov ax, 0x1770 */
    TR(0x02133); WW(DS_, 0x1592, AX); /* 0000:2133 mov word ptr [0x1592], ax */
    TR(0x02136); AX = 0x4; /* 0000:2136 mov ax, 4 */
    TR(0x02139); WW(DS_, 0x1596, AX); /* 0000:2139 mov word ptr [0x1596], ax */
    TR(0x0213c); PUSH(0x213f); goto L02160; /* 0000:213c call 0x2160 */
L0213f:
    TR(0x0213f); AX = POP(); /* 0000:213f pop ax */
    TR(0x02140); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2140 ret  */

/* ---- f_0000_2141 */
L02141:
    TR(0x02141); WW(DS_, 0x1592, 0xbb8); /* 0000:2141 mov word ptr [0x1592], 0xbb8 */
    TR(0x02147); WW(DS_, 0x1596, 0x4); /* 0000:2147 mov word ptr [0x1596], 4 */
    TR(0x0214d); PUSH(0x2150); goto L02160; /* 0000:214d call 0x2160 */
L02150:
    TR(0x02150); WW(DS_, 0x1592, 0x7d0); /* 0000:2150 mov word ptr [0x1592], 0x7d0 */
    TR(0x02156); WW(DS_, 0x1596, 0x4); /* 0000:2156 mov word ptr [0x1596], 4 */
    TR(0x0215c); PUSH(0x215f); goto L02160; /* 0000:215c call 0x2160 */
L0215f:
    TR(0x0215f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:215f ret  */

/* ---- f_0000_2160 */
L02160:
    TR(0x02160); PUSH(AX); /* 0000:2160 push ax */
    TR(0x02161); PUSH(BX); /* 0000:2161 push bx */
    TR(0x02162); AL = io_in(0x61); /* 0000:2162 in al, 0x61 */
    TR(0x02164); AL |= 0x3; /* 0000:2164 or al, 3 */
    TR(0x02166); io_out(0x61, AL); /* 0000:2166 out 0x61, al */
    TR(0x02168); AL = 0xb6; /* 0000:2168 mov al, 0xb6 */
    TR(0x0216a); io_out(0x43, AL); /* 0000:216a out 0x43, al */
    TR(0x0216c); BX = RW(DS_, 0x1592); /* 0000:216c mov bx, word ptr [0x1592] */
    TR(0x02170); AL = BL; /* 0000:2170 mov al, bl */
    TR(0x02172); io_out(0x42, AL); /* 0000:2172 out 0x42, al */
    TR(0x02174); AL = BH; /* 0000:2174 mov al, bh */
    TR(0x02176); io_out(0x42, AL); /* 0000:2176 out 0x42, al */
    TR(0x02178); PUSH(0x217b); goto L0219a; /* 0000:2178 call 0x219a */
L0217b:
    TR(0x0217b); AL = io_in(0x61); /* 0000:217b in al, 0x61 */
    TR(0x0217d); { uint8_t a_ = AL, b_ = 0xfc; unsigned r_ = (unsigned)(a_ & b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:217d and al, 0xfc */
    TR(0x0217f); io_out(0x61, AL); /* 0000:217f out 0x61, al */
    TR(0x02181); BX = POP(); /* 0000:2181 pop bx */
    TR(0x02182); AX = POP(); /* 0000:2182 pop ax */
    TR(0x02183); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2183 ret  */

/* ---- f_0000_2184 */
L02184:
    TR(0x02184); PUSH(AX); /* 0000:2184 push ax */
    TR(0x02185); PUSH(CX); /* 0000:2185 push cx */
    TR(0x02186); PUSH(DX); /* 0000:2186 push dx */
    TR(0x02187); DX = 0x201; /* 0000:2187 mov dx, 0x201 */
    TR(0x0218a); CX = 0x1f4; /* 0000:218a mov cx, 0x1f4 */
L0218d:
    TR(0x0218d); AL = io_in(DX); /* 0000:218d in al, dx */
    TR(0x0218e); AL &= 0x30; /* 0000:218e and al, 0x30 */
    TR(0x02190); { uint8_t a_ = AL, b_ = 0x30; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2190 cmp al, 0x30 */
    TR(0x02192); if (!ZF) goto L0218d; /* 0000:2192 jne 0x218d */
L02194:
    TR(0x02194); if (--CX) goto L0218d; /* 0000:2194 loop 0x218d */
L02196:
    TR(0x02196); DX = POP(); /* 0000:2196 pop dx */
    TR(0x02197); CX = POP(); /* 0000:2197 pop cx */
    TR(0x02198); AX = POP(); /* 0000:2198 pop ax */
    TR(0x02199); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2199 ret  */

/* ---- f_0000_219a */
L0219a:
    TR(0x0219a); PUSH(AX); /* 0000:219a push ax */
    TR(0x0219b); PUSH(BX); /* 0000:219b push bx */
    TR(0x0219c); PUSH(CX); /* 0000:219c push cx */
    TR(0x0219d); PUSH(DX); /* 0000:219d push dx */
    TR(0x0219e); BX = RW(DS_, 0x1596); /* 0000:219e mov bx, word ptr [0x1596] */
    TR(0x021a2); AH = 0x0; /* 0000:21a2 mov ah, 0 */
    TR(0x021a4); do_int(0x1a); /* 0000:21a4 int 0x1a */
L021a6:
    TR(0x021a6); { uint16_t a_ = BX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:21a6 add bx, dx */
    TR(0x021a8); if (!CF) goto L021c1; /* 0000:21a8 jae 0x21c1 */
L021aa:
    TR(0x021aa); AH = 0x1; /* 0000:21aa mov ah, 1 */
    TR(0x021ac); do_int(0x16); /* 0000:21ac int 0x16 */
    TR(0x021ae); if (ZF) goto L021b7; /* 0000:21ae je 0x21b7 */
    TR(0x021b0); AH = 0x0; /* 0000:21b0 mov ah, 0 */
    TR(0x021b2); do_int(0x16); /* 0000:21b2 int 0x16 */
    TR(0x021b4); goto L021d6; /* 0000:21b4 jmp 0x21d6 */
L021b7:
    TR(0x021b7); AH = 0x0; /* 0000:21b7 mov ah, 0 */
    TR(0x021b9); do_int(0x1a); /* 0000:21b9 int 0x1a */
    TR(0x021bb); { uint16_t a_ = DX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:21bb cmp dx, bx */
    TR(0x021bd); if (!ZF && SF == OF) goto L021aa; /* 0000:21bd jg 0x21aa */
    TR(0x021bf); goto L021d6; /* 0000:21bf jmp 0x21d6 */
L021c1:
    TR(0x021c1); AH = 0x1; /* 0000:21c1 mov ah, 1 */
    TR(0x021c3); do_int(0x16); /* 0000:21c3 int 0x16 */
L021c5:
    TR(0x021c5); if (ZF) goto L021ce; /* 0000:21c5 je 0x21ce */
L021c7:
    TR(0x021c7); AH = 0x0; /* 0000:21c7 mov ah, 0 */
    TR(0x021c9); do_int(0x16); /* 0000:21c9 int 0x16 */
L021cb:
    TR(0x021cb); goto L021d6; /* 0000:21cb jmp 0x21d6 */
L021ce:
    TR(0x021ce); AH = 0x0; /* 0000:21ce mov ah, 0 */
    TR(0x021d0); do_int(0x1a); /* 0000:21d0 int 0x1a */
L021d2:
    TR(0x021d2); { uint16_t a_ = DX, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = ((r_ >> 16) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:21d2 cmp dx, bx */
    TR(0x021d4); if (SF != OF) goto L021c1; /* 0000:21d4 jl 0x21c1 */
L021d6:
    TR(0x021d6); DX = POP(); /* 0000:21d6 pop dx */
    TR(0x021d7); CX = POP(); /* 0000:21d7 pop cx */
    TR(0x021d8); BX = POP(); /* 0000:21d8 pop bx */
    TR(0x021d9); AX = POP(); /* 0000:21d9 pop ax */
    TR(0x021da); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:21da ret  */

/* ---- f_0000_21db */
L021db:
    TR(0x021db); WW(DS_, 0x1596, 0x5c); /* 0000:21db mov word ptr [0x1596], 0x5c */
    TR(0x021e1); PUSH(0x21e4); goto L0219a; /* 0000:21e1 call 0x219a */
L021e4:
    TR(0x021e4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:21e4 ret  */

/* ---- f_0000_21e5 */
L021e5:
    TR(0x021e5); WW(DS_, 0x1596, 0x3c); /* 0000:21e5 mov word ptr [0x1596], 0x3c */
    TR(0x021eb); PUSH(0x21ee); goto L0219a; /* 0000:21eb call 0x219a */
L021ee:
    TR(0x021ee); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:21ee ret  */

/* ---- f_0000_21ef */
L021ef:
    TR(0x021ef); WW(DS_, 0x1596, 0x2); /* 0000:21ef mov word ptr [0x1596], 2 */
    TR(0x021f5); PUSH(0x21f8); goto L0219a; /* 0000:21f5 call 0x219a */
L021f8:
    TR(0x021f8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:21f8 ret  */

/* ---- f_0000_228c */
L0228c:
    TR(0x0228c); PUSH(AX); /* 0000:228c push ax */
    TR(0x0228d); PUSH(BX); /* 0000:228d push bx */
    TR(0x0228e); PUSH(CX); /* 0000:228e push cx */
    TR(0x0228f); PUSH(DX); /* 0000:228f push dx */
    TR(0x02290); PUSH(SI); /* 0000:2290 push si */
    TR(0x02291); PUSH(DI); /* 0000:2291 push di */
    TR(0x02292); IF_ = 0; /* 0000:2292 cli  */
    TR(0x02293); AL = 0x24; /* 0000:2293 mov al, 0x24 */
    TR(0x02295); AH = 0x35; /* 0000:2295 mov ah, 0x35 */
    TR(0x02297); do_int(0x21); /* 0000:2297 int 0x21 */
L02299:
    TR(0x02299); WW(CS_, 0x212b, BX); /* 0000:2299 mov word ptr cs:[0x212b], bx */
    TR(0x0229e); WW(CS_, 0x212d, ES_); /* 0000:229e mov word ptr cs:[0x212d], es */
    TR(0x022a3); DX = 0x22b7; /* 0000:22a3 mov dx, 0x22b7 */
    TR(0x022a6); PUSH(DS_); /* 0000:22a6 push ds */
    TR(0x022a7); PUSH(CS_); /* 0000:22a7 push cs */
    TR(0x022a8); DS_ = POP(); /* 0000:22a8 pop ds */
    TR(0x022a9); AX = 0x2524; /* 0000:22a9 mov ax, 0x2524 */
    TR(0x022ac); do_int(0x21); /* 0000:22ac int 0x21 */
L022ae:
    TR(0x022ae); DS_ = POP(); /* 0000:22ae pop ds */
    TR(0x022af); IF_ = 1; /* 0000:22af sti  */
L022b0:
    TR(0x022b0); DI = POP(); /* 0000:22b0 pop di */
L022b1:
    TR(0x022b1); SI = POP(); /* 0000:22b1 pop si */
    TR(0x022b2); DX = POP(); /* 0000:22b2 pop dx */
    TR(0x022b3); CX = POP(); /* 0000:22b3 pop cx */
    TR(0x022b4); BX = POP(); /* 0000:22b4 pop bx */
    TR(0x022b5); AX = POP(); /* 0000:22b5 pop ax */
    TR(0x022b6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:22b6 ret  */

/* ---- f_0000_230e */
L0230e:
    TR(0x0230e); PUSH(AX); /* 0000:230e push ax */
    TR(0x0230f); PUSH(DX); /* 0000:230f push dx */
    TR(0x02310); PUSH(DS_); /* 0000:2310 push ds */
    TR(0x02311); DX = RW(CS_, 0x212b); /* 0000:2311 mov dx, word ptr cs:[0x212b] */
    TR(0x02316); AX = RW(CS_, 0x212d); /* 0000:2316 mov ax, word ptr cs:[0x212d] */
    TR(0x0231a); DS_ = AX; /* 0000:231a mov ds, ax */
    TR(0x0231c); AX = 0x2524; /* 0000:231c mov ax, 0x2524 */
    TR(0x0231f); do_int(0x21); /* 0000:231f int 0x21 */
L02321:
    TR(0x02321); DS_ = POP(); /* 0000:2321 pop ds */
    TR(0x02322); DX = POP(); /* 0000:2322 pop dx */
    TR(0x02323); AX = POP(); /* 0000:2323 pop ax */
    TR(0x02324); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2324 ret  */

/* ---- f_0000_2325 */
L02325:
    TR(0x02325); PUSH(ES_); /* 0000:2325 push es */
    TR(0x02326); PUSH(AX); /* 0000:2326 push ax */
    TR(0x02327); AX = 0xfe00; /* 0000:2327 mov ax, 0xfe00 */
    TR(0x0232a); ES_ = AX; /* 0000:232a mov es, ax */
    TR(0x0232c); AL = RB(ES_, 0x1ffe); /* 0000:232c mov al, byte ptr es:[0x1ffe] */
    TR(0x02330); WB(DS_, 0x1598, 0x0); /* 0000:2330 mov byte ptr [0x1598], 0 */
    TR(0x02335); { uint8_t a_ = AL, b_ = 0xfc; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2335 cmp al, 0xfc */
    TR(0x02337); if (!ZF) goto L0233e; /* 0000:2337 jne 0x233e */
L02339:
    TR(0x02339); WB(DS_, 0x1598, 0x1); /* 0000:2339 mov byte ptr [0x1598], 1 */
L0233e:
    TR(0x0233e); AX = POP(); /* 0000:233e pop ax */
    TR(0x0233f); ES_ = POP(); /* 0000:233f pop es */
    TR(0x02340); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2340 ret  */

/* ---- f_0000_2341 */
L02341:
    TR(0x02341); PUSH(AX); /* 0000:2341 push ax */
    TR(0x02342); PUSH(BX); /* 0000:2342 push bx */
    TR(0x02343); AH = 0x0; /* 0000:2343 mov ah, 0 */
    TR(0x02345); AL = CH; /* 0000:2345 mov al, ch */
    TR(0x02347); AX >>= 1; /* 0000:2347 shr ax, 1 */
    TR(0x02349); BX = 0x50; /* 0000:2349 mov bx, 0x50 */
    TR(0x0234c); { uint32_t p_ = (uint32_t)AX * BX; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 0000:234c mul bx */
    TR(0x0234e); CH = 0x0; /* 0000:234e mov ch, 0 */
    TR(0x02350); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:2350 add ax, cx */
    TR(0x02352); CX = AX; /* 0000:2352 mov cx, ax */
    TR(0x02354); BX = POP(); /* 0000:2354 pop bx */
    TR(0x02355); AX = POP(); /* 0000:2355 pop ax */
    TR(0x02356); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2356 ret  */

/* ---- f_0000_2357 */
L02357:
    TR(0x02357); VH(0x02357); AX = 0xb800; /* 0000:2357 mov ax, 0xb800 */
    TR(0x0235a); ES_ = AX; /* 0000:235a mov es, ax */
    TR(0x0235c); CX = RW(CS_, 0x29); /* 0000:235c mov cx, word ptr cs:[0x29] */
    TR(0x02361); BX = 0x0; /* 0000:2361 mov bx, 0 */
L02364:
    TR(0x02364); LODSB(DS_); /* 0000:2364 lodsb al, byte ptr [si] */
    TR(0x02365); AH = AL; /* 0000:2365 mov ah, al */
    TR(0x02367); AL &= 0xc0; /* 0000:2367 and al, 0xc0 */
    TR(0x02369); /* 0000:2369 cmp al, 0xc0 */
    TR(0x0236b); if (AL != 0xc0) goto L0237b; /* 0000:236b jne 0x237b */
L0236d:
    TR(0x0236d); AH &= 0x3f; /* 0000:236d and ah, 0x3f */
    TR(0x02370); CX--; /* 0000:2370 dec cx */
    TR(0x02371); LODSB(DS_); /* 0000:2371 lodsb al, byte ptr [si] */
L02372:
    TR(0x02372); STOSB(); /* 0000:2372 stosb byte ptr es:[di], al */
    TR(0x02373); BX++; /* 0000:2373 inc bx */
    TR(0x02374); AH--; /* 0000:2374 dec ah */
    TR(0x02376); if ((uint8_t)AH != 0) goto L02372; /* 0000:2376 jne 0x2372 */
L02378:
    TR(0x02378); goto L0237f; /* 0000:2378 jmp 0x237f */
L0237b:
    TR(0x0237b); AL = AH; /* 0000:237b mov al, ah */
    TR(0x0237d); STOSB(); /* 0000:237d stosb byte ptr es:[di], al */
    TR(0x0237e); BX++; /* 0000:237e inc bx */
L0237f:
    TR(0x0237f); PUSH(0x2382); goto L02385; /* 0000:237f call 0x2385 */
L02382:
    TR(0x02382); if (--CX) goto L02364; /* 0000:2382 loop 0x2364 */
L02384:
    TR(0x02384); VH(0x02384); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2384 ret  */

/* ---- f_0000_2385 */
L02385:
    TR(0x02385); { uint16_t a_ = BX, b_ = 0x50; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2385 cmp bx, 0x50 */
    TR(0x02388); if (!ZF) goto L023a0; /* 0000:2388 jne 0x23a0 */
L0238a:
    TR(0x0238a); { uint8_t a_ = RB(CS_, 0x2b), b_ = 0x1; unsigned r_ = (unsigned)(a_ ^ b_);   WB(CS_, 0x2b, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 0000:238a xor byte ptr cs:[0x2b], 1 */
    TR(0x02390); if (ZF) goto L02399; /* 0000:2390 je 0x2399 */
L02392:
    TR(0x02392); { uint16_t a_ = DI, b_ = 0x1fb0; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:2392 add di, 0x1fb0 */
    TR(0x02396); goto L0239d; /* 0000:2396 jmp 0x239d */
L02399:
    TR(0x02399); { uint16_t a_ = DI, b_ = 0x2000; unsigned r_ = (unsigned)a_ - b_;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2399 sub di, 0x2000 */
L0239d:
    TR(0x0239d); BX = 0x0; /* 0000:239d mov bx, 0 */
L023a0:
    TR(0x023a0); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:23a0 ret  */

/* ---- f_0000_23a1 */
L023a1:
    TR(0x023a1); PUSH(DS_); /* 0000:23a1 push ds */
    TR(0x023a2); AX = SEG(0x9e2); /* 0000:23a2 mov ax, 0x9e2 */
    TR(0x023a5); DS_ = AX; /* 0000:23a5 mov ds, ax */
    TR(0x023a7); WB(CS_, 0x2b, 0x0); /* 0000:23a7 mov byte ptr cs:[0x2b], 0 */
    TR(0x023ad); AX = RW(DS_, 0x8490); /* 0000:23ad mov ax, word ptr [0x8490] */
    TR(0x023b0); WW(CS_, 0x29, AX); /* 0000:23b0 mov word ptr cs:[0x29], ax */
    TR(0x023b4); SI = 0x8492; /* 0000:23b4 mov si, 0x8492 */
    TR(0x023b7); DI = 0x0; /* 0000:23b7 mov di, 0 */
    TR(0x023ba); WB(CS_, 0x2b, 0x0); /* 0000:23ba mov byte ptr cs:[0x2b], 0 */
    TR(0x023c0); PUSH(0x23c3); goto L02357; /* 0000:23c0 call 0x2357 */
L023c3:
    TR(0x023c3); DS_ = POP(); /* 0000:23c3 pop ds */
    TR(0x023c4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:23c4 ret  */

/* ---- f_0000_23c5 */
L023c5:
    TR(0x023c5); PUSH(DS_); /* 0000:23c5 push ds */
    TR(0x023c6); AX = SEG(0x9e2); /* 0000:23c6 mov ax, 0x9e2 */
    TR(0x023c9); DS_ = AX; /* 0000:23c9 mov ds, ax */
    TR(0x023cb); WB(CS_, 0x2b, 0x0); /* 0000:23cb mov byte ptr cs:[0x2b], 0 */
    TR(0x023d1); AX = RW(DS_, 0xc130); /* 0000:23d1 mov ax, word ptr [0xc130] */
    TR(0x023d4); WW(CS_, 0x29, AX); /* 0000:23d4 mov word ptr cs:[0x29], ax */
    TR(0x023d8); SI = 0xc132; /* 0000:23d8 mov si, 0xc132 */
    TR(0x023db); DI = 0x0; /* 0000:23db mov di, 0 */
    TR(0x023de); WB(CS_, 0x2b, 0x0); /* 0000:23de mov byte ptr cs:[0x2b], 0 */
    TR(0x023e4); PUSH(0x23e7); goto L02357; /* 0000:23e4 call 0x2357 */
L023e7:
    TR(0x023e7); DS_ = POP(); /* 0000:23e7 pop ds */
    TR(0x023e8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:23e8 ret  */

/* ---- f_0000_23e9 */
L023e9:
    TR(0x023e9); PUSH(DS_); /* 0000:23e9 push ds */
    TR(0x023ea); AX = SEG(0x9e2); /* 0000:23ea mov ax, 0x9e2 */
    TR(0x023ed); DS_ = AX; /* 0000:23ed mov ds, ax */
    TR(0x023ef); WB(CS_, 0x2b, 0x0); /* 0000:23ef mov byte ptr cs:[0x2b], 0 */
    TR(0x023f5); AX = RW(DS_, 0x9f90); /* 0000:23f5 mov ax, word ptr [0x9f90] */
    TR(0x023f8); WW(CS_, 0x29, AX); /* 0000:23f8 mov word ptr cs:[0x29], ax */
    TR(0x023fc); SI = 0x9f92; /* 0000:23fc mov si, 0x9f92 */
    TR(0x023ff); WB(CS_, 0x2b, 0x1); /* 0000:23ff mov byte ptr cs:[0x2b], 1 */
    TR(0x02405); DI = 0x2af0; /* 0000:2405 mov di, 0x2af0 */
    TR(0x02408); PUSH(0x240b); goto L02357; /* 0000:2408 call 0x2357 */
L0240b:
    TR(0x0240b); DS_ = POP(); /* 0000:240b pop ds */
    TR(0x0240c); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:240c ret  */

/* ---- f_0000_240d */
L0240d:
    TR(0x0240d); VH(0x0240d); PUSH(AX); /* 0000:240d push ax */
    TR(0x0240e); PUSH(BX); /* 0000:240e push bx */
    TR(0x0240f); PUSH(CX); /* 0000:240f push cx */
    TR(0x02410); PUSH(DI); /* 0000:2410 push di */
    TR(0x02411); PUSH(ES_); /* 0000:2411 push es */
    TR(0x02412); AX = 0xb800; /* 0000:2412 mov ax, 0xb800 */
    TR(0x02415); ES_ = AX; /* 0000:2415 mov es, ax */
    TR(0x02417); DI = 0x0; /* 0000:2417 mov di, 0 */
    TR(0x0241a); CX = 0xb40; /* 0000:241a mov cx, 0xb40 */
    TR(0x0241d); AL = 0x0; /* 0000:241d mov al, 0 */
L0241f:
    TR(0x0241f); while (CX) { STOSB(); CX--; } /* 0000:241f rep stosb byte ptr es:[di], al */
L02421:
    TR(0x02421); DI = 0x2000; /* 0000:2421 mov di, 0x2000 */
    TR(0x02424); CX = 0xaf0; /* 0000:2424 mov cx, 0xaf0 */
L02427:
    TR(0x02427); while (CX) { STOSB(); CX--; } /* 0000:2427 rep stosb byte ptr es:[di], al */
L02429:
    TR(0x02429); ES_ = POP(); /* 0000:2429 pop es */
    TR(0x0242a); DI = POP(); /* 0000:242a pop di */
    TR(0x0242b); CX = POP(); /* 0000:242b pop cx */
    TR(0x0242c); BX = POP(); /* 0000:242c pop bx */
    TR(0x0242d); AX = POP(); /* 0000:242d pop ax */
    TR(0x0242e); VH(0x0242e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:242e ret  */

/* ---- f_0000_242f */
L0242f:
    TR(0x0242f); PUSH(AX); /* 0000:242f push ax */
    TR(0x02430); PUSH(BX); /* 0000:2430 push bx */
    TR(0x02431); PUSH(CX); /* 0000:2431 push cx */
    TR(0x02432); PUSH(DI); /* 0000:2432 push di */
    TR(0x02433); PUSH(SI); /* 0000:2433 push si */
    TR(0x02434); PUSH(0x2437); goto L0250a; /* 0000:2434 call 0x250a */
L02437:
    TR(0x02437); AX = SEG(0x1767); /* 0000:2437 mov ax, 0x1767 */
    TR(0x0243a); DS_ = AX; /* 0000:243a mov ds, ax */
    TR(0x0243c); BX = RW(CS_, 0x3c); /* 0000:243c mov bx, word ptr cs:[0x3c] */
    TR(0x02441); CH = RB(CS_, (uint16_t)(BX + 0x7c)); /* 0000:2441 mov ch, byte ptr cs:[bx + 0x7c] */
    TR(0x02446); CL = RB(CS_, (uint16_t)(BX + 0x6c)); /* 0000:2446 mov cl, byte ptr cs:[bx + 0x6c] */
    TR(0x0244b); PUSH(0x244e); goto L02341; /* 0000:244b call 0x2341 */
L0244e:
    TR(0x0244e); AX = 0xb800; /* 0000:244e mov ax, 0xb800 */
    TR(0x02451); ES_ = AX; /* 0000:2451 mov es, ax */
    TR(0x02453); DI = CX; /* 0000:2453 mov di, cx */
    TR(0x02455); PUSH(DI); /* 0000:2455 push di */
    TR(0x02456); BX = 0; /* 0000:2456 xor bx, bx */
    TR(0x02458); AL = RB(CS_, 0x10); /* 0000:2458 mov al, byte ptr cs:[0x10] */
    TR(0x0245c); /* 0000:245c cmp byte ptr cs:[0x40], 0 */
    TR(0x02462); if (RB(CS_, 0x40) == 0x0) goto L02468; /* 0000:2462 je 0x2468 */
L02464:
    TR(0x02464); AL = RB(CS_, 0x11); /* 0000:2464 mov al, byte ptr cs:[0x11] */
L02468:
    TR(0x02468); WB(DS_, 0x159a, AL); /* 0000:2468 mov byte ptr [0x159a], al */
    TR(0x0246b); WB(DS_, 0x159b, AL); /* 0000:246b mov byte ptr [0x159b], al */
    TR(0x0246e); WB(DS_, 0x159c, AL); /* 0000:246e mov byte ptr [0x159c], al */
    TR(0x02471); CL = 0x2; /* 0000:2471 mov cl, 2 */
    TR(0x02473); { uint8_t a_ = RB(DS_, 0x159c); unsigned n_ = CL & 0x1f; WB(DS_, 0x159c, (uint8_t)((unsigned)a_ << n_)); } /* 0000:2473 shl byte ptr [0x159c], cl */
    TR(0x02477); WB(DS_, 0x159c, (uint8_t)(RB(DS_, 0x159c) | AL)); /* 0000:2477 or byte ptr [0x159c], al */
    TR(0x0247b); CL = 0x2; /* 0000:247b mov cl, 2 */
    TR(0x0247d); { uint8_t a_ = RB(DS_, 0x159b); unsigned n_ = CL & 0x1f; WB(DS_, 0x159b, (uint8_t)((unsigned)a_ << n_)); } /* 0000:247d shl byte ptr [0x159b], cl */
    TR(0x02481); WB(DS_, 0x159b, (uint8_t)(RB(DS_, 0x159b) | AL)); /* 0000:2481 or byte ptr [0x159b], al */
    TR(0x02485); CL = 0x4; /* 0000:2485 mov cl, 4 */
    TR(0x02487); { uint8_t a_ = RB(DS_, 0x159b); unsigned n_ = CL & 0x1f; WB(DS_, 0x159b, (uint8_t)((unsigned)a_ << n_)); } /* 0000:2487 shl byte ptr [0x159b], cl */
    TR(0x0248b); AL = RB(DS_, 0x159a); /* 0000:248b mov al, byte ptr [0x159a] */
    TR(0x0248e); CL = 0x2; /* 0000:248e mov cl, 2 */
    TR(0x02490); AL <<= (CL & 0x1f); /* 0000:2490 shl al, cl */
    TR(0x02492); AL |= RB(DS_, 0x159a); /* 0000:2492 or al, byte ptr [0x159a] */
    TR(0x02496); AL <<= (CL & 0x1f); /* 0000:2496 shl al, cl */
    TR(0x02498); AL |= RB(DS_, 0x159a); /* 0000:2498 or al, byte ptr [0x159a] */
    TR(0x0249c); AL <<= (CL & 0x1f); /* 0000:249c shl al, cl */
    TR(0x0249e); AL |= RB(DS_, 0x159a); /* 0000:249e or al, byte ptr [0x159a] */
    TR(0x024a2); WB(DS_, 0x159a, AL); /* 0000:24a2 mov byte ptr [0x159a], al */
    TR(0x024a5); CX = 0xa; /* 0000:24a5 mov cx, 0xa */
L024a8:
    TR(0x024a8); AL = RB(ES_, DI); /* 0000:24a8 mov al, byte ptr es:[di] */
    TR(0x024ab); AL &= 0xf; /* 0000:24ab and al, 0xf */
    TR(0x024ad); AL |= RB(DS_, 0x159b); /* 0000:24ad or al, byte ptr [0x159b] */
    TR(0x024b1); WB(ES_, DI, AL); /* 0000:24b1 mov byte ptr es:[di], al */
    TR(0x024b4); AL = RB(ES_, (uint16_t)(DI + 0x2000)); /* 0000:24b4 mov al, byte ptr es:[di + 0x2000] */
    TR(0x024b9); AL &= 0xf; /* 0000:24b9 and al, 0xf */
    TR(0x024bb); AL |= RB(DS_, 0x159b); /* 0000:24bb or al, byte ptr [0x159b] */
    TR(0x024bf); WB(ES_, (uint16_t)(DI + 0x2000), AL); /* 0000:24bf mov byte ptr es:[di + 0x2000], al */
    TR(0x024c4); AL = RB(ES_, (uint16_t)(DI + 0x6)); /* 0000:24c4 mov al, byte ptr es:[di + 6] */
    TR(0x024c8); AL &= 0xf0; /* 0000:24c8 and al, 0xf0 */
    TR(0x024ca); AL |= RB(DS_, 0x159c); /* 0000:24ca or al, byte ptr [0x159c] */
    TR(0x024ce); WB(ES_, (uint16_t)(DI + 0x6), AL); /* 0000:24ce mov byte ptr es:[di + 6], al */
    TR(0x024d2); AL = RB(ES_, (uint16_t)(DI + 0x2006)); /* 0000:24d2 mov al, byte ptr es:[di + 0x2006] */
    TR(0x024d7); AL &= 0xf0; /* 0000:24d7 and al, 0xf0 */
    TR(0x024d9); AL |= RB(DS_, 0x159c); /* 0000:24d9 or al, byte ptr [0x159c] */
    TR(0x024dd); WB(ES_, (uint16_t)(DI + 0x2006), AL); /* 0000:24dd mov byte ptr es:[di + 0x2006], al */
    TR(0x024e2); { uint16_t a_ = DI, b_ = 0x50; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:24e2 add di, 0x50 */
    TR(0x024e5); if (--CX) goto L024a8; /* 0000:24e5 loop 0x24a8 */
L024e7:
    TR(0x024e7); DI = POP(); /* 0000:24e7 pop di */
    TR(0x024e8); AH = RB(DS_, 0x159a); /* 0000:24e8 mov ah, byte ptr [0x159a] */
    TR(0x024ec); CX = 0x7; /* 0000:24ec mov cx, 7 */
L024ef:
    TR(0x024ef); WB(ES_, DI, AH); /* 0000:24ef mov byte ptr es:[di], ah */
    TR(0x024f2); WB(ES_, (uint16_t)(DI + 0x2000), AH); /* 0000:24f2 mov byte ptr es:[di + 0x2000], ah */
    TR(0x024f7); WB(ES_, (uint16_t)(DI + 0x320), AH); /* 0000:24f7 mov byte ptr es:[di + 0x320], ah */
    TR(0x024fc); WB(ES_, (uint16_t)(DI + 0x2320), AH); /* 0000:24fc mov byte ptr es:[di + 0x2320], ah */
    TR(0x02501); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2501 inc di */
    TR(0x02502); if (--CX) goto L024ef; /* 0000:2502 loop 0x24ef */
L02504:
    TR(0x02504); SI = POP(); /* 0000:2504 pop si */
    TR(0x02505); DI = POP(); /* 0000:2505 pop di */
    TR(0x02506); CX = POP(); /* 0000:2506 pop cx */
    TR(0x02507); BX = POP(); /* 0000:2507 pop bx */
    TR(0x02508); AX = POP(); /* 0000:2508 pop ax */
    TR(0x02509); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2509 ret  */

/* ---- f_0000_250a */
L0250a:
    TR(0x0250a); PUSH(AX); /* 0000:250a push ax */
    TR(0x0250b); PUSH(BX); /* 0000:250b push bx */
    TR(0x0250c); PUSH(CX); /* 0000:250c push cx */
    TR(0x0250d); PUSH(DX); /* 0000:250d push dx */
    TR(0x0250e); PUSH(SI); /* 0000:250e push si */
    TR(0x0250f); PUSH(DI); /* 0000:250f push di */
    TR(0x02510); PUSH(DS_); /* 0000:2510 push ds */
    TR(0x02511); PUSH(ES_); /* 0000:2511 push es */
    TR(0x02512); AX = SEG(0x1767); /* 0000:2512 mov ax, 0x1767 */
    TR(0x02515); DS_ = AX; /* 0000:2515 mov ds, ax */
    TR(0x02517); BX = RW(CS_, 0x3c); /* 0000:2517 mov bx, word ptr cs:[0x3c] */
    TR(0x0251c); CH = RB(CS_, (uint16_t)(BX + 0x7c)); /* 0000:251c mov ch, byte ptr cs:[bx + 0x7c] */
    TR(0x02521); CL = RB(CS_, (uint16_t)(BX + 0x6c)); /* 0000:2521 mov cl, byte ptr cs:[bx + 0x6c] */
    TR(0x02526); PUSH(0x2529); goto L02341; /* 0000:2526 call 0x2341 */
L02529:
    TR(0x02529); SI = CX; /* 0000:2529 mov si, cx */
    TR(0x0252b); AX = 0xb800; /* 0000:252b mov ax, 0xb800 */
    TR(0x0252e); DS_ = AX; /* 0000:252e mov ds, ax */
    TR(0x02530); AX = SEG(0x1767); /* 0000:2530 mov ax, 0x1767 */
    TR(0x02533); ES_ = AX; /* 0000:2533 mov es, ax */
    TR(0x02535); DI = 0xea2; /* 0000:2535 mov di, 0xea2 */
    TR(0x02538); PUSH(SI); /* 0000:2538 push si */
    TR(0x02539); BX = 0xb; /* 0000:2539 mov bx, 0xb */
L0253c:
    TR(0x0253c); PUSH(SI); /* 0000:253c push si */
    TR(0x0253d); CX = 0x7; /* 0000:253d mov cx, 7 */
L02540:
    TR(0x02540); REP_MOVSB(DS_); /* 0000:2540 rep movsb byte ptr es:[di], byte ptr [si] */
L02542:
    TR(0x02542); SI = POP(); /* 0000:2542 pop si */
    TR(0x02543); SI += 0x50; /* 0000:2543 add si, 0x50 */
    TR(0x02546); BX--; /* 0000:2546 dec bx */
    TR(0x02547); /* 0000:2547 cmp bx, 0 */
    TR(0x0254a); if (BX != 0x0) goto L0253c; /* 0000:254a jne 0x253c */
L0254c:
    TR(0x0254c); SI = POP(); /* 0000:254c pop si */
    TR(0x0254d); SI += 0x2000; /* 0000:254d add si, 0x2000 */
    TR(0x02551); BX = 0xb; /* 0000:2551 mov bx, 0xb */
L02554:
    TR(0x02554); PUSH(SI); /* 0000:2554 push si */
    TR(0x02555); CX = 0x7; /* 0000:2555 mov cx, 7 */
L02558:
    TR(0x02558); REP_MOVSB(DS_); /* 0000:2558 rep movsb byte ptr es:[di], byte ptr [si] */
L0255a:
    TR(0x0255a); SI = POP(); /* 0000:255a pop si */
    TR(0x0255b); { uint16_t a_ = SI, b_ = 0x50; unsigned r_ = (unsigned)a_ + b_;   SI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:255b add si, 0x50 */
    TR(0x0255e); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:255e dec bx */
    TR(0x0255f); if (!ZF) goto L02554; /* 0000:255f jne 0x2554 */
L02561:
    TR(0x02561); ES_ = POP(); /* 0000:2561 pop es */
    TR(0x02562); DS_ = POP(); /* 0000:2562 pop ds */
    TR(0x02563); DI = POP(); /* 0000:2563 pop di */
    TR(0x02564); SI = POP(); /* 0000:2564 pop si */
    TR(0x02565); DX = POP(); /* 0000:2565 pop dx */
    TR(0x02566); CX = POP(); /* 0000:2566 pop cx */
    TR(0x02567); BX = POP(); /* 0000:2567 pop bx */
    TR(0x02568); AX = POP(); /* 0000:2568 pop ax */
    TR(0x02569); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2569 ret  */

/* ---- f_0000_256a */
L0256a:
    TR(0x0256a); PUSH(AX); /* 0000:256a push ax */
    TR(0x0256b); PUSH(BX); /* 0000:256b push bx */
    TR(0x0256c); PUSH(CX); /* 0000:256c push cx */
    TR(0x0256d); PUSH(DX); /* 0000:256d push dx */
    TR(0x0256e); PUSH(SI); /* 0000:256e push si */
    TR(0x0256f); PUSH(DI); /* 0000:256f push di */
    TR(0x02570); PUSH(DS_); /* 0000:2570 push ds */
    TR(0x02571); PUSH(ES_); /* 0000:2571 push es */
    TR(0x02572); AX = SEG(0x1767); /* 0000:2572 mov ax, 0x1767 */
    TR(0x02575); DS_ = AX; /* 0000:2575 mov ds, ax */
    TR(0x02577); BX = RW(CS_, 0x3c); /* 0000:2577 mov bx, word ptr cs:[0x3c] */
    TR(0x0257c); CH = RB(CS_, (uint16_t)(BX + 0x7c)); /* 0000:257c mov ch, byte ptr cs:[bx + 0x7c] */
    TR(0x02581); CL = RB(CS_, (uint16_t)(BX + 0x6c)); /* 0000:2581 mov cl, byte ptr cs:[bx + 0x6c] */
    TR(0x02586); PUSH(0x2589); goto L02341; /* 0000:2586 call 0x2341 */
L02589:
    TR(0x02589); AX = 0xb800; /* 0000:2589 mov ax, 0xb800 */
    TR(0x0258c); ES_ = AX; /* 0000:258c mov es, ax */
    TR(0x0258e); AX = SEG(0x1767); /* 0000:258e mov ax, 0x1767 */
    TR(0x02591); DS_ = AX; /* 0000:2591 mov ds, ax */
    TR(0x02593); SI = 0xea2; /* 0000:2593 mov si, 0xea2 */
    TR(0x02596); DI = CX; /* 0000:2596 mov di, cx */
    TR(0x02598); PUSH(DI); /* 0000:2598 push di */
    TR(0x02599); BX = 0xb; /* 0000:2599 mov bx, 0xb */
L0259c:
    TR(0x0259c); PUSH(DI); /* 0000:259c push di */
    TR(0x0259d); CX = 0x7; /* 0000:259d mov cx, 7 */
L025a0:
    TR(0x025a0); REP_MOVSB(DS_); /* 0000:25a0 rep movsb byte ptr es:[di], byte ptr [si] */
L025a2:
    TR(0x025a2); DI = POP(); /* 0000:25a2 pop di */
    TR(0x025a3); DI += 0x50; /* 0000:25a3 add di, 0x50 */
    TR(0x025a6); BX--; /* 0000:25a6 dec bx */
    TR(0x025a7); if ((uint16_t)BX != 0) goto L0259c; /* 0000:25a7 jne 0x259c */
L025a9:
    TR(0x025a9); DI = POP(); /* 0000:25a9 pop di */
    TR(0x025aa); DI += 0x2000; /* 0000:25aa add di, 0x2000 */
    TR(0x025ae); BX = 0xb; /* 0000:25ae mov bx, 0xb */
L025b1:
    TR(0x025b1); PUSH(DI); /* 0000:25b1 push di */
    TR(0x025b2); CX = 0x7; /* 0000:25b2 mov cx, 7 */
L025b5:
    TR(0x025b5); REP_MOVSB(DS_); /* 0000:25b5 rep movsb byte ptr es:[di], byte ptr [si] */
L025b7:
    TR(0x025b7); DI = POP(); /* 0000:25b7 pop di */
    TR(0x025b8); { uint16_t a_ = DI, b_ = 0x50; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:25b8 add di, 0x50 */
    TR(0x025bb); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:25bb dec bx */
    TR(0x025bc); if (!ZF) goto L025b1; /* 0000:25bc jne 0x25b1 */
L025be:
    TR(0x025be); ES_ = POP(); /* 0000:25be pop es */
    TR(0x025bf); DS_ = POP(); /* 0000:25bf pop ds */
    TR(0x025c0); DI = POP(); /* 0000:25c0 pop di */
    TR(0x025c1); SI = POP(); /* 0000:25c1 pop si */
    TR(0x025c2); DX = POP(); /* 0000:25c2 pop dx */
    TR(0x025c3); CX = POP(); /* 0000:25c3 pop cx */
    TR(0x025c4); BX = POP(); /* 0000:25c4 pop bx */
    TR(0x025c5); AX = POP(); /* 0000:25c5 pop ax */
    TR(0x025c6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:25c6 ret  */

/* ---- f_0000_25c7 */
L025c7:
    TR(0x025c7); PUSH(DS_); /* 0000:25c7 push ds */
    TR(0x025c8); PUSH(ES_); /* 0000:25c8 push es */
    TR(0x025c9); AX = SEG(0x392); /* 0000:25c9 mov ax, 0x392 */
    TR(0x025cc); DS_ = AX; /* 0000:25cc mov ds, ax */
    TR(0x025ce); PUSH(SI); /* 0000:25ce push si */
    TR(0x025cf); SI = RW(CS_, 0x3c); /* 0000:25cf mov si, word ptr cs:[0x3c] */
    TR(0x025d4); PUSH(BX); /* 0000:25d4 push bx */
    TR(0x025d5); BX = 0x0; /* 0000:25d5 mov bx, 0 */
    TR(0x025d8); PUSH(0x25db); goto L025f5; /* 0000:25d8 call 0x25f5 */
L025db:
    TR(0x025db); BX = POP(); /* 0000:25db pop bx */
    TR(0x025dc); SI = POP(); /* 0000:25dc pop si */
    TR(0x025dd); ES_ = POP(); /* 0000:25dd pop es */
    TR(0x025de); DS_ = POP(); /* 0000:25de pop ds */
    TR(0x025df); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:25df ret  */

/* ---- f_0000_25e0 */
L025e0:
    TR(0x025e0); AX = SEG(0x9e2); /* 0000:25e0 mov ax, 0x9e2 */
    TR(0x025e3); DS_ = AX; /* 0000:25e3 mov ds, ax */
    TR(0x025e5); PUSH(SI); /* 0000:25e5 push si */
    TR(0x025e6); PUSH(BX); /* 0000:25e6 push bx */
    TR(0x025e7); BX = 0x0; /* 0000:25e7 mov bx, 0 */
    TR(0x025ea); PUSH(0x25ed); goto L025f5; /* 0000:25ea call 0x25f5 */
L025ed:
    TR(0x025ed); BX = POP(); /* 0000:25ed pop bx */
    TR(0x025ee); SI = POP(); /* 0000:25ee pop si */
    TR(0x025ef); AX = SEG(0x1767); /* 0000:25ef mov ax, 0x1767 */
    TR(0x025f2); DS_ = AX; /* 0000:25f2 mov ds, ax */
    TR(0x025f4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:25f4 ret  */

/* ---- f_0000_25f5 */
L025f5:
    TR(0x025f5); SI <<= 1; /* 0000:25f5 shl si, 1 */
    TR(0x025f7); BX += SI; /* 0000:25f7 add bx, si */
    TR(0x025f9); SI = RW(DS_, BX); /* 0000:25f9 mov si, word ptr [bx] */
    TR(0x025fb); SI += 0x4; /* 0000:25fb add si, 4 */
    TR(0x025fe); AX = 0xb800; /* 0000:25fe mov ax, 0xb800 */
    TR(0x02601); ES_ = AX; /* 0000:2601 mov es, ax */
    TR(0x02603); PUSH(0x2606); goto L02607; /* 0000:2603 call 0x2607 */
L02606:
    TR(0x02606); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2606 ret  */

/* ---- f_0000_2607 */
L02607:
    TR(0x02607); VH(0x02607); DI = 0x0; /* 0000:2607 mov di, 0 */
    TR(0x0260a); BH = 0x0; /* 0000:260a mov bh, 0 */
    TR(0x0260c); BL = 0x46; /* 0000:260c mov bl, 0x46 */
    TR(0x0260e); BX >>= 1; /* 0000:260e shr bx, 1 */
L02610:
    TR(0x02610); PUSH(DI); /* 0000:2610 push di */
    TR(0x02611); CX = 0x0; /* 0000:2611 mov cx, 0 */
    TR(0x02614); CL = 0x17; /* 0000:2614 mov cl, 0x17 */
L02616:
    TR(0x02616); REP_MOVSB(DS_); /* 0000:2616 rep movsb byte ptr es:[di], byte ptr [si] */
L02618:
    TR(0x02618); DI = POP(); /* 0000:2618 pop di */
    TR(0x02619); PUSH(DI); /* 0000:2619 push di */
    TR(0x0261a); DI += 0x2000; /* 0000:261a add di, 0x2000 */
    TR(0x0261e); CL = 0x17; /* 0000:261e mov cl, 0x17 */
L02620:
    TR(0x02620); REP_MOVSB(DS_); /* 0000:2620 rep movsb byte ptr es:[di], byte ptr [si] */
L02622:
    TR(0x02622); DI = POP(); /* 0000:2622 pop di */
    TR(0x02623); DI += 0x50; /* 0000:2623 add di, 0x50 */
    TR(0x02626); { uint16_t a_ = BX, b_ = 0x1; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2626 sub bx, 1 */
    TR(0x02629); if (!ZF) goto L02610; /* 0000:2629 jne 0x2610 */
L0262b:
    TR(0x0262b); VH(0x0262b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:262b ret  */

/* ---- f_0000_262c */
L0262c:
    TR(0x0262c); CX = POP(); /* 0000:262c pop cx */
    TR(0x0262d); BX = SP; /* 0000:262d mov bx, sp */
    TR(0x0262f); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 0000:262f sub bx, ax */
    TR(0x02631); if (CF) goto L0263d; /* 0000:2631 jb 0x263d */
L02633:
    TR(0x02633); { uint16_t a_ = BX, b_ = RW(DS_, 0x22e6); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2633 cmp bx, word ptr [0x22e6] */
    TR(0x02637); if (CF) goto L0263d; /* 0000:2637 jb 0x263d */
L02639:
    TR(0x02639); SP = BX; /* 0000:2639 mov sp, bx */
    TR(0x0263b); jkey = 0x00000 + CX; goto dispatch; /* 0000:263b jmp cx */
L0263d:
    TR(0x0263d); AX = 0; /* 0000:263d xor ax, ax */
    TR(0x0263f); goto L026f5; /* 0000:263f jmp 0x26f5 */

/* ---- f_0000_2642 */
L02642:
    TR(0x02642); PUSH(BP); /* 0000:2642 push bp */
    TR(0x02643); BP = SP; /* 0000:2643 mov bp, sp */
    TR(0x02645); BX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2645 mov bx, word ptr [bp + 4] */
    TR(0x02648); AH = 0x3e; /* 0000:2648 mov ah, 0x3e */
    TR(0x0264a); do_int(0x21); /* 0000:264a int 0x21 */
L0264c:
    TR(0x0264c); if (CF) goto L02653; /* 0000:264c jb 0x2653 */
L0264e:
    TR(0x0264e); WB(DS_, (uint16_t)(BX + 0x24ac), 0x0); /* 0000:264e mov byte ptr [bx + 0x24ac], 0 */
L02653:
    TR(0x02653); goto L02d8b; /* 0000:2653 jmp 0x2d8b */

/* ---- f_0000_2656 */
L02656:
    TR(0x02656); AH = 0x30; /* 0000:2656 mov ah, 0x30 */
    TR(0x02658); do_int(0x21); /* 0000:2658 int 0x21 */
L0265a:
    TR(0x0265a); /* 0000:265a cmp al, 2 */
    TR(0x0265c); if (AL >= 0x2) goto L0266c; /* 0000:265c jae 0x266c */
    TR(0x0265e); AX = 0x4; /* 0000:265e mov ax, 4 */
    TR(0x02661); PUSH(AX); /* 0000:2661 push ax */
    TR(0x02662); PUSH(0x2665); goto L02eb7; /* 0000:2662 call 0x2eb7 */
L02665:
    TR(0x02665); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:2665 xchg dx, ax */
    TR(0x02666); AH = 0x9; /* 0000:2666 mov ah, 9 */
    TR(0x02668); do_int(0x21); /* 0000:2668 int 0x21 */
    TR(0x0266a); return; /* 0000:266a int 0x20 */
L0266c:
    TR(0x0266c); DI = SEG(0x1767); /* 0000:266c mov di, 0x1767 */
    TR(0x0266f); SI = RW(DS_, 0x2); /* 0000:266f mov si, word ptr [2] */
    TR(0x02673); SI -= DI; /* 0000:2673 sub si, di */
    TR(0x02675); /* 0000:2675 cmp si, 0x1000 */
    TR(0x02679); if (SI < 0x1000) goto L0267e; /* 0000:2679 jb 0x267e */
L0267b:
    TR(0x0267b); SI = 0x1000; /* 0000:267b mov si, 0x1000 */
L0267e:
    TR(0x0267e); IF_ = 0; /* 0000:267e cli  */
    TR(0x0267f); SS_ = DI; /* 0000:267f mov ss, di */
L02681:
    TR(0x02681); { uint16_t a_ = SP, b_ = 0x4b8e; unsigned r_ = (unsigned)a_ + b_;   SP = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:2681 add sp, 0x4b8e */
L02685:
    TR(0x02685); IF_ = 1; /* 0000:2685 sti  */
L02686:
    TR(0x02686); if (!CF) goto L02693; /* 0000:2686 jae 0x2693 */
    TR(0x02688); AX = 0; /* 0000:2688 xor ax, ax */
    TR(0x0268a); PUSH(AX); /* 0000:268a push ax */
    TR(0x0268b); PUSH(0x268e); goto L02ee7; /* 0000:268b call 0x2ee7 */
L0268e:
    TR(0x0268e); AX = 0x4cff; /* 0000:268e mov ax, 0x4cff */
    TR(0x02691); do_int(0x21); /* 0000:2691 int 0x21 */
L02693:
    TR(0x02693); SP &= 0xfffe; /* 0000:2693 and sp, 0xfffe */
    TR(0x02697); WW(SS_, 0x22ec, SP); /* 0000:2697 mov word ptr ss:[0x22ec], sp */
    TR(0x0269c); WW(SS_, 0x22ea, SP); /* 0000:269c mov word ptr ss:[0x22ea], sp */
    TR(0x026a1); AX = SI; /* 0000:26a1 mov ax, si */
    TR(0x026a3); CL = 0x4; /* 0000:26a3 mov cl, 4 */
    TR(0x026a5); AX <<= (CL & 0x1f); /* 0000:26a5 shl ax, cl */
    TR(0x026a7); AX--; /* 0000:26a7 dec ax */
    TR(0x026a8); WW(SS_, 0x22e8, AX); /* 0000:26a8 mov word ptr ss:[0x22e8], ax */
    TR(0x026ac); SI += DI; /* 0000:26ac add si, di */
    TR(0x026ae); WW(DS_, 0x2, SI); /* 0000:26ae mov word ptr [2], si */
    TR(0x026b2); BX = ES_; /* 0000:26b2 mov bx, es */
    TR(0x026b4); BX -= SI; /* 0000:26b4 sub bx, si */
    TR(0x026b6); BX = (uint16_t)(0u - BX); /* 0000:26b6 neg bx */
    TR(0x026b8); AH = 0x4a; /* 0000:26b8 mov ah, 0x4a */
    TR(0x026ba); do_int(0x21); /* 0000:26ba int 0x21 */
L026bc:
    TR(0x026bc); WW(SS_, 0x24a6, DS_); /* 0000:26bc mov word ptr ss:[0x24a6], ds */
    TR(0x026c1); PUSH(SS_); /* 0000:26c1 push ss */
    TR(0x026c2); ES_ = POP(); /* 0000:26c2 pop es */
    TR(0x026c3); DF = 0; /* 0000:26c3 cld  */
    TR(0x026c4); DI = 0x25ec; /* 0000:26c4 mov di, 0x25ec */
    TR(0x026c7); CX = 0x4b90; /* 0000:26c7 mov cx, 0x4b90 */
    TR(0x026ca); CX -= DI; /* 0000:26ca sub cx, di */
    TR(0x026cc); AX = 0; /* 0000:26cc xor ax, ax */
L026ce:
    TR(0x026ce); while (CX) { STOSB(); CX--; } /* 0000:26ce rep stosb byte ptr es:[di], al */
L026d0:
    TR(0x026d0); PUSH(SS_); /* 0000:26d0 push ss */
    TR(0x026d1); DS_ = POP(); /* 0000:26d1 pop ds */
    TR(0x026d2); PUSH(0x26d5); goto L02c71; /* 0000:26d2 call 0x2c71 */
L026d5:
    TR(0x026d5); PUSH(SS_); /* 0000:26d5 push ss */
    TR(0x026d6); DS_ = POP(); /* 0000:26d6 pop ds */
    TR(0x026d7); PUSH(0x26da); goto L02f10; /* 0000:26d7 call 0x2f10 */
L026da:
    TR(0x026da); PUSH(0x26dd); goto L02ff5; /* 0000:26da call 0x2ff5 */
L026dd:
    TR(0x026dd); BP = 0; /* 0000:26dd xor bp, bp */
    TR(0x026df); PUSH(RW(DS_, 0x24c4)); /* 0000:26df push word ptr [0x24c4] */
    TR(0x026e3); PUSH(RW(DS_, 0x24c2)); /* 0000:26e3 push word ptr [0x24c2] */
    TR(0x026e7); PUSH(RW(DS_, 0x24c0)); /* 0000:26e7 push word ptr [0x24c0] */
    TR(0x026eb); PUSH(0x26ee); goto L017b1; /* 0000:26eb call 0x17b1 */
L026ee:
    TR(0x026ee); PUSH(AX); /* 0000:26ee push ax */
    TR(0x026ef); PUSH(0x26f2); goto L02d20; /* 0000:26ef call 0x2d20 */
L026f2:
    TR(0x026f2); AX = 0x3; /* 0000:26f2 mov ax, 3 */
L026f5:
    TR(0x026f5); PUSH(AX); /* 0000:26f5 push ax */
    TR(0x026f6); PUSH(0x26f9); goto L02ee7; /* 0000:26f6 call 0x2ee7 */
L026f9:
    TR(0x026f9); AX = 0xff; /* 0000:26f9 mov ax, 0xff */
    TR(0x026fc); PUSH(AX); /* 0000:26fc push ax */
    TR(0x026fd); PUSH(0x2700); goto L02d37; /* 0000:26fd call 0x2d37 */

/* ---- f_0000_2700 */
L02700:
    TR(0x02700); PUSH(BP); /* 0000:2700 push bp */
    TR(0x02701); BP = SP; /* 0000:2701 mov bp, sp */
    TR(0x02703); BH = 0; /* 0000:2703 xor bh, bh */
    TR(0x02705); WB(DS_, 0x236a, BH); /* 0000:2705 mov byte ptr [0x236a], bh */
    TR(0x02709); AX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:2709 mov ax, word ptr [bp + 6] */
    TR(0x0270c); CH = 0; /* 0000:270c xor ch, ch */
    TR(0x0270e); /* 0000:270e test ax, 8 */
    TR(0x02711); if ((uint16_t)(AX & 0x8) == 0) goto L02715; /* 0000:2711 je 0x2715 */
    TR(0x02713); CH = 0x20; /* 0000:2713 mov ch, 0x20 */
L02715:
    TR(0x02715); WB(DS_, 0x2369, CH); /* 0000:2715 mov byte ptr [0x2369], ch */
    TR(0x02719); AX &= 0x3; /* 0000:2719 and ax, 3 */
    TR(0x0271c); /* 0000:271c cmp ax, 3 */
    TR(0x0271f); if (AX != 0x3) goto L02726; /* 0000:271f jne 0x2726 */
    TR(0x02721); WW(SS_, (uint16_t)(BP + 0x6), (uint16_t)(RW(SS_, (uint16_t)(BP + 0x6)) ^ 0x1)); /* 0000:2721 xor word ptr [bp + 6], 1 */
L02726:
    TR(0x02726); DX = 0x233e; /* 0000:2726 mov dx, 0x233e */
    TR(0x02729); AH = 0x1a; /* 0000:2729 mov ah, 0x1a */
    TR(0x0272b); do_int(0x21); /* 0000:272b int 0x21 */
L0272d:
    TR(0x0272d); CX = 0x37; /* 0000:272d mov cx, 0x37 */
    TR(0x02730); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2730 mov dx, word ptr [bp + 4] */
    TR(0x02733); AH = 0x4e; /* 0000:2733 mov ah, 0x4e */
    TR(0x02735); do_int(0x21); /* 0000:2735 int 0x21 */
L02737:
    TR(0x02737); if (!CF) goto L0273c; /* 0000:2737 jae 0x273c */
    TR(0x02739); goto L027d7; /* 0000:2739 jmp 0x27d7 */
L0273c:
    TR(0x0273c); AX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:273c mov ax, word ptr [bp + 6] */
    TR(0x0273f); CX = AX; /* 0000:273f mov cx, ax */
    TR(0x02741); AX &= 0x500; /* 0000:2741 and ax, 0x500 */
    TR(0x02744); { uint16_t a_ = AX, b_ = 0x500; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2744 cmp ax, 0x500 */
    TR(0x02747); if (!ZF) goto L02750; /* 0000:2747 jne 0x2750 */
    TR(0x02749); AX = 0x1100; /* 0000:2749 mov ax, 0x1100 */
L0274c:
    TR(0x0274c); CF = 1; /* 0000:274c stc  */
L0274d:
    TR(0x0274d); goto L02d93; /* 0000:274d jmp 0x2d93 */
L02750:
    TR(0x02750); WB(DS_, 0x236b, 0x1); /* 0000:2750 mov byte ptr [0x236b], 1 */
    TR(0x02755); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 0000:2755 xchg cx, ax */
    TR(0x02756); { uint16_t a_ = AX, b_ = 0x200; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:2756 test ax, 0x200 */
    TR(0x02759); if (ZF) goto L02766; /* 0000:2759 je 0x2766 */
    TR(0x0275b); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:275b mov dx, word ptr [bp + 4] */
    TR(0x0275e); AX = 0x4300; /* 0000:275e mov ax, 0x4300 */
    TR(0x02761); do_int(0x21); /* 0000:2761 int 0x21 */
    TR(0x02763); goto L02802; /* 0000:2763 jmp 0x2802 */
L02766:
    TR(0x02766); /* 0000:2766 test ax, 3 */
    TR(0x02769); if ((uint16_t)(AX & 0x3) == 0) goto L027c2; /* 0000:2769 je 0x27c2 */
    TR(0x0276b); /* 0000:276b test ax, 0x8000 */
    TR(0x0276e); if ((uint16_t)(AX & 0x8000) != 0) goto L027c2; /* 0000:276e jne 0x27c2 */
    TR(0x02770); /* 0000:2770 test byte ptr [0x24e7], 0x80 */
    TR(0x02775); if ((uint8_t)(RB(DS_, 0x24e7) & 0x80) != 0) goto L027c2; /* 0000:2775 jne 0x27c2 */
    TR(0x02777); AL = 0x2; /* 0000:2777 mov al, 2 */
    TR(0x02779); { uint8_t a_ = AL, b_ = RB(DS_, 0x236a); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:2779 or al, byte ptr [0x236a] */
    TR(0x0277d); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:277d mov dx, word ptr [bp + 4] */
    TR(0x02780); AH = 0x3d; /* 0000:2780 mov ah, 0x3d */
    TR(0x02782); do_int(0x21); /* 0000:2782 int 0x21 */
    TR(0x02784); if (CF) goto L0274d; /* 0000:2784 jb 0x274d */
    TR(0x02786); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:2786 xchg bx, ax */
    TR(0x02787); AX = 0x4400; /* 0000:2787 mov ax, 0x4400 */
    TR(0x0278a); do_int(0x21); /* 0000:278a int 0x21 */
    TR(0x0278c); /* 0000:278c test dl, 0x80 */
    TR(0x0278f); if ((uint8_t)(DL & 0x80) != 0) goto L027be; /* 0000:278f jne 0x27be */
    TR(0x02791); CX = 0xffff; /* 0000:2791 mov cx, 0xffff */
    TR(0x02794); DX = CX; /* 0000:2794 mov dx, cx */
    TR(0x02796); AX = 0x4202; /* 0000:2796 mov ax, 0x4202 */
    TR(0x02799); do_int(0x21); /* 0000:2799 int 0x21 */
    TR(0x0279b); CX = (uint16_t)(0u - CX); /* 0000:279b neg cx */
    TR(0x0279d); DX = 0x233e; /* 0000:279d mov dx, 0x233e */
    TR(0x027a0); AH = 0x3f; /* 0000:27a0 mov ah, 0x3f */
    TR(0x027a2); do_int(0x21); /* 0000:27a2 int 0x21 */
    TR(0x027a4); AX |= AX; /* 0000:27a4 or ax, ax */
    TR(0x027a6); if ((uint16_t)AX == 0) goto L027be; /* 0000:27a6 je 0x27be */
    TR(0x027a8); /* 0000:27a8 cmp byte ptr [0x233e], 0x1a */
    TR(0x027ad); if (RB(DS_, 0x233e) != 0x1a) goto L027be; /* 0000:27ad jne 0x27be */
    TR(0x027af); CX = (uint16_t)(0u - CX); /* 0000:27af neg cx */
    TR(0x027b1); DX = CX; /* 0000:27b1 mov dx, cx */
    TR(0x027b3); AX = 0x4202; /* 0000:27b3 mov ax, 0x4202 */
    TR(0x027b6); do_int(0x21); /* 0000:27b6 int 0x21 */
    TR(0x027b8); CX = 0; /* 0000:27b8 xor cx, cx */
    TR(0x027ba); AH = 0x40; /* 0000:27ba mov ah, 0x40 */
    TR(0x027bc); do_int(0x21); /* 0000:27bc int 0x21 */
L027be:
    TR(0x027be); AH = 0x3e; /* 0000:27be mov ah, 0x3e */
    TR(0x027c0); do_int(0x21); /* 0000:27c0 int 0x21 */
L027c2:
    TR(0x027c2); AL = RB(SS_, (uint16_t)(BP + 0x6)); /* 0000:27c2 mov al, byte ptr [bp + 6] */
    TR(0x027c5); AL &= 0x3; /* 0000:27c5 and al, 3 */
    TR(0x027c7); { uint8_t a_ = AL, b_ = RB(DS_, 0x236a); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:27c7 or al, byte ptr [0x236a] */
    TR(0x027cb); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:27cb mov dx, word ptr [bp + 4] */
    TR(0x027ce); AH = 0x3d; /* 0000:27ce mov ah, 0x3d */
    TR(0x027d0); do_int(0x21); /* 0000:27d0 int 0x21 */
L027d2:
    TR(0x027d2); if (CF) goto L0280b; /* 0000:27d2 jb 0x280b */
L027d4:
    TR(0x027d4); goto L02c07; /* 0000:27d4 jmp 0x2c07 */
L027d7:
    TR(0x027d7); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0x6)), b_ = 0x100; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:27d7 test word ptr [bp + 6], 0x100 */
    TR(0x027dc); if (!ZF) goto L027e1; /* 0000:27dc jne 0x27e1 */
    TR(0x027de); goto L0274c; /* 0000:27de jmp 0x274c */
L027e1:
    TR(0x027e1); WB(DS_, 0x236b, 0x0); /* 0000:27e1 mov byte ptr [0x236b], 0 */
    TR(0x027e6); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:27e6 mov cx, word ptr [bp + 8] */
    TR(0x027e9); PUSH(0x27ec); goto L02c5e; /* 0000:27e9 call 0x2c5e */
L027ec:
    TR(0x027ec); WW(SS_, (uint16_t)(BP + 0x8), CX); /* 0000:27ec mov word ptr [bp + 8], cx */
    TR(0x027ef); CH = 0; /* 0000:27ef xor ch, ch */
    TR(0x027f1); /* 0000:27f1 test byte ptr [0x236a], 0xff */
    TR(0x027f6); if ((uint8_t)(RB(DS_, 0x236a) & 0xff) != 0) goto L027ff; /* 0000:27f6 jne 0x27ff */
    TR(0x027f8); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0x6)), b_ = 0x2; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:27f8 test word ptr [bp + 6], 2 */
    TR(0x027fd); if (!ZF) goto L02802; /* 0000:27fd jne 0x2802 */
L027ff:
    TR(0x027ff); { uint8_t a_ = CL, b_ = 0xfe; unsigned r_ = (unsigned)(a_ & b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:27ff and cl, 0xfe */
L02802:
    TR(0x02802); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2802 mov dx, word ptr [bp + 4] */
    TR(0x02805); AH = 0x3c; /* 0000:2805 mov ah, 0x3c */
    TR(0x02807); do_int(0x21); /* 0000:2807 int 0x21 */
    TR(0x02809); if (!CF) goto L0280e; /* 0000:2809 jae 0x280e */
L0280b:
    TR(0x0280b); goto L02d93; /* 0000:280b jmp 0x2d93 */
L0280e:
    TR(0x0280e); /* 0000:280e test byte ptr [0x236a], 0xff */
    TR(0x02813); if ((uint8_t)(RB(DS_, 0x236a) & 0xff) != 0) goto L0281c; /* 0000:2813 jne 0x281c */
    TR(0x02815); /* 0000:2815 test word ptr [bp + 6], 2 */
    TR(0x0281a); if ((uint16_t)(RW(SS_, (uint16_t)(BP + 0x6)) & 0x2) != 0) goto L0284e; /* 0000:281a jne 0x284e */
L0281c:
    TR(0x0281c); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:281c xchg bx, ax */
    TR(0x0281d); AH = 0x3e; /* 0000:281d mov ah, 0x3e */
    TR(0x0281f); do_int(0x21); /* 0000:281f int 0x21 */
    TR(0x02821); AL = RB(SS_, (uint16_t)(BP + 0x6)); /* 0000:2821 mov al, byte ptr [bp + 6] */
    TR(0x02824); AL &= 0x3; /* 0000:2824 and al, 3 */
    TR(0x02826); { uint8_t a_ = AL, b_ = RB(DS_, 0x236a); unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:2826 or al, byte ptr [0x236a] */
    TR(0x0282a); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:282a mov dx, word ptr [bp + 4] */
    TR(0x0282d); AH = 0x3d; /* 0000:282d mov ah, 0x3d */
    TR(0x0282f); do_int(0x21); /* 0000:282f int 0x21 */
    TR(0x02831); if (CF) goto L0280b; /* 0000:2831 jb 0x280b */
    TR(0x02833); /* 0000:2833 test byte ptr [0x236b], 1 */
    TR(0x02838); if ((uint8_t)(RB(DS_, 0x236b) & 0x1) != 0) goto L0284e; /* 0000:2838 jne 0x284e */
    TR(0x0283a); /* 0000:283a test word ptr [bp + 8], 1 */
    TR(0x0283f); if ((uint16_t)(RW(SS_, (uint16_t)(BP + 0x8)) & 0x1) == 0) goto L0284e; /* 0000:283f je 0x284e */
    TR(0x02841); CL |= 0x1; /* 0000:2841 or cl, 1 */
    TR(0x02844); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:2844 xchg bx, ax */
    TR(0x02845); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2845 mov dx, word ptr [bp + 4] */
    TR(0x02848); AX = 0x4301; /* 0000:2848 mov ax, 0x4301 */
    TR(0x0284b); do_int(0x21); /* 0000:284b int 0x21 */
    TR(0x0284d); { uint16_t t_ = BX; BX = AX; AX = t_; } /* 0000:284d xchg bx, ax */
L0284e:
    TR(0x0284e); goto L02c07; /* 0000:284e jmp 0x2c07 */

/* ---- f_0000_2851 */
L02851:
    TR(0x02851); PUSH(BP); /* 0000:2851 push bp */
    TR(0x02852); BP = SP; /* 0000:2852 mov bp, sp */
    TR(0x02854); SP -= 0x8; /* 0000:2854 sub sp, 8 */
    TR(0x02857); PUSH(DI); /* 0000:2857 push di */
    TR(0x02858); PUSH(SI); /* 0000:2858 push si */
    TR(0x02859); SI = 0x2376; /* 0000:2859 mov si, 0x2376 */
    TR(0x0285c); PUSH(RW(SS_, (uint16_t)(BP + 0x4))); /* 0000:285c push word ptr [bp + 4] */
    TR(0x0285f); PUSH(0x2862); goto L0305b; /* 0000:285f call 0x305b */
L02862:
    TR(0x02862); SP += 0x2; /* 0000:2862 add sp, 2 */
    TR(0x02865); DI = AX; /* 0000:2865 mov di, ax */
    TR(0x02867); PUSH(SI); /* 0000:2867 push si */
    TR(0x02868); PUSH(0x286b); goto L02aaa; /* 0000:2868 call 0x2aaa */
L0286b:
    TR(0x0286b); SP += 0x2; /* 0000:286b add sp, 2 */
    TR(0x0286e); WW(SS_, (uint16_t)(BP + 0xfffe), AX); /* 0000:286e mov word ptr [bp - 2], ax */
    TR(0x02871); PUSH(SI); /* 0000:2871 push si */
    TR(0x02872); PUSH(DI); /* 0000:2872 push di */
    TR(0x02873); AX = 0x1; /* 0000:2873 mov ax, 1 */
    TR(0x02876); PUSH(AX); /* 0000:2876 push ax */
    TR(0x02877); PUSH(RW(SS_, (uint16_t)(BP + 0x4))); /* 0000:2877 push word ptr [bp + 4] */
    TR(0x0287a); PUSH(0x287d); goto L02dd3; /* 0000:287a call 0x2dd3 */
L0287d:
    TR(0x0287d); SP += 0x8; /* 0000:287d add sp, 8 */
    TR(0x02880); WW(SS_, (uint16_t)(BP + 0xfffa), AX); /* 0000:2880 mov word ptr [bp - 6], ax */
    TR(0x02883); PUSH(SI); /* 0000:2883 push si */
    TR(0x02884); PUSH(RW(SS_, (uint16_t)(BP + 0xfffe))); /* 0000:2884 push word ptr [bp - 2] */
    TR(0x02887); PUSH(0x288a); goto L02b49; /* 0000:2887 call 0x2b49 */
L0288a:
    TR(0x0288a); SP += 0x4; /* 0000:288a add sp, 4 */
    TR(0x0288d); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0xfffa)), b_ = DI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:288d cmp word ptr [bp - 6], di */
    TR(0x02890); if (!ZF) goto L028b0; /* 0000:2890 jne 0x28b0 */
    TR(0x02892); { uint16_t a_ = RW(DS_, (uint16_t)(SI + 0x2)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(SI + 0x2), (uint16_t)r_);   SF = ((r_ >> 15) & 1); } /* 0000:2892 dec word ptr [si + 2] */
    TR(0x02895); if (SF) goto L028a3; /* 0000:2895 js 0x28a3 */
    TR(0x02897); AL = 0xa; /* 0000:2897 mov al, 0xa */
    TR(0x02899); BX = RW(DS_, SI); /* 0000:2899 mov bx, word ptr [si] */
    TR(0x0289b); WW(DS_, SI, (uint16_t)(RW(DS_, SI) + 1)); /* 0000:289b inc word ptr [si] */
    TR(0x0289d); WB(DS_, BX, AL); /* 0000:289d mov byte ptr [bx], al */
    TR(0x0289f); AH = 0; CF = 0; ZF = 1; /* 0000:289f sub ah, ah */
    TR(0x028a1); goto L028b3; /* 0000:28a1 jmp 0x28b3 */
L028a3:
    TR(0x028a3); PUSH(SI); /* 0000:28a3 push si */
    TR(0x028a4); AX = 0xa; /* 0000:28a4 mov ax, 0xa */
    TR(0x028a7); PUSH(AX); /* 0000:28a7 push ax */
    TR(0x028a8); PUSH(0x28ab); goto L0297f; /* 0000:28a8 call 0x297f */
L028ab:
    TR(0x028ab); { uint16_t a_ = SP, b_ = 0x4; unsigned r_ = (unsigned)a_ + b_;   SP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:28ab add sp, 4 */
    TR(0x028ae); goto L028b3; /* 0000:28ae jmp 0x28b3 */
L028b0:
    TR(0x028b0); AX = 0xffff; /* 0000:28b0 mov ax, 0xffff */
L028b3:
    TR(0x028b3); SI = POP(); /* 0000:28b3 pop si */
    TR(0x028b4); DI = POP(); /* 0000:28b4 pop di */
    TR(0x028b5); SP = BP; /* 0000:28b5 mov sp, bp */
    TR(0x028b7); BP = POP(); /* 0000:28b7 pop bp */
    TR(0x028b8); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:28b8 ret  */

/* ---- f_0000_28b9 */
L028b9:
    TR(0x028b9); PUSH(BP); /* 0000:28b9 push bp */
    TR(0x028ba); BP = SP; /* 0000:28ba mov bp, sp */
    TR(0x028bc); BX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:28bc mov bx, word ptr [bp + 4] */
    TR(0x028bf); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x2; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:28bf test byte ptr [bx + 0x24ac], 2 */
    TR(0x028c4); if (ZF) goto L028cb; /* 0000:28c4 je 0x28cb */
    TR(0x028c6); AX = 0; CF = 0; ZF = 1; /* 0000:28c6 xor ax, ax */
    TR(0x028c8); goto L02d93; /* 0000:28c8 jmp 0x2d93 */
L028cb:
    TR(0x028cb); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:28cb mov cx, word ptr [bp + 8] */
    TR(0x028ce); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:28ce mov dx, word ptr [bp + 6] */
    TR(0x028d1); AH = 0x3f; /* 0000:28d1 mov ah, 0x3f */
    TR(0x028d3); do_int(0x21); /* 0000:28d3 int 0x21 */
L028d5:
    TR(0x028d5); if (!CF) goto L028db; /* 0000:28d5 jae 0x28db */
    TR(0x028d7); AH = 0x9; /* 0000:28d7 mov ah, 9 */
    TR(0x028d9); goto L0290a; /* 0000:28d9 jmp 0x290a */
L028db:
    TR(0x028db); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x80; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:28db test byte ptr [bx + 0x24ac], 0x80 */
    TR(0x028e0); if (ZF) goto L0290a; /* 0000:28e0 je 0x290a */
    TR(0x028e2); PUSH(SI); /* 0000:28e2 push si */
    TR(0x028e3); PUSH(DI); /* 0000:28e3 push di */
    TR(0x028e4); DF = 0; /* 0000:28e4 cld  */
    TR(0x028e5); SI = DX; /* 0000:28e5 mov si, dx */
    TR(0x028e7); DI = DX; /* 0000:28e7 mov di, dx */
    TR(0x028e9); CX = AX; /* 0000:28e9 mov cx, ax */
    TR(0x028eb); if (CX == 0) goto L02908; /* 0000:28eb jcxz 0x2908 */
    TR(0x028ed); AH = 0xd; /* 0000:28ed mov ah, 0xd */
L028ef:
    TR(0x028ef); LODSB(DS_); /* 0000:28ef lodsb al, byte ptr [si] */
    TR(0x028f0); /* 0000:28f0 cmp al, ah */
    TR(0x028f2); if (AL == AH) goto L02911; /* 0000:28f2 je 0x2911 */
    TR(0x028f4); /* 0000:28f4 cmp al, 0x1a */
    TR(0x028f6); if (AL != 0x1a) goto L028ff; /* 0000:28f6 jne 0x28ff */
    TR(0x028f8); WB(DS_, (uint16_t)(BX + 0x24ac), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x24ac)) | 0x2)); /* 0000:28f8 or byte ptr [bx + 0x24ac], 2 */
    TR(0x028fd); goto L02904; /* 0000:28fd jmp 0x2904 */
L028ff:
    TR(0x028ff); WB(DS_, DI, AL); /* 0000:28ff mov byte ptr [di], al */
    TR(0x02901); DI++; /* 0000:2901 inc di */
L02902:
    TR(0x02902); if (--CX) goto L028ef; /* 0000:2902 loop 0x28ef */
L02904:
    TR(0x02904); AX = DI; /* 0000:2904 mov ax, di */
    TR(0x02906); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ - b_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2906 sub ax, dx */
L02908:
    TR(0x02908); DI = POP(); /* 0000:2908 pop di */
    TR(0x02909); SI = POP(); /* 0000:2909 pop si */
L0290a:
    TR(0x0290a); goto L02d93; /* 0000:290a jmp 0x2d93 */
L02911:
    TR(0x02911); /* 0000:2911 cmp cx, 1 */
    TR(0x02914); if (CX == 0x1) goto L0291d; /* 0000:2914 je 0x291d */
    TR(0x02916); /* 0000:2916 cmp byte ptr [si], 0xa */
    TR(0x02919); if (RB(DS_, SI) == 0xa) goto L02902; /* 0000:2919 je 0x2902 */
    TR(0x0291b); goto L028ff; /* 0000:291b jmp 0x28ff */
L0291d:
    TR(0x0291d); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:291d test byte ptr [bx + 0x24ac], 0x40 */
    TR(0x02922); if (ZF) goto L0293d; /* 0000:2922 je 0x293d */
    TR(0x02924); AX = 0x4400; /* 0000:2924 mov ax, 0x4400 */
    TR(0x02927); do_int(0x21); /* 0000:2927 int 0x21 */
    TR(0x02929); { uint16_t a_ = DX, b_ = 0x20; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xffff) == 0); } /* 0000:2929 test dx, 0x20 */
    TR(0x0292d); if (!ZF) goto L02939; /* 0000:292d jne 0x2939 */
    TR(0x0292f); DX = 0x236c; /* 0000:292f lea dx, [0x236c] */
    TR(0x02933); AH = 0x3f; /* 0000:2933 mov ah, 0x3f */
    TR(0x02935); do_int(0x21); /* 0000:2935 int 0x21 */
    TR(0x02937); if (CF) goto L02908; /* 0000:2937 jb 0x2908 */
L02939:
    TR(0x02939); AL = 0xa; /* 0000:2939 mov al, 0xa */
    TR(0x0293b); goto L0296c; /* 0000:293b jmp 0x296c */
L0293d:
    TR(0x0293d); WB(DS_, 0x236c, 0x0); /* 0000:293d mov byte ptr [0x236c], 0 */
    TR(0x02942); DX = 0x236c; /* 0000:2942 lea dx, [0x236c] */
    TR(0x02946); AH = 0x3f; /* 0000:2946 mov ah, 0x3f */
    TR(0x02948); do_int(0x21); /* 0000:2948 int 0x21 */
    TR(0x0294a); if (CF) goto L02908; /* 0000:294a jb 0x2908 */
    TR(0x0294c); AX |= AX; /* 0000:294c or ax, ax */
    TR(0x0294e); if ((uint16_t)AX == 0) goto L0296a; /* 0000:294e je 0x296a */
    TR(0x02950); /* 0000:2950 cmp word ptr [bp + 8], 1 */
    TR(0x02954); if (RW(SS_, (uint16_t)(BP + 0x8)) == 0x1) goto L02976; /* 0000:2954 je 0x2976 */
L02956:
    TR(0x02956); CX = 0xffff; /* 0000:2956 mov cx, 0xffff */
    TR(0x02959); DX = CX; /* 0000:2959 mov dx, cx */
    TR(0x0295b); AX = 0x4201; /* 0000:295b mov ax, 0x4201 */
    TR(0x0295e); do_int(0x21); /* 0000:295e int 0x21 */
    TR(0x02960); CX = 0x1; /* 0000:2960 mov cx, 1 */
    TR(0x02963); /* 0000:2963 cmp byte ptr [0x236c], 0xa */
    TR(0x02968); if (RB(DS_, 0x236c) == 0xa) goto L02971; /* 0000:2968 je 0x2971 */
L0296a:
    TR(0x0296a); AL = 0xd; /* 0000:296a mov al, 0xd */
L0296c:
    TR(0x0296c); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:296c mov dx, word ptr [bp + 6] */
    TR(0x0296f); goto L028ff; /* 0000:296f jmp 0x28ff */
L02971:
    TR(0x02971); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:2971 mov dx, word ptr [bp + 6] */
    TR(0x02974); goto L02902; /* 0000:2974 jmp 0x2902 */
L02976:
    TR(0x02976); /* 0000:2976 cmp byte ptr [0x236c], 0xa */
    TR(0x0297b); if (RB(DS_, 0x236c) != 0xa) goto L02956; /* 0000:297b jne 0x2956 */
    TR(0x0297d); goto L02939; /* 0000:297d jmp 0x2939 */

/* ---- f_0000_297f */
L0297f:
    TR(0x0297f); PUSH(BP); /* 0000:297f push bp */
    TR(0x02980); BP = SP; /* 0000:2980 mov bp, sp */
    TR(0x02982); SP -= 0x4; /* 0000:2982 sub sp, 4 */
    TR(0x02985); PUSH(DI); /* 0000:2985 push di */
    TR(0x02986); PUSH(SI); /* 0000:2986 push si */
    TR(0x02987); SI = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:2987 mov si, word ptr [bp + 6] */
    TR(0x0298a); /* 0000:298a test byte ptr [si + 6], 0x83 */
    TR(0x0298e); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x83) == 0) goto L02996; /* 0000:298e je 0x2996 */
    TR(0x02990); /* 0000:2990 test byte ptr [si + 6], 0x40 */
    TR(0x02994); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x40) == 0) goto L029a0; /* 0000:2994 je 0x29a0 */
L02996:
    TR(0x02996); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x6)), b_ = 0x20; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2996 or byte ptr [si + 6], 0x20 */
    TR(0x0299a); AX = 0xffff; /* 0000:299a mov ax, 0xffff */
    TR(0x0299d); goto L02aa4; /* 0000:299d jmp 0x2aa4 */
L029a0:
    TR(0x029a0); /* 0000:29a0 test byte ptr [si + 6], 1 */
    TR(0x029a4); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x1) != 0) goto L02996; /* 0000:29a4 jne 0x2996 */
    TR(0x029a6); WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) | 0x2)); /* 0000:29a6 or byte ptr [si + 6], 2 */
    TR(0x029aa); WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0xef)); /* 0000:29aa and byte ptr [si + 6], 0xef */
    TR(0x029ae); AX = 0; /* 0000:29ae sub ax, ax */
    TR(0x029b0); WW(DS_, (uint16_t)(SI + 0x2), AX); /* 0000:29b0 mov word ptr [si + 2], ax */
    TR(0x029b3); DI = AX; /* 0000:29b3 mov di, ax */
    TR(0x029b5); WW(SS_, (uint16_t)(BP + 0xfffe), DI); /* 0000:29b5 mov word ptr [bp - 2], di */
    TR(0x029b8); /* 0000:29b8 test byte ptr [si + 6], 8 */
    TR(0x029bc); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x8) != 0) goto L029d1; /* 0000:29bc jne 0x29d1 */
    TR(0x029be); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:29be mov al, byte ptr [si + 7] */
    TR(0x029c1); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:29c1 cwde  */
    TR(0x029c2); BX = AX; /* 0000:29c2 mov bx, ax */
    TR(0x029c4); BX <<= 1; /* 0000:29c4 shl bx, 1 */
    TR(0x029c6); BX += AX; /* 0000:29c6 add bx, ax */
    TR(0x029c8); BX <<= 1; /* 0000:29c8 shl bx, 1 */
    TR(0x029ca); /* 0000:29ca test byte ptr [bx + 0x240e], 1 */
    TR(0x029cf); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x240e)) & 0x1) == 0) goto L02a11; /* 0000:29cf je 0x2a11 */
L029d1:
    TR(0x029d1); DI = RW(DS_, SI); /* 0000:29d1 mov di, word ptr [si] */
    TR(0x029d3); DI -= RW(DS_, (uint16_t)(SI + 0x4)); /* 0000:29d3 sub di, word ptr [si + 4] */
    TR(0x029d6); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 0000:29d6 mov ax, word ptr [si + 4] */
    TR(0x029d9); AX++; /* 0000:29d9 inc ax */
    TR(0x029da); WW(DS_, SI, AX); /* 0000:29da mov word ptr [si], ax */
    TR(0x029dc); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:29dc mov al, byte ptr [si + 7] */
    TR(0x029df); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:29df cwde  */
    TR(0x029e0); BX = AX; /* 0000:29e0 mov bx, ax */
    TR(0x029e2); BX <<= 1; /* 0000:29e2 shl bx, 1 */
    TR(0x029e4); BX += AX; /* 0000:29e4 add bx, ax */
    TR(0x029e6); BX <<= 1; /* 0000:29e6 shl bx, 1 */
    TR(0x029e8); AX = RW(DS_, (uint16_t)(BX + 0x2410)); /* 0000:29e8 mov ax, word ptr [bx + 0x2410] */
    TR(0x029ec); AX--; /* 0000:29ec dec ax */
    TR(0x029ed); WW(DS_, (uint16_t)(SI + 0x2), AX); /* 0000:29ed mov word ptr [si + 2], ax */
    TR(0x029f0); DI |= DI; /* 0000:29f0 or di, di */
    TR(0x029f2); if ((int16_t)DI <= 0) goto L02a06; /* 0000:29f2 jle 0x2a06 */
    TR(0x029f4); PUSH(DI); /* 0000:29f4 push di */
    TR(0x029f5); PUSH(RW(DS_, (uint16_t)(SI + 0x4))); /* 0000:29f5 push word ptr [si + 4] */
    TR(0x029f8); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:29f8 mov al, byte ptr [si + 7] */
    TR(0x029fb); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:29fb cwde  */
    TR(0x029fc); PUSH(AX); /* 0000:29fc push ax */
    TR(0x029fd); PUSH(0x2a00); goto L031e8; /* 0000:29fd call 0x31e8 */
L02a00:
    TR(0x02a00); SP += 0x6; /* 0000:2a00 add sp, 6 */
    TR(0x02a03); WW(SS_, (uint16_t)(BP + 0xfffe), AX); /* 0000:2a03 mov word ptr [bp - 2], ax */
L02a06:
    TR(0x02a06); BX = RW(DS_, (uint16_t)(SI + 0x4)); /* 0000:2a06 mov bx, word ptr [si + 4] */
    TR(0x02a09); AL = RB(SS_, (uint16_t)(BP + 0x4)); /* 0000:2a09 mov al, byte ptr [bp + 4] */
    TR(0x02a0c); WB(DS_, BX, AL); /* 0000:2a0c mov byte ptr [bx], al */
    TR(0x02a0e); goto L02a97; /* 0000:2a0e jmp 0x2a97 */
L02a11:
    TR(0x02a11); /* 0000:2a11 test byte ptr [si + 6], 4 */
    TR(0x02a15); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x4) != 0) goto L02a81; /* 0000:2a15 jne 0x2a81 */
    TR(0x02a17); /* 0000:2a17 cmp si, 0x2376 */
    TR(0x02a1b); if (SI != 0x2376) goto L02a60; /* 0000:2a1b jne 0x2a60 */
    TR(0x02a1d); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2a1d mov al, byte ptr [si + 7] */
    TR(0x02a20); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2a20 cwde  */
    TR(0x02a21); PUSH(AX); /* 0000:2a21 push ax */
    TR(0x02a22); PUSH(0x2a25); goto L030de; /* 0000:2a22 call 0x30de */
L02a25:
    TR(0x02a25); SP += 0x2; /* 0000:2a25 add sp, 2 */
    TR(0x02a28); AX |= AX; /* 0000:2a28 or ax, ax */
    TR(0x02a2a); if ((uint16_t)AX != 0) goto L02a7d; /* 0000:2a2a jne 0x2a7d */
    TR(0x02a2c); WW(DS_, 0x24e8, (uint16_t)(RW(DS_, 0x24e8) + 1)); /* 0000:2a2c inc word ptr [0x24e8] */
    TR(0x02a30); WW(DS_, (uint16_t)(SI + 0x4), 0x25f4); /* 0000:2a30 mov word ptr [si + 4], 0x25f4 */
    TR(0x02a35); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2a35 mov al, byte ptr [si + 7] */
    TR(0x02a38); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2a38 cwde  */
    TR(0x02a39); BX = AX; /* 0000:2a39 mov bx, ax */
    TR(0x02a3b); BX <<= 1; /* 0000:2a3b shl bx, 1 */
    TR(0x02a3d); BX += AX; /* 0000:2a3d add bx, ax */
    TR(0x02a3f); BX <<= 1; /* 0000:2a3f shl bx, 1 */
    TR(0x02a41); WB(DS_, (uint16_t)(BX + 0x240e), 0x1); /* 0000:2a41 mov byte ptr [bx + 0x240e], 1 */
    TR(0x02a46); WW(DS_, SI, 0x25f5); /* 0000:2a46 mov word ptr [si], 0x25f5 */
L02a4a:
    TR(0x02a4a); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2a4a cwde  */
    TR(0x02a4b); BX = AX; /* 0000:2a4b mov bx, ax */
    TR(0x02a4d); BX <<= 1; /* 0000:2a4d shl bx, 1 */
    TR(0x02a4f); BX += AX; /* 0000:2a4f add bx, ax */
    TR(0x02a51); BX <<= 1; /* 0000:2a51 shl bx, 1 */
    TR(0x02a53); WW(DS_, (uint16_t)(BX + 0x2410), 0x200); /* 0000:2a53 mov word ptr [bx + 0x2410], 0x200 */
    TR(0x02a59); WW(DS_, (uint16_t)(SI + 0x2), 0x1ff); /* 0000:2a59 mov word ptr [si + 2], 0x1ff */
    TR(0x02a5e); goto L02a06; /* 0000:2a5e jmp 0x2a06 */
L02a60:
    TR(0x02a60); AX = 0x200; /* 0000:2a60 mov ax, 0x200 */
    TR(0x02a63); PUSH(AX); /* 0000:2a63 push ax */
    TR(0x02a64); PUSH(0x2a67); goto L03160; /* 0000:2a64 call 0x3160 */
L02a67:
    TR(0x02a67); SP += 0x2; /* 0000:2a67 add sp, 2 */
    TR(0x02a6a); WW(DS_, (uint16_t)(SI + 0x4), AX); /* 0000:2a6a mov word ptr [si + 4], ax */
    TR(0x02a6d); AX |= AX; /* 0000:2a6d or ax, ax */
    TR(0x02a6f); if ((uint16_t)AX == 0) goto L02a7d; /* 0000:2a6f je 0x2a7d */
    TR(0x02a71); WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) | 0x8)); /* 0000:2a71 or byte ptr [si + 6], 8 */
    TR(0x02a75); AX++; /* 0000:2a75 inc ax */
    TR(0x02a76); WW(DS_, SI, AX); /* 0000:2a76 mov word ptr [si], ax */
    TR(0x02a78); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2a78 mov al, byte ptr [si + 7] */
    TR(0x02a7b); goto L02a4a; /* 0000:2a7b jmp 0x2a4a */
L02a7d:
    TR(0x02a7d); WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) | 0x4)); /* 0000:2a7d or byte ptr [si + 6], 4 */
L02a81:
    TR(0x02a81); DI = 0x1; /* 0000:2a81 mov di, 1 */
    TR(0x02a84); PUSH(DI); /* 0000:2a84 push di */
    TR(0x02a85); AX = (uint16_t)(BP + 0x4); /* 0000:2a85 lea ax, [bp + 4] */
    TR(0x02a88); PUSH(AX); /* 0000:2a88 push ax */
    TR(0x02a89); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2a89 mov al, byte ptr [si + 7] */
    TR(0x02a8c); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2a8c cwde  */
    TR(0x02a8d); PUSH(AX); /* 0000:2a8d push ax */
    TR(0x02a8e); PUSH(0x2a91); goto L031e8; /* 0000:2a8e call 0x31e8 */
L02a91:
    TR(0x02a91); SP += 0x6; /* 0000:2a91 add sp, 6 */
    TR(0x02a94); WW(SS_, (uint16_t)(BP + 0xfffe), AX); /* 0000:2a94 mov word ptr [bp - 2], ax */
L02a97:
    TR(0x02a97); /* 0000:2a97 cmp word ptr [bp - 2], di */
    TR(0x02a9a); if (RW(SS_, (uint16_t)(BP + 0xfffe)) == DI) goto L02a9f; /* 0000:2a9a je 0x2a9f */
    TR(0x02a9c); goto L02996; /* 0000:2a9c jmp 0x2996 */
L02a9f:
    TR(0x02a9f); AL = RB(SS_, (uint16_t)(BP + 0x4)); /* 0000:2a9f mov al, byte ptr [bp + 4] */
    TR(0x02aa2); AH = 0; CF = 0; ZF = 1; /* 0000:2aa2 sub ah, ah */
L02aa4:
    TR(0x02aa4); SI = POP(); /* 0000:2aa4 pop si */
    TR(0x02aa5); DI = POP(); /* 0000:2aa5 pop di */
    TR(0x02aa6); SP = BP; /* 0000:2aa6 mov sp, bp */
    TR(0x02aa8); BP = POP(); /* 0000:2aa8 pop bp */
    TR(0x02aa9); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2aa9 ret  */

/* ---- f_0000_2aaa */
L02aaa:
    TR(0x02aaa); PUSH(BP); /* 0000:2aaa push bp */
    TR(0x02aab); BP = SP; /* 0000:2aab mov bp, sp */
    TR(0x02aad); PUSH(DI); /* 0000:2aad push di */
    TR(0x02aae); PUSH(SI); /* 0000:2aae push si */
    TR(0x02aaf); SI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2aaf mov si, word ptr [bp + 4] */
    TR(0x02ab2); WW(DS_, 0x24e8, (uint16_t)(RW(DS_, 0x24e8) + 1)); /* 0000:2ab2 inc word ptr [0x24e8] */
    TR(0x02ab6); /* 0000:2ab6 cmp si, 0x2376 */
    TR(0x02aba); if (SI != 0x2376) goto L02af5; /* 0000:2aba jne 0x2af5 */
    TR(0x02abc); /* 0000:2abc test byte ptr [si + 6], 0xc */
    TR(0x02ac0); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0xc) != 0) goto L02af5; /* 0000:2ac0 jne 0x2af5 */
    TR(0x02ac2); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2ac2 mov al, byte ptr [si + 7] */
    TR(0x02ac5); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2ac5 cwde  */
    TR(0x02ac6); CX = AX; /* 0000:2ac6 mov cx, ax */
    TR(0x02ac8); AX <<= 1; /* 0000:2ac8 shl ax, 1 */
    TR(0x02aca); AX += CX; /* 0000:2aca add ax, cx */
    TR(0x02acc); AX <<= 1; /* 0000:2acc shl ax, 1 */
    TR(0x02ace); DI = AX; /* 0000:2ace mov di, ax */
    TR(0x02ad0); { uint8_t a_ = RB(DS_, (uint16_t)(DI + 0x240e)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2ad0 test byte ptr [di + 0x240e], 1 */
    TR(0x02ad5); if (!ZF) goto L02af5; /* 0000:2ad5 jne 0x2af5 */
    TR(0x02ad7); WW(DS_, (uint16_t)(SI + 0x4), 0x25f4); /* 0000:2ad7 mov word ptr [si + 4], 0x25f4 */
    TR(0x02adc); WB(DS_, (uint16_t)(DI + 0x240e), 0x1); /* 0000:2adc mov byte ptr [di + 0x240e], 1 */
    TR(0x02ae1); WW(DS_, (uint16_t)(DI + 0x2410), 0x200); /* 0000:2ae1 mov word ptr [di + 0x2410], 0x200 */
L02ae7:
    TR(0x02ae7); WW(DS_, (uint16_t)(SI + 0x2), 0x200); /* 0000:2ae7 mov word ptr [si + 2], 0x200 */
    TR(0x02aec); WW(DS_, SI, 0x25f4); /* 0000:2aec mov word ptr [si], 0x25f4 */
    TR(0x02af0); AX = 0x1; /* 0000:2af0 mov ax, 1 */
    TR(0x02af3); goto L02b43; /* 0000:2af3 jmp 0x2b43 */
L02af5:
    TR(0x02af5); /* 0000:2af5 cmp si, 0x237e */
    TR(0x02af9); if (SI == 0x237e) goto L02b01; /* 0000:2af9 je 0x2b01 */
    TR(0x02afb); /* 0000:2afb cmp si, 0x238e */
    TR(0x02aff); if (SI != 0x238e) goto L02b41; /* 0000:2aff jne 0x2b41 */
L02b01:
    TR(0x02b01); /* 0000:2b01 test byte ptr [si + 6], 8 */
    TR(0x02b05); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x8) != 0) goto L02b41; /* 0000:2b05 jne 0x2b41 */
    TR(0x02b07); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2b07 mov al, byte ptr [si + 7] */
    TR(0x02b0a); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2b0a cwde  */
    TR(0x02b0b); CX = AX; /* 0000:2b0b mov cx, ax */
    TR(0x02b0d); AX <<= 1; /* 0000:2b0d shl ax, 1 */
    TR(0x02b0f); AX += CX; /* 0000:2b0f add ax, cx */
    TR(0x02b11); AX <<= 1; /* 0000:2b11 shl ax, 1 */
    TR(0x02b13); DI = AX; /* 0000:2b13 mov di, ax */
    TR(0x02b15); /* 0000:2b15 test byte ptr [di + 0x240e], 1 */
    TR(0x02b1a); if ((uint8_t)(RB(DS_, (uint16_t)(DI + 0x240e)) & 0x1) != 0) goto L02b41; /* 0000:2b1a jne 0x2b41 */
    TR(0x02b1c); /* 0000:2b1c cmp word ptr [0x237a], 0x25f4 */
    TR(0x02b22); if (RW(DS_, 0x237a) == 0x25f4) goto L02b41; /* 0000:2b22 je 0x2b41 */
    TR(0x02b24); WW(DS_, (uint16_t)(SI + 0x4), 0x25f4); /* 0000:2b24 mov word ptr [si + 4], 0x25f4 */
    TR(0x02b29); AL = RB(DS_, (uint16_t)(SI + 0x6)); /* 0000:2b29 mov al, byte ptr [si + 6] */
    TR(0x02b2c); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2b2c cwde  */
    TR(0x02b2d); WW(DS_, 0x25ec, AX); /* 0000:2b2d mov word ptr [0x25ec], ax */
    TR(0x02b30); WB(DS_, (uint16_t)(DI + 0x240e), 0x1); /* 0000:2b30 mov byte ptr [di + 0x240e], 1 */
    TR(0x02b35); WW(DS_, (uint16_t)(DI + 0x2410), 0x200); /* 0000:2b35 mov word ptr [di + 0x2410], 0x200 */
    TR(0x02b3b); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x6)), b_ = 0xfb; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2b3b and byte ptr [si + 6], 0xfb */
    TR(0x02b3f); goto L02ae7; /* 0000:2b3f jmp 0x2ae7 */
L02b41:
    TR(0x02b41); AX = 0; CF = 0; ZF = 1; /* 0000:2b41 sub ax, ax */
L02b43:
    TR(0x02b43); SI = POP(); /* 0000:2b43 pop si */
    TR(0x02b44); DI = POP(); /* 0000:2b44 pop di */
    TR(0x02b45); SP = BP; /* 0000:2b45 mov sp, bp */
    TR(0x02b47); BP = POP(); /* 0000:2b47 pop bp */
    TR(0x02b48); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2b48 ret  */

/* ---- f_0000_2b49 */
L02b49:
    TR(0x02b49); PUSH(BP); /* 0000:2b49 push bp */
    TR(0x02b4a); BP = SP; /* 0000:2b4a mov bp, sp */
    TR(0x02b4c); PUSH(DI); /* 0000:2b4c push di */
    TR(0x02b4d); PUSH(SI); /* 0000:2b4d push si */
    TR(0x02b4e); SI = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:2b4e mov si, word ptr [bp + 6] */
    TR(0x02b51); /* 0000:2b51 cmp word ptr [bp + 4], 0 */
    TR(0x02b55); if (RW(SS_, (uint16_t)(BP + 0x4)) != 0x0) goto L02b6a; /* 0000:2b55 jne 0x2b6a */
    TR(0x02b57); AX = RW(DS_, 0x237a); /* 0000:2b57 mov ax, word ptr [0x237a] */
    TR(0x02b5a); /* 0000:2b5a cmp word ptr [si + 4], ax */
    TR(0x02b5d); if (RW(DS_, (uint16_t)(SI + 0x4)) != AX) goto L02b6a; /* 0000:2b5d jne 0x2b6a */
    TR(0x02b5f); PUSH(SI); /* 0000:2b5f push si */
    TR(0x02b60); PUSH(0x2b63); goto L03076; /* 0000:2b60 call 0x3076 */
L02b63:
    TR(0x02b63); SP += 0x2; /* 0000:2b63 add sp, 2 */
    TR(0x02b66); AX = 0; CF = 0; ZF = 1; /* 0000:2b66 sub ax, ax */
    TR(0x02b68); goto L02bc9; /* 0000:2b68 jmp 0x2bc9 */
L02b6a:
    TR(0x02b6a); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0x4)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2b6a cmp word ptr [bp + 4], 0 */
    TR(0x02b6e); if (ZF) goto L02bc9; /* 0000:2b6e je 0x2bc9 */
    TR(0x02b70); /* 0000:2b70 cmp si, 0x2376 */
    TR(0x02b74); if (SI != 0x2376) goto L02b8e; /* 0000:2b74 jne 0x2b8e */
    TR(0x02b76); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2b76 mov al, byte ptr [si + 7] */
    TR(0x02b79); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2b79 cwde  */
    TR(0x02b7a); PUSH(AX); /* 0000:2b7a push ax */
    TR(0x02b7b); PUSH(0x2b7e); goto L030de; /* 0000:2b7b call 0x30de */
L02b7e:
    TR(0x02b7e); SP += 0x2; /* 0000:2b7e add sp, 2 */
    TR(0x02b81); AX |= AX; /* 0000:2b81 or ax, ax */
    TR(0x02b83); if ((uint16_t)AX == 0) goto L02b8e; /* 0000:2b83 je 0x2b8e */
    TR(0x02b85); PUSH(SI); /* 0000:2b85 push si */
    TR(0x02b86); PUSH(0x2b89); goto L03076; /* 0000:2b86 call 0x3076 */
L02b89:
    TR(0x02b89); SP += 0x2; /* 0000:2b89 add sp, 2 */
    TR(0x02b8c); goto L02ba9; /* 0000:2b8c jmp 0x2ba9 */
L02b8e:
    TR(0x02b8e); /* 0000:2b8e cmp si, 0x237e */
    TR(0x02b92); if (SI == 0x237e) goto L02b9a; /* 0000:2b92 je 0x2b9a */
    TR(0x02b94); { uint16_t a_ = SI, b_ = 0x238e; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2b94 cmp si, 0x238e */
    TR(0x02b98); if (!ZF) goto L02bc9; /* 0000:2b98 jne 0x2bc9 */
L02b9a:
    TR(0x02b9a); PUSH(SI); /* 0000:2b9a push si */
    TR(0x02b9b); PUSH(0x2b9e); goto L03076; /* 0000:2b9b call 0x3076 */
L02b9e:
    TR(0x02b9e); SP += 0x2; /* 0000:2b9e add sp, 2 */
    TR(0x02ba1); AL = RB(DS_, 0x25ec); /* 0000:2ba1 mov al, byte ptr [0x25ec] */
    TR(0x02ba4); AL &= 0x4; /* 0000:2ba4 and al, 4 */
    TR(0x02ba6); WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) | AL)); /* 0000:2ba6 or byte ptr [si + 6], al */
L02ba9:
    TR(0x02ba9); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:2ba9 mov al, byte ptr [si + 7] */
    TR(0x02bac); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2bac cwde  */
    TR(0x02bad); CX = AX; /* 0000:2bad mov cx, ax */
    TR(0x02baf); AX <<= 1; /* 0000:2baf shl ax, 1 */
    TR(0x02bb1); AX += CX; /* 0000:2bb1 add ax, cx */
    TR(0x02bb3); AX <<= 1; /* 0000:2bb3 shl ax, 1 */
    TR(0x02bb5); DI = AX; /* 0000:2bb5 mov di, ax */
    TR(0x02bb7); WB(DS_, (uint16_t)(DI + 0x240e), 0x0); /* 0000:2bb7 mov byte ptr [di + 0x240e], 0 */
    TR(0x02bbc); WW(DS_, (uint16_t)(DI + 0x2410), 0x0); /* 0000:2bbc mov word ptr [di + 0x2410], 0 */
    TR(0x02bc2); AX = 0; CF = 0; ZF = 1; /* 0000:2bc2 sub ax, ax */
    TR(0x02bc4); WW(DS_, SI, AX); /* 0000:2bc4 mov word ptr [si], ax */
    TR(0x02bc6); WW(DS_, (uint16_t)(SI + 0x4), AX); /* 0000:2bc6 mov word ptr [si + 4], ax */
L02bc9:
    TR(0x02bc9); SI = POP(); /* 0000:2bc9 pop si */
    TR(0x02bca); DI = POP(); /* 0000:2bca pop di */
    TR(0x02bcb); SP = BP; /* 0000:2bcb mov sp, bp */
    TR(0x02bcd); BP = POP(); /* 0000:2bcd pop bp */
    TR(0x02bce); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2bce ret  */

/* ---- f_0000_2bcf */
L02bcf:
    TR(0x02bcf); PUSH(SI); /* 0000:2bcf push si */
    TR(0x02bd0); SI = 0; /* 0000:2bd0 xor si, si */
    TR(0x02bd2); CX = 0x36; /* 0000:2bd2 mov cx, 0x36 */
    TR(0x02bd5); AH = 0; /* 0000:2bd5 xor ah, ah */
    TR(0x02bd7); DF = 0; /* 0000:2bd7 cld  */
L02bd8:
    TR(0x02bd8); LODSB(DS_); /* 0000:2bd8 lodsb al, byte ptr [si] */
    TR(0x02bd9); AH ^= AL; /* 0000:2bd9 xor ah, al */
    TR(0x02bdb); if (--CX) goto L02bd8; /* 0000:2bdb loop 0x2bd8 */
    TR(0x02bdd); { uint8_t a_ = AH, b_ = 0x55; unsigned r_ = (unsigned)(a_ ^ b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2bdd xor ah, 0x55 */
    TR(0x02be0); if (ZF) goto L02be9; /* 0000:2be0 je 0x2be9 */
    TR(0x02be2); AX = 0x1; /* 0000:2be2 mov ax, 1 */
    TR(0x02be5); PUSH(AX); /* 0000:2be5 push ax */
    TR(0x02be6); PUSH(0x2be9); goto L02ee7; /* 0000:2be6 call 0x2ee7 */
L02be9:
    TR(0x02be9); SI = POP(); /* 0000:2be9 pop si */
    TR(0x02bea); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2bea ret  */
L02c07:
    TR(0x02c07); BX = AX; /* 0000:2c07 mov bx, ax */
    TR(0x02c09); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2c09 mov dx, word ptr [bp + 4] */
    TR(0x02c0c); AX = 0x4300; /* 0000:2c0c mov ax, 0x4300 */
    TR(0x02c0f); do_int(0x21); /* 0000:2c0f int 0x21 */
L02c11:
    TR(0x02c11); /* 0000:2c11 test cx, 1 */
    TR(0x02c15); if ((uint16_t)(CX & 0x1) != 0) goto L02c1b; /* 0000:2c15 jne 0x2c1b */
L02c17:
    TR(0x02c17); CL = 0; /* 0000:2c17 xor cl, cl */
    TR(0x02c19); goto L02c1d; /* 0000:2c19 jmp 0x2c1d */
L02c1b:
    TR(0x02c1b); CL = 0x10; /* 0000:2c1b mov cl, 0x10 */
L02c1d:
    TR(0x02c1d); /* 0000:2c1d test word ptr [bp + 6], 0x4000 */
    TR(0x02c22); if ((uint16_t)(RW(SS_, (uint16_t)(BP + 0x6)) & 0x4000) != 0) goto L02c32; /* 0000:2c22 jne 0x2c32 */
L02c24:
    TR(0x02c24); /* 0000:2c24 test word ptr [bp + 6], 0x8000 */
    TR(0x02c29); if ((uint16_t)(RW(SS_, (uint16_t)(BP + 0x6)) & 0x8000) != 0) goto L02c35; /* 0000:2c29 jne 0x2c35 */
    TR(0x02c2b); /* 0000:2c2b test byte ptr [0x24e7], 0x80 */
    TR(0x02c30); if ((uint8_t)(RB(DS_, 0x24e7) & 0x80) != 0) goto L02c35; /* 0000:2c30 jne 0x2c35 */
L02c32:
    TR(0x02c32); CL |= 0x80; /* 0000:2c32 or cl, 0x80 */
L02c35:
    TR(0x02c35); { uint8_t a_ = CL, b_ = RB(DS_, 0x2369); unsigned r_ = (unsigned)(a_ | b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0); } /* 0000:2c35 or cl, byte ptr [0x2369] */
    TR(0x02c39); AX = 0x4400; /* 0000:2c39 mov ax, 0x4400 */
    TR(0x02c3c); do_int(0x21); /* 0000:2c3c int 0x21 */
L02c3e:
    TR(0x02c3e); if (!CF) goto L02c45; /* 0000:2c3e jae 0x2c45 */
    TR(0x02c40); AX = 0x5; /* 0000:2c40 mov ax, 5 */
    TR(0x02c43); goto L02c5b; /* 0000:2c43 jmp 0x2c5b */
L02c45:
    TR(0x02c45); CL |= 0x1; /* 0000:2c45 or cl, 1 */
    TR(0x02c48); AX = BX; /* 0000:2c48 mov ax, bx */
    TR(0x02c4a); /* 0000:2c4a test dl, 0x80 */
    TR(0x02c4d); if ((uint8_t)(DL & 0x80) == 0) goto L02c52; /* 0000:2c4d je 0x2c52 */
    TR(0x02c4f); CL |= 0x40; /* 0000:2c4f or cl, 0x40 */
L02c52:
    TR(0x02c52); WB(DS_, (uint16_t)(BX + 0x24ac), CL); /* 0000:2c52 mov byte ptr [bx + 0x24ac], cl */
    TR(0x02c56); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0xfd; unsigned r_ = (unsigned)(a_ & b_);   WB(DS_, (uint16_t)(BX + 0x24ac), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2c56 and byte ptr [bx + 0x24ac], 0xfd */
L02c5b:
    TR(0x02c5b); goto L02d93; /* 0000:2c5b jmp 0x2d93 */

/* ---- f_0000_2c5e */
L02c5e:
    TR(0x02c5e); AX = RW(DS_, 0x24a2); /* 0000:2c5e mov ax, word ptr [0x24a2] */
    TR(0x02c61); AX = (uint16_t)~AX; /* 0000:2c61 not ax */
    TR(0x02c63); AX &= CX; /* 0000:2c63 and ax, cx */
    TR(0x02c65); CX &= 0xc000; /* 0000:2c65 and cx, 0xc000 */
    TR(0x02c69); { uint8_t a_ = AL, b_ = 0x80; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2c69 test al, 0x80 */
    TR(0x02c6b); if (!ZF) goto L02c70; /* 0000:2c6b jne 0x2c70 */
    TR(0x02c6d); { uint8_t a_ = CL, b_ = 0x1; unsigned r_ = (unsigned)(a_ | b_);   CL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2c6d or cl, 1 */
L02c70:
    TR(0x02c70); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2c70 ret  */

/* ---- f_0000_2c71 */
L02c71:
    TR(0x02c71); AH = 0x30; /* 0000:2c71 mov ah, 0x30 */
    TR(0x02c73); do_int(0x21); /* 0000:2c73 int 0x21 */
L02c75:
    TR(0x02c75); WW(DS_, 0x24a8, AX); /* 0000:2c75 mov word ptr [0x24a8], ax */
    TR(0x02c78); BX = 0x4; /* 0000:2c78 mov bx, 4 */
L02c7b:
    TR(0x02c7b); AX = 0x4400; /* 0000:2c7b mov ax, 0x4400 */
    TR(0x02c7e); do_int(0x21); /* 0000:2c7e int 0x21 */
L02c80:
    TR(0x02c80); if (CF) goto L02c8c; /* 0000:2c80 jb 0x2c8c */
L02c82:
    TR(0x02c82); /* 0000:2c82 test dl, 0x80 */
    TR(0x02c85); if ((uint8_t)(DL & 0x80) == 0) goto L02c8c; /* 0000:2c85 je 0x2c8c */
L02c87:
    TR(0x02c87); WB(DS_, (uint16_t)(BX + 0x24ac), (uint8_t)(RB(DS_, (uint16_t)(BX + 0x24ac)) | 0x40)); /* 0000:2c87 or byte ptr [bx + 0x24ac], 0x40 */
L02c8c:
    TR(0x02c8c); BX--; /* 0000:2c8c dec bx */
    TR(0x02c8d); if ((int16_t)BX >= 0) goto L02c7b; /* 0000:2c8d jns 0x2c7b */
L02c8f:
    TR(0x02c8f); AX = 0x3500; /* 0000:2c8f mov ax, 0x3500 */
    TR(0x02c92); do_int(0x21); /* 0000:2c92 int 0x21 */
L02c94:
    TR(0x02c94); WW(DS_, 0x2494, BX); /* 0000:2c94 mov word ptr [0x2494], bx */
    TR(0x02c98); WW(DS_, 0x2496, ES_); /* 0000:2c98 mov word ptr [0x2496], es */
    TR(0x02c9c); PUSH(CS_); /* 0000:2c9c push cs */
    TR(0x02c9d); DS_ = POP(); /* 0000:2c9d pop ds */
    TR(0x02c9e); AX = 0x2500; /* 0000:2c9e mov ax, 0x2500 */
    TR(0x02ca1); DX = 0x26f2; /* 0000:2ca1 mov dx, 0x26f2 */
    TR(0x02ca4); do_int(0x21); /* 0000:2ca4 int 0x21 */
L02ca6:
    TR(0x02ca6); PUSH(SS_); /* 0000:2ca6 push ss */
    TR(0x02ca7); DS_ = POP(); /* 0000:2ca7 pop ds */
    TR(0x02ca8); CX = RW(DS_, 0x2504); /* 0000:2ca8 mov cx, word ptr [0x2504] */
    TR(0x02cac); if (CX == 0) goto L02cd5; /* 0000:2cac jcxz 0x2cd5 */
    TR(0x02cae); ES_ = RW(DS_, 0x24a6); /* 0000:2cae mov es, word ptr [0x24a6] */
    TR(0x02cb2); SI = RW(ES_, 0x2c); /* 0000:2cb2 mov si, word ptr es:[0x2c] */
    TR(0x02cb7); { uint16_t o_ = RW(DS_, 0x2506), s_ = RW(DS_, (uint16_t)(0x2506 + 2)); AX = o_; DS_ = s_; } /* 0000:2cb7 lds ax, ptr [0x2506] */
    TR(0x02cbb); DX = DS_; /* 0000:2cbb mov dx, ds */
    TR(0x02cbd); BX = 0; CF = 0; ZF = 1; /* 0000:2cbd xor bx, bx */
    TR(0x02cbf); { uint16_t o_ = RW(SS_, 0x2502), s_ = RW(SS_, (uint16_t)(0x2502 + 2));   PUSH(CS_); PUSH(0x2cc4); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 0000:2cbf lcall ss:[0x2502] */
L02cc4:
    TR(0x02cc4); { uint16_t o_ = RW(SS_, 0x250a), s_ = RW(SS_, (uint16_t)(0x250a + 2)); AX = o_; DS_ = s_; } /* 0000:2cc4 lds ax, ptr ss:[0x250a] */
    TR(0x02cc9); DX = DS_; /* 0000:2cc9 mov dx, ds */
    TR(0x02ccb); BX = 0x3; /* 0000:2ccb mov bx, 3 */
    TR(0x02cce); { uint16_t o_ = RW(SS_, 0x2502), s_ = RW(SS_, (uint16_t)(0x2502 + 2));   PUSH(CS_); PUSH(0x2cd3); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 0000:2cce lcall ss:[0x2502] */
L02cd3:
    TR(0x02cd3); PUSH(SS_); /* 0000:2cd3 push ss */
    TR(0x02cd4); DS_ = POP(); /* 0000:2cd4 pop ds */
L02cd5:
    TR(0x02cd5); ES_ = RW(DS_, 0x24a6); /* 0000:2cd5 mov es, word ptr [0x24a6] */
    TR(0x02cd9); CX = RW(ES_, 0x2c); /* 0000:2cd9 mov cx, word ptr es:[0x2c] */
    TR(0x02cde); if (CX == 0) goto L02d14; /* 0000:2cde jcxz 0x2d14 */
L02ce0:
    TR(0x02ce0); ES_ = CX; /* 0000:2ce0 mov es, cx */
    TR(0x02ce2); DI = 0; /* 0000:2ce2 xor di, di */
L02ce4:
    TR(0x02ce4); { uint8_t a_ = RB(ES_, DI), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:2ce4 cmp byte ptr es:[di], 0 */
    TR(0x02ce8); if (ZF) goto L02d14; /* 0000:2ce8 je 0x2d14 */
L02cea:
    TR(0x02cea); CX = 0xc; /* 0000:2cea mov cx, 0xc */
    TR(0x02ced); SI = 0x2488; /* 0000:2ced mov si, 0x2488 */
    TR(0x02cf0); while (CX) { uint8_t a_ = RB(DS_, SI), b_ = RB(ES_, DI); SI += DF ? -1 : 1; DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(ZF)) break; } /* 0000:2cf0 repe cmpsb byte ptr [si], byte ptr es:[di] */
L02cf2:
    TR(0x02cf2); if (ZF) goto L02cff; /* 0000:2cf2 je 0x2cff */
L02cf4:
    TR(0x02cf4); CX = 0x7fff; /* 0000:2cf4 mov cx, 0x7fff */
    TR(0x02cf7); AX = 0; ZF = 1; /* 0000:2cf7 xor ax, ax */
L02cf9:
    TR(0x02cf9); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2cf9 repne scasb al, byte ptr es:[di] */
L02cfb:
    TR(0x02cfb); if (!ZF) goto L02d14; /* 0000:2cfb jne 0x2d14 */
L02cfd:
    TR(0x02cfd); goto L02ce4; /* 0000:2cfd jmp 0x2ce4 */
L02cff:
    TR(0x02cff); PUSH(ES_); /* 0000:2cff push es */
    TR(0x02d00); PUSH(DS_); /* 0000:2d00 push ds */
    TR(0x02d01); ES_ = POP(); /* 0000:2d01 pop es */
    TR(0x02d02); DS_ = POP(); /* 0000:2d02 pop ds */
    TR(0x02d03); SI = DI; /* 0000:2d03 mov si, di */
    TR(0x02d05); DI = 0x24ac; /* 0000:2d05 mov di, 0x24ac */
    TR(0x02d08); LODSB(DS_); /* 0000:2d08 lodsb al, byte ptr [si] */
    TR(0x02d09); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2d09 cwde  */
    TR(0x02d0a); { uint16_t t_ = CX; CX = AX; AX = t_; } /* 0000:2d0a xchg cx, ax */
L02d0b:
    TR(0x02d0b); LODSB(DS_); /* 0000:2d0b lodsb al, byte ptr [si] */
    TR(0x02d0c); AL++; /* 0000:2d0c inc al */
    TR(0x02d0e); if ((uint8_t)AL == 0) goto L02d11; /* 0000:2d0e je 0x2d11 */
    TR(0x02d10); AX--; /* 0000:2d10 dec ax */
L02d11:
    TR(0x02d11); STOSB(); /* 0000:2d11 stosb byte ptr es:[di], al */
    TR(0x02d12); if (--CX) goto L02d0b; /* 0000:2d12 loop 0x2d0b */
L02d14:
    TR(0x02d14); PUSH(SS_); /* 0000:2d14 push ss */
    TR(0x02d15); DS_ = POP(); /* 0000:2d15 pop ds */
    TR(0x02d16); SI = 0x250e; /* 0000:2d16 mov si, 0x250e */
    TR(0x02d19); DI = 0x250e; /* 0000:2d19 mov di, 0x250e */
    TR(0x02d1c); PUSH(0x2d1f); goto L02d7c; /* 0000:2d1c call 0x2d7c */
L02d1f:
    TR(0x02d1f); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d1f ret  */

/* ---- f_0000_2d20 */
L02d20:
    TR(0x02d20); PUSH(BP); /* 0000:2d20 push bp */
    TR(0x02d21); BP = SP; /* 0000:2d21 mov bp, sp */
    TR(0x02d23); SI = 0x25ee; /* 0000:2d23 mov si, 0x25ee */
    TR(0x02d26); DI = 0x25ee; /* 0000:2d26 mov di, 0x25ee */
    TR(0x02d29); PUSH(0x2d2c); goto L02d7c; /* 0000:2d29 call 0x2d7c */
L02d2c:
    TR(0x02d2c); SI = 0x250e; /* 0000:2d2c mov si, 0x250e */
    TR(0x02d2f); DI = 0x2510; /* 0000:2d2f mov di, 0x2510 */
    TR(0x02d32); PUSH(0x2d35); goto L02d7c; /* 0000:2d32 call 0x2d7c */
L02d35:
    TR(0x02d35); goto L02d3a; /* 0000:2d35 jmp 0x2d3a */

/* ---- f_0000_2d37 */
L02d37:
    TR(0x02d37); PUSH(BP); /* 0000:2d37 push bp */
    TR(0x02d38); BP = SP; /* 0000:2d38 mov bp, sp */
L02d3a:
    TR(0x02d3a); SI = 0x2510; /* 0000:2d3a mov si, 0x2510 */
    TR(0x02d3d); DI = 0x2510; /* 0000:2d3d mov di, 0x2510 */
    TR(0x02d40); PUSH(0x2d43); goto L02d7c; /* 0000:2d40 call 0x2d7c */
L02d43:
    TR(0x02d43); PUSH(0x2d46); goto L02bcf; /* 0000:2d43 call 0x2bcf */
L02d46:
    TR(0x02d46); CX = 0x14; /* 0000:2d46 mov cx, 0x14 */
    TR(0x02d49); BX = 0; /* 0000:2d49 xor bx, bx */
L02d4b:
    TR(0x02d4b); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2d4b test byte ptr [bx + 0x24ac], 1 */
    TR(0x02d50); if (ZF) goto L02d56; /* 0000:2d50 je 0x2d56 */
    TR(0x02d52); AH = 0x3e; /* 0000:2d52 mov ah, 0x3e */
    TR(0x02d54); do_int(0x21); /* 0000:2d54 int 0x21 */
L02d56:
    TR(0x02d56); { uint16_t a_ = BX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2d56 inc bx */
    TR(0x02d57); if (--CX) goto L02d4b; /* 0000:2d57 loop 0x2d4b */
    TR(0x02d59); PUSH(0x2d5c); goto L02d63; /* 0000:2d59 call 0x2d63 */
L02d5c:
    TR(0x02d5c); AX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2d5c mov ax, word ptr [bp + 4] */
    TR(0x02d5f); AH = 0x4c; /* 0000:2d5f mov ah, 0x4c */
    TR(0x02d61); do_int(0x21); /* 0000:2d61 int 0x21 */

/* ---- f_0000_2d63 */
L02d63:
    TR(0x02d63); CX = RW(DS_, 0x2504); /* 0000:2d63 mov cx, word ptr [0x2504] */
    TR(0x02d67); if (CX == 0) goto L02d70; /* 0000:2d67 jcxz 0x2d70 */
    TR(0x02d69); BX = 0x2; /* 0000:2d69 mov bx, 2 */
    TR(0x02d6c); { uint16_t o_ = RW(DS_, 0x2502), s_ = RW(DS_, (uint16_t)(0x2502 + 2));   PUSH(CS_); PUSH(0x2d70); CS_ = s_; jkey = KEY(s_, o_); goto dispatch; } /* 0000:2d6c lcall [0x2502] */
L02d70:
    TR(0x02d70); PUSH(DS_); /* 0000:2d70 push ds */
    TR(0x02d71); { uint16_t o_ = RW(DS_, 0x2494), s_ = RW(DS_, (uint16_t)(0x2494 + 2)); DX = o_; DS_ = s_; } /* 0000:2d71 lds dx, ptr [0x2494] */
    TR(0x02d75); AX = 0x2500; /* 0000:2d75 mov ax, 0x2500 */
    TR(0x02d78); do_int(0x21); /* 0000:2d78 int 0x21 */
    TR(0x02d7a); DS_ = POP(); /* 0000:2d7a pop ds */
    TR(0x02d7b); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d7b ret  */

/* ---- f_0000_2d7c */
L02d7c:
    TR(0x02d7c); { uint16_t a_ = SI, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2d7c cmp si, di */
    TR(0x02d7e); if (!CF) goto L02d8a; /* 0000:2d7e jae 0x2d8a */
    TR(0x02d80); DI--; /* 0000:2d80 dec di */
    TR(0x02d81); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2d81 dec di */
    TR(0x02d82); CX = RW(DS_, DI); /* 0000:2d82 mov cx, word ptr [di] */
    TR(0x02d84); if (CX == 0) goto L02d7c; /* 0000:2d84 jcxz 0x2d7c */
    TR(0x02d86); { uint16_t o_ = CX; PUSH(0x2d88); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d86 call cx */
L02d88:
    TR(0x02d88); goto L02d7c; /* 0000:2d88 jmp 0x2d7c */
L02d8a:
    TR(0x02d8a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d8a ret  */
L02d8b:
    TR(0x02d8b); if (CF) goto L02d95; /* 0000:2d8b jb 0x2d95 */
L02d8d:
    TR(0x02d8d); AX = 0; CF = 0; ZF = 1; /* 0000:2d8d xor ax, ax */
    TR(0x02d8f); SP = BP; /* 0000:2d8f mov sp, bp */
    TR(0x02d91); BP = POP(); /* 0000:2d91 pop bp */
    TR(0x02d92); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d92 ret  */
L02d93:
    TR(0x02d93); if (!CF) goto L02d9b; /* 0000:2d93 jae 0x2d9b */
L02d95:
    TR(0x02d95); PUSH(0x2d98); goto L02da5; /* 0000:2d95 call 0x2da5 */
L02d98:
    TR(0x02d98); AX = 0xffff; /* 0000:2d98 mov ax, 0xffff */
L02d9b:
    TR(0x02d9b); SP = BP; /* 0000:2d9b mov sp, bp */
    TR(0x02d9d); BP = POP(); /* 0000:2d9d pop bp */
    TR(0x02d9e); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2d9e ret  */

/* ---- f_0000_2da5 */
L02da5:
    TR(0x02da5); WB(DS_, 0x24aa, AL); /* 0000:2da5 mov byte ptr [0x24aa], al */
    TR(0x02da8); { uint8_t a_ = AH, b_ = AH; unsigned r_ = (unsigned)(a_ | b_);   AH = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:2da8 or ah, ah */
    TR(0x02daa); if (!ZF) goto L02dcf; /* 0000:2daa jne 0x2dcf */
    TR(0x02dac); /* 0000:2dac cmp byte ptr [0x24a8], 3 */
    TR(0x02db1); if (RB(DS_, 0x24a8) < 0x3) goto L02dc0; /* 0000:2db1 jb 0x2dc0 */
    TR(0x02db3); { uint8_t a_ = AL, b_ = 0x22; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2db3 cmp al, 0x22 */
    TR(0x02db5); if (!CF) goto L02dc4; /* 0000:2db5 jae 0x2dc4 */
    TR(0x02db7); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2db7 cmp al, 0x20 */
    TR(0x02db9); if (CF) goto L02dc0; /* 0000:2db9 jb 0x2dc0 */
    TR(0x02dbb); AL = 0x5; /* 0000:2dbb mov al, 5 */
    TR(0x02dbd); goto L02dc6; /* 0000:2dbd jmp 0x2dc6 */
L02dc0:
    TR(0x02dc0); { uint8_t a_ = AL, b_ = 0x13; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2dc0 cmp al, 0x13 */
    TR(0x02dc2); if (CF || ZF) goto L02dc6; /* 0000:2dc2 jbe 0x2dc6 */
L02dc4:
    TR(0x02dc4); AL = 0x13; /* 0000:2dc4 mov al, 0x13 */
L02dc6:
    TR(0x02dc6); BX = 0x24d0; /* 0000:2dc6 mov bx, 0x24d0 */
    TR(0x02dc9); AL = RB(DS_, (uint16_t)(BX + AL)); /* 0000:2dc9 xlatb  */
L02dca:
    TR(0x02dca); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2dca cwde  */
    TR(0x02dcb); WW(DS_, 0x24a0, AX); /* 0000:2dcb mov word ptr [0x24a0], ax */
    TR(0x02dce); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2dce ret  */
L02dcf:
    TR(0x02dcf); AL = AH; /* 0000:2dcf mov al, ah */
    TR(0x02dd1); goto L02dca; /* 0000:2dd1 jmp 0x2dca */

/* ---- f_0000_2dd3 */
L02dd3:
    TR(0x02dd3); PUSH(BP); /* 0000:2dd3 push bp */
    TR(0x02dd4); BP = SP; /* 0000:2dd4 mov bp, sp */
    TR(0x02dd6); SP -= 0x6; /* 0000:2dd6 sub sp, 6 */
    TR(0x02dd9); PUSH(DI); /* 0000:2dd9 push di */
    TR(0x02dda); PUSH(SI); /* 0000:2dda push si */
    TR(0x02ddb); SI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2ddb mov si, word ptr [bp + 4] */
    TR(0x02dde); DI = RW(SS_, (uint16_t)(BP + 0xa)); /* 0000:2dde mov di, word ptr [bp + 0xa] */
    TR(0x02de1); AX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:2de1 mov ax, word ptr [bp + 6] */
    TR(0x02de4); { uint32_t p_ = (uint32_t)AX * RW(SS_, (uint16_t)(BP + 0x8)); AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); } /* 0000:2de4 mul word ptr [bp + 8] */
    TR(0x02de7); WW(SS_, (uint16_t)(BP + 0xfffa), AX); /* 0000:2de7 mov word ptr [bp - 6], ax */
    TR(0x02dea); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:2dea mov word ptr [bp - 4], ax */
    TR(0x02ded); /* 0000:2ded cmp word ptr [bp + 6], 0 */
    TR(0x02df1); if (RW(SS_, (uint16_t)(BP + 0x6)) == 0x0) goto L02df9; /* 0000:2df1 je 0x2df9 */
    TR(0x02df3); /* 0000:2df3 cmp word ptr [bp + 8], 0 */
    TR(0x02df7); if (RW(SS_, (uint16_t)(BP + 0x8)) != 0x0) goto L02dfe; /* 0000:2df7 jne 0x2dfe */
L02df9:
    TR(0x02df9); AX = 0; CF = 0; ZF = 1; /* 0000:2df9 sub ax, ax */
    TR(0x02dfb); goto L02eb1; /* 0000:2dfb jmp 0x2eb1 */
L02dfe:
    TR(0x02dfe); /* 0000:2dfe test byte ptr [di + 6], 8 */
    TR(0x02e02); if ((uint8_t)(RB(DS_, (uint16_t)(DI + 0x6)) & 0x8) != 0) goto L02e17; /* 0000:2e02 jne 0x2e17 */
    TR(0x02e04); AL = RB(DS_, (uint16_t)(DI + 0x7)); /* 0000:2e04 mov al, byte ptr [di + 7] */
    TR(0x02e07); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2e07 cwde  */
    TR(0x02e08); BX = AX; /* 0000:2e08 mov bx, ax */
    TR(0x02e0a); BX <<= 1; /* 0000:2e0a shl bx, 1 */
    TR(0x02e0c); BX += AX; /* 0000:2e0c add bx, ax */
    TR(0x02e0e); BX <<= 1; /* 0000:2e0e shl bx, 1 */
    TR(0x02e10); /* 0000:2e10 test byte ptr [bx + 0x240e], 1 */
    TR(0x02e15); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x240e)) & 0x1) == 0) goto L02e8c; /* 0000:2e15 je 0x2e8c */
L02e17:
    TR(0x02e17); /* 0000:2e17 cmp word ptr [bp - 4], 0 */
    TR(0x02e1b); if (RW(SS_, (uint16_t)(BP + 0xfffc)) != 0x0) goto L02e20; /* 0000:2e1b jne 0x2e20 */
    TR(0x02e1d); goto L02ea6; /* 0000:2e1d jmp 0x2ea6 */
L02e20:
    TR(0x02e20); AX = RW(SS_, (uint16_t)(BP + 0xfffc)); /* 0000:2e20 mov ax, word ptr [bp - 4] */
    TR(0x02e23); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x2)), b_ = AX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2e23 cmp word ptr [di + 2], ax */
    TR(0x02e26); if (CF) goto L02e41; /* 0000:2e26 jb 0x2e41 */
    TR(0x02e28); PUSH(AX); /* 0000:2e28 push ax */
    TR(0x02e29); PUSH(SI); /* 0000:2e29 push si */
    TR(0x02e2a); PUSH(RW(DS_, DI)); /* 0000:2e2a push word ptr [di] */
    TR(0x02e2c); PUSH(0x2e2f); goto L03100; /* 0000:2e2c call 0x3100 */
L02e2f:
    TR(0x02e2f); SP += 0x6; /* 0000:2e2f add sp, 6 */
    TR(0x02e32); AX = RW(SS_, (uint16_t)(BP + 0xfffc)); /* 0000:2e32 mov ax, word ptr [bp - 4] */
    TR(0x02e35); WW(DS_, (uint16_t)(DI + 0x2), (uint16_t)(RW(DS_, (uint16_t)(DI + 0x2)) - AX)); /* 0000:2e35 sub word ptr [di + 2], ax */
    TR(0x02e38); WW(DS_, DI, (uint16_t)(RW(DS_, DI) + AX)); /* 0000:2e38 add word ptr [di], ax */
    TR(0x02e3a); WW(SS_, (uint16_t)(BP + 0xfffc), 0x0); /* 0000:2e3a mov word ptr [bp - 4], 0 */
    TR(0x02e3f); goto L02e17; /* 0000:2e3f jmp 0x2e17 */
L02e41:
    TR(0x02e41); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x2)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2e41 cmp word ptr [di + 2], 0 */
    TR(0x02e45); if (ZF) goto L02e64; /* 0000:2e45 je 0x2e64 */
    TR(0x02e47); PUSH(RW(DS_, (uint16_t)(DI + 0x2))); /* 0000:2e47 push word ptr [di + 2] */
    TR(0x02e4a); PUSH(SI); /* 0000:2e4a push si */
    TR(0x02e4b); PUSH(RW(DS_, DI)); /* 0000:2e4b push word ptr [di] */
    TR(0x02e4d); PUSH(0x2e50); goto L03100; /* 0000:2e4d call 0x3100 */
L02e50:
    TR(0x02e50); SP += 0x6; /* 0000:2e50 add sp, 6 */
    TR(0x02e53); AX = RW(DS_, (uint16_t)(DI + 0x2)); /* 0000:2e53 mov ax, word ptr [di + 2] */
    TR(0x02e56); WW(DS_, DI, (uint16_t)(RW(DS_, DI) + AX)); /* 0000:2e56 add word ptr [di], ax */
    TR(0x02e58); WW(SS_, (uint16_t)(BP + 0xfffc), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfffc)) - AX)); /* 0000:2e58 sub word ptr [bp - 4], ax */
    TR(0x02e5b); SI += AX; /* 0000:2e5b add si, ax */
    TR(0x02e5d); WW(DS_, (uint16_t)(DI + 0x2), 0x0); /* 0000:2e5d mov word ptr [di + 2], 0 */
    TR(0x02e62); goto L02e17; /* 0000:2e62 jmp 0x2e17 */
L02e64:
    TR(0x02e64); { uint16_t a_ = RW(DS_, (uint16_t)(DI + 0x2)), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WW(DS_, (uint16_t)(DI + 0x2), (uint16_t)r_);   SF = ((r_ >> 15) & 1); } /* 0000:2e64 dec word ptr [di + 2] */
    TR(0x02e67); if (SF) goto L02e75; /* 0000:2e67 js 0x2e75 */
    TR(0x02e69); AL = RB(DS_, SI); /* 0000:2e69 mov al, byte ptr [si] */
    TR(0x02e6b); BX = RW(DS_, DI); /* 0000:2e6b mov bx, word ptr [di] */
    TR(0x02e6d); WW(DS_, DI, (uint16_t)(RW(DS_, DI) + 1)); /* 0000:2e6d inc word ptr [di] */
    TR(0x02e6f); WB(DS_, BX, AL); /* 0000:2e6f mov byte ptr [bx], al */
    TR(0x02e71); AH = 0; /* 0000:2e71 sub ah, ah */
    TR(0x02e73); goto L02e80; /* 0000:2e73 jmp 0x2e80 */
L02e75:
    TR(0x02e75); PUSH(DI); /* 0000:2e75 push di */
    TR(0x02e76); AL = RB(DS_, SI); /* 0000:2e76 mov al, byte ptr [si] */
    TR(0x02e78); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2e78 cwde  */
    TR(0x02e79); PUSH(AX); /* 0000:2e79 push ax */
    TR(0x02e7a); PUSH(0x2e7d); goto L0297f; /* 0000:2e7a call 0x297f */
L02e7d:
    TR(0x02e7d); SP += 0x4; /* 0000:2e7d add sp, 4 */
L02e80:
    TR(0x02e80); /* 0000:2e80 test byte ptr [di + 6], 0x20 */
    TR(0x02e84); if ((uint8_t)(RB(DS_, (uint16_t)(DI + 0x6)) & 0x20) != 0) goto L02ea6; /* 0000:2e84 jne 0x2ea6 */
    TR(0x02e86); SI++; /* 0000:2e86 inc si */
    TR(0x02e87); WW(SS_, (uint16_t)(BP + 0xfffc), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfffc)) - 1)); /* 0000:2e87 dec word ptr [bp - 4] */
    TR(0x02e8a); goto L02e17; /* 0000:2e8a jmp 0x2e17 */
L02e8c:
    TR(0x02e8c); PUSH(RW(SS_, (uint16_t)(BP + 0xfffc))); /* 0000:2e8c push word ptr [bp - 4] */
    TR(0x02e8f); PUSH(SI); /* 0000:2e8f push si */
    TR(0x02e90); AL = RB(DS_, (uint16_t)(DI + 0x7)); /* 0000:2e90 mov al, byte ptr [di + 7] */
    TR(0x02e93); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2e93 cwde  */
    TR(0x02e94); PUSH(AX); /* 0000:2e94 push ax */
    TR(0x02e95); PUSH(0x2e98); goto L031e8; /* 0000:2e95 call 0x31e8 */
L02e98:
    TR(0x02e98); SP += 0x6; /* 0000:2e98 add sp, 6 */
    TR(0x02e9b); WW(SS_, (uint16_t)(BP + 0xfffe), AX); /* 0000:2e9b mov word ptr [bp - 2], ax */
    TR(0x02e9e); /* 0000:2e9e cmp ax, 0xffff */
    TR(0x02ea1); if (AX == 0xffff) goto L02ea6; /* 0000:2ea1 je 0x2ea6 */
    TR(0x02ea3); WW(SS_, (uint16_t)(BP + 0xfffc), (uint16_t)(RW(SS_, (uint16_t)(BP + 0xfffc)) - AX)); /* 0000:2ea3 sub word ptr [bp - 4], ax */
L02ea6:
    TR(0x02ea6); AX = RW(SS_, (uint16_t)(BP + 0xfffa)); /* 0000:2ea6 mov ax, word ptr [bp - 6] */
    TR(0x02ea9); AX -= RW(SS_, (uint16_t)(BP + 0xfffc)); /* 0000:2ea9 sub ax, word ptr [bp - 4] */
    TR(0x02eac); DX = 0; /* 0000:2eac sub dx, dx */
    TR(0x02eae); { uint16_t d_ = RW(SS_, (uint16_t)(BP + 0x6)); uint32_t n_ = ((uint32_t)DX << 16) | AX; if (!d_ || n_ / d_ > 0xffff) bb_fault(0x02eae, 1); AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ % d_); } /* 0000:2eae div word ptr [bp + 6] */
L02eb1:
    TR(0x02eb1); SI = POP(); /* 0000:2eb1 pop si */
    TR(0x02eb2); DI = POP(); /* 0000:2eb2 pop di */
    TR(0x02eb3); SP = BP; /* 0000:2eb3 mov sp, bp */
    TR(0x02eb5); BP = POP(); /* 0000:2eb5 pop bp */
    TR(0x02eb6); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2eb6 ret  */

/* ---- f_0000_2eb7 */
L02eb7:
    TR(0x02eb7); PUSH(BP); /* 0000:2eb7 push bp */
    TR(0x02eb8); BP = SP; /* 0000:2eb8 mov bp, sp */
    TR(0x02eba); PUSH(SI); /* 0000:2eba push si */
    TR(0x02ebb); PUSH(DI); /* 0000:2ebb push di */
    TR(0x02ebc); AX = SEG(0x1767); /* 0000:2ebc mov ax, 0x1767 */
    TR(0x02ebf); DS_ = AX; /* 0000:2ebf mov ds, ax */
    TR(0x02ec1); PUSH(DS_); /* 0000:2ec1 push ds */
    TR(0x02ec2); ES_ = POP(); /* 0000:2ec2 pop es */
    TR(0x02ec3); DX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:2ec3 mov dx, word ptr [bp + 4] */
    TR(0x02ec6); SI = 0x2518; /* 0000:2ec6 mov si, 0x2518 */
L02ec9:
    TR(0x02ec9); LODSW(DS_); /* 0000:2ec9 lodsw ax, word ptr [si] */
    TR(0x02eca); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2eca cmp ax, dx */
    TR(0x02ecc); if (ZF) goto L02ede; /* 0000:2ecc je 0x2ede */
    TR(0x02ece); { uint16_t a_ = AX, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2ece inc ax */
    TR(0x02ecf); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 0000:2ecf xchg si, ax */
    TR(0x02ed0); if (ZF) goto L02ede; /* 0000:2ed0 je 0x2ede */
    TR(0x02ed2); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 0000:2ed2 xchg di, ax */
    TR(0x02ed3); AX = 0; /* 0000:2ed3 xor ax, ax */
    TR(0x02ed5); CX = 0xffff; /* 0000:2ed5 mov cx, 0xffff */
    TR(0x02ed8); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2ed8 repne scasb al, byte ptr es:[di] */
    TR(0x02eda); SI = DI; /* 0000:2eda mov si, di */
    TR(0x02edc); goto L02ec9; /* 0000:2edc jmp 0x2ec9 */
L02ede:
    TR(0x02ede); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 0000:2ede xchg si, ax */
    TR(0x02edf); DI = POP(); /* 0000:2edf pop di */
    TR(0x02ee0); SI = POP(); /* 0000:2ee0 pop si */
    TR(0x02ee1); SP = BP; /* 0000:2ee1 mov sp, bp */
    TR(0x02ee3); BP = POP(); /* 0000:2ee3 pop bp */
    TR(0x02ee4); { uint16_t o_ = POP(); SP += 2; jkey = 0x00000 + o_; goto dispatch; } /* 0000:2ee4 ret 2 */

/* ---- f_0000_2ee7 */
L02ee7:
    TR(0x02ee7); PUSH(BP); /* 0000:2ee7 push bp */
    TR(0x02ee8); BP = SP; /* 0000:2ee8 mov bp, sp */
    TR(0x02eea); PUSH(DI); /* 0000:2eea push di */
    TR(0x02eeb); PUSH(RW(SS_, (uint16_t)(BP + 0x4))); /* 0000:2eeb push word ptr [bp + 4] */
    TR(0x02eee); PUSH(0x2ef1); goto L02eb7; /* 0000:2eee call 0x2eb7 */
L02ef1:
    TR(0x02ef1); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:2ef1 or ax, ax */
    TR(0x02ef3); if (ZF) goto L02f09; /* 0000:2ef3 je 0x2f09 */
    TR(0x02ef5); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:2ef5 xchg dx, ax */
    TR(0x02ef6); DI = DX; /* 0000:2ef6 mov di, dx */
    TR(0x02ef8); AX = 0; /* 0000:2ef8 xor ax, ax */
    TR(0x02efa); CX = 0xffff; /* 0000:2efa mov cx, 0xffff */
    TR(0x02efd); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2efd repne scasb al, byte ptr es:[di] */
    TR(0x02eff); CX = (uint16_t)~CX; /* 0000:2eff not cx */
    TR(0x02f01); { uint16_t a_ = CX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:2f01 dec cx */
    TR(0x02f02); BX = 0x2; /* 0000:2f02 mov bx, 2 */
    TR(0x02f05); AH = 0x40; /* 0000:2f05 mov ah, 0x40 */
    TR(0x02f07); do_int(0x21); /* 0000:2f07 int 0x21 */
L02f09:
    TR(0x02f09); DI = POP(); /* 0000:2f09 pop di */
    TR(0x02f0a); SP = BP; /* 0000:2f0a mov sp, bp */
    TR(0x02f0c); BP = POP(); /* 0000:2f0c pop bp */
    TR(0x02f0d); { uint16_t o_ = POP(); SP += 2; jkey = 0x00000 + o_; goto dispatch; } /* 0000:2f0d ret 2 */

/* ---- f_0000_2f10 */
L02f10:
    TR(0x02f10); { uint16_t t_ = POP(); WW(DS_, 0x24e4, t_); } /* 0000:2f10 pop word ptr [0x24e4] */
    TR(0x02f14); DS_ = RW(DS_, 0x24a6); /* 0000:2f14 mov ds, word ptr [0x24a6] */
    TR(0x02f18); PUSH(SS_); /* 0000:2f18 push ss */
    TR(0x02f19); ES_ = POP(); /* 0000:2f19 pop es */
    TR(0x02f1a); SI = 0x80; /* 0000:2f1a mov si, 0x80 */
    TR(0x02f1d); LODSB(DS_); /* 0000:2f1d lodsb al, byte ptr [si] */
    TR(0x02f1e); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:2f1e cwde  */
    TR(0x02f1f); /* 0000:2f1f cmp byte ptr es:[0x24a8], 3 */
    TR(0x02f25); if (RB(ES_, 0x24a8) < 0x3) goto L02f6c; /* 0000:2f25 jb 0x2f6c */
L02f27:
    TR(0x02f27); PUSH(AX); /* 0000:2f27 push ax */
    TR(0x02f28); ES_ = RW(DS_, 0x2c); /* 0000:2f28 mov es, word ptr [0x2c] */
    TR(0x02f2c); AX = 0; /* 0000:2f2c xor ax, ax */
    TR(0x02f2e); CX = AX; /* 0000:2f2e mov cx, ax */
    TR(0x02f30); CX = (uint16_t)~CX; /* 0000:2f30 not cx */
    TR(0x02f32); DI = AX; /* 0000:2f32 mov di, ax */
L02f34:
    TR(0x02f34); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2f34 repne scasb al, byte ptr es:[di] */
L02f36:
    TR(0x02f36); /* 0000:2f36 cmp byte ptr es:[di], al */
    TR(0x02f39); if (RB(ES_, DI) != AL) goto L02f34; /* 0000:2f39 jne 0x2f34 */
L02f3b:
    TR(0x02f3b); DI += 0x3; /* 0000:2f3b add di, 3 */
    TR(0x02f3e); CX = AX; /* 0000:2f3e mov cx, ax */
    TR(0x02f40); CX = (uint16_t)~CX; /* 0000:2f40 not cx */
    TR(0x02f42); PUSH(DI); /* 0000:2f42 push di */
L02f43:
    TR(0x02f43); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:2f43 repne scasb al, byte ptr es:[di] */
L02f45:
    TR(0x02f45); SI = POP(); /* 0000:2f45 pop si */
    TR(0x02f46); CX += 0x2; /* 0000:2f46 add cx, 2 */
    TR(0x02f49); CX = (uint16_t)(0u - CX); /* 0000:2f49 neg cx */
    TR(0x02f4b); BX = POP(); /* 0000:2f4b pop bx */
    TR(0x02f4c); AX = BX; /* 0000:2f4c mov ax, bx */
    TR(0x02f4e); AX += CX; /* 0000:2f4e add ax, cx */
    TR(0x02f50); AX += 0x3; /* 0000:2f50 add ax, 3 */
    TR(0x02f53); AX &= 0xfffe; /* 0000:2f53 and ax, 0xfffe */
    TR(0x02f56); SP -= AX; /* 0000:2f56 sub sp, ax */
    TR(0x02f58); DI = SP; /* 0000:2f58 mov di, sp */
    TR(0x02f5a); PUSH(DS_); /* 0000:2f5a push ds */
    TR(0x02f5b); PUSH(ES_); /* 0000:2f5b push es */
    TR(0x02f5c); DS_ = POP(); /* 0000:2f5c pop ds */
    TR(0x02f5d); PUSH(SS_); /* 0000:2f5d push ss */
    TR(0x02f5e); ES_ = POP(); /* 0000:2f5e pop es */
L02f5f:
    TR(0x02f5f); REP_MOVSB(DS_); /* 0000:2f5f rep movsb byte ptr es:[di], byte ptr [si] */
L02f61:
    TR(0x02f61); AL = 0x20; /* 0000:2f61 mov al, 0x20 */
    TR(0x02f63); STOSB(); /* 0000:2f63 stosb byte ptr es:[di], al */
    TR(0x02f64); CX = BX; /* 0000:2f64 mov cx, bx */
    TR(0x02f66); DS_ = POP(); /* 0000:2f66 pop ds */
    TR(0x02f67); SI = 0x81; /* 0000:2f67 mov si, 0x81 */
    TR(0x02f6a); goto L02f7a; /* 0000:2f6a jmp 0x2f7a */
L02f6c:
    TR(0x02f6c); CX = AX; /* 0000:2f6c mov cx, ax */
    TR(0x02f6e); AL += 0x4; /* 0000:2f6e add al, 4 */
    TR(0x02f70); AL &= 0xfe; /* 0000:2f70 and al, 0xfe */
    TR(0x02f72); SP -= AX; /* 0000:2f72 sub sp, ax */
    TR(0x02f74); DI = SP; /* 0000:2f74 mov di, sp */
    TR(0x02f76); AX = 0x2043; /* 0000:2f76 mov ax, 0x2043 */
    TR(0x02f79); STOSW(); /* 0000:2f79 stosw word ptr es:[di], ax */
L02f7a:
    TR(0x02f7a); REP_MOVSB(DS_); /* 0000:2f7a rep movsb byte ptr es:[di], byte ptr [si] */
L02f7c:
    TR(0x02f7c); AX = CX; /* 0000:2f7c mov ax, cx */
    TR(0x02f7e); STOSB(); /* 0000:2f7e stosb byte ptr es:[di], al */
    TR(0x02f7f); SI = SP; /* 0000:2f7f mov si, sp */
    TR(0x02f81); PUSH(SS_); /* 0000:2f81 push ss */
    TR(0x02f82); DS_ = POP(); /* 0000:2f82 pop ds */
    TR(0x02f83); PUSH(AX); /* 0000:2f83 push ax */
    TR(0x02f84); BX = SP; /* 0000:2f84 mov bx, sp */
L02f86:
    TR(0x02f86); DI = SI; /* 0000:2f86 mov di, si */
    TR(0x02f88); LODSB(DS_); /* 0000:2f88 lodsb al, byte ptr [si] */
    TR(0x02f89); AL |= AL; /* 0000:2f89 or al, al */
    TR(0x02f8b); if ((uint8_t)AL == 0) goto L02fad; /* 0000:2f8b je 0x2fad */
L02f8d:
    TR(0x02f8d); PUSH(0x2f90); goto L02fc7; /* 0000:2f8d call 0x2fc7 */
L02f90:
    TR(0x02f90); if (ZF) goto L02f86; /* 0000:2f90 je 0x2f86 */
L02f92:
    TR(0x02f92); SI--; /* 0000:2f92 dec si */
    TR(0x02f93); PUSH(SI); /* 0000:2f93 push si */
    TR(0x02f94); WW(DS_, 0x24c0, (uint16_t)(RW(DS_, 0x24c0) + 1)); /* 0000:2f94 inc word ptr [0x24c0] */
L02f98:
    TR(0x02f98); LODSB(DS_); /* 0000:2f98 lodsb al, byte ptr [si] */
    TR(0x02f99); PUSH(0x2f9c); goto L02fce; /* 0000:2f99 call 0x2fce */
L02f9c:
    TR(0x02f9c); STOSB(); /* 0000:2f9c stosb byte ptr es:[di], al */
    TR(0x02f9d); AL |= AL; /* 0000:2f9d or al, al */
    TR(0x02f9f); if ((uint8_t)AL == 0) goto L02fad; /* 0000:2f9f je 0x2fad */
L02fa1:
    TR(0x02fa1); PUSH(0x2fa4); goto L02fc7; /* 0000:2fa1 call 0x2fc7 */
L02fa4:
    TR(0x02fa4); if (!ZF) goto L02f98; /* 0000:2fa4 jne 0x2f98 */
L02fa6:
    TR(0x02fa6); WB(DS_, (uint16_t)(DI + 0xffff), 0x0); /* 0000:2fa6 mov byte ptr [di - 1], 0 */
    TR(0x02faa); goto L02f86; /* 0000:2faa jmp 0x2f86 */
L02fad:
    TR(0x02fad); SI = SP; /* 0000:2fad mov si, sp */
L02faf:
    TR(0x02faf); BX--; /* 0000:2faf dec bx */
    TR(0x02fb0); BX--; /* 0000:2fb0 dec bx */
    TR(0x02fb1); { uint16_t a_ = SI, b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:2fb1 cmp si, bx */
    TR(0x02fb3); if (!CF) goto L02fbd; /* 0000:2fb3 jae 0x2fbd */
    TR(0x02fb5); LODSW(DS_); /* 0000:2fb5 lodsw ax, word ptr [si] */
    TR(0x02fb6); { uint16_t t_ = RW(DS_, BX); WW(DS_, BX, AX); AX = t_; } /* 0000:2fb6 xchg word ptr [bx], ax */
    TR(0x02fb8); WW(DS_, (uint16_t)(SI + 0xfffe), AX); /* 0000:2fb8 mov word ptr [si - 2], ax */
    TR(0x02fbb); goto L02faf; /* 0000:2fbb jmp 0x2faf */
L02fbd:
    TR(0x02fbd); BX = SP; /* 0000:2fbd mov bx, sp */
    TR(0x02fbf); WW(DS_, 0x24c2, SP); /* 0000:2fbf mov word ptr [0x24c2], sp */
    TR(0x02fc3); jkey = 0x00000 + RW(DS_, 0x24e4); goto dispatch; /* 0000:2fc3 jmp word ptr [0x24e4] */

/* ---- f_0000_2fc7 */
L02fc7:
    TR(0x02fc7); { uint8_t a_ = AL, b_ = 0x9; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2fc7 cmp al, 9 */
    TR(0x02fc9); if (ZF) goto L02fcd; /* 0000:2fc9 je 0x2fcd */
L02fcb:
    TR(0x02fcb); { uint8_t a_ = AL, b_ = 0x20; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2fcb cmp al, 0x20 */
L02fcd:
    TR(0x02fcd); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2fcd ret  */

/* ---- f_0000_2fce */
L02fce:
    TR(0x02fce); /* 0000:2fce cmp al, 0x5c */
    TR(0x02fd0); if (AL != 0x5c) goto L02fda; /* 0000:2fd0 jne 0x2fda */
L02fd2:
    TR(0x02fd2); { uint8_t a_ = RB(DS_, SI), b_ = 0x22; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2fd2 cmp byte ptr [si], 0x22 */
    TR(0x02fd5); if (!ZF) goto L02fda; /* 0000:2fd5 jne 0x2fda */
    TR(0x02fd7); LODSB(DS_); /* 0000:2fd7 lodsb al, byte ptr [si] */
    TR(0x02fd8); goto L02ff4; /* 0000:2fd8 jmp 0x2ff4 */
L02fda:
    TR(0x02fda); { uint8_t a_ = AL, b_ = 0x22; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2fda cmp al, 0x22 */
    TR(0x02fdc); if (!ZF) goto L02ff4; /* 0000:2fdc jne 0x2ff4 */
L02fde:
    TR(0x02fde); LODSB(DS_); /* 0000:2fde lodsb al, byte ptr [si] */
    TR(0x02fdf); { uint8_t a_ = AL, b_ = 0xd; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:2fdf cmp al, 0xd */
    TR(0x02fe1); if (ZF) goto L02ff4; /* 0000:2fe1 je 0x2ff4 */
    TR(0x02fe3); /* 0000:2fe3 cmp al, 0x22 */
    TR(0x02fe5); if (AL != 0x22) goto L02fee; /* 0000:2fe5 jne 0x2fee */
    TR(0x02fe7); /* 0000:2fe7 cmp byte ptr [si - 2], 0x5c */
    TR(0x02feb); if (RB(DS_, (uint16_t)(SI + 0xfffe)) != 0x5c) goto L02ff1; /* 0000:2feb jne 0x2ff1 */
    TR(0x02fed); DI--; /* 0000:2fed dec di */
L02fee:
    TR(0x02fee); STOSB(); /* 0000:2fee stosb byte ptr es:[di], al */
    TR(0x02fef); goto L02fde; /* 0000:2fef jmp 0x2fde */
L02ff1:
    TR(0x02ff1); LODSB(DS_); /* 0000:2ff1 lodsb al, byte ptr [si] */
    TR(0x02ff2); goto L02fce; /* 0000:2ff2 jmp 0x2fce */
L02ff4:
    TR(0x02ff4); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:2ff4 ret  */

/* ---- f_0000_2ff5 */
L02ff5:
    TR(0x02ff5); PUSH(BP); /* 0000:2ff5 push bp */
    TR(0x02ff6); BP = SP; /* 0000:2ff6 mov bp, sp */
    TR(0x02ff8); PUSH(BP); /* 0000:2ff8 push bp */
    TR(0x02ff9); DS_ = RW(DS_, 0x24a6); /* 0000:2ff9 mov ds, word ptr [0x24a6] */
    TR(0x02ffd); CX = 0; /* 0000:2ffd xor cx, cx */
    TR(0x02fff); AX = CX; /* 0000:2fff mov ax, cx */
    TR(0x03001); BP = CX; /* 0000:3001 mov bp, cx */
    TR(0x03003); DI = CX; /* 0000:3003 mov di, cx */
    TR(0x03005); CX--; /* 0000:3005 dec cx */
    TR(0x03006); SI = RW(DS_, 0x2c); /* 0000:3006 mov si, word ptr [0x2c] */
    TR(0x0300a); SI |= SI; /* 0000:300a or si, si */
    TR(0x0300c); if ((uint16_t)SI == 0) goto L03016; /* 0000:300c je 0x3016 */
L0300e:
    TR(0x0300e); ES_ = SI; /* 0000:300e mov es, si */
L03010:
    TR(0x03010); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:3010 repne scasb al, byte ptr es:[di] */
L03012:
    TR(0x03012); { uint16_t a_ = BP, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   BP = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:3012 inc bp */
    TR(0x03013); { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; } /* 0000:3013 scasb al, byte ptr es:[di] */
    TR(0x03014); if (!ZF) goto L03010; /* 0000:3014 jne 0x3010 */
L03016:
    TR(0x03016); BP++; /* 0000:3016 inc bp */
    TR(0x03017); { uint16_t t_ = DI; DI = AX; AX = t_; } /* 0000:3017 xchg di, ax */
    TR(0x03018); AX++; /* 0000:3018 inc ax */
    TR(0x03019); AL &= 0xfe; /* 0000:3019 and al, 0xfe */
    TR(0x0301b); DI = BP; /* 0000:301b mov di, bp */
    TR(0x0301d); BP <<= 1; /* 0000:301d shl bp, 1 */
    TR(0x0301f); AX += BP; /* 0000:301f add ax, bp */
    TR(0x03021); PUSH(SS_); /* 0000:3021 push ss */
    TR(0x03022); DS_ = POP(); /* 0000:3022 pop ds */
    TR(0x03023); PUSH(DI); /* 0000:3023 push di */
    TR(0x03024); DI = 0x9; /* 0000:3024 mov di, 9 */
    TR(0x03027); PUSH(0x302a); goto L031a6; /* 0000:3027 call 0x31a6 */
L0302a:
    TR(0x0302a); DI = POP(); /* 0000:302a pop di */
    TR(0x0302b); CX = DI; /* 0000:302b mov cx, di */
    TR(0x0302d); DI = BP; /* 0000:302d mov di, bp */
    TR(0x0302f); DI += AX; /* 0000:302f add di, ax */
    TR(0x03031); WW(DS_, 0x24c4, BP); /* 0000:3031 mov word ptr [0x24c4], bp */
    TR(0x03035); PUSH(DS_); /* 0000:3035 push ds */
    TR(0x03036); ES_ = POP(); /* 0000:3036 pop es */
    TR(0x03037); DS_ = SI; /* 0000:3037 mov ds, si */
    TR(0x03039); SI = 0; CF = 0; /* 0000:3039 xor si, si */
    TR(0x0303b); { uint16_t a_ = CX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:303b dec cx */
    TR(0x0303c); if (CX == 0) goto L03051; /* 0000:303c jcxz 0x3051 */
L0303e:
    TR(0x0303e); /* 0000:303e cmp word ptr [si], 0x433b */
    TR(0x03042); if (RW(DS_, SI) == 0x433b) goto L03049; /* 0000:3042 je 0x3049 */
L03044:
    TR(0x03044); WW(SS_, BP, DI); /* 0000:3044 mov word ptr [bp], di */
    TR(0x03047); BP++; /* 0000:3047 inc bp */
    TR(0x03048); BP++; /* 0000:3048 inc bp */
L03049:
    TR(0x03049); LODSB(DS_); /* 0000:3049 lodsb al, byte ptr [si] */
    TR(0x0304a); STOSB(); /* 0000:304a stosb byte ptr es:[di], al */
    TR(0x0304b); { uint8_t a_ = AL, b_ = AL; unsigned r_ = (unsigned)(a_ | b_);   AL = (uint8_t)r_;   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:304b or al, al */
    TR(0x0304d); if (!ZF) goto L03049; /* 0000:304d jne 0x3049 */
L0304f:
    TR(0x0304f); if (--CX) goto L0303e; /* 0000:304f loop 0x303e */
L03051:
    TR(0x03051); WW(SS_, BP, CX); /* 0000:3051 mov word ptr [bp], cx */
    TR(0x03054); PUSH(SS_); /* 0000:3054 push ss */
    TR(0x03055); DS_ = POP(); /* 0000:3055 pop ds */
    TR(0x03056); BP = POP(); /* 0000:3056 pop bp */
    TR(0x03057); SP = BP; /* 0000:3057 mov sp, bp */
    TR(0x03059); BP = POP(); /* 0000:3059 pop bp */
    TR(0x0305a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:305a ret  */

/* ---- f_0000_305b */
L0305b:
    TR(0x0305b); PUSH(BP); /* 0000:305b push bp */
    TR(0x0305c); BP = SP; /* 0000:305c mov bp, sp */
    TR(0x0305e); PUSH(DI); /* 0000:305e push di */
    TR(0x0305f); PUSH(DS_); /* 0000:305f push ds */
    TR(0x03060); ES_ = POP(); /* 0000:3060 pop es */
    TR(0x03061); DI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:3061 mov di, word ptr [bp + 4] */
    TR(0x03064); AX = 0; /* 0000:3064 xor ax, ax */
    TR(0x03066); CX = 0xffff; /* 0000:3066 mov cx, 0xffff */
    TR(0x03069); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:3069 repne scasb al, byte ptr es:[di] */
    TR(0x0306b); AX = CX; /* 0000:306b mov ax, cx */
    TR(0x0306d); AX++; /* 0000:306d inc ax */
    TR(0x0306e); AX++; /* 0000:306e inc ax */
    TR(0x0306f); { uint16_t a_ = AX, b_ = 1; unsigned r_ = 0u - a_;   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (a_ != 0); } /* 0000:306f neg ax */
    TR(0x03071); DI = POP(); /* 0000:3071 pop di */
    TR(0x03072); SP = BP; /* 0000:3072 mov sp, bp */
    TR(0x03074); BP = POP(); /* 0000:3074 pop bp */
    TR(0x03075); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:3075 ret  */

/* ---- f_0000_3076 */
L03076:
    TR(0x03076); PUSH(BP); /* 0000:3076 push bp */
    TR(0x03077); BP = SP; /* 0000:3077 mov bp, sp */
    TR(0x03079); SP -= 0x4; /* 0000:3079 sub sp, 4 */
    TR(0x0307c); PUSH(DI); /* 0000:307c push di */
    TR(0x0307d); PUSH(SI); /* 0000:307d push si */
    TR(0x0307e); SI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:307e mov si, word ptr [bp + 4] */
    TR(0x03081); DI = 0; /* 0000:3081 sub di, di */
    TR(0x03083); AL = RB(DS_, (uint16_t)(SI + 0x6)); /* 0000:3083 mov al, byte ptr [si + 6] */
    TR(0x03086); AL &= 0x3; /* 0000:3086 and al, 3 */
    TR(0x03088); { uint8_t a_ = AL, b_ = 0x2; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0);   CF = ((r_ >> 8) & 1); } /* 0000:3088 cmp al, 2 */
    TR(0x0308a); if (!ZF) goto L030cc; /* 0000:308a jne 0x30cc */
    TR(0x0308c); /* 0000:308c test byte ptr [si + 6], 8 */
    TR(0x03090); if ((uint8_t)(RB(DS_, (uint16_t)(SI + 0x6)) & 0x8) != 0) goto L030a5; /* 0000:3090 jne 0x30a5 */
    TR(0x03092); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:3092 mov al, byte ptr [si + 7] */
    TR(0x03095); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:3095 cwde  */
    TR(0x03096); BX = AX; /* 0000:3096 mov bx, ax */
    TR(0x03098); BX <<= 1; /* 0000:3098 shl bx, 1 */
    TR(0x0309a); BX += AX; /* 0000:309a add bx, ax */
    TR(0x0309c); BX <<= 1; /* 0000:309c shl bx, 1 */
    TR(0x0309e); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x240e)), b_ = 0x1; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:309e test byte ptr [bx + 0x240e], 1 */
    TR(0x030a3); if (ZF) goto L030cc; /* 0000:30a3 je 0x30cc */
L030a5:
    TR(0x030a5); AX = RW(DS_, SI); /* 0000:30a5 mov ax, word ptr [si] */
    TR(0x030a7); AX -= RW(DS_, (uint16_t)(SI + 0x4)); /* 0000:30a7 sub ax, word ptr [si + 4] */
    TR(0x030aa); WW(SS_, (uint16_t)(BP + 0xfffc), AX); /* 0000:30aa mov word ptr [bp - 4], ax */
    TR(0x030ad); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   CF = 0;   OF = 0; } /* 0000:30ad or ax, ax */
    TR(0x030af); if (ZF || SF != OF) goto L030cc; /* 0000:30af jle 0x30cc */
    TR(0x030b1); PUSH(AX); /* 0000:30b1 push ax */
    TR(0x030b2); PUSH(RW(DS_, (uint16_t)(SI + 0x4))); /* 0000:30b2 push word ptr [si + 4] */
    TR(0x030b5); AL = RB(DS_, (uint16_t)(SI + 0x7)); /* 0000:30b5 mov al, byte ptr [si + 7] */
    TR(0x030b8); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:30b8 cwde  */
    TR(0x030b9); PUSH(AX); /* 0000:30b9 push ax */
    TR(0x030ba); PUSH(0x30bd); goto L031e8; /* 0000:30ba call 0x31e8 */
L030bd:
    TR(0x030bd); SP += 0x6; /* 0000:30bd add sp, 6 */
    TR(0x030c0); { uint16_t a_ = AX, b_ = RW(SS_, (uint16_t)(BP + 0xfffc)); unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:30c0 cmp ax, word ptr [bp - 4] */
    TR(0x030c3); if (ZF) goto L030cc; /* 0000:30c3 je 0x30cc */
    TR(0x030c5); { uint8_t a_ = RB(DS_, (uint16_t)(SI + 0x6)), b_ = 0x20; unsigned r_ = (unsigned)(a_ | b_);   WB(DS_, (uint16_t)(SI + 0x6), (uint8_t)r_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:30c5 or byte ptr [si + 6], 0x20 */
    TR(0x030c9); DI = 0xffff; /* 0000:30c9 mov di, 0xffff */
L030cc:
    TR(0x030cc); AX = RW(DS_, (uint16_t)(SI + 0x4)); /* 0000:30cc mov ax, word ptr [si + 4] */
    TR(0x030cf); WW(DS_, SI, AX); /* 0000:30cf mov word ptr [si], ax */
    TR(0x030d1); WW(DS_, (uint16_t)(SI + 0x2), 0x0); /* 0000:30d1 mov word ptr [si + 2], 0 */
    TR(0x030d6); AX = DI; /* 0000:30d6 mov ax, di */
    TR(0x030d8); SI = POP(); /* 0000:30d8 pop si */
    TR(0x030d9); DI = POP(); /* 0000:30d9 pop di */
    TR(0x030da); SP = BP; /* 0000:30da mov sp, bp */
    TR(0x030dc); BP = POP(); /* 0000:30dc pop bp */
    TR(0x030dd); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:30dd ret  */

/* ---- f_0000_30de */
L030de:
    TR(0x030de); PUSH(BP); /* 0000:30de push bp */
    TR(0x030df); BP = SP; /* 0000:30df mov bp, sp */
    TR(0x030e1); BX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:30e1 mov bx, word ptr [bp + 4] */
    TR(0x030e4); /* 0000:30e4 cmp bx, 0x14 */
    TR(0x030e7); if ((int16_t)BX >= (int16_t)0x14) goto L030fa; /* 0000:30e7 jge 0x30fa */
    TR(0x030e9); /* 0000:30e9 cmp bx, 0 */
    TR(0x030ec); if ((int16_t)BX < (int16_t)0x0) goto L030fa; /* 0000:30ec jl 0x30fa */
    TR(0x030ee); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0);   CF = 0; } /* 0000:30ee test byte ptr [bx + 0x24ac], 0x40 */
    TR(0x030f3); if (ZF) goto L030fa; /* 0000:30f3 je 0x30fa */
    TR(0x030f5); AX = 0x1; /* 0000:30f5 mov ax, 1 */
    TR(0x030f8); goto L030fc; /* 0000:30f8 jmp 0x30fc */
L030fa:
    TR(0x030fa); AX = 0; CF = 0; ZF = 1; /* 0000:30fa xor ax, ax */
L030fc:
    TR(0x030fc); SP = BP; /* 0000:30fc mov sp, bp */
    TR(0x030fe); BP = POP(); /* 0000:30fe pop bp */
    TR(0x030ff); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:30ff ret  */

/* ---- f_0000_3100 */
L03100:
    TR(0x03100); PUSH(BP); /* 0000:3100 push bp */
    TR(0x03101); BP = SP; /* 0000:3101 mov bp, sp */
    TR(0x03103); PUSH(DI); /* 0000:3103 push di */
    TR(0x03104); PUSH(SI); /* 0000:3104 push si */
    TR(0x03105); PUSH(DS_); /* 0000:3105 push ds */
    TR(0x03106); ES_ = POP(); /* 0000:3106 pop es */
    TR(0x03107); DI = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:3107 mov di, word ptr [bp + 4] */
    TR(0x0310a); SI = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:310a mov si, word ptr [bp + 6] */
    TR(0x0310d); DX = DI; /* 0000:310d mov dx, di */
    TR(0x0310f); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:310f mov cx, word ptr [bp + 8] */
    TR(0x03112); if (CX == 0) goto L03149; /* 0000:3112 jcxz 0x3149 */
    TR(0x03114); /* 0000:3114 cmp di, si */
    TR(0x03116); if (DI <= SI) goto L0312c; /* 0000:3116 jbe 0x312c */
    TR(0x03118); AX = SI; /* 0000:3118 mov ax, si */
    TR(0x0311a); AX += CX; /* 0000:311a add ax, cx */
    TR(0x0311c); /* 0000:311c cmp di, ax */
    TR(0x0311e); if (DI >= AX) goto L0312c; /* 0000:311e jae 0x312c */
    TR(0x03120); SI += CX; /* 0000:3120 add si, cx */
    TR(0x03122); { uint16_t a_ = DI, b_ = CX; unsigned r_ = (unsigned)a_ + b_;   DI = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:3122 add di, cx */
    TR(0x03124); SI--; /* 0000:3124 dec si */
    TR(0x03125); { uint16_t a_ = DI, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:3125 dec di */
    TR(0x03126); DF = 1; /* 0000:3126 std  */
L03127:
    TR(0x03127); REP_MOVSB(DS_); /* 0000:3127 rep movsb byte ptr es:[di], byte ptr [si] */
    TR(0x03129); DF = 0; /* 0000:3129 cld  */
    TR(0x0312a); goto L03149; /* 0000:312a jmp 0x3149 */
L0312c:
    TR(0x0312c); AX = DI; /* 0000:312c mov ax, di */
    TR(0x0312e); AX |= SI; /* 0000:312e or ax, si */
    TR(0x03130); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;   } } /* 0000:3130 shr ax, 1 */
    TR(0x03132); if (!CF) goto L0313e; /* 0000:3132 jae 0x313e */
    TR(0x03134); AX = DI; /* 0000:3134 mov ax, di */
    TR(0x03136); AX ^= SI; /* 0000:3136 xor ax, si */
    TR(0x03138); { uint16_t a_ = AX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     AX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);   } } /* 0000:3138 shr ax, 1 */
    TR(0x0313a); if (CF) goto L03127; /* 0000:313a jb 0x3127 */
    TR(0x0313c); MOVSB(DS_); /* 0000:313c movsb byte ptr es:[di], byte ptr [si] */
    TR(0x0313d); CX--; /* 0000:313d dec cx */
L0313e:
    TR(0x0313e); { uint16_t a_ = CX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     CX = r_;     CF = n_ <= 16 ? (a_ >> (n_ - 1)) & 1 : 0;     ZF = (r_ == 0);   } } /* 0000:313e shr cx, 1 */
    TR(0x03140); while (CX) { MOVSW(DS_); CX--; } /* 0000:3140 rep movsw word ptr es:[di], word ptr [si] */
    TR(0x03142); if (!CF) goto L03149; /* 0000:3142 jae 0x3149 */
    TR(0x03144); AL = RB(DS_, SI); /* 0000:3144 mov al, byte ptr [si] */
    TR(0x03146); WB(ES_, DI, AL); /* 0000:3146 mov byte ptr es:[di], al */
L03149:
    TR(0x03149); AX = DX; /* 0000:3149 mov ax, dx */
    TR(0x0314b); DF = 0; /* 0000:314b cld  */
    TR(0x0314c); SI = POP(); /* 0000:314c pop si */
    TR(0x0314d); DI = POP(); /* 0000:314d pop di */
    TR(0x0314e); SP = BP; /* 0000:314e mov sp, bp */
    TR(0x03150); BP = POP(); /* 0000:3150 pop bp */
    TR(0x03151); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:3151 ret  */

/* ---- f_0000_3160 */
L03160:
    TR(0x03160); PUSH(BP); /* 0000:3160 push bp */
    TR(0x03161); BP = SP; /* 0000:3161 mov bp, sp */
    TR(0x03163); PUSH(SI); /* 0000:3163 push si */
    TR(0x03164); PUSH(DI); /* 0000:3164 push di */
    TR(0x03165); BX = 0x24ea; /* 0000:3165 mov bx, 0x24ea */
    TR(0x03168); /* 0000:3168 cmp word ptr [bx], 0 */
    TR(0x0316b); if (RW(DS_, BX) != 0x0) goto L03196; /* 0000:316b jne 0x3196 */
    TR(0x0316d); PUSH(DS_); /* 0000:316d push ds */
    TR(0x0316e); ES_ = POP(); /* 0000:316e pop es */
    TR(0x0316f); AX = 0x5; /* 0000:316f mov ax, 5 */
    TR(0x03172); PUSH(0x3175); goto L03402; /* 0000:3172 call 0x3402 */
L03175:
    TR(0x03175); if (!ZF) goto L0317c; /* 0000:3175 jne 0x317c */
    TR(0x03177); AX = 0; CF = 0; ZF = 1; /* 0000:3177 xor ax, ax */
    TR(0x03179); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:3179 cdq  */
    TR(0x0317a); goto L031a0; /* 0000:317a jmp 0x31a0 */
L0317c:
    TR(0x0317c); AX++; /* 0000:317c inc ax */
    TR(0x0317d); AL &= 0xfe; /* 0000:317d and al, 0xfe */
    TR(0x0317f); WW(DS_, 0x24ea, AX); /* 0000:317f mov word ptr [0x24ea], ax */
    TR(0x03182); WW(DS_, 0x24ec, AX); /* 0000:3182 mov word ptr [0x24ec], ax */
    TR(0x03185); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 0000:3185 xchg si, ax */
    TR(0x03186); WW(DS_, SI, 0x1); /* 0000:3186 mov word ptr [si], 1 */
    TR(0x0318a); SI += 0x4; /* 0000:318a add si, 4 */
    TR(0x0318d); WW(DS_, (uint16_t)(SI + 0xfffe), 0xfffe); /* 0000:318d mov word ptr [si - 2], 0xfffe */
    TR(0x03192); WW(DS_, 0x24f0, SI); /* 0000:3192 mov word ptr [0x24f0], si */
L03196:
    TR(0x03196); CX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:3196 mov cx, word ptr [bp + 4] */
    TR(0x03199); AX = DS_; /* 0000:3199 mov ax, ds */
    TR(0x0319b); ES_ = AX; /* 0000:319b mov es, ax */
    TR(0x0319d); PUSH(0x31a0); goto L032c5; /* 0000:319d call 0x32c5 */
L031a0:
    TR(0x031a0); DI = POP(); /* 0000:31a0 pop di */
    TR(0x031a1); SI = POP(); /* 0000:31a1 pop si */
    TR(0x031a2); SP = BP; /* 0000:31a2 mov sp, bp */
    TR(0x031a4); BP = POP(); /* 0000:31a4 pop bp */
    TR(0x031a5); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:31a5 ret  */

/* ---- f_0000_31a6 */
L031a6:
    TR(0x031a6); DX = AX; /* 0000:31a6 mov dx, ax */
    TR(0x031a8); { uint16_t a_ = AX, b_ = RW(DS_, 0x22ec); unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:31a8 add ax, word ptr [0x22ec] */
    TR(0x031ac); if (CF) goto L031e3; /* 0000:31ac jb 0x31e3 */
L031ae:
    TR(0x031ae); /* 0000:31ae cmp word ptr [0x22e8], ax */
    TR(0x031b2); if (RW(DS_, 0x22e8) >= AX) goto L031d9; /* 0000:31b2 jae 0x31d9 */
    TR(0x031b4); { uint16_t a_ = AX, b_ = 0xf; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:31b4 add ax, 0xf */
    TR(0x031b7); PUSH(AX); /* 0000:31b7 push ax */
    TR(0x031b8); { uint16_t a_ = AX; unsigned c_ = CF; CF = a_ & 1; AX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:31b8 rcr ax, 1 */
    TR(0x031ba); CL = 0x3; /* 0000:31ba mov cl, 3 */
    TR(0x031bc); AX >>= (CL & 0x1f); /* 0000:31bc shr ax, cl */
    TR(0x031be); CX = DS_; /* 0000:31be mov cx, ds */
    TR(0x031c0); BX = RW(DS_, 0x24a6); /* 0000:31c0 mov bx, word ptr [0x24a6] */
    TR(0x031c4); CX -= BX; /* 0000:31c4 sub cx, bx */
    TR(0x031c6); AX += CX; /* 0000:31c6 add ax, cx */
    TR(0x031c8); ES_ = BX; /* 0000:31c8 mov es, bx */
    TR(0x031ca); BX = AX; /* 0000:31ca mov bx, ax */
    TR(0x031cc); AH = 0x4a; /* 0000:31cc mov ah, 0x4a */
    TR(0x031ce); do_int(0x21); /* 0000:31ce int 0x21 */
    TR(0x031d0); AX = POP(); /* 0000:31d0 pop ax */
    TR(0x031d1); if (CF) goto L031e3; /* 0000:31d1 jb 0x31e3 */
    TR(0x031d3); AL &= 0xf0; /* 0000:31d3 and al, 0xf0 */
    TR(0x031d5); AX--; /* 0000:31d5 dec ax */
    TR(0x031d6); WW(DS_, 0x22e8, AX); /* 0000:31d6 mov word ptr [0x22e8], ax */
L031d9:
    TR(0x031d9); { uint16_t t_ = BP; BP = AX; AX = t_; } /* 0000:31d9 xchg bp, ax */
    TR(0x031da); BP = RW(DS_, 0x22ec); /* 0000:31da mov bp, word ptr [0x22ec] */
    TR(0x031de); { uint16_t a_ = RW(DS_, 0x22ec), b_ = DX; unsigned r_ = (unsigned)a_ + b_;   WW(DS_, 0x22ec, (uint16_t)r_);   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:31de add word ptr [0x22ec], dx */
    TR(0x031e2); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:31e2 ret  */
L031e3:
    TR(0x031e3); AX = DI; /* 0000:31e3 mov ax, di */
    TR(0x031e5); goto L026f5; /* 0000:31e5 jmp 0x26f5 */

/* ---- f_0000_31e8 */
L031e8:
    TR(0x031e8); PUSH(BP); /* 0000:31e8 push bp */
    TR(0x031e9); BP = SP; /* 0000:31e9 mov bp, sp */
    TR(0x031eb); BX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:31eb mov bx, word ptr [bp + 4] */
    TR(0x031ee); /* 0000:31ee test byte ptr [bx + 0x24ac], 0x20 */
    TR(0x031f3); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x24ac)) & 0x20) == 0) goto L03203; /* 0000:31f3 je 0x3203 */
    TR(0x031f5); AX = 0x4202; /* 0000:31f5 mov ax, 0x4202 */
    TR(0x031f8); CX = 0; ZF = 1; /* 0000:31f8 xor cx, cx */
    TR(0x031fa); DX = CX; /* 0000:31fa mov dx, cx */
    TR(0x031fc); do_int(0x21); /* 0000:31fc int 0x21 */
    TR(0x031fe); if (!CF) goto L03203; /* 0000:31fe jae 0x3203 */
    TR(0x03200); goto L02d93; /* 0000:3200 jmp 0x2d93 */
L03203:
    TR(0x03203); /* 0000:3203 test byte ptr [bx + 0x24ac], 0x80 */
    TR(0x03208); if ((uint8_t)(RB(DS_, (uint16_t)(BX + 0x24ac)) & 0x80) != 0) goto L0320d; /* 0000:3208 jne 0x320d */
    TR(0x0320a); goto L0328e; /* 0000:320a jmp 0x328e */
L0320d:
    TR(0x0320d); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:320d mov cx, word ptr [bp + 8] */
    TR(0x03210); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:3210 mov dx, word ptr [bp + 6] */
    TR(0x03213); PUSH(DS_); /* 0000:3213 push ds */
    TR(0x03214); ES_ = POP(); /* 0000:3214 pop es */
    TR(0x03215); AX = 0; CF = 0; ZF = 1; /* 0000:3215 xor ax, ax */
    TR(0x03217); DF = 0; /* 0000:3217 cld  */
    TR(0x03218); PUSH(DI); /* 0000:3218 push di */
    TR(0x03219); PUSH(SI); /* 0000:3219 push si */
    TR(0x0321a); SI = AX; /* 0000:321a mov si, ax */
    TR(0x0321c); DI = DX; /* 0000:321c mov di, dx */
L0321e:
    TR(0x0321e); if (CX == 0) goto L03285; /* 0000:321e jcxz 0x3285 */
    TR(0x03220); AX = 0x400a; /* 0000:3220 mov ax, 0x400a */
    TR(0x03223); while (CX) { uint8_t a_ = AL, b_ = RB(ES_, DI); DI += DF ? -1 : 1; unsigned r_ = (unsigned)a_ - b_; ZF = ((uint8_t)r_ == 0); CF = (a_ < b_); SF = (r_ >> 7) & 1; OF = (((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1; CX--; if (!(!ZF)) break; } /* 0000:3223 repne scasb al, byte ptr es:[di] */
    TR(0x03225); if (!ZF) goto L03259; /* 0000:3225 jne 0x3259 */
    TR(0x03227); PUSH(CX); /* 0000:3227 push cx */
    TR(0x03228); CX = DI; /* 0000:3228 mov cx, di */
    TR(0x0322a); CX -= DX; /* 0000:322a sub cx, dx */
    TR(0x0322c); { uint16_t a_ = CX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:322c dec cx */
    TR(0x0322d); if (CX == 0) goto L0323f; /* 0000:322d jcxz 0x323f */
    TR(0x0322f); do_int(0x21); /* 0000:322f int 0x21 */
    TR(0x03231); PUSH(GETFLAGS()); /* 0000:3231 pushf  */
    TR(0x03232); SI += AX; /* 0000:3232 add si, ax */
    TR(0x03234); SETFLAGS(POP()); /* 0000:3234 popf  */
    TR(0x03235); if (!CF) goto L0323b; /* 0000:3235 jae 0x323b */
    TR(0x03237); AH = 0x9; /* 0000:3237 mov ah, 9 */
    TR(0x03239); goto L03284; /* 0000:3239 jmp 0x3284 */
L0323b:
    TR(0x0323b); AX |= AX; /* 0000:323b or ax, ax */
    TR(0x0323d); if ((uint16_t)AX == 0) goto L0326e; /* 0000:323d je 0x326e */
L0323f:
    TR(0x0323f); { uint16_t a_ = SI, b_ = 1; unsigned r_ = (unsigned)a_ + 1;   SI = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:323f inc si */
    TR(0x03240); CX = 0x2; /* 0000:3240 mov cx, 2 */
    TR(0x03243); DX = 0x24f4; /* 0000:3243 mov dx, 0x24f4 */
    TR(0x03246); AH = 0x40; /* 0000:3246 mov ah, 0x40 */
    TR(0x03248); do_int(0x21); /* 0000:3248 int 0x21 */
    TR(0x0324a); if (!CF) goto L03250; /* 0000:324a jae 0x3250 */
    TR(0x0324c); AH = 0x9; /* 0000:324c mov ah, 9 */
    TR(0x0324e); goto L03284; /* 0000:324e jmp 0x3284 */
L03250:
    TR(0x03250); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:3250 or ax, ax */
    TR(0x03252); if (ZF) goto L0326e; /* 0000:3252 je 0x326e */
    TR(0x03254); CX = POP(); /* 0000:3254 pop cx */
    TR(0x03255); DX = DI; /* 0000:3255 mov dx, di */
    TR(0x03257); goto L0321e; /* 0000:3257 jmp 0x321e */
L03259:
    TR(0x03259); PUSH(CX); /* 0000:3259 push cx */
    TR(0x0325a); CX = DI; /* 0000:325a mov cx, di */
    TR(0x0325c); { uint16_t a_ = CX, b_ = DX; unsigned r_ = (unsigned)a_ - b_;   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   SF = ((r_ >> 15) & 1);   OF = (((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1; } /* 0000:325c sub cx, dx */
    TR(0x0325e); do_int(0x21); /* 0000:325e int 0x21 */
    TR(0x03260); PUSH(GETFLAGS()); /* 0000:3260 pushf  */
    TR(0x03261); SI += AX; /* 0000:3261 add si, ax */
    TR(0x03263); SETFLAGS(POP()); /* 0000:3263 popf  */
    TR(0x03264); if (!CF) goto L0326a; /* 0000:3264 jae 0x326a */
    TR(0x03266); AH = 0x9; /* 0000:3266 mov ah, 9 */
    TR(0x03268); goto L03284; /* 0000:3268 jmp 0x3284 */
L0326a:
    TR(0x0326a); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:326a or ax, ax */
    TR(0x0326c); if (!ZF) goto L03284; /* 0000:326c jne 0x3284 */
L0326e:
    TR(0x0326e); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:326e test byte ptr [bx + 0x24ac], 0x40 */
    TR(0x03273); if (ZF) goto L03280; /* 0000:3273 je 0x3280 */
    TR(0x03275); BX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:3275 mov bx, word ptr [bp + 6] */
    TR(0x03278); { uint8_t a_ = RB(DS_, BX), b_ = 0x1a; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:3278 cmp byte ptr [bx], 0x1a */
    TR(0x0327b); if (!ZF) goto L03280; /* 0000:327b jne 0x3280 */
    TR(0x0327d); CF = 0; /* 0000:327d clc  */
    TR(0x0327e); goto L03284; /* 0000:327e jmp 0x3284 */
L03280:
    TR(0x03280); CF = 1; /* 0000:3280 stc  */
    TR(0x03281); AX = 0x1c00; /* 0000:3281 mov ax, 0x1c00 */
L03284:
    TR(0x03284); CX = POP(); /* 0000:3284 pop cx */
L03285:
    TR(0x03285); if (CF) goto L03289; /* 0000:3285 jb 0x3289 */
    TR(0x03287); AX = SI; /* 0000:3287 mov ax, si */
L03289:
    TR(0x03289); SI = POP(); /* 0000:3289 pop si */
    TR(0x0328a); DI = POP(); /* 0000:328a pop di */
L0328b:
    TR(0x0328b); goto L02d93; /* 0000:328b jmp 0x2d93 */
L0328e:
    TR(0x0328e); CX = RW(SS_, (uint16_t)(BP + 0x8)); /* 0000:328e mov cx, word ptr [bp + 8] */
    TR(0x03291); { uint16_t a_ = CX, b_ = CX; unsigned r_ = (unsigned)(a_ | b_);   CX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:3291 or cx, cx */
    TR(0x03293); if (!ZF) goto L0329a; /* 0000:3293 jne 0x329a */
    TR(0x03295); AX = CX; /* 0000:3295 mov ax, cx */
    TR(0x03297); goto L02d93; /* 0000:3297 jmp 0x2d93 */
L0329a:
    TR(0x0329a); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:329a mov dx, word ptr [bp + 6] */
    TR(0x0329d); AH = 0x40; /* 0000:329d mov ah, 0x40 */
    TR(0x0329f); do_int(0x21); /* 0000:329f int 0x21 */
    TR(0x032a1); if (!CF) goto L032a7; /* 0000:32a1 jae 0x32a7 */
    TR(0x032a3); AH = 0x9; /* 0000:32a3 mov ah, 9 */
    TR(0x032a5); goto L0328b; /* 0000:32a5 jmp 0x328b */
L032a7:
    TR(0x032a7); { uint16_t a_ = AX, b_ = AX; unsigned r_ = (unsigned)(a_ | b_);   AX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:32a7 or ax, ax */
    TR(0x032a9); if (!ZF) goto L0328b; /* 0000:32a9 jne 0x328b */
    TR(0x032ab); { uint8_t a_ = RB(DS_, (uint16_t)(BX + 0x24ac)), b_ = 0x40; unsigned r_ = (unsigned)(a_ & b_);   ZF = ((r_ & 0xff) == 0); } /* 0000:32ab test byte ptr [bx + 0x24ac], 0x40 */
    TR(0x032b0); if (ZF) goto L032bc; /* 0000:32b0 je 0x32bc */
    TR(0x032b2); BX = DX; /* 0000:32b2 mov bx, dx */
    TR(0x032b4); { uint8_t a_ = RB(DS_, BX), b_ = 0x1a; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xff) == 0); } /* 0000:32b4 cmp byte ptr [bx], 0x1a */
    TR(0x032b7); if (!ZF) goto L032bc; /* 0000:32b7 jne 0x32bc */
    TR(0x032b9); CF = 0; /* 0000:32b9 clc  */
    TR(0x032ba); goto L0328b; /* 0000:32ba jmp 0x328b */
L032bc:
    TR(0x032bc); CF = 1; /* 0000:32bc stc  */
    TR(0x032bd); AX = 0x1c00; /* 0000:32bd mov ax, 0x1c00 */
    TR(0x032c0); goto L0328b; /* 0000:32c0 jmp 0x328b */
L032c2:
    TR(0x032c2); goto L03391; /* 0000:32c2 jmp 0x3391 */

/* ---- f_0000_32c5 */
L032c5:
    TR(0x032c5); /* 0000:32c5 cmp cx, -0x12 */
    TR(0x032c8); if (CX >= 0xffee) goto L032c2; /* 0000:32c8 jae 0x32c2 */
    TR(0x032ca); CX++; /* 0000:32ca inc cx */
    TR(0x032cb); CL &= 0xfe; /* 0000:32cb and cl, 0xfe */
    TR(0x032ce); SI = RW(DS_, (uint16_t)(BX + 0x2)); /* 0000:32ce mov si, word ptr [bx + 2] */
    TR(0x032d1); DF = 0; /* 0000:32d1 cld  */
    TR(0x032d2); LODSW(DS_); /* 0000:32d2 lodsw ax, word ptr [si] */
    TR(0x032d3); DI = SI; /* 0000:32d3 mov di, si */
    TR(0x032d5); /* 0000:32d5 test al, 1 */
    TR(0x032d7); if ((uint8_t)(AL & 0x1) == 0) goto L0331b; /* 0000:32d7 je 0x331b */
L032d9:
    TR(0x032d9); AX--; /* 0000:32d9 dec ax */
    TR(0x032da); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:32da cmp ax, cx */
    TR(0x032dc); if (!CF) goto L032f3; /* 0000:32dc jae 0x32f3 */
    TR(0x032de); DX = AX; /* 0000:32de mov dx, ax */
    TR(0x032e0); SI += AX; /* 0000:32e0 add si, ax */
    TR(0x032e2); LODSW(DS_); /* 0000:32e2 lodsw ax, word ptr [si] */
    TR(0x032e3); /* 0000:32e3 test al, 1 */
    TR(0x032e5); if ((uint8_t)(AL & 0x1) == 0) goto L0331b; /* 0000:32e5 je 0x331b */
    TR(0x032e7); AX += DX; /* 0000:32e7 add ax, dx */
    TR(0x032e9); AX += 0x2; /* 0000:32e9 add ax, 2 */
    TR(0x032ec); SI = DI; /* 0000:32ec mov si, di */
    TR(0x032ee); WW(DS_, (uint16_t)(SI + 0xfffe), AX); /* 0000:32ee mov word ptr [si - 2], ax */
    TR(0x032f1); goto L032d9; /* 0000:32f1 jmp 0x32d9 */
L032f3:
    TR(0x032f3); DI = SI; /* 0000:32f3 mov di, si */
    TR(0x032f5); if (ZF) goto L03303; /* 0000:32f5 je 0x3303 */
    TR(0x032f7); DI += CX; /* 0000:32f7 add di, cx */
    TR(0x032f9); WW(DS_, (uint16_t)(SI + 0xfffe), CX); /* 0000:32f9 mov word ptr [si - 2], cx */
    TR(0x032fc); AX -= CX; /* 0000:32fc sub ax, cx */
    TR(0x032fe); AX--; /* 0000:32fe dec ax */
    TR(0x032ff); WW(DS_, DI, AX); /* 0000:32ff mov word ptr [di], ax */
    TR(0x03301); goto L03308; /* 0000:3301 jmp 0x3308 */
L03303:
    TR(0x03303); DI += CX; /* 0000:3303 add di, cx */
    TR(0x03305); WB(DS_, (uint16_t)(SI + 0xfffe), (uint8_t)(RB(DS_, (uint16_t)(SI + 0xfffe)) - 1)); /* 0000:3305 dec byte ptr [si - 2] */
L03308:
    TR(0x03308); AX = SI; /* 0000:3308 mov ax, si */
    TR(0x0330a); DX = DS_; /* 0000:330a mov dx, ds */
    TR(0x0330c); CX = SS_; /* 0000:330c mov cx, ss */
    TR(0x0330e); { uint16_t a_ = DX, b_ = CX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:330e cmp dx, cx */
    TR(0x03310); if (ZF) goto L03317; /* 0000:3310 je 0x3317 */
    TR(0x03312); WW(ES_, 0x24fa, DS_); /* 0000:3312 mov word ptr es:[0x24fa], ds */
L03317:
    TR(0x03317); WW(DS_, (uint16_t)(BX + 0x2), DI); /* 0000:3317 mov word ptr [bx + 2], di */
    TR(0x0331a); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:331a ret  */
L0331b:
    TR(0x0331b); WB(ES_, 0x24fe, 0x2); /* 0000:331b mov byte ptr es:[0x24fe], 2 */
L03321:
    TR(0x03321); /* 0000:3321 cmp ax, 0xfffe */
    TR(0x03324); if (AX == 0xfffe) goto L0334b; /* 0000:3324 je 0x334b */
    TR(0x03326); DI = SI; /* 0000:3326 mov di, si */
    TR(0x03328); SI += AX; /* 0000:3328 add si, ax */
L0332a:
    TR(0x0332a); LODSW(DS_); /* 0000:332a lodsw ax, word ptr [si] */
    TR(0x0332b); /* 0000:332b test al, 1 */
    TR(0x0332d); if ((uint8_t)(AL & 0x1) == 0) goto L03321; /* 0000:332d je 0x3321 */
    TR(0x0332f); DI = SI; /* 0000:332f mov di, si */
L03331:
    TR(0x03331); AX--; /* 0000:3331 dec ax */
    TR(0x03332); { uint16_t a_ = AX, b_ = CX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:3332 cmp ax, cx */
    TR(0x03334); if (!CF) goto L032f3; /* 0000:3334 jae 0x32f3 */
    TR(0x03336); DX = AX; /* 0000:3336 mov dx, ax */
    TR(0x03338); SI += AX; /* 0000:3338 add si, ax */
    TR(0x0333a); LODSW(DS_); /* 0000:333a lodsw ax, word ptr [si] */
    TR(0x0333b); /* 0000:333b test al, 1 */
    TR(0x0333d); if ((uint8_t)(AL & 0x1) == 0) goto L03321; /* 0000:333d je 0x3321 */
    TR(0x0333f); AX += DX; /* 0000:333f add ax, dx */
    TR(0x03341); AX += 0x2; /* 0000:3341 add ax, 2 */
    TR(0x03344); SI = DI; /* 0000:3344 mov si, di */
    TR(0x03346); WW(DS_, (uint16_t)(SI + 0xfffe), AX); /* 0000:3346 mov word ptr [si - 2], ax */
    TR(0x03349); goto L03331; /* 0000:3349 jmp 0x3331 */
L0334b:
    TR(0x0334b); AX = RW(DS_, (uint16_t)(BX + 0x8)); /* 0000:334b mov ax, word ptr [bx + 8] */
    TR(0x0334e); AX |= AX; /* 0000:334e or ax, ax */
    TR(0x03350); if ((uint16_t)AX == 0) goto L03356; /* 0000:3350 je 0x3356 */
    TR(0x03352); DS_ = AX; /* 0000:3352 mov ds, ax */
    TR(0x03354); goto L0336a; /* 0000:3354 jmp 0x336a */
L03356:
    TR(0x03356); { uint8_t a_ = RB(ES_, 0x24fe), b_ = 1; unsigned r_ = (unsigned)a_ - 1;   WB(ES_, 0x24fe, (uint8_t)r_);   ZF = ((r_ & 0xff) == 0); } /* 0000:3356 dec byte ptr es:[0x24fe] */
    TR(0x0335b); if (ZF) goto L0336e; /* 0000:335b je 0x336e */
    TR(0x0335d); AX = DS_; /* 0000:335d mov ax, ds */
    TR(0x0335f); DI = SS_; /* 0000:335f mov di, ss */
    TR(0x03361); /* 0000:3361 cmp ax, di */
    TR(0x03363); if (AX == DI) goto L0336a; /* 0000:3363 je 0x336a */
    TR(0x03365); DS_ = RW(ES_, 0x24f6); /* 0000:3365 mov ds, word ptr es:[0x24f6] */
L0336a:
    TR(0x0336a); SI = RW(DS_, BX); /* 0000:336a mov si, word ptr [bx] */
    TR(0x0336c); goto L0332a; /* 0000:336c jmp 0x332a */
L0336e:
    TR(0x0336e); SI = RW(DS_, (uint16_t)(BX + 0x6)); /* 0000:336e mov si, word ptr [bx + 6] */
    TR(0x03371); AX = 0; /* 0000:3371 xor ax, ax */
    TR(0x03373); PUSH(0x3376); goto L033e0; /* 0000:3373 call 0x33e0 */
L03376:
    TR(0x03376); /* 0000:3376 cmp ax, si */
    TR(0x03378); if (AX == SI) goto L03387; /* 0000:3378 je 0x3387 */
    TR(0x0337a); AL &= 0x1; /* 0000:337a and al, 1 */
    TR(0x0337c); AX++; /* 0000:337c inc ax */
    TR(0x0337d); AX++; /* 0000:337d inc ax */
    TR(0x0337e); AX = (uint16_t)(int16_t)(int8_t)AL; /* 0000:337e cwde  */
    TR(0x0337f); PUSH(0x3382); goto L033e0; /* 0000:337f call 0x33e0 */
L03382:
    TR(0x03382); if (ZF) goto L03391; /* 0000:3382 je 0x3391 */
    TR(0x03384); WB(DS_, (uint16_t)(DI + 0xfffe), (uint8_t)(RB(DS_, (uint16_t)(DI + 0xfffe)) - 1)); /* 0000:3384 dec byte ptr [di - 2] */
L03387:
    TR(0x03387); PUSH(0x338a); goto L033a6; /* 0000:3387 call 0x33a6 */
L0338a:
    TR(0x0338a); if (ZF) goto L03391; /* 0000:338a je 0x3391 */
    TR(0x0338c); { uint16_t t_ = SI; SI = AX; AX = t_; } /* 0000:338c xchg si, ax */
    TR(0x0338d); SI--; /* 0000:338d dec si */
    TR(0x0338e); SI--; /* 0000:338e dec si */
    TR(0x0338f); goto L0332a; /* 0000:338f jmp 0x332a */
L03391:
    TR(0x03391); AX = DS_; /* 0000:3391 mov ax, ds */
    TR(0x03393); CX = SS_; /* 0000:3393 mov cx, ss */
    TR(0x03395); /* 0000:3395 cmp ax, cx */
    TR(0x03397); if (AX == CX) goto L0339d; /* 0000:3397 je 0x339d */
    TR(0x03399); WW(ES_, 0x24fa, AX); /* 0000:3399 mov word ptr es:[0x24fa], ax */
L0339d:
    TR(0x0339d); AX = RW(DS_, BX); /* 0000:339d mov ax, word ptr [bx] */
    TR(0x0339f); WW(DS_, (uint16_t)(BX + 0x2), AX); /* 0000:339f mov word ptr [bx + 2], ax */
    TR(0x033a2); AX = 0; CF = 0; ZF = 1; /* 0000:33a2 xor ax, ax */
    TR(0x033a4); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:33a4 cdq  */
    TR(0x033a5); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:33a5 ret  */

/* ---- f_0000_33a6 */
L033a6:
    TR(0x033a6); PUSH(CX); /* 0000:33a6 push cx */
    TR(0x033a7); AX = RW(DS_, (uint16_t)(DI + 0xfffe)); /* 0000:33a7 mov ax, word ptr [di - 2] */
    TR(0x033aa); /* 0000:33aa test al, 1 */
    TR(0x033ac); if ((uint8_t)(AL & 0x1) == 0) goto L033b1; /* 0000:33ac je 0x33b1 */
    TR(0x033ae); CX -= AX; /* 0000:33ae sub cx, ax */
    TR(0x033b0); CX--; /* 0000:33b0 dec cx */
L033b1:
    TR(0x033b1); CX++; /* 0000:33b1 inc cx */
    TR(0x033b2); CX++; /* 0000:33b2 inc cx */
    TR(0x033b3); DX = 0x7fff; /* 0000:33b3 mov dx, 0x7fff */
L033b6:
    TR(0x033b6); /* 0000:33b6 cmp dx, word ptr es:[0x24fc] */
    TR(0x033bb); if (DX <= RW(ES_, 0x24fc)) goto L033c1; /* 0000:33bb jbe 0x33c1 */
    TR(0x033bd); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     ZF = (r_ == 0);   } } /* 0000:33bd shr dx, 1 */
    TR(0x033bf); if (!ZF) goto L033b6; /* 0000:33bf jne 0x33b6 */
L033c1:
    TR(0x033c1); AX = CX; /* 0000:33c1 mov ax, cx */
    TR(0x033c3); { uint16_t a_ = AX, b_ = SI; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:33c3 add ax, si */
    TR(0x033c5); if (CF) goto L033dc; /* 0000:33c5 jb 0x33dc */
    TR(0x033c7); { uint16_t a_ = AX, b_ = DX; unsigned r_ = (unsigned)a_ + b_;   AX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:33c7 add ax, dx */
    TR(0x033c9); if (CF) goto L033d8; /* 0000:33c9 jb 0x33d8 */
    TR(0x033cb); DX = (uint16_t)~DX; /* 0000:33cb not dx */
    TR(0x033cd); AX &= DX; /* 0000:33cd and ax, dx */
    TR(0x033cf); AX -= SI; /* 0000:33cf sub ax, si */
    TR(0x033d1); PUSH(0x33d4); goto L033e0; /* 0000:33d1 call 0x33e0 */
L033d4:
    TR(0x033d4); if (!ZF) goto L033de; /* 0000:33d4 jne 0x33de */
    TR(0x033d6); DX = (uint16_t)~DX; /* 0000:33d6 not dx */
L033d8:
    TR(0x033d8); { uint16_t a_ = DX; unsigned n_ = 1 & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     DX = r_;     ZF = (r_ == 0);   } } /* 0000:33d8 shr dx, 1 */
    TR(0x033da); if (!ZF) goto L033c1; /* 0000:33da jne 0x33c1 */
L033dc:
    TR(0x033dc); AX = 0; CF = 0; ZF = 1; /* 0000:33dc xor ax, ax */
L033de:
    TR(0x033de); CX = POP(); /* 0000:33de pop cx */
    TR(0x033df); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:33df ret  */

/* ---- f_0000_33e0 */
L033e0:
    TR(0x033e0); PUSH(DX); /* 0000:33e0 push dx */
    TR(0x033e1); PUSH(CX); /* 0000:33e1 push cx */
    TR(0x033e2); PUSH(0x33e5); goto L03402; /* 0000:33e2 call 0x3402 */
L033e5:
    TR(0x033e5); if (ZF) goto L033ff; /* 0000:33e5 je 0x33ff */
    TR(0x033e7); PUSH(DI); /* 0000:33e7 push di */
    TR(0x033e8); DI = SI; /* 0000:33e8 mov di, si */
    TR(0x033ea); SI = AX; /* 0000:33ea mov si, ax */
    TR(0x033ec); SI += DX; /* 0000:33ec add si, dx */
    TR(0x033ee); WW(DS_, (uint16_t)(SI + 0xfffe), 0xfffe); /* 0000:33ee mov word ptr [si - 2], 0xfffe */
    TR(0x033f3); WW(DS_, (uint16_t)(BX + 0x6), SI); /* 0000:33f3 mov word ptr [bx + 6], si */
    TR(0x033f6); DX = SI; /* 0000:33f6 mov dx, si */
    TR(0x033f8); { uint16_t a_ = DX, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   DX = (uint16_t)r_;   CF = ((r_ >> 16) & 1); } /* 0000:33f8 sub dx, di */
    TR(0x033fa); { uint16_t a_ = DX, b_ = 1; unsigned r_ = (unsigned)a_ - 1;   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:33fa dec dx */
    TR(0x033fb); WW(DS_, (uint16_t)(DI + 0xfffe), DX); /* 0000:33fb mov word ptr [di - 2], dx */
    TR(0x033fe); AX = POP(); /* 0000:33fe pop ax */
L033ff:
    TR(0x033ff); CX = POP(); /* 0000:33ff pop cx */
    TR(0x03400); DX = POP(); /* 0000:3400 pop dx */
    TR(0x03401); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:3401 ret  */

/* ---- f_0000_3402 */
L03402:
    TR(0x03402); PUSH(BX); /* 0000:3402 push bx */
    TR(0x03403); PUSH(AX); /* 0000:3403 push ax */
    TR(0x03404); DX = 0; /* 0000:3404 xor dx, dx */
    TR(0x03406); PUSH(DS_); /* 0000:3406 push ds */
    TR(0x03407); PUSH(DX); /* 0000:3407 push dx */
    TR(0x03408); PUSH(DX); /* 0000:3408 push dx */
    TR(0x03409); PUSH(AX); /* 0000:3409 push ax */
    TR(0x0340a); AX = 0x1; /* 0000:340a mov ax, 1 */
    TR(0x0340d); PUSH(AX); /* 0000:340d push ax */
    TR(0x0340e); PUSH(ES_); /* 0000:340e push es */
    TR(0x0340f); DS_ = POP(); /* 0000:340f pop ds */
    TR(0x03410); PUSH(0x3413); goto L03452; /* 0000:3410 call 0x3452 */
L03413:
    TR(0x03413); SP += 0x8; /* 0000:3413 add sp, 8 */
    TR(0x03416); { uint16_t a_ = DX, b_ = 0xffff; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:3416 cmp dx, -1 */
    TR(0x03419); DS_ = POP(); /* 0000:3419 pop ds */
    TR(0x0341a); DX = POP(); /* 0000:341a pop dx */
    TR(0x0341b); BX = POP(); /* 0000:341b pop bx */
    TR(0x0341c); if (ZF) goto L03420; /* 0000:341c je 0x3420 */
    TR(0x0341e); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:341e or dx, dx */
L03420:
    TR(0x03420); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:3420 ret  */

/* ---- f_0000_3452 */
L03452:
    TR(0x03452); PUSH(BP); /* 0000:3452 push bp */
    TR(0x03453); BP = SP; /* 0000:3453 mov bp, sp */
    TR(0x03455); PUSH(SI); /* 0000:3455 push si */
    TR(0x03456); PUSH(DI); /* 0000:3456 push di */
    TR(0x03457); PUSH(ES_); /* 0000:3457 push es */
    TR(0x03458); { uint16_t a_ = RW(SS_, (uint16_t)(BP + 0x8)), b_ = 0x0; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:3458 cmp word ptr [bp + 8], 0 */
    TR(0x0345c); if (!ZF) goto L03496; /* 0000:345c jne 0x3496 */
    TR(0x0345e); DI = 0x22ec; /* 0000:345e mov di, 0x22ec */
    TR(0x03461); DX = RW(SS_, (uint16_t)(BP + 0x6)); /* 0000:3461 mov dx, word ptr [bp + 6] */
    TR(0x03464); AX = RW(SS_, (uint16_t)(BP + 0x4)); /* 0000:3464 mov ax, word ptr [bp + 4] */
    TR(0x03467); AX--; /* 0000:3467 dec ax */
    TR(0x03468); if ((uint16_t)AX != 0) goto L03471; /* 0000:3468 jne 0x3471 */
    TR(0x0346a); PUSH(0x346d); goto L034c0; /* 0000:346a call 0x34c0 */
L0346d:
    TR(0x0346d); if (CF) goto L03496; /* 0000:346d jb 0x3496 */
    TR(0x0346f); goto L034b9; /* 0000:346f jmp 0x34b9 */
L03471:
    TR(0x03471); SI = RW(DS_, 0x233c); /* 0000:3471 mov si, word ptr [0x233c] */
    TR(0x03475); AX--; /* 0000:3475 dec ax */
    TR(0x03476); if ((uint16_t)AX == 0) goto L03489; /* 0000:3476 je 0x3489 */
    TR(0x03478); /* 0000:3478 cmp si, di */
    TR(0x0347a); if (SI == DI) goto L03489; /* 0000:347a je 0x3489 */
    TR(0x0347c); AX = RW(DS_, (uint16_t)(SI + 0x2)); /* 0000:347c mov ax, word ptr [si + 2] */
    TR(0x0347f); WW(SS_, (uint16_t)(BP + 0xc), AX); /* 0000:347f mov word ptr [bp + 0xc], ax */
    TR(0x03482); PUSH(SI); /* 0000:3482 push si */
    TR(0x03483); PUSH(0x3486); goto L034c0; /* 0000:3483 call 0x34c0 */
L03486:
    TR(0x03486); SI = POP(); /* 0000:3486 pop si */
    TR(0x03487); if (!CF) goto L034b9; /* 0000:3487 jae 0x34b9 */
L03489:
    TR(0x03489); SI += 0x4; /* 0000:3489 add si, 4 */
    TR(0x0348c); { uint16_t a_ = SI, b_ = 0x233c; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:348c cmp si, 0x233c */
    TR(0x03490); if (!CF) goto L03496; /* 0000:3490 jae 0x3496 */
    TR(0x03492); { uint16_t a_ = DX, b_ = DX; unsigned r_ = (unsigned)(a_ | b_);   DX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = 0; } /* 0000:3492 or dx, dx */
    TR(0x03494); if (!ZF) goto L0349c; /* 0000:3494 jne 0x349c */
L03496:
    TR(0x03496); AX = 0xffff; /* 0000:3496 mov ax, 0xffff */
    TR(0x03499); DX = (AX & 0x8000) ? 0xffff : 0; /* 0000:3499 cdq  */
    TR(0x0349a); goto L034b9; /* 0000:349a jmp 0x34b9 */
L0349c:
    TR(0x0349c); BX = DX; /* 0000:349c mov bx, dx */
    TR(0x0349e); { uint16_t a_ = BX, b_ = 0xf; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:349e add bx, 0xf */
    TR(0x034a1); { uint16_t a_ = BX; unsigned c_ = CF; CF = a_ & 1; BX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:34a1 rcr bx, 1 */
    TR(0x034a3); CL = 0x3; /* 0000:34a3 mov cl, 3 */
    TR(0x034a5); { uint16_t a_ = BX; unsigned n_ = CL & 0x1f;   if (n_) { uint16_t r_ = (uint16_t)(a_ >> n_);     BX = r_;     ZF = (r_ == 0);   } } /* 0000:34a5 shr bx, cl */
    TR(0x034a7); AH = 0x48; /* 0000:34a7 mov ah, 0x48 */
    TR(0x034a9); do_int(0x21); /* 0000:34a9 int 0x21 */
    TR(0x034ab); if (CF) goto L03496; /* 0000:34ab jb 0x3496 */
    TR(0x034ad); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:34ad xchg dx, ax */
    TR(0x034ae); WW(DS_, SI, AX); /* 0000:34ae mov word ptr [si], ax */
    TR(0x034b0); WW(DS_, (uint16_t)(SI + 0x2), DX); /* 0000:34b0 mov word ptr [si + 2], dx */
    TR(0x034b3); WW(DS_, 0x233c, SI); /* 0000:34b3 mov word ptr [0x233c], si */
    TR(0x034b7); AX = 0; CF = 0; ZF = 1; /* 0000:34b7 xor ax, ax */
L034b9:
    TR(0x034b9); ES_ = POP(); /* 0000:34b9 pop es */
    TR(0x034ba); DI = POP(); /* 0000:34ba pop di */
    TR(0x034bb); SI = POP(); /* 0000:34bb pop si */
    TR(0x034bc); SP = BP; /* 0000:34bc mov sp, bp */
    TR(0x034be); BP = POP(); /* 0000:34be pop bp */
    TR(0x034bf); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:34bf ret  */

/* ---- f_0000_34c0 */
L034c0:
    TR(0x034c0); CX = RW(SS_, (uint16_t)(BP + 0xc)); /* 0000:34c0 mov cx, word ptr [bp + 0xc] */
    TR(0x034c3); SI = DI; /* 0000:34c3 mov si, di */
L034c5:
    TR(0x034c5); /* 0000:34c5 cmp word ptr [si + 2], cx */
    TR(0x034c8); if (RW(DS_, (uint16_t)(SI + 0x2)) == CX) goto L034d6; /* 0000:34c8 je 0x34d6 */
    TR(0x034ca); SI += 0x4; /* 0000:34ca add si, 4 */
    TR(0x034cd); { uint16_t a_ = SI, b_ = 0x233c; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:34cd cmp si, 0x233c */
    TR(0x034d1); if (!ZF) goto L034c5; /* 0000:34d1 jne 0x34c5 */
    TR(0x034d3); CF = 1; /* 0000:34d3 stc  */
    TR(0x034d4); goto L03515; /* 0000:34d4 jmp 0x3515 */
L034d6:
    TR(0x034d6); BX = DX; /* 0000:34d6 mov bx, dx */
    TR(0x034d8); { uint16_t a_ = BX, b_ = RW(DS_, SI); unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0);   CF = (r_ > 0xffff); } /* 0000:34d8 add bx, word ptr [si] */
    TR(0x034da); if (CF) goto L03515; /* 0000:34da jb 0x3515 */
    TR(0x034dc); DX = BX; /* 0000:34dc mov dx, bx */
    TR(0x034de); ES_ = CX; /* 0000:34de mov es, cx */
    TR(0x034e0); /* 0000:34e0 cmp si, di */
    TR(0x034e2); if (SI != DI) goto L034ea; /* 0000:34e2 jne 0x34ea */
    TR(0x034e4); { uint16_t a_ = RW(DS_, 0x22e8), b_ = BX; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:34e4 cmp word ptr [0x22e8], bx */
    TR(0x034e8); if (!CF) goto L03510; /* 0000:34e8 jae 0x3510 */
L034ea:
    TR(0x034ea); { uint16_t a_ = BX, b_ = 0xf; unsigned r_ = (unsigned)a_ + b_;   BX = (uint16_t)r_;   CF = (r_ > 0xffff); } /* 0000:34ea add bx, 0xf */
    TR(0x034ed); { uint16_t a_ = BX; unsigned c_ = CF; CF = a_ & 1; BX = (uint16_t)((a_ >> 1) | (c_ << 15)); } /* 0000:34ed rcr bx, 1 */
    TR(0x034ef); BX >>= 1; /* 0000:34ef shr bx, 1 */
    TR(0x034f1); BX >>= 1; /* 0000:34f1 shr bx, 1 */
    TR(0x034f3); BX >>= 1; /* 0000:34f3 shr bx, 1 */
    TR(0x034f5); { uint16_t a_ = SI, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:34f5 cmp si, di */
    TR(0x034f7); if (!ZF) goto L03502; /* 0000:34f7 jne 0x3502 */
    TR(0x034f9); BX += CX; /* 0000:34f9 add bx, cx */
    TR(0x034fb); AX = RW(DS_, 0x24a6); /* 0000:34fb mov ax, word ptr [0x24a6] */
    TR(0x034fe); { uint16_t a_ = BX, b_ = AX; unsigned r_ = (unsigned)a_ - b_;   BX = (uint16_t)r_;   ZF = ((r_ & 0xffff) == 0); } /* 0000:34fe sub bx, ax */
    TR(0x03500); ES_ = AX; /* 0000:3500 mov es, ax */
L03502:
    TR(0x03502); AH = 0x4a; /* 0000:3502 mov ah, 0x4a */
    TR(0x03504); do_int(0x21); /* 0000:3504 int 0x21 */
    TR(0x03506); if (CF) goto L03515; /* 0000:3506 jb 0x3515 */
    TR(0x03508); { uint16_t a_ = SI, b_ = DI; unsigned r_ = (unsigned)a_ - b_;   ZF = ((r_ & 0xffff) == 0);   CF = ((r_ >> 16) & 1); } /* 0000:3508 cmp si, di */
    TR(0x0350a); if (!ZF) goto L03510; /* 0000:350a jne 0x3510 */
    TR(0x0350c); WW(DS_, 0x22e8, DX); /* 0000:350c mov word ptr [0x22e8], dx */
L03510:
    TR(0x03510); { uint16_t t_ = DX; DX = AX; AX = t_; } /* 0000:3510 xchg dx, ax */
    TR(0x03511); { uint16_t t_ = RW(DS_, SI); WW(DS_, SI, AX); AX = t_; } /* 0000:3511 xchg word ptr [si], ax */
    TR(0x03513); DX = CX; /* 0000:3513 mov dx, cx */
L03515:
    TR(0x03515); { uint16_t o_ = POP(); jkey = 0x00000 + o_; goto dispatch; } /* 0000:3515 ret  */

dispatch:
    switch (jkey) {
    case 0x0008c: goto L0008c;
    case 0x00092: goto L00092;
    case 0x000a6: goto L000a6;
    case 0x000aa: goto L000aa;
    case 0x000c5: goto L000c5;
    case 0x000cd: goto L000cd;
    case 0x000d0: goto L000d0;
    case 0x000d3: goto L000d3;
    case 0x000d6: goto L000d6;
    case 0x000d9: goto L000d9;
    case 0x000df: goto L000df;
    case 0x000e2: goto L000e2;
    case 0x000e5: goto L000e5;
    case 0x000e8: goto L000e8;
    case 0x000eb: goto L000eb;
    case 0x000ee: goto L000ee;
    case 0x000f1: goto L000f1;
    case 0x000f4: goto L000f4;
    case 0x000f7: goto L000f7;
    case 0x000ff: goto L000ff;
    case 0x0010a: goto L0010a;
    case 0x0010d: goto L0010d;
    case 0x00110: goto L00110;
    case 0x00115: goto L00115;
    case 0x00128: goto L00128;
    case 0x00133: goto L00133;
    case 0x0013a: goto L0013a;
    case 0x0013d: goto L0013d;
    case 0x0013e: goto L0013e;
    case 0x00141: goto L00141;
    case 0x00162: goto L00162;
    case 0x00171: goto L00171;
    case 0x0017f: goto L0017f;
    case 0x0018a: goto L0018a;
    case 0x00195: goto L00195;
    case 0x0019f: goto L0019f;
    case 0x001a2: goto L001a2;
    case 0x001b3: goto L001b3;
    case 0x001c0: goto L001c0;
    case 0x001c3: goto L001c3;
    case 0x001d4: goto L001d4;
    case 0x001e1: goto L001e1;
    case 0x001e4: goto L001e4;
    case 0x001ea: goto L001ea;
    case 0x001f6: goto L001f6;
    case 0x001f9: goto L001f9;
    case 0x001fc: goto L001fc;
    case 0x001ff: goto L001ff;
    case 0x00216: goto L00216;
    case 0x00219: goto L00219;
    case 0x00226: goto L00226;
    case 0x00228: goto L00228;
    case 0x0022b: goto L0022b;
    case 0x00235: goto L00235;
    case 0x0023b: goto L0023b;
    case 0x0023f: goto L0023f;
    case 0x00241: goto L00241;
    case 0x00245: goto L00245;
    case 0x00249: goto L00249;
    case 0x0024d: goto L0024d;
    case 0x00251: goto L00251;
    case 0x00254: goto L00254;
    case 0x00260: goto L00260;
    case 0x00267: goto L00267;
    case 0x0026c: goto L0026c;
    case 0x00285: goto L00285;
    case 0x00288: goto L00288;
    case 0x00290: goto L00290;
    case 0x00297: goto L00297;
    case 0x002a3: goto L002a3;
    case 0x002af: goto L002af;
    case 0x002b4: goto L002b4;
    case 0x002d5: goto L002d5;
    case 0x002e4: goto L002e4;
    case 0x002ec: goto L002ec;
    case 0x002f1: goto L002f1;
    case 0x002f3: goto L002f3;
    case 0x002fd: goto L002fd;
    case 0x00308: goto L00308;
    case 0x00333: goto L00333;
    case 0x00336: goto L00336;
    case 0x0033f: goto L0033f;
    case 0x00342: goto L00342;
    case 0x0034a: goto L0034a;
    case 0x0034d: goto L0034d;
    case 0x00355: goto L00355;
    case 0x0035d: goto L0035d;
    case 0x00377: goto L00377;
    case 0x0039f: goto L0039f;
    case 0x003b3: goto L003b3;
    case 0x003cb: goto L003cb;
    case 0x003e3: goto L003e3;
    case 0x003ea: goto L003ea;
    case 0x003ed: goto L003ed;
    case 0x00400: goto L00400;
    case 0x00403: goto L00403;
    case 0x00414: goto L00414;
    case 0x0041b: goto L0041b;
    case 0x00429: goto L00429;
    case 0x0042c: goto L0042c;
    case 0x0042e: goto L0042e;
    case 0x00436: goto L00436;
    case 0x00439: goto L00439;
    case 0x0043b: goto L0043b;
    case 0x00443: goto L00443;
    case 0x00446: goto L00446;
    case 0x00449: goto L00449;
    case 0x0044c: goto L0044c;
    case 0x0044f: goto L0044f;
    case 0x00452: goto L00452;
    case 0x00453: goto L00453;
    case 0x00456: goto L00456;
    case 0x0045f: goto L0045f;
    case 0x00462: goto L00462;
    case 0x0049b: goto L0049b;
    case 0x004cb: goto L004cb;
    case 0x004d6: goto L004d6;
    case 0x004d9: goto L004d9;
    case 0x004dc: goto L004dc;
    case 0x004df: goto L004df;
    case 0x004e2: goto L004e2;
    case 0x004e4: goto L004e4;
    case 0x0050d: goto L0050d;
    case 0x00526: goto L00526;
    case 0x00540: goto L00540;
    case 0x0054c: goto L0054c;
    case 0x00585: goto L00585;
    case 0x0058e: goto L0058e;
    case 0x0060a: goto L0060a;
    case 0x00611: goto L00611;
    case 0x00616: goto L00616;
    case 0x00633: goto L00633;
    case 0x0063c: goto L0063c;
    case 0x00655: goto L00655;
    case 0x00659: goto L00659;
    case 0x0065c: goto L0065c;
    case 0x0065e: goto L0065e;
    case 0x00666: goto L00666;
    case 0x00677: goto L00677;
    case 0x0068c: goto L0068c;
    case 0x0069f: goto L0069f;
    case 0x006ac: goto L006ac;
    case 0x006b2: goto L006b2;
    case 0x006bf: goto L006bf;
    case 0x006cc: goto L006cc;
    case 0x006d2: goto L006d2;
    case 0x006e5: goto L006e5;
    case 0x006f2: goto L006f2;
    case 0x006f8: goto L006f8;
    case 0x00705: goto L00705;
    case 0x00712: goto L00712;
    case 0x00718: goto L00718;
    case 0x00719: goto L00719;
    case 0x00746: goto L00746;
    case 0x00749: goto L00749;
    case 0x00752: goto L00752;
    case 0x00755: goto L00755;
    case 0x00776: goto L00776;
    case 0x00787: goto L00787;
    case 0x0079c: goto L0079c;
    case 0x007b1: goto L007b1;
    case 0x007c4: goto L007c4;
    case 0x007cf: goto L007cf;
    case 0x007d8: goto L007d8;
    case 0x007e6: goto L007e6;
    case 0x007e9: goto L007e9;
    case 0x007fa: goto L007fa;
    case 0x00801: goto L00801;
    case 0x00836: goto L00836;
    case 0x00839: goto L00839;
    case 0x0083a: goto L0083a;
    case 0x00861: goto L00861;
    case 0x0086a: goto L0086a;
    case 0x00875: goto L00875;
    case 0x00876: goto L00876;
    case 0x0087b: goto L0087b;
    case 0x00881: goto L00881;
    case 0x00884: goto L00884;
    case 0x0088b: goto L0088b;
    case 0x0088e: goto L0088e;
    case 0x00894: goto L00894;
    case 0x008a5: goto L008a5;
    case 0x008ba: goto L008ba;
    case 0x008d7: goto L008d7;
    case 0x008de: goto L008de;
    case 0x008ef: goto L008ef;
    case 0x008f6: goto L008f6;
    case 0x008fa: goto L008fa;
    case 0x00902: goto L00902;
    case 0x00913: goto L00913;
    case 0x0092b: goto L0092b;
    case 0x0092f: goto L0092f;
    case 0x00947: goto L00947;
    case 0x00953: goto L00953;
    case 0x00964: goto L00964;
    case 0x0097f: goto L0097f;
    case 0x00989: goto L00989;
    case 0x0098a: goto L0098a;
    case 0x00992: goto L00992;
    case 0x00995: goto L00995;
    case 0x00998: goto L00998;
    case 0x0099b: goto L0099b;
    case 0x009a3: goto L009a3;
    case 0x009ab: goto L009ab;
    case 0x009b2: goto L009b2;
    case 0x009cb: goto L009cb;
    case 0x009cc: goto L009cc;
    case 0x009d2: goto L009d2;
    case 0x009f2: goto L009f2;
    case 0x009fb: goto L009fb;
    case 0x00a02: goto L00a02;
    case 0x00a0a: goto L00a0a;
    case 0x00a14: goto L00a14;
    case 0x00a17: goto L00a17;
    case 0x00a1a: goto L00a1a;
    case 0x00a24: goto L00a24;
    case 0x00a27: goto L00a27;
    case 0x00a2a: goto L00a2a;
    case 0x00a32: goto L00a32;
    case 0x00a3a: goto L00a3a;
    case 0x00a3d: goto L00a3d;
    case 0x00a4b: goto L00a4b;
    case 0x00a52: goto L00a52;
    case 0x00a60: goto L00a60;
    case 0x00a71: goto L00a71;
    case 0x00a74: goto L00a74;
    case 0x00a77: goto L00a77;
    case 0x00a86: goto L00a86;
    case 0x00aba: goto L00aba;
    case 0x00abd: goto L00abd;
    case 0x00abf: goto L00abf;
    case 0x00aca: goto L00aca;
    case 0x00ae3: goto L00ae3;
    case 0x00afa: goto L00afa;
    case 0x00afc: goto L00afc;
    case 0x00b0a: goto L00b0a;
    case 0x00b13: goto L00b13;
    case 0x00b1d: goto L00b1d;
    case 0x00b27: goto L00b27;
    case 0x00b2c: goto L00b2c;
    case 0x00b30: goto L00b30;
    case 0x00b4b: goto L00b4b;
    case 0x00b50: goto L00b50;
    case 0x00b53: goto L00b53;
    case 0x00b58: goto L00b58;
    case 0x00b5d: goto L00b5d;
    case 0x00b86: goto L00b86;
    case 0x00b92: goto L00b92;
    case 0x00bbb: goto L00bbb;
    case 0x00bc7: goto L00bc7;
    case 0x00be5: goto L00be5;
    case 0x00beb: goto L00beb;
    case 0x00bf3: goto L00bf3;
    case 0x00c04: goto L00c04;
    case 0x00c0b: goto L00c0b;
    case 0x00c1c: goto L00c1c;
    case 0x00c20: goto L00c20;
    case 0x00c31: goto L00c31;
    case 0x00c36: goto L00c36;
    case 0x00c56: goto L00c56;
    case 0x00c59: goto L00c59;
    case 0x00c62: goto L00c62;
    case 0x00c65: goto L00c65;
    case 0x00c66: goto L00c66;
    case 0x00c6b: goto L00c6b;
    case 0x00c7e: goto L00c7e;
    case 0x00c9a: goto L00c9a;
    case 0x00cb4: goto L00cb4;
    case 0x00cbb: goto L00cbb;
    case 0x00cca: goto L00cca;
    case 0x00ce6: goto L00ce6;
    case 0x00d07: goto L00d07;
    case 0x00d1a: goto L00d1a;
    case 0x00d21: goto L00d21;
    case 0x00d24: goto L00d24;
    case 0x00d27: goto L00d27;
    case 0x00d2a: goto L00d2a;
    case 0x00d2d: goto L00d2d;
    case 0x00d30: goto L00d30;
    case 0x00d35: goto L00d35;
    case 0x00d38: goto L00d38;
    case 0x00d3b: goto L00d3b;
    case 0x00d4e: goto L00d4e;
    case 0x00d67: goto L00d67;
    case 0x00d7e: goto L00d7e;
    case 0x00d81: goto L00d81;
    case 0x00d84: goto L00d84;
    case 0x00d97: goto L00d97;
    case 0x00d9c: goto L00d9c;
    case 0x00daf: goto L00daf;
    case 0x00dcb: goto L00dcb;
    case 0x00de5: goto L00de5;
    case 0x00dec: goto L00dec;
    case 0x00dfb: goto L00dfb;
    case 0x00e17: goto L00e17;
    case 0x00e38: goto L00e38;
    case 0x00e4b: goto L00e4b;
    case 0x00e52: goto L00e52;
    case 0x00e55: goto L00e55;
    case 0x00e58: goto L00e58;
    case 0x00e5b: goto L00e5b;
    case 0x00e5e: goto L00e5e;
    case 0x00e61: goto L00e61;
    case 0x00e66: goto L00e66;
    case 0x00e69: goto L00e69;
    case 0x00e6c: goto L00e6c;
    case 0x00e7f: goto L00e7f;
    case 0x00e98: goto L00e98;
    case 0x00eaf: goto L00eaf;
    case 0x00eb2: goto L00eb2;
    case 0x00eb5: goto L00eb5;
    case 0x00ec8: goto L00ec8;
    case 0x00eee: goto L00eee;
    case 0x00f14: goto L00f14;
    case 0x00f1e: goto L00f1e;
    case 0x00f23: goto L00f23;
    case 0x00f26: goto L00f26;
    case 0x00f42: goto L00f42;
    case 0x00f4d: goto L00f4d;
    case 0x00f52: goto L00f52;
    case 0x00f55: goto L00f55;
    case 0x00f72: goto L00f72;
    case 0x00f95: goto L00f95;
    case 0x00faa: goto L00faa;
    case 0x00fb0: goto L00fb0;
    case 0x00fc4: goto L00fc4;
    case 0x00fc7: goto L00fc7;
    case 0x00fca: goto L00fca;
    case 0x00fcc: goto L00fcc;
    case 0x00fdf: goto L00fdf;
    case 0x00fe1: goto L00fe1;
    case 0x00fe5: goto L00fe5;
    case 0x00fe7: goto L00fe7;
    case 0x00fed: goto L00fed;
    case 0x00ff7: goto L00ff7;
    case 0x00ffe: goto L00ffe;
    case 0x01001: goto L01001;
    case 0x01005: goto L01005;
    case 0x01009: goto L01009;
    case 0x0100d: goto L0100d;
    case 0x01014: goto L01014;
    case 0x01016: goto L01016;
    case 0x0101d: goto L0101d;
    case 0x01025: goto L01025;
    case 0x01042: goto L01042;
    case 0x01045: goto L01045;
    case 0x0104a: goto L0104a;
    case 0x0105b: goto L0105b;
    case 0x01060: goto L01060;
    case 0x01071: goto L01071;
    case 0x01086: goto L01086;
    case 0x0109b: goto L0109b;
    case 0x010b0: goto L010b0;
    case 0x010c5: goto L010c5;
    case 0x010da: goto L010da;
    case 0x010ef: goto L010ef;
    case 0x01104: goto L01104;
    case 0x01109: goto L01109;
    case 0x0110c: goto L0110c;
    case 0x01122: goto L01122;
    case 0x01127: goto L01127;
    case 0x0112e: goto L0112e;
    case 0x01131: goto L01131;
    case 0x01136: goto L01136;
    case 0x0113d: goto L0113d;
    case 0x01143: goto L01143;
    case 0x01154: goto L01154;
    case 0x01157: goto L01157;
    case 0x0115d: goto L0115d;
    case 0x01160: goto L01160;
    case 0x01165: goto L01165;
    case 0x0116b: goto L0116b;
    case 0x01171: goto L01171;
    case 0x01172: goto L01172;
    case 0x01178: goto L01178;
    case 0x0117b: goto L0117b;
    case 0x01180: goto L01180;
    case 0x01183: goto L01183;
    case 0x01190: goto L01190;
    case 0x0119b: goto L0119b;
    case 0x011c2: goto L011c2;
    case 0x011c9: goto L011c9;
    case 0x011ed: goto L011ed;
    case 0x011f2: goto L011f2;
    case 0x01207: goto L01207;
    case 0x0120c: goto L0120c;
    case 0x01216: goto L01216;
    case 0x0121d: goto L0121d;
    case 0x0122b: goto L0122b;
    case 0x01234: goto L01234;
    case 0x01236: goto L01236;
    case 0x01247: goto L01247;
    case 0x0124e: goto L0124e;
    case 0x01257: goto L01257;
    case 0x0125c: goto L0125c;
    case 0x01271: goto L01271;
    case 0x01276: goto L01276;
    case 0x0127c: goto L0127c;
    case 0x0127d: goto L0127d;
    case 0x01291: goto L01291;
    case 0x01299: goto L01299;
    case 0x012a0: goto L012a0;
    case 0x012a7: goto L012a7;
    case 0x012b2: goto L012b2;
    case 0x012bb: goto L012bb;
    case 0x012bc: goto L012bc;
    case 0x012bf: goto L012bf;
    case 0x012ca: goto L012ca;
    case 0x012cb: goto L012cb;
    case 0x012f8: goto L012f8;
    case 0x01308: goto L01308;
    case 0x01321: goto L01321;
    case 0x01331: goto L01331;
    case 0x01334: goto L01334;
    case 0x0133c: goto L0133c;
    case 0x01340: goto L01340;
    case 0x01346: goto L01346;
    case 0x01349: goto L01349;
    case 0x0134e: goto L0134e;
    case 0x01353: goto L01353;
    case 0x0135c: goto L0135c;
    case 0x01367: goto L01367;
    case 0x0165e: goto L0165e;
    case 0x01664: goto L01664;
    case 0x016ab: goto L016ab;
    case 0x016b7: goto L016b7;
    case 0x016c2: goto L016c2;
    case 0x016c8: goto L016c8;
    case 0x016ce: goto L016ce;
    case 0x016eb: goto L016eb;
    case 0x016f3: goto L016f3;
    case 0x016f5: goto L016f5;
    case 0x01708: goto L01708;
    case 0x01723: goto L01723;
    case 0x0172a: goto L0172a;
    case 0x0173e: goto L0173e;
    case 0x01740: goto L01740;
    case 0x01743: goto L01743;
    case 0x01745: goto L01745;
    case 0x0174e: goto L0174e;
    case 0x01750: goto L01750;
    case 0x0175c: goto L0175c;
    case 0x01763: goto L01763;
    case 0x01766: goto L01766;
    case 0x0176b: goto L0176b;
    case 0x01770: goto L01770;
    case 0x01776: goto L01776;
    case 0x01779: goto L01779;
    case 0x0177b: goto L0177b;
    case 0x0177e: goto L0177e;
    case 0x0177f: goto L0177f;
    case 0x01782: goto L01782;
    case 0x01787: goto L01787;
    case 0x0178c: goto L0178c;
    case 0x0178e: goto L0178e;
    case 0x01797: goto L01797;
    case 0x0179b: goto L0179b;
    case 0x0179d: goto L0179d;
    case 0x017a5: goto L017a5;
    case 0x017b1: goto L017b1;
    case 0x017b9: goto L017b9;
    case 0x017bc: goto L017bc;
    case 0x017c0: goto L017c0;
    case 0x017c9: goto L017c9;
    case 0x017cd: goto L017cd;
    case 0x017d4: goto L017d4;
    case 0x017df: goto L017df;
    case 0x017ed: goto L017ed;
    case 0x017fb: goto L017fb;
    case 0x01805: goto L01805;
    case 0x01813: goto L01813;
    case 0x0181d: goto L0181d;
    case 0x0182e: goto L0182e;
    case 0x01836: goto L01836;
    case 0x01844: goto L01844;
    case 0x01853: goto L01853;
    case 0x01860: goto L01860;
    case 0x01869: goto L01869;
    case 0x01871: goto L01871;
    case 0x01885: goto L01885;
    case 0x018b0: goto L018b0;
    case 0x018c4: goto L018c4;
    case 0x018cc: goto L018cc;
    case 0x01902: goto L01902;
    case 0x01925: goto L01925;
    case 0x01931: goto L01931;
    case 0x01951: goto L01951;
    case 0x01954: goto L01954;
    case 0x0198e: goto L0198e;
    case 0x019c8: goto L019c8;
    case 0x019e5: goto L019e5;
    case 0x019f7: goto L019f7;
    case 0x01a63: goto L01a63;
    case 0x01b3c: goto L01b3c;
    case 0x01bf5: goto L01bf5;
    case 0x01c3c: goto L01c3c;
    case 0x01c3f: goto L01c3f;
    case 0x01c46: goto L01c46;
    case 0x01c48: goto L01c48;
    case 0x01c4e: goto L01c4e;
    case 0x01c51: goto L01c51;
    case 0x01c56: goto L01c56;
    case 0x01c64: goto L01c64;
    case 0x01c67: goto L01c67;
    case 0x01c6a: goto L01c6a;
    case 0x01c6b: goto L01c6b;
    case 0x01c71: goto L01c71;
    case 0x01c7b: goto L01c7b;
    case 0x01c7c: goto L01c7c;
    case 0x01c8a: goto L01c8a;
    case 0x01ca0: goto L01ca0;
    case 0x01cb5: goto L01cb5;
    case 0x01cca: goto L01cca;
    case 0x01cdf: goto L01cdf;
    case 0x01cf4: goto L01cf4;
    case 0x01d09: goto L01d09;
    case 0x01d1e: goto L01d1e;
    case 0x01d33: goto L01d33;
    case 0x01d3a: goto L01d3a;
    case 0x01d5f: goto L01d5f;
    case 0x01d77: goto L01d77;
    case 0x01d7e: goto L01d7e;
    case 0x01d85: goto L01d85;
    case 0x01d89: goto L01d89;
    case 0x01d8b: goto L01d8b;
    case 0x01d9f: goto L01d9f;
    case 0x01dd3: goto L01dd3;
    case 0x01e2c: goto L01e2c;
    case 0x01e82: goto L01e82;
    case 0x01e8c: goto L01e8c;
    case 0x01ea0: goto L01ea0;
    case 0x01ea5: goto L01ea5;
    case 0x01eb8: goto L01eb8;
    case 0x01f13: goto L01f13;
    case 0x01f1a: goto L01f1a;
    case 0x01f1c: goto L01f1c;
    case 0x01f1f: goto L01f1f;
    case 0x01f23: goto L01f23;
    case 0x01f27: goto L01f27;
    case 0x01f2a: goto L01f2a;
    case 0x01f36: goto L01f36;
    case 0x01f3a: goto L01f3a;
    case 0x01f88: goto L01f88;
    case 0x01f92: goto L01f92;
    case 0x01f9c: goto L01f9c;
    case 0x01fa1: goto L01fa1;
    case 0x01ff8: goto L01ff8;
    case 0x02004: goto L02004;
    case 0x0200c: goto L0200c;
    case 0x02012: goto L02012;
    case 0x02013: goto L02013;
    case 0x02017: goto L02017;
    case 0x0201b: goto L0201b;
    case 0x02023: goto L02023;
    case 0x02028: goto L02028;
    case 0x0202e: goto L0202e;
    case 0x02086: goto L02086;
    case 0x020f0: goto L020f0;
    case 0x02106: goto L02106;
    case 0x0212f: goto L0212f;
    case 0x0213f: goto L0213f;
    case 0x02141: goto L02141;
    case 0x02150: goto L02150;
    case 0x0215f: goto L0215f;
    case 0x02160: goto L02160;
    case 0x0217b: goto L0217b;
    case 0x02184: goto L02184;
    case 0x0218d: goto L0218d;
    case 0x02194: goto L02194;
    case 0x02196: goto L02196;
    case 0x0219a: goto L0219a;
    case 0x021a6: goto L021a6;
    case 0x021c1: goto L021c1;
    case 0x021c5: goto L021c5;
    case 0x021c7: goto L021c7;
    case 0x021cb: goto L021cb;
    case 0x021ce: goto L021ce;
    case 0x021d2: goto L021d2;
    case 0x021d6: goto L021d6;
    case 0x021db: goto L021db;
    case 0x021e4: goto L021e4;
    case 0x021e5: goto L021e5;
    case 0x021ee: goto L021ee;
    case 0x021ef: goto L021ef;
    case 0x021f8: goto L021f8;
    case 0x0228c: goto L0228c;
    case 0x02299: goto L02299;
    case 0x022ae: goto L022ae;
    case 0x022b0: goto L022b0;
    case 0x022b1: goto L022b1;
    case 0x0230e: goto L0230e;
    case 0x02321: goto L02321;
    case 0x02325: goto L02325;
    case 0x02339: goto L02339;
    case 0x02341: goto L02341;
    case 0x02357: goto L02357;
    case 0x02364: goto L02364;
    case 0x0236d: goto L0236d;
    case 0x02372: goto L02372;
    case 0x02378: goto L02378;
    case 0x0237b: goto L0237b;
    case 0x0237f: goto L0237f;
    case 0x02382: goto L02382;
    case 0x02384: goto L02384;
    case 0x02385: goto L02385;
    case 0x0238a: goto L0238a;
    case 0x02392: goto L02392;
    case 0x02399: goto L02399;
    case 0x0239d: goto L0239d;
    case 0x023a0: goto L023a0;
    case 0x023a1: goto L023a1;
    case 0x023c3: goto L023c3;
    case 0x023c5: goto L023c5;
    case 0x023e7: goto L023e7;
    case 0x023e9: goto L023e9;
    case 0x0240b: goto L0240b;
    case 0x0240d: goto L0240d;
    case 0x0241f: goto L0241f;
    case 0x02421: goto L02421;
    case 0x02427: goto L02427;
    case 0x02429: goto L02429;
    case 0x0242f: goto L0242f;
    case 0x02437: goto L02437;
    case 0x0244e: goto L0244e;
    case 0x02464: goto L02464;
    case 0x02468: goto L02468;
    case 0x024a8: goto L024a8;
    case 0x024e7: goto L024e7;
    case 0x024ef: goto L024ef;
    case 0x02504: goto L02504;
    case 0x0250a: goto L0250a;
    case 0x02529: goto L02529;
    case 0x0253c: goto L0253c;
    case 0x02540: goto L02540;
    case 0x02542: goto L02542;
    case 0x0254c: goto L0254c;
    case 0x02554: goto L02554;
    case 0x02558: goto L02558;
    case 0x0255a: goto L0255a;
    case 0x02561: goto L02561;
    case 0x0256a: goto L0256a;
    case 0x02589: goto L02589;
    case 0x0259c: goto L0259c;
    case 0x025a0: goto L025a0;
    case 0x025a2: goto L025a2;
    case 0x025a9: goto L025a9;
    case 0x025b1: goto L025b1;
    case 0x025b5: goto L025b5;
    case 0x025b7: goto L025b7;
    case 0x025be: goto L025be;
    case 0x025c7: goto L025c7;
    case 0x025db: goto L025db;
    case 0x025e0: goto L025e0;
    case 0x025ed: goto L025ed;
    case 0x025f5: goto L025f5;
    case 0x02606: goto L02606;
    case 0x02607: goto L02607;
    case 0x02610: goto L02610;
    case 0x02616: goto L02616;
    case 0x02618: goto L02618;
    case 0x02620: goto L02620;
    case 0x02622: goto L02622;
    case 0x0262b: goto L0262b;
    case 0x0262c: goto L0262c;
    case 0x02633: goto L02633;
    case 0x02639: goto L02639;
    case 0x02642: goto L02642;
    case 0x0264c: goto L0264c;
    case 0x0264e: goto L0264e;
    case 0x02656: goto L02656;
    case 0x0265a: goto L0265a;
    case 0x02665: goto L02665;
    case 0x0266c: goto L0266c;
    case 0x0267b: goto L0267b;
    case 0x02681: goto L02681;
    case 0x02685: goto L02685;
    case 0x02686: goto L02686;
    case 0x0268e: goto L0268e;
    case 0x02693: goto L02693;
    case 0x026bc: goto L026bc;
    case 0x026ce: goto L026ce;
    case 0x026d0: goto L026d0;
    case 0x026d5: goto L026d5;
    case 0x026da: goto L026da;
    case 0x026dd: goto L026dd;
    case 0x026ee: goto L026ee;
    case 0x026f2: goto L026f2;
    case 0x026f9: goto L026f9;
    case 0x02700: goto L02700;
    case 0x02715: goto L02715;
    case 0x02726: goto L02726;
    case 0x0272d: goto L0272d;
    case 0x02737: goto L02737;
    case 0x0273c: goto L0273c;
    case 0x02750: goto L02750;
    case 0x02766: goto L02766;
    case 0x027c2: goto L027c2;
    case 0x027d2: goto L027d2;
    case 0x027d4: goto L027d4;
    case 0x027ec: goto L027ec;
    case 0x02851: goto L02851;
    case 0x02862: goto L02862;
    case 0x0286b: goto L0286b;
    case 0x0287d: goto L0287d;
    case 0x0288a: goto L0288a;
    case 0x028ab: goto L028ab;
    case 0x028b9: goto L028b9;
    case 0x028cb: goto L028cb;
    case 0x028d5: goto L028d5;
    case 0x028db: goto L028db;
    case 0x0290a: goto L0290a;
    case 0x0297f: goto L0297f;
    case 0x02a00: goto L02a00;
    case 0x02a25: goto L02a25;
    case 0x02a67: goto L02a67;
    case 0x02a91: goto L02a91;
    case 0x02aaa: goto L02aaa;
    case 0x02b49: goto L02b49;
    case 0x02b63: goto L02b63;
    case 0x02b7e: goto L02b7e;
    case 0x02b89: goto L02b89;
    case 0x02b9e: goto L02b9e;
    case 0x02bcf: goto L02bcf;
    case 0x02be9: goto L02be9;
    case 0x02c07: goto L02c07;
    case 0x02c11: goto L02c11;
    case 0x02c17: goto L02c17;
    case 0x02c1d: goto L02c1d;
    case 0x02c24: goto L02c24;
    case 0x02c35: goto L02c35;
    case 0x02c3e: goto L02c3e;
    case 0x02c45: goto L02c45;
    case 0x02c52: goto L02c52;
    case 0x02c5e: goto L02c5e;
    case 0x02c71: goto L02c71;
    case 0x02c75: goto L02c75;
    case 0x02c7b: goto L02c7b;
    case 0x02c80: goto L02c80;
    case 0x02c82: goto L02c82;
    case 0x02c87: goto L02c87;
    case 0x02c8c: goto L02c8c;
    case 0x02c8f: goto L02c8f;
    case 0x02c94: goto L02c94;
    case 0x02ca6: goto L02ca6;
    case 0x02cc4: goto L02cc4;
    case 0x02cd3: goto L02cd3;
    case 0x02cd5: goto L02cd5;
    case 0x02ce0: goto L02ce0;
    case 0x02ce4: goto L02ce4;
    case 0x02cea: goto L02cea;
    case 0x02cf2: goto L02cf2;
    case 0x02cf4: goto L02cf4;
    case 0x02cf9: goto L02cf9;
    case 0x02cfb: goto L02cfb;
    case 0x02cfd: goto L02cfd;
    case 0x02d14: goto L02d14;
    case 0x02d1f: goto L02d1f;
    case 0x02d20: goto L02d20;
    case 0x02d2c: goto L02d2c;
    case 0x02d35: goto L02d35;
    case 0x02d37: goto L02d37;
    case 0x02d43: goto L02d43;
    case 0x02d46: goto L02d46;
    case 0x02d5c: goto L02d5c;
    case 0x02d63: goto L02d63;
    case 0x02d70: goto L02d70;
    case 0x02d7c: goto L02d7c;
    case 0x02d88: goto L02d88;
    case 0x02d8a: goto L02d8a;
    case 0x02d8b: goto L02d8b;
    case 0x02d8d: goto L02d8d;
    case 0x02d93: goto L02d93;
    case 0x02d98: goto L02d98;
    case 0x02d9b: goto L02d9b;
    case 0x02da5: goto L02da5;
    case 0x02dd3: goto L02dd3;
    case 0x02e2f: goto L02e2f;
    case 0x02e50: goto L02e50;
    case 0x02e7d: goto L02e7d;
    case 0x02e98: goto L02e98;
    case 0x02eb7: goto L02eb7;
    case 0x02ee7: goto L02ee7;
    case 0x02ef1: goto L02ef1;
    case 0x02f10: goto L02f10;
    case 0x02f27: goto L02f27;
    case 0x02f34: goto L02f34;
    case 0x02f36: goto L02f36;
    case 0x02f3b: goto L02f3b;
    case 0x02f43: goto L02f43;
    case 0x02f45: goto L02f45;
    case 0x02f5f: goto L02f5f;
    case 0x02f61: goto L02f61;
    case 0x02f7a: goto L02f7a;
    case 0x02f7c: goto L02f7c;
    case 0x02f86: goto L02f86;
    case 0x02f8d: goto L02f8d;
    case 0x02f90: goto L02f90;
    case 0x02f92: goto L02f92;
    case 0x02f98: goto L02f98;
    case 0x02f9c: goto L02f9c;
    case 0x02fa1: goto L02fa1;
    case 0x02fa4: goto L02fa4;
    case 0x02fa6: goto L02fa6;
    case 0x02fad: goto L02fad;
    case 0x02fbd: goto L02fbd;
    case 0x02fc7: goto L02fc7;
    case 0x02fcb: goto L02fcb;
    case 0x02fce: goto L02fce;
    case 0x02fd2: goto L02fd2;
    case 0x02fda: goto L02fda;
    case 0x02ff4: goto L02ff4;
    case 0x02ff5: goto L02ff5;
    case 0x0300e: goto L0300e;
    case 0x03010: goto L03010;
    case 0x03012: goto L03012;
    case 0x03016: goto L03016;
    case 0x0302a: goto L0302a;
    case 0x0303e: goto L0303e;
    case 0x03044: goto L03044;
    case 0x03049: goto L03049;
    case 0x0304f: goto L0304f;
    case 0x03051: goto L03051;
    case 0x0305b: goto L0305b;
    case 0x03076: goto L03076;
    case 0x030bd: goto L030bd;
    case 0x030de: goto L030de;
    case 0x03100: goto L03100;
    case 0x03160: goto L03160;
    case 0x03175: goto L03175;
    case 0x031a0: goto L031a0;
    case 0x031a6: goto L031a6;
    case 0x031ae: goto L031ae;
    case 0x031d9: goto L031d9;
    case 0x031e8: goto L031e8;
    case 0x032c5: goto L032c5;
    case 0x03376: goto L03376;
    case 0x03382: goto L03382;
    case 0x0338a: goto L0338a;
    case 0x033a6: goto L033a6;
    case 0x033d4: goto L033d4;
    case 0x033e0: goto L033e0;
    case 0x033e5: goto L033e5;
    case 0x03402: goto L03402;
    case 0x03413: goto L03413;
    case 0x03452: goto L03452;
    case 0x0346d: goto L0346d;
    case 0x03486: goto L03486;
    case 0x034c0: goto L034c0;
    }
    if (jkey == KEY(PSPSEG, 0)) return;          /* retf to PSP:0000 (int 20h) */
    jkey = bb_unknown(jkey);
    goto dispatch;
}
