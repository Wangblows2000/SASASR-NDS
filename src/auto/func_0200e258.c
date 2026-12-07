/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02018270();
extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02043158();
s32 func_0203d2ec();

void func_0200e258(u8 *p0) {
    s32 t0 = func_02018270();
    if (t0 == 0) {
        s32 t1 = func_02042fb8(*(u32 *)data_027e018c);
        if (t1 != 0) {
            s32 t2 = func_02043158(*(u32 *)data_027e018c);
            s32 t3 = *(u32 *)((u8 *)p0 + 0x10);
            if (t3 != 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t3 + 0x18))(t3, t2, *(u32 *)((u8 *)*(u32 *)t3 + 0x18));
                func_0203d2ec(*(u32 *)((u8 *)p0 + 0x10));
            }
        }
    }
}

#pragma thumb reset
