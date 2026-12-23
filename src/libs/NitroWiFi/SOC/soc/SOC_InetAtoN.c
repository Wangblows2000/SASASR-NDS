#include <nitro/types.h>
#include <w40/swap.h>

u32 SOCL_InetAtoH(const char *name);

#pragma thumb on

BOOL SOC_InetAtoN(const char *name, u32 *out) {
    u32 a = SOCL_InetAtoH(name);

    if (a == 0) {
        return FALSE;
    }
    if (out != NULL) {
        *out = W40_SWAP32(a);
    }
    return TRUE;
}

#pragma thumb reset
