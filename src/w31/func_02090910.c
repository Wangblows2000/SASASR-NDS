#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

BOOL func_02075744(void);
void func_02090cb0(void);
void func_020a3014(u32 *);
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
void func_020909c0(s32, s32);

void func_02090910(void) {
    if (data_02120450 == 0 || func_02075744()) {
        return;
    }
    switch (data_02120450->state) {
    case 0:
        break;
    case 1:
        func_02090cb0();
        break;
    case 2:
    case 3:
    case 4:
        if (data_02120450->unk0 && *data_02120450->unk0) {
            func_020a3014(data_02120450->unk0);
        }
        if (data_02120450->unk30) {
            if (60000 < func_020e7ef4((func_020d7dd8() - data_02120450->tick) << 6, 0x82ea)) {
                func_020909c0(6, 0xffff1172);
                data_02120450->unk30 = 0;
            }
        }
        break;
    case 5:
        break;
    }
}

#pragma thumb reset
