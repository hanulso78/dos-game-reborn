/* 0100 */
sub_0100()
{
    /* cli */
    cl = 4;
    bx = 0x1000 - (((unsigned)-29064 >> cl) + cs);
    if ((0x1000 - (((unsigned)-29064 >> cl) + cs)) & -4096) goto L_0124;
    cl = 4;
    bx = bx << cl;
    goto L_0127;
L_0124:
    bx = -16;
L_0127:
    SP = bx;
    /* sti */
    g_0000 = bx;
    g_0002 = 0x51a0;
    cl = 0;
    ch = 0;
    SP = SP - ((cx + 4) & -2);
    di = SP;
    *(char*)di = 0x63;
    ax = 0;
    si = 0x81;
    di = di + 1;
    if (cx == 0) goto L_0161;
    *(char*)di = 0x20;
    al = 0x20;
    di = di + 1;
    *(char*)di = al;
    di = di + 1;
    ASM("loop 0x159");
L_0161:
    *(char*)di = 0;
    sub_017B(SP, 0, es);
    ASM("retf ");
}

/* 0172 */
sub_0172()
{
    SP = g_0000 - 4;
    ASM("retf ");
}

/* 017B */
sub_017B(a0)
{
    /* locals 4 bytes */
L_0181:
    ax = ((uint8_t)((((uint8_t)(*(char*)a0)) + 1)->b509A)) & 8;
    if ((((uint8_t)((((uint8_t)(*(char*)a0)) + 1)->b509A)) & 8) == 0) goto L_019B;
    a0++;
    goto L_0181;
L_019B:
    si = a0;
    if (((uint8_t)(*(char*)a0)) == 0) goto L_020D;
    if (g_0004 >= 0x20) goto L_020D;
    ax = g_0004;
    g_0004++;
    ax = si;
    (ax << 1)->_06 = si;
L_01BE:
    ax = (uint8_t)(*(char*)a0);
    l0 = (uint8_t)(*(char*)a0);
    if (((uint8_t)(*(char*)a0)) == 0) goto L_01DF;
    ax = ((uint8_t)((ax + 1)->b509A)) & 8;
    if ((((uint8_t)((ax + 1)->b509A)) & 8) != 0) goto L_01DF;
    a0++;
    goto L_01BE;
L_01DF:
    ax = (uint8_t)(*(char*)a0);
    if (((uint8_t)(*(char*)a0)) == 0) goto L_020D;
    si = a0;
    a0++;
    *(char*)si = 0;
L_01F3:
    ax = ((uint8_t)((((uint8_t)(*(char*)a0)) + 1)->b509A)) & 8;
    if ((((uint8_t)((((uint8_t)(*(char*)a0)) + 1)->b509A)) & 8) == 0) goto L_019B;
    a0++;
    goto L_01F3;
L_020D:
    sub_82A6(g_0004, 6);
    r1 = sub_8C6D(0);
    return r1;
}

/* 0227 */
sub_0227(a0)
{
    /* locals 2 bytes */
    if (a0 >= 0) goto L_0237;
    a0 = -a0;
L_0237:
    return a0;
}

/* 023F */
sub_023F(a0)
{
    /* locals 6 bytes */
    l2 = 0;
L_024A:
    ax = l2;
    if (l2 >= a0) goto L_0267;
    l4 = 0;
L_0257:
    if (l4 >= 0x64) goto L_0262;
    l4++;
    goto L_0257;
L_0262:
    l2++;
    goto L_024A;
L_0267:
    return;
}

/* 026C */
sub_026C()
{
    return 0x45;
}

/* 028F */
sub_028F()
{
    return;
}

/* 02B8 */
sub_02B8()
{
    return;
}

/* 0339 */
sub_0339()
{
    CS_0337 = ds;
    /* cli */
    ax = *0x20;
    bx = 0x20->_02;
    dx = cs;
    *0x20 = 0x397;
    0x20->_02 = dx;
    /* sti */
    g_0251 = ax;
    g_0253 = bx;
    BYTE(g_003F) &= 0xf0;
    ax = 0xc;
    dx = 0x3f2;
    ASM("out dx, al");
    return;
}

/* 0374 */
sub_0374()
{
    ax = -1;
    dx = 0x40;
    ASM("out dx, al");
    al = ah;
    ASM("out dx, al");
    /* cli */
    ax = g_0251;
    bx = g_0253;
    *0x20 = g_0251;
    0x20->_02 = bx;
    /* sti */
    return ax;
}

/* 0397 */
sub_0397()
{
    /* sti */
    ax = CS_0337;
    if (g_0248 == 0) goto L_03CE;
    if (g_0248 == 1) goto L_03BE;
    dx = 0x61;
    ASM("in al, dx");
    al = al ^ 2;
    ASM("out dx, al");
    goto L_03CE;
L_03BE:
    cx = g_024F;
    dx = 0x61;
    ASM("in al, dx");
    al = al | 2;
    ASM("out dx, al");
    ASM("loop 0x3c9");
    al = al & 0xfd;
    ASM("out dx, al");
L_03CE:
    ax = g_024A;
    g_024C += g_024A;
    if (?jae(g_024C)) goto L_03EA;
    BYTE(g_024E)++;
    sub_7227();
L_03EA:
    al = 0x20;
    ASM("out 0x20, al");
    ASM("iret ");
}

/* 03F4 */
sub_03F4()
{
    r1 = sub_03FC();
    return r1;
}

/* 03FC */
sub_03FC()
{
    sub_0418();
    if (?jne) goto L_040E;
    sub_0429();
    sub_0456();
    return -1;
L_040E:
    sub_0456();
    return 0;
}

/* 0418 */
sub_0418()
{
    BYTE(g_0000) = 0x55;
    return -18347;
}

/* 0429 */
sub_0429()
{
    sub_048A();
    ax = 4;
    ASM("int 0x10");
    ah = 0xb;
    ASM("int 0x10");
    al = 0x20;
    dx = 0x3d9;
    ASM("out dx, al");
    BYTE(g_03B5) = al;
    al = 0;
    r1 = sub_04B9();
    ax = r1;
    (*(di + BPOFF(0)))--;
    return ax;
}

/* 0456 */
sub_0456()
{
    ax = 0x40;
    al = BYTE(ES:0x10);
    al = al & 0x30;
    if (al == 0x30) goto L_0468;
    return;
L_0468:
    ah = 1;
    ASM("int 0x10");
    al = *(char*)si;
    if (al == 0x24) goto L_0481;
    ah = 0xe;
    ASM("int 0x10");
    si = si + 1;
    goto L_0468;
L_0481:
    return;
}

/* 0482 */
sub_0482()
{
    r1 = sub_048A();
    return r1;
}

/* 048A */
sub_048A()
{
    r1 = sub_050B();
    ax = r1;
    al = 2;
    dx = 0x3d8;
    ASM("out dx, al");
    return r1;
}

/* 0498 */
sub_0498()
{
    r1 = sub_04A0();
    return r1;
}

/* 04A0 */
sub_04A0()
{
    r1 = sub_050B();
    ax = r1;
    al = 0xa;
    dx = 0x3d8;
    ASM("out dx, al");
    return r1;
}

/* 04AE */
sub_04AE(a0)
{
    al = LOB(a0);
    r1 = sub_04B9();
    return r1;
}

/* 04B9 */
sub_04B9()
{
    al = al & 3;
    cl = 2;
    dl = al;
    al = al << cl;
    dl = dl | al;
    al = al << cl;
    dl = dl | al;
    al = al << cl;
    dl = dl | al;
    dh = dl;
    sub_048A();
    *0 = dx;
    cx = 0x2000;
    ASM("loop 0x4dc");
    r1 = sub_04A0();
    return r1;
}

/* 04E7 */
sub_04E7(a0)
{
    bl = LOB(a0);
    r1 = sub_04F2();
    return r1;
}

/* 04F2 */
sub_04F2()
{
    bl = bl & 1;
    cl = 5;
    bl = bl << cl;
    al = BYTE(g_03B5);
    al = al & 0xdf;
    al = al | bl;
    BYTE(g_03B5) = al;
    r1 = sub_050B();
    ax = r1;
    dx = 0x3d9;
    ASM("out dx, al");
    return;
}

/* 050B */
sub_050B()
{
    if ((BYTE(g_03B3)) != 0) goto L_0513;
    return;
L_0513:
    dx = 0x3da;
L_0518:
    ASM("in al, dx");
    if (!(al & 8)) goto L_0518;
    return ax;
}

/* 0520 */
sub_0520(a0)
{
    bl = LOB(a0);
    r1 = sub_052B();
    return r1;
}

/* 052B */
sub_052B()
{
    bl = bl & 0xf;
    al = BYTE(g_03B5);
    al = al & 0xf0;
    al = al | bl;
    BYTE(g_03B5) = al;
    r1 = sub_050B();
    ax = r1;
    dx = 0x3d9;
    ASM("out dx, al");
    return;
}

/* 0540 */
sub_0540(a0)
{
    al = LOB(a0);
    BYTE(g_03B3) = al;
    return ax;
}

/* 054B */
sub_054B(a0)
{
    bl = LOB(a0);
    r1 = sub_0556();
    return r1;
}

/* 0556 */
sub_0556()
{
    if (bl == 0) goto L_056A;
    al = BYTE(g_03B5);
    al = al | 0x10;
    BYTE(g_03B5) = al;
    r1 = sub_050B();
    ax = r1;
    dx = 0x3d9;
    ASM("out dx, al");
    return;
L_056A:
    al = BYTE(g_03B5);
    al = al & 0xef;
    BYTE(g_03B5) = al;
    r2 = sub_050B();
    ax = r2;
    dx = 0x3d9;
    ASM("out dx, al");
    return;
}

/* 057A */
sub_057A(a0, a1, a2)
{
    al = LOB(a2);
    al = al & 3;
    BYTE(g_03B6) = al;
    BYTE(g_03B4) = 0;
    r1 = sub_05B0();
    return r1;
}

/* 0595 */
sub_0595(a0, a1, a2)
{
    al = LOB(a2);
    al = al & 3;
    BYTE(g_03B6) = al;
    BYTE(g_03B4) = 0xff;
    r1 = sub_05B0();
    return r1;
}

/* 05B0 */
sub_05B0()
{
    sub_05C3();
    if (?jb) goto L_05B9;
    return 0;
L_05B9:
    sub_05CF();
    sub_05EB();
    return -1;
}

/* 05C3 */
sub_05C3()
{
    if ((unsigned)bx < (unsigned)0x140) goto L_05CA;
    return;
L_05CA:
    return;
}

/* 05CF */
sub_05CF()
{
    cl = cl & 0xfe;
    al = 0x28;
    ax = (LO(ax)) * cl;
    if (!(cl & 1)) goto L_05E0;
    ax = ax + 0x2000;
L_05E0:
    return ax + ((unsigned)((unsigned)bx >> 1) >> 1);
}

/* 05EB */
sub_05EB()
{
    bl = bl & 3;
    bl = bl ^ 3;
    bl = bl << 1;
    cl = bl;
    dl = BYTE(g_03B6);
    dl = dl << cl;
    dh = 3;
    dh = dh << cl;
    if ((BYTE(g_03B4)) != 0) goto L_061C;
    ax = -18432;
    al = *(char*)di;
    dh = ~dh;
    al = al & dh;
    al = al | dl;
    *(char*)di = al;
    return ax;
L_061C:
    *(char*)di ^= dl;
    return -18432;
}

/* 0628 */
sub_0628(a0, a1, a2, a3, a4)
{
    g_03B7 = a0;
    g_03B9 = a1;
    g_03BB = a2;
    g_03BD = a3;
    ax = a4;
    al = (LO(a4)) & 3;
    BYTE(g_03B6) = al;
    BYTE(g_03B4) = 0;
    r1 = sub_0682();
    return r1;
}

/* 0655 */
sub_0655(a0, a1, a2, a3, a4)
{
    g_03B7 = a0;
    g_03B9 = a1;
    g_03BB = a2;
    g_03BD = a3;
    ax = a4;
    al = (LO(a4)) & 3;
    BYTE(g_03B6) = al;
    BYTE(g_03B4) = 0xff;
    r1 = sub_0682();
    return r1;
}

/* 0682 */
sub_0682()
{
    g_03BF = g_03BB - g_03B7;
    g_03C1 = g_03BD - g_03B9;
    g_03C9 = 0;
    g_03CB = 1;
    g_03C5 = 1;
    g_03C7 = 0;
    if (g_03BF >= 0) goto L_06BF;
    g_03C5 = -1;
    g_03BF = -g_03BF;
L_06BF:
    if (g_03C1 >= 0) goto L_06D0;
    g_03CB = -1;
    g_03C1 = -g_03C1;
L_06D0:
    if (g_03BF >= g_03C1) goto L_0701;
    g_03BF = g_03C1;
    g_03C1 = g_03BF;
    g_03C9 = g_03C5;
    g_03C5 = 0;
    g_03C7 = g_03CB;
    g_03CB = 0;
L_0701:
    g_03C3 = (unsigned)g_03BF >> 1;
    g_03CD = 1;
    bx = g_03B7;
    cx = g_03B9;
    sub_05B0();
L_071A:
    ax = g_03BF;
    if (g_03CD <= g_03BF) goto L_0724;
    return;
L_0724:
    bx = bx + g_03C5;
    cx = cx + g_03C7;
    g_03C3 += g_03C1;
    g_03CD++;
    if (g_03C3 <= g_03BF) goto L_074F;
    g_03C3 -= g_03BF;
L_074F:
    sub_05B0();
    goto L_071A;
}

/* 0754 */
sub_0754(a0, a1, a2, a3, a4, a5, a6, a7)
{
    bx = (a0 & 0xf) << 1;
    ax = a1;
    bx->_55F = a1;
    bx->_433 = ax;
    ax = a2;
    bx->_57F = a2;
    bx->_455 = ax;
    bx->_477 = a3;
    ax = a4;
    bx->_5A3 = a4;
    bx->_4DB = ax;
    ax = a5;
    bx->_5C3 = a5;
    bx->_4FD = ax;
    ax = a6;
    bx->_5E3 = a6;
    bx->_51F = ax;
    ax = a7;
    bx->_603 = a7;
    bx->_53F = ax;
    bx->_413 = 0;
    return ax;
}

/* 07B1 */
sub_07B1(a0, a1, a2)
{
    bx = (a0 & 0xf) << 1;
    bx->_497 = a1 & -4;
    bx->_4B9 = a2;
    ax = a2;
    r1 = sub_0935();
    return r1;
}

/* 07D3 */
sub_07D3(a0)
{
    r1 = sub_0984();
    return r1;
}

/* 07E4 */
sub_07E4(a0, a1, a2)
{
    g_059F = a1 & -4;
    g_05A1 = a2;
    ax = a2;
    r1 = sub_0997();
    return r1;
}

/* 0804 */
sub_0804(a0, a1, a2, a3, a4, a5, a6)
{
    bx = (a0 & 0xf) << 1;
    bx->_55F = a1;
    bx->_57F = a2;
    bx->_5A3 = a3;
    bx->_5C3 = a4;
    bx->_5E3 = a5;
    ax = a6;
    bx->_603 = a6;
    return ax;
}

/* 083C */
sub_083C(a0)
{
    ax = a0;
    if (a0 != 0) goto L_084A;
    ax = 0x627;
L_084A:
    g_0625 = ax;
    return;
}

/* 084F */
sub_084F(a0, a1, a2, a3)
{
    0x20->_497 = a0;
    0x20->_4B9 = a1;
    0x20->_4DB = a2;
    0x20->_4FD = a3;
    ax = a3;
    r1 = sub_0A32();
    return r1;
}

/* 0876 */
sub_0876()
{
    sub_0CBA();
    r1 = sub_0D13();
    return r1;
}

/* 0881 */
sub_0881(a0, a1, a2, a3)
{
    0x20->_497 = a0;
    0x20->_4B9 = a1;
    0x20->_4DB = ((unsigned)((unsigned)a2 >> 1) >> 1) + 1;
    0x20->_4FD = a3;
    ax = a3;
    r1 = sub_0A3C();
    return r1;
}

/* 08AD */
sub_08AD(a0, a1, a2, a3, a4, a5)
{
    0x20->_497 = a0 & -4;
    0x20->_4B9 = a1;
    0x20->_433 = a2;
    0x20->_455 = a3;
    0x20->_4DB = a4;
    0x20->_4FD = a5;
    ax = a5;
    r1 = sub_0CF3();
    return r1;
}

/* 08E5 */
sub_08E5(a0, a1, a2, a3)
{
    0x20->_497 = a0 & -4;
    ax = a1;
    0x20->_4B9 = a1;
    ah = 0;
    al = *(char*)a2;
    si = a2;
    0x20->_4DB = ax;
    al = si->b01;
    0x20->_4FD = ax;
    0x20->_433 = si + 2;
    dl = LOB(a3);
    dl = dl & 3;
    al = 0;
    cl = 2;
    al = al | dl;
    dl = dl << cl;
    al = al | dl;
    dl = dl << cl;
    al = al | dl;
    dl = dl << cl;
    al = al | dl;
    BYTE(g_0623) = al;
    r1 = sub_0C1E();
    return r1;
}

/* 0935 */
sub_0935()
{
    bx->_433 = bx->_55F;
    bx->_455 = bx->_57F;
    bx->_4DB = bx->_5A3;
    bx->_4FD = bx->_5C3;
    bx->_51F = bx->_5E3;
    bx->_53F = bx->_603;
    sub_0A65();
    sub_0A90();
    sub_0D30();
    sub_0CD2();
    bx->_413 = -1;
    bx->_3CF = -1;
    sub_0D13();
    r1 = sub_0D48();
    return r1;
}

/* 0984 */
sub_0984()
{
    sub_0BFF();
    bx->_413 = 0;
    sub_0A65();
    sub_0A90();
    r1 = sub_0D13();
    return r1;
}

/* 0997 */
sub_0997()
{
    sub_0A65();
    sub_0A90();
    bx->_497 = g_059F;
    bx->_4B9 = g_05A1;
    bx->_4DB = bx->_5A3;
    bx->_4FD = bx->_5C3;
    sub_0A7C();
    sub_0A90();
    bx->_4FD = bx->_4FD;
    bx->_4DB = bx->_4DB;
    bx->_4B9 = bx->_4B9;
    bx->_497 = bx->_497;
    bx->_3CF = -1;
    sub_0D30();
    bx->_497 = g_059F;
    bx->_4B9 = g_05A1;
    bx->_433 = bx->_55F;
    bx->_455 = bx->_57F;
    bx->_4DB = bx->_5A3;
    bx->_4FD = bx->_5C3;
    bx->_51F = bx->_5E3;
    bx->_53F = bx->_603;
    sub_0CD2();
    sub_0D13();
    r1 = sub_0D48();
    return r1;
}

/* 0A32 */
sub_0A32()
{
    sub_0A65();
    sub_0A90();
    r1 = sub_0D30();
    return r1;
}

/* 0A3C */
sub_0A3C()
{
    sub_0A65();
    sub_0A90();
    bx = 0;
    dx = 0;
    ax = 0;
L_0A4B:
    if (bx->_3CF != -1) goto L_0A5B;
    cl = dl;
    ax = ax | (1 << cl);
L_0A5B:
    bx = bx + 2;
    dx = dx + 1;
    if ((dx + 1) != 0x10) goto L_0A4B;
    return;
}

/* 0A65 */
sub_0A65()
{
    r1 = sub_0A7C();
    ax = r1;
    0->_3CF = 0;
    cx = 0x11;
    ASM("loop 0xa6f");
    return;
}

/* 0A7C */
sub_0A7C()
{
    0->_3F1 = 0;
    cx = 0x11;
    ASM("loop 0xa83");
    return;
}

/* 0A90 */
sub_0A90()
{
    if (bx->_3F1 == -1) goto L_0B02;
    bx->_3F1 = -1;
    si = bx;
    bx = 0;
L_0AA4:
    if (bx->_413 != -1) goto L_0AFA;
    if (si == bx) goto L_0AFA;
    sub_0B05();
    if (?jae) goto L_0ABD;
    bx->_3CF = -1;
    sub_0A90();
L_0ABD:
    bx->_497 += 0x140;
    bx->_4B9 -= 2;
    sub_0B05();
    if (?jae) goto L_0AD6;
    bx->_3CF = -1;
    sub_0A90();
L_0AD6:
    bx->_497 -= 0x280;
    bx->_4B9 += 4;
    r1 = sub_0B05();
    ax = r1;
    if (?jae) goto L_0AEF;
    bx->_3CF = -1;
    r2 = sub_0A90();
    ax = r2;
L_0AEF:
    bx->_497 += 0x140;
    bx->_4B9 -= 2;
L_0AFA:
    bx = bx + 2;
    if ((bx + 2) != 0x20) goto L_0AA4;
L_0B02:
    return;
}

/* 0B05 */
sub_0B05()
{
    if (bx->_497 < si->_497) goto L_0B25;
    ax = ((si->_4DB << 2) + si->_497) - 1;
    if (bx->_497 <= (((si->_4DB << 2) + si->_497) - 1)) goto L_0B3B;
    goto L_0B69;
L_0B25:
    ax = ((bx->_4DB << 2) + bx->_497) - 1;
    if ((((bx->_4DB << 2) + bx->_497) - 1) >= si->_497) goto L_0B3B;
    goto L_0B69;
L_0B3B:
    if (bx->_4B9 < si->_4B9) goto L_0B57;
    ax = (si->_4FD + si->_4B9) - 1;
    if (bx->_4B9 <= ((si->_4FD + si->_4B9) - 1)) goto L_0B6C;
    goto L_0B69;
L_0B57:
    ax = (bx->_4FD + bx->_4B9) - 1;
    if (((bx->_4FD + bx->_4B9) - 1) >= si->_4B9) goto L_0B6C;
    goto L_0B69;
L_0B69:
    return;
L_0B6C:
    ASM("stc ");
    return;
}

/* 0B6E */
sub_0B6E()
{
    if (bx->_497 < si->_497) goto L_0B98;
    ax = (((si->_4DB << 2) + si->_497) - si->_51F) - 1;
    if ((bx->_497 + bx->_51F) <= ((((si->_4DB << 2) + si->_497) - si->_51F) - 1)) goto L_0BB8;
    goto L_0BFA;
L_0B98:
    ax = (((bx->_4DB << 2) + bx->_497) - bx->_51F) - 1;
    if (((((bx->_4DB << 2) + bx->_497) - bx->_51F) - 1) >= (si->_497 + si->_51F)) goto L_0BB8;
    goto L_0BFA;
L_0BB8:
    if (bx->_4B9 < si->_4B9) goto L_0BDE;
    ax = ((si->_4FD + si->_4B9) - si->_53F) - 1;
    if ((bx->_4B9 + bx->_53F) <= (((si->_4FD + si->_4B9) - si->_53F) - 1)) goto L_0BFD;
    goto L_0BFA;
L_0BDE:
    ax = ((bx->_4FD + bx->_4B9) - bx->_53F) - 1;
    if ((((bx->_4FD + bx->_4B9) - bx->_53F) - 1) >= (si->_4B9 + si->_53F)) goto L_0BFD;
    goto L_0BFA;
L_0BFA:
    return;
L_0BFD:
    ASM("stc ");
    return;
}

/* 0BFF */
sub_0BFF()
{
    sub_0C3D();
    sub_0C62();
    r1 = sub_0C9E();
    ax = r1;
    ASM("loop 0xc12");
    return;
}

/* 0C1E */
sub_0C1E()
{
    sub_0C3D();
    sub_0C8A();
    r1 = sub_0C9E();
    ax = r1;
    ASM("loop 0xc31");
    return;
}

/* 0C3D */
sub_0C3D()
{
    cx = bx->_4B9;
    ax = bx->_497;
    r1 = sub_05CF();
    ax = r1;
    if (!(cx & 1)) goto L_0C5A;
    BYTE(g_0624) = 0;
    return;
L_0C5A:
    BYTE(g_0624) = 0xff;
    return;
}

/* 0C62 */
sub_0C62()
{
    cx = ss:WORD[bx + 0x4db];
    ASM("rep movsb byte ptr es:[di], byte ptr [si]");
    return;
}

/* 0C6D */
sub_0C6D()
{
    al = *(si + BPOFF(0));
    al = al & (es:BYTE[di]);
    al = al | (*(si + BPOFF(0)));
    cx = bx->_4DB;
    es:BYTE[di] = al;
    ASM("loop 0xc72");
    return;
}

/* 0C8A */
sub_0C8A()
{
    al = *(char*)si;
    al = al & (BYTE(g_0623));
    cx = bx->_4DB;
    es:BYTE[di] = al;
    ASM("loop 0xc8f");
    return;
}

/* 0C9E */
sub_0C9E()
{
    di = di - (ss:WORD[bx + 0x4db]);
    BYTE(g_0624) = ~(BYTE(g_0624));
    if ((BYTE(g_0624)) == 0xff) goto L_0CB5;
    return;
L_0CB5:
    return;
}

/* 0CBA */
sub_0CBA()
{
    bx = 0;
L_0CBE:
    if (bx->_3CF != -1) goto L_0CC8;
    r1 = sub_0CD2();
    ax = r1;
L_0CC8:
    bx = bx + 2;
    if ((bx + 2) != 0x20) goto L_0CBE;
    return;
}

/* 0CD2 */
sub_0CD2()
{
    sub_0C3D();
    si = di;
    di = bx->_477;
    sub_0C62();
    di = si;
    si = di;
    r1 = sub_0C9E();
    ax = r1;
    ASM("loop 0xce5");
    return;
}

/* 0CF3 */
sub_0CF3()
{
    sub_0C3D();
    sub_0C6D();
    r1 = sub_0C9E();
    ax = r1;
    ASM("loop 0xd06");
    return;
}

/* 0D13 */
sub_0D13()
{
    cx = 0x10;
    si = g_0625;
    if (((*g_0625 << 1)->_3CF) != -1) goto L_0D29;
    r1 = sub_0CF3();
    ax = r1;
L_0D29:
    ASM("loop 0xd1b");
    return;
}

/* 0D30 */
sub_0D30()
{
    cx = 0x10;
    bx = 0;
    if (0->_3CF != -1) goto L_0D41;
    r1 = sub_0BFF();
    ax = r1;
L_0D41:
    ASM("loop 0xd37");
    return;
}

/* 0D48 */
sub_0D48()
{
    si = bx;
    dx = 0;
    bx = 0;
    ax = 0;
L_0D53:
    if (bx->_413 != -1) goto L_0DAF;
    if (si == bx) goto L_0DAF;
    sub_0B6E();
    if (?jae) goto L_0D6E;
    cl = dl;
    ax = ax | (1 << cl);
L_0D6E:
    bx->_497 += 0x140;
    bx->_4B9 -= 2;
    sub_0B6E();
    if (?jae) goto L_0D89;
    cl = dl;
    ax = ax | (1 << cl);
L_0D89:
    bx->_497 -= 0x280;
    bx->_4B9 += 4;
    sub_0B6E();
    if (?jae) goto L_0DA4;
    cl = dl;
    ax = ax | (1 << cl);
L_0DA4:
    bx->_497 += 0x140;
    bx->_4B9 -= 2;
L_0DAF:
    bx = bx + 2;
    dx = dx + 1;
    if ((dx + 1) != 0x10) goto L_0D53;
    return;
}

/* 0DBB */
sub_0DBB()
{
    g_066F = 0;
    g_0671 = 0;
    dx = 0x201;
    ASM("in al, dx");
    if (al & 0x10) goto L_0DD8;
    g_066F = -1;
L_0DD8:
    if (al & 0x20) goto L_0DE2;
    g_0671 = -1;
L_0DE2:
    ah = 0;
    bx = 0;
    cx = 0;
    ASM("out dx, al");
L_0DEB:
    ASM("in al, dx");
    al = al RCR 1;
    bl = bl +CARRY+ ah;
    al = al RCR 1;
    cl = cl +CARRY+ ah;
    al = al RCR 1;
    ch = ch + 1;
    if ((ch + 1) != 0) goto L_0DEB;
    ch = 0;
    g_066B = bx;
    g_066D = cx;
    return;
}

/* 0E06 */
sub_0E06()
{
    CS_0DB9 = ds;
    /* cli */
    ax = *0x24;
    bx = 0x24->_02;
    dx = cs;
    *0x24 = 0xe48;
    0x24->_02 = dx;
    /* sti */
    g_0647 = ax;
    g_0649 = bx;
    return ax;
}

/* 0E2F */
sub_0E2F()
{
    /* cli */
    ax = g_0647;
    bx = g_0649;
    *0x24 = g_0647;
    0x24->_02 = bx;
    /* sti */
    return ax;
}

/* 0E48 */
sub_0E48()
{
    /* sti */
    ax = CS_0DB9;
    ASM("in al, 0x60");
    ASM("in al, 0x61");
    ah = al;
    al = al | 0x80;
    ASM("out 0x61, al");
    ASM("out 0x61, al");
    BYTE(g_0658) = al;
    r1 = sub_0E74();
    /* cli */
    ax = r1;
    al = 0x20;
    ASM("out 0x20, al");
    ASM("iret ");
}

/* 0E74 */
sub_0E74()
{
    al = BYTE(g_0658);
    si = 0x676;
    ASM("int 0x65");
    if (al == (*(char*)si)) goto L_0E87;
    ASM("loop 0xe7d");
    return;
L_0E87:
    si = si + 1;
    switch (si) {   /* si = (value - 0) * 2 */
    }
    }
}

/* 0E8A */
sub_0E8A()
{
    BYTE(g_064B) = 0xff;
    g_0659 = 4;
    g_065B = 4;
    g_065D = 1;
    g_065F = 1;
    r1 = sub_1128();
    return r1;
}

/* 0EAB */
sub_0EAB()
{
    BYTE(g_064B) = 0;
    if (g_0659 != 4) goto L_0EBA;
    r1 = sub_1061();
    ax = r1;
L_0EBA:
    if (g_065D == 1) goto L_0EC2;
    return;
L_0EC2:
    if ((BYTE(g_064C)) != 0xff) goto L_0ED0;
    g_065D = 2;
    return;
L_0ED0:
    g_065D = 0;
    return;
}

/* 0ED7 */
sub_0ED7()
{
    BYTE(g_064C) = 0xff;
    g_0659 = 0;
    g_065B = 0;
    g_065D = 2;
    g_065F = 2;
    r1 = sub_1128();
    return r1;
}

/* 0EF8 */
sub_0EF8()
{
    BYTE(g_064C) = 0;
    if (g_0659 != 0) goto L_0F07;
    r1 = sub_1061();
    ax = r1;
L_0F07:
    if (g_065D == 2) goto L_0F0F;
    return;
L_0F0F:
    if ((BYTE(g_064B)) != 0xff) goto L_0F1D;
    g_065D = 1;
    return;
L_0F1D:
    g_065D = 0;
    return;
}

/* 0F24 */
sub_0F24()
{
    BYTE(g_064D) = 0xff;
    g_0659 = 2;
    g_065B = 2;
    return;
}

/* 0F36 */
sub_0F36()
{
    BYTE(g_064D) = 0;
    if (g_0659 != 2) goto L_0F45;
    r1 = sub_1061();
    ax = r1;
L_0F45:
    return;
}

/* 0F46 */
sub_0F46()
{
    BYTE(g_064E) = 0xff;
    g_0659 = 6;
    g_065B = 6;
    return;
}

/* 0F58 */
sub_0F58()
{
    BYTE(g_064E) = 0;
    if (g_0659 != 6) goto L_0F67;
    r1 = sub_1061();
    ax = r1;
L_0F67:
    return;
}

/* 0FF0 */
sub_0FF0()
{
    g_0663 = -1;
    g_0661 = -1;
    return;
}

/* 0FFD */
sub_0FFD()
{
    g_0661 = 0;
    return;
}

/* 1004 */
sub_1004()
{
    BYTE(g_0653) = 0xff;
    return;
}

/* 100A */
sub_100A()
{
    BYTE(g_0653) = 0;
    return;
}

