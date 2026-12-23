#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae7dc_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae7dc_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; } UnkStruct_020ae7dc;

BOOL gti2BeginReliableMessage(UnkStruct_020ae7dc *, s32, s32, BOOL *);
void gti2BufferWriteData(void *, const void *, s32);
BOOL gti2EndReliableMessage(UnkStruct_020ae7dc *);

BOOL gti2SendReject(UnkStruct_020ae7dc *o, const void *data, s32 len) {
    BOOL dropped;
    if (!gti2BeginReliableMessage(o, 5, len + 7 + o->ctx->hdrLen, &dropped)) return FALSE;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, data, len);
    return gti2EndReliableMessage(o) ? TRUE : FALSE;
}

#pragma thumb reset
