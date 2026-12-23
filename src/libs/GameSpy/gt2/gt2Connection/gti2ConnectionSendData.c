/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gti2SocketSend();
s32 current_time();

s32 gti2ConnectionSendData(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = gti2SocketSend(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4), p1, p2);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = current_time(t0);
    *(u32 *)((u8 *)p0 + 0x88) = t1;
    return 1;
}

#pragma thumb reset
