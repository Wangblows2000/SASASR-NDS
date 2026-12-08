#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void func_020ce6e4(W47_GXDLInfo *p, fx32 x, fx32 y, fx32 z) {
    func_020ce66c(p, 0x24, ((x >> 6) & 0x3ff) | (((y >> 6) & 0x3ff) << 10) | (((z >> 6) & 0x3ff) << 20));
    func_020ce688(p, 1);
}

#pragma thumb reset
