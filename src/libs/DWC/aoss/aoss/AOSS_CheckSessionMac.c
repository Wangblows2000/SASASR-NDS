// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossSessionId[];

s32 AOSS_MemCmp(const void *a, const void *b, u32 n);

s32 AOSS_CheckSessionMac(s32 type, const u8 *mac) {
    s32 ret = 0;
    s32 i;
    s32 found = 0;
    for (i = 0; i < 6; i++) {
        if (sAossSessionId[i] != 0) {
            found = 1;
            break;
        }
    }
    if (found) {
        if (AOSS_MemCmp(sAossSessionId, mac, 6) != 0) {
            ret = 1;
        }
    } else if (type != 0x1000) {
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