/* 1010 */
sub_1010()
{
    BYTE(g_0654) = 0xff;
    return;
}

/* 1016 */
sub_1016()
{
    BYTE(g_0654) = 0;
    return;
}

/* 101C */
sub_101C()
{
    BYTE(g_0655) = 0xff;
    goto L_1100;
}

/* 1024 */
sub_1024()
{
    BYTE(g_0655) = 0;
    return;
}

/* 102A */
sub_102A()
{
    if ((BYTE(g_0657)) == 0xff) goto L_1032;
    return;
L_1032:
    g_0669 = ~g_0669;
    BYTE(g_0657) = 0;
    return;
}

/* 103C */
sub_103C()
{
    BYTE(g_0657) = 0xff;
    return;
}

/* 1042 */
sub_1042()
{
    if ((BYTE(g_0656)) == 0xff) goto L_104A;
    return;
L_104A:
    g_0667 = ~g_0667;
    BYTE(g_0656) = 0;
    return;
}

/* 1054 */
sub_1054()
{
    BYTE(g_0656) = 0xff;
    return;
}

/* 105A */
sub_105A()
{
    g_0665 = -1;
    return;
}

/* 1061 */
sub_1061()
{
    g_0659 = -1;
    if ((BYTE(g_064D)) == 0) goto L_107A;
    g_0659 = 2;
    g_065B = 2;
L_107A:
    if ((BYTE(g_064E)) == 0) goto L_108D;
    g_0659 = 6;
    g_065B = 6;
L_108D:
    if ((BYTE(g_064B)) == 0) goto L_10A0;
    g_0659 = 4;
    g_065B = 4;
L_10A0:
    if ((BYTE(g_064C)) == 0) goto L_10B3;
    g_0659 = 0;
    g_065B = 0;
L_10B3:
    if ((BYTE(g_064F)) == 0) goto L_10C6;
    g_0659 = 1;
    g_065B = 1;
L_10C6:
    if ((BYTE(g_0650)) == 0) goto L_10D9;
    g_0659 = 3;
    g_065B = 3;
L_10D9:
    if ((BYTE(g_0651)) == 0) goto L_10EC;
    g_0659 = 7;
    g_065B = 7;
L_10EC:
    if ((BYTE(g_0652)) == 0) goto L_10FF;
    g_0659 = 5;
    g_065B = 5;
L_10FF:
    return;
    if ((BYTE(g_0653)) == 0xff) goto L_1108;
    return;
L_1108:
    if ((BYTE(g_0654)) == 0xff) goto L_1110;
    return;
L_1110:
    if ((BYTE(g_0655)) == 0xff) goto L_1118;
    return;
L_1118:
    g_0072 = 0x1234;
    if (?ljmp) goto L_F000;
}

/* 1128 */
sub_1128()
{
    if ((BYTE(g_0653)) == 0xff) goto L_1130;
    return;
L_1130:
    if ((BYTE(g_064B)) != 0xff) goto L_1155;
    BYTE(g_0673)++;
    if ((BYTE(g_0673)) != 0x2f) goto L_1147;
    BYTE(g_0673) = 0x2e;
L_1147:
    al = 2;
    dx = 0x3d4;
    ASM("out dx, al");
    al = BYTE(g_0673);
    dx = dx + 1;
    ASM("out dx, al");
    return;
L_1155:
    if ((BYTE(g_064C)) != 0xff) goto L_117A;
    BYTE(g_0673)--;
    if ((BYTE(g_0673)) != 0x29) goto L_116C;
    BYTE(g_0673) = 0x2a;
L_116C:
    al = 2;
    dx = 0x3d4;
    ASM("out dx, al");
    al = BYTE(g_0673);
    dx = dx + 1;
    ASM("out dx, al");
    return;
L_117A:
    return;
}

/* 117B */
sub_117B(a0)
{
    return (uint8_t)(*(char*)a0);
}

/* 118F */
sub_118F(a0, a1)
{
    *(char*)a0 = LO(a1);
    return;
}

/* 11A4 */
sub_11A4(a0, a1, a2, a3)
{
    /* locals 4 bytes */
    l2 = 0;
L_11AF:
    ax = a0;
    if ((*(char*)(l2 + a0)) == 0) goto L_11DF;
    bx = l2;
    l2++;
    sub_11E4((uint8_t)(*(char*)(ax + bx)), a1, a2, a3);
    a1 += 0xc;
    goto L_11AF;
L_11DF:
    return;
}

/* 11E4 */
sub_11E4(a0, a1, a2, a3)
{
    ax = a0;
    goto L_15A3;
L_11ED:
    r1 = sub_08E5(a1, a2, 0x6b6, a3);
    ax = r1;
    goto L_15B8;
L_1202:
    r2 = sub_08E5(a1, a2, 0x6dd, a3);
    ax = r2;
    goto L_15B8;
L_1217:
    r3 = sub_08E5(a1, a2, 0x704, a3);
    ax = r3;
    goto L_15B8;
L_122C:
    r4 = sub_08E5(a1, a2, 0x72b, a3);
    ax = r4;
    goto L_15B8;
L_1241:
    r5 = sub_08E5(a1, a2, 0x752, a3);
    ax = r5;
    goto L_15B8;
L_1256:
    r6 = sub_08E5(a1, a2, 0x779, a3);
    ax = r6;
    goto L_15B8;
L_126B:
    r7 = sub_08E5(a1, a2, 0x7a0, a3);
    ax = r7;
    goto L_15B8;
L_1280:
    r8 = sub_08E5(a1, a2, 0x7c7, a3);
    ax = r8;
    goto L_15B8;
L_1295:
    r9 = sub_08E5(a1, a2, 0x7ee, a3);
    ax = r9;
    goto L_15B8;
L_12AA:
    r10 = sub_08E5(a1, a2, 0x815, a3);
    ax = r10;
    goto L_15B8;
L_12BF:
    r11 = sub_08E5(a1, a2, 0x83c, a3);
    ax = r11;
    goto L_15B8;
L_12D4:
    r12 = sub_08E5(a1, a2, 0x863, a3);
    ax = r12;
    goto L_15B8;
L_12E9:
    r13 = sub_08E5(a1, a2, 0x88a, a3);
    ax = r13;
    goto L_15B8;
L_12FE:
    r14 = sub_08E5(a1, a2, 0x8b1, a3);
    ax = r14;
    goto L_15B8;
L_1313:
    r15 = sub_08E5(a1, a2, 0x8d8, a3);
    ax = r15;
    goto L_15B8;
L_1328:
    r16 = sub_08E5(a1, a2, 0x8ff, a3);
    ax = r16;
    goto L_15B8;
L_133D:
    r17 = sub_08E5(a1, a2, 0x926, a3);
    ax = r17;
    goto L_15B8;
L_1352:
    r18 = sub_08E5(a1, a2, 0x94d, a3);
    ax = r18;
    goto L_15B8;
L_1367:
    r19 = sub_08E5(a1, a2, 0x974, a3);
    ax = r19;
    goto L_15B8;
L_137C:
    r20 = sub_08E5(a1, a2, 0x99b, a3);
    ax = r20;
    goto L_15B8;
L_1391:
    r21 = sub_08E5(a1, a2, 0x9c2, a3);
    ax = r21;
    goto L_15B8;
L_13A6:
    r22 = sub_08E5(a1, a2, 0x9e9, a3);
    ax = r22;
    goto L_15B8;
L_13BB:
    r23 = sub_08E5(a1, a2, 0xa10, a3);
    ax = r23;
    goto L_15B8;
L_13D0:
    r24 = sub_08E5(a1, a2, 0xa37, a3);
    ax = r24;
    goto L_15B8;
L_13E5:
    r25 = sub_08E5(a1, a2, 0xa5e, a3);
    ax = r25;
    goto L_15B8;
L_13FA:
    r26 = sub_08E5(a1, a2, 0xa85, a3);
    ax = r26;
    goto L_15B8;
L_140F:
    r27 = sub_08E5(a1, a2, 0xaac, a3);
    ax = r27;
    goto L_15B8;
L_1424:
    r28 = sub_08E5(a1, a2, 0xad3, a3);
    ax = r28;
    goto L_15B8;
L_1439:
    r29 = sub_08E5(a1, a2, 0xafa, a3);
    ax = r29;
    goto L_15B8;
L_144E:
    r30 = sub_08E5(a1, a2, 0xb21, a3);
    ax = r30;
    goto L_15B8;
L_1463:
    r31 = sub_08E5(a1, a2, 0xb48, a3);
    ax = r31;
    goto L_15B8;
L_1478:
    r32 = sub_08E5(a1, a2, 0xb6f, a3);
    ax = r32;
    goto L_15B8;
L_148D:
    r33 = sub_08E5(a1, a2, 0xb96, a3);
    ax = r33;
    goto L_15B8;
L_14A2:
    r34 = sub_08E5(a1, a2, 0xbbd, a3);
    ax = r34;
    goto L_15B8;
L_14B7:
    r35 = sub_08E5(a1, a2, 0xbe4, a3);
    ax = r35;
    goto L_15B8;
L_14CC:
    r36 = sub_08E5(a1, a2, 0xc0b, a3);
    ax = r36;
    goto L_15B8;
L_14E1:
    r37 = sub_08E5(a1, a2, 0xc32, a3);
    ax = r37;
    goto L_15B8;
L_14F6:
    r38 = sub_08E5(a1, a2, 0xc59, a3);
    ax = r38;
    goto L_15B8;
L_150B:
    r39 = sub_08E5(a1, a2, 0xc80, a3);
    ax = r39;
    goto L_15B8;
L_15A3:
    si = ax - 0x20;
    if (?jb(ax - 0x20)) goto L_15B6;
    if ((unsigned)si >= (unsigned)0x40) goto L_15B6;
    si = si << 1;
    switch (si) {   /* si = (value - 32) * 2 */
    case 32: goto L_150B;
    case 33: goto L_15B6;
    case 34: goto L_15B6;
    case 35: goto L_15B6;
    case 36: goto L_15B6;
    case 37: goto L_15B6;
    case 38: goto L_15B6;
    case 39: goto L_15B6;
    case 40: goto L_15B6;
    case 41: goto L_15B6;
    case 42: goto L_15B6;
    case 43: goto L_15B6;
    case 44: goto L_15B6;
    case 45: goto L_15B6;
    case 46: goto L_14E1;
    case 47: goto L_15B6;
    case 48: goto L_140F;
    case 49: goto L_1424;
    case 50: goto L_1439;
    case 51: goto L_144E;
    case 52: goto L_1463;
    case 53: goto L_1478;
    case 54: goto L_148D;
    case 55: goto L_14A2;
    case 56: goto L_14B7;
    case 57: goto L_14CC;
    case 58: goto L_15B6;
    case 59: goto L_15B6;
    case 60: goto L_15B6;
    case 61: goto L_15B6;
    case 62: goto L_15B6;
    case 63: goto L_15B6;
    case 64: goto L_15B6;
    case 65: goto L_11ED;
    case 66: goto L_1202;
    case 67: goto L_1217;
    case 68: goto L_122C;
    case 69: goto L_1241;
    case 70: goto L_1256;
    case 71: goto L_126B;
    case 72: goto L_1280;
    case 73: goto L_1295;
    case 74: goto L_12AA;
    case 75: goto L_12BF;
    case 76: goto L_12D4;
    case 77: goto L_12E9;
    case 78: goto L_12FE;
    case 79: goto L_1313;
    case 80: goto L_1328;
    case 81: goto L_133D;
    case 82: goto L_1352;
    case 83: goto L_1367;
    case 84: goto L_137C;
    case 85: goto L_1391;
    case 86: goto L_13A6;
    case 87: goto L_13BB;
    case 88: goto L_13D0;
    case 89: goto L_13E5;
    case 90: goto L_13FA;
    case 91: goto L_15B6;
    case 92: goto L_15B6;
    case 93: goto L_15B6;
    case 94: goto L_15B6;
    case 95: goto L_14F6;
    default: goto L_15B6;
    }
L_15B6:
    goto L_15B8;
L_15B8:
    return;
}

/* 15BA */
sub_15BA(a0, a1, a2, a3, a4)
{
    /* locals 6 bytes */
    dx = HIMUL((a3 - 1) * 0xc);
    l4 = ((a3 - 1) * 0xc) + a1;
L_15CF:
    ax = a3;
    if (a3 <= 0) goto L_1612;
    dx = a0 % 0xa;
    l2 = a0 % 0xa;
    if (a3 > 1) goto L_15EC;
    if (dx == 0) goto L_15FD;
L_15EC:
    sub_1681(l2, l4, a2, a4);
L_15FD:
    dx = a0 % 0xa;
    a0 = a0 / 0xa;
    a3--;
    l4 -= 0xc;
    goto L_15CF;
L_1612:
    return;
}

/* 1617 */
sub_1617(a0, a1, a2, a3, a4, a5)
{
    /* locals 8 bytes */
    dx = HIMUL((a4 - 1) * 0xc);
    l6 = ((a4 - 1) * 0xc) + a2;
L_162C:
    ax = a4;
    if (a4 <= 0) goto L_167C;
    sub_8C7D();
    l4 = dx;
    if (a4 > 1) goto L_164E;
    if (dx == 0) goto L_165F;
L_164E:
    sub_1681(l4, l6, a3, a5);
L_165F:
    ax = a1;
    bx = a0;
    r1 = sub_8C7D();
    a1 = r1;
    a0 = bx;
    a4--;
    l6 -= 0xc;
    goto L_162C;
L_167C:
    return;
}

/* 1681 */
sub_1681(a0, a1, a2, a3)
{
    ax = a0;
    goto L_176D;
L_168A:
    r1 = sub_08E5(a1, a2, 0xaac, a3);
    ax = r1;
    goto L_177D;
L_169F:
    r2 = sub_08E5(a1, a2, 0xad3, a3);
    ax = r2;
    goto L_177D;
L_16B4:
    r3 = sub_08E5(a1, a2, 0xafa, a3);
    ax = r3;
    goto L_177D;
L_16C9:
    r4 = sub_08E5(a1, a2, 0xb21, a3);
    ax = r4;
    goto L_177D;
L_16DE:
    r5 = sub_08E5(a1, a2, 0xb48, a3);
    ax = r5;
    goto L_177D;
L_16F3:
    r6 = sub_08E5(a1, a2, 0xb6f, a3);
    ax = r6;
    goto L_177D;
L_1707:
    r7 = sub_08E5(a1, a2, 0xb96, a3);
    ax = r7;
    goto L_177D;
L_171B:
    r8 = sub_08E5(a1, a2, 0xbbd, a3);
    ax = r8;
    goto L_177D;
L_172F:
    r9 = sub_08E5(a1, a2, 0xbe4, a3);
    ax = r9;
    goto L_177D;
L_1743:
    r10 = sub_08E5(a1, a2, 0xc0b, a3);
    ax = r10;
    goto L_177D;
L_176D:
    si = ax;
    if ((unsigned)ax >= (unsigned)0xa) goto L_177B;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_168A;
    case 1: goto L_169F;
    case 2: goto L_16B4;
    case 3: goto L_16C9;
    case 4: goto L_16DE;
    case 5: goto L_16F3;
    case 6: goto L_1707;
    case 7: goto L_171B;
    case 8: goto L_172F;
    case 9: goto L_1743;
    default: goto L_177B;
    }
L_177B:
    goto L_177D;
L_177D:
    return;
}

/* 177F */
sub_177F(a0)
{
    /* locals 8 bytes */
    ax = g_0DA7 + 1;
    l0 = g_0DA7 + 1;
    g_0DA7 = ax;
    r1 = sub_17C1();
    ax = a0 + 1;
    bx = (l0 + r1) & 0xff;
    cx = (uint8_t)(((l0 + r1) & 0xff)->bCA7);
    l2 = a0 + 1;
    a0 = ax;
    cl = 8;
    ax = ((cx * l2) >> cl) & 0xff;
    dx = HIMUL(cx * l2);
    l6 = bx;
    return ax;
}

/* 17C1 */
sub_17C1()
{
    /* locals 6 bytes */
    ax = g_0674;
    g_0674 = 0x40;
    l4 = ax;
    r1 = sub_117B(0x6c);
    ax = r1;
    bx = l4;
    l2 = r1;
    g_0674 = bx;
    return ax;
}

/* 17EB */
sub_17EB()
{
    ax = -18432;
    di = 0;
    si = 0xdac;
L_17F8:
    al = *(char*)si;
    if (al == 0xfe) goto L_180C;
    es:BYTE[di] = al;
    di = di + 1;
    si = si + 1;
    if ((di + 1) != 0x4000) goto L_17F8;
    goto L_1823;
L_180C:
    bl = *(char*)(si + 1);
    al = *(char*)((si + 1) + 1);
    si = ((si + 1) + 1) + 1;
L_1813:
    es:BYTE[di] = al;
    di = di + 1;
    if ((di + 1) == 0x4000) goto L_1823;
    bl = bl - 1;
    if ((bl - 1) != 0) goto L_1813;
    goto L_17F8;
L_1823:
    return;
}

/* 1826 */
sub_1826()
{
    /* locals 6 bytes */
    ASM("int 0x61");
    sub_0754(1, 0x18d6, 0x1913, 0x1950, 4, 0xf, ax, ax);
    sub_0754(2, 0x18d6, 0x1913, 0x1c68, 4, 0xf, 0, 0);
    sub_0754(3, 0x18d6, 0x1913, 0x1ca4, 4, 0xf, 0, 0);
    sub_0754(4, 0x18d6, 0x1913, 0x1ce0, 4, 0xf, 0, 0);
    sub_0754(5, 0x18d6, 0x1913, 0x1d1c, 4, 0xf, 0, 0);
    sub_0754(6, 0x18d6, 0x1913, 0x1d58, 4, 0xf, 0, 0);
    sub_0754(7, 0x18d6, 0x1913, 0x1d94, 4, 0xf, 0, 0);
    sub_0754(8, 0x1dd0, 0x1e0d, 0x2598, 4, 0xf, 0, 0);
    sub_0754(9, 0x1dd0, 0x1e0d, 0x25d4, 4, 0xf, 0, 0);
    sub_0754(0xa, 0x1dd0, 0x1e0d, 0x2610, 4, 0xf, 0, 0);
    sub_0754(0xb, 0x1dd0, 0x1e0d, 0x264c, 4, 0xf, 0, 0);
    sub_0754(0xc, 0x1dd0, 0x1e0d, 0x2688, 4, 0xf, 0, 0);
    sub_0754(0xd, 0x1dd0, 0x1e0d, 0x26c4, 4, 0xf, 0, 0);
    sub_20F6();
    l4 = 0;
L_19E1:
    ax = l4;
    if (l4 >= 6) goto L_19FE;
    si = ax << 1;
    si->_16CC = 0;
    si->_16D8 = 1;
    l4++;
    goto L_19E1;
L_19FE:
    return;
}

