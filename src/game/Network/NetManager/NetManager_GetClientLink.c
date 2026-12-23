/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetManager_GetClientLink(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

#pragma thumb reset
