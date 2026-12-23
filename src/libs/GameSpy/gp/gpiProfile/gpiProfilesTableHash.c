#include <nitro/types.h>

#pragma thumb on

s32 gpiProfilesTableHash(s32 *p, s32 n) {
    return *p % n;
}

#pragma thumb reset
