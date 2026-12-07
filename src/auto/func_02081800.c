/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02089298();
extern u8 data_021202e8[];
s32 func_02089254();
s32 func_0207f384();
void func_020816dc();
s32 func_0207f11c();

void func_02081800(s32 p0) {
    func_02089298();
    s32 v0;
    s32 v1;
    if ((s32)p0 == 0) {
        *(u8 *)data_021202e8 = 1;
        v0 = 0x10;
        v1 = 1;
    } else {
        *(u8 *)data_021202e8 = 2;
        v0 = 0x12;
        v1 = 2;
    }
    func_02089254(v0, v1);
    func_0207f384(0);
    func_0207f11c((u32)func_020816dc);
}

#pragma thumb reset
