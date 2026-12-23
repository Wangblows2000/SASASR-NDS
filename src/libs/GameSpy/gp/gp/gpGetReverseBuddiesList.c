#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff48[];
extern char data_0210ff5c[];
void gpiSetErrorString(void *p, const char *msg);
int gpiOthersList(void *p, int a1, int a2, int a3, void *cb, void *ud);

typedef struct { u32 a; u32 b; u32 c; } Res_020a38b0;
typedef void (*Cb_020a38b0)(void *p, Res_020a38b0 *r, void *ud);

int gpGetReverseBuddiesList(u8 **p, int a1, int a2, int a3, Cb_020a38b0 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString(p, data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a38b0 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    return gpiOthersList(p, a1, a2, a3, (void *)cb, ud);
}

#pragma thumb reset
