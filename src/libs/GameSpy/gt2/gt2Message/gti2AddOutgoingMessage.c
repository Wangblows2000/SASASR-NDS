#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; u16 seq; s32 time; } UnkStruct_020ae510_e;
typedef struct { u8 pad0[0x58]; s32 unk58; u8 pad5c[4]; s32 list; } UnkStruct_020ae510;

s32 current_time(void);
s32 ArrayLength(s32);
void ArrayAppend(s32, void *);

BOOL gti2AddOutgoingMessage(UnkStruct_020ae510 *o, u16 seq, s32 len) {
    UnkStruct_020ae510_e e = {0};
    s32 n;
    e.pos = o->unk58;
    e.len = len;
    e.seq = seq;
    e.time = current_time();
    n = ArrayLength(o->list);
    ArrayAppend(o->list, &e);
    return ArrayLength(o->list) == n + 1 ? TRUE : FALSE;
}

#pragma thumb reset
