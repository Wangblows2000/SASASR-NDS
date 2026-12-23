#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x50]; u8 buf[0x14]; } UnkStruct_020ae64c;

BOOL gti2BeginReliableMessage(UnkStruct_020ae64c *, s32, s32, BOOL *);
void gti2BufferWriteData(void *, const void *, s32);
BOOL gti2EndReliableMessage(UnkStruct_020ae64c *);

BOOL gti2SendAppReliable(UnkStruct_020ae64c *o, const void *data, s32 len) {
    BOOL dropped;
    BOOL r = FALSE;
    if (!gti2BeginReliableMessage(o, 0, len + 7, &dropped)) return r;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, data, len);
    if (gti2EndReliableMessage(o)) r = TRUE;
    return r;
}

#pragma thumb reset