/* 1A03 */
sub_1A03()
{
    ASM("int 0xf3");
    sub_0804(1, 0x18d6, 0x1913, 4, 0xf, ax, ax);
    sub_0804(2, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(3, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(4, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(5, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(6, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(7, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    sub_0804(8, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    sub_0804(9, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    sub_0804(0xa, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    sub_0804(0xb, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    sub_0804(0xc, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    sub_0804(0xd, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    r1 = sub_2167();
    return r1;
}

/* 1B84 */
sub_1B84(a0, a1, a2, a3, a4)
{
    /* locals 8 bytes */
    ax = a0 << 1;
    si = a0 << 1;
    si->_16CC += (a0 << 1)->_16D8;
    l0 = ax;
    if (si->_16CC == 2) goto L_1BAA;
    if (si->_16CC != 0) goto L_1BBB;
L_1BAA:
    (a0 << 1)->_16D8 = -((a0 << 1)->_16D8);
L_1BBB:
    si = a0 << 1;
    l0 = a0 << 1;
    if (((a0 << 1)->_16CC) <= 2) goto L_1BD2;
    si->_16CC = 2;
L_1BD2:
    si = a0 << 1;
    l0 = a0 << 1;
    if (((a0 << 1)->_16CC) >= 0) goto L_1BEA;
    si->_16CC = 0;
L_1BEA:
    ax = a1;
    goto L_1DC3;
L_1BF0:
    ax = a2;
    goto L_1D02;
L_1BF6:
    ax = (a0 << 1)->_16CC;
    goto L_1C6C;
L_1C03:
    sub_0804(a0 + 8, 0x1ff4, 0x2031, 4, 0xf, 0, 0);
    goto L_1D12;
L_1C26:
    sub_0804(a0 + 8, 0x20aa, 0x20e7, 4, 0xf, 0, 0);
    goto L_1D12;
L_1C49:
    sub_0804(a0 + 8, 0x2160, 0x219d, 4, 0xf, 0, 0);
    goto L_1D12;
L_1C6C:
    if (ax == 2) goto L_1C49;
    if (ax == 1) goto L_1C26;
    if (ax == 0) goto L_1C03;
    goto L_1D12;
L_1C7E:
    ax = (a0 << 1)->_16CC;
    goto L_1CF1;
L_1C8B:
    sub_0804(a0 + 8, 0x22cc, 0x2309, 4, 0xf, 0, 0);
    goto L_1D12;
L_1CAD:
    sub_0804(a0 + 8, 0x2382, 0x23bf, 4, 0xf, 0, 0);
    goto L_1D12;
L_1CCF:
    sub_0804(a0 + 8, 0x2438, 0x2475, 4, 0xf, 0, 0);
    goto L_1D12;
L_1CF1:
    if (ax == 2) goto L_1CCF;
    if (ax == 1) goto L_1CAD;
    if (ax == 0) goto L_1C8B;
    goto L_1D12;
L_1D02:
    if (ax != 4) goto L_1D0A;
    goto L_1C7E;
L_1D0A:
    if (ax != 0) goto L_1D12;
    goto L_1BF6;
L_1D12:
    ax = a0 + 8;
    r1 = sub_07E4(a0 + 8, a3, a4);
    l6 = r1;
    goto L_1DD3;
L_1D2A:
    ax = (a0 << 1)->_16CC;
    goto L_1D9D;
L_1D37:
    sub_0804(a0 + 8, 0x1dd0, 0x1e0d, 4, 0xf, 0, 0);
    goto L_1DAC;
L_1D59:
    sub_0804(a0 + 8, 0x1e4a, 0x1e87, 4, 0xf, 0, 0);
    goto L_1DAC;
L_1D7B:
    sub_0804(a0 + 8, 0x1ec4, 0x1f01, 4, 0xf, 0, 0);
    goto L_1DAC;
L_1D9D:
    if (ax == 2) goto L_1D7B;
    if (ax == 1) goto L_1D59;
    if (ax == 0) goto L_1D37;
L_1DAC:
    ax = a0 + 8;
    r2 = sub_07E4(a0 + 8, a3, a4);
    l6 = r2;
    goto L_1DD3;
L_1DC3:
    if (ax != 1) goto L_1DCB;
    goto L_1D2A;
L_1DCB:
    if (ax != 0) goto L_1DD3;
    goto L_1BF0;
L_1DD3:
    return l6;
}

/* 1DDB */
sub_1DDB(a0, a1, a2, a3, a4)
{
    /* locals 6 bytes */
    ax = a1;
    goto L_1E88;
L_1DE7:
    ax = a2;
    goto L_1E30;
L_1DEC:
    sub_0804(a0 + 8, 0x2216, 0x2253, 4, 0xf, 0, 0);
    goto L_1E3A;
L_1E0E:
    sub_0804(a0 + 8, 0x24ee, 0x2527, 4, 0xe, 0, 0);
    goto L_1E3A;
L_1E30:
    if (ax == 4) goto L_1E0E;
    if (ax == 0) goto L_1DEC;
L_1E3A:
    ax = a0 + 8;
    r1 = sub_07E4(a0 + 8, a3, a4);
    l4 = r1;
    goto L_1E95;
L_1E51:
    sub_0804(a0 + 8, 0x1f3e, 0x1f7b, 4, 0xf, 0, 0);
    ax = a0 + 8;
    r2 = sub_07E4(a0 + 8, a3, a4);
    l4 = r2;
    goto L_1E95;
L_1E88:
    if (ax == 1) goto L_1E51;
    if (ax != 0) goto L_1E95;
    goto L_1DE7;
L_1E95:
    return l4;
}

/* 1E9D */
sub_1E9D(a0, a1, a2, a3)
{
    /* locals 4 bytes */
    ax = a1;
    goto L_2004;
L_1EA9:
    sub_0804(a0, 0x18d6, 0x1913, 4, 0xf, 0, 0);
    r1 = sub_07E4(a0, a2, a3);
    l2 = r1;
    goto L_2012;
L_1ED9:
    sub_0804(a0, 0x198c, 0x19c9, 4, 0xf, 0, 0);
    r2 = sub_07E4(a0, a2, a3);
    l2 = r2;
    goto L_2012;
L_1F09:
    sub_0804(a0, 0x1a06, 0x1a43, 4, 0xf, 0, 0);
    r3 = sub_07E4(a0, a2, a3);
    l2 = r3;
    goto L_2012;
L_1F39:
    sub_0804(a0, 0x1a80, 0x1abd, 4, 0xf, 0, 0);
    r4 = sub_07E4(a0, a2, a3);
    l2 = r4;
    goto L_2012;
L_1F69:
    sub_0804(a0, 0x1afa, 0x1b37, 4, 0xf, 0, 0);
    r5 = sub_07E4(a0, a2, a3);
    l2 = r5;
    goto L_2012;
L_1F98:
    sub_0804(a0, 0x1b74, 0x1bb1, 4, 0xf, 0, 0);
    r6 = sub_07E4(a0, a2, a3);
    l2 = r6;
    goto L_2012;
L_1FC7:
    sub_0804(a0, 0x1bee, 0x1c2b, 4, 0xf, 0, 0);
    r7 = sub_07E4(a0, a2, a3);
    l2 = r7;
    goto L_2012;
L_2004:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_2012;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_1EA9;
    case 1: goto L_1ED9;
    case 2: goto L_1F09;
    case 3: goto L_1F39;
    case 4: goto L_1F69;
    case 5: goto L_1F98;
    case 6: goto L_1FC7;
    default: goto L_2012;
    }
L_2012:
    return l2;
}

/* 201A */
sub_201A(a0, a1, a2)
{
    ax = a0;
    goto L_2079;
L_2022:
    r1 = sub_08AD(a1, a2, 0x17b0, 0x17e1, 4, 0xc);
    ax = r1;
    goto L_2088;
L_203F:
    r2 = sub_08AD(a1, a2, 0x1812, 0x1843, 4, 0xc);
    ax = r2;
    goto L_2088;
L_205C:
    r3 = sub_08AD(a1, a2, 0x1874, 0x18a5, 4, 0xc);
    ax = r3;
    goto L_2088;
L_2079:
    if (ax == 2) goto L_205C;
    if (ax == 1) goto L_203F;
    if (ax == 0) goto L_2022;
L_2088:
    return;
}

/* 208A */
sub_208A(a0, a1)
{
    sub_084F(a0, a1, 4, 0xa);
    sub_08AD(a0, a1, 0x16e4, 0x170d, 4, 0xa);
    r1 = sub_0876();
    return r1;
}

/* 20C0 */
sub_20C0(a0, a1)
{
    sub_084F(a0, a1, 4, 0xa);
    sub_08AD(a0, a1, 0x175e, 0x1787, 4, 0xa);
    r1 = sub_0876();
    return r1;
}

/* 20F6 */
sub_20F6()
{
    g_2702 = 1;
    g_2700 = 0;
    g_2704 = 0;
    sub_0754(0, 0x2ba2, 0x2bdf, 0x2c1c, 4, 0xf, 0, 0);
    sub_0754(0xe, 0x2aec, 0x2b29, 0x2b66, 4, 0xf, 0, 0);
    r1 = sub_0754(0xf, 0x2a2a, 0x2a39, 0x2a48, 2, 7, 0, 0);
    return r1;
}

/* 2167 */
sub_2167()
{
    g_2702 = 1;
    g_2700 = 0;
    g_2704 = 0;
    sub_0804(0, 0x2ba2, 0x2bdf, 4, 0xf, 0, 0);
    sub_0804(0xe, 0x2aec, 0x2b29, 4, 0xf, 0, 0);
    r1 = sub_0804(0xf, 0x2a2a, 0x2a39, 2, 7, 0, 0);
    return r1;
}

/* 21CC */
sub_21CC(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 + 0x10, a1 - 1, 2, 0x12);
    sub_08AD(a0 + 0x10, a1 - 1, 0x2706, 0x272b, 2, 0x12);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 2214 */
sub_2214(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 - 8, a1 - 1, 2, 0x12);
    sub_08AD(a0 - 8, a1 - 1, 0x2750, 0x2775, 2, 0x12);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 225C */
sub_225C(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 - 4, a1 - 6, 6, 6);
    sub_08AD(a0 - 4, a1 - 6, 0x279a, 0x27bf, 6, 6);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 22A2 */
sub_22A2(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 - 4, a1 + 0xf, 6, 6);
    sub_08AD(a0 - 4, a1 + 0xf, 0x27e4, 0x2809, 6, 6);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 22E8 */
sub_22E8(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 - 4, a1 + 0xf, 6, 8);
    sub_08AD(a0 - 4, a1 + 0xf, 0x282e, 0x285f, 6, 8);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 2334 */
sub_2334(a0, a1)
{
    /* locals 4 bytes */
    sub_084F(a0 - 4, a1 + 0x11, 6, 6);
    sub_08AD(a0 - 4, a1 + 0x11, 0x2890, 0x28b5, 6, 6);
    r1 = sub_0876(?, ?);
    return r1;
}

/* 237A */
sub_237A(a0)
{
    /* locals 6 bytes */
    l4 = 0xe;
L_2385:
    if (l4 < 0xc8) goto L_238F;
    goto L_24C1;
L_238F:
    l2 = 0;
L_2394:
    if (l2 < 0x140) goto L_239E;
    goto L_24BA;
L_239E:
    ax = a0;
    goto L_24A0;
L_23A4:
    r1 = sub_08AD(l2, l4, 0x28da, 0x28ef, 5, 4);
    ax = r1;
    goto L_24B3;
L_23C2:
    r2 = sub_08AD(l2, l4, 0x2904, 0x2919, 5, 4);
    ax = r2;
    goto L_24B3;
L_23E0:
    r3 = sub_08AD(l2, l4, 0x292e, 0x2943, 5, 4);
    ax = r3;
    goto L_24B3;
L_23FE:
    r4 = sub_08AD(l2, l4, 0x2958, 0x296d, 5, 4);
    ax = r4;
    goto L_24B3;
L_241C:
    r5 = sub_08AD(l2, l4, 0x2982, 0x2997, 5, 4);
    ax = r5;
    goto L_24B3;
L_2439:
    r6 = sub_08AD(l2, l4, 0x29ac, 0x29c1, 5, 4);
    ax = r6;
    goto L_24B3;
L_2456:
    r7 = sub_08AD(l2, l4, 0x29d6, 0x29eb, 5, 4);
    ax = r7;
    goto L_24B3;
L_2473:
    r8 = sub_08AD(l2, l4, 0x2a00, 0x2a15, 5, 4);
    ax = r8;
    goto L_24B3;
L_24A0:
    si = ax - 1;
    if (?jb(ax - 1)) goto L_24B3;
    if ((unsigned)si >= (unsigned)8) goto L_24B3;
    si = si << 1;
    switch (si) {   /* si = (value - 1) * 2 */
    case 1: goto L_23A4;
    case 2: goto L_23C2;
    case 3: goto L_23E0;
    case 4: goto L_23FE;
    case 5: goto L_241C;
    case 6: goto L_2439;
    case 7: goto L_2456;
    case 8: goto L_2473;
    default: goto L_24B3;
    }
L_24B3:
    l2 += 0x14;
    goto L_2394;
L_24BA:
    l4 += 4;
    goto L_2385;
L_24C1:
    return;
}

/* 24C6 */
sub_24C6(a0, a1, a2)
{
    /* locals 2 bytes */
    ax = a2;
    goto L_25FB;
L_24D2:
    g_2704 = g_2704 + 1;
    if ((g_2704 + 1) <= 2) goto L_24E4;
    g_2704 = 0;
L_24E4:
    ax = g_2704;
    goto L_2546;
L_24E9:
    sub_0804(0xf, 0x2a2a, 0x2a39, 2, 7, 0, 0);
    goto L_2555;
L_2508:
    sub_0804(0xf, 0x2a56, 0x2a65, 2, 7, 0, 0);
    goto L_2555;
L_2527:
    sub_0804(0xf, 0x2a74, 0x2a83, 2, 7, 0, 0);
    goto L_2555;
L_2546:
    if (ax == 2) goto L_2527;
    if (ax == 1) goto L_2508;
    if (ax == 0) goto L_24E9;
L_2555:
    r1 = sub_07E4(0xf, a0, a1);
    return r1;
L_2569:
    sub_0804(0xf, 0x2a92, 0x2aa1, 2, 7, 0, 0);
    r2 = sub_07E4(0xf, a0, a1);
    ax = r2;
    goto L_2609;
L_2597:
    sub_0804(0xf, 0x2ab0, 0x2abf, 2, 7, 0, 0);
    r3 = sub_07E4(0xf, a0, a1);
    ax = r3;
    goto L_2609;
L_25C5:
    sub_0804(0xf, 0x2ace, 0x2add, 2, 7, 0, 0);
    r4 = sub_07E4(0xf, a0, a1);
    ax = r4;
    goto L_2609;
L_25FB:
    si = ax;
    if ((unsigned)ax >= (unsigned)4) goto L_2609;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_24D2;
    case 1: goto L_2569;
    case 2: goto L_2597;
    case 3: goto L_25C5;
    default: goto L_2609;
    }
L_2609:
    return;
}

/* 260E */
sub_260E(a0, a1)
{
    sub_0804(0xe, 0x2aec, 0x2b29, 4, 0xf, 0, 0);
    r1 = sub_07B1(0xe, a0, a1);
    return r1;
}

/* 263F */
sub_263F(a0, a1, a2, a3)
{
    /* locals 4 bytes */
    ax = g_2700 + g_2702;
    g_2700 = g_2700 + g_2702;
    if ((g_2700 + g_2702) == 2) goto L_2658;
    if (ax != 0) goto L_265C;
L_2658:
    g_2702 = -g_2702;
L_265C:
    if (g_2700 <= 2) goto L_2669;
    g_2700 = 2;
L_2669:
    if (g_2700 >= 0) goto L_2676;
    g_2700 = 0;
L_2676:
    ax = a0;
    goto L_2BA5;
L_267C:
    ax = g_2700;
    goto L_274A;
L_2682:
    if (a3 == 0) goto L_26A7;
    sub_0804(0, 0x2c58, 0x2c95, 4, 0xf, 0, 0);
    goto L_275F;
L_26A7:
    sub_0804(0, 0x2dc6, 0x2e03, 4, 0xf, 0, 0);
    goto L_275F;
L_26C6:
    if (a3 == 0) goto L_26EA;
    sub_0804(0, 0x2cd2, 0x2d0f, 4, 0xf, 0, 0);
    goto L_275F;
L_26EA:
    sub_0804(0, 0x2e40, 0x2e7d, 4, 0xf, 0, 0);
    goto L_275F;
L_2708:
    if (a3 == 0) goto L_272C;
    sub_0804(0, 0x2d4c, 0x2d89, 4, 0xf, 0, 0);
    goto L_275F;
L_272C:
    sub_0804(0, 0x2eba, 0x2ef7, 4, 0xf, 0, 0);
    goto L_275F;
L_274A:
    if (ax == 2) goto L_2708;
    if (ax != 1) goto L_2757;
    goto L_26C6;
L_2757:
    if (ax != 0) goto L_275F;
    goto L_2682;
L_275F:
    r1 = sub_07E4(0, a1, a2);
    l2 = r1;
    goto L_2BB9;
L_2773:
    ax = g_2700;
    goto L_2841;
L_2779:
    if (a3 == 0) goto L_279E;
    sub_0804(0, 0x2f34, 0x2f71, 4, 0xf, 0, 0);
    goto L_2856;
L_279E:
    sub_0804(0, 0x30a2, 0x30df, 4, 0xf, 0, 0);
    goto L_2856;
L_27BD:
    if (a3 == 0) goto L_27E1;
    sub_0804(0, 0x2fae, 0x2feb, 4, 0xf, 0, 0);
    goto L_2856;
L_27E1:
    sub_0804(0, 0x311c, 0x3159, 4, 0xf, 0, 0);
    goto L_2856;
L_27FF:
    if (a3 == 0) goto L_2823;
    sub_0804(0, 0x3028, 0x3065, 4, 0xf, 0, 0);
    goto L_2856;
L_2823:
    sub_0804(0, 0x3196, 0x31d3, 4, 0xf, 0, 0);
    goto L_2856;
L_2841:
    if (ax == 2) goto L_27FF;
    if (ax != 1) goto L_284E;
    goto L_27BD;
L_284E:
    if (ax != 0) goto L_2856;
    goto L_2779;
L_2856:
    r2 = sub_07E4(0, a1, a2);
    l2 = r2;
    goto L_2BB9;
L_286A:
    ax = g_2700;
    goto L_2938;
L_2870:
    if (a3 == 0) goto L_2895;
    sub_0804(0, 0x3210, 0x324d, 4, 0xf, 0, 0);
    goto L_294D;
L_2895:
    sub_0804(0, 0x33ba, 0x33f7, 4, 0xf, 0, 0);
    goto L_294D;
L_28B4:
    if (a3 == 0) goto L_28D8;
    sub_0804(0, 0x328a, 0x32c7, 4, 0xf, 0, 0);
    goto L_294D;
L_28D8:
    sub_0804(0, 0x3434, 0x3471, 4, 0xf, 0, 0);
    goto L_294D;
L_28F6:
    if (a3 == 0) goto L_291A;
    sub_0804(0, 0x3340, 0x337d, 4, 0xf, 0, 0);
    goto L_294D;
L_291A:
    sub_0804(0, 0x34ea, 0x3527, 4, 0xf, 0, 0);
    goto L_294D;
L_2938:
    if (ax == 2) goto L_28F6;
    if (ax != 1) goto L_2945;
    goto L_28B4;
L_2945:
    if (ax != 0) goto L_294D;
    goto L_2870;
L_294D:
    r3 = sub_07E4(0, a1, a2);
    l2 = r3;
    goto L_2BB9;
L_2961:
    ax = g_2700;
    goto L_2A2F;
L_2967:
    if (a3 == 0) goto L_298C;
    sub_0804(0, 0x3564, 0x35a1, 4, 0xf, 0, 0);
    goto L_2A44;
L_298C:
    sub_0804(0, 0x36d2, 0x370f, 4, 0xf, 0, 0);
    goto L_2A44;
L_29AB:
    if (a3 == 0) goto L_29CF;
    sub_0804(0, 0x35de, 0x361b, 4, 0xf, 0, 0);
    goto L_2A44;
L_29CF:
    sub_0804(0, 0x374c, 0x3789, 4, 0xf, 0, 0);
    goto L_2A44;
L_29ED:
    if (a3 == 0) goto L_2A11;
    sub_0804(0, 0x3658, 0x3695, 4, 0xf, 0, 0);
    goto L_2A44;
L_2A11:
    sub_0804(0, 0x37c6, 0x3803, 4, 0xf, 0, 0);
    goto L_2A44;
L_2A2F:
    if (ax == 2) goto L_29ED;
    if (ax != 1) goto L_2A3C;
    goto L_29AB;
L_2A3C:
    if (ax != 0) goto L_2A44;
    goto L_2967;
L_2A44:
    r4 = sub_07E4(0, a1, a2);
    l2 = r4;
    goto L_2BB9;
L_2A58:
    goto L_2BB9;
L_2A5B:
    sub_0804(0, 0x3840, 0x387d, 4, 0xf, 0, 0);
    r5 = sub_07E4(0, a1, a2);
    l2 = r5;
    goto L_2BB9;
L_2A8B:
    sub_0804(0, 0x38ba, 0x38f7, 4, 0xf, 0, 0);
    r6 = sub_07E4(0, a1, a2);
    l2 = r6;
    goto L_2BB9;
L_2ABB:
    sub_0804(0, 0x3934, 0x3971, 4, 0xf, 0, 0);
    r7 = sub_07E4(0, a1, a2);
    l2 = r7;
    goto L_2BB9;
L_2AEB:
    sub_0804(0, 0x39ae, 0x39eb, 4, 0xf, 0, 0);
    r8 = sub_07E4(0, a1, a2);
    l2 = r8;
    goto L_2BB9;
L_2B1B:
    sub_0804(0, 0x3a28, 0x3a65, 4, 0xf, 0, 0);
    r9 = sub_07E4(0, a1, a2);
    l2 = r9;
    goto L_2BB9;
L_2B4A:
    sub_0804(0, 0x3aa2, 0x3adf, 4, 0xf, 0, 0);
    r10 = sub_07E4(0, a1, a2);
    l2 = r10;
    goto L_2BB9;
L_2BA5:
    si = 0x28;
L_2BA8:
    if (ax != (cs:WORD[si + 0x2b79])) goto L_2BB4;
    switch (ax) {   /* value table */
    case 0xf: goto L_2B4A;
    case 0xe: goto L_2B1B;
    case 0xd: goto L_2AEB;
    case 0xc: goto L_2ABB;
    case 0xb: goto L_2A8B;
    case 0xa: goto L_2A5B;
    case -1: goto L_2A58;
    case 6: goto L_2961;
    case 2: goto L_286A;
    case 4: goto L_2773;
    case 0: goto L_267C;
    default: goto L_2BB9;
    }
L_2BB4:
    si = si - 4;
    if ((si - 4) >= 0) goto L_2BA8;
L_2BB9:
    return l2;
}

/* 2BC1 */
sub_2BC1()
{
    /* locals 4 bytes */
    l2 = 0;
L_2BCC:
    ax = l2;
    if (l2 >= 6) goto L_2BE6;
    (ax * 0x28)->_3B1C = 0;
    l2++;
    goto L_2BCC;
L_2BE6:
    r1 = sub_8A8D();
    bx = 0x2d - (r1 << 1);
    g_3C0E = 0;
    g_3C16 = bx;
    ax = r1 << 1;
    r2 = sub_8A8D();
    g_3C10 = r2 + 5;
    ax = r2 + 5;
    r3 = sub_8A8D();
    ax = r3;
    goto L_2C34;
L_2C08:
    g_3C12 = 3;
    goto L_2C47;
L_2C10:
    g_3C12 = 4;
    goto L_2C47;
L_2C18:
    g_3C12 = 5;
    goto L_2C47;
L_2C34:
    si = ax - 1;
    if (?jb(ax - 1)) goto L_2C47;
    if ((unsigned)si >= (unsigned)0xa) goto L_2C47;
    si = si << 1;
    switch (si) {   /* si = (value - 1) * 2 */
    case 1: goto L_2C08;
    case 2: goto L_2C10;
    case 3: goto L_2C10;
    case 4: goto L_2C10;
    case 5: goto L_2C10;
    case 6: goto L_2C10;
    case 7: goto L_2C10;
    case 8: goto L_2C18;
    case 9: goto L_2C18;
    case 10: goto L_2C18;
    default: goto L_2C47;
    }
L_2C47:
    g_3C14 = 0xa;
    g_3C18 = 1;
    return;
}

/* 2C58 */
sub_2C58()
{
    /* locals 4 bytes */
    l2 = 0;
L_2C63:
    ax = l2;
    if (l2 >= 6) goto L_2C8B;
    dx = HIMUL(0x28 * l2);
    if (((0x28 * l2)->_3B1C) == 0) goto L_2C86;
    sub_07D3(l2 + 8);
L_2C86:
    l2++;
    goto L_2C63;
L_2C8B:
    return;
}

/* 2C90 */
sub_2C90()
{
    /* locals 6 bytes */
    if (g_3C14 <= 0) goto L_2CA3;
    g_3C14--;
    goto L_2CF3;
L_2CA3:
    if (g_3C0E >= g_3C10) goto L_2CC6;
    r1 = sub_3ABB();
    if (r1 >= g_3C12) goto L_2CC6;
    r2 = sub_5660();
    if (r2 == 0) goto L_2CC6;
    r3 = sub_55B5();
    if (r3 != 0) goto L_2CC6;
    sub_2DD3();
L_2CC6:
    if (g_3C18 == 0) goto L_2CF3;
    if (g_3C0E != g_3C10) goto L_2CF3;
    if (g_3C14 != 0) goto L_2CF3;
    r4 = sub_5660();
    if (r4 == 0) goto L_2CF3;
    g_3C18 = 0;
    sub_5510(1);
L_2CF3:
    l4 = 0;
L_2CF8:
    ax = l4;
    if (l4 < 6) goto L_2D03;
    goto L_2DCE;
L_2D03:
    bx = ax * 0x28;
    dx = HIMUL(ax * 0x28);
    l0 = ax * 0x28;
    if (bx->_3B1C != 0) goto L_2D17;
    goto L_2DC8;
L_2D17:
    l0 = bx;
    r5 = sub_8A8D();
    if (l0->_3B34 <= (0xa - r5)) goto L_2D4F;
    bx = 0x28;
    if (((l4 * 0x28)->_3B32) != 1) goto L_2D4F;
    si = l4 * bx;
    si->_3B34 = 0;
    si->_3B32 = 0;
L_2D4F:
    bx = l4 * 0x28;
    l0 = l4 * 0x28;
    if (bx->_3B30 == 0) goto L_2DC0;
    if (bx->_3B2E != 0) goto L_2DB0;
    sub_2E75(l4);
    dx = HIMUL(l4 * 0x28);
    if (((l4 * 0x28)->_3B30) == 0) goto L_2DC8;
    r6 = sub_8A8D();
    ax = r6;
    r7 = sub_177F(0xf - r6);
    if (r7 != 0) goto L_2DC8;
    dx = HIMUL(l4 * 0x28);
    if (((l4 * 0x28)->_3B32) == 0) goto L_2DC8;
    sub_2E75(l4);
    goto L_2DC8;
L_2DB0:
    dx = HIMUL(l4 * 0x28);
    (l4 * 0x28)->_3B2E--;
    goto L_2DC8;
L_2DC0:
    sub_3682(l4);
L_2DC8:
    l4++;
    goto L_2CF8;
L_2DCE:
    return;
}

/* 2DD3 */
sub_2DD3()
{
    /* locals 10 bytes */
    l8 = 0;
L_2DDE:
    ax = l8;
    if (l8 < 6) goto L_2DE9;
    goto L_2E70;
L_2DE9:
    dx = HIMUL(0x28 * l8);
    si = 0x28 * l8;
    l0 = 0x28 * l8;
    if (((0x28 * l8)->_3B1C) != 0) goto L_2E6A;
    si->_3B1C = 1;
    si->_3B30 = 1;
    si->_3B2E = 0;
    si->_3B32 = 1;
    si->_3B34 = 0;
    si->_3B22 = 0xe;
    si->_3B24 = 0;
    si->_3B1E = 0x124;
    si->_3B20 = 0x12;
    si->_3B26 = 0;
    si->_3B28 = 0;
    si->_3B2A = 4;
    si->_3B2C = 4;
    g_3C0E++;
    bx = g_3C16;
    si->_3B3C = 5;
    g_3C14 = bx;
    r1 = sub_07B1(l8 + 8, si->_3B1E, si->_3B20);
    ax = r1;
    goto L_2E70;
L_2E6A:
    l8++;
    goto L_2DDE;
L_2E70:
    return;
}

/* 2E75 */
sub_2E75(a0)
{
    /* locals 32 bytes */
    bx = a0 * 0x28;
    dx = (a0 * 0x28)->_3B20;
    cx = (a0 * 0x28)->_3B1E;
    l0 = a0 * 0x28;
    l10 = cx;
    l12 = dx;
    if (((a0 * 0x28)->_3B26) == 0) goto L_2EA0;
    goto L_316A;
L_2EA0:
    if (bx->_3B28 == 0) goto L_2EAA;
    goto L_316A;
L_2EAA:
    l0 = a0 * 0x28;
    ax = a0 * 0x28;
    r1 = sub_8A8D();
    if (l0->_3B34 <= ((r1 << 1) + 0x1e)) goto L_2EEE;
    bx = 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_2EEE;
    si = a0 * bx;
    si->_3B34 = 0;
    si->_3B32 = 1;
L_2EEE:
    r2 = sub_5658();
    l0 = r2;
    ax = l0 - ((a0 * 0x28)->_3B20);
    r3 = sub_0227(l0 - ((a0 * 0x28)->_3B20));
    l2 = r3;
    ax = r3;
    r4 = sub_5650();
    l4 = r4;
    ax = l4 - ((a0 * 0x28)->_3B1E);
    r5 = sub_0227(l4 - ((a0 * 0x28)->_3B1E));
    if (l2 <= r5) goto L_2F92;
    r6 = sub_5658();
    l0 = r6;
    if (l0 >= ((a0 * 0x28)->_3B20)) goto L_2F57;
    l16 = 2;
    l1c = 6;
    goto L_2F61;
L_2F57:
    l16 = 6;
    l1c = 2;
L_2F61:
    r7 = sub_5650();
    l0 = r7;
    if (l0 >= ((a0 * 0x28)->_3B1E)) goto L_2F86;
    l18 = 4;
    l1a = 0;
    goto L_2FF0;
L_2F86:
    l18 = 0;
    l1a = 4;
    goto L_2FF0;
L_2F92:
    r8 = sub_5650();
    l0 = r8;
    if (l0 >= ((a0 * 0x28)->_3B1E)) goto L_2FB7;
    l16 = 4;
    l1c = 0;
    goto L_2FC1;
L_2FB7:
    l16 = 0;
    l1c = 4;
L_2FC1:
    r9 = sub_5658();
    l0 = r9;
    if (l0 >= ((a0 * 0x28)->_3B20)) goto L_2FE6;
    l18 = 2;
    l1a = 6;
    goto L_2FF0;
L_2FE6:
    l18 = 6;
    l1a = 2;
L_2FF0:
    r10 = sub_55B5();
    if (r10 == 0) goto L_3012;
    bx = l1c;
    cx = l18;
    dx = l1a;
    l1c = l16;
    l1a = cx;
    l1e = cx;
    l18 = dx;
    l16 = bx;
L_3012:
    ax = a0 * 0x28;
    r11 = sub_55BD((a0 * 0x28)->_3B2A);
    ax = r11;
    l14 = r11;
    if (r11 != l16) goto L_3042;
    bx = l18;
    cx = l1a;
    dx = l1c;
    l1c = ax;
    l18 = cx;
    l1a = dx;
    l16 = bx;
L_3042:
    ax = l14;
    if (l14 != l18) goto L_3059;
    bx = l1a;
    cx = l1c;
    l1c = ax;
    l1a = cx;
    l18 = bx;
L_3059:
    ax = l14;
    if (l14 != l1a) goto L_306A;
    bx = l1c;
    l1c = ax;
    l1a = bx;
L_306A:
    r12 = sub_8A8D();
    ax = r12 + 5;
    r13 = sub_177F(r12 + 5);
    if ((r13 - 1) != 0) goto L_3090;
    r14 = sub_8A8D();
    if (r14 >= 6) goto L_3090;
    ax = l16;
    bx = l1a;
    l1a = l16;
    l1e = ax;
    l16 = bx;
L_3090:
    ax = a0 * 0x28;
    r15 = sub_3815(l16, (a0 * 0x28)->_3B22, (a0 * 0x28)->_3B24);
    if (r15 == 0) goto L_30B6;
    l14 = l16;
    goto L_3128;
L_30B6:
    ax = a0 * 0x28;
    r16 = sub_3815(l18, (a0 * 0x28)->_3B22, (a0 * 0x28)->_3B24);
    if (r16 == 0) goto L_30DC;
    l14 = l18;
    goto L_3128;
L_30DC:
    ax = a0 * 0x28;
    r17 = sub_3815(l1a, (a0 * 0x28)->_3B22, (a0 * 0x28)->_3B24);
    if (r17 == 0) goto L_3102;
    l14 = l1a;
    goto L_3128;
L_3102:
    ax = a0 * 0x28;
    r18 = sub_3815(l1c, (a0 * 0x28)->_3B22, (a0 * 0x28)->_3B24);
    if (r18 == 0) goto L_3128;
    l14 = l1c;
    goto L_3128;
L_3128:
    if (((a0 * 0x28)->_3B32) != 0) goto L_313F;
    l14 = l16;
L_313F:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B2A) == l14) goto L_3159;
    bx->_3B2E++;
L_3159:
    (a0 * 0x28)->_3B2A = l14;
L_316A:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B1E) != 0x124) goto L_3186;
    if (bx->_3B2A == 0) goto L_31D8;
L_3186:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B1E) != 0xc) goto L_31A1;
    if (bx->_3B2A == 4) goto L_31D8;
L_31A1:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B20) != 0xb4) goto L_31BD;
    if (bx->_3B2A == 6) goto L_31D8;
L_31BD:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B20) != 0x12) goto L_31E8;
    if (bx->_3B2A != 2) goto L_31E8;
L_31D8:
    (a0 * 0x28)->_3B2A = -1;
L_31E8:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B2A) == 4) goto L_3203;
    if (bx->_3B2A != 0) goto L_3215;
L_3203:
    (a0 * 0x28)->_3B2C = (a0 * 0x28)->_3B2A;
L_3215:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_323A;
    sub_6DFE(bx->_3B1E, bx->_3B20, bx->_3B2A);
L_323A:
    ax = (a0 * 0x28)->_3B2A;
    goto L_3323;
L_324B:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_326C;
    sub_21CC(bx->_3B1E, bx->_3B20);
L_326C:
    (a0 * 0x28)->_3B1E += 4;
    goto L_3331;
L_327E:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_329F;
    sub_2214(bx->_3B1E, bx->_3B20);
L_329F:
    (a0 * 0x28)->_3B1E -= 4;
    goto L_3331;
L_32B1:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_32D2;
    sub_225C(bx->_3B1E, bx->_3B20);
L_32D2:
    (a0 * 0x28)->_3B20 -= 3;
    goto L_3331;
L_32E3:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_3304;
    sub_22A2(bx->_3B1E, bx->_3B20);
L_3304:
    (a0 * 0x28)->_3B20 += 3;
    goto L_3331;
L_3323:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_3331;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_324B;
    case 1: goto L_3331;
    case 2: goto L_32B1;
    case 3: goto L_3331;
    case 4: goto L_327E;
    case 5: goto L_3331;
    case 6: goto L_32E3;
    default: goto L_3331;
    }
L_3331:
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_33A9;
    cx = l0->_3B20 - 0x12;
    dx = (bx->_3B1E - 0xc) % 0x14;
    l2 = (bx->_3B1E - 0xc) / 0x14;
    cx = l0->_3B1E - 0xc;
    dx = cx % 0x12;
    l4 = cx / 0x12;
    cx = l0->_3B20 - 0x12;
    dx = cx % 0x14;
    l6 = cx % 0x14;
    sub_57F1(l2, l4, l6, cx % 0x12, l0->_3B2A);
L_33A9:
    r19 = sub_5660();
    if (r19 != 0) goto L_33C8;
    bx = a0 * 0x28;
    bx->_3B1E = l10;
    bx->_3B20 = l12;
L_33C8:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (bx->_3B3C == 0) goto L_33EE;
    bx->_3B3C--;
    bx->_3B1E = l10;
    bx->_3B20 = l12;
L_33EE:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_3417;
    if (bx->_3B34 >= 0x64) goto L_3417;
    (a0 * 0x28)->_3B34++;
L_3417:
    le = 1;
    ax = a0 * 0x28;
    r20 = sub_1B84(a0, (a0 * 0x28)->_3B32, (a0 * 0x28)->_3B2C, (a0 * 0x28)->_3B1E, (a0 * 0x28)->_3B20);
    lc = r20;
    sub_8A32();
    if ((lc & 0x3f00) == 0) goto L_346D;
    (a0 * 0x28)->_3B2E++;
    sub_3795(a0, lc);
    sub_3767(lc);
L_346D:
    l0 = lc & 0xfe;
    ax = lc & 0xfe;
    r21 = sub_4774();
    if ((l0 & r21) != 0) goto L_3483;
    goto L_351C;
L_3483:
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    bx->_3B2E++;
    l0 = ax;
    g_3C0C = 0;
    if (bx->_3B2A == 4) goto L_34A8;
    if (bx->_3B2A != 0) goto L_34D1;
L_34A8:
    ax = a0 * 0x28;
    r22 = sub_466C((a0 * 0x28)->_3B2A, lc);
    le = r22;
    (a0 * 0x28)->_3B2E++;
    goto L_34E2;
L_34D1:
    r23 = sub_46B2(lc);
    if (r23 != 0) goto L_34E2;
    le = 0;
L_34E2:
    if (g_3C0C == 0) goto L_34F9;
    (a0 * 0x28)->_3B2E = 0;
L_34F9:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 0) goto L_351C;
    if (bx->_3B34 <= 1) goto L_351C;
    sub_47B5(lc);
L_351C:
    if (((a0 * 0x28)->_3B32) != 1) goto L_354A;
    if ((lc & 0x3f00) == 0) goto L_354A;
    r24 = sub_5660();
    if (r24 == 0) goto L_354A;
    (a0 * 0x28)->_3B34++;
L_354A:
    if (le == 0) goto L_3553;
    goto L_35E7;
L_3553:
    bx = a0 * 0x28;
    bx->_3B1E = l10;
    bx->_3B20 = l12;
    sub_1B84(a0, bx->_3B32, bx->_3B2C, bx->_3B1E, bx->_3B20);
    sub_8A32();
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B32) != 1) goto L_359E;
    bx->_3B34++;
L_359E:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3B2A) == 2) goto L_35B9;
    if (bx->_3B2A != 6) goto L_35E7;
L_35B9:
    if (((a0 * 0x28)->_3B32) != 1) goto L_35E7;
    l2 = a0 * 0x28;
    ax = a0 * 0x28;
    r25 = sub_55BD((a0 * 0x28)->_3B2A);
    l2->_3B2A = r25;
L_35E7:
    if ((lc & 1) == 0) goto L_3619;
    r26 = sub_5660();
    if (r26 == 0) goto L_3619;
    r27 = sub_55B5();
    if (r27 == 0) goto L_360D;
    sub_39A9(a0);
    sub_5598();
    sub_7891();
    goto L_3619;
L_360D:
    sub_5668(3, 0);
L_3619:
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    cx = ((a0 * 0x28)->_3B1E) - 0xc;
    l0 = a0 * 0x28;
    ax = cx;
    l2 = bx;
    dx = ax % 0x14;
    l2->_3B22 = ax / 0x14;
    bx = l0;
    dx = (l0->_3B20 - 0x12) % 0x12;
    bx->_3B24 = (l0->_3B20 - 0x12) / 0x12;
    dx = (bx->_3B1E - 0xc) % 0x14;
    bx->_3B26 = (bx->_3B1E - 0xc) % 0x14;
    ax = bx->_3B20 - 0x12;
    l2 = bx;
    ax = ax / 0x12;
    dx = ax % 0x12;
    l2->_3B28 = ax % 0x12;
    return ax;
}

/* 3682 */
sub_3682(a0)
{
    /* locals 12 bytes */
    ax = (a0 * 0x28)->_3B36;
    dx = HIMUL(a0 * 0x28);
    goto L_3755;
L_3699:
    ax = a0 * 0x28;
    r1 = sub_4730((a0 * 0x28)->_3B38);
    l2 = r1;
    bx = a0 * 0x28;
    l4 = a0 * 0x28;
    if ((l2 + 6) <= ((a0 * 0x28)->_3B20)) goto L_36DB;
    l6 = bx;
    r2 = sub_4730(bx->_3B38);
    l6->_3B20 = r2;
L_36DB:
    sub_1DDB(a0, (a0 * 0x28)->_3B32, (a0 * 0x28)->_3B2C, (a0 * 0x28)->_3B1E, (a0 * 0x28)->_3B20);
    sub_8A32();
    ax = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    r3 = sub_4749((a0 * 0x28)->_3B38);
    ax = r3 + 1;
    if ((r3 + 1) != 0) goto L_3762;
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    bx->_3B3A = 1;
    bx->_3B36 = 4;
    goto L_3762;
L_372E:
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    l0 = a0 * 0x28;
    if (bx->_3B3A == 0) goto L_3748;
    bx->_3B3A--;
    goto L_3762;
L_3748:
    sub_39A9(a0);
    r4 = sub_689F();
    ax = r4;
    goto L_3762;
L_3755:
    if (ax == 4) goto L_372E;
    if (ax != 1) goto L_3762;
    goto L_3699;
L_3762:
    return;
}

/* 3767 */
sub_3767(a0)
{
    /* locals 6 bytes */
    l4 = 0x100;
    l2 = 0;
L_3777:
    if (l2 >= 6) goto L_3790;
    ax = a0 & l4;
    if ((a0 & l4) == 0) goto L_3788;
    r1 = sub_8A32();
    ax = r1;
L_3788:
    l4 = l4 << 1;
    l2++;
    goto L_3777;
L_3790:
    return;
}

/* 3795 */
sub_3795(a0, a1)
{
    /* locals 12 bytes */
    la = 0x100;
    l8 = 0;
L_37A5:
    ax = l8;
    if (l8 >= 6) goto L_3810;
    if ((a1 & la) == 0) goto L_3808;
    dx = HIMUL(l8 * 0x28);
    si = l8 * 0x28;
    l2 = l8 * 0x28;
    if (((a0 * 0x28)->_3B2A) != ((l8 * 0x28)->_3B2A)) goto L_3808;
    if (si->_3B3C != 0) goto L_3808;
    bx = 0x28;
    dx = HIMUL(a0 * 0x28);
    if (((a0 * 0x28)->_3B3C) != 0) goto L_3808;
    l2 = l8 * bx;
    ax = l8 * bx;
    dx = HIMUL(l8 * bx);
    r1 = sub_55BD((l8 * bx)->_3B2A);
    l2->_3B2A = r1;
L_3808:
    la = la << 1;
    l8++;
    goto L_37A5;
L_3810:
    return;
}

/* 3815 */
sub_3815(a0, a1, a2)
{
    /* locals 6 bytes */
    l4 = 0;
    ax = a0;
    goto L_394C;
L_3826:
    ax = a1;
    if (a1 < 0xe) goto L_3831;
    goto L_395A;
L_3831:
    ax = ax + 1;
    r1 = sub_7207(ax + 1, a2);
    if ((r1 & 0x2000) == 0) goto L_3843;
    goto L_395A;
L_3843:
    ax = a1 + 1;
    r2 = sub_7207(a1 + 1, a2);
    if ((r2 & 1) == 0) goto L_3868;
    r3 = sub_7207(a1, a2);
    if ((r3 & 0x10) == 0) goto L_3868;
    goto L_395A;
L_3868:
    l4 = 1;
    goto L_395A;
L_3870:
    ax = a1;
    if (a1 > 0) goto L_387A;
    goto L_395A;
L_387A:
    ax = ax - 1;
    r4 = sub_7207(ax - 1, a2);
    if ((r4 & 0x2000) == 0) goto L_388C;
    goto L_395A;
L_388C:
    ax = a1 - 1;
    r5 = sub_7207(a1 - 1, a2);
    if ((r5 & 0x10) == 0) goto L_38B1;
    r6 = sub_7207(a1, a2);
    if ((r6 & 1) == 0) goto L_38B1;
    goto L_395A;
L_38B1:
    l4 = 1;
    goto L_395A;
L_38B9:
    ax = a2;
    if (a2 > 0) goto L_38C3;
    goto L_395A;
L_38C3:
    ax = ax - 1;
    r7 = sub_7207(a1, ax - 1);
    if ((r7 & 0x2000) == 0) goto L_38D5;
    goto L_395A;
L_38D5:
    ax = a2 - 1;
    r8 = sub_7207(a1, a2 - 1);
    if ((r8 & 0x800) == 0) goto L_38F7;
    r9 = sub_7207(a1, a2);
    if ((r9 & 0x40) != 0) goto L_395A;
L_38F7:
    l4 = 1;
    goto L_395A;
L_38FE:
    ax = a2;
    if (a2 >= 9) goto L_395A;
    ax = ax + 1;
    r10 = sub_7207(a1, ax + 1);
    if ((r10 & 0x2000) != 0) goto L_395A;
    ax = a2 + 1;
    r11 = sub_7207(a1, a2 + 1);
    if ((r11 & 0x40) == 0) goto L_3937;
    r12 = sub_7207(a1, a2);
    if ((r12 & 0x800) != 0) goto L_395A;
L_3937:
    l4 = 1;
    goto L_395A;
L_394C:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_395A;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_3826;
    case 1: goto L_395A;
    case 2: goto L_38B9;
    case 3: goto L_395A;
    case 4: goto L_3870;
    case 5: goto L_395A;
    case 6: goto L_38FE;
    default: goto L_395A;
    }
