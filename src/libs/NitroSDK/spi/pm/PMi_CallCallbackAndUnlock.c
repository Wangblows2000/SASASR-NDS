/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_pm[];

void PMi_CallCallbackAndUnlock(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWork_pm + 0x30);
    s32 t1 = *(u32 *)((u8 *)sWork_pm + 0x34);
    *(u32 *)((u8 *)sWork_pm + 0x2c) = 0;
    if (t0 != 0) {
        *(u32 *)((u8 *)sWork_pm + 0x30) = 0;
        ((s32 (*)())t0)(p0, t1, sWork_pm, 0);
    }
}

#pragma thumb reset
