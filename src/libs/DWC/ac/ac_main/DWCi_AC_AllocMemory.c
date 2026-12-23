#include <nitro/types.h>

#pragma thumb on

typedef s32 (*UnkCb_0206f0ac)(s32 a, s32 b);

typedef struct {
    UnkCb_0206f0ac cb;
    u8 pad[4];
    u8 flags;
} UnkStruct_0206f0ac;

UnkStruct_0206f0ac *DWCi_AC_GetMemory(s32 mask);

s32 DWCi_AC_AllocMemory(s32 mask, s32 arg) {
    s32 one = 1;
    UnkStruct_0206f0ac *p = DWCi_AC_GetMemory(1);
    if (!(p->flags & mask)) {
        p->flags |= (u8)mask;
        return p->cb(one, arg);
    }
    return 0;
}

#pragma thumb reset
