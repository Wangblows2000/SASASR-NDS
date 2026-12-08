#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202d8;
void func_02080d38(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c864(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02080d88(void);

void func_02080d04(void) {
    data_021202d8 = 0;
    func_02080d38();
    func_0207cae0(0x13);
    func_0207c708(0x3c, -1, 0);
    func_0207c864(0x1b);
    func_0207f11c(func_02080d88);
}

#pragma thumb reset
