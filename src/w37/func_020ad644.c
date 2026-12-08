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

void func_020af2dc(void *, s32 *);
s32 func_0209ae5c(s32);
BOOL func_020acfc0(UnkStruct_020ad644 *, s32, u8 *, s32, s32);
BOOL func_020aebb4(UnkStruct_020ad644 *, u8 *, s32, s32);

s32 func_020ad644(UnkStruct_020ad644 *o, u8 *data, s32 len, s32 a3) {
    if (o->state != 5) return 8;
    func_020af2dc(&data, &len);
    if (a3 != 0 && o->ctx->mode == 2) {
        u16 hdr;
        u8 *d = (u8 *)&hdr;
        d[0] = data[0];
        d[1] = data[1];
        if (len != hdr + o->ctx->extra) return 9;
    }
    if (func_0209ae5c(o->list98) != 0) {
        func_020acfc0(o, 0, data, len, a3);
        return 0;
    }
    if (func_020aebb4(o, data, len, a3)) return 0;
    return 10;
}

#pragma thumb reset
