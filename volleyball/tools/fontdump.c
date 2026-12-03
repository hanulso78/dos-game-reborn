/* DOSBox's BIOS ROM 8x8 font (F000:FA6E, 128 characters) to ROMFONT.BIN */
#include <stdio.h>
#include <sys/movedata.h>
#include <go32.h>
int main(void)
{
    unsigned char b[1024];
    FILE *f;
    dosmemget(0xFFA6E, 1024, b);
    f = fopen("ROMFONT.BIN", "wb");
    fwrite(b, 1, 1024, f);
    fclose(f);
    return 0;
}
