/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2ConnectionThink();
s32 gti2FreeSocketConnection();

s32 gti2SocketConnectionsThinkMap(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)p0;
    if (*(u32 *)((u8 *)*(u32 *)p0 + 0xc) != 7) {
        s32 t2 = gti2ConnectionThink(t1, t0);
        if (t2 == 0) {
            return 0;
        }
    }
    if (*(u32 *)((u8 *)t1 + 0xc) == 7) {
        if (*(u32 *)((u8 *)t1 + 0x14) == 0) {
            if (*(u32 *)((u8 *)t1 + 0x24) == 0) {
                gti2FreeSocketConnection(t1);
            }
        }
    }
    return 1;
}

#pragma thumb reset
