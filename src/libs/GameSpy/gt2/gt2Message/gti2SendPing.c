#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; } UnkStruct_020aea58_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020aea58_ctx *ctx; } UnkStruct_020aea58;

extern u8 data_02111720[];
extern u8 data_02111718[];
u32 current_time(void);
BOOL gti2ConnectionSendData(UnkStruct_020aea58 *, const u8 *, s32);

static inline void Cp_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1];
}
static inline void Cp4_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1]; dd[2] = ss[2]; dd[3] = ss[3];
}
static inline s32 Put16_(u8 *d, u16 v) { Cp_(d, &v); return 2; }
static inline s32 Put32_(u8 *d, u32 v) { Cp4_(d, &v); return 4; }

BOOL gti2SendPing(UnkStruct_020aea58 *o) {
    u8 pkt[16];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 11);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x66;
    Cp4_(pkt + (n + 3), data_02111718);
    Put32_(pkt + (n + 7), current_time());
    n += 11;
    if (!gti2ConnectionSendData(o, pkt, n)) return FALSE;
    return TRUE;
}

#pragma thumb reset
