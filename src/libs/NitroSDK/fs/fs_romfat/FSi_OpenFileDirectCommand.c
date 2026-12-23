/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_OpenFileDirectCommand(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x30);
    *(u32 *)((u8 *)p0 + 0x24) = t0;
    *(u32 *)((u8 *)p0 + 0x2c) = t0;
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)p0 + 0x34);
    *(u32 *)((u8 *)p0 + 0x20) = *(u32 *)((u8 *)p0 + 0x38);
    return 0;
}

#pragma thumb reset
