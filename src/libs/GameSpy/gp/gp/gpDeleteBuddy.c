#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
void gpiSetErrorString(void *p, const char *msg);
int gpiDeleteBuddy(void *p, int a1, int a2);

int gpDeleteBuddy(u8 **p, int a1) {
    u8 *o;
    int r;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    r = gpiDeleteBuddy(p, a1, 1);
    if (r == 0)
        return 0;
    return r;
}

#pragma thumb reset
