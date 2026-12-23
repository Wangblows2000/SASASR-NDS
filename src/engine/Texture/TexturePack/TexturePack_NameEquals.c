#include <nitro/types.h>

#pragma thumb on

BOOL TexturePack_NameEquals(const s8 *name, const s8 *str) {
    s8 buf[16];
    s32 i;
    for (i = 0; i < 16; i++) {
        buf[i] = 0;
    }
    for (i = 0; i < 16 && str[i] != 0; i++) {
        buf[i] = str[i];
    }
    for (i = 0; i < 16; i++) {
        if (buf[i] != name[i]) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
