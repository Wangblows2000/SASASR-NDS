/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 tcp_send_handshake();

void tck_send_finack(s32 p0) {
    tcp_send_handshake(p0, 0x11);
}

#pragma thumb reset
