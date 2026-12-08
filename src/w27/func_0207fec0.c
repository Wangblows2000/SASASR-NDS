#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202c4;
s32 func_0208a074(void);
void func_02089254(s32 a);
void func_0208a04c(void);
void func_0207f11c(void (*cb)(void));
void func_0207fef8(void);

void func_0207fec0(void) {
    switch (func_0208a074()) {
    case 1:
        func_02089254(0xe);
        data_021202c4 = 1;
        break;
    case 0:
        func_02089254(7);
        break;
    default:
        return;
    }
    func_0208a04c();
    func_0207f11c(func_0207fef8);
}

#pragma thumb reset
