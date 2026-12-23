/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndGetNextListObject(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        return *(u32 *)p0;
    }
    return *(u32 *)((u8 *)((s32)p1 + *(u16 *)((u8 *)p0 + 0xa)) + 0x4);
}

#pragma thumb reset
