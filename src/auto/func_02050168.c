/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f6c();
s32 func_0206c650();

void func_02050168(s32 p0, u8 *p1) {
    s32 t0 = func_02043154(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = func_02043154(*(u32 *)data_027e018c);
        s32 t2 = func_02041f6c(t1, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
        if (t2 != 0) {
            func_0206c650(((u8 *)p1 + 0x14), 1);
            return;
        }
        func_0206c650(((u8 *)p1 + 0x14), 0);
        return;
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
