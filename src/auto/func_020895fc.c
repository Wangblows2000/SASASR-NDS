/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212036c[];
void func_020896c4();
s32 func_0208e360();

void func_020895fc(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)data_0212036c + 0x4) + 0x18) = 1;
    s32 t0 = func_0208e360(0, (u32)func_020896c4, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212036c + 0x4) + 0x14) = t0;
}

#pragma thumb reset
