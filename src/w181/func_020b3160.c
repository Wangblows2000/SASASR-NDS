#include <nitro/types.h>

#pragma thumb on

s32 func_020b30ac(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z);

s32 func_020b3160(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 z) {
    return func_020b30ac(m, async, b, keys, nkeys, x, 0x80, z);
}

#pragma thumb reset
