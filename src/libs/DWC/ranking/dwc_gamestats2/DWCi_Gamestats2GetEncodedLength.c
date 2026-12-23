#include <nitro/types.h>

#pragma thumb on

u32 DWCi_Gamestats2GetEncodedLength(u32 x) {
    return (x / 3 + (x % 3 != 0 ? 1 : 0)) * 4;
}

#pragma thumb reset
