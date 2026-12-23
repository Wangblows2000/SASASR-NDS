/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wfailed[];
s32 check_ip_conflict();
s32 reset_network_vars();

void set_fixed_ip(void) {
    ((s32 (*)())*(u32 *)((u8 *)wfailed + 0x28))(*(u32 *)((u8 *)wfailed + 0x28));
    s32 t0 = *(u32 *)((u8 *)wfailed + 0x50);
    if (t0 != 0) {
        s32 t1 = check_ip_conflict(t0);
        if (t1 == 0) {
            reset_network_vars(4);
        }
    }
}

#pragma thumb reset