L_395A:
    return l4;
}

/* 3962 */
sub_3962(a0)
{
    /* locals 6 bytes */
    l4 = 0;
L_396D:
    ax = l4;
    if (l4 >= 6) goto L_39A4;
    bx = ax * 0x28;
    dx = HIMUL(ax * 0x28);
    l0 = ax * 0x28;
    if (((ax * 0x28)->_3B22) != a0) goto L_399F;
    if (bx->_3B2A != 2) goto L_399F;
    dx = HIMUL(l4 * 0x28);
    (l4 * 0x28)->_3B2A = 6;
L_399F:
    l4++;
    goto L_396D;
L_39A4:
    return;
}

/* 39A9 */
sub_39A9(a0)
{
    /* locals 4 bytes */
    ax = 0x28 * a0;
    dx = HIMUL(0x28 * a0);
    si = 0x28 * a0;
    l0 = 0x28 * a0;
    if (si->_3B1C == 0) goto L_39E2;
    si->_3B1C = 0;
    si->_3B30 = 0;
    sub_07D3(a0 + 8);
    r1 = sub_55B5();
    ax = r1;
    if (r1 == 0) goto L_39E2;
    g_3C10++;
L_39E2:
    return;
}

/* 39E7 */
sub_39E7(a0, a1)
{
    /* locals 8 bytes */
    l6 = 0x100;
    l4 = 0;
L_39F7:
    ax = l4;
    if (l4 >= 6) goto L_3A3B;
    if ((a1 & l6) == 0) goto L_3A33;
    l0 = ax * 0x28;
    ax = ax * 0x28;
    dx = HIMUL(ax * 0x28);
    r1 = sub_4730(a0);
    if (l0->_3B20 < r1) goto L_3A33;
    sub_3A7C(l4, 1, a0);
L_3A33:
    l6 = l6 << 1;
    l4++;
    goto L_39F7;
L_3A3B:
    return;
}

/* 3A40 */
sub_3A40(a0)
{
    /* locals 8 bytes */
    l4 = 0x100;
    l2 = 0;
    l6 = 0;
L_3A53:
    if (l2 >= 6) goto L_3A74;
    if ((a0 & l4) == 0) goto L_3A6C;
    sub_39A9(l2);
    l6++;
L_3A6C:
    l4 = l4 << 1;
    l2++;
    goto L_3A53;
L_3A74:
    return l6;
}

/* 3A7C */
sub_3A7C(a0, a1, a2)
{
    /* locals 4 bytes */
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    bx->_3B30 = 0;
    bx->_3B36 = a1;
    ax = a2;
    bx->_3B38 = a2;
    return ax;
}

/* 3AA5 */
sub_3AA5()
{
    /* locals 2 bytes */
    r1 = sub_3ABB();
    return (r1 + g_3C10) - g_3C0E;
}

/* 3ABB */
sub_3ABB()
{
    /* locals 6 bytes */
    l2 = 0;
    l4 = 0;
L_3AC9:
    ax = l2;
    if (l2 >= 6) goto L_3AE7;
    dx = HIMUL(ax * 0x28);
    if (((ax * 0x28)->_3B1C) == 0) goto L_3AE2;
    l4++;
L_3AE2:
    l2++;
    goto L_3AC9;
L_3AE7:
    return l4;
}

/* 3AEF */
sub_3AEF(a0)
{
    /* locals 4 bytes */
    if (a0 <= 6) goto L_3B00;
    a0 = 6;
L_3B00:
    l2 = 0;
L_3B05:
    ax = l2;
    if (l2 >= a0) goto L_3B21;
    if (ax == 0) goto L_3B1C;
    dx = HIMUL(ax * 0x28);
    (ax * 0x28)->_3B2E++;
L_3B1C:
    l2++;
    goto L_3B05;
L_3B21:
    return;
}

/* 3B26 */
sub_3B26()
{
    g_3C0C = 1;
    return;
}

/* 3B31 */
sub_3B31()
{
    /* locals 22 bytes */
    g_3FDA = 0;
    r1 = sub_8A8D();
    bx = 0x96 - (r1 * 0xa);
    dx = HIMUL(r1 * 0xa);
    la = 1;
    g_3FDC = bx;
L_3B53:
    ax = la;
    if (la >= 8) goto L_3B6D;
    dx = HIMUL(ax * 0x28);
    (ax * 0x28)->_3EAE = 0;
    la++;
    goto L_3B53;
L_3B6D:
    la = 1;
    l10 = 0;
L_3B77:
    if (l10 < 0xf) goto L_3B80;
    goto L_3C25;
L_3B80:
    l12 = 0;
L_3B85:
    if (l12 < 0xa) goto L_3B8E;
    goto L_3C1F;
L_3B8E:
    r2 = sub_8A65();
    ax = r2;
    r3 = sub_8001(l10, l12, r2);
    ax = r3;
    if (r3 != 0x42) goto L_3C19;
    if (la >= 8) goto L_3C19;
    ax = 0x28 * la;
    si = 0x28 * la;
    si->_3EAE = 1;
    si->_3EB0 = 0;
    si->_3EB2 = 0;
    si->_3EA6 = -1;
    si->_3EA8 = 0;
    si->_3EAA = 0xf;
    si->_3EAC = 1;
    l0 = ax;
    lc = (0x14 * l10) + 0xc;
    ax = (0x12 * l12) + 0x12;
    dx = HIMUL(0x12 * l12);
    si->_3E9A = lc;
    si->_3E9C = ax;
    si->_3E9E = l10;
    si->_3EA0 = l12;
    si->_3EA2 = 0;
    si->_3EA4 = 0;
    la++;
    le = ax;
L_3C19:
    l12++;
    goto L_3B85;
L_3C1F:
    l10++;
    goto L_3B77;
L_3C25:
    la = 1;
L_3C2A:
    if (la >= 8) goto L_3C8E;
    l14 = 0;
L_3C35:
    if (l14 >= 0x14) goto L_3C89;
    r4 = sub_8B45();
    if (r4 != 0) goto L_3C64;
    ax = la * 0x28;
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    cx = l14 << 1;
    l0 = la * 0x28;
    ax = (ax + cx)->_3E9A;
    (bx + cx)->_3C1A = (ax + cx)->_3E9A;
    goto L_3C84;
L_3C64:
    ax = la * 0x28;
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    cx = l14 << 1;
    l0 = la * 0x28;
    ax = (ax + cx)->_3E9A;
    (bx + cx)->_3D5A = (ax + cx)->_3E9A;
L_3C84:
    l14++;
    goto L_3C35;
L_3C89:
    la++;
    goto L_3C2A;
L_3C8E:
    return;
}

/* 3C93 */
sub_3C93()
{
    /* locals 14 bytes */
    la = 1;
L_3C9E:
    if (la < 8) goto L_3CA7;
    goto L_3D2A;
L_3CA7:
    lc = 0;
L_3CAC:
    if (lc >= 0x14) goto L_3D00;
    r1 = sub_8B45();
    if (r1 != 0) goto L_3CDB;
    ax = la * 0x28;
    bx = la * 0x28;
    cx = lc << 1;
    l0 = la * 0x28;
    (bx + cx)->_3E9A = (ax + cx)->_3C1A;
    goto L_3CFB;
L_3CDB:
    ax = la * 0x28;
    bx = la * 0x28;
    cx = lc << 1;
    l0 = la * 0x28;
    (bx + cx)->_3E9A = (ax + cx)->_3D5A;
L_3CFB:
    lc++;
    goto L_3CAC;
L_3D00:
    ax = la * 0x28;
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    l0 = la * 0x28;
    if (bx->_3EAE == 0) goto L_3D24;
    r2 = sub_07B1(la, bx->_3E9A, bx->_3E9C);
    ax = r2;
L_3D24:
    la++;
    goto L_3C9E;
L_3D2A:
    return;
}

/* 3D2F */
sub_3D2F()
{
    /* locals 14 bytes */
    sub_7441();
    la = 1;
L_3D3D:
    ax = la;
    if (la < 8) goto L_3D48;
    goto L_3E28;
L_3D48:
    bx = ax * 0x28;
    l0 = ax * 0x28;
    if (((ax * 0x28)->_3E9E) != 7) goto L_3D60;
    if (bx->_3EA0 == 9) goto L_3DA7;
L_3D60:
    bx = la * 0x28;
    l0 = la * 0x28;
    if (bx->_3EA2 != 0) goto L_3DA7;
    if (bx->_3EA4 != 0) goto L_3DA7;
    bx = la * 0x28;
    l0 = la * 0x28;
    if (bx->_3EB0 != 0) goto L_3DA7;
    if (bx->_3EB2 != 0) goto L_3DA7;
    dx = HIMUL(la * 0x28);
    if (((la * 0x28)->_3EA8) == 0) goto L_3DC9;
L_3DA7:
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    l0 = la * 0x28;
    if (bx->_3EAE == 0) goto L_3DC9;
    bx->_3EAE = 0;
    sub_07D3(la);
L_3DC9:
    lc = 0;
L_3DCE:
    if (lc >= 0x14) goto L_3E22;
    r1 = sub_8B45();
    if (r1 != 0) goto L_3DFD;
    ax = la * 0x28;
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    cx = lc << 1;
    l0 = la * 0x28;
    (bx + cx)->_3C1A = (ax + cx)->_3E9A;
    goto L_3E1D;
L_3DFD:
    ax = la * 0x28;
    bx = la * 0x28;
    dx = HIMUL(la * 0x28);
    cx = lc << 1;
    l0 = la * 0x28;
    (bx + cx)->_3D5A = (ax + cx)->_3E9A;
L_3E1D:
    lc++;
    goto L_3DCE;
L_3E22:
    la++;
    goto L_3D3D;
L_3E28:
    return;
}

/* 3E2D */
sub_3E2D()
{
    /* locals 16 bytes */
    l6 = 1;
L_3E38:
    ax = l6;
    if (l6 < 8) goto L_3E43;
    goto L_3F6F;
L_3E43:
    bx = ax * 0x28;
    dx = HIMUL(ax * 0x28);
    l0 = ax * 0x28;
    if (bx->_3EAE != 0) goto L_3E57;
    goto L_3F69;
L_3E57:
    if (bx->_3EB0 != 0) goto L_3E61;
    goto L_3F61;
L_3E61:
    if (bx->_3EB0 != 1) goto L_3E8C;
    sub_7497();
    sub_1E9D(l6, 4, (l6 * 0x28)->_3E9A, (l6 * 0x28)->_3E9C);
    sub_8A32();
L_3E8C:
    bx = l6 * 0x28;
    l0 = l6 * 0x28;
    if (((l6 * 0x28)->_3EB0) != 3) goto L_3EB7;
    sub_1E9D(l6, 5, bx->_3E9A, bx->_3E9C);
    sub_8A32();
L_3EB7:
    bx = l6 * 0x28;
    l0 = l6 * 0x28;
    if (((l6 * 0x28)->_3EB0) != 5) goto L_3EE2;
    sub_1E9D(l6, 6, bx->_3E9A, bx->_3E9C);
    sub_8A32();
L_3EE2:
    bx = l6 * 0x28;
    bx->_3EB0++;
    if (bx->_3EB0 != g_3FDC) goto L_3F04;
    sub_4703(l6);
    goto L_3F69;
L_3F04:
    bx = l6 * 0x28;
    dx = HIMUL(l6 * 0x28);
    l0 = l6 * 0x28;
    if (((l6 * 0x28)->_3EA0) >= 9) goto L_3F69;
    if (bx->_3EB0 >= (g_3FDC - 0xa)) goto L_3F69;
    ax = (l6 * 0x28)->_3EA0;
    cx = (l6 * 0x28)->_3E9E;
    la = (l6 * 0x28)->_3EA0;
    l8 = cx;
    ax = ax + 1;
    dx = HIMUL(l6 * 0x28);
    r1 = sub_7207(cx, ax + 1);
    if ((r1 & 0x2000) != 0) goto L_3F69;
    dx = HIMUL(l6 * 0x28);
    (l6 * 0x28)->_3EB0 = g_3FDC - 0xa;
    goto L_3F69;
L_3F61:
    sub_3FED(l6);
L_3F69:
    l6++;
    goto L_3E38;
L_3F6F:
    l6 = 1;
    le = 1;
    lc = 1;
L_3F7B:
    ax = l6;
    if (l6 >= 8) goto L_3FD6;
    bx = ax * 0x28;
    l0 = ax * 0x28;
    if (((ax * 0x28)->_3EA6) != 6) goto L_3FA0;
    if (bx->_3EAE == 0) goto L_3FA0;
    lc = 0;
L_3FA0:
    bx = l6 * 0x28;
    dx = HIMUL(l6 * 0x28);
    l0 = l6 * 0x28;
    if (bx->_3EA8 == 0) goto L_3FD1;
    if (bx->_3EA6 == 6) goto L_3FD1;
    dx = HIMUL(l6 * 0x28);
    if (((l6 * 0x28)->_3EAE) == 0) goto L_3FD1;
    le = 0;
L_3FD1:
    l6++;
    goto L_3F7B;
L_3FD6:
    if (lc == 0) goto L_3FDF;
    r2 = sub_7441();
    ax = r2;
L_3FDF:
    if (le == 0) goto L_3FE8;
    r3 = sub_7564(?, ?, ?, ?, ?, ?, ?, ?);
    return r3;
}

/* 3FED */
sub_3FED(a0)
{
    /* locals 18 bytes */
    bx = a0 * 0x28;
    dx = (a0 * 0x28)->_3E9E;
    l4 = (a0 * 0x28)->_3E9A;
    l8 = bx->_3EA2;
    la = bx->_3E9C;
    lc = bx->_3EA0;
    le = bx->_3EA4;
    l6 = dx;
    ax = bx->_3EA6;
    goto L_423F;
L_402E:
    if (la < 0xb4) goto L_4038;
    goto L_4150;
L_4038:
    if (l8 == 0) goto L_4041;
    goto L_4150;
L_4041:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (bx->_3EA8 != 0) goto L_4058;
    goto L_4111;
L_4058:
    if (bx->_3EAA != 0) goto L_406B;
    bx->_3EA6 = 6;
    sub_7430();
    goto L_4253;
L_406B:
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    bx->_3EAA--;
    ax = bx->_3EAA / 8;
    dx = bx->_3EAA % 8;
    l10 = bx->_3EAA % 8;
    goto L_4100;
L_4088:
    sub_1E9D(a0, 1, l4, la);
    sub_8A32();
    sub_7559();
    goto L_4253;
L_40A3:
    sub_1E9D(a0, 0, l4, la);
    sub_8A32();
    sub_7559();
    goto L_4253;
L_40BD:
    sub_1E9D(a0, 2, l4, la);
    sub_8A32();
    sub_7559();
    goto L_4253;
L_40D8:
    sub_1E9D(a0, 0, l4, la);
    sub_8A32();
    sub_7559();
    goto L_4253;
L_4100:
    si = dx;
    if ((unsigned)dx >= (unsigned)7) goto L_410E;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_4088;
    case 1: goto L_410E;
    case 2: goto L_40A3;
    case 3: goto L_410E;
    case 4: goto L_40BD;
    case 5: goto L_410E;
    case 6: goto L_40D8;
    default: goto L_410E;
    }
L_410E:
    goto L_4253;
L_4111:
    ax = lc + 1;
    r1 = sub_7207(l6, lc + 1);
    if ((r1 & 0xfdf) != 0xfdf) goto L_4129;
    goto L_4253;
L_4129:
    ax = lc + 1;
    r2 = sub_5602(l6, lc + 1);
    if (r2 == 0) goto L_413D;
    goto L_4253;
L_413D:
    (a0 * 0x28)->_3EA8 = 1;
    goto L_4253;
L_4150:
    bx = a0 * 0x28;
    bx->_3EAA = 0xf;
    bx->_3EA8 = 0;
    goto L_4253;
L_4169:
    if (l8 != 0) goto L_41B4;
    if (la >= 0xb4) goto L_41B4;
    ax = lc + 1;
    r3 = sub_7207(l6, lc + 1);
    if ((r3 & 0xfdf) == 0xfdf) goto L_41AC;
    bx = a0 * 0x28;
    bx->_3EA6 = 6;
    bx->_3EAA = 0;
    sub_7430(6);
    goto L_41B4;
L_41AC:
    sub_4296(a0);
L_41B4:
    if (l8 == 0) goto L_41BD;
    goto L_4253;
L_41BD:
    if (la >= 0xb4) goto L_41C7;
    goto L_4253;
L_41C7:
    sub_4296(a0);
    goto L_4253;
L_41D2:
    if (le != 0) goto L_41E6;
    (a0 * 0x28)->_3EB2++;
L_41E6:
    if (la < 0xb4) goto L_41F7;
    sub_4296(a0);
    goto L_421A;
L_41F7:
    ax = lc + 1;
    r4 = sub_7207(l6, lc + 1);
    if ((r4 & 0xfdf) != 0xfdf) goto L_421A;
    if (le != 0) goto L_421A;
    sub_4296(a0);
L_421A:
    sub_3962((a0 * 0x28)->_3E9E);
    goto L_4253;
L_423F:
    si = 0xc;
L_4242:
    if (ax != (cs:WORD[si + 0x422f])) goto L_424E;
    switch (ax) {   /* value table */
    case 6: goto L_41D2;
    case 0: goto L_4169;
    case 4: goto L_4169;
    case -1: goto L_402E;
    default: goto L_4253;
    }
L_424E:
    si = si - 4;
    if ((si - 4) >= 0) goto L_4242;
L_4253:
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3EA6) == -1) goto L_4291;
    if (bx->_3EA6 == 6) goto L_427B;
    if (g_3FDA == 0) goto L_427B;
    g_3FDA--;
    goto L_4291;
L_427B:
    ax = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    r5 = sub_433B(a0, (a0 * 0x28)->_3EA6);
    ax = r5;
L_4291:
    return;
}

/* 4296 */
sub_4296(a0)
{
    /* locals 14 bytes */
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (((a0 * 0x28)->_3EA6) != 6) goto L_42C9;
    if (bx->_3EB2 <= 1) goto L_42C9;
    (a0 * 0x28)->_3EB0 = 1;
    goto L_42D9;
L_42C9:
    (a0 * 0x28)->_3EB2 = 0;
L_42D9:
    bx = a0 * 0x28;
    bx->_3EA6 = -1;
    bx->_3EAA = 0xf;
    bx->_3EA8 = 0;
    r1 = sub_1E9D(a0, 0, bx->_3E9A, bx->_3E9C);
    lc = r1;
    ax = r1;
    r2 = sub_8A32();
    ax = r2;
    la = 2;
    l8 = 1;
L_4318:
    if (l8 >= 8) goto L_4336;
    ax = la & lc;
    if ((la & lc) == 0) goto L_432E;
    r3 = sub_4703(l8);
    ax = r3;
L_432E:
    la = la << 1;
    l8++;
    goto L_4318;
L_4336:
    return;
}

/* 433B */
sub_433B(a0, a1)
{
    /* locals 34 bytes */
    l20 = 1;
    bx = a0 * 0x28;
    cx = (a0 * 0x28)->_3E9A;
    l12 = (a0 * 0x28)->_3E9E;
    l16 = bx->_3EA2;
    l10 = bx->_3E9C;
    l14 = bx->_3EA0;
    dx = bx->_3EA4;
    l1a = cx;
    le = cx;
    l1c = l10;
    l18 = dx;
    if (bx->_3EB0 == 0) goto L_439A;
    sub_4853(a0);
    return 1;
L_439A:
    dx = HIMUL(a0 * 0x28);
    if (((a0 * 0x28)->_3EA6) != 6) goto L_4406;
    ax = a1;
    if (a1 == 4) goto L_43B7;
    if (ax != 0) goto L_4406;
L_43B7:
    r1 = sub_1E9D(a0, 3, le, l10);
    l1e = r1;
    sub_8A32();
    if ((l1e & 1) == 0) goto L_43EB;
    r2 = sub_5658();
    if (r2 < l10) goto L_43EB;
    sub_5668(1, a0);
L_43EB:
    if ((l1e & 0x3f00) == 0) goto L_43FE;
    sub_39E7(a0, l1e);
L_43FE:
    return 1;
L_4406:
    if (le != 0x124) goto L_4413;
    if (a1 == 0) goto L_4438;
L_4413:
    if (le != 0xc) goto L_441F;
    if (a1 == 4) goto L_4438;
L_441F:
    if (l10 != 0xb4) goto L_442C;
    if (a1 == 6) goto L_4438;
L_442C:
    if (l10 != 0x12) goto L_443D;
    if (a1 != 2) goto L_443D;
L_4438:
    l20 = 0;
L_443D:
    if (l20 != 0) goto L_4446;
    goto L_4664;
L_4446:
    ax = a1;
    goto L_44B7;
L_444B:
    le += 4;
    goto L_44C6;
L_4451:
    le -= 4;
    goto L_44C6;
L_4457:
    bx = a0 * 0x28;
    l0 = a0 * 0x28;
    if (bx->_3EAC == 0) goto L_448D;
    bx->_3EAC = 0;
    sub_2334(le, l10);
    sub_225C(le, l10 + 0x15);
    goto L_4498;
L_448D:
    sub_22E8(le, l10);
L_4498:
    sub_6DFE(le, l10, a1);
    sub_5AE0(l12, l14);
    l10 += 6;
    goto L_44C6;
L_44B7:
    if (ax == 6) goto L_4457;
    if (ax == 4) goto L_4451;
    if (ax == 0) goto L_444B;
L_44C6:
    ax = a1;
    goto L_45B4;
L_44CC:
    r3 = sub_1E9D(a0, 3, le, l10);
    l1e = r3;
    sub_8A32();
    if ((l1e & 1) == 0) goto L_4500;
    r4 = sub_5658();
    if (r4 < l10) goto L_4500;
    sub_5668(1, a0);
L_4500:
    if ((l1e & 0x3f00) != 0) goto L_450B;
    goto L_45CC;
L_450B:
    sub_39E7(a0, l1e);
    goto L_45CC;
L_4519:
    bx = a0 * 0x28;
    bx->_3EAA = 0xf;
    bx->_3EA8 = 0;
    r5 = sub_1E9D(a0, 0, le, l10);
    l1e = r5;
    sub_8A32();
    g_3FDA = 1;
    if ((l1e & 0xfe) == 0) goto L_4584;
    r6 = sub_466C(a1, l1e);
    if (r6 != 0) goto L_4584;
    bx = l1c;
    le = l1a;
    l10 = bx;
    sub_1E9D(a0, 0, l1a, l1c);
    sub_8A32();
    l20 = 0;
L_4584:
    ax = l1e;
    if (l1e & 1) goto L_4591;
    if ((ax & 0x3f00) == 0) goto L_45CC;
L_4591:
    bx = l1c;
    le = l1a;
    l10 = bx;
    sub_1E9D(a0, 0, l1a, l1c);
    sub_8A32();
    l20 = 0;
    goto L_45CC;
L_45B4:
    if (ax != 0) goto L_45BC;
    goto L_4519;
L_45BC:
    if (ax != 4) goto L_45C4;
    goto L_4519;
L_45C4:
    if (ax != 6) goto L_45CC;
    goto L_44CC;
L_45CC:
    if (l20 == 0) goto L_45E5;
    (a0 * 0x28)->_3EA6 = a1;
    goto L_4601;
L_45E5:
    l0 = a0 * 0x28;
    ax = a0 * 0x28;
    r7 = sub_55BD(a1);
    l0->_3EA6 = r7;
L_4601:
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    cx = le;
    bx->_3E9A = le;
    dx = l10;
    bx->_3E9C = l10;
    cx = cx - 0xc;
    l0 = ax;
    ax = cx;
    l4 = cx;
    l2 = bx;
    dx = ax % 0x14;
    l2->_3E9E = ax / 0x14;
    ax = l10 - 0x12;
    bx = l0;
    l8 = l10 - 0x12;
    dx = ax % 0x12;
    bx->_3EA0 = ax / 0x12;
    dx = l4 % 0x14;
    bx->_3EA2 = l4 % 0x14;
    dx = l8 % 0x12;
    bx->_3EA4 = l8 % 0x12;
L_4664:
    return l20;
}

/* 466C */
sub_466C(a0, a1)
{
    /* locals 8 bytes */
    l6 = 2;
    l4 = 1;
    l2 = 1;
L_4680:
    if (l4 >= 8) goto L_46AA;
    if ((a1 & l6) == 0) goto L_46A2;
    r1 = sub_433B(l4, a0);
    if (r1 != 0) goto L_46A2;
    l2 = 0;
L_46A2:
    l6 = l6 << 1;
    l4++;
    goto L_4680;
L_46AA:
    return l2;
}

/* 46B2 */
sub_46B2(a0)
{
    /* locals 8 bytes */
    l6 = 2;
    l4 = 1;
    l2 = 1;
L_46C6:
    ax = l4;
    if (l4 >= 8) goto L_46FB;
    if ((a0 & l6) == 0) goto L_46F3;
    dx = HIMUL(ax * 0x28);
    if (((ax * 0x28)->_3EB0) == 0) goto L_46EE;
    sub_4853(l4);
    goto L_46F3;
L_46EE:
    l2 = 0;
L_46F3:
    l6 = l6 << 1;
    l4++;
    goto L_46C6;
L_46FB:
    return l2;
}

/* 4703 */
sub_4703(a0)
{
    /* locals 4 bytes */
    ax = a0 * 0x28;
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    l0 = a0 * 0x28;
    if (bx->_3EAE == 0) goto L_472B;
    bx->_3EAE = 0;
    r1 = sub_07D3(a0);
    ax = r1;
L_472B:
    return;
}

/* 4730 */
sub_4730(a0)
{
    /* locals 2 bytes */
    return (a0 * 0x28)->_3E9C;
}

/* 4749 */
sub_4749(a0)
{
    /* locals 4 bytes */
    bx = a0 * 0x28;
    dx = HIMUL(a0 * 0x28);
    l0 = a0 * 0x28;
    if (bx->_3EAE == 0) goto L_476C;
    return bx->_3EA6;
L_476C:
    return -1;
}

/* 4774 */
sub_4774()
{
    /* locals 8 bytes */
    l4 = 2;
    l6 = 0;
    l2 = 1;
L_4789:
    ax = l2;
    if (l2 >= 8) goto L_47AD;
    dx = HIMUL(ax * 0x28);
    if (((ax * 0x28)->_3EAE) == 0) goto L_47A5;
    l6 |= l4;
L_47A5:
    l4 = l4 << 1;
    l2++;
    goto L_4789;
L_47AD:
    return l6;
}

/* 47B5 */
sub_47B5(a0)
{
    /* locals 6 bytes */
    l4 = 2;
    l2 = 1;
L_47C5:
    ax = l2;
    if (l2 >= 8) goto L_47F3;
    dx = HIMUL(ax * 0x28);
    if (((ax * 0x28)->_3EAE) == 0) goto L_47EB;
    if ((a0 & l4) == 0) goto L_47EB;
    sub_4703(l2);
L_47EB:
    l4 = l4 << 1;
    l2++;
    goto L_47C5;
L_47F3:
    return;
}

/* 47F8 */
sub_47F8()
{
    /* locals 10 bytes */
    l8 = 0;
    l4 = 1;
L_4808:
    ax = l4;
    if (l4 >= 8) goto L_484B;
    bx = ax * 0x28;
    dx = HIMUL(ax * 0x28);
    l0 = ax * 0x28;
    if (bx->_3EAE == 0) goto L_4846;
    if (bx->_3EB0 >= 0xa) goto L_4846;
    bx = l4 * 0x28;
    dx = HIMUL(l4 * 0x28);
    l0 = l4 * 0x28;
    if (bx->_3EB0 != 0) goto L_4843;
    if (bx->_3EA8 == 0) goto L_4846;
L_4843:
    l8++;
L_4846:
    l4++;
    goto L_4808;
L_484B:
    return l8;
}

/* 4853 */
sub_4853(a0)
{
    /* locals 10 bytes */
    r1 = sub_1E9D(a0, 6, (a0 * 0x28)->_3E9A, (a0 * 0x28)->_3E9C);
    l8 = r1;
    sub_8A32();
    if ((l8 & 1) == 0) goto L_4890;
    sub_68C9();
    sub_7807();
    sub_569B();
    goto L_4893;
L_4890:
    sub_3B26();
L_4893:
    r2 = sub_4703(a0);
    return r2;
}

/* 48A0 */
sub_48A0()
{
    /* locals 2 bytes */
    g_3FE4 = 9;
    g_3FEC = 4;
    g_3FEA = 4;
    g_3FE2 = 7;
    g_3FDE = (7 * 0x14) + 0xc;
    g_3FE0 = (g_3FE4 * 0x12) + 0x12;
    g_3FF4 = 1;
    g_4002 = 1;
    g_3FF2 = 1;
    g_400A = 0;
    g_3FF0 = 0;
    g_3FE8 = 0;
    g_3FE6 = 0;
    g_3FEE = 0;
    dx = HIMUL(g_3FE4 * 0x12);
    sub_07B1(0, g_3FDE, (g_3FE4 * 0x12) + 0x12);
    g_3FF6 = 1;
    g_4016 = 0;
    g_4012 = 0;
    g_4010 = 0;
    g_0663 = 0;
    g_4000 = 0;
    g_3FF8 = 0;
    return 0;
}

/* 4926 */
sub_4926()
{
    r1 = sub_07D3(0);
    ax = r1;
    g_3FF4 = 0;
    return ax;
}

/* 4939 */
sub_4939()
{
    /* locals 2 bytes */
    if (g_4000 == 0) goto L_494B;
    sub_4E66();
    goto L_494E;
L_494B:
    sub_4A3E();
L_494E:
    if (g_3FF4 == 0) goto L_499B;
    if (g_3FF2 == 0) goto L_4998;
    if (g_3FF0 == 0) goto L_4993;
    if (g_3FF6 == 0) goto L_4976;
    if (g_3FF8 != 0) goto L_4976;
    ax = 1;
    goto L_4978;
L_4976:
    ax = 0;
L_4978:
    sub_263F(g_3FEA, g_3FDE, g_3FE0, ax);
    sub_8A32();
    g_3FF0--;
    goto L_499B;
L_4993:
    sub_4F07();
    goto L_499B;
L_4998:
    sub_5218();
L_499B:
    if (g_4012 == 0) goto L_4A11;
    if (g_3FF2 == 0) goto L_4A11;
    ax = g_400E;
    if (g_400E == 0) goto L_4A02;
    ax = ax - 1;
    g_400E = ax - 1;
    if (g_400C != 0) goto L_49C0;
    if (ax >= 0x14) goto L_4A11;
L_49C0:
    g_400C--;
    ax = g_400E & 1;
    if ((g_400E & 1) == 0) goto L_49D9;
    ASM("int 0xf1");
    sub_054B(ax);
    sub_7646();
    goto L_49E5;
L_49D9:
    sub_054B(1);
    sub_7646();
L_49E5:
    if (g_400C != 0) goto L_4A11;
    sub_7A70(0);
    sub_7651();
    sub_054B(1);
    goto L_4A11;
L_4A02:
    sub_5562();
    sub_7651();
    sub_7A70(1);
L_4A11:
    if (g_4012 == 0) goto L_4A2E;
    if (g_3FF2 != 0) goto L_4A2E;
    sub_5562();
    sub_7651();
    sub_7A70(1);
L_4A2E:
    ax = g_4016;
    if (g_4016 <= 0) goto L_4A39;
    g_4016--;
L_4A39:
    return;
}

