#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

u32 tcp_write_do(u8 *data, u32 len, W41Pcb *c, s32 flag);

u32 tcp_write_do2(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c, s32 flag) {
    u32 r = tcp_write_do(d1, l1, c, flag);
    if (r != 0 && l2 != 0) r = tcp_write_do(d2, l2, c, 0);
    return r;
}

#pragma thumb reset
