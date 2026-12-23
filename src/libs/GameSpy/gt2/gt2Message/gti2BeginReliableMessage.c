#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; s32 hdrLen; } UnkStruct_020ae558_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ae558_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 buf[0x14];   /* 0x50 */
    u16 seq64;      /* 0x64 */
    u16 seq66;      /* 0x66 */
} UnkStruct_020ae558;

extern u8 data_02111720[];
s32 gti2GetBufferFreeSpace(void *);
BOOL gti2ConnectionMemoryError(UnkStruct_020ae558 *);
BOOL gti2AddOutgoingMessage(UnkStruct_020ae558 *, u16, s32);
void gti2BufferWriteData(void *, const void *, s32);
void gti2BufferWriteByte(void *, u8);
void gti2BufferWriteUShort(void *, u16);

BOOL gti2BeginReliableMessage(UnkStruct_020ae558 *o, s32 type, s32 total, BOOL *dropped) {
    u16 plen = total - o->ctx->hdrLen;
    if (gti2GetBufferFreeSpace(o->buf) < total) {
        if (!gti2ConnectionMemoryError(o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (!gti2AddOutgoingMessage(o, o->seq64, total)) {
        if (!gti2ConnectionMemoryError(o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (o->ctx->mode == 2) {
        gti2BufferWriteData(o->buf, &plen, o->ctx->hdrLen);
    }
    gti2BufferWriteData(o->buf, data_02111720, 2);
    gti2BufferWriteByte(o->buf, type);
    gti2BufferWriteUShort(o->buf, o->seq64++);
    gti2BufferWriteUShort(o->buf, o->seq66);
    *dropped = FALSE;
    return TRUE;
}

#pragma thumb reset
