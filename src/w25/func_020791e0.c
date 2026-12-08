// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 data_0211ecf0;

BOOL func_02078ea4(void);
s32 func_020790c8(void);
void func_020d6ec8(s32 ms);

BOOL func_020791e0(void) {
    s32 more = 1;
    s32 ev;
    if (func_02078ea4()) {
        do {
            func_020d6ec8(10);
            for (ev = func_020790c8(); ev != 0; ev = func_020790c8()) {
                switch (ev) {
                case 4:
                case 5:
                    break;
                case 20:
                    more = 0;
                    break;
                default:
                    more = 0;
                    break;
                }
            }
        } while (more != 0);
    }
    if (data_0211ecf0.f54 != NULL) {
        data_0211ecf0.fc(data_0211ecf0.f54);
        data_0211ecf0.f54 = NULL;
    }
    return TRUE;
}

#pragma thumb reset
