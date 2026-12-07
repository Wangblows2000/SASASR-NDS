/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120350[];
void func_020881a0();
s32 func_0208e360();

void func_02088174(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)data_02120350 + 0x4) = ((s32)p0 + ((s32)p1 << 5));
    *(u32 *)((u8 *)data_02120350 + 0x8) = (((s32)p2 << 5) + 0x5000000);
    func_0208e360(1, (u32)func_020881a0, 0, 0x78);
}

#pragma thumb reset
