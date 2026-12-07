/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];
s32 func_0207d914();
s32 func_02089254();

void func_0207d458(void) {
    s32 t0 = *(u32 *)data_0212027c;
    s32 v1 = *(u8 *)((u8 *)*(u32 *)data_0212027c + 0x11d);
    if (*(u8 *)((u8 *)*(u32 *)data_0212027c + 0x11d) != 1) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    func_0207d914(v1, t0);
    func_02089254(1);
}

#pragma thumb reset
