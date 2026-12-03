/* sound.c - PC speaker sound effects and music  (original CS:0339..03F3, 7227..8001)
 *
 * The speaker keeps timer 2 (port 42) at an inaudible high pitch (28h),
 * and the timer interrupt (channel 0, whose rate changes with the music pitch) produces the music
 * by toggling bit 1 of port 61 (pulse width = volume).
 * Sound effects change the pitch of timer 2.
 * The sound state is changed by soundint (7227), which runs at about 72.8 Hz.
 */
#include "dig.h"
#include "game.h"
#ifdef DIGVGA
#include "mus.h"
#endif

#define snd_mode    DW(0x248)      /* speaker mode inside the interrupt: 0 off 1 pulse 2 toggle */
#define snd_rate    DU(0x24a)      /* accumulator for calling soundint */
#define snd_acc     DU(0x24c)
#define snd_tick    DB(0x24e)
#define snd_pulse   DW(0x24f)      /* pulse width (loop count) */
#define snd_oldvec  DU(0x251)

#define soundflag   DW(0x4566)     /* sound on */
#define timerhooked DW(0x4568)
#define spkrmode    DW(0x456a)     /* 1 = interrupt mode */
#define t0mode      DW(0x456c)
#define t2val       DW(0x456e)     /* timer 2 value (sound effect pitch) */
#define t0val       DW(0x4570)     /* timer 0 value (music pitch) */
#define pulsewidth  DW(0x4572)
#define soundpause  DW(0x45d2)

static void soundddieoff(void);

/* 8DDD / 8DE8 */
u8 inp_(u16 port) { return sys_in(port); }
void outp_(u16 port, u8 v) { sys_out(port, v); }

/* 7FD5: timer 2 */
void sound_setfreq(u16 f)
{
    outp_(0x42, f & 0xff);
    outp_(0x42, f >> 8);
}

/* 7FA2: only when sound is on */
void sound_setfreq_on(u16 f)
{
    if (soundflag) {
        outp_(0x42, f & 0xff);
        outp_(0x42, f >> 8);
    }
}

/* 7E7C: turn off interrupt mode and sound via timer 2 */
void soundoff_(void)
{
    if (spkrmode == 1) {
        snd_mode = 0;
        spkrmode = 0;
        outp_(0x61, (inp_(0x61) & 0xfc) | 2 | 1);
    }
}

/* 7EB8: interrupt mode */
static void soundon_(void)
{
    snd_mode = t0mode;
    if (spkrmode == 0 && soundflag) {
        spkrmode = 1;
        outp_(0x61, (inp_(0x61) & 0xfc) | 2 | 1);
    }
}

/* 7DD9: change the timer 0 rate to match the music pitch */
static void setsoundmode(void)
{
    if (!soundflag)
        return;
    sound_setfreq(t2val);
    if (t0val < 1000 && t0mode == 2)
        t0val = 1000;
    if (t0val < 1000 && t0mode == 1)
        t0val = 1000;
    outp_(0x40, t0val & 0xff);
    outp_(0x40, t0val >> 8);
    if (t0val < 0x3e80)
        snd_rate = t0val << 2;
    else
        snd_rate = 0xffff;
    if (pulsewidth < 1)
        pulsewidth = 1;
    if (pulsewidth > 50)
        pulsewidth = 50;
    snd_pulse = pulsewidth;
    soundon_();
}

/* 0339: timer interrupt to the game handler (also turns off the diskette motor) */
static void hooktimer(void)
{
    sys_hook_timer(1);
    sys_setbios3f(sys_getbios3f() & 0xf0);
    sys_out(0x3f2, 0x0c);
}

/* 0374 */
static void unhooktimer(void)
{
    sys_out(0x40, 0xff);
    sys_out(0x40, 0xff);
    sys_hook_timer(0);
}

/* 7EFF */
void sound_settimer(void)
{
    if (timerhooked)
        return;
    hooktimer();
    snd_rate = 0xffff;
    outp_(0x40, 0);
    outp_(0x40, 0x40);
    timerhooked = 1;
}

/* 7F36 */
void sound_restoretimer(void)
{
    if (timerhooked) {
        unhooktimer();
        timerhooked = 0;
    }
    sound_setfreq_on(0x28);
    outp_(0x61, (inp_(0x61) & 0xfc) | 2 | 1);
    outp_(0x43, 0x36);
    outp_(0x40, 0);
    outp_(0x40, 0x80);
}

