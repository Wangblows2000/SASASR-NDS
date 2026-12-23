/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetManager_GetMultibootParent(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x14);
}

#pragma thumb reset
