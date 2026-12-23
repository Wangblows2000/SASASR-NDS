#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
void gpiSetErrorString(void *p, const char *msg);
int gpiSetInfos(void *p, int a1, int a2);

int gpSetInfosA(u8 **p, int a1, int a2) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    return gpiSetInfos(p, a1, a2);
}

#pragma thumb reset
