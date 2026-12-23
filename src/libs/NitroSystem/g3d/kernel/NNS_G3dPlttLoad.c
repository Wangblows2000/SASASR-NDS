/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_BeginLoadTexPltt();
s32 GX_LoadTexPltt();
s32 GX_EndLoadTexPltt();

void NNS_G3dPlttLoad(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        GX_BeginLoadTexPltt();
    }
    GX_LoadTexPltt(((s32)p0 + *(u32 *)((u8 *)p0 + 0x38)), ((u32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x10) >> 0xd), (*(u16 *)((u8 *)p0 + 0x30) << 3));
    s32 t0 = *(u16 *)((u8 *)p0 + 0x32);
    s32 t1 = (1 | *(u16 *)((u8 *)p0 + 0x32));
    *(u16 *)((u8 *)p0 + 0x32) = t1;
    if ((s32)p1 != 0) {
        GX_EndLoadTexPltt(t1, t0);
    }
}

#pragma thumb reset