/* 7CC9 (unused): speaker off */

/* 7D10: sound setup */
void soundinit(void)
{
    outp_(0x43, 0xb6);
    outp_(0x42, 0x20);
    outp_(0x42, 0);
    outp_(0x61, (inp_(0x61) & 0xfc) | 2 | 1);
    outp_(0x43, 0x36);
    outp_(0x40, 0);
    outp_(0x40, 0x80);
    t0mode = 2;
    t0val = 0x2ee0;
    pulsewidth = 8;
    t2val = 0x28;
    spkrmode = 1;
    soundflag = 1;
    snd_mode = 0;
    timerhooked = 0;
    soundoff_();
    soundstop();
    sound_settimer();
    snd_rate = 0xffff;
    outp_(0x40, 0);
    outp_(0x40, 0x40);
}

/* ---------------- sound effects (start / stop / every frame) ---------------- */

/* 7430 / 7441 / 744E: gold bag falling */
void soundfall(void)       { DW(0x4576) = 1000; DW(0x4578) = 1; }
void soundfalloff(void)    { DW(0x457c) = 0; DW(0x4578) = 0; }
static void soundfallupdate(void)
{
    if (!DW(0x4578))
        return;
    if (DW(0x457c) < 1) {
        DW(0x457c)++;
        if (DW(0x457a))
            t2val = DW(0x4576);
    } else {
        DW(0x457c) = 0;
        if (DW(0x457a)) {
            DW(0x4576) += 50;
            DW(0x457a) = 0;
        } else
            DW(0x457a) = 1;
    }
}

/* 7497 / 74BC / 74C7: gold bag breaking */
void soundbreak(void)
{
    DW(0x4596) = 3;
    if (DW(0x4598) < 15000)
        DW(0x4598) = 15000;
    DW(0x4594) = 1;
}
static void soundbreakoff(void) { DW(0x4594) = 0; }
static void soundbreakupdate(void)
{
    if (!DW(0x4594))
        return;
    if (DW(0x4596)) {
        DW(0x4596)--;
        t2val = DW(0x4598);
    } else
        DW(0x4594) = 0;
}

/* 74EC / 7559 / 7564: gold bag wobbling */
static void soundwobbleupdate(void)
{
    if (!DW(0x457e))
        return;
    if (++DW(0x4580) > 63)
        DW(0x4580) = 0;
    switch (DW(0x4580)) {
    case 0x00: t2val = 0x7d0; break;
    case 0x10: t2val = 0x9c4; break;
    case 0x20: t2val = 0xbb8; break;
    case 0x30: t2val = 0x9c4; break;
    }
}
void soundwobble(void)     { DW(0x457e) = 1; }
void soundwobbleoff(void)  { DW(0x4580) = 0; DW(0x457e) = 0; }

/* 7571 / 7582 / 758F: bullet */
void soundfire(void)       { DW(0x4584) = 500; DW(0x4582) = 1; }
void soundfireoff(void)    { DW(0x4586) = 0; DW(0x4582) = 0; }
static void soundfireupdate(void)
{
    if (!DW(0x4582))
        return;
    if (DW(0x4586) == 1) {
        DW(0x4586) = 0;
        DW(0x4584) += DW(0x4584) / 55;
        t2val = DW(0x4584) + randno(DW(0x4584) >> 3);
        if (DW(0x4584) > 30000)
            soundfireoff();
    } else
        DW(0x4586)++;
}

/* 75E6 / 7600 / 760B: bullet explosion */
void soundexplode(void)
{
    DW(0x4590) = 1500;
    DW(0x4592) = 10;
    DW(0x458e) = 1;
    soundfireoff();
}
static void soundexplodeoff(void) { DW(0x458e) = 0; }
static void soundexplodeupdate(void)
{
    if (!DW(0x458e))
        return;
    if (DW(0x4592)) {
        i16 v = DW(0x4590) - (DW(0x4590) >> 3);
        DW(0x4592)--;
        t2val = v;
        DW(0x4590) = v;
    } else
        DW(0x458e) = 0;
}

