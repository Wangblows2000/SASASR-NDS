#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

s32 func_020b8a6c(s32 s, void *buf, s32 len, s32 flags, W33SockAddr *from);

s32 func_0209bda4(s32 s, void *buf, s32 len, s32 flags, W33SockAddr *from, s32 *fromlen) {
    s32 r;
    from->len = *fromlen;
    r = func_020b8a6c(s, buf, len, flags, from);
    *fromlen = from->len;
    return func_0209bcf0(r, -1);
}

#pragma thumb reset
