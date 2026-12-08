#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202d8;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02080e70(void);

void func_02080e3c(void) {
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        break;
    case 1:
        func_02089254(6);
        data_021202d8 = 1;
        break;
    default:
        return;
    }
    func_0207f11c(func_02080e70);
}

#pragma thumb reset
