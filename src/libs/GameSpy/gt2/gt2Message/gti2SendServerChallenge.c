#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae6dc_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae6dc_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; } UnkStruct_020ae6dc;

BOOL gti2BeginReliableMessage(UnkStruct_020ae6dc *, s32, s32, BOOL *);
void gti2BufferWriteData(void *, const void *, s32);
BOOL gti2EndReliableMessage(UnkStruct_020ae6dc *);

BOOL gti2SendServerChallenge(UnkStruct_020ae6dc *o, const void *a, const void *b) {
    BOOL dropped;
    if (!gti2BeginReliableMessage(o, 2, o->ctx->hdrLen + 0x47, &dropped)) return FALSE;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, a, 0x20);
    gti2BufferWriteData(o->buf, b, 0x20);
    if (!gti2EndReliableMessage(o)) return FALSE;
    o->unk8c = o->unk88;
    return TRUE;
}

#pragma thumb reset
