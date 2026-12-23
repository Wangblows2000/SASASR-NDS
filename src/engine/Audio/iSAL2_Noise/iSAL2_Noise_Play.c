/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_Play(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    ((s32 (*)())*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb0))(*(u32 *)((u8 *)p0 + 0x68), p0, *(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb0));
    return 0;
}

#pragma thumb reset
