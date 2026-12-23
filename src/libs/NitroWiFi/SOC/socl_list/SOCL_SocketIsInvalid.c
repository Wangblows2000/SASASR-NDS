#include <nitro/types.h>

extern void *SOCLiSocketList;
void *SOCLi_SocketGetNextPtr(void *head, s32 s);

#pragma thumb on

BOOL SOCL_SocketIsInvalid(s32 s) {
    if (s <= 0 || SOCLi_SocketGetNextPtr(&SOCLiSocketList, s) == NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
