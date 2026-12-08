#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120348;
void func_02087a28(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_0207c864(s32 a);
void func_0207f11c(u32 fn);
void func_02087a98(void);

void func_020879ec(void) {
    data_02120348 = 0;
    func_02087a28();
    func_0207cae0(8);
    func_0207c708(0x38, -1, 0);
    func_0207c818(1);
    func_0207c864(0x27);
    func_0207f11c((u32)func_02087a98);
}

#pragma thumb reset
