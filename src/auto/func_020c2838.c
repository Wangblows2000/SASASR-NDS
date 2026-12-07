/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212513c[];
s32 func_020c4414();

void func_020c2838(void) {
    *(volatile u32 *)0x4000448 = 1;
    s32 t0 = *(u32 *)((u8 *)data_0212513c + 0x8);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212513c + 0x8) + 0x7c);
    if (t1 != 0) {
        if ((1 & t1) != 0) {
            *(u32 *)((u8 *)data_0212513c + 0x4) = 0;
        }
        if ((2 & t1) != 0) {
            *(u32 *)((u8 *)t0 + 0x74) = 0;
            func_020c4414(t0, 0);
        }
        *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212513c + 0x8) + 0x7c) = 0;
    }
    *(u32 *)((u8 *)data_0212513c + 0x8) = 0;
}

#pragma thumb reset
