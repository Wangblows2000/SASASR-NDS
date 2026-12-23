#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; s32 type; u16 seq; } UnkStruct_020addfc_e;
typedef struct { u8 pad0[0x44]; u8 *base; u8 pad48[0x5c - 0x48]; s32 list; u8 pad60[6]; u16 seq; } UnkStruct_020addfc;

s32 ArrayLength(s32);
UnkStruct_020addfc_e *ArrayNth(s32, s32);
BOOL gti2DeliverReliableMessage(UnkStruct_020addfc *, s32, u8 *, s32);
void gti2RemoveIncomingMessage(UnkStruct_020addfc *, UnkStruct_020addfc_e *, s32);

BOOL gti2DeliverBufferedMessages(UnkStruct_020addfc *o) {
    s32 i;
    UnkStruct_020addfc_e *e;
restart:
    for (i = ArrayLength(o->list) - 1; i >= 0; i--) {
        e = ArrayNth(o->list, i);
        if (e->seq == o->seq) {
            if (!gti2DeliverReliableMessage(o, e->type, o->base + e->pos, e->len)) return FALSE;
            gti2RemoveIncomingMessage(o, e, i);
            goto restart;
        }
    }
    return TRUE;
}

#pragma thumb reset
