#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; } UnkStruct_020ae968_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ae968_ctx *ctx;
    u8 padc[0x66 - 0xc];
    u16 seq66;
    u8 pad68[0x90 - 0x68];
    s32 unk90;
} UnkStruct_020ae968;

extern u8 data_02111720[];
void gti2UShortToBuffer(u8 *, s32, u16);
BOOL gti2ConnectionSendData(UnkStruct_020ae968 *, const u8 *, s32);
static inline void Cp_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1];
}
static inline s32 Put16_(u8 *d, u16 v) { Cp_(d, &v); return 2; }

BOOL gti2SendAck(UnkStruct_020ae968 *o) {
    u8 pkt[9];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 5);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x64;
    gti2UShortToBuffer(pkt, n + 3, o->seq66);
    if (!gti2ConnectionSendData(o, pkt, n + 5)) return FALSE;
    o->unk90 = 0;
    return TRUE;
}

#pragma thumb reset
