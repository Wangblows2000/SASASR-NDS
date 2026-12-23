#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 *state; } UnkStruct_0212043c;
extern UnkStruct_0212043c sWork_dwc_friend;

BOOL DWCi_IsUpdatingServers(void) {
    BOOL ret = FALSE;
    if (sWork_dwc_friend.state != 0 && *sWork_dwc_friend.state == 1) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
