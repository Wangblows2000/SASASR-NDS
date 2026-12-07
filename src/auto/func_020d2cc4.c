/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212956c[];
extern u8 data_0212954c[];

void func_020d2cc4(void) {
    if (*(u8 *)((u8 *)data_0212956c + 0x4) == 2) {
        s32 t0 = *(u32 *)((u8 *)data_0212954c + 0x1c);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)data_0212954c + 0x1c) + 0x4b2) == 0) {
            *(u8 *)((u8 *)data_0212956c + 0x8) = 9;
            *(u32 *)((u8 *)data_0212954c + 0x20) = t0;
        } else {
            *(u8 *)((u8 *)data_0212956c + 0x8) = 4;
            *(u32 *)((u8 *)data_0212954c + 0x20) = (t0 + 0x220);
        }
        *(u8 *)((u8 *)data_0212956c + 0x4) = 3;
    }
}

#pragma thumb reset
