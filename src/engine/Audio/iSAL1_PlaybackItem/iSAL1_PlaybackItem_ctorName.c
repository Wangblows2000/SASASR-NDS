/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Item_ctorName();
extern u8 iSAL1_PlaybackItem_vtable[];
extern u8 data_0210989c[];
s32 Audio_HashString();
s32 iSAL1_PlaybackItem_SetDefaults();

s32 iSAL1_PlaybackItem_ctorName(u8 *p0, s32 p1, s32 p2) {
    iSAL1_Item_ctorName();
    *(u32 *)p0 = (u32)iSAL1_PlaybackItem_vtable;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    *(u32 *)((u8 *)p0 + 0x4c) = 0;
    *(u32 *)((u8 *)p0 + 0x50) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    s32 t0 = Audio_HashString(data_0210989c);
    *(u32 *)((u8 *)p0 + 0x28) = t0;
    iSAL1_PlaybackItem_SetDefaults(p0);
    *(u32 *)((u8 *)p0 + 0x68) = p2;
    return (s32)p0;
}

#pragma thumb reset
