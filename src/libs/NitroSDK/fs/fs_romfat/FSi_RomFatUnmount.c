/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_IsArchiveTableLoaded();

void FSi_RomFatUnmount(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x20);
    FS_IsArchiveTableLoaded();
    *(u32 *)t0 = 0;
    *(u32 *)((u8 *)t0 + 0x4) = 0;
    *(u32 *)((u8 *)t0 + 0x8) = 0;
    *(u32 *)((u8 *)t0 + 0xc) = 0;
    *(u32 *)((u8 *)t0 + 0x10) = 0;
    *(u32 *)((u8 *)t0 + 0x14) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
}

#pragma thumb reset
