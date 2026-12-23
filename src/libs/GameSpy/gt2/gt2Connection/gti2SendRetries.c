#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0xc]; u32 time; } UnkStruct_020ad358_e;
typedef struct { u8 pad[0x60]; s32 list; } UnkStruct_020ad358;

s32 ArrayLength(s32);
UnkStruct_020ad358_e *ArrayNth(s32, s32);
BOOL gti2ResendMessage(UnkStruct_020ad358 *, UnkStruct_020ad358_e *);

BOOL gti2SendRetries(UnkStruct_020ad358 *o, u32 now) {
    s32 i;
    s32 n = ArrayLength(o->list);
    for (i = 0; i < n; i++) {
        UnkStruct_020ad358_e *e = ArrayNth(o->list, i);
        if (now - e->time > 1000) {
            if (!gti2ResendMessage(o, e)) return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
