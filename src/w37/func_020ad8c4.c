#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x9c - 0x10]; s32 list9c; } UnkStruct_020ad8c4;

s32 func_0209ae5c(s32);
BOOL func_020ad040(UnkStruct_020ad8c4 *, s32, s32, s32, s32);
BOOL func_020acec4(UnkStruct_020ad8c4 *, s32, s32, s32);

BOOL func_020ad8c4(UnkStruct_020ad8c4 *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) return TRUE;
    if (func_0209ae5c(o->list9c) != 0) {
        return func_020ad040(o, 0, a1, a2, 0) ? TRUE : FALSE;
    }
    return func_020acec4(o, a1, a2, 0) ? TRUE : FALSE;
}

#pragma thumb reset
