#include <nitro/types.h>
#include <w40/swap.h>

s32 SOCL_SetResolver(u32 a, u32 b);

#pragma thumb on

s32 SOC_SetResolver(const u32 *a, const u32 *b) {
    return SOCL_SetResolver(W40_SWAP32(*a), W40_SWAP32(*b));
}

#pragma thumb reset
