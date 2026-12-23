/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];

s32 CARDi_InitResourceLock(void) {
    *(u32 *)((u8 *)cardi_common + 0x14) = -3;
    *(u32 *)((u8 *)cardi_common + 0x18) = 0;
    *(u32 *)((u8 *)cardi_common + 0x24) = 0;
    *(u32 *)((u8 *)cardi_common + 0x20) = 0;
    *(u32 *)((u8 *)cardi_common + 0x1c) = 0;
    return 0;
}

#pragma thumb reset
