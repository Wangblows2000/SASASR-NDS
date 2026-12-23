#include <nitro/types.h>

s32 SOCL_SocketIsInvalid(s32 s);
s32 SOCL_SocketIsInTrash(s32 s);

#pragma thumb on

BOOL SOCL_IsClosed(s32 s) {
    if (s >= 0 && SOCL_SocketIsInvalid(s) && SOCL_SocketIsInTrash(s) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
