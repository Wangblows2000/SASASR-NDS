#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae79c_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae79c_ctx *ctx; u8 padc[0x50 - 0xc]; u8 buf[0x38]; s32 unk88; s32 unk8c; } UnkStruct_020ae79c;

BOOL gti2BeginReliableMessage(UnkStruct_020ae79c *, s32, s32, BOOL *);
void gti2BufferWriteData(void *, const void *, s32);
BOOL gti2EndReliableMessage(UnkStruct_020ae79c *);

BOOL gti2SendAccept(UnkStruct_020ae79c *o) {
    BOOL dropped;
    if (!gti2BeginReliableMessage(o, 4, o->ctx->hdrLen + 7, &dropped)) return FALSE;
    if (dropped) return TRUE;
    return gti2EndReliableMessage(o) ? TRUE : FALSE;
}

#pragma thumb reset
