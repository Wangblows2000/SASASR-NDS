/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120360[];
s32 func_0208d638();

void func_02088634(void) {
    if (*(u32 *)data_02120360 == 0) {
        s32 t0 = func_0208d638(0x1e60, 0x20);
        *(u32 *)data_02120360 = t0;
    }
}

#pragma thumb reset
