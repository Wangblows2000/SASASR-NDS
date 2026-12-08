// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u32 f20;
} UnkStruct_0210d470;

extern UnkStruct_0210d470 data_0210d470;
extern u8 data_0210d478[];
extern volatile s32 data_02121e28;

u32 func_02077c78(u32 v);
s32 func_020b8d18(void *p);
void func_020d6ec8(s32 ms);

s32 func_02077b28(u32 a, u32 b, u32 c) {
    data_0210d470.f18 = func_02077c78(a);
    data_0210d470.f1c = func_02077c78(b);
    data_0210d470.f20 = func_02077c78(c);
    if (func_020b8d18(data_0210d478) < 0) {
        return -1;
    }
    while (data_02121e28 == 0) {
        func_020d6ec8(100);
    }
    return 0;
}

#pragma thumb reset
