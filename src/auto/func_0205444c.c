/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206b3f0();
extern u8 data_02109004[];

s32 func_0205444c(u8 *p0) {
    func_0206b3f0();
    *(u32 *)p0 = (u32)data_02109004;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    return (s32)p0;
}

#pragma thumb reset
