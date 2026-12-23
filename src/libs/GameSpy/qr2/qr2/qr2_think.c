/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 current_rec[];
s32 qr2_check_send_heartbeat();
s32 qr2_check_queries();
s32 qr2_expire_ip_verify();

void qr2_think(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        qr2_check_send_heartbeat(v0);
    }
    qr2_check_queries(v0);
    qr2_expire_ip_verify(v0);
}

#pragma thumb reset
