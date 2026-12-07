/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126df4[];

s32 func_020c7804(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)data_02126df4 + 0x90);
    if ((u32)(s32)p0 >= (u32)*(u32 *)((u8 *)*(u32 *)(*(u32 *)data_02126df4 + 0x90) + 0x8)) {
        return 0;
    }
    return *(u32 *)((u8 *)(t0 + ((s32)p0 << 4)) + 0x14);
}

#pragma thumb reset
