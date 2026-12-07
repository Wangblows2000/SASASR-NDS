/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212037c[];
s32 func_020d4244();

void func_0208a9a0(void) {
    u32 t0 = *(u32 *)data_0212037c;
    u16 t1 = *(u16 *)t0;
    if (t1 == 4) {
        u16 t2 = *(u16 *)((u8 *)t0 + 0x2);
        u16 t3 = *(u16 *)((u8 *)t0 + 0xc);
        if (t2 == t3) {
            func_020d4244(t3, t2, t0);
        }
    }
}

#pragma thumb reset
