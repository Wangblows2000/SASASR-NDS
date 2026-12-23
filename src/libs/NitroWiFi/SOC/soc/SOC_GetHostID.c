#include <nitro/types.h>
#include <w40/swap.h>

u32 SOCL_GetHostID(void);

#pragma thumb on

u32 SOC_GetHostID(void) {
    u32 ip = SOCL_GetHostID();
    return W40_SWAP32(ip);
}

#pragma thumb reset
