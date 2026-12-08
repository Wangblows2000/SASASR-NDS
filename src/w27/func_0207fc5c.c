#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202c4;
void func_0207fc90(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c864(s32 a);
void func_0207f11c(void (*cb)(void));
void func_0207fce0(void);

void func_0207fc5c(void) {
    data_021202c4 = 0;
    func_0207fc90();
    func_0207cae0(0x12);
    func_0207c708(0x3b, -1, 0);
    func_0207c864(0x17);
    func_0207f11c(func_0207fce0);
}

#pragma thumb reset
