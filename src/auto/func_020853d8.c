/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212030c[];
extern u8 data_020fda88[];
s32 func_02088174();

void func_020853d8(void) {
    func_02088174(*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212030c + 0x8) + 0x10), *(u8 *)((u8 *)data_020fda88 + (*(u8 *)data_0212030c - 0xb)), *(u8 *)((u8 *)data_020fda88 + (*(u8 *)data_0212030c - 0xb)));
}

#pragma thumb reset
