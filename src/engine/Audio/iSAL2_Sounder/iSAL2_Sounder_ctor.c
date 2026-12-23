/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_ctor();
extern u8 iSAL2_Sounder_vtable[];
extern u8 sSounderStatics[];

s32 iSAL2_Sounder_ctor(u8 *p0) {
    iSAL2_Noise_ctor();
    *(u32 *)p0 = (u32)iSAL2_Sounder_vtable;
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)sSounderStatics + 0x8);
    *(u32 *)((u8 *)p0 + 0xcc) = 0;
    *(u32 *)((u8 *)p0 + 0xd0) = 0;
    *(u32 *)((u8 *)p0 + 0xc8) = 0;
    *(u16 *)((u8 *)p0 + 0xac) = 0;
    *(u16 *)((u8 *)p0 + 0xaa) = 0x2710;
    *(u32 *)((u8 *)p0 + 0xbc) = 0x1000;
    *(u32 *)((u8 *)p0 + 0xb8) = -4096;
    *(u32 *)((u8 *)p0 + 0xb0) = 0x29;
    *(u32 *)((u8 *)p0 + 0xb4) = 0x2000;
    *(u32 *)((u8 *)p0 + 0xd4) = 0;
    *(u8 *)((u8 *)p0 + 0xd8) = 0;
    return (s32)p0;
}

#pragma thumb reset
