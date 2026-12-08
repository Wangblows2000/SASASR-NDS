#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

s32 func_020b8a18(s32 s, W33SockAddr *addr);

s32 func_0209bd68(s32 s, const W33SockAddr *addr, s32 len) {
    W33SockAddr tmp = *addr;
    tmp.len = len;
    return func_0209bcf0(func_020b8a18(s, &tmp), -1);
}

#pragma thumb reset
