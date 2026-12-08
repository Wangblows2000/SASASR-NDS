#include <nitro/types.h>
#include <w40/swap.h>

u32 func_020b85e0(const char *name);

#pragma thumb on

BOOL func_020b8e3c(const char *name, u32 *out) {
    u32 a = func_020b85e0(name);

    if (a == 0) {
        return FALSE;
    }
    if (out != NULL) {
        *out = W40_SWAP32(a);
    }
    return TRUE;
}

#pragma thumb reset
