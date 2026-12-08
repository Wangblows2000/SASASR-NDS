#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; s32 type; u16 seq; } UnkStruct_020addfc_e;
typedef struct { u8 pad0[0x44]; u8 *base; u8 pad48[0x5c - 0x48]; s32 list; u8 pad60[6]; u16 seq; } UnkStruct_020addfc;

s32 func_0209ae5c(s32);
UnkStruct_020addfc_e *func_0209ae60(s32, s32);
BOOL func_020adbec(UnkStruct_020addfc *, s32, u8 *, s32);
void func_020adda0(UnkStruct_020addfc *, UnkStruct_020addfc_e *, s32);

BOOL func_020addfc(UnkStruct_020addfc *o) {
    s32 i;
    UnkStruct_020addfc_e *e;
restart:
    for (i = func_0209ae5c(o->list) - 1; i >= 0; i--) {
        e = func_0209ae60(o->list, i);
        if (e->seq == o->seq) {
            if (!func_020adbec(o, e->type, o->base + e->pos, e->len)) return FALSE;
            func_020adda0(o, e, i);
            goto restart;
        }
    }
    return TRUE;
}

#pragma thumb reset
