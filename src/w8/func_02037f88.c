#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
    s32 f8;
    void *fc;
    u32 f10;
    u32 f14;
    u32 f18;
    s32 f1c;
} UnkStruct_02114f5c_02037f88;

extern UnkStruct_02114f5c_02037f88 data_02114f5c;

void *func_020383bc(u32);
void func_0203818c(UnkStruct_02114f5c_02037f88 *);

#pragma thumb on
void func_02037f88(void)
{
    data_02114f5c.f4 = 0;
    data_02114f5c.f1c = 0;
    data_02114f5c.fc = func_020383bc(0x2b2c00);
    while (data_02114f5c.fc == NULL) {
    }
    data_02114f5c.f0 = 0;
    data_02114f5c.f1 = 0;
    data_02114f5c.f10 = 0xf5800;
    data_02114f5c.f14 = 0x1bd000;
    data_02114f5c.f18 = 0x20;
    func_0203818c(&data_02114f5c);
}
#pragma thumb reset
