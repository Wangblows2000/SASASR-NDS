#include <nitro/types.h>
#include <w40/swap.h>

s32 func_020b8614(u32 a, u32 b);

#pragma thumb on

s32 func_020b8c60(const u32 *a, const u32 *b) {
    return func_020b8614(W40_SWAP32(*a), W40_SWAP32(*b));
}

#pragma thumb reset
