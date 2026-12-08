#include <nitro/types.h>
#include <w47/g3b.h>

#pragma thumb on

void func_020ce75c(W47_GXDLInfo *p, u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pltt, u32 addr) {
    func_020ce66c(p, 0x2a, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pltt << 29));
    func_020ce688(p, 1);
}

#pragma thumb reset
