#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff38[];
void func_020abe88(void *p, const char *msg);

typedef struct { u32 a; u32 b; } Pair_020a303c;

int func_020a303c(u8 **p, u32 idx, u32 a, u32 b) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (idx >= 9) {
        func_020abe88(p, data_0210ff38);
        return 2;
    }
    ((Pair_020a303c *)(o + 0x1a8))[idx].a = a;
    ((Pair_020a303c *)(o + 0x1a8))[idx].b = b;
    return 0;
}

#pragma thumb reset
