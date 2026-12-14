#include <nitro/types.h>
#include <w33/sock.h>

#pragma thumb on

void *__memcpy(void *, const void *, unsigned long);
s32 func_020b8ad8(s32 s, const void *buf, s32 len, s32 flags, W33SockAddr *to);

s32 func_0209bdd8(s32 s, const void *buf, s32 len, s32 flags, const W33SockAddr *to, s32 tolen) {
    W33SockAddr tmp;
    __memcpy(&tmp, to, sizeof(tmp));
    tmp.len = tolen;
    return func_0209bcf0(func_020b8ad8(s, buf, len, flags, &tmp), -1);
}

#pragma thumb reset
