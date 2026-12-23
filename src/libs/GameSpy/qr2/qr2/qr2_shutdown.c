/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02112b6c[];
s32 gsDebugFormat();
extern u8 current_rec[];
s32 send_heartbeat();
s32 closesocket();
s32 SocketShutDown();
extern u8 static_rec[];
s32 gsifree();

void qr2_shutdown(s32 p0) {
    gsDebugFormat(3, 0, 0x40, data_02112b6c);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        send_heartbeat(v0, 2);
    }
    s32 t1 = *(u32 *)v0;
    if (t1 != -1) {
        s32 t2 = *(u32 *)(v0 + 0xc4);
        if (t2 != 0) {
            closesocket(t1, t2);
        }
    }
    *(u32 *)v0 = -1;
    *(u32 *)(v0 + 0xac) = 0;
    s32 t3 = *(u32 *)(v0 + 0xc4);
    if (t3 != 0) {
        SocketShutDown(t3, 0);
    }
    if (v0 != (s32)static_rec) {
        gsifree(v0);
    }
}

#pragma thumb reset
