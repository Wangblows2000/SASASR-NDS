/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 iSAL2_Noise_vtable[];
s32 iSAL1_PlaybackItem_dtorBase();
s32 _ZdlPv();

s32 iSAL2_Noise_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)iSAL2_Noise_vtable;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)())*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
    }
    iSAL1_PlaybackItem_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
