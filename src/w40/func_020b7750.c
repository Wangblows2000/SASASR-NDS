#include <nitro/types.h>

typedef struct {
    u8 pad[0xaf];
    s8 type;
} UnkStruct_Sock;

s32 func_020b78b0(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4);
s32 func_020b779c(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4);

#pragma thumb on

s32 func_020b7750(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 flags) {
    s32 ret;

    if (s->type == 4) {
        return func_020b78b0(s, buf, len, a3, a4);
    }
    ret = func_020b779c(s, buf, len, a3, a4);
    if (ret == -6 && (flags & 1)) {
        ret = func_020b78b0(s, buf, len, a3, a4);
    }
    return ret;
}

#pragma thumb reset
