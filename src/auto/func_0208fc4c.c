/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];
void func_02090494();
s32 func_020a31b0();

void func_0208fc4c(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x18) != 0) {
        func_020a31b0(p0, *(u32 *)p1, 0, 0, (u32)func_02090494, 0);
    }
}

#pragma thumb reset
