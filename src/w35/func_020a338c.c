#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
void func_020abe88(void *p, const char *msg);
int func_020a5518(void *p, int a1);

int func_020a338c(u8 **p, int a1) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        func_020abe88(p, data_0210ff5c);
        return 2;
    }
    return func_020a5518(p, a1);
}

#pragma thumb reset
