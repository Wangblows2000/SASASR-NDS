#include <nitro/types.h>

#pragma thumb on

BOOL SOC_InetAtoN(const char *name, u32 *out);

u32 inet_addr(const char *name) {
    u32 v;
    if (SOC_InetAtoN(name, &v) == 0) {
        return (u32)-1;
    } else {
        return v;
    }
}

#pragma thumb reset
