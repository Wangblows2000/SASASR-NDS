// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02089000();
extern u8 data_021202d4[];
s32 func_02089298();
s32 func_02089254();
s32 func_0207f384();
s32 func_0207f334();
void func_0208094c();
s32 func_0207f11c();

void func_020809d0(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 2) {
        func_02089000();
        *(u8 *)data_021202d4 = 1;
        func_02089298(data_021202d4, 1);
        v0 = 0x10;
    } else {
        s32 v1;
        if (v0 == 3) {
            v1 = 2;
        } else {
            v1 = 0;
        }
        *(u8 *)data_021202d4 = v1;
        func_02089298(data_021202d4, v1);
        v0 = 0x12;
    }
    func_02089254(v0);
    func_0207f384(0);
    func_0207f334();
    func_0207f11c((u32)func_0208094c);
}

#pragma thumb reset
