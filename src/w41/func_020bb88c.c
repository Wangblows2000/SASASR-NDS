#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

u32 func_020bb7fc(u8 *data, u32 len, W41Pcb *c, s32 flag);

u32 func_020bb88c(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c, s32 flag) {
    u32 r = func_020bb7fc(d1, l1, c, flag);
    if (r != 0 && l2 != 0) r = func_020bb7fc(d2, l2, c, 0);
    return r;
}

#pragma thumb reset
