/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
extern u8 data_0210e770[];
extern u8 data_0210e748[];
extern u8 data_0210e778[];

void func_0208ad44(s32 p0) {
    s32 t0 = *(u32 *)data_02120380;
    if (t0 != 0) {
        ((s32 (*)())t0)(0x8000000, data_0210e770, *(u32 *)((u8 *)data_0210e748 + (*(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40) << 2)), t0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40) = p0;
    s32 t1 = *(u32 *)data_02120380;
    if (t1 != 0) {
        ((s32 (*)())t1)(0x8000000, data_0210e778, *(u32 *)((u8 *)data_0210e748 + (*(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40) << 2)), t1);
    }
}

#pragma thumb reset
