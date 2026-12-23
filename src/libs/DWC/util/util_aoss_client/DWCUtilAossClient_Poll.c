#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad[3];
    u8 *obj;
} UnkStruct_02120284;

extern UnkStruct_02120284 sWork_util_aoss_client;
BOOL AOSS_Run(void *p);

s32 DWCUtilAossClient_Poll(void) {
    u8 st;
    if (!AOSS_Run(sWork_util_aoss_client.obj)) {
        sWork_util_aoss_client.f0 = 1;
        return 1;
    }
    st = sWork_util_aoss_client.obj[0x116];
    if (st == 1 || (u8)(st + 253) <= 2) {
        return 0;
    }
    return 2;
}

#pragma thumb reset
