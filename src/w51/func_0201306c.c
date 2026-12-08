#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u8 fc;
} UnkRec_0201306c;

extern u32 data_021040d4[];
extern void *data_027e0064;

void func_020132d4(void *o, s32 n);
s32 func_0201314c(void *g);
UnkRec_0201306c *func_02013140(void *g, s32 idx);

static inline void Unlock_0201306c(void *o, s32 n)
{
    func_020132d4(o, n);
    func_02013140(data_027e0064, func_0201314c(data_027e0064))->fc = n + 1;
}

#pragma thumb on

void func_0201306c(void *o, u32 t)
{
    if (t >= data_021040d4[1]) {
        Unlock_0201306c(o, 0);
    }
    if (t >= data_021040d4[2]) {
        Unlock_0201306c(o, 1);
    }
    if (t >= data_021040d4[3]) {
        Unlock_0201306c(o, 2);
    }
    if (t >= data_021040d4[4]) {
        Unlock_0201306c(o, 3);
    }
    if (t >= data_021040d4[5]) {
        Unlock_0201306c(o, 4);
    }
    if (t >= data_021040d4[6]) {
        Unlock_0201306c(o, 5);
    }
}

#pragma thumb reset
