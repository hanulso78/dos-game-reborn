/* ============================================================================
 *  swcomm.c  -  multiplayer stubs (see swcomm.h - this version does not support it)
 *  If forced with -m, -a, report it and exit.
 * ========================================================================== */
#include <stddef.h>
#include "swcomm.h"

unsigned char multbuff[512];

static void nonet(void)
{
    swend("Network and asynchronous play are not supported in this version", 0);
}

void initmult(int reset, const char *devname)
{
    (void)reset;
    (void)devname;
    nonet();
}

void initasyn(void)
{
    nonet();
}

void createmult(void) {}
void createasyn(void) {}
void multupdate(void) {}
void asynupdate(void) {}

unsigned short multkeys(OBJECTS *ob)
{
    (void)ob;
    return 0;
}

unsigned short asynkeys(OBJECTS *ob)
{
    (void)ob;
    return 0;
}

const char *multclos(int update)
{
    (void)update;
    return NULL;
}

const char *asynclos(void)
{
    return NULL;
}
