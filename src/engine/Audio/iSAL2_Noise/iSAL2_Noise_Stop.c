/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_Stop(u8 *p0) {
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)())*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
        *(u32 *)((u8 *)p0 + 0x7c) = 0;
        return 0;
    }
    return 1;
}

#pragma thumb reset
