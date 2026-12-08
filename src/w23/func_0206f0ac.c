#include <nitro/types.h>

#pragma thumb on

typedef s32 (*UnkCb_0206f0ac)(s32 a, s32 b);

typedef struct {
    UnkCb_0206f0ac cb;
    u8 pad[4];
    u8 flags;
} UnkStruct_0206f0ac;

UnkStruct_0206f0ac *func_0206f1cc(s32 mask);

s32 func_0206f0ac(s32 mask, s32 arg) {
    s32 one = 1;
    UnkStruct_0206f0ac *p = func_0206f1cc(1);
    if (!(p->flags & mask)) {
        p->flags |= (u8)mask;
        return p->cb(one, arg);
    }
    return 0;
}

#pragma thumb reset
