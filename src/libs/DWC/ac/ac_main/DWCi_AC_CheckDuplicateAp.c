#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

s32 strncmp(const void *a, const void *b, u32 n);

s32 DWCi_AC_CheckDuplicateAp(void) {
    u8 i;
    u8 *o = sMemory_ac_main.blk10;
    u8 *base = o + 0x474;
    u8 sel = o[0xd13];
    s32 off = sel * 0xc0;
    u8 n;
    if (o[0xd0d] >= 6) {
        return 1;
    }
    n = o[0xd12];
    for (i = 0; i < n; i++) {
        if (i != sel && o[i * 4 + 0x445] < 6) {
            if (strncmp(base + off, base + i * 0xc0, *(u16 *)(o + i * 0xc0 + 0x47a)) == 0) {
                return 2;
            }
        }
    }
    return 1;
}

#pragma thumb reset
