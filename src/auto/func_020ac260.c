/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021115a0[];
s32 func_0209bd20();
s32 func_0209bd10();
s32 func_020ac85c();
extern u8 data_02121050[];
s32 func_0209c69c();

void func_020ac260(void) {
    s32 t0 = *(u32 *)((u8 *)data_021115a0 + 0x4);
    if (t0 != -1) {
        func_0209bd20(t0, 2);
        func_0209bd10(*(u32 *)((u8 *)data_021115a0 + 0x4));
    }
    *(u32 *)((u8 *)data_021115a0 + 0x4) = -1;
    func_020ac85c(data_021115a0, -1);
    s32 t1 = *(u32 *)((u8 *)data_02121050 + 0x28);
    if (t1 != 0) {
        func_0209c69c(t1);
        *(u32 *)((u8 *)data_02121050 + 0x28) = 0;
        *(u32 *)((u8 *)data_02121050 + 0x18) = 0;
        *(u32 *)((u8 *)data_02121050 + 0x8) = 0;
    }
}

#pragma thumb reset
