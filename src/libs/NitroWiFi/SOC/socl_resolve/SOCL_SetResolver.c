#include <nitro/types.h>

extern u32 CPSDnsIp[2];
extern u32 CPSMode;
void *SOCL_GetHostID(void);

#pragma thumb on

s32 SOCL_SetResolver(u32 a, u32 b) {
    if (SOCL_GetHostID() == NULL) {
        return -39;
    }
    CPSDnsIp[0] = a;
    if (a == 0) {
        CPSMode &= ~2;
        CPSDnsIp[1] = 0;
    } else {
        CPSMode |= 2;
        CPSDnsIp[1] = b;
    }
    return 0;
}

#pragma thumb reset
