/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
void func_02081b84();
s32 func_0208e360();
extern u8 data_021202ec[];
void func_020819a4();
s32 func_0207f11c();

void func_02081970(void) {
    s32 t0 = func_0207c3ac();
    if (t0 != -2) {
        s32 t1 = func_0208e360(1, (u32)func_02081b84, 0, 0x78);
        *(u32 *)((u8 *)data_021202ec + 0x4) = t1;
        func_0207f11c((u32)func_020819a4, data_021202ec);
    }
}

#pragma thumb reset
