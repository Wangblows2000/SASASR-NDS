/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202bc[];
s32 func_02089254();
extern u8 data_020fd8f8[];
extern u8 data_020fd8f6[];
extern u8 data_020fd8f4[];
extern u8 data_020fd8fa[];
s32 func_0207c9d0();

void func_0207fbec(s32 p0) {
    if ((s32)p0 != 1) {
        if ((s32)p0 != 3) {
            s32 t0 = *(u8 *)data_021202bc;
            *(u8 *)data_021202bc = (1 ^ *(u8 *)data_021202bc);
            func_02089254(8, t0);
            func_0207c9d0(*(u16 *)((u8 *)data_020fd8f4 + (*(u8 *)data_021202bc << 3)), *(u16 *)((u8 *)data_020fd8f8 + (*(u8 *)data_021202bc << 3)), *(u16 *)((u8 *)data_020fd8f6 + (*(u8 *)data_021202bc << 3)), *(u16 *)((u8 *)data_020fd8fa + (*(u8 *)data_021202bc << 3)));
        }
    }
}

#pragma thumb reset
