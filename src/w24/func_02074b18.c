#include <nitro/types.h>

#pragma thumb on

BOOL func_020749d4(void *info);
BOOL func_02073eb8(void *info, u8 *buf);

BOOL func_02074b18(u8 *buf) {
    u8 info[0x14];
    if (!func_020749d4(info)) {
        return FALSE;
    }
    if (func_02073eb8(info, buf)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
