#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

s32 SOC_RecvFrom(s32 s, void *buf, s32 len, s32 flags, W33SockAddr *from);

s32 recvfrom(s32 s, void *buf, s32 len, s32 flags, W33SockAddr *from, s32 *fromlen) {
    s32 r;
    from->len = *fromlen;
    r = SOC_RecvFrom(s, buf, len, flags, from);
    *fromlen = from->len;
    return CheckRcode(r, -1);
}

#pragma thumb reset
