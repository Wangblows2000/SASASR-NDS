#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; } UnkStruct_020aeb04;

extern u8 data_02111720[];
BOOL gti2SocketSend(UnkStruct_020aeb04 *o, u32 addr, u16 port, void *data, s32 len);

static inline void Cp_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1];
}
static inline s32 Put16_(u8 *d, u16 v) { Cp_(d, &v); return 2; }

BOOL gti2SendClosedOnSocket(UnkStruct_020aeb04 *o, u32 addr, u16 port) {
    u8 pkt[6];
    s32 n = 0;
    if (o->mode == 2) {
        n += Put16_(pkt, 3);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x68;
    if (!gti2SocketSend(o, addr, port, pkt, n + 3)) return FALSE;
    return TRUE;
}

#pragma thumb reset
