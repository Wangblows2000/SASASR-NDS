/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 AudioFile_vtable[];
s32 Audio_Alloc();

s32 AudioFile_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)AudioFile_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x11) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = Audio_Alloc(4, 1, 0);
    *(u32 *)((u8 *)p0 + 0x1c) = t0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    if (t0 != 0) {
        *(u32 *)t0 = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