/* 4A3E */
sub_4A3E()
{
    /* locals 14 bytes */
    if (g_3FF6 != 0) goto L_4A4E;
    goto L_4B14;
L_4A4E:
    ax = g_3FF8;
    if (g_3FF8 == 0) goto L_4A5C;
    g_3FF8--;
    goto L_4E61;
L_4A5C:
    r1 = sub_5DD8();
    ax = r1;
    if (r1 != 0) goto L_4A66;
    goto L_4E61;
L_4A66:
    r2 = sub_5660();
    ax = r2;
    if (r2 != 0) goto L_4A70;
    goto L_4E61;
L_4A70:
    r3 = sub_8A8D();
    ax = (r3 * 3) + 0x3c;
    g_3FF6 = 0;
    g_3FF8 = ax;
    ax = g_3FEE;
    goto L_4AE9;
L_4A89:
    bx = g_3FE0 + 4;
    g_3FFA = g_3FDE + 8;
    g_3FFC = bx;
    goto L_4AF7;
L_4A9F:
    bx = g_3FE0 + 4;
    g_3FFA = g_3FDE;
    g_3FFC = bx;
    goto L_4AF7;
L_4AB2:
    bx = g_3FE0;
    g_3FFA = g_3FDE + 4;
    g_3FFC = bx;
    goto L_4AF7;
L_4AC5:
    bx = g_3FE0 + 8;
    g_3FFA = g_3FDE + 4;
    g_3FFC = bx;
    goto L_4AF7;
L_4AE9:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_4AF7;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_4A89;
    case 1: goto L_4AF7;
    case 2: goto L_4AB2;
    case 3: goto L_4AF7;
    case 4: goto L_4A9F;
    case 5: goto L_4AF7;
    case 6: goto L_4AC5;
    default: goto L_4AF7;
    }
L_4AF7:
    g_3FFE = g_3FEE;
    sub_07B1(0xf, g_3FFA, g_3FFC);
    r4 = sub_7571();
    ax = r4;
    goto L_4E61;
L_4B14:
    ax = g_3FFE;
    goto L_4CE2;
L_4B1A:
    g_3FFA += 8;
    ax = g_3FFC + 4;
    r5 = sub_56A6(g_3FFA, g_3FFC + 4);
    lc = r5;
    ax = r5;
    r6 = sub_56A6(g_3FFA + 4, g_3FFC + 4);
    lc |= r6;
    goto L_4CF0;
L_4B4D:
    g_3FFA -= 8;
    ax = g_3FFC + 4;
    r7 = sub_56A6(g_3FFA, g_3FFC + 4);
    lc = r7;
    ax = r7;
    r8 = sub_56A6(g_3FFA + 4, g_3FFC + 4);
    lc |= r8;
    goto L_4CF0;
L_4B80:
    g_3FFC -= 7;
    ax = g_3FFA + 4;
    r9 = sub_56A6(g_3FFA + 4, g_3FFC);
    lc = r9 & 0xc0;
    ax = r9 & 0xc0;
    r10 = sub_56A6(g_3FFA + 4, g_3FFC + 1);
    lc |= r10 & 0xc0;
    ax = g_3FFA + 4;
    r11 = sub_56A6(g_3FFA + 4, (g_3FFC + 1) + 1);
    lc |= r11 & 0xc0;
    ax = g_3FFA + 4;
    r12 = sub_56A6(g_3FFA + 4, g_3FFC + 3);
    lc |= r12 & 0xc0;
    ax = g_3FFA + 4;
    r13 = sub_56A6(g_3FFA + 4, g_3FFC + 4);
    lc |= r13 & 0xc0;
    ax = g_3FFA + 4;
    r14 = sub_56A6(g_3FFA + 4, g_3FFC + 5);
    lc |= r14 & 0xc0;
    ax = g_3FFA + 4;
    r15 = sub_56A6(g_3FFA + 4, g_3FFC + 6);
    lc |= r15 & 0xc0;
    goto L_4CF0;
L_4C38:
    g_3FFC += 7;
    r16 = sub_56A6(g_3FFA, g_3FFC);
    lc = r16 & 3;
    ax = r16 & 3;
    r17 = sub_56A6(g_3FFA, g_3FFC + 1);
    lc |= r17 & 3;
    ax = (g_3FFC + 1) + 1;
    r18 = sub_56A6(g_3FFA, (g_3FFC + 1) + 1);
    lc |= r18 & 3;
    ax = g_3FFC + 3;
    r19 = sub_56A6(g_3FFA, g_3FFC + 3);
    lc |= r19 & 3;
    ax = g_3FFC + 4;
    r20 = sub_56A6(g_3FFA, g_3FFC + 4);
    lc |= r20 & 3;
    ax = g_3FFC + 5;
    r21 = sub_56A6(g_3FFA, g_3FFC + 5);
    lc |= r21 & 3;
    ax = g_3FFC + 6;
    r22 = sub_56A6(g_3FFA, g_3FFC + 6);
    lc |= r22 & 3;
    goto L_4CF0;
L_4CE2:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_4CF0;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_4B1A;
    case 1: goto L_4CF0;
    case 2: goto L_4B80;
    case 3: goto L_4CF0;
    case 4: goto L_4B4D;
    case 5: goto L_4CF0;
    case 6: goto L_4C38;
    default: goto L_4CF0;
    }
L_4CF0:
    r23 = sub_24C6(g_3FFA, g_3FFC, 0);
    l6 = r23;
    sub_8A32();
    if ((l6 & 0x3f00) == 0) goto L_4D3F;
    l8 = 0x100;
    la = 0;
L_4D18:
    if (la >= 6) goto L_4D3F;
    if ((l6 & l8) == 0) goto L_4D37;
    sub_39A9(la);
    sub_689F();
    g_4000 = 1;
L_4D37:
    l8 = l8 << 1;
    la++;
    goto L_4D18;
L_4D3F:
    if ((l6 & 0x40fe) == 0) goto L_4D4D;
    g_4000 = 1;
L_4D4D:
    ax = g_3FFE;
    goto L_4E53;
L_4D53:
    if (g_3FFA <= 0x128) goto L_4D64;
    g_4000 = 1;
    goto L_4E61;
L_4D64:
    if (lc != 0) goto L_4D6D;
    goto L_4E61;
L_4D6D:
    if (l6 == 0) goto L_4D76;
    goto L_4E61;
L_4D76:
    g_4000 = 1;
    g_3FFA -= 8;
    r24 = sub_24C6(g_3FFA, g_3FFC, 0);
    ax = r24;
    goto L_4E61;
L_4D94:
    if (g_3FFA >= 0x10) goto L_4DA4;
    g_4000 = 1;
    goto L_4E61;
L_4DA4:
    if (lc != 0) goto L_4DAD;
    goto L_4E61;
L_4DAD:
    if (l6 == 0) goto L_4DB6;
    goto L_4E61;
L_4DB6:
    g_4000 = 1;
    g_3FFA += 8;
    r25 = sub_24C6(g_3FFA, g_3FFC, 0);
    ax = r25;
    goto L_4E61;
L_4DD4:
    if (g_3FFC >= 0x15) goto L_4DE3;
    g_4000 = 1;
    goto L_4E61;
L_4DE3:
    if (lc == 0) goto L_4E61;
    if (l6 != 0) goto L_4E61;
    g_4000 = 1;
    g_3FFC += 7;
    r26 = sub_24C6(g_3FFA, g_3FFC, 0);
    ax = r26;
    goto L_4E61;
L_4E0C:
    if (g_3FFC <= 0xb7) goto L_4E1C;
    g_4000 = 1;
    goto L_4E61;
L_4E1C:
    if (lc == 0) goto L_4E61;
    if (l6 != 0) goto L_4E61;
    g_4000 = 1;
    g_3FFC -= 7;
    r27 = sub_24C6(g_3FFA, g_3FFC, 0);
    ax = r27;
    goto L_4E61;
L_4E53:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_4E61;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_4D53;
    case 1: goto L_4E61;
    case 2: goto L_4DD4;
    case 3: goto L_4E61;
    case 4: goto L_4D94;
    case 5: goto L_4E61;
    case 6: goto L_4E0C;
    default: goto L_4E61;
    }
L_4E61:
    return;
}

/* 4E66 */
sub_4E66()
{
    ax = g_4000;
    goto L_4ED0;
L_4E6E:
    sub_75E6();
    sub_24C6(g_3FFA, g_3FFC, 1);
    r1 = sub_8A32();
    ax = r1;
    g_4000 = 2;
    goto L_4EE1;
L_4E8D:
    sub_24C6(g_3FFA, g_3FFC, 2);
    r2 = sub_8A32();
    ax = r2;
    g_4000 = 3;
    goto L_4EE1;
L_4EA9:
    sub_24C6(g_3FFA, g_3FFC, 3);
    r3 = sub_8A32();
    ax = r3;
    g_4000 = 4;
    goto L_4EE1;
L_4EC5:
    r4 = sub_4EE3();
    ax = r4;
    g_4000 = 0;
    goto L_4EE1;
L_4ED0:
    if (ax == 3) goto L_4EA9;
    if (ax == 2) goto L_4E8D;
    if (ax == 1) goto L_4E6E;
    goto L_4EC5;
L_4EE1:
    return;
}

/* 4EE3 */
sub_4EE3()
{
    /* locals 2 bytes */
    if (g_3FF6 != 0) goto L_4F02;
    g_3FF6 = 1;
    sub_07D3(0xf);
    r1 = sub_7582(?);
    return r1;
}

/* 4F07 */
sub_4F07()
{
    /* locals 26 bytes */
    sub_5BB9();
    r1 = sub_5D71();
    ax = r1;
    le = r1;
    goto L_4F4E;
L_4F18:
    g_3FEC = 2;
    goto L_4F5E;
L_4F20:
    g_3FEC = 6;
    goto L_4F5E;
L_4F28:
    g_3FEC = 0;
    goto L_4F5E;
L_4F30:
    g_3FEC = 4;
    goto L_4F5E;
L_4F38:
    g_3FEC = -1;
    goto L_4F5E;
L_4F4E:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_4F5C;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_4F28;
    case 1: goto L_4F5C;
    case 2: goto L_4F18;
    case 3: goto L_4F5C;
    case 4: goto L_4F30;
    case 5: goto L_4F5C;
    case 6: goto L_4F20;
    default: goto L_4F5C;
    }
L_4F5C:
    goto L_4F38;
L_4F5E:
    if (g_3FE6 != 0) goto L_4F7B;
    ax = g_3FEC;
    if (g_3FEC == 2) goto L_4F72;
    if (ax != 6) goto L_4F7B;
L_4F72:
    ax = g_3FEC;
    g_3FEE = g_3FEC;
    g_3FEA = ax;
L_4F7B:
    if (g_3FE8 != 0) goto L_4F97;
    ax = g_3FEC;
    if (g_3FEC == 4) goto L_4F8E;
    if (ax != 0) goto L_4F97;
L_4F8E:
    ax = g_3FEC;
    g_3FEE = g_3FEC;
    g_3FEA = ax;
L_4F97:
    if (le != -1) goto L_4FA5;
    g_3FEA = -1;
    goto L_4FAB;
L_4FA5:
    g_3FEA = g_3FEE;
L_4FAB:
    if (g_3FDE != 0x124) goto L_4FBA;
    if (g_3FEA == 0) goto L_4FE5;
L_4FBA:
    if (g_3FDE != 0xc) goto L_4FC8;
    if (g_3FEA == 4) goto L_4FE5;
L_4FC8:
    if (g_3FE0 != 0xb4) goto L_4FD7;
    if (g_3FEA == 6) goto L_4FE5;
L_4FD7:
    if (g_3FE0 != 0x12) goto L_4FEB;
    if (g_3FEA != 2) goto L_4FEB;
L_4FE5:
    g_3FEA = -1;
L_4FEB:
    ax = g_3FDE;
    bx = g_3FE0;
    l12 = g_3FDE;
    l14 = bx;
    if (g_3FEA == -1) goto L_500A;
    sub_6DFE(ax, bx, g_3FEA);
L_500A:
    ax = g_3FEA;
    goto L_506D;
L_500F:
    sub_21CC(g_3FDE, g_3FE0);
    g_3FDE += 4;
    goto L_507B;
L_5023:
    sub_2214(g_3FDE, g_3FE0);
    g_3FDE -= 4;
    goto L_507B;
L_5037:
    sub_225C(g_3FDE, g_3FE0);
    g_3FE0 -= 3;
    goto L_507B;
L_504B:
    sub_22A2(g_3FDE, g_3FE0);
    g_3FE0 += 3;
    goto L_507B;
L_506D:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_507B;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_500F;
    case 1: goto L_507B;
    case 2: goto L_5037;
    case 3: goto L_507B;
    case 4: goto L_5023;
    case 5: goto L_507B;
    case 6: goto L_504B;
    default: goto L_507B;
    }
L_507B:
    ax = g_3FDE - 0xc;
    l0 = g_3FDE - 0xc;
    bx = g_3FE0 - 0x12;
    dx = ax % 0x14;
    l2 = ax / 0x14;
    ax = bx;
    l4 = bx;
    dx = ax % 0x12;
    l6 = ax / 0x12;
    dx = l0 % 0x14;
    l8 = l0 % 0x14;
    ax = bx / 0x12;
    r2 = sub_57F1(l2, l6, l8, bx % 0x12, g_3FEA);
    ax = r2;
    l10 = r2;
    if (ax == 0) goto L_50E5;
    sub_68AD();
    sub_76CC();
    sub_76F7(g_4016);
    g_4016 = 9;
L_50E5:
    if (g_3FF6 == 0) goto L_50F8;
    if (g_3FF8 != 0) goto L_50F8;
    ax = 1;
    goto L_50FA;
L_50F8:
    ax = 0;
L_50FA:
    r3 = sub_263F(g_3FEE, g_3FDE, g_3FE0, ax);
    l10 = r3;
    sub_8A32();
    l0 = l10 & 0xfe;
    ax = l10 & 0xfe;
    r4 = sub_4774();
    if ((l0 & r4) == 0) goto L_51A0;
    ax = g_3FEA;
    if (g_3FEA == 0) goto L_5131;
    if (ax != 4) goto L_5146;
L_5131:
    r5 = sub_466C(g_3FEA, l10);
    ax = r5;
    g_3FF0++;
    l16 = ax;
    goto L_5157;
L_5146:
    r6 = sub_46B2(l10);
    if (r6 != 0) goto L_5157;
    l16 = 0;
L_5157:
    if (l16 != 0) goto L_51A0;
    bx = l14;
    g_3FDE = l12;
    g_3FE0 = bx;
    if (g_3FF6 == 0) goto L_517D;
    if (g_3FF8 != 0) goto L_517D;
    ax = 1;
    goto L_517F;
L_517D:
    ax = 0;
L_517F:
    sub_263F(g_3FEA, g_3FDE, g_3FE0, ax);
    sub_8A32();
    r7 = sub_55BD(g_3FEA);
    g_3FEE = r7;
L_51A0:
    if ((l10 & 0x3f00) == 0) goto L_51CB;
    r8 = sub_55B5();
    if (r8 == 0) goto L_51CB;
    r9 = sub_3A40(l10);
    l18 = r9;
L_51BA:
    if (l18 == 0) goto L_51CB;
    sub_7891();
    sub_5598();
    l18--;
    goto L_51BA;
L_51CB:
    if ((l10 & 0x4000) == 0) goto L_51D9;
    sub_68D7();
    sub_5528();
L_51D9:
    ax = g_3FDE - 0xc;
    l0 = g_3FDE - 0xc;
    dx = ax % 0x14;
    g_3FE2 = ax / 0x14;
    bx = g_3FE0 - 0x12;
    dx = l0 % 0x14;
    g_3FE6 = l0 % 0x14;
    ax = bx;
    l0 = bx;
    dx = ax % 0x12;
    g_3FE4 = ax / 0x12;
    ax = bx / 0x12;
    dx = bx % 0x12;
    g_3FE8 = bx % 0x12;
    return ax;
}

/* 5218 */
sub_5218()
{
    /* locals 4 bytes */
    ax = g_4002;
    goto L_54F8;
L_5224:
    r1 = sub_4730(g_4004);
    if ((r1 + 6) <= g_3FE0) goto L_5245;
    r2 = sub_4730(g_4004);
    g_3FE0 = r2 + 6;
L_5245:
    sub_263F(0xf, g_3FDE, g_3FE0, 0);
    sub_8A32();
    r3 = sub_4749(g_4004);
    ax = r3 + 1;
    if ((r3 + 1) == 0) goto L_526B;
    goto L_550B;
L_526B:
    r4 = sub_7933();
    ax = r4;
    g_4008 = 5;
    g_4002 = 2;
    g_4006 = 0;
    g_3FE0 -= 6;
    goto L_550B;
L_5288:
    ax = g_4008;
    if (g_4008 == 0) goto L_5296;
    g_4008--;
    goto L_550B;
L_5296:
    ax = g_4006;
    goto L_538D;
L_529C:
    sub_7A70(2);
    r5 = sub_263F(0xe, g_3FDE, g_3FE0, 0);
    l2 = r5;
    sub_8A32();
    ax = l2 & 0x3f00;
    if ((l2 & 0x3f00) == 0) goto L_52CF;
    r6 = sub_3A40(l2);
    ax = r6;
L_52CF:
    g_4006 = 1;
    g_4008 = 2;
    goto L_550B;
L_52DE:
    sub_263F(0xd, g_3FDE, g_3FE0, 0);
    sub_8A32();
    g_4008 = 2;
    g_4006 = 2;
    ax = 2;
    goto L_550B;
L_5301:
    sub_263F(0xc, g_3FDE, g_3FE0, 0);
    r7 = sub_8A32();
    ax = r7;
    g_4006 = 3;
    g_4008 = 2;
    goto L_550B;
L_5327:
    sub_263F(0xb, g_3FDE, g_3FE0, 0);
    r8 = sub_8A32();
    ax = r8;
    g_4006 = 4;
    g_4008 = 2;
    goto L_550B;
L_534D:
    sub_263F(0xa, g_3FDE, g_3FE0, 0);
    r9 = sub_8A32();
    ax = r9;
    g_4002 = 4;
    if (g_0669 == 0) goto L_537A;
    g_4008 = 0x3c;
    goto L_550B;
L_537A:
    g_4008 = 0xa;
    goto L_550B;
L_538D:
    si = ax;
    if ((unsigned)ax >= (unsigned)5) goto L_539B;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_529C;
    case 1: goto L_52DE;
    case 2: goto L_5301;
    case 3: goto L_5327;
    case 4: goto L_534D;
    default: goto L_539B;
    }
L_539B:
    goto L_550B;
L_539E:
    g_4002 = 5;
    g_4006 = 0;
    g_4008 = 0;
    ax = 0;
    goto L_550B;
L_53AF:
    ax = g_4006;
    goto L_54C6;
L_53B5:
    sub_263F(0xf, g_3FDE, g_3FE0 - 3, 0);
    sub_8A32();
    g_4006 = 1;
    r10 = sub_7933();
    ax = r10;
    goto L_550B;
L_53DB:
    sub_263F(0xf, g_3FDE, g_3FE0 - 5, 0);
    r11 = sub_8A32();
    ax = r11;
    g_4006 = 2;
    goto L_550B;
L_53FE:
    sub_263F(0xf, g_3FDE, g_3FE0 - 6, 0);
    r12 = sub_8A32();
    ax = r12;
    g_4006 = 3;
    goto L_550B;
L_5421:
    sub_263F(0xf, g_3FDE, g_3FE0 - 6, 0);
    r13 = sub_8A32();
    ax = r13;
    g_4006 = 4;
    goto L_550B;
L_5444:
    sub_263F(0xf, g_3FDE, g_3FE0 - 5, 0);
    r14 = sub_8A32();
    ax = r14;
    g_4006 = 5;
    goto L_550B;
L_5467:
    sub_263F(0xf, g_3FDE, g_3FE0 - 3, 0);
    r15 = sub_8A32();
    ax = r15;
    g_4006 = 6;
    goto L_550B;
L_548A:
    sub_263F(0xf, g_3FDE, g_3FE0, 0);
    sub_7A63();
    r16 = sub_8A32();
    ax = r16;
    g_4008 = 5;
    g_4006 = 0;
    g_4002 = 2;
    goto L_550B;
L_54C6:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_54D4;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_53B5;
    case 1: goto L_53DB;
    case 2: goto L_53FE;
    case 3: goto L_5421;
    case 4: goto L_5444;
    case 5: goto L_5467;
    case 6: goto L_548A;
    default: goto L_54D4;
    }
L_54D4:
    goto L_550B;
L_54D6:
    ax = g_4008;
    if (g_4008 == 0) goto L_54E3;
    g_4008--;
    goto L_550B;
L_54E3:
    r17 = sub_8B2A(1);
    ax = r17;
    goto L_550B;
L_54F8:
    si = ax - 1;
    if (?jb(ax - 1)) goto L_550B;
    if ((unsigned)si >= (unsigned)5) goto L_550B;
    si = si << 1;
    switch (si) {   /* si = (value - 1) * 2 */
    case 1: goto L_5224;
    case 2: goto L_5288;
    case 3: goto L_539E;
    case 4: goto L_54D6;
    case 5: goto L_53AF;
    default: goto L_550B;
    }
L_550B:
    return;
}

/* 5510 */
sub_5510()
{
    g_4010 = 1;
    r1 = sub_260E(0x124, 0x12);
    return r1;
}

/* 5528 */
sub_5528()
{
    /* locals 2 bytes */
    g_4012 = 1;
    sub_5575();
    sub_054B(1);
    r1 = sub_8A8D();
    ax = r1 * 0x14;
    bx = 0xfa - (r1 * 0x14);
    dx = HIMUL(r1 * 0x14);
    g_400C = 0x14;
    g_4014 = 1;
    g_400E = bx;
    return ax;
}

/* 5562 */
sub_5562()
{
    g_4012 = 0;
    r1 = sub_054B(0);
    return r1;
}

/* 5575 */
sub_5575()
{
    if (g_4010 == 0) goto L_558E;
    g_4010 = 0;
    sub_07D3(0xe);
L_558E:
    r1 = sub_054B(0);
    return r1;
}

/* 5598 */
sub_5598()
{
    /* locals 2 bytes */
    ax = g_4014 * 0xc8;
    dx = HIMUL(g_4014 * 0xc8);
    r1 = sub_5FA1(g_4014 * 0xc8);
    ax = r1;
    g_4014 = g_4014 << 1;
    return ax;
}

/* 55B5 */
sub_55B5()
{
    return g_4012;
}

/* 55BD */
sub_55BD(a0)
{
    ax = a0;
    goto L_55EF;
L_55C5:
    a0 = 4;
    goto L_55FD;
L_55CC:
    a0 = 0;
    goto L_55FD;
L_55D3:
    a0 = 6;
    goto L_55FD;
L_55DA:
    a0 = 2;
    goto L_55FD;
L_55EF:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_55FD;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_55C5;
    case 1: goto L_55FD;
    case 2: goto L_55D3;
    case 3: goto L_55FD;
    case 4: goto L_55CC;
    case 5: goto L_55FD;
    case 6: goto L_55DA;
    default: goto L_55FD;
    }
L_55FD:
    return a0;
}

/* 5602 */
sub_5602(a0, a1)
{
    /* locals 4 bytes */
    ax = g_3FEA;
    if (g_3FEA == 2) goto L_5615;
    if (ax != 6) goto L_5649;
L_5615:
    dx = (g_3FDE - 0xc) % 0x14;
    if (((g_3FDE - 0xc) / 0x14) != a0) goto L_5649;
    ax = (g_3FE0 - 0x12) / 0x12;
    bx = a1;
    dx = (g_3FE0 - 0x12) % 0x12;
    l0 = (g_3FE0 - 0x12) / 0x12;
    if (a1 == ((g_3FE0 - 0x12) / 0x12)) goto L_5641;
    if ((ax + 1) != bx) goto L_5649;
L_5641:
    return 1;
L_5649:
    return 0;
}

/* 5650 */
sub_5650()
{
    return g_3FDE;
}

/* 5658 */
sub_5658()
{
    return g_3FE0;
}

/* 5660 */
sub_5660()
{
    return g_3FF2;
}

/* 5668 */
sub_5668(a0, a1)
{
    /* locals 2 bytes */
    ax = g_4002;
    if (g_4002 == 2) goto L_5696;
    if (ax == 4) goto L_5696;
    if (ax == 3) goto L_5696;
    sub_7A63();
    g_3FF2 = 0;
    ax = a0;
    bx = a1;
    g_4002 = a0;
    g_4004 = bx;
L_5696:
    return;
}

/* 569B */
sub_569B()
{
    g_3FF0 = 0;
    return;
}

/* 56A6 */
sub_56A6(a0, a1)
{
    /* locals 6 bytes */
    l2 = (a1 & 0xfe) * 0x28;
    if ((a1 & 1) == 0) goto L_56C8;
    l2 += 0x2000;
L_56C8:
    l2 += (a0 >> 1) >> 1;
    g_0674 = -18432;
    ax = (a0 >> 1) >> 1;
    r1 = sub_117B(l2);
    ax = r1;
    l4 = r1;
    return ax;
}

/* 56E8 */
sub_56E8()
{
    /* locals 10 bytes */
    r1 = sub_8B45();
    ax = r1;
    if (r1 != 0) goto L_56FD;
    g_40AE = 1;
    goto L_5703;
L_56FD:
    g_40AE = 2;
L_5703:
    l6 = 0;
L_5708:
    if (l6 >= 0xf) goto L_5772;
    l8 = 0;
L_5713:
    if (l8 >= 0xa) goto L_576D;
    r2 = sub_8A65();
    ax = r2;
    r3 = sub_8001(l6, l8, r2);
    if (r3 != 0x43) goto L_574A;
    ax = ((uint8_t)(((l8 * 0xf) + l6)->b4018)) | g_40AE;
    dx = HIMUL(l8 * 0xf);
    ((l8 * 0xf) + l6)->b4018 = LO(((uint8_t)(((l8 * 0xf) + l6)->b4018)) | g_40AE);
    goto L_5768;
L_574A:
    ax = ~g_40AE;
    dx = HIMUL(l8 * 0xf);
    ((l8 * 0xf) + l6)->b4018 = LO(((uint8_t)(((l8 * 0xf) + l6)->b4018)) & (~g_40AE));
L_5768:
    l8++;
    goto L_5713;
L_576D:
    l6++;
    goto L_5708;
L_5772:
    return;
}

/* 5777 */
sub_5777()
{
    /* locals 8 bytes */
    r1 = sub_8B45();
    ax = r1;
    if (r1 != 0) goto L_578C;
    g_40AE = 1;
    goto L_5792;
L_578C:
    g_40AE = 2;
L_5792:
    l4 = 0;
L_5797:
    if (l4 >= 0xf) goto L_57EC;
    l6 = 0;
L_57A2:
    ax = l6;
    if (l6 >= 0xa) goto L_57E7;
    ax = l4;
    dx = HIMUL(0xf * l6);
    bx = ((uint8_t)(((0xf * l6) + l4)->b4018)) & g_40AE;
    if ((((uint8_t)(((0xf * l6) + l4)->b4018)) & g_40AE) == 0) goto L_57E2;
    l0 = (ax * 0x14) + 0xc;
    dx = HIMUL(l6 * 0x12);
    sub_208A(l0, (l6 * 0x12) + 0x15);
L_57E2:
    l6++;
    goto L_57A2;
L_57E7:
    l4++;
    goto L_5797;
L_57EC:
    return;
}

