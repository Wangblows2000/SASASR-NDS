/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b68[];
void func_020b27d8();
void func_020b27cc();
void func_020b27e4();
s32 func_0209b104();

void func_020b27f0(void) {
    if (*(u32 *)((u8 *)data_02121b68 + 0x4) == 0) {
        s32 t0 = func_0209b104(8, 0x64, 2, (u32)func_020b27cc, (u32)func_020b27d8, (u32)func_020b27e4);
        *(u32 *)((u8 *)data_02121b68 + 0x4) = t0;
    }
}

#pragma thumb reset
