/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_RoundUp4();

s32 SOCLi_GetSizeCommandPipe(u8 *p0) {
    s32 t0 = SOCLi_RoundUp4((*(u8 *)((u8 *)p0 + 0x3) << 2));
    s32 t1 = SOCLi_RoundUp4(*(u16 *)p0);
    return (t0 + t1);
}

#pragma thumb reset
