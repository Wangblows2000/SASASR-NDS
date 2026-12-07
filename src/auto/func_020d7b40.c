/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_020d7aa4();

void func_020d7b40(s32 p0, s32 p1, s32 p2) {
    func_020d7aa4(p0, (((s32)p2 | ((s32)p1 & (-0x1000 << ((u32)(s32)((u8 *)p2 + -0x16) >> 1)))) | 1), p2);
}
