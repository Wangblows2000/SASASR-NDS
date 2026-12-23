#include <nitro/types.h>

#pragma thumb on
s32 AOSS_StrLen(const s8 *s) {
    s32 i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}
#pragma thumb reset
