#include <nitro/types.h>

#pragma thumb on

BOOL func_020b8e3c(const char *name, u32 *out);

u32 func_0209be34(const char *name) {
    u32 v;
    if (func_020b8e3c(name, &v) == 0) {
        return (u32)-1;
    } else {
        return v;
    }
}

#pragma thumb reset
