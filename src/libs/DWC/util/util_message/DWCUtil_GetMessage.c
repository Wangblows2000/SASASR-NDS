/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtil_GetMessage(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x4) + *(u32 *)((u8 *)*(u32 *)p0 + ((u32)((s32)p1 << 0x10) >> 0xe)));
}

#pragma thumb reset
