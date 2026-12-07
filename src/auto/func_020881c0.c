/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120350[];
void func_020881dc();
s32 func_0208e360();

void func_020881c0(s32 p0) {
    *(u32 *)((u8 *)data_02120350 + 0x4) = p0;
    func_0208e360(1, (u32)func_020881dc, 0, 0x78);
}

#pragma thumb reset