/* 57F1 */
sub_57F1(a0, a1, a2, a3, a4)
{
    /* locals 8 bytes */
    l6 = 0;
    ax = a4;
    goto L_5A7E;
L_5802:
    if (a2 == 0) goto L_580B;
    a0++;
L_580B:
    ax = a0;
    dx = HIMUL(0xf * a1);
    if ((((uint8_t)(((0xf * a1) + a0)->b4018)) & g_40AE) != 0) goto L_5827;
    goto L_5A8C;
L_5827:
    if (a2 != 8) goto L_584F;
    l0 = (ax * 0x14) + 0xc;
    sub_208A(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
L_584F:
    if (a2 == 0xc) goto L_5858;
    goto L_5A8C;
L_5858:
    l0 = (a0 * 0x14) + 0xc;
    sub_20C0(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
    l6 = 1;
    dx = HIMUL(a1 * 0xf);
    ((a1 * 0xf) + a0)->b4018 = LO(((uint8_t)(((a1 * 0xf) + a0)->b4018)) & (~g_40AE));
    goto L_5A8C;
L_58A3:
    ax = a0;
    dx = HIMUL(0xf * a1);
    if ((((uint8_t)(((0xf * a1) + a0)->b4018)) & g_40AE) != 0) goto L_58BF;
    goto L_5A8C;
L_58BF:
    if (a2 != 0x10) goto L_58E7;
    l0 = (ax * 0x14) + 0xc;
    sub_208A(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
L_58E7:
    if (a2 == 0xc) goto L_58F0;
    goto L_5A8C;
L_58F0:
    l0 = (a0 * 0x14) + 0xc;
    sub_20C0(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
    l6 = 1;
    dx = HIMUL(a1 * 0xf);
    ((a1 * 0xf) + a0)->b4018 = LO(((uint8_t)(((a1 * 0xf) + a0)->b4018)) & (~g_40AE));
    goto L_5A8C;
L_593B:
    ax = a0;
    dx = HIMUL(0xf * a1);
    if ((((uint8_t)(((0xf * a1) + a0)->b4018)) & g_40AE) != 0) goto L_5957;
    goto L_5A8C;
L_5957:
    if (a3 != 0xc) goto L_597F;
    l0 = (ax * 0x14) + 0xc;
    sub_208A(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
L_597F:
    if (a3 == 9) goto L_5988;
    goto L_5A8C;
L_5988:
    l0 = (a0 * 0x14) + 0xc;
    sub_20C0(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
    l6 = 1;
    dx = HIMUL(a1 * 0xf);
    ((a1 * 0xf) + a0)->b4018 = LO(((uint8_t)(((a1 * 0xf) + a0)->b4018)) & (~g_40AE));
    goto L_5A8C;
L_59D3:
    if (a3 == 0) goto L_59DC;
    a1++;
L_59DC:
    ax = a0;
    dx = HIMUL(0xf * a1);
    if ((((uint8_t)(((0xf * a1) + a0)->b4018)) & g_40AE) != 0) goto L_59F8;
    goto L_5A8C;
L_59F8:
    if (a3 != 6) goto L_5A20;
    l0 = (ax * 0x14) + 0xc;
    sub_208A(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
L_5A20:
    if (a3 != 9) goto L_5A8C;
    l0 = (a0 * 0x14) + 0xc;
    sub_20C0(l0, (a1 * 0x12) + 0x15);
    sub_8A32();
    l6 = 1;
    dx = HIMUL(a1 * 0xf);
    ((a1 * 0xf) + a0)->b4018 = LO(((uint8_t)(((a1 * 0xf) + a0)->b4018)) & (~g_40AE));
    goto L_5A8C;
L_5A7E:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_5A8C;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_5802;
    case 1: goto L_5A8C;
    case 2: goto L_593B;
    case 3: goto L_5A8C;
    case 4: goto L_58A3;
    case 5: goto L_5A8C;
    case 6: goto L_59D3;
    default: goto L_5A8C;
    }
L_5A8C:
    return l6;
}

/* 5A94 */
sub_5A94()
{
    /* locals 8 bytes */
    l2 = 0;
    l6 = 0;
L_5AA2:
    if (l2 >= 0xf) goto L_5AD8;
    l4 = 0;
L_5AAD:
    ax = l4;
    if (l4 >= 0xa) goto L_5AD3;
    dx = HIMUL(ax * 0xf);
    if ((((uint8_t)(((ax * 0xf) + l2)->b4018)) & g_40AE) == 0) goto L_5ACE;
    l6++;
L_5ACE:
    l4++;
    goto L_5AAD;
L_5AD3:
    l2++;
    goto L_5AA2;
L_5AD8:
    return l6;
}

/* 5AE0 */
sub_5AE0(a0, a1)
{
    /* locals 6 bytes */
    ax = 0xf * a1;
    si = 0xf * a1;
    bx = a0;
    l0 = 0xf * a1;
    dx = g_40AE;
    if ((((uint8_t)((si + bx)->b4027)) & g_40AE) == 0) goto L_5B3A;
    (ax + bx)->b4027 = LO(((uint8_t)((ax + bx)->b4027)) & (~dx));
    bx = a1 + 1;
    l0 = (bx * 0x14) + 0xc;
    dx = HIMUL(bx * 0x12);
    ax = (bx * 0x12) + 0x15;
    r1 = sub_20C0(l0, (bx * 0x12) + 0x15);
    ax = r1;
L_5B3A:
    return;
}

/* 5B3F */
sub_5B3F()
{
    /* locals 6 bytes */
    g_40BA = 1;
    g_065B = -1;
    g_0659 = -1;
    l4 = 0;
    g_40BC = 0;
    ax = -1;
L_5B5D:
    if (l4 >= 0xa) goto L_5BB4;
    sub_8DE8(0x201, 0);
    r1 = sub_8DDD(0x201);
    if ((r1 & 3) != 0) goto L_5B83;
    g_40BA = 0;
L_5B83:
    l2 = 0;
L_5B88:
    r2 = sub_8DDD(0x201);
    ax = r2 & 3;
    if ((r2 & 3) == 0) goto L_5BA2;
    if (l2 >= 0xff) goto L_5BA2;
    l2++;
    goto L_5B88;
L_5BA2:
    if (l2 <= 0xfa) goto L_5BAF;
    g_40BA = 0;
L_5BAF:
    l4++;
    goto L_5B5D;
L_5BB4:
    return;
}

/* 5BB9 */
sub_5BB9()
{
    /* locals 4 bytes */
    ax = g_065B;
    bx = g_0659;
    g_40B0 = g_065B;
    if (g_0659 == -1) goto L_5BD2;
    g_40B0 = bx;
L_5BD2:
    g_065B = -1;
    if (g_0661 != 0) goto L_5BE6;
    if (g_0663 == 0) goto L_5BEE;
L_5BE6:
    g_40BC = 1;
    goto L_5BF4;
L_5BEE:
    g_40BC = 0;
L_5BF4:
    g_0663 = 0;
    if (g_40BA == 0) goto L_5C59;
    sub_8A32();
    sub_8A32();
    l2 = 0;
    g_40C0 = 0;
    g_40BE = 0;
L_5C12:
    if (l2 >= 4) goto L_5C2E;
    sub_0DBB();
    g_40BE += g_066B;
    g_40C0 += g_066D;
    l2++;
    goto L_5C12;
L_5C2E:
    ax = (g_40BE >> 1) >> 1;
    bx = (g_40C0 >> 1) >> 1;
    g_066B = (g_40BE >> 1) >> 1;
    g_066D = bx;
    if (g_066F == 0) goto L_5C53;
    g_40BC = 1;
    goto L_5C59;
L_5C53:
    g_40BC = 0;
L_5C59:
    return;
}

/* 5C5E */
sub_5C5E()
{
    /* locals 8 bytes */
    l4 = 0;
    if (g_40BA == 0) goto L_5C7F;
    r1 = sub_0DBB();
    ax = r1;
    if (g_066F == 0) goto L_5C7F;
    l4 = 1;
L_5C7F:
    ax = (uint8_t)(BYTE(g_0658));
    l0 = (uint8_t)(BYTE(g_0658));
    if (((uint8_t)(BYTE(g_0658))) == 0) goto L_5CA8;
    ax = ax & 0x80;
    if ((ax & 0x80) != 0) goto L_5CA8;
    if ((((uint8_t)(BYTE(g_0658))) - 1) == 0) goto L_5CA8;
    l4 = 1;
    g_40BA = 0;
    BYTE(g_0658) = 0;
L_5CA8:
    if (l4 != 0) goto L_5CB5;
    return 0;
L_5CB5:
    if (g_40BA != 0) goto L_5CBF;
    goto L_5D69;
L_5CBF:
    l6 = 0;
    g_40C0 = 0;
    g_40BE = 0;
L_5CCA:
    if (l6 >= 0x32) goto L_5CE6;
    sub_0DBB();
    g_40BE += g_066B;
    g_40C0 += g_066D;
    l6++;
    goto L_5CCA;
L_5CE6:
    dx = g_40BE % 0x32;
    g_066B = g_40BE / 0x32;
    bx = g_066B - 0x23;
    dx = g_40C0 % 0x32;
    g_066D = g_40C0 / 0x32;
    g_40B2 = bx;
    if ((g_066B - 0x23) >= 0) goto L_5D0E;
    g_40B2 = 0;
L_5D0E:
    g_40B2 += 0xa;
    g_40B4 = g_066D - 0x23;
    if ((g_066D - 0x23) >= 0) goto L_5D24;
    g_40B4 = 0;
L_5D24:
    g_40B4 += 0xa;
    g_40B6 = g_066B + 0x23;
    if ((g_066B + 0x23) <= 0xff) goto L_5D3D;
    g_40B6 = 0xff;
L_5D3D:
    g_40B6 -= 0xa;
    g_40B8 = g_066D + 0x23;
    if ((g_066D + 0x23) <= 0xff) goto L_5D56;
    g_40B8 = 0xff;
L_5D56:
    g_40B8 -= 0xa;
    bx = g_066D;
    g_40BE = g_066B;
    g_40C0 = bx;
L_5D69:
    return 1;
}

/* 5D71 */
sub_5D71()
{
    /* locals 4 bytes */
    l2 = g_40B0;
    if (g_40BA == 0) goto L_5DD0;
    l2 = -1;
    if (g_066B >= g_40B2) goto L_5D97;
    l2 = 4;
L_5D97:
    if (g_066B <= g_40B6) goto L_5DA5;
    l2 = 0;
L_5DA5:
    ax = g_066B;
    if (g_066B < g_40B2) goto L_5DD0;
    if (ax > g_40B6) goto L_5DD0;
    if (g_066D >= g_40B4) goto L_5DC2;
    l2 = 2;
L_5DC2:
    if (g_066D <= g_40B8) goto L_5DD0;
    l2 = 6;
L_5DD0:
    return l2;
}

/* 5DD8 */
sub_5DD8()
{
    return g_40BC;
}

/* 5DE0 */
sub_5DE0()
{
    r1 = sub_5FA1(0);
    return r1;
}

/* 5DED */
sub_5DED()
{
    /* locals 12 bytes */
    sub_028F();
    sub_5EB1();
    l8 = 1;
    l6 = 1;
    ax = 1;
L_5E02:
    if (l8 >= 0xb) goto L_5E71;
    la = 0;
L_5E0D:
    ax = la;
    if (la >= 3) goto L_5E31;
    al = l6->b46;
    ((l8 << 2) + ax)->b4134 = al;
    l6++;
    la++;
    goto L_5E0D;
L_5E31:
    l6 += 2;
    la = 0;
L_5E3A:
    ax = la;
    if (la >= 6) goto L_5E58;
    al = l6->b46;
    la->b40D6 = al;
    l6++;
    la++;
    goto L_5E3A;
L_5E58:
    r1 = sub_69C3(0x40d6, (l8 << 2) + 0x4108);
    ax = r1;
    l8++;
    goto L_5E02;
L_5E71:
    ax = (uint8_t)(BYTE(g_0046));
    if (((uint8_t)(BYTE(g_0046))) == 0x73) goto L_5EAC;
    l4 = 0;
L_5E80:
    ax = l4;
    if (l4 >= 0xb) goto L_5EAC;
    ax = ax << 2;
    si = ax << 2;
    si->_410A = 0;
    si->_4108 = 0;
    sub_8D2D(ax + 0x4134, 0x4162);
    l4++;
    goto L_5E80;
L_5EAC:
    return;
}

/* 5EB1 */
sub_5EB1()
{
    /* locals 3 bytes */
    g_0674 = 0x40;
    r1 = sub_117B(0x3f);
    ax = r1 & 0xf0;
    ah = 0;
    LOB(l2) = al;
    sub_118F(0x3f, ax);
    r2 = sub_8DE8(0x3f2, 0xc);
    return r2;
}

/* 5EEA */
sub_5EEA()
{
    g_40CC = 0;
    g_40C8 = 0;
    g_40C4 = 0;
    g_40D4 = 0;
    g_40D0 = 0;
    g_40D2 = 0x3e8;
    g_40CE = 0x3e8;
    g_40CA = 0;
    g_40C6 = 0;
    g_40C2 = 0;
    return 0;
}

/* 5F1D */
sub_5F1D()
{
    /* locals 2 bytes */
    ax = l0;
    l0 = l0;
    return ax;
}

/* 5F2E */
sub_5F2E(a0)
{
    /* locals 2 bytes */
    r1 = sub_8B45();
    if (r1 != 0) goto L_5F55;
    r2 = sub_1617(g_40C6, g_40C8, 0, 0, 6, a0);
    ax = r2;
    goto L_5F9C;
L_5F55:
    bx = g_40CA;
    sub_8E23();
    if (?jge) goto L_5F81;
    r3 = sub_1617(bx, g_40CC, 0xec, 0, 6, a0);
    ax = r3;
    goto L_5F9C;
L_5F81:
    r4 = sub_1617(g_40CA, g_40CC, 0xf8, 0, 6, a0);
    ax = r4;
L_5F9C:
    return;
}

/* 5FA1 */
sub_5FA1(a0)
{
    /* locals 4 bytes */
    r1 = sub_8B45();
    if (r1 == 0) goto L_5FB1;
    goto L_6042;
L_5FB1:
    ax = a0;
    bx = 0;
    if (a0 >= 0) goto L_5FBB;
    bx = bx - 1;
L_5FBB:
    dx = g_40C8 +CARRY+ bx;
    g_40C6 = g_40C6 + ax;
    g_40C8 = dx;
    sub_8E23();
    if (?jle) goto L_5FEA;
    g_40C8 = 0;
    g_40C6 = 0;
L_5FEA:
    sub_1617(g_40C6, g_40C8, 0, 0, 6, 1);
    sub_8E23();
    if (?jge) goto L_601A;
    goto L_60FD;
L_601A:
    r2 = sub_8AF0(1);
    if (r2 >= 5) goto L_6034;
    sub_8B0C(1);
    sub_6345();
L_6034:
    g_40CE += 0x3e8;
    g_40D0 ?= 0;
    goto L_60FD;
L_6042:
    ax = a0;
    bx = 0;
    if (a0 >= 0) goto L_604C;
    bx = bx - 1;
L_604C:
    dx = g_40CC +CARRY+ bx;
    g_40CA = g_40CA + ax;
    g_40CC = dx;
    sub_8E23();
    if (?jle) goto L_607B;
    g_40CC = 0;
    g_40CA = 0;
L_607B:
    bx = g_40CA;
    sub_8E23();
    if (?jge) goto L_60A8;
    sub_1617(bx, g_40CC, 0xec, 0, 6, 1);
    goto L_60C4;
L_60A8:
    sub_1617(g_40CA, g_40CC, 0xf8, 0, 6, 1);
L_60C4:
    sub_8E23();
    if (?jle) goto L_60FD;
    r3 = sub_8AF0(2);
    if (r3 >= 5) goto L_60F2;
    sub_8B0C(2);
    sub_6345();
L_60F2:
    g_40D2 += 0x3e8;
    g_40D4 ?= 0;
L_60FD:
    sub_8A32();
    sub_8A32();
    r4 = sub_8A32(?, ?);
    return r4;
}

/* 610B */
sub_610B()
{
    /* locals 8 bytes */
    sub_5FA1(0);
    r1 = sub_8B45();
    if (r1 != 0) goto L_6130;
    bx = g_40C6;
    g_40C4 = g_40C8;
    g_40C2 = bx;
    goto L_613E;
L_6130:
    bx = g_40CA;
    g_40C4 = g_40CC;
    g_40C2 = bx;
L_613E:
    sub_8E23();
    if (?jle) goto L_61C2;
    sub_04AE(0);
    sub_62D0();
    sub_8D2D(0x4fee, 0x4166);
    r2 = sub_8B45();
    if (r2 != 0) goto L_6180;
    sub_8DF4(0x4fee, 0x416e);
    goto L_618D;
L_6180:
    sub_8DF4(0x4fee, 0x4170);
L_618D:
    sub_11A4(0x4fee, 0x6c, 0, 2);
    sub_11A4(0x4172, 0x40, 0x28, 2);
    sub_65B5();
    sub_6807();
    r3 = sub_6521();
    ax = r3;
    goto L_62CB;
L_61C2:
    sub_8A3B();
    sub_11A4(0x4183, 0x68, 0, 3);
    sub_7E7C();
    sub_7FD5(0x28);
    sub_7F36();
    l4 = 0;
    goto L_62AB;
L_62AB:
    sub_7EFF();
    sub_11A4(0x418d, 0x68, 0, 3);
    r4 = sub_0540(1);
    ax = r4;
L_62CB:
    return;
}

/* 62D0 */
sub_62D0()
{
    /* locals 2 bytes */
    sub_1617(g_40C6, g_40C8, 0, 0, 6, 3);
    r1 = sub_8B4D();
    ax = r1;
    if (r1 != 2) goto L_6340;
    bx = g_40CA;
    sub_8E23();
    if (?jge) goto L_6324;
    r2 = sub_1617(bx, g_40CC, 0xec, 0, 6, 3);
    ax = r2;
    goto L_6340;
L_6324:
    r3 = sub_1617(g_40CA, g_40CC, 0xf8, 0, 6, 3);
    ax = r3;
L_6340:
    return;
}

/* 6345 */
sub_6345()
{
    /* locals 6 bytes */
    r1 = sub_8AF0(1);
    ax = r1 - 1;
    l2 = 1;
    l4 = ax;
L_635D:
    ax = l2;
    if (l2 >= 5) goto L_639F;
    if (l4 <= 0) goto L_637F;
    sub_201A(0, (ax * 0x14) + 0x3c, 0);
    goto L_6397;
L_637F:
    sub_201A(2, (l2 * 0x14) + 0x3c, 0);
L_6397:
    l4--;
    l2++;
    goto L_635D;
L_639F:
    r2 = sub_8B4D();
    ax = r2;
    if (r2 != 2) goto L_6402;
    r3 = sub_8AF0(2);
    ax = r3 - 1;
    l2 = 1;
    l4 = ax;
L_63B9:
    ax = l2;
    if (l2 >= 5) goto L_6402;
    if (l4 <= 0) goto L_63E0;
    dx = HIMUL(ax * 0x14);
    sub_201A(1, 0xf4 - (ax * 0x14), 0);
    goto L_63FA;
L_63E0:
    dx = HIMUL(l2 * 0x14);
    sub_201A(2, 0xf4 - (l2 * 0x14), 0);
L_63FA:
    l4--;
    l2++;
    goto L_63B9;
L_6402:
    return;
}

/* 6407 */
sub_6407()
{
    /* locals 2 bytes */
    r1 = sub_8B4D();
    if ((r1 - 1) != 0) goto L_643F;
    sub_11A4(0x4197, 0xdc, 0x19, 3);
    r2 = sub_11A4(0x419b, 0xc0, 0x27, 3);
    ax = r2;
    goto L_6469;
L_643F:
    sub_11A4(0x41a4, 0xdc, 0x19, 3);
    r3 = sub_11A4(0x41a8, 0xb8, 0x27, 3);
    ax = r3;
L_6469:
    return;
}

/* 646E */
sub_646E()
{
    /* locals 6 bytes */
    r1 = sub_11A4(0x41b1, 0x10, 0x19, 3);
    ax = r1;
    l4 = 2;
    l2 = 1;
L_6493:
    if (l2 < 0xb) goto L_649C;
    goto L_651C;
L_649C:
    sub_8D2D(0x40e0, 0x41bd);
    sub_8DF4(0x40e0, (l2 << 2) + 0x4134);
    sub_8DF4(0x40e0, 0x41be);
    sub_68E5(0x40d6, (l2 << 2)->_4108, (l2 << 2)->_410A, 1);
    sub_8DF4(0x40e0, 0x40d6);
    dx = HIMUL(l2 * 0xd);
    r2 = sub_11A4(0x40e0, 0x10, (l2 * 0xd) + 0x1f, l4);
    ax = r2;
    l4 = 1;
    l2++;
    goto L_6493;
L_651C:
    return;
}

/* 6521 */
sub_6521()
{
    /* locals 6 bytes */
    sub_8D2D(0x46, 0x41c1);
    l2 = 1;
L_6539:
    if (l2 >= 0xb) goto L_65AA;
    sub_8D2D(0x40e0, 0x41bd);
    sub_8DF4(0x40e0, (l2 << 2) + 0x4134);
    sub_8DF4(0x40e0, 0x41be);
    sub_68E5(0x40d6, (l2 << 2)->_4108, (l2 << 2)->_410A, 1);
    sub_8DF4(0x40e0, 0x40d6);
    sub_8DF4(0x46, 0x40e0);
    l2++;
    goto L_6539;
L_65AA:
    sub_02B8();
    r1 = sub_5EB1(?, ?, ?);
    return r1;
}

/* 65B5 */
sub_65B5()
{
    /* locals 14 bytes */
    sub_11A4(0x41c3, 0x64, 0x46, 3);
    sub_11A4(0x41ce, 0x64, 0x5a, 3);
    sub_11A4(0x41d8, 0x80, 0x82, 3);
    sub_8D2D(0x4134, 0x4162);
    sub_7E7C();
    sub_7FD5(0x28);
    sub_7F36();
    l8 = 0;
    g_4160 = 0;
L_661E:
    if (l8 >= 3) goto L_669A;
    l6 = 0;
L_6629:
    if (l6 != 0) goto L_6669;
    if (g_4160 != 0) goto L_6669;
    ax = (l8 * 0x18) + 0x80;
    r1 = sub_674D((l8 * 0x18) + 0x80, 0x82);
    ax = r1;
    l6 = r1;
    if (l8 == 0) goto L_665C;
    if (ax != 0xe) goto L_665C;
    l8--;
L_665C:
    r2 = sub_8155(l6);
    l6 = r2;
    goto L_6629;
L_6669:
    if (l6 == 0) goto L_6695;
    sub_11E4(l6, (l8 * 0x18) + 0x80, 0x82, 3);
    l8->b4134 = LO(l6);
L_6695:
    l8++;
    goto L_661E;
L_669A:
    BYTE(g_0658) = 0;
    l6 = 0;
L_66A4:
    if (l6 >= 0x14) goto L_66B8;
    sub_66E1(0xf);
    l6++;
    goto L_66A4;
L_66B8:
    sub_7EFF();
    sub_04AE(0);
    sub_04E7(0);
    sub_054B(0);
    r3 = sub_0540(1);
    return r3;
}

/* 66E1 */
sub_66E1(a0)
{
    /* locals 9 bytes */
    LOB(l8) = 0x13;
    sub_0540(0);
    l2 = 0;
L_66F8:
    ax = l2;
    if (l2 >= a0) goto L_6748;
    r1 = sub_04E7(1);
    ax = r1;
    l6 = 0;
L_670E:
    ax = (uint8_t)(LOB(l8));
    bx = l6;
    if (l6 >= ((uint8_t)(LOB(l8)))) goto L_6722;
    l6 = bx;
    l6++;
    goto L_670E;
L_6722:
    r2 = sub_04E7(0);
    ax = r2;
    l6 = 0;
L_672F:
    ax = (uint8_t)(LOB(l8));
    bx = l6;
    if (l6 >= ((uint8_t)(LOB(l8)))) goto L_6743;
    l6 = bx;
    l6++;
    goto L_672F;
L_6743:
    l2++;
    goto L_66F8;
L_6748:
    return;
}

/* 674D */
sub_674D(a0, a1)
{
    /* locals 6 bytes */
    BYTE(g_0658) = 0;
    r1 = sub_11E4(0x5f, a0, a1, 3);
    ax = r1;
    l4 = 0;
L_6770:
    if (l4 < 0x32) goto L_6779;
    goto L_67FA;
L_6779:
    l2 = 0;
L_677E:
    if (l2 >= 0x28) goto L_67AD;
    ax = ((uint8_t)(BYTE(g_0658))) & 0x80;
    if ((((uint8_t)(BYTE(g_0658))) & 0x80) != 0) goto L_679F;
    if ((BYTE(g_0658)) == 0) goto L_679F;
    return (uint8_t)(BYTE(g_0658));
L_679F:
    r2 = sub_66E1(0xf);
    ax = r2;
    l2++;
    goto L_677E;
L_67AD:
    l2 = 0;
L_67B2:
    if (l2 >= 0x28) goto L_67F4;
    if ((((uint8_t)(BYTE(g_0658))) & 0x80) != 0) goto L_67E6;
    if ((BYTE(g_0658)) == 0) goto L_67E6;
    r3 = sub_11E4(0x5f, a0, a1, 3);
    return (uint8_t)(BYTE(g_0658));
L_67E6:
    r4 = sub_66E1(0xf);
    ax = r4;
    l2++;
    goto L_67B2;
L_67F4:
    l4++;
    goto L_6770;
L_67FA:
    g_4160 = 1;
    return 0;
}

/* 6807 */
sub_6807()
{
    /* locals 10 bytes */
    l8 = 0xa;
L_6812:
    ax = l8;
    if (l8 <= 1) goto L_6839;
    sub_8E23();
    if (?jl) goto L_6839;
    l8--;
    goto L_6812;
L_6839:
    l6 = 0xa;
L_683E:
    ax = l6;
    if (l6 <= l8) goto L_6874;
    ax = ax << 2;
    si = ax << 2;
    cx = (ax << 2)->_4104;
    si->_410A = (ax << 2)->_4106;
    si->_4108 = cx;
    l0 = ax;
    sub_8D2D(ax + 0x4134, si + 0x4130);
    l6--;
    goto L_683E;
L_6874:
    ax = l8 << 2;
    si = l8 << 2;
    cx = g_40C2;
    si->_410A = g_40C4;
    si->_4108 = cx;
    ax = ax + 0x4134;
    r1 = sub_8D2D(ax + 0x4134, 0x4134);
    return r1;
}

/* 689F */
sub_689F()
{
    r1 = sub_5FA1(0xfa);
    return r1;
}

/* 68AD */
sub_68AD()
{
    r1 = sub_5FA1(0x19);
    return r1;
}

/* 68BB */
sub_68BB()
{
    r1 = sub_5FA1(0xfa);
    return r1;
}

/* 68C9 */
sub_68C9()
{
    r1 = sub_5FA1(0x1f4);
    return r1;
}

/* 68D7 */
sub_68D7()
{
    r1 = sub_5FA1(0x3e8);
    return r1;
}

/* 68E5 */
sub_68E5(a0, a1, a2, a3)
{
    /* locals 28 bytes */
    lc = 1;
    la = -31072;
    l8 = 0;
    l6 = 0;
    sub_8D2D(a0, 0x41bd);
L_6909:
    sub_8E23();
    if (?jg) goto L_691C;
    goto L_699E;
L_691C:
    bx = a1;
    sub_8C7D();
    l4 = bx;
    cx = lc;
    dx = la;
    sub_8C7D();
    a2 = cx;
    a1 = dx;
    sub_8D4C(&l12, l4, 0xa);
    if (l4 != 0) goto L_695F;
    if (l8 == 0) goto L_6972;
L_695F:
    sub_8DF4(a0, &l12);
    l8 = 1;
    goto L_6984;
L_6972:
    if (a3 == 0) goto L_6984;
    sub_8DF4(a0, 0x41de);
L_6984:
    ax = lc;
    bx = la;
    r1 = sub_8C7D();
    ax = r1;
    l6++;
    lc = ax;
    la = bx;
    goto L_6909;
L_699E:
    l4 = a1;
    sub_8D4C(&l12, a1, 0xa);
    r2 = sub_8DF4(a0, &l12);
    return r2;
}

/* 69C3 */
sub_69C3(a0, a1)
{
    /* locals 14 bytes */
    l6 = 0;
    lc = 1;
    la = -31072;
    si = a1;
    si->_02 = 0;
    *si = 0;
L_69E4:
    ax = lc;
    r1 = sub_8E23();
    ax = r1;
    if (?jle) goto L_6A43;
    ax = (uint8_t)(*(char*)(a0 + l6));
    r2 = sub_80F5((uint8_t)(*(char*)(a0 + l6)));
    ax = r2;
    bx = 0;
    if (r2 >= 0) goto L_6A0A;
    bx = bx - 1;
L_6A0A:
    l0 = ax;
    l4 = ax;
    l2 = bx;
    ax = lc;
    bx = la;
    r3 = sub_8BFC();
    ax = r3;
    si = a1;
    *si += bx;
    si->_02 ?= ax;
    ax = lc;
    bx = la;
    r4 = sub_8C7D();
    ax = r4;
    l6++;
    lc = ax;
    la = bx;
    goto L_69E4;
L_6A43:
    return;
}

/* 6A48 */
sub_6A48()
{
    /* locals 16 bytes */
    lc = 0;
L_6A53:
    if (lc < 0xf) goto L_6A5C;
    goto L_6B2C;
L_6A5C:
    le = 0;
L_6A61:
    ax = le;
    if (le < 0xa) goto L_6A6C;
    goto L_6B26;
L_6A6C:
    ((ax * 0x1e) + (lc << 1))->_4438 = -1;
    ax = lc << 1;
    r1 = sub_8A65();
    ax = r1;
    r2 = sub_8001(lc, le, r1);
    ax = r2;
    la = r2;
    if (r2 == 0x53) goto L_6A9C;
    if (ax != 0x56) goto L_6AB3;
L_6A9C:
    ((le * 0x1e) + (lc << 1))->_4438 &= -12225;
L_6AB3:
    ax = la;
    if (la == 0x53) goto L_6AC0;
    if (ax != 0x48) goto L_6AD7;
L_6AC0:
    ((le * 0x1e) + (lc << 1))->_4438 &= -8224;
L_6AD7:
    r3 = sub_8B45();
    if (r3 != 0) goto L_6B00;
    ax = le * 0x1e;
    bx = le * 0x1e;
    dx = HIMUL(le * 0x1e);
    cx = lc << 1;
    l0 = le * 0x1e;
    (bx + cx)->_41E0 = (ax + cx)->_4438;
    goto L_6B20;
L_6B00:
    ax = le * 0x1e;
    bx = le * 0x1e;
    dx = HIMUL(le * 0x1e);
    cx = lc << 1;
    l0 = le * 0x1e;
    (bx + cx)->_430C = (ax + cx)->_4438;
L_6B20:
    le++;
    goto L_6A61;
L_6B26:
    lc++;
    goto L_6A53;
L_6B2C:
    return;
}

/* 6B31 */
sub_6B31()
{
    /* locals 14 bytes */
    la = 0;
L_6B3C:
    if (la >= 0xf) goto L_6BA0;
    lc = 0;
L_6B47:
    if (lc >= 0xa) goto L_6B9B;
    r1 = sub_8B45();
    if (r1 != 0) goto L_6B76;
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = la << 1;
    l0 = lc * 0x1e;
    (bx + cx)->_4438 = (ax + cx)->_41E0;
    goto L_6B96;
L_6B76:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = la << 1;
    l0 = lc * 0x1e;
    (bx + cx)->_4438 = (ax + cx)->_430C;
L_6B96:
    lc++;
    goto L_6B47;
L_6B9B:
    la++;
    goto L_6B3C;
L_6BA0:
    sub_0540(1);
    sub_04E7(0);
    sub_054B(0);
    r2 = sub_8A65();
    sub_237A(r2);
    r3 = sub_6C3E(?, ?, ?, ?, ?, ?, ?);
    return r3;
}

/* 6BCA */
sub_6BCA()
{
    /* locals 14 bytes */
    la = 0;
L_6BD5:
    if (la >= 0xf) goto L_6C39;
    lc = 0;
L_6BE0:
    if (lc >= 0xa) goto L_6C34;
    r1 = sub_8B45();
    if (r1 != 0) goto L_6C0F;
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    dx = HIMUL(lc * 0x1e);
    cx = la << 1;
    l0 = lc * 0x1e;
    ax = (ax + cx)->_4438;
    (bx + cx)->_41E0 = (ax + cx)->_4438;
    goto L_6C2F;
L_6C0F:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    dx = HIMUL(lc * 0x1e);
    cx = la << 1;
    l0 = lc * 0x1e;
    ax = (ax + cx)->_4438;
    (bx + cx)->_430C = (ax + cx)->_4438;
L_6C2F:
    lc++;
    goto L_6BE0;
L_6C34:
    la++;
    goto L_6BD5;
L_6C39:
    return;
}

/* 6C3E */
sub_6C3E()
{
    /* locals 16 bytes */
    l8 = 0;
L_6C49:
    if (l8 < 0xf) goto L_6C52;
    goto L_6DF9;
L_6C52:
    la = 0;
L_6C57:
    ax = la;
    if (la < 0xa) goto L_6C62;
    goto L_6DF3;
L_6C62:
    dx = HIMUL(0x1e * la);
    si = 0x1e * la;
    bx = l8 << 1;
    l0 = 0x1e * la;
    l4 = bx;
    if ((((si + bx)->_4438) & 0x2000) == 0) goto L_6C84;
    goto L_6DED;
L_6C84:
    lc = (l8 * 0x14) + 0xc;
    ax = (la * 0x12) + 0x12;
    le = (la * 0x12) + 0x12;
    if ((((l0 + bx)->_4438) & 0xfc0) == 0xfc0) goto L_6D15;
    (l0 + bx)->_4438 &= -12225;
    sub_22A2(lc, ax - 0xf);
    sub_22A2(lc, le - 0xc);
    sub_22A2(lc, le - 9);
    sub_22A2(lc, le - 6);
    sub_22A2(lc, le - 3);
    sub_225C(lc, le + 3);
L_6D15:
    ax = la * 0x1e;
    bx = la * 0x1e;
    cx = l8 << 1;
    l0 = la * 0x1e;
    dx = ((bx + cx)->_4438) & 0x1f;
    l4 = cx;
    if ((((bx + cx)->_4438) & 0x1f) == 0x1f) goto L_6D8E;
    (ax + cx)->_4438 &= -8224;
    sub_21CC(lc - 0x10, le);
    sub_21CC(lc - 0xc, le);
    sub_21CC(lc - 8, le);
    sub_21CC(lc - 4, le);
    sub_2214(lc + 4, le);
L_6D8E:
    if (l8 >= 0xe) goto L_6DC0;
    dx = HIMUL(la * 0x1e);
    if (((((la * 0x1e) + (((l8 << 1) + 1) + 1))->_4438) & 0xfdf) == 0xfdf) goto L_6DC0;
    sub_21CC(lc, le);
L_6DC0:
    ax = la;
    if (la >= 9) goto L_6DED;
    dx = HIMUL(ax * 0x1e);
    if (((((ax * 0x1e) + (l8 << 1))->_4456) & 0xfdf) == 0xfdf) goto L_6DED;
    sub_22A2(lc, le);
L_6DED:
    la++;
    goto L_6C57;
L_6DF3:
    l8++;
    goto L_6C49;
L_6DF9:
    return;
}

/* 6DFE */
sub_6DFE(a0, a1, a2)
{
    /* locals 16 bytes */
    ax = a0 - 0xc;
    l0 = a0 - 0xc;
    dx = ax % 0x14;
    l8 = ax / 0x14;
    dx = l0 % 0x14;
    l0 = l0 % 0x14;
    bx = a1 - 0x12;
    dx = l0 % 4;
    la = l0 / 4;
    ax = bx;
    l0 = bx;
    dx = ax % 0x12;
    lc = ax / 0x12;
    dx = bx % 0x12;
    l0 = bx % 0x12;
    le = l0 / 3;
    dx = l0 % 3;
    sub_8A32();
    ax = a2;
    goto L_71F4;
L_6E5C:
    l8++;
    ax = la;
    goto L_6EEC;
L_6E65:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -2;
    goto L_6EFA;
L_6E7E:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -3;
    goto L_6EFA;
L_6E97:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -5;
    goto L_6EFA;
L_6EB0:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -9;
    goto L_6EFA;
L_6EC9:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -17;
    goto L_6EFA;
L_6EEC:
    si = ax;
    if ((unsigned)ax >= (unsigned)5) goto L_6EFA;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_6E65;
    case 1: goto L_6E7E;
    case 2: goto L_6E97;
    case 3: goto L_6EB0;
    case 4: goto L_6EC9;
    default: goto L_6EFA;
    }
L_6EFA:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = l8 << 1;
    l0 = lc * 0x1e;
    dx = ((bx + cx)->_4438) & 0x1f;
    l4 = cx;
    if ((((bx + cx)->_4438) & 0x1f) == 0) goto L_6F1E;
    goto L_7202;
L_6F1E:
    (ax + cx)->_4438 &= -8193;
    goto L_7202;
L_6F2B:
    la = la - 1;
    if ((la - 1) >= 0) goto L_6F3B;
    la += 5;
    l8--;
L_6F3B:
    ax = la;
    goto L_6FC8;
L_6F41:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -2;
    goto L_6FD6;
L_6F5A:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -3;
    goto L_6FD6;
L_6F73:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -5;
    goto L_6FD6;
L_6F8C:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -9;
    goto L_6FD6;
L_6FA5:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -17;
    goto L_6FD6;
L_6FC8:
    si = ax;
    if ((unsigned)ax >= (unsigned)5) goto L_6FD6;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_6F41;
    case 1: goto L_6F5A;
    case 2: goto L_6F73;
    case 3: goto L_6F8C;
    case 4: goto L_6FA5;
    default: goto L_6FD6;
    }
L_6FD6:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = l8 << 1;
    l0 = lc * 0x1e;
    dx = ((bx + cx)->_4438) & 0x1f;
    l4 = cx;
    if ((((bx + cx)->_4438) & 0x1f) == 0) goto L_6FFA;
    goto L_7202;
L_6FFA:
    (ax + cx)->_4438 &= -8193;
    goto L_7202;
L_7007:
    le = le - 1;
    if ((le - 1) >= 0) goto L_7017;
    le += 6;
    lc--;
L_7017:
    ax = le;
    goto L_70C0;
L_701D:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -65;
    goto L_70CE;
L_7037:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -129;
    goto L_70CE;
L_7050:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -257;
    goto L_70CE;
L_7069:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -513;
    goto L_70CE;
L_7082:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -1025;
    goto L_70CE;
L_709B:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -2049;
    goto L_70CE;
L_70C0:
    si = ax;
    if ((unsigned)ax >= (unsigned)6) goto L_70CE;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_701D;
    case 1: goto L_7037;
    case 2: goto L_7050;
    case 3: goto L_7069;
    case 4: goto L_7082;
    case 5: goto L_709B;
    default: goto L_70CE;
    }
L_70CE:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = l8 << 1;
    l0 = lc * 0x1e;
    dx = ((bx + cx)->_4438) & 0xfc0;
    l4 = cx;
    if ((((bx + cx)->_4438) & 0xfc0) == 0) goto L_70F2;
    goto L_7202;
L_70F2:
    (ax + cx)->_4438 &= -8193;
    goto L_7202;
L_70FF:
    lc++;
    ax = le;
    goto L_71AB;
L_7108:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -65;
    goto L_71B9;
L_7122:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -129;
    goto L_71B9;
L_713B:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -257;
    goto L_71B9;
L_7154:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -513;
    goto L_71B9;
L_716D:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -1025;
    goto L_71B9;
L_7186:
    ((lc * 0x1e) + (l8 << 1))->_4438 &= -2049;
    goto L_71B9;
L_71AB:
    si = ax;
    if ((unsigned)ax >= (unsigned)6) goto L_71B9;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_7108;
    case 1: goto L_7122;
    case 2: goto L_713B;
    case 3: goto L_7154;
    case 4: goto L_716D;
    case 5: goto L_7186;
    default: goto L_71B9;
    }
L_71B9:
    ax = lc * 0x1e;
    bx = lc * 0x1e;
    cx = l8 << 1;
    l0 = lc * 0x1e;
    dx = ((bx + cx)->_4438) & 0xfc0;
    l4 = cx;
    if ((((bx + cx)->_4438) & 0xfc0) != 0) goto L_7202;
    (ax + cx)->_4438 &= -8193;
    goto L_7202;
L_71F4:
    si = ax;
    if ((unsigned)ax >= (unsigned)7) goto L_7202;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_6E5C;
    case 1: goto L_7202;
    case 2: goto L_7007;
    case 3: goto L_7202;
    case 4: goto L_6F2B;
    case 5: goto L_7202;
    case 6: goto L_70FF;
    default: goto L_7202;
    }
L_7202:
    return;
}

/* 7207 */
sub_7207(a0, a1)
{
    /* locals 4 bytes */
    return ((a1 * 0x1e) + (a0 << 1))->_4438;
}

/* 7227 */
sub_7227()
{
    /* locals 2 bytes */
    if (g_0667 == 0) goto L_7247;
    if (g_4566 != 0) goto L_7247;
    g_4566 = 1;
    g_0669 = -1;
L_7247:
    if (g_0667 != 0) goto L_7267;
    if (g_4566 == 0) goto L_7267;
    g_4566 = 0;
    sub_7FD5(0x28);
    r1 = sub_7E7C();
    ax = r1;
L_7267:
    if (g_4566 == 0) goto L_72D2;
    if (g_45D2 != 0) goto L_72D2;
    g_4570 = 0x7d00;
    g_456E = 0x28;
    if (g_0669 == 0) goto L_728B;
    sub_7B02();
L_728B:
    sub_779B();
    sub_74EC();
    sub_794A();
    sub_74C7();
    sub_782A();
    sub_76D7();
    sub_760B();
    sub_758F();
    sub_78AE();
    sub_744E();
    sub_7A1C();
    sub_765E();
    if (g_4570 == 0x7d00) goto L_72BE;
    if (g_456E == 0x28) goto L_72C3;
L_72BE:
    sub_7E7C();
    goto L_72C9;
L_72C3:
    sub_7EB8();
    sub_7DD9();
L_72C9:
    r2 = sub_7FA2(g_456E);
    ax = r2;
L_72D2:
    return;
}

/* 72D7 */
sub_72D7()
{
    sub_7441();
    sub_7564();
    sub_7582();
    sub_7A63();
    sub_7651();
    sub_7600();
    sub_74BC();
    sub_76C1();
    sub_76EC();
    sub_77FC();
    sub_7886();
    sub_7928();
    r1 = sub_7A00();
    return r1;
}

/* 7303 */
sub_7303()
{
    g_45D2 = 0;
    g_45B8 = 0;
    return 0;
}

/* 7310 */
sub_7310()
{
    /* locals 4 bytes */
    sub_72D7();
    g_45BA = 0;
    g_45BC = 0x14;
    g_45B8 = 1;
    g_45D2 = 1;
    ax = 1;
L_732E:
    if (g_45B8 == 0) goto L_734C;
    ax = (uint8_t)(BYTE(g_024E));
    if (((uint8_t)(BYTE(g_024E))) == l2) goto L_732E;
    r1 = sub_7351();
    ax = (uint8_t)(BYTE(g_024E));
    l2 = (uint8_t)(BYTE(g_024E));
    goto L_732E;
L_734C:
    return;
}

/* 7351 */
sub_7351()
{
    /* locals 2 bytes */
    if (g_4566 != 0) goto L_7361;
    goto L_741C;
L_7361:
    ax = g_45BA;
    goto L_73CC;
L_7366:
    g_456E = 0x8e8;
    goto L_73DA;
L_736E:
    g_456E = 0x712;
    goto L_73DA;
L_7376:
    g_456E = 0x5f2;
    goto L_73DA;
L_737E:
    g_456E = 0x7f0;
    goto L_73DA;
L_7386:
    g_456E = 0x6ac;
    goto L_73DA;
L_738E:
    g_456E = 0x54c;
    goto L_73DA;
L_7396:
    g_456E = 0x712;
    goto L_73DA;
L_739E:
    g_456E = 0x5f2;
    goto L_73DA;
L_73A6:
    g_456E = 0x4b8;
    goto L_73DA;
L_73AE:
    g_456E = 0x474;
    goto L_73DA;
L_73CC:
    si = ax;
    if ((unsigned)ax >= (unsigned)0xb) goto L_73DA;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_7366;
    case 1: goto L_736E;
    case 2: goto L_7376;
    case 3: goto L_737E;
    case 4: goto L_7386;
    case 5: goto L_738E;
    case 6: goto L_7396;
    case 7: goto L_739E;
    case 8: goto L_73A6;
    case 9: goto L_73AE;
    case 10: goto L_73AE;
    default: goto L_73DA;
    }
L_73DA:
    ax = g_456E + 0x23;
    g_4572 = 0x32;
    g_4570 = ax;
    sub_7EB8();
    sub_7DD9();
    sub_7FA2(g_456E);
    ax = g_45BC;
    if (g_45BC <= 0) goto L_7405;
    g_45BC--;
    goto L_742B;
L_7405:
    g_45BC = 0x14;
    ax = g_45BA + 1;
    g_45BA = g_45BA + 1;
    if ((g_45BA + 1) <= 0xa) goto L_742B;
    r1 = sub_7303();
    ax = r1;
    goto L_742B;
L_741C:
    r2 = sub_023F(0x64);
    ax = r2;
    g_45B8 = 0;
L_742B:
    return;
}

