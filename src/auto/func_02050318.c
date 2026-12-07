/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f94();
extern u8 data_02118478[];
s32 func_0204ac08();
extern u8 data_027e0064[];
s32 func_020131d0();

void func_02050318(void) {
    func_02043154(*(u32 *)data_027e018c);
    s32 t0 = func_02041f94();
    s32 t1 = func_0204ac08(*(u32 *)data_02118478, t0, 1);
    if (t1 != 0) {
        s32 t2 = func_020131d0((*(u32 *)data_027e0064 + 0x174), *(u32 *)data_027e0064);
        *(u8 *)((u8 *)t1 + 0xe) = *(u8 *)t2;
        *(u8 *)((u8 *)t1 + 0xf) = *(u8 *)((u8 *)t2 + 0x1);
        *(u8 *)((u8 *)t1 + 0x10) = *(u8 *)((u8 *)t2 + 0x2);
    }
}

#pragma thumb reset
