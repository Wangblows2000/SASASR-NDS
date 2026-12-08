#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212031c;
s32 func_0207f5a0(void);
void func_0207f11c(void (*cb)(void));
void func_0207f610(void);
void func_02089298(void);
void func_02089254(s32 a);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207c410(void);
void func_02085b24(void);
void func_02085c90(void);

void func_02085bfc(void) {
    switch (func_0207f5a0()) {
    case 3:
        data_0212031c = 1;
        func_02089298();
        func_0207f610();
        func_0207f11c(func_02085b24);
        break;
    case 4:
        data_0212031c = 0;
        func_02089298();
        func_02089254(9);
        func_02089e50(0xd, 1, 1, -1, 0);
        func_0207c410();
        func_0207f11c(func_02085c90);
        break;
    case 5:
        data_0212031c = 0;
        func_02089298();
        func_02089254(0x12);
        func_02089e50(0xe, 1, 1, -1, 0);
        func_0207c410();
        func_0207f11c(func_02085c90);
        break;
    }
}

#pragma thumb reset
