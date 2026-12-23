#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on
u16 AOSS_NToHs(s32 x) {
    return (u16)((u8)(x >> 8) | ((x << 8) & 0xff00));
}

s32 AOSS_StrLen(const s8 *s) {
    s32 i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}
#pragma thumb reset

