#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ada84_k;
typedef struct { u8 pad0[0x20]; s32 unk20; } UnkStruct_020ada84_ctx;
typedef struct {
    s32 unk0;
    u16 unk4;
    u8 pad6[2];
    UnkStruct_020ada84_ctx *ctx;
    s32 state;
    u8 pad10[0x68 - 0x10];
    UnkStruct_020ada84_k key;
    u8 pad88[4];
    s32 start;    /* 0x8c */
} UnkStruct_020ada84;

BOOL gti2ConnectionCommunicationError(UnkStruct_020ada84 *);
BOOL gti2CheckResponse(const u8 *, UnkStruct_020ada84_k *);
BOOL gti2SendClosed(UnkStruct_020ada84 *);
void gti2ConnectionClosed(UnkStruct_020ada84 *);
s32 current_time(void);
BOOL gti2ConnectAttemptCallback(UnkStruct_020ada84_ctx *, UnkStruct_020ada84 *, s32, u16, s32, const u8 *, s32);

BOOL gti2HandleClientResponse(UnkStruct_020ada84 *o, const u8 *data, s32 len) {
    if (o->state != 3) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (len < 0x20) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (!gti2CheckResponse(data, &o->key)) return gti2ConnectionCommunicationError(o) ? TRUE : FALSE;
    if (o->ctx->unk20 == 0) {
        if (!gti2SendClosed(o)) return FALSE;
        gti2ConnectionClosed(o);
        return TRUE;
    }
    o->state = 4;
    return gti2ConnectAttemptCallback(o->ctx, o, o->unk0, o->unk4, current_time() - o->start, data + 0x20, len - 0x20) ? TRUE : FALSE;
}

#pragma thumb reset
