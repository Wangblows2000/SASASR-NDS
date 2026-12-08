#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff48[];
extern char data_0210ff5c[];
void func_020abe88(void *p, const char *msg);
int func_020a8388(void *p, int a1, int a2, int a3, void *cb, void *ud);

typedef struct { u32 w[0x81]; } Res_020a31b0;
typedef void (*Cb_020a31b0)(void *p, Res_020a31b0 *r, void *ud);

int func_020a31b0(u8 **p, int a1, int a2, int a3, Cb_020a31b0 cb, void *ud) {
    u8 *o;
    if (p == 0 || (o = *p) == 0 || a1 == 0)
        return 2;
    if (cb == 0) {
        func_020abe88(p, data_0210ff48);
        return 2;
    }
    if (*(u32 *)(o + 0x108) != 0) {
        Res_020a31b0 r = {0};
        cb(p, &r, ud);
        return 0;
    }
    if (*(u32 *)(o + 0x1f4) == 4) {
        func_020abe88(p, data_0210ff5c);
        return 2;
    }
    return func_020a8388(p, a1, a2, a3, (void *)cb, ud);
}

#pragma thumb reset
