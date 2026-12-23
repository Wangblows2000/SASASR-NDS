/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();

void FS_InitArchive(u8 *p0) {
    MI_CpuFill8(p0, 0, 0x5c);
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

#pragma thumb reset
