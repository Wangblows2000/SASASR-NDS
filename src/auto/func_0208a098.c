/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120378[];
s32 func_020ce560();
void func_0208a0d4();
s32 func_0208e3c4();

void func_0208a098(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)data_02120378 + 0x1a) = (*(s8 *)((u8 *)*(u32 *)data_02120378 + 0x1a) - 0x1);
    func_020ce560(0x4000050, *(s8 *)((u8 *)*(u32 *)data_02120378 + 0x1a));
    if (*(s8 *)((u8 *)*(u32 *)data_02120378 + 0x1a) <= -12) {
        func_0208e3c4(p0, (u32)func_0208a0d4);
    }
}

#pragma thumb reset
