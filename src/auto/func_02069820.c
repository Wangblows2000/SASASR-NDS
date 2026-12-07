/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_020679e0();
extern u8 data_02113a80[];
s32 func_01fffa40();

void func_02069820(s32 p0, s32 p1, s32 p2) {
    func_020679e0(p2);
    func_01fffa40(*(u32 *)data_02113a80, p0, ((s32)p1 << 2));
}
