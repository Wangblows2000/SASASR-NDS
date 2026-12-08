#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212034c;
s32 func_0208a074(void);
void func_02089254(s32 a);
void func_0208a04c(void);
void func_0207f11c(u32 fn);
void func_02088050(void);

void func_02088018(void) {
    s32 x;
    switch (func_0208a074()) {
    case 1:
        data_0212034c = 3;
        x = 6;
        break;
    case 0:
        data_0212034c = 1;
        x = 7;
        break;
    default:
        return;
    }
    func_02089254(x);
    func_0208a04c();
    func_0207f11c((u32)func_02088050);
}

#pragma thumb reset
