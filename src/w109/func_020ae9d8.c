#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; } UnkStruct_020ae9d8_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae9d8_ctx *ctx; } UnkStruct_020ae9d8;

extern u8 data_02111720[];
void func_020ad794(u8 *, s32, u16);
BOOL func_020ad2cc(UnkStruct_020ae9d8 *, const u8 *, s32);

static inline void Cp_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1];
}
static inline s32 Put16_(u8 *d, u16 v) { Cp_(d, &v); return 2; }
static inline s32 PutMagic_(u8 *buf, s32 off) { Cp_(buf + off, data_02111720); return off + 2; }

BOOL func_020ae9d8(UnkStruct_020ae9d8 *o, u16 lo, u16 hi) {
    u8 pkt[9];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 7);
    }
    {
        u32 m = PutMagic_(pkt, n);
        pkt[m] = 0x65;
        func_020ad794(pkt, n + 3, lo);
    }
    n += 5;
    if (lo != hi) {
        func_020ad794(pkt, n, hi);
        n += 2;
    }
    if (!func_020ad2cc(o, pkt, n)) return FALSE;
    return TRUE;
}

#pragma thumb reset
