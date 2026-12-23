/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayNth();

s32 SBServerListNth(u8 *p0) {
    s32 t0 = ArrayNth(*(u32 *)((u8 *)p0 + 0x4));
    return *(u32 *)t0;
}

#pragma thumb reset
