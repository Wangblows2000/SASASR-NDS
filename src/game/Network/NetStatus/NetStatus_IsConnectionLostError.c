#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkStruct_020403e4;

extern UnkStruct_020403e4 sNetStatus;

BOOL NetStatus_IsConnectionLostError(void) {
    switch (sNetStatus.f4) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        return FALSE;
    case 6:
    case 7:
        return TRUE;
    }
}

#pragma thumb reset
