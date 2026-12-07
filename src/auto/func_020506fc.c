/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f94();
extern u8 data_02118478[];
s32 func_0204ac08();

void func_020506fc(s32 p0, u8 *p1) {
    func_02043154(*(u32 *)data_027e018c);
    s32 t0 = func_02041f94();
    s32 t1 = func_0204ac08(*(u32 *)data_02118478, t0, 1);
    if (t1 != 0) {
        s32 t2 = *(u8 *)((u8 *)t1 + 0xa);
        if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
            *(u8 *)((u8 *)t1 + 0xa) = (t2 & ~4);
            return;
        }
        *(u8 *)((u8 *)t1 + 0xa) = (4 | t2);
    }
}

#pragma thumb reset
