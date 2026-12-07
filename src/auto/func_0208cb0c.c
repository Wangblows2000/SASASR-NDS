/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();

void func_0208cb0c(s32 p0) {
    s32 t0 = func_0208d638((((s32)((u8 *)p0 + 0x1) << 2) + 0x8), 4);
    *(u16 *)t0 = (u32)((u8 *)p0 + 0x1);
    *(u8 *)((u8 *)t0 + 0x2) = 0;
    *(u8 *)((u8 *)t0 + 0x3) = 0;
}

#pragma thumb reset
