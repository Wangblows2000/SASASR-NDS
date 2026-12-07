/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02077bc4();

void func_02077ad0(s32 p0, s32 p1, s32 p2) {
    func_02077bc4(p2, ((s32)p0 + ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1)), ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1));
    func_02077bc4(((s32)p2 + ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1)), p0, ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1));
    func_02077bc4(p0, p2, p1);
}

#pragma thumb reset
