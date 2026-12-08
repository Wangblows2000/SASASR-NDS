#include <nitro/types.h>
#include <w40/swap.h>

u32 func_020b8658(void);

#pragma thumb on

u32 func_020b8c34(void) {
    u32 ip = func_020b8658();
    return W40_SWAP32(ip);
}

#pragma thumb reset
