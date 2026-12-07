/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
extern u8 data_0212034c[];
void func_02087e28();
s32 func_0207f11c();
s32 func_02089254();
s32 func_0207c400();
void func_02087f2c();
s32 func_02089b48();
void func_02087dc0();

void func_02088050(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        if (*(u8 *)data_0212034c == 1) {
            func_0207f11c((u32)func_02087e28);
            return;
        }
        func_02089254(0xb);
        func_0207c400();
        *(u8 *)data_0212034c = 0;
        func_02089b48((u32)func_02087f2c);
        func_0207f11c((u32)func_02087dc0);
    }
}

#pragma thumb reset
