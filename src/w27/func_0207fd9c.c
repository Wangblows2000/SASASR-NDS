#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207c410(void);
void func_0207f11c(void (*cb)(void));
void func_0207fde4(void);
void func_0207fec0(void);

void func_0207fd9c(void) {
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        func_0207f11c(func_0207fde4);
        break;
    case 1:
        func_02089254(6);
        func_02089e50(0x18, 0, 1, -1, 0);
        func_0207c410();
        func_0207f11c(func_0207fec0);
        break;
    }
}

#pragma thumb reset
