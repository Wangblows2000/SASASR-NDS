/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void qr2_write_packet_header(u8 *p0, s32 p1, u8 *p2) {
    *(u8 *)p0 = p1;
    *(u8 *)((u8 *)p0 + 0x1) = *(u8 *)p2;
    *(u8 *)((u8 *)p0 + 0x2) = *(u8 *)((u8 *)p2 + 0x1);
    *(u8 *)((u8 *)p0 + 0x3) = *(u8 *)((u8 *)p2 + 0x2);
    *(u8 *)((u8 *)p0 + 0x4) = *(u8 *)((u8 *)p2 + 0x3);
    *(u32 *)((u8 *)p0 + 0x578) = 5;
}

#pragma thumb reset
