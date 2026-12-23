#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

extern u8 kSsidFreespot[];
s32 strncmp(const void *a, const void *b, u32 n);

s32 DWCi_AC_GetFreespotApType(u8 *x) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u8 k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 6) {
        s32 n = 8;
        if (strncmp(x + 0xc, kSsidFreespot, n) == 0) {
            return n;
        }
    }
    return 0;
}

#pragma thumb reset