/* 7646 / 7651 / 765E: bonus */
void soundbonus(void)      { DW(0x4588) = 1; }
void soundbonusoff(void)   { DW(0x458a) = 0; DW(0x4588) = 0; }
static void soundbonusupdate(void)
{
    if (!DW(0x4588))
        return;
    if (++DW(0x458a) > 15)
        DW(0x458a) = 0;
    if (DW(0x458a) >= 0 && DW(0x458a) <= 5)
        t2val = 0x4ce;
    else if (DW(0x458a) >= 8 && DW(0x458a) <= 13)
        t2val = 0x5e9;
}

/* 76C1 / 76CC / 76D7: one emerald */
static void soundemoff(void) { DW(0x459c) = 0; }
void soundem(void)           { DW(0x459c) = 1; }
static void soundemupdate(void)
{
    if (DW(0x459c)) {
        t2val = 1000;
        soundemoff();
    }
}

/* 76EC / 76F7 / 779B: eating emeralds in a row raises the pitch */
static void soundemeraldoff(void) { DW(0x45a0) = 0; }
void soundemerald(i16 emocttime)
{
    if (emocttime) {
        switch (DW(0x45a2)) {
        case 0x8e8: DW(0x45a2) = 0x7f0; break;
        case 0x7f0: DW(0x45a2) = 0x712; break;
        case 0x712: DW(0x45a2) = 0x6ac; break;
        case 0x6ac: DW(0x45a2) = 0x5f2; break;
        case 0x5f2: DW(0x45a2) = 0x54c; break;
        case 0x54c: DW(0x45a2) = 0x4b8; break;
        case 0x4b8: DW(0x45a2) = 0x474; scoreoctave(); break;
        case 0x474: DW(0x45a2) = 0x8e8; break;
        }
    } else
        DW(0x45a2) = 0x8e8;
    DW(0x459e) = 7;
    DW(0x45a4) = 0;
    DW(0x45a0) = 1;
}
static void soundemeraldupdate(void)
{
    if (!DW(0x45a0))
        return;
    if (DW(0x459e)) {
        if ((u16)DW(0x45a4) < 2)
            t2val = DW(0x45a2);
        if (++DW(0x45a4) > 7) {
            DW(0x45a4) = 0;
            DW(0x459e)--;
        }
    } else
        soundemeraldoff();
}

/* 77FC / 7807 / 782A: gold */
static void soundgoldoff(void) { DW(0x45be) = 0; }
void soundgold(void)
{
    DW(0x45c2) = 500;
    DW(0x45c4) = 4000;
    DW(0x45c6) = 30;
    DW(0x45c0) = 0;
    DW(0x45be) = 1;
}
static void soundgoldupdate(void)
{
    if (!DW(0x45be))
        return;
    if (DW(0x45c6))
        DW(0x45c6)--;
    else
        DW(0x45be) = 0;
    if (DW(0x45c0)) {
        DW(0x45c0) = 0;
        t2val = DW(0x45c2);
    } else {
        DW(0x45c0) = 1;
        t2val = DW(0x45c4);
    }
    DW(0x45c2) += DW(0x45c2) >> 4;
    DW(0x45c4) -= DW(0x45c4) >> 4;
}

/* 7886 / 7891 / 78AE: monster eaten */
static void soundeatmoff(void) { DW(0x45a6) = 0; }
void soundeatm(void)
{
    DW(0x45aa) = 20;
    DW(0x45ac) = 3;
    DW(0x45a8) = 2000;
    DW(0x45a6) = 1;
}
static void soundeatmupdate(void)
{
    if (!DW(0x45a6))
        return;
    if (DW(0x45ac)) {
        if (DW(0x45aa)) {
            if (DW(0x45aa) % 4 == 1)
                t2val = DW(0x45a8);
            if (DW(0x45aa) % 4 == 3)
                t2val = DW(0x45a8) - (DW(0x45a8) >> 4);
            DW(0x45aa)--;
            DW(0x45a8) -= DW(0x45a8) >> 4;
        } else {
            DW(0x45aa) = 20;
            DW(0x45ac)--;
            DW(0x45a8) = 2000;
        }
    } else
        DW(0x45a6) = 0;
}

