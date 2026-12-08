#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120324;
void func_02085e88(void);
void func_0207cb20(void);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_0207c864(s32 a);
void func_0207c1b4(s32 a);
void func_02089254(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02085ef8(void);

void func_02085e44(void) {
    data_02120324 = 0;
    func_02085e88();
    func_0207cb20();
    func_0207c708(0x37, -1, 0);
    func_0207c818(2);
    func_0207c864(0x24);
    func_0207c1b4(0);
    func_02089254(0xb);
    func_0207f11c(func_02085ef8);
}

#pragma thumb reset
