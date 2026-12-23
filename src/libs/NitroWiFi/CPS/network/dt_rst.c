/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 find_socket();
s32 OS_YieldThread();
s32 OS_WakeupThreadDirect();

void dt_rst(void) {
    s32 t0 = find_socket();
    if (t0 != 0) {
        OS_YieldThread();
        *(u8 *)((u8 *)t0 + 0x8) = 0;
        if ((u32)(*(u32 *)((u8 *)t0 + 0x4) - 0x1) <= (u32)1) {
            *(u32 *)((u8 *)t0 + 0x4) = 0;
            OS_WakeupThreadDirect(*(u32 *)t0, 0);
        }
    }
}

#pragma thumb reset
