/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_GetSystemWork();
void WcmWcmbReset();
s32 WM_Reset();
s32 WcmSetPhase();
s32 WcmNotify();

void WcmWmReset(void) {
    s32 t0 = WCMi_GetSystemWork();
    if (*(u8 *)((u8 *)t0 + 0x12dd) == 0) {
        *(u8 *)((u8 *)t0 + 0x12dd) = 1;
        s32 t1 = WM_Reset((u32)WcmWcmbReset, 0x12dd, 1);
        if (t1 != 2) {
            WcmSetPhase(0xb);
            WcmNotify(7, 0, 0, 0x24f);
        }
    }
}

#pragma thumb reset
