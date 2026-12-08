#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0xc]; u32 time; } UnkStruct_020ad358_e;
typedef struct { u8 pad[0x60]; s32 list; } UnkStruct_020ad358;

s32 func_0209ae5c(s32);
UnkStruct_020ad358_e *func_0209ae60(s32, s32);
BOOL func_020aeb58(UnkStruct_020ad358 *, UnkStruct_020ad358_e *);

BOOL func_020ad358(UnkStruct_020ad358 *o, u32 now) {
    s32 i;
    s32 n = func_0209ae5c(o->list);
    for (i = 0; i < n; i++) {
        UnkStruct_020ad358_e *e = func_0209ae60(o->list, i);
        if (now - e->time > 1000) {
            if (!func_020aeb58(o, e)) return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
