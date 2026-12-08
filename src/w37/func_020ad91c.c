#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x9c - 0x10]; s32 list9c; } UnkStruct_020ad91c;

s32 func_0209ae5c(s32);
BOOL func_020ad804(UnkStruct_020ad91c *);
BOOL func_020ad040(UnkStruct_020ad91c *, s32, s32, s32, s32);
BOOL func_020acec4(UnkStruct_020ad91c *, s32, s32, s32);

BOOL func_020ad91c(UnkStruct_020ad91c *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) {
        if (!func_020ad804(o)) return FALSE;
    } else if (func_0209ae5c(o->list9c) != 0) {
        BOOL r = TRUE;
        if (!func_020ad040(o, 0, a1, a2, r)) r = FALSE;
        return r;
    } else {
        if (!func_020acec4(o, a1, a2, 1)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
