#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120318;
s32 func_0207f5a0(void);
void func_0207f11c(void (*cb)(void));
void func_02089298(void);
void func_02089254(s32 a);
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207c410(void);
void func_02085848(void);
void func_0208598c(void);

void func_02085930(void) {
    switch (func_0207f5a0()) {
    case 2:
        data_02120318 = 1;
        func_0207f11c(func_02085848);
        break;
    case 4:
        data_02120318 = 0;
        func_02089298();
        func_02089254(9);
        func_02089e50(0xd, 1, 1, -1, 0);
        func_0207c410();
        func_0207f11c(func_0208598c);
        break;
    }
}

#pragma thumb reset
