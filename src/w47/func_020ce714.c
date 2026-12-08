#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void func_020ce714(W47_GXDLInfo *p, s32 a, s32 b) {
    func_020ce66c(p, 0x25, (u32)(u16)a | ((u32)(u16)b << 16));
    func_020ce688(p, 1);
}

#pragma thumb reset
