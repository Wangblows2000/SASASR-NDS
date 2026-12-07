/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];

void func_0208c098(void) {
    *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90) = 0xc;
}

#pragma thumb reset
