#include <nitro/types.h>

#pragma thumb on

s32 setsockopt(s32 s, s32 level, s32 opt, const void *val, s32 len);

BOOL SetReceiveBufferSize(s32 s, s32 val) {
    if (setsockopt(s, 0xffff, 0x1002, &val, 4) != -1) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
