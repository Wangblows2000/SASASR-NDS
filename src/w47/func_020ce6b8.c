#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void func_020ce6b8(W47_GXDLInfo *p, fx32 s, fx32 t) {
    func_020ce66c(p, 0x22, (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16));
    func_020ce688(p, 1);
}

#pragma thumb reset
