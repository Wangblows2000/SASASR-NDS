/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202c8[];
extern u8 data_020fd91c[];
s32 func_02088174();

void func_02080858(void) {
    func_02088174(*(u32 *)((u8 *)data_021202c8 + 0x4), *(u8 *)((u8 *)data_020fd91c + *(u8 *)data_021202c8), *(u8 *)((u8 *)data_020fd91c + *(u8 *)data_021202c8));
}

#pragma thumb reset
