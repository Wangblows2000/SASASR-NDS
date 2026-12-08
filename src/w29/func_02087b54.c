#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120348;
s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_0207f11c(u32 fn);
void func_02087b88(void);

void func_02087b54(void) {
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        break;
    case 1:
        func_02089254(6);
        data_02120348 = 1;
        break;
    default:
        return;
    }
    func_0207f11c((u32)func_02087b88);
}

#pragma thumb reset