/* 7928 / 7933 / 794A: digger dies */
static void soundddieoff(void) { DW(0x45ae) = 0; }
void soundddie(void)
{
    DW(0x45b0) = 0;
    DW(0x45b2) = bonus_imm[3];     /* originally 1000.  A spot the loader mistakenly patches with the bonus score */
    DW(0x45ae) = 1;
}
static void soundddieupdate(void)
{
    static const u16 tab[10] = { 0x4a38, 0x4650, 0x4268, 0x3e80, 0x3a98, 0x36b0, 0x32c8, 0x2ee0, 0x2af8, 0x2710 };
    if (!DW(0x45ae))
        return;
    DW(0x45b0)++;
    if (DW(0x45b0) >= 1 && DW(0x45b0) <= 10) {
        if (DW(0x45b0) == 1)
            musicoff();
        DW(0x45b2) = tab[DW(0x45b0) - 1];
    }
    if (DW(0x45b0) > 10)
        DW(0x45b2) += 500;
    if (DW(0x45b2) > 30000)
        soundddieoff();
    t2val = DW(0x45b2);
}

/* 7A00 / 7A0B / 7A1C: extra life */
static void soundlifeoff(void) { DW(0x45b4) = 0; }
void soundlife(void)           { DW(0x45b6) = 0x60; DW(0x45b4) = 1; }
static void soundlifeupdate(void)
{
    if (!DW(0x45b4))
        return;
    if ((DW(0x45b6) / 3) % 2 != 0)
        t2val = (DW(0x45b6) << 2) + 600;
    if (--DW(0x45b6) < 1)
        DW(0x45b4) = 0;
}

/* 7A63: stop music */
void musicoff(void)
{
    DW(0x45c8) = 0;
    DW(0x45d0) = 0;
#ifdef DIGVGA
    mus_stop();
#endif
}

/* 7A70: music (0 bonus, 1 game, 2 death) */
void music(i16 tune)
{
    DW(0x45ca) = tune;
    DW(0x45c8) = 0;
    DW(0x45cc) = 0;
    switch (tune) {
    case 0:
        DW(0x45d4) = 50; DW(0x45da) = 10; DW(0x45de) = 4; DW(0x45d8) = 20; DW(0x45d6) = 20;
        break;
    case 1:
        DW(0x45d8) = 8; DW(0x45da) = 15; DW(0x45de) = 1; DW(0x45d6) = 50; DW(0x45d4) = 50;
        break;
    case 2:
        DW(0x45d8) = 25; DW(0x45da) = 5; DW(0x45de) = 1; DW(0x45d6) = 50; DW(0x45d4) = 50;
        break;
    }
    DW(0x45d0) = 1;
    if (tune == 2)
        soundddieoff();
#ifdef DIGVGA
    mus_play(tune);                     /* AdLib arrangement (mus.c) */
#endif
}

/* 7B02: one music step */
static void musicupdate(void)
{
    u16 si;
    if (!DW(0x45d0))
        return;
    if (DW(0x45cc))
        DW(0x45cc)--;
    else {
        DW(0x45e2) = 0;
        DW(0x45e0) = 0;
        switch (DW(0x45ca)) {
        case 0:
            si = DW(0x45c8) << 1;
            DW(0x45cc) = DW(0x45e6 + si) * 3;
            DW(0x45dc) = DW(0x45cc) - 3;
            DW(0x45ce) = DW(0x45e4 + si);
            DW(0x45c8) += 2;
            if (DW(0x45e4 + (DW(0x45c8) << 1)) == 0x7d64)
                DW(0x45c8) = 0;
            break;
        case 1:
            si = DW(0x45c8) << 1;
            DW(0x45cc) = DW(0x4868 + si) * 6;
            DW(0x45dc) = 12;
            DW(0x45ce) = DW(0x4866 + si);
            DW(0x45c8) += 2;
            if (DW(0x4866 + (DW(0x45c8) << 1)) == 0x7d64)
                DW(0x45c8) = 0;
            break;
        case 2:
            si = DW(0x45c8) << 1;
            DW(0x45cc) = DW(0x4aae + si) * 10;
            DW(0x45dc) = DW(0x45cc) - 10;
            DW(0x45ce) = DW(0x4aac + si);
            DW(0x45c8) += 2;
            if (DW(0x4aac + (DW(0x45c8) << 1)) == 0x7d64)
                DW(0x45c8) = 0;
            break;
        }
    }
    DW(0x45e2)++;
    t0mode = 1;
    t0val = DW(0x45ce);
    if (DW(0x45e2) >= DW(0x45dc))
        DW(0x45e0) = 2;
    switch (DW(0x45e0)) {
    case 0:                                 /* attack */
        if (pulsewidth + DW(0x45d6) >= DW(0x45d4)) {
            DW(0x45e0) = 1;
            pulsewidth = DW(0x45d4);
        } else
            pulsewidth += DW(0x45d6);
        break;
    case 1:                                 /* sustain */
        if (pulsewidth - DW(0x45da) <= DW(0x45d8))
            pulsewidth = DW(0x45d8);
        else
            pulsewidth -= DW(0x45da);
        break;
    case 2:                                 /* release */
        if (pulsewidth - DW(0x45de) <= 1)
            pulsewidth = 1;
        else
            pulsewidth -= DW(0x45de);
        break;
    }
    if (pulsewidth == 1)
        t0val = 0x7d00;
}

