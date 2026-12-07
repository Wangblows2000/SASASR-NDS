/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];
s32 func_02091b08();
s32 func_0208fd84();

void func_02091cc0(s32 p0, s32 p1) {
    if ((s32)p0 == 0) {
        *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x64) = p1;
        func_02091b08(3);
        func_0208fd84();
    } else {
        func_02091b08(0);
    }
    s32 t0 = *(u32 *)((u8 *)data_02120454 + 0x4);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x70);
    if (t1 != 0) {
        ((s32 (*)())t1)(p0, p1, *(u32 *)((u8 *)t0 + 0x74), t1);
    }
}

#pragma thumb reset
