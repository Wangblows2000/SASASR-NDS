/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3X_GetMtxStackLevelPJ(u8 *p0) {
    if ((((u32)0x4000600 >> 0xc) & *(volatile u32 *)0x4000600) != 0) {
        return -1;
    }
    *(u32 *)p0 = ((u32)(((u32)0x4000600 >> 0xd) & *(volatile u32 *)0x4000600) >> 0xd);
    return 0;
}

#pragma thumb reset