/* 7430 */
sub_7430()
{
    g_4576 = 0x3e8;
    g_4578 = 1;
    return;
}

/* 7441 */
sub_7441()
{
    g_457C = 0;
    g_4578 = 0;
    return 0;
}

/* 744E */
sub_744E()
{
    /* locals 2 bytes */
    if (g_4578 == 0) goto L_7492;
    ax = g_457C;
    if (g_457C >= 1) goto L_7476;
    g_457C++;
    if (g_457A == 0) goto L_7492;
    ax = g_4576;
    g_456E = g_4576;
    goto L_7492;
L_7476:
    g_457C = 0;
    ax = 0;
    if (g_457A == 0) goto L_748C;
    g_4576 += 0x32;
    g_457A = ax;
    goto L_7492;
L_748C:
    g_457A = 1;
L_7492:
    return;
}

/* 7497 */
sub_7497()
{
    /* locals 2 bytes */
    g_4596 = 3;
    if (g_4598 >= 0x3a98) goto L_74B1;
    g_4598 = 0x3a98;
L_74B1:
    g_4594 = 1;
    return;
}

/* 74BC */
sub_74BC()
{
    g_4594 = 0;
    return;
}

/* 74C7 */
sub_74C7()
{
    if (g_4594 == 0) goto L_74EA;
    ax = g_4596;
    if (g_4596 == 0) goto L_74E4;
    g_4596--;
    ax = g_4598;
    g_456E = g_4598;
    goto L_74EA;
L_74E4:
    g_4594 = 0;
L_74EA:
    return;
}

/* 74EC */
sub_74EC()
{
    /* locals 2 bytes */
    if (g_457E == 0) goto L_7554;
    g_4580 = g_4580 + 1;
    if ((g_4580 + 1) <= 0x3f) goto L_750B;
    g_4580 = 0;
L_750B:
    ax = g_4580;
    goto L_7540;
L_7510:
    g_456E = 0x7d0;
    goto L_7554;
L_7518:
    g_456E = 0x9c4;
    goto L_7554;
L_7520:
    g_456E = 0xbb8;
    goto L_7554;
L_7528:
    g_456E = 0x9c4;
    goto L_7554;
L_7540:
    si = 0xc;
L_7543:
    if (ax != (cs:WORD[si + 0x7530])) goto L_754F;
    switch (ax) {   /* value table */
    case 0x30: goto L_7528;
    case 0x20: goto L_7520;
    case 0x10: goto L_7518;
    case 0: goto L_7510;
    default: goto L_7554;
    }
L_754F:
    si = si - 4;
    if ((si - 4) >= 0) goto L_7543;
L_7554:
    return;
}

/* 7559 */
sub_7559()
{
    g_457E = 1;
    return;
}

/* 7564 */
sub_7564()
{
    g_4580 = 0;
    g_457E = 0;
    return 0;
}

/* 7571 */
sub_7571()
{
    g_4584 = 0x1f4;
    g_4582 = 1;
    return;
}

/* 7582 */
sub_7582()
{
    g_4586 = 0;
    g_4582 = 0;
    return 0;
}

/* 758F */
sub_758F()
{
    /* locals 4 bytes */
    if (g_4582 == 0) goto L_75E1;
    if (g_4586 != 1) goto L_75DD;
    g_4586 = 0;
    cl = 3;
    bx = g_4584 + (g_4584 / 0x37);
    g_4584 = g_4584 + (g_4584 / 0x37);
    ax = g_4584 / 0x37;
    dx = g_4584 % 0x37;
    r1 = sub_177F(bx >> cl);
    ax = r1;
    g_456E = g_4584 + r1;
    if (g_4584 <= 0x7530) goto L_75E1;
    r2 = sub_7582();
    ax = r2;
    goto L_75E1;
L_75DD:
    g_4586++;
L_75E1:
    return;
}

/* 75E6 */
sub_75E6()
{
    g_4590 = 0x5dc;
    g_4592 = 0xa;
    g_458E = 1;
    r1 = sub_7582();
    return r1;
}

/* 7600 */
sub_7600()
{
    g_458E = 0;
    return;
}

/* 760B */
sub_760B()
{
    /* locals 2 bytes */
    if (g_458E == 0) goto L_7641;
    ax = g_4592;
    if (g_4592 == 0) goto L_763B;
    cl = 3;
    cx = g_4590 - (g_4590 >> cl);
    g_4592--;
    g_456E = cx;
    g_4590 = cx;
    goto L_7641;
L_763B:
    g_458E = 0;
L_7641:
    return;
}

/* 7646 */
sub_7646()
{
    g_4588 = 1;
    return;
}

/* 7651 */
sub_7651()
{
    g_458A = 0;
    g_4588 = 0;
    return 0;
}

/* 765E */
sub_765E()
{
    /* locals 2 bytes */
    if (g_4588 == 0) goto L_76BC;
    g_458A = g_458A + 1;
    if ((g_458A + 1) <= 0xf) goto L_767D;
    g_458A = 0;
L_767D:
    ax = g_458A;
    goto L_76AE;
L_7682:
    g_456E = 0x4ce;
    goto L_76BC;
L_768A:
    g_456E = 0x5e9;
    goto L_76BC;
L_76AE:
    si = ax;
    if ((unsigned)ax >= (unsigned)0xe) goto L_76BC;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_7682;
    case 1: goto L_7682;
    case 2: goto L_7682;
    case 3: goto L_7682;
    case 4: goto L_7682;
    case 5: goto L_7682;
    case 6: goto L_76BC;
    case 7: goto L_76BC;
    case 8: goto L_768A;
    case 9: goto L_768A;
    case 10: goto L_768A;
    case 11: goto L_768A;
    case 12: goto L_768A;
    case 13: goto L_768A;
    default: goto L_76BC;
    }
L_76BC:
    return;
}

/* 76C1 */
sub_76C1()
{
    g_459C = 0;
    return;
}

/* 76CC */
sub_76CC()
{
    g_459C = 1;
    return;
}

/* 76D7 */
sub_76D7()
{
    if (g_459C == 0) goto L_76EA;
    g_456E = 0x3e8;
    r1 = sub_76C1();
    ax = r1;
L_76EA:
    return;
}

/* 76EC */
sub_76EC()
{
    g_45A0 = 0;
    return;
}

/* 76F7 */
sub_76F7(a0)
{
    if (a0 != 0) goto L_7703;
    goto L_7781;
L_7703:
    ax = g_45A2;
    goto L_776B;
L_7708:
    g_45A2 = 0x7f0;
    goto L_7787;
L_7710:
    g_45A2 = 0x712;
    goto L_7787;
L_7718:
    g_45A2 = 0x6ac;
    goto L_7787;
L_7720:
    g_45A2 = 0x5f2;
    goto L_7787;
L_7728:
    g_45A2 = 0x54c;
    goto L_7787;
L_7730:
    g_45A2 = 0x4b8;
    goto L_7787;
L_7738:
    g_45A2 = 0x474;
    r1 = sub_68BB();
    ax = r1;
    goto L_7787;
L_7743:
    g_45A2 = 0x8e8;
    goto L_7787;
L_776B:
    si = 0x1c;
L_776E:
    if (ax != (cs:WORD[si + 0x774b])) goto L_777A;
    switch (ax) {   /* value table */
    case 0x474: goto L_7743;
    case 0x4b8: goto L_7738;
    case 0x54c: goto L_7730;
    case 0x5f2: goto L_7728;
    case 0x6ac: goto L_7720;
    case 0x712: goto L_7718;
    case 0x7f0: goto L_7710;
    case 0x8e8: goto L_7708;
    default: goto L_777F;
    }
L_777A:
    si = si - 4;
    if ((si - 4) >= 0) goto L_776E;
L_777F:
    goto L_7787;
L_7781:
    g_45A2 = 0x8e8;
L_7787:
    g_459E = 7;
    g_45A4 = 0;
    g_45A0 = 1;
    return;
}

/* 779B */
sub_779B()
{
    /* locals 2 bytes */
    if (g_45A0 == 0) goto L_77F7;
    if (g_459E == 0) goto L_77F4;
    ax = g_45A4;
    goto L_77CE;
L_77B4:
    g_456E = g_45A2;
    goto L_77DC;
L_77BC:
    goto L_77DC;
L_77CE:
    si = ax;
    if ((unsigned)ax >= (unsigned)8) goto L_77DC;
    si = si << 1;
    switch (si) {   /* si = (value - 0) * 2 */
    case 0: goto L_77B4;
    case 1: goto L_77B4;
    case 2: goto L_77BC;
    case 3: goto L_77BC;
    case 4: goto L_77BC;
    case 5: goto L_77BC;
    case 6: goto L_77BC;
    case 7: goto L_77BC;
    default: goto L_77DC;
    }
L_77DC:
    ax = g_45A4 + 1;
    g_45A4 = g_45A4 + 1;
    if ((g_45A4 + 1) <= 7) goto L_77F7;
    g_45A4 = 0;
    g_459E--;
    goto L_77F7;
L_77F4:
    r1 = sub_76EC(?);
    return r1;
}

/* 77FC */
sub_77FC()
{
    g_45BE = 0;
    return;
}

/* 7807 */
sub_7807()
{
    g_45C2 = 0x1f4;
    g_45C4 = 0xfa0;
    g_45C6 = 0x1e;
    g_45C0 = 0;
    g_45BE = 1;
    return;
}

/* 782A */
sub_782A()
{
    /* locals 2 bytes */
    if (g_45BE == 0) goto L_7881;
    if (g_45C6 == 0) goto L_7844;
    g_45C6--;
    goto L_784A;
L_7844:
    g_45BE = 0;
L_784A:
    if (g_45C0 == 0) goto L_785F;
    g_45C0 = 0;
    g_456E = g_45C2;
    goto L_786B;
L_785F:
    g_45C0 = 1;
    g_456E = g_45C4;
L_786B:
    cl = 4;
    g_45C2 += g_45C2 >> cl;
    cl = 4;
    ax = g_45C4 >> cl;
    g_45C4 -= g_45C4 >> cl;
L_7881:
    return;
}

/* 7886 */
sub_7886()
{
    g_45A6 = 0;
    return;
}

/* 7891 */
sub_7891()
{
    g_45AA = 0x14;
    g_45AC = 3;
    g_45A8 = 0x7d0;
    g_45A6 = 1;
    return;
}

/* 78AE */
sub_78AE()
{
    /* locals 2 bytes */
    if (g_45A6 == 0) goto L_7923;
    if (g_45AC == 0) goto L_791D;
    ax = g_45AA;
    if (g_45AA == 0) goto L_790B;
    dx = (ax % 4) - 1;
    if (((ax % 4) - 1) != 0) goto L_78DA;
    g_456E = g_45A8;
L_78DA:
    dx = g_45AA % 4;
    if ((g_45AA % 4) != 3) goto L_78FA;
    cl = 4;
    dx = g_45A8 - (g_45A8 >> cl);
    g_456E = g_45A8 - (g_45A8 >> cl);
L_78FA:
    g_45AA--;
    cl = 4;
    ax = g_45A8 >> cl;
    g_45A8 -= g_45A8 >> cl;
    goto L_7923;
L_790B:
    g_45AA = 0x14;
    g_45AC--;
    g_45A8 = 0x7d0;
    goto L_7923;
L_791D:
    g_45A6 = 0;
L_7923:
    return;
}

/* 7928 */
sub_7928()
{
    g_45AE = 0;
    return;
}

/* 7933 */
sub_7933()
{
    g_45B0 = 0;
    g_45B2 = 0x3e8;
    g_45AE = 1;
    return;
}

/* 794A */
sub_794A()
{
    /* locals 2 bytes */
    if (g_45AE != 0) goto L_795A;
    goto L_79FB;
L_795A:
    ax = g_45B0 + 1;
    g_45B0 = g_45B0 + 1;
    goto L_79CA;
L_7963:
    sub_7A63();
    g_45B2 = 0x4a38;
    goto L_79DD;
L_796E:
    g_45B2 = 0x4650;
    goto L_79DD;
L_7976:
    g_45B2 = 0x4268;
    goto L_79DD;
L_797E:
    g_45B2 = 0x3e80;
    goto L_79DD;
L_7986:
    g_45B2 = 0x3a98;
    goto L_79DD;
L_798E:
    g_45B2 = 0x36b0;
    goto L_79DD;
L_7996:
    g_45B2 = 0x32c8;
    goto L_79DD;
L_799E:
    g_45B2 = 0x2ee0;
    goto L_79DD;
L_79A6:
    g_45B2 = 0x2af8;
    goto L_79DD;
L_79AE:
    g_45B2 = 0x2710;
    goto L_79DD;
L_79CA:
    si = ax - 1;
    if (?jb(ax - 1)) goto L_79DD;
    if ((unsigned)si >= (unsigned)0xa) goto L_79DD;
    si = si << 1;
    switch (si) {   /* si = (value - 1) * 2 */
    case 1: goto L_7963;
    case 2: goto L_796E;
    case 3: goto L_7976;
    case 4: goto L_797E;
    case 5: goto L_7986;
    case 6: goto L_798E;
    case 7: goto L_7996;
    case 8: goto L_799E;
    case 9: goto L_79A6;
    case 10: goto L_79AE;
    default: goto L_79DD;
    }
L_79DD:
    if (g_45B0 <= 0xa) goto L_79EA;
    g_45B2 += 0x1f4;
L_79EA:
    if (g_45B2 <= 0x7530) goto L_79F5;
    sub_7928();
L_79F5:
    ax = g_45B2;
    g_456E = g_45B2;
L_79FB:
    return;
}

/* 7A00 */
sub_7A00()
{
    g_45B4 = 0;
    return;
}

/* 7A0B */
sub_7A0B()
{
    g_45B6 = 0x60;
    g_45B4 = 1;
    return;
}

/* 7A1C */
sub_7A1C()
{
    /* locals 2 bytes */
    if (g_45B4 == 0) goto L_7A5E;
    dx = (g_45B6 / 3) % 2;
    if (((g_45B6 / 3) % 2) == 0) goto L_7A4C;
    g_456E = (g_45B6 << 2) + 0x258;
L_7A4C:
    ax = g_45B6 - 1;
    g_45B6 = g_45B6 - 1;
    if ((g_45B6 - 1) >= 1) goto L_7A5E;
    g_45B4 = 0;
L_7A5E:
    return;
}

/* 7A63 */
sub_7A63()
{
    g_45C8 = 0;
    g_45D0 = 0;
    return 0;
}

/* 7A70 */
sub_7A70(a0)
{
    /* locals 2 bytes */
    ax = a0;
    g_45CA = a0;
    g_45C8 = 0;
    g_45CC = 0;
    goto L_7ADF;
L_7A88:
    g_45D4 = 0x32;
    g_45DA = 0xa;
    g_45DE = 4;
    g_45D8 = 0x14;
    g_45D6 = 0x14;
    ax = 0x14;
    goto L_7AEE;
L_7AA5:
    g_45D8 = 8;
    g_45DA = 0xf;
    g_45DE = 1;
    g_45D6 = 0x32;
    g_45D4 = 0x32;
    ax = 0x32;
    goto L_7AEE;
L_7AC2:
    g_45D8 = 0x19;
    g_45DA = 5;
    g_45DE = 1;
    g_45D6 = 0x32;
    g_45D4 = 0x32;
    ax = 0x32;
    goto L_7AEE;
L_7ADF:
    if (ax == 2) goto L_7AC2;
    if (ax == 1) goto L_7AA5;
    if (ax == 0) goto L_7A88;
L_7AEE:
    g_45D0 = 1;
    if (a0 != 2) goto L_7AFD;
    r1 = sub_7928(?);
    return r1;
}

/* 7B02 */
sub_7B02()
{
    /* locals 4 bytes */
    if (g_45D0 != 0) goto L_7B12;
    goto L_7CAE;
L_7B12:
    if (g_45CC == 0) goto L_7B20;
    g_45CC--;
    goto L_7C0D;
L_7B20:
    g_45E2 = 0;
    g_45E0 = 0;
    ax = g_45CA;
    goto L_7BF8;
L_7B2E:
    si = g_45C8 << 1;
    l0 = g_45C8 << 1;
    ax = si->_45E6 * 3;
    bx = si->_45E4;
    dx = HIMUL(si->_45E6 * 3);
    g_45CC = si->_45E6 * 3;
    ax = ax - 3;
    cx = (g_45C8 + 1) + 1;
    g_45C8 = (g_45C8 + 1) + 1;
    g_45DC = ax;
    g_45CE = bx;
    if (((cx << 1)->_45E4) == 0x7d64) goto L_7B6B;
    goto L_7C0D;
L_7B6B:
    g_45C8 = 0;
    goto L_7C0D;
L_7B74:
    si = g_45C8 << 1;
    l0 = g_45C8 << 1;
    ax = si->_4868 * 6;
    bx = si->_4866;
    dx = HIMUL(si->_4868 * 6);
    g_45DC = 0xc;
    cx = (g_45C8 + 1) + 1;
    g_45C8 = (g_45C8 + 1) + 1;
    g_45CC = ax;
    g_45CE = bx;
    if (((cx << 1)->_4866) != 0x7d64) goto L_7C0D;
    g_45C8 = 0;
    goto L_7C0D;
L_7BB6:
    si = g_45C8 << 1;
    l0 = g_45C8 << 1;
    ax = si->_4AAE * 0xa;
    bx = si->_4AAC;
    dx = HIMUL(si->_4AAE * 0xa);
    g_45CC = si->_4AAE * 0xa;
    ax = ax - 0xa;
    cx = (g_45C8 + 1) + 1;
    g_45C8 = (g_45C8 + 1) + 1;
    g_45DC = ax;
    g_45CE = bx;
    if (((cx << 1)->_4AAC) != 0x7d64) goto L_7C0D;
    g_45C8 = 0;
    goto L_7C0D;
L_7BF8:
    if (ax == 2) goto L_7BB6;
    if (ax != 1) goto L_7C05;
    goto L_7B74;
L_7C05:
    if (ax != 0) goto L_7C0D;
    goto L_7B2E;
L_7C0D:
    ax = g_45E2 + 1;
    g_456C = 1;
    bx = g_45CE;
    g_45E2 = ax;
    g_4570 = bx;
    if (ax < g_45DC) goto L_7C2E;
    g_45E0 = 2;
L_7C2E:
    ax = g_45E0;
    goto L_7C92;
L_7C33:
    ax = g_4572 + g_45D6;
    bx = g_45D4;
    if ((g_4572 + g_45D6) < g_45D4) goto L_7C4E;
    g_45E0 = 1;
    g_4572 = bx;
    goto L_7CA1;
L_7C4E:
    ax = g_45D6;
    g_4572 += g_45D6;
    goto L_7CA1;
L_7C57:
    ax = g_4572 - g_45DA;
    bx = g_45D8;
    if ((g_4572 - g_45DA) > g_45D8) goto L_7C6C;
    g_4572 = bx;
    goto L_7CA1;
L_7C6C:
    ax = g_45DA;
    g_4572 -= g_45DA;
    goto L_7CA1;
L_7C75:
    ax = g_4572 - g_45DE;
    if ((g_4572 - g_45DE) > 1) goto L_7C89;
    g_4572 = 1;
    goto L_7CA1;
L_7C89:
    ax = g_45DE;
    g_4572 -= g_45DE;
    goto L_7CA1;
L_7C92:
    if (ax == 2) goto L_7C75;
    if (ax == 1) goto L_7C57;
    if (ax == 0) goto L_7C33;
L_7CA1:
    if (g_4572 != 1) goto L_7CAE;
    g_4570 = 0x7d00;
L_7CAE:
    return;
}

/* 7CB3 */
sub_7CB3()
{
    g_45D2 = 1;
    return;
}

/* 7CBE */
sub_7CBE()
{
    g_45D2 = 0;
    return;
}

/* 7CC9 */
sub_7CC9()
{
    /* locals 4 bytes */
    r1 = sub_8DDD(0x61);
    ax = r1;
    l2 = r1;
    l2 = ((ax & 0xfc) & -3) & -2;
    sub_8DE8(0x61, ((ax & 0xfc) & -3) & -2);
    sub_8DE8(0x40, 0xff);
    r2 = sub_8DE8(0x40, 0xff);
    return r2;
}

/* 7D10 */
sub_7D10()
{
    /* locals 4 bytes */
    sub_8DE8(0x43, 0xb6);
    sub_8DE8(0x42, 0x20);
    sub_8DE8(0x42, 0);
    r1 = sub_8DDD(0x61);
    ax = r1;
    l2 = r1;
    l2 = ((ax & 0xfc) | 2) | 1;
    sub_8DE8(0x61, ((ax & 0xfc) | 2) | 1);
    sub_8DE8(0x43, 0x36);
    sub_8DE8(0x40, 0);
    sub_8DE8(0x40, 0x80);
    g_456C = 2;
    g_4570 = 0x2ee0;
    g_4572 = 8;
    g_456E = 0x28;
    g_456A = 1;
    g_4566 = 1;
    g_0248 = 0;
    g_4568 = 0;
    sub_7E7C();
    sub_72D7();
    sub_7EFF();
    g_024A = -1;
    sub_8DE8(0x40, 0);
    r2 = sub_8DE8(0x40, 0x40);
    return r2;
}

