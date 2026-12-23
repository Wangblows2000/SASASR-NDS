/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_step_bar[];

s32 DWCUtilStepBar_IsClosed(void) {
    s32 t0 = *(u32 *)((u8 *)sState_util_step_bar + 0x4);
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)t0 + 0x18) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
