#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

u64 func_020d7dd8(void);
s32 func_020a3070(u32 *, u8 *, u8 *, u32, u32, u32, u32);
s32 func_02090a2c(s32);

void func_02090b90(u32 a0, s32 state) {
    u64 t = func_020d7dd8();
    data_02120450->tick = t;
    data_02120450->unk30 = 1;
    if (func_02090a2c(func_020a3070(data_02120450->unk0, data_02120450->unk48, data_02120450->unk148, 1, 0, a0, 0)) == 0) {
        data_02120450->state = state;
    }
}

#pragma thumb reset
