/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_02120270[];

void func_0207c93c(void) {
    s32 t0 = func_0208d638(0x10, 4);
    *(u32 *)data_02120270 = t0;
}

#pragma thumb reset
