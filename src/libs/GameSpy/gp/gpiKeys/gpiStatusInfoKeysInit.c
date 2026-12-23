/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gpiStatusInfoKeyFree();
s32 ArrayNew();
extern u8 data_02110bf4[];
s32 gpiSetErrorString();

s32 gpiStatusInfoKeysInit(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = ArrayNew(8, 1, (u32)gpiStatusInfoKeyFree);
    *(u32 *)((u8 *)t0 + 0x3b4) = t1;
    if (t1 == 0) {
        gpiSetErrorString(p0, data_02110bf4);
        return 1;
    }
    return 0;
}

#pragma thumb reset
