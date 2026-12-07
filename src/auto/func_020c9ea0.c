/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d86f4();
s32 func_020c9e20();
s32 func_020c9b84();
void func_020c9df0();
s32 func_020c9790();

void func_020c9ea0(s32 p0) {
    if ((s32)p0 == 0) {
        func_020d86f4();
    }
    func_020c9e20(0, 0, 0);
    func_020c9b84(p0);
    func_020c9790((u32)func_020c9df0, 0);
}

#pragma thumb reset
