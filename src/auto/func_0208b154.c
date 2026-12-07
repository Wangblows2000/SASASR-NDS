/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad94();
s32 func_0208b7c8();
s32 func_0208b18c();
extern u8 data_02120380[];
extern u8 data_0210e824[];

void func_0208b154(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        func_0208ad94(t0);
        func_0208b7c8();
        return;
    }
    s32 t1 = func_0208b18c();
    if (t1 == 0) {
        s32 t2 = *(u32 *)data_02120380;
        if (t2 != 0) {
            ((s32 (*)())t2)(0x8000000, data_0210e824, t2);
        }
        func_0208b7c8();
    }
}

#pragma thumb reset
