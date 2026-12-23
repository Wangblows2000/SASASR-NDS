#include <nitro/types.h>

#pragma thumb on

s32 ServerBrowserBeginUpdate2(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z);

s32 ServerBrowserLimitUpdate(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 z) {
    return ServerBrowserBeginUpdate2(m, async, b, keys, nkeys, x, 0x80, z);
}

#pragma thumb reset
