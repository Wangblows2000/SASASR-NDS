#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} UnkStruct_020ec838;

extern UnkStruct_020ec838 data_020ec838;
extern u64 data_02117638;

void func_020d2ffc(s32, void *, u32);

void func_02041008(s32 a) {
    if (a == data_020ec838.f14) {
        data_02117638++;
        func_020d2ffc(a, &data_02117638, 8);
    }
}

#pragma thumb reset
