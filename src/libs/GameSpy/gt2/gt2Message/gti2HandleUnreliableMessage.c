#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae0c8_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae0c8_ctx *ctx; } UnkStruct_020ae0c8;

BOOL gti2HandleAck(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL gti2HandleNack(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL gti2HandlePing(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL gti2HandlePong(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL gti2HandleClosed(UnkStruct_020ae0c8 *);

BOOL gti2HandleUnreliableMessage(UnkStruct_020ae0c8 *o, s32 type, const u8 *data, s32 len) {
    s32 hdr = o->ctx->hdrLen + 3;
    s32 rem = len - hdr;
    if (type == 0x64) {
        if (!gti2HandleAck(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x65) {
        if (!gti2HandleNack(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x66) {
        if (!gti2HandlePing(o, data, len)) return FALSE;
    } else if (type == 0x67) {
        if (!gti2HandlePong(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x68) {
        if (!gti2HandleClosed(o)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
