/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SaveData_ClearBit(s32 p0, s32 p1, s32 p2) {
    u8 t0 = *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3));
    *(u8 *)((u8 *)p2 + ((u32)(s32)p1 >> 3)) = (t0 & ((u32)(~(1 << ((s32)p1 & 7)) << 0x18) >> 0x18));
}

#pragma thumb reset
