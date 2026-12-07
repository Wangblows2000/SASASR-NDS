/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120378[];
s32 func_0208e3c8();
void func_0208a428();
s32 func_0208e360();

void func_0208a04c(void) {
    func_0208e3c8(0, *(u32 *)((u8 *)*(u32 *)data_02120378 + 0x14));
    s32 t0 = func_0208e360(1, (u32)func_0208a428, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)data_02120378 + 0x14) = t0;
}

#pragma thumb reset
