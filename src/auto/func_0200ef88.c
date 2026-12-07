/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0203c468();
extern u8 data_027e0188[];
s32 func_02039b7c();

void func_0200ef88(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4c) == 0) {
        s32 t0 = func_02038328(0x54);
        s32 v1 = t0;
        if (t0 != 0) {
            s32 t2 = func_0203c468(t0, v1);
            v1 = t2;
        }
        *(u32 *)((u8 *)p0 + 0x4c) = v1;
        func_02039b7c(*(u32 *)data_027e0188, v1, 1);
    }
}

#pragma thumb reset
