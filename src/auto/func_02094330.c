/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209195c();
s32 func_020996c0();
s32 func_0209998c();
s32 func_02094300();

void func_02094330(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t3 = func_0209195c();
    if (t3 == 0) {
        s32 t4 = func_020996c0();
        s32 t5 = *(u32 *)((u8 *)t4 + 0x7c8);
        if (t2 == t5) {
            s32 t6 = func_0209998c(t5, 0x7c8);
            if (t6 != 0) {
                if (*(u32 *)t6 == t0) {
                    func_02094300(t1);
                }
            }
        }
    }
}

#pragma thumb reset
