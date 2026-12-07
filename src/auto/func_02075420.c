/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075024();

void func_02075420(u8 *p0, s32 p1, s32 p2) {
    func_02075024(p1, *(u32 *)((u8 *)p0 + 0x24), p2);
}

#pragma thumb reset
