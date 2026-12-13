#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c14[];
BOOL func_020d7188(void *queue, void *msg, s32 flags);

u32 func_020b6f98(s32 flags) {
    u32 msg;
    if (func_020d7188(data_02121c14, &msg, flags)) {
        return msg;
    }
    return 0;
}

#pragma thumb reset
