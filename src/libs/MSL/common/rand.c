#include <nitro/types.h>
#include "libs/MSL/common/rand.h"

#pragma thumb on

s32 rand(void) {
    s32 t0 = ((0x41c64e6d * *(u32 *)sNext_rand) + 0x3039);
    *(u32 *)sNext_rand = t0;
    return (0x7fff & ((u32)t0 >> 0x10));
}

void srand(s32 p0) {
    *(u32 *)sNext_rand = p0;
}

#pragma thumb reset

