#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

s32 SOC_Connect(s32 s, W33SockAddr *addr);

s32 connect(s32 s, const W33SockAddr *addr, s32 len) {
    W33SockAddr tmp = *addr;
    tmp.len = len;
    return CheckRcode(SOC_Connect(s, &tmp), -1);
}

#pragma thumb reset
