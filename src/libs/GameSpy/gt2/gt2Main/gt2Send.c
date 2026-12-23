#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; s32 extra; } UnkStruct_020ad644_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ad644_ctx *ctx;
    s32 state;
    u8 pad10[0x98 - 0x10];
    s32 list98;
} UnkStruct_020ad644;

void gti2MessageCheck(void *, s32 *);
s32 ArrayLength(s32);
BOOL gti2SendFilterCallback(UnkStruct_020ad644 *, s32, u8 *, s32, s32);
BOOL gti2Send(UnkStruct_020ad644 *, u8 *, s32, s32);

s32 gt2Send(UnkStruct_020ad644 *o, u8 *data, s32 len, s32 a3) {
    if (o->state != 5) return 8;
    gti2MessageCheck(&data, &len);
    if (a3 != 0 && o->ctx->mode == 2) {
        u16 hdr;
        u8 *d = (u8 *)&hdr;
        d[0] = data[0];
        d[1] = data[1];
        if (len != hdr + o->ctx->extra) return 9;
    }
    if (ArrayLength(o->list98) != 0) {
        gti2SendFilterCallback(o, 0, data, len, a3);
        return 0;
    }
    if (gti2Send(o, data, len, a3)) return 0;
    return 10;
}

#pragma thumb reset
