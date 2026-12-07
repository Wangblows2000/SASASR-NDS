/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211296c[];
s32 func_0209c578();
extern u8 data_02111b18[];

void func_020b0978(s32 p0, s32 p1) {
    func_0209c578(3, 4, 0x40, data_0211296c);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)data_02111b18;
    }
    *(u32 *)(v0 + 0xa4) = p1;
}

#pragma thumb reset
