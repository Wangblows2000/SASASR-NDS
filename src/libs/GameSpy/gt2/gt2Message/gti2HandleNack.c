#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[8]; u16 seq; } UnkStruct_020adfac_e;
typedef struct { u8 pad0[0x60]; s32 list; } UnkStruct_020adfac;

s32 gti2UShortFromBuffer(const u8 *, s32);
BOOL gti2ConnectionCommunicationError(UnkStruct_020adfac *);
s32 ArrayLength(s32);
UnkStruct_020adfac_e *ArrayNth(s32, s32);
s32 gti2SNDiff(u16, s32);
BOOL gti2ResendMessage(UnkStruct_020adfac *, UnkStruct_020adfac_e *);

BOOL gti2HandleNack(UnkStruct_020adfac *o, const u8 *data, s32 len) {
    volatile s32 lo;
    s32 hi;
    s32 n;
    s32 i;
    UnkStruct_020adfac_e *e;
    BOOL ret = FALSE;
    lo = gti2UShortFromBuffer(data, 0);
    if (len == 2) {
        hi = lo;
    } else if (len == 4) {
        hi = gti2UShortFromBuffer(data, 2);
    } else {
        if (gti2ConnectionCommunicationError(o)) ret = TRUE;
        return ret;
    }
    n = ArrayLength(o->list);
    for (i = 0; i < n; i++) {
        e = ArrayNth(o->list, i);
        if (gti2SNDiff(e->seq, lo) >= 0 && gti2SNDiff(e->seq, hi) <= 0) {
            if (!gti2ResendMessage(o, e)) return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