/* 72D7: stop all sound */
void soundstop(void)
{
    soundfalloff();
    soundwobbleoff();
    soundfireoff();
    musicoff();
    soundbonusoff();
    soundexplodeoff();
    soundbreakoff();
    soundemoff();
    soundemeraldoff();
    soundgoldoff();
    soundeatmoff();
    soundddieoff();
    soundlifeoff();
}

/* 7CB3 / 7CBE */
void soundpauseon(void)  { soundpause = 1; }
void soundpauseoff(void) { soundpause = 0; }

/* 7227: one sound step (about 72.8 Hz from the timer interrupt) */
void soundint(void)
{
    if (g_soundon && !soundflag) {
        soundflag = 1;
        g_musicon = -1;
    }
    if (!g_soundon && soundflag) {
        soundflag = 0;
        sound_setfreq(0x28);
        soundoff_();
    }
    if (!soundflag || soundpause)
        return;
    t0val = 0x7d00;
    t2val = 0x28;
    if (g_musicon)
        musicupdate();
#ifdef DIGVGA
    if (mus_active())
        t0val = 0x7d00;                 /* music is played by AdLib: turn off only the speaker music */
#endif
    soundemeraldupdate();
    soundwobbleupdate();
    soundddieupdate();
    soundbreakupdate();
    soundgoldupdate();
    soundemupdate();
    soundexplodeupdate();
    soundfireupdate();
    soundeatmupdate();
    soundfallupdate();
    soundlifeupdate();
    soundbonusupdate();
    if (t0val != 0x7d00 && t2val == 0x28) {
        soundon_();
        setsoundmode();
    } else
        soundoff_();
    sound_setfreq_on(t2val);
}

/* 0397: timer interrupt */
void timer_isr(void)
{
    u32 s;
    if (snd_mode != 0) {
        if (snd_mode == 1) {
            u8 a = sys_in(0x61) | 2;
            sys_out(0x61, a);
            sys_pulse(snd_pulse);
            sys_out(0x61, a & 0xfd);
        } else
            sys_out(0x61, sys_in(0x61) ^ 2);
    }
    s = (u32)snd_acc + snd_rate;
    snd_acc = (u16)s;
    if (s > 0xffff) {
        snd_tick++;
        soundint();
    }
}

/* 7351: one step of the level-cleared music */
static void levdoneupdate(void)
{
    static const u16 tab[11] = { 0x8e8, 0x712, 0x5f2, 0x7f0, 0x6ac, 0x54c, 0x712, 0x5f2, 0x4b8, 0x474, 0x474 };
    if (soundflag) {
        if ((u16)DW(0x45ba) < 11)
            t2val = tab[DW(0x45ba)];
        DW(0x4572) = 50;
        t0val = t2val + 35;
        soundon_();
        setsoundmode();
        sound_setfreq_on(t2val);
        if (DW(0x45bc) > 0)
            DW(0x45bc)--;
        else {
            DW(0x45bc) = 20;
            if (++DW(0x45ba) > 10) {
                /* 7303 */
                soundpause = 0;
                DW(0x45b8) = 0;
            }
        }
    } else {
        sys_delay(100);
        DW(0x45b8) = 0;
    }
}

/* 7310: level-cleared music (waits until it ends) */
void soundlevdone(void)
{
    u8 last = 0;
    soundstop();
    DW(0x45ba) = 0;
    DW(0x45bc) = 20;
    DW(0x45b8) = 1;
    soundpause = 1;
    for (;;) {
        sys_idle();                         /* at every loop head (732E) */
        if (!DW(0x45b8))
            break;
        if (snd_tick == last)
            continue;
        levdoneupdate();
        last = snd_tick;
    }
}
