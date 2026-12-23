#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff48[];
void gpiSetErrorString(void *p, const char *msg);
int gpiProfileSearch(void *p, int a1, int a2, int a3, int a4, int a5, int a6, int z,
                  int a7, void *cb, void *ud);

typedef struct { u32 a; u32 b; u32 c; u32 d; } Res_020a313c;
typedef void (*Cb_020a313c)(void *p, Res_020a313c *r, void *ud);

int gpProfileSearchA(u8 **p, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  Cb_020a313c cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (cb == 0) {
        gpiSetErrorString(p, data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a313c r = {0};
        r.c = 0x601;
        cb(p, &r, ud);
        return 0;
    }
    return gpiProfileSearch(p, a1, a2, a3, a4, a5, a6, 0, a7, (void *)cb, ud);
}

#pragma thumb reset
