#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac(void);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_0207fc34(void);
void func_0207f654(void);
void func_0207fb2c(void);

void func_0207faf4(void) {
    switch (func_0207c3ac()) {
    case 0:
        func_02089254(7);
        func_0207f11c(func_0207f654);
        break;
    case 1:
        func_02089254(6);
        func_0207fc34();
        func_0207f11c(func_0207fb2c);
        break;
    }
}

#pragma thumb reset
