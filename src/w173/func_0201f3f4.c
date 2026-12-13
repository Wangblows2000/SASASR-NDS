#include <nitro/types.h>

typedef struct { u8 pad0[0x49]; u8 f49; } UnkEnt_0201f3f4;

#pragma thumb on

UnkEnt_0201f3f4 *func_0201f3f4(UnkEnt_0201f3f4 **tab, s32 i)
{
    if (i < 0xc) {
        UnkEnt_0201f3f4 *e = tab[i];
        if (e->f49) {
            return e;
        }
    }
    return NULL;
}

#pragma thumb reset
