#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    s32 state;    /* 0x0c */
    s32 unk10;
    u8 pad14[8];
    u32 start;    /* 0x1c */
    u32 timeout;  /* 0x20 */
} UnkStruct_020ad2f8;

void func_020aeaf4(UnkStruct_020ad2f8 *);
void func_020ad468(UnkStruct_020ad2f8 *);
BOOL func_020ace64(UnkStruct_020ad2f8 *, s32, s32, s32);

BOOL func_020ad2f8(UnkStruct_020ad2f8 *o, u32 now) {
    BOOL expired;
    if (o->state < 5) {
    expired = FALSE;
    if (o->unk10 != 0) {
        if (o->timeout != 0 && now - o->start > o->timeout) expired = TRUE;
    } else if (o->state < 4 && now - o->start > 60000) {
        expired = TRUE;
    }
    if (expired) {
        func_020aeaf4(o);
        func_020ad468(o);
        if (!func_020ace64(o, 6, 0, 0)) return FALSE;
    }
    }
    return TRUE;
}

#pragma thumb reset
