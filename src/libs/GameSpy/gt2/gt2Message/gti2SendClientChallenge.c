#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae690_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae690_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x14]; } UnkStruct_020ae690;

BOOL gti2BeginReliableMessage(UnkStruct_020ae690 *, s32, s32, BOOL *);
void gti2BufferWriteData(void *, const void *, s32);
BOOL gti2EndReliableMessage(UnkStruct_020ae690 *);

BOOL gti2SendClientChallenge(UnkStruct_020ae690 *o, const void *key) {
    BOOL dropped;
    BOOL r = TRUE;
    if (!gti2BeginReliableMessage(o, 1, o->ctx->hdrLen + 0x27, &dropped)) return FALSE;
    if (dropped) return r;
    gti2BufferWriteData(o->buf, key, 0x20);
    if (!gti2EndReliableMessage(o)) r = FALSE;
    return r;
}

#pragma thumb reset
