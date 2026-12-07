/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212039c[];
void func_0208cd8c();
s32 func_0208e360();

s32 func_0208cd54(s32 p0) {
    s32 t0 = *(u32 *)data_0212039c;
    if (*(u8 *)((u8 *)*(u32 *)data_0212039c + 0x9) != 0) {
        return 0;
    }
    s32 t1 = func_0208e360(1, (u32)func_0208cd8c, t0, 0xc8);
    *(u32 *)t0 = t1;
    *(u16 *)((u8 *)t0 + 0x4) = 0;
    *(u16 *)((u8 *)t0 + 0x6) = p0;
    *(u8 *)((u8 *)t0 + 0x9) = 1;
    return 1;
}

#pragma thumb reset