/* 7DD9 */
sub_7DD9()
{
    /* locals 4 bytes */
    if (g_4566 != 0) goto L_7DE9;
    goto L_7E77;
L_7DE9:
    sub_7FD5(g_456E);
    if (g_4570 >= 0x3e8) goto L_7E07;
    if (g_456C != 2) goto L_7E07;
    g_4570 = 0x3e8;
L_7E07:
    if (g_4570 >= 0x3e8) goto L_7E1C;
    if (g_456C != 1) goto L_7E1C;
    g_4570 = 0x3e8;
L_7E1C:
    sub_8DE8(0x40, g_4570 & 0xff);
    cl = 8;
    sub_8DE8(0x40, g_4570 >> cl);
    ax = g_4570;
    if (g_4570 >= 0x3e80) goto L_7E4E;
    g_024A = ax << 2;
    goto L_7E54;
L_7E4E:
    g_024A = -1;
L_7E54:
    if (g_4572 >= 1) goto L_7E61;
    g_4572 = 1;
L_7E61:
    if (g_4572 <= 0x32) goto L_7E6E;
    g_4572 = 0x32;
L_7E6E:
    g_024F = g_4572;
    ax = g_4572;
    r1 = sub_7EB8(?, ?);
    return r1;
}

/* 7E7C */
sub_7E7C()
{
    /* locals 4 bytes */
    if (g_456A != 1) goto L_7EB3;
    g_0248 = 0;
    g_456A = 0;
    r1 = sub_8DDD(0x61);
    ax = r1;
    l2 = r1;
    l2 = ((ax & 0xfc) | 2) | 1;
    ax = ((ax & 0xfc) | 2) | 1;
    r2 = sub_8DE8(0x61, ((ax & 0xfc) | 2) | 1);
    ax = r2;
L_7EB3:
    return;
}

/* 7EB8 */
sub_7EB8()
{
    /* locals 4 bytes */
    ax = g_456C;
    g_0248 = g_456C;
    if (g_456A != 0) goto L_7EFA;
    if (g_4566 == 0) goto L_7EFA;
    g_456A = 1;
    r1 = sub_8DDD(0x61);
    ax = r1;
    l2 = r1;
    l2 = ((ax & 0xfc) | 2) | 1;
    ax = ((ax & 0xfc) | 2) | 1;
    r2 = sub_8DE8(0x61, ((ax & 0xfc) | 2) | 1);
    ax = r2;
L_7EFA:
    return;
}

/* 7EFF */
sub_7EFF()
{
    /* locals 2 bytes */
    if (g_4568 != 0) goto L_7F31;
    sub_0339();
    g_024A = -1;
    sub_8DE8(0x40, 0);
    r1 = sub_8DE8(0x40, 0x40);
    ax = r1;
    g_4568 = 1;
L_7F31:
    return;
}

/* 7F36 */
sub_7F36()
{
    /* locals 4 bytes */
    if (g_4568 == 0) goto L_7F4C;
    sub_0374();
    g_4568 = 0;
L_7F4C:
    sub_7FA2(0x28);
    r1 = sub_8DDD(0x61);
    ax = r1;
    l2 = r1;
    l2 = ((ax & 0xfc) | 2) | 1;
    sub_8DE8(0x61, ((ax & 0xfc) | 2) | 1);
    sub_8DE8(0x43, 0x36);
    sub_8DE8(0x40, 0);
    r2 = sub_8DE8(0x40, 0x80);
    return r2;
}

/* 7FA2 */
sub_7FA2(a0)
{
    /* locals 2 bytes */
    if (g_4566 == 0) goto L_7FD0;
    sub_8DE8(0x42, a0 & 0xff);
    cl = 8;
    r1 = sub_8DE8(0x42, a0 >> cl);
    ax = r1;
L_7FD0:
    return;
}

/* 7FD5 */
sub_7FD5(a0)
{
    /* locals 2 bytes */
    sub_8DE8(0x42, a0 & 0xff);
    cl = 8;
    r1 = sub_8DE8(0x42, a0 >> cl);
    return r1;
}

/* 8001 */
sub_8001(a0, a1, a2)
{
    /* locals 2 bytes */
    ax = a2;
    goto L_80DD;
L_800D:
    return (uint8_t)(((a1 * 0xf) + a0)->b4B0E);
L_8025:
    return (uint8_t)(((a1 * 0xf) + a0)->b4BA4);
L_803D:
    return (uint8_t)(((a1 * 0xf) + a0)->b4C3A);
L_8055:
    return (uint8_t)(((a1 * 0xf) + a0)->b4CD0);
L_806D:
    return (uint8_t)(((a1 * 0xf) + a0)->b4D66);
L_8085:
    return (uint8_t)(((a1 * 0xf) + a0)->b4DFC);
L_809D:
    return (uint8_t)(((a1 * 0xf) + a0)->b4E92);
L_80B5:
    return (uint8_t)(((a1 * 0xf) + a0)->b4F28);
L_80DD:
    si = ax - 1;
    if (?jb(ax - 1)) goto L_80F0;
    if ((unsigned)si >= (unsigned)8) goto L_80F0;
    si = si << 1;
    switch (si) {   /* si = (value - 1) * 2 */
    case 1: goto L_800D;
    case 2: goto L_8025;
    case 3: goto L_803D;
    case 4: goto L_8055;
    case 5: goto L_806D;
    case 6: goto L_8085;
    case 7: goto L_809D;
    case 8: goto L_80B5;
    default: goto L_80F0;
    }
L_80F0:
    return;
}

/* 80F5 */
sub_80F5(a0)
{
    ax = a0;
    goto L_8140;
L_80FD:
    return 1;
L_8102:
    return 2;
L_8107:
    return 3;
L_810C:
    return 4;
L_8111:
    return 5;
L_8116:
    return 6;
L_811B:
    return 7;
L_8120:
    return 8;
L_8125:
    return 9;
L_812A:
    return 0;
L_8140:
    si = ax - 0x31;
    if (?jb(ax - 0x31)) goto L_8153;
    if ((unsigned)si >= (unsigned)9) goto L_8153;
    si = si << 1;
    switch (si) {   /* si = (value - 49) * 2 */
    case 49: goto L_80FD;
    case 50: goto L_8102;
    case 51: goto L_8107;
    case 52: goto L_810C;
    case 53: goto L_8111;
    case 54: goto L_8116;
    case 55: goto L_811B;
    case 56: goto L_8120;
    case 57: goto L_8125;
    default: goto L_8153;
    }
L_8153:
    goto L_812A;
}

/* 8155 */
sub_8155(a0)
{
    ax = a0;
    goto L_8290;
L_815E:
    return 0x41;
L_8163:
    return 0x42;
L_8168:
    return 0x43;
L_816D:
    return 0x44;
L_8172:
    return 0x45;
L_8177:
    return 0x46;
L_817C:
    return 0x47;
L_8181:
    return 0x48;
L_8186:
    return 0x49;
L_818B:
    return 0x4a;
L_8190:
    return 0x4b;
L_8195:
    return 0x4c;
L_819A:
    return 0x4d;
L_819F:
    return 0x4e;
L_81A4:
    return 0x4f;
L_81A9:
    return 0x50;
L_81AE:
    return 0x51;
L_81B3:
    return 0x52;
L_81B8:
    return 0x53;
L_81BD:
    return 0x54;
L_81C2:
    return 0x55;
L_81C7:
    return 0x56;
L_81CC:
    return 0x57;
L_81D1:
    return 0x58;
L_81D6:
    return 0x59;
L_81DB:
    return 0x5a;
L_81E0:
    return 0x2e;
L_81E5:
    return 0x20;
L_81EA:
    return 0x30;
L_81EF:
    return 0x31;
L_81F4:
    return 0x32;
L_81F9:
    return 0x33;
L_81FE:
    return 0x34;
L_8203:
    return 0x35;
L_8208:
    return 0x36;
L_820D:
    return 0x37;
L_8212:
    return 0x38;
L_8217:
    return 0x39;
L_821C:
    return 0;
L_8290:
    si = ax - 2;
    if (?jb(ax - 2)) goto L_82A3;
    if ((unsigned)si >= (unsigned)0x38) goto L_82A3;
    si = si << 1;
    switch (si) {   /* si = (value - 2) * 2 */
    case 2: goto L_81EF;
    case 3: goto L_81F4;
    case 4: goto L_81F9;
    case 5: goto L_81FE;
    case 6: goto L_8203;
    case 7: goto L_8208;
    case 8: goto L_820D;
    case 9: goto L_8212;
    case 10: goto L_8217;
    case 11: goto L_81EA;
    case 12: goto L_82A3;
    case 13: goto L_82A3;
    case 14: goto L_82A3;
    case 15: goto L_82A3;
    case 16: goto L_81AE;
    case 17: goto L_81CC;
    case 18: goto L_8172;
    case 19: goto L_81B3;
    case 20: goto L_81BD;
    case 21: goto L_81D6;
    case 22: goto L_81C2;
    case 23: goto L_8186;
    case 24: goto L_81A4;
    case 25: goto L_81A9;
    case 26: goto L_82A3;
    case 27: goto L_82A3;
    case 28: goto L_82A3;
    case 29: goto L_82A3;
    case 30: goto L_815E;
    case 31: goto L_81B8;
    case 32: goto L_816D;
    case 33: goto L_8177;
    case 34: goto L_817C;
    case 35: goto L_8181;
    case 36: goto L_818B;
    case 37: goto L_8190;
    case 38: goto L_8195;
    case 39: goto L_82A3;
    case 40: goto L_82A3;
    case 41: goto L_82A3;
    case 42: goto L_82A3;
    case 43: goto L_82A3;
    case 44: goto L_81DB;
    case 45: goto L_81D1;
    case 46: goto L_8168;
    case 47: goto L_81C7;
    case 48: goto L_8163;
    case 49: goto L_819F;
    case 50: goto L_819A;
    case 51: goto L_82A3;
    case 52: goto L_81E0;
    case 53: goto L_82A3;
    case 54: goto L_82A3;
    case 55: goto L_82A3;
    case 56: goto L_82A3;
    case 57: goto L_81E5;
    default: goto L_82A3;
    }
L_82A3:
    goto L_821C;
}

/* 82A6 */
sub_82A6()
{
    /* locals 12 bytes */
    sub_0540(0);
    sub_03F4();
    sub_0540(1);
    sub_04E7(0);
    sub_0520(0);
    sub_0E06();
    sub_5B3F();
    l8 = 0;
    g_5016 = 0;
L_82DE:
    if (l8 >= 0xa) goto L_82F4;
    r1 = sub_026C();
    g_5016 = r1;
    if (r1 == 0x45) goto L_82F4;
    l8++;
    goto L_82DE;
L_82F4:
    if (g_5016 == 0x45) goto L_82FE;
    sub_8BEE();
L_82FE:
    sub_5DED();
    sub_7D10();
    g_500E = 1;
L_830A:
    sub_72D7();
    sub_083C(0x4fbe);
    sub_1826();
    sub_5B3F();
    sub_04AE(0);
    sub_0482();
    sub_17EB();
    ax = 3;
    ASM("int 0x63");
    sub_11A4(0x5018, 0x64, ax, 3);
    sub_6407();
    sub_646E();
    sub_0498();
    l4 = 0;
    g_0665 = 0;
    l6 = 0;
L_8352:
    if (l4 == 0) goto L_835B;
    goto L_8625;
L_835B:
    r2 = sub_5C5E();
    l4 = r2;
    if (g_0665 == 0) goto L_8379;
    sub_8984();
    sub_6407();
    BYTE(g_0658) = 0;
    g_0665 = 0;
L_8379:
    if (l6 != 0) goto L_83A4;
    l8 = 0x36;
L_8384:
    if (l8 >= 0xae) goto L_83A4;
    sub_11A4(0x5024, 0xa4, l8, 0);
    l8 += 0xc;
    goto L_8384;
L_83A4:
    if (l6 != 0x32) goto L_83C0;
    sub_07B1(8, 0x124, 0x3f);
    la = 0x124;
L_83C0:
    ax = l6;
    if (l6 <= 0x32) goto L_83E8;
    if (ax > 0x4d) goto L_83E8;
    la -= 4;
    sub_1B84(0, 1, 4, la, 0x3f);
L_83E8:
    if (l6 <= 0x4d) goto L_8405;
    sub_1B84(0, 1, 0, 0xb8, 0x3f);
L_8405:
    if (l6 != 0x53) goto L_8420;
    sub_11A4(0x5031, 0xd8, 0x40, 2);
L_8420:
    if (l6 != 0x5a) goto L_8454;
    sub_07B1(9, 0x124, 0x52);
    sub_1B84(1, 0, 4, 0x124, 0x52);
    la = 0x124;
L_8454:
    ax = l6;
    if (l6 <= 0x5a) goto L_847C;
    if (ax > 0x75) goto L_847C;
    la -= 4;
    sub_1B84(1, 0, 4, la, 0x52);
L_847C:
    if (l6 <= 0x75) goto L_8497;
    sub_1B84(1, 0, 0, 0xb8, 0x52);
L_8497:
    if (l6 != 0x7b) goto L_84B2;
    sub_11A4(0x5038, 0xd8, 0x53, 2);
L_84B2:
    if (l6 != 0x82) goto L_84E3;
    sub_07B1(0, 0x124, 0x65);
    sub_263F(4, 0x124, 0x65, 1);
    la = 0x124;
L_84E3:
    ax = l6;
    if (l6 <= 0x82) goto L_8508;
    if (ax > 0x9d) goto L_8508;
    la -= 4;
    sub_263F(4, la, 0x65, 1);
L_8508:
    if (l6 <= 0x9d) goto L_8523;
    sub_263F(0, 0xb8, 0x65, 1);
L_8523:
    if (l6 != 0xa3) goto L_853F;
    sub_11A4(0x503f, 0xd8, 0x66, 2);
L_853F:
    if (l6 != 0xb2) goto L_856B;
    sub_07B1(1, 0xb8, 0x78);
    sub_1E9D(1, 0, 0xb8, 0x78);
L_856B:
    if (l6 != 0xb7) goto L_8587;
    sub_11A4(0x5046, 0xd8, 0x79, 2);
L_8587:
    if (l6 != 0xc6) goto L_859B;
    sub_208A(0xb8, 0x8d);
L_859B:
    if (l6 != 0xcb) goto L_85B7;
    sub_11A4(0x504b, 0xd8, 0x8c, 2);
L_85B7:
    if (l6 != 0xda) goto L_85CB;
    sub_260E(0xb8, 0x9e);
L_85CB:
    if (l6 != 0xdf) goto L_85E7;
    sub_11A4(0x5053, 0xd8, 0x9f, 2);
L_85E7:
    l6 = l6 + 1;
    if ((l6 + 1) <= 0xfa) goto L_85F8;
    l6 = 0;
L_85F8:
    l8 = 0;
L_85FD:
    if (l8 < 0x2d) goto L_8606;
    goto L_8352;
L_8606:
    r3 = sub_023F(1);
    ax = r3;
    al = BYTE(g_0658);
    if (al == 0) goto L_8620;
    ah = 0;
    if ((ax & 0x80) != 0) goto L_8620;
    goto L_8352;
L_8620:
    l8++;
    goto L_85FD;
L_8625:
    g_4FE2 = 1;
    g_4FE0 = 3;
    ax = 1;
    bx = 3;
    if (g_500E != 2) goto L_8642;
    g_4FEA = ax;
    g_4FE8 = bx;
    goto L_8648;
L_8642:
    g_4FE8 = 0;
L_8648:
    sub_04AE(0);
    g_500C = 0;
    sub_89A4();
    g_500C = 1;
    sub_89A4();
    sub_5EEA();
    g_5010 = 1;
    ax = 1;
    if (g_500E != 2) goto L_8675;
    g_5012 = ax;
L_8675:
    g_500C = 0;
L_867B:
    if (g_4FE0 != 0) goto L_868C;
    if (g_4FE8 != 0) goto L_868C;
    goto L_830A;
L_868C:
    cl = 3;
    (g_500C << cl)->_4FDE = 0;
L_869B:
    cl = 3;
    si = g_500C << cl;
    l0 = g_500C << cl;
    if (((g_500C << cl)->_4FDE) != 0) goto L_86BD;
    if (si->_4FE0 == 0) goto L_86BD;
    sub_1A03();
    sub_86F1();
    goto L_869B;
L_86BD:
    if (g_500C != 0) goto L_86D9;
    if (g_4FE8 == 0) goto L_867B;
    g_500C = 1;
    g_5010 = 1;
    g_5012 = 1;
    goto L_867B;
L_86D9:
    if (g_4FE0 == 0) goto L_867B;
    g_500C = 0;
    g_5010 = 1;
    g_5012 = 1;
    goto L_867B;
}

/* 86F1 */
sub_86F1()
{
    /* locals 6 bytes */
    if (g_5016 == 0x45) goto L_8701;
    sub_8BEE();
L_8701:
    if (g_5010 != 0) goto L_870B;
    goto L_87E6;
L_870B:
    g_5010 = 0;
    sub_89CD();
    if (g_5012 != 0) goto L_871E;
    goto L_87E9;
L_871E:
    g_5012 = 0;
    sub_8D2D(0x4fee, 0x5059);
    if (g_500C != 0) goto L_8747;
    sub_8DF4(0x4fee, 0x5061);
    goto L_8754;
L_8747:
    sub_8DF4(0x4fee, 0x5063);
L_8754:
    sub_8A3B();
    l4 = 0;
L_875C:
    if (l4 >= 0xf) goto L_87D9;
    sub_11A4(0x4fee, 0x6c, 0, 1);
    sub_5F2E(1);
    sub_023F(0x14);
    sub_11A4(0x4fee, 0x6c, 0, 2);
    sub_5F2E(2);
    sub_023F(0x14);
    sub_11A4(0x4fee, 0x6c, 0, 3);
    sub_5F2E(3);
    sub_023F(0x14);
    l4++;
    goto L_875C;
L_87D9:
    sub_62D0();
    sub_5FA1(0);
    goto L_87E9;
L_87E6:
    sub_89E4();
L_87E9:
    BYTE(g_0658) = 0;
    sub_11A4(0x5065, 0x6c, 0, 3);
    sub_5DE0();
    sub_6345();
    sub_7A70(1);
    sub_5BB9();
L_8814:
    cl = 3;
    si = g_500C << cl;
    l0 = g_500C << cl;
    if (((g_500C << cl)->_4FDE) != 0) goto L_8881;
    if (si->_4FE4 != 0) goto L_8881;
    g_5014 = 0;
    sub_4939();
    sub_2C90();
    sub_3E2D();
    ax = g_5014;
    if (g_5014 >= 8) goto L_8868;
    l4 = (8 - ax) * 5;
L_8854:
    if (l4 <= 0) goto L_8868;
    sub_023F(1);
    l4--;
    goto L_8854;
L_8868:
    ax = g_5014;
    if (g_5014 <= 8) goto L_8879;
    sub_3AEF(ax - 8);
L_8879:
    sub_8B55();
    sub_89F2();
    goto L_8814;
L_8881:
    sub_4926();
    sub_7A63();
    l4 = 0x14;
L_888C:
    r1 = sub_47F8();
    if (r1 != 0) goto L_8899;
    if (l4 == 0) goto L_88DD;
L_8899:
    if (l4 == 0) goto L_88A3;
    l4--;
L_88A3:
    g_5014 = 0;
    sub_3E2D();
    sub_4939();
    sub_2C90();
    ax = g_5014;
    if (g_5014 >= 8) goto L_888C;
    l4 = (8 - ax) * 5;
L_88C9:
    if (l4 <= 0) goto L_888C;
    sub_023F(1);
    l4--;
    goto L_88C9;
L_88DD:
    sub_72D7();
    sub_4EE3();
    sub_5575();
    sub_3D2F();
    sub_6BCA();
    sub_2C58();
    cl = 3;
    if (((g_500C << cl)->_4FE4) == 0) goto L_8902;
    sub_7310();
L_8902:
    r2 = sub_5A94();
    if (r2 != 0) goto L_892A;
    cl = 3;
    ax = g_500C << cl;
    si = g_500C << cl;
    si->_4FE2++;
    l0 = ax;
    if (si->_4FE2 <= 0x3e8) goto L_8927;
    si->_4FE2 = 0x3e8;
L_8927:
    sub_89A4();
L_892A:
    cl = 3;
    si = g_500C << cl;
    l0 = g_500C << cl;
    if (si->_4FDE == 0) goto L_8957;
    si->_4FE0--;
    sub_6345();
    cl = 3;
    if (((g_500C << cl)->_4FE0) != 0) goto L_8957;
    sub_610B();
L_8957:
    cl = 3;
    ax = g_500C << cl;
    si = g_500C << cl;
    l0 = g_500C << cl;
    if (si->_4FE4 == 0) goto L_897F;
    si->_4FE2++;
    if (si->_4FE2 <= 0x3e8) goto L_897C;
    si->_4FE2 = 0x3e8;
L_897C:
    r3 = sub_89A4(?, ?, ?);
    return r3;
}

/* 8984 */
sub_8984()
{
    /* locals 2 bytes */
    if (g_500E != 1) goto L_8999;
    g_500E = 2;
    goto L_899F;
L_8999:
    g_500E = 1;
L_899F:
    return;
}

/* 89A4 */
sub_89A4()
{
    /* locals 2 bytes */
    cl = 3;
    (g_500C << cl)->_4FE4 = 0;
    sub_6A48();
    sub_56E8();
    r1 = sub_3B31();
    ax = r1;
    g_5010 = 1;
    return ax;
}

/* 89CD */
sub_89CD()
{
    sub_1826();
    sub_6B31();
    sub_3C93();
    sub_5777();
    sub_48A0();
    r1 = sub_2BC1();
    return r1;
}

/* 89E4 */
sub_89E4()
{
    sub_1A03();
    sub_48A0();
    r1 = sub_2BC1();
    return r1;
}

/* 89F2 */
sub_89F2()
{
    /* locals 2 bytes */
    r1 = sub_5A94();
    if (r1 == 0) goto L_8A06;
    r2 = sub_3AA5();
    if (r2 != 0) goto L_8A1E;
L_8A06:
    r3 = sub_5660();
    if (r3 == 0) goto L_8A1E;
    cl = 3;
    ax = g_500C << cl;
    (g_500C << cl)->_4FE4 = 1;
    goto L_8A2D;
L_8A1E:
    cl = 3;
    ax = g_500C << cl;
    (g_500C << cl)->_4FE4 = 0;
L_8A2D:
    return;
}

/* 8A32 */
sub_8A32()
{
    g_5014++;
    return;
}

/* 8A3B */
sub_8A3B()
{
    sub_11A4(0x506e, 0, 0, 3);
    r1 = sub_11A4(0x5089, 0x134, 0, 3);
    return r1;
}

/* 8A65 */
sub_8A65()
{
    /* locals 4 bytes */
    r1 = sub_8ABD();
    ax = r1;
    l2 = r1;
    if (r1 <= 8) goto L_8A85;
    dx = ax % 4;
    l2 = ax % 4;
    dx = dx + 5;
    l2 = dx + 5;
L_8A85:
    return l2;
}

/* 8A8D */
sub_8A8D()
{
    /* locals 2 bytes */
    cl = 3;
    if (((g_500C << cl)->_4FE2) <= 0xa) goto L_8AAB;
    return 0xa;
L_8AAB:
    cl = 3;
    return (g_500C << cl)->_4FE2;
}

/* 8ABD */
sub_8ABD()
{
    /* locals 2 bytes */
    cl = 3;
    return (g_500C << cl)->_4FE2;
}

/* 8AD5 */
sub_8AD5(a0)
{
    /* locals 2 bytes */
    cl = 3;
    ax = a0;
    (g_500C << cl)->_4FE2 = a0;
    return ax;
}

/* 8AF0 */
sub_8AF0(a0)
{
    /* locals 2 bytes */
    if (a0 != 1) goto L_8B04;
    return g_4FE0;
L_8B04:
    return g_4FE8;
}

/* 8B0C */
sub_8B0C(a0)
{
    /* locals 2 bytes */
    if (a0 != 1) goto L_8B1E;
    g_4FE0++;
    goto L_8B22;
L_8B1E:
    g_4FE8++;
L_8B22:
    r1 = sub_7A0B(?);
    return r1;
}

/* 8B2A */
sub_8B2A(a0)
{
    /* locals 2 bytes */
    cl = 3;
    ax = a0;
    (g_500C << cl)->_4FDE = a0;
    return ax;
}

/* 8B45 */
sub_8B45()
{
    return g_500C;
}

/* 8B4D */
sub_8B4D()
{
    return g_500E;
}

/* 8B55 */
sub_8B55()
{
    /* locals 6 bytes */
    al = BYTE(g_0658);
    ASM("int 0x66");
    l0 = ax;
    if (ax == 0x39) goto L_8B6D;
    if (ax != 0xb9) goto L_8BD8;
L_8B6D:
    sub_7CB3();
    sub_7FA2(0x28);
    sub_7E7C();
    sub_8A3B();
    r1 = sub_11A4(0x508b, 0x50, 0, 1);
    ax = r1;
L_8B93:
    ax = (uint8_t)(BYTE(g_0658));
    if (((uint8_t)(BYTE(g_0658))) != 0x39) goto L_8BA5;
    ax = l4;
    l4 = l4;
    goto L_8B93;
L_8BA5:
    if ((((uint8_t)(BYTE(g_0658))) & 0x80) == 0) goto L_8BB7;
    ax = l4;
    l4 = l4;
    goto L_8BA5;
L_8BB7:
    sub_8A3B();
    sub_62D0();
    sub_5FA1(0);
    sub_6345();
    r2 = sub_023F(0xc8);
    ax = r2;
    BYTE(g_0658) = 0;
    goto L_8BDB;
L_8BD8:
    r3 = sub_7CBE(?, ?, ?);
    return r3;
}

/* 8BE0 */
sub_8BE0()
{
    /* locals 2 bytes */
L_8BE6:
    l0 = l0;
    goto L_8BE6;
}

/* 8BEE */
sub_8BEE()
{
    /* locals 2 bytes */
    r1 = sub_8BE0(?);
    return r1;
}

/* 8BFC */
sub_8BFC()
{
    /* locals 4 bytes */
    l0 = ax;
    ax = ax | bx;
    if ((ax | bx) == 0) goto L_8C68;
    l2 = cx;
    if ((cx | dx) == 0) goto L_8C64;
    ax = l0;
    cx = l2;
    si = l0;
    if (l0 >= 0) goto L_8C23;
    ax = (~ax) -BORROW- -1;
    bx = -bx;
L_8C23:
    l0 = si ^ cx;
    if (cx >= 0) goto L_8C33;
    cx = (~cx) -BORROW- -1;
    dx = -dx;
L_8C33:
    l2 = 0x20;
    si = 0;
    di = 0;
L_8C3D:
    si = (unsigned)si >> 1;
    di = di RCR 1;
    ax = ax RCR 1;
    bx = bx RCR 1;
    if (?jae(bx RCR 1)) goto L_8C4B;
    di = di + dx;
    si = si +CARRY+ cx;
L_8C4B:
    l2--;
    if ((l2) != 0) goto L_8C3D;
    ax = (unsigned)ax >> 1;
    bx = bx RCR 1;
    if (l0 >= 0) goto L_8C68;
    ax = (~ax) -BORROW- -1;
    goto L_8C68;
L_8C64:
    ax = 0;
L_8C68:
    return;
}

/* 8C6D */
sub_8C6D(a0, a1)
{
    r1 = sub_0172(a0, a1);
    return r1;
}

/* 8C7D */
sub_8C7D()
{
    /* locals 4 bytes */
    l0 = cx;
    if ((cx | dx) != 0) goto L_8C91;
    ax = 0;
    goto L_8D28;
L_8C91:
    l2 = ax;
    ax = ax | bx;
    if ((ax | bx) != 0) goto L_8C9F;
    dx = 0;
    goto L_8D28;
L_8C9F:
    cx = l0;
    ax = l2;
    si = l2;
    if (l2 >= 0) goto L_8CB2;
    ax = (~ax) -BORROW- -1;
    bx = -bx;
L_8CB2:
    l0 = si ^ cx;
    si = 0;
    if (cx >= 0) goto L_8CC4;
    cx = (~cx) -BORROW- -1;
    dx = -dx;
L_8CC4:
    if (?jne) goto L_8CEB;
    if (dx < 0) goto L_8CE3;
    di = 0x20;
L_8CCD:
    bx = bx << 1;
    ax = ax RCL 1;
    si = si RCL 1;
    if ((unsigned)(si RCL 1) < (unsigned)dx) goto L_8CDA;
    si = si - dx;
    bx = bx + 1;
L_8CDA:
    di = di - 1;
    if ((di - 1) != 0) goto L_8CCD;
    cx = 0;
    dx = si;
    goto L_8D0C;
L_8CE3:
    bx = bx << 1;
    ax = ax RCL 1;
    dx = dx << 1;
    cx = cx RCL 1;
L_8CEB:
    di = 0x10;
L_8CEE:
    bx = bx << 1;
    ax = ax RCL 1;
    si = si RCL 1;
    if ((unsigned)(si RCL 1) < (unsigned)cx) goto L_8D03;
    if ((si RCL 1) != cx) goto L_8CFE;
    if ((unsigned)ax < (unsigned)dx) goto L_8D03;
L_8CFE:
    ax = ax - dx;
    si = si -BORROW- cx;
    bx = bx + 1;
L_8D03:
    di = di - 1;
    if ((di - 1) != 0) goto L_8CEE;
    cx = si;
    dx = ax;
    ax = 0;
L_8D0C:
    if (!(l0 & -32768)) goto L_8D1A;
    ax = (~ax) -BORROW- -1;
L_8D1A:
    if (!(l2 & -32768)) goto L_8D28;
    dx = -dx;
L_8D28:
    return;
}

/* 8D2D */
sub_8D2D(a0, a1)
{
    /* locals 4 bytes */
L_8D33:
    si = a0;
    a0++;
    di = a1;
    a1++;
    al = *(char*)di;
    *(char*)si = al;
    if (al != 0) goto L_8D33;
    return;
}

/* 8D4C */
sub_8D4C(a0, a1, a2)
{
    /* locals 20 bytes */
    *(char*)a0 = 0;
    if (a2 >= 2) goto L_8D65;
    return 0;
L_8D65:
    l4 = 0xb;
L_8D6A:
    si = l4 - 1;
    l4 = l4 - 1;
    *(si + BPOFF(8)) = LO((UMOD(0:a1,0xa)) + 0x30);
    dx = UMOD(0:a1,0xa);
    a1 = UDIV(0:a1,0xa);
    if (a1 != 0) goto L_8D6A;
    ax = 0xb - l4;
    cx = a2;
    l0 = 0xb - l4;
    if ((0xb - l4) < a2) goto L_8DAB;
    l4 += (ax + 1) - cx;
L_8DAB:
    l6 = 0;
L_8DB0:
    ax = l4;
    if (l4 >= 0xb) goto L_8DCD;
    si = a0 + l6;
    l4++;
    al = *(ax + BPOFF(8));
    *(char*)si = al;
    l6++;
    goto L_8DB0;
L_8DCD:
    ax = l6;
    *(char*)(a0 + l6) = 0;
    return ax;
}

/* 8DDD */
sub_8DDD(a0)
{
    dx = a0;
    ASM("in al, dx");
    ah = 0;
    return ax;
}

/* 8DE8 */
sub_8DE8(a0, a1)
{
    dx = a0;
    ax = a1;
    ASM("out dx, al");
    return;
}

/* 8DF4 */
sub_8DF4(a0, a1)
{
    /* locals 4 bytes */
L_8DFA:
    ax = (uint8_t)(*(char*)a0);
    if (((uint8_t)(*(char*)a0)) == 0) goto L_8E0A;
    a0++;
    goto L_8DFA;
L_8E0A:
    si = a0;
    a0++;
    di = a1;
    a1++;
    al = *(char*)di;
    *(char*)si = al;
    if (al != 0) goto L_8E0A;
    return;
}

/* 8E23 */
sub_8E23()
{
    if ((ax ^ cx) < 0) goto L_8E39;
    ax = ax - cx;
    if ((ax - cx) != 0) goto L_8E3C;
    ax = 0;
    if (bx == dx) goto L_8E3C;
    if ((unsigned)bx > (unsigned)dx) goto L_8E39;
    ax = ax - 1;
    goto L_8E3C;
L_8E39:
    ax = ax | 0x7fff;
L_8E3C:
    return ax;
}

