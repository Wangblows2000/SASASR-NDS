#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; s32 hdrLen; } UnkStruct_020ae8b0_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ae8b0_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 *bufBase;   /* 0x50 */
    s32 unk54;
    s32 bufPos;    /* 0x58 */
} UnkStruct_020ae8b0;

extern u8 data_02111720[];
s32 memcmp(const void *, const void *, s32);
BOOL gti2ConnectionSendData(UnkStruct_020ae8b0 *, const u8 *, s32);
s32 gti2GetBufferFreeSpace(void *);
void gti2BufferWriteData(void *, const void *, s32);
void gti2BufferShorten(void *, s32, s32);

BOOL gti2SendAppUnreliable(UnkStruct_020ae8b0 *o, const u8 *data, s32 len) {
    s32 pos;
    u8 *base;
    s32 need;
    if (len < 2 || memcmp(data + o->ctx->hdrLen, data_02111720, 2) != 0) {
        if (!gti2ConnectionSendData(o, data, len)) return FALSE;
        return TRUE;
    }
    need = len + 2;
    if (gti2GetBufferFreeSpace(&o->bufBase) < need) return TRUE;
    base = o->bufBase;
    pos = o->bufPos;
    if (o->ctx->mode == 2) {
        gti2BufferWriteData(&o->bufBase, data, 2);
    }
    gti2BufferWriteData(&o->bufBase, data_02111720, 2);
    gti2BufferWriteData(&o->bufBase, data + o->ctx->hdrLen, len - o->ctx->hdrLen);
    if (!gti2ConnectionSendData(o, base + pos, need)) return FALSE;
    gti2BufferShorten(&o->bufBase, -1, need);
    return TRUE;
}

#pragma thumb reset
