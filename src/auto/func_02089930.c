/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210e30c[];
s32 func_0207c7b0();
s32 func_0208c4dc();
extern u8 data_0212036c[];
void func_02089964();
s32 func_0208e360();

void func_02089930(s32 p0) {
    s32 t0 = func_0207c7b0(*(u32 *)((u8 *)data_0210e30c + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = func_0208c4dc(t0, 0, 4);
    *(u32 *)data_0212036c = t1;
    func_0208e360(1, (u32)func_02089964, 0, 0x78);
}

#pragma thumb reset
