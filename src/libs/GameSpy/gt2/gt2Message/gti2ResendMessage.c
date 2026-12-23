#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 pos; s32 len; u16 seq; s32 time; } UnkStruct_020aeb58_e;
typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020aeb58_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020aeb58_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 *bufBase;   /* 0x50 */
    u8 pad54[0x66 - 0x54];
    u16 seq66;
    u8 pad68[0x88 - 0x68];
    s32 unk88;
    s32 unk8c;
} UnkStruct_020aeb58;

void gti2UShortToBuffer(u8 *, s32, u16);
BOOL gti2ConnectionSendData(UnkStruct_020aeb58 *, const u8 *, s32);

static inline u8 GetType_(const u8 *buf, s32 off) { return buf[(u32)(off + 2)]; }

BOOL gti2ResendMessage(UnkStruct_020aeb58 *o, UnkStruct_020aeb58_e *e) {
    gti2UShortToBuffer(o->bufBase, e->pos + o->ctx->hdrLen + 5, o->seq66);
    if (!gti2ConnectionSendData(o, o->bufBase + e->pos, e->len)) return FALSE;
    e->time = o->unk88;
    if (GetType_(o->bufBase, e->pos + o->ctx->hdrLen) == 2) {
        o->unk8c = o->unk88;
    }
    return TRUE;
}

#pragma thumb reset
