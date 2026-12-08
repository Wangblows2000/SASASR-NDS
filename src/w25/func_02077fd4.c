// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211eb60[];

BOOL func_02078800(void);
BOOL func_020d7188(void *mq, void *msg, s32 flags);

s32 func_02077fd4(void) {
    s32 ret = -1;
    s32 more;
    u32 msg;
    if (func_02078800()) {
        do {
            func_020d7188(data_0211eb60, &msg, 1);
            if (msg == 14) {
                more = 0;
                ret = 0;
            } else {
                more = 0;
            }
        } while (more != 0);
    }
    return ret;
}

#pragma thumb reset
