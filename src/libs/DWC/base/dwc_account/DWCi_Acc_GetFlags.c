/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlags(u8 *p0) {
    return (0x1fffff & ((u32)*(u32 *)p0 >> 0xb));
}

#pragma thumb reset
