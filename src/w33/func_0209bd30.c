#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

s32 func_020b89f8(s32 s, W33SockAddr *addr);

s32 func_0209bd30(s32 s, const W33SockAddrIn *addr, s32 len) {
    W33SockAddr tmp;
    if (addr->port == 0) {
        return 0;
    }
    tmp = *(const W33SockAddr *)addr;
    tmp.len = len;
    return func_0209bcf0(func_020b89f8(s, &tmp), -1);
}

#pragma thumb reset
