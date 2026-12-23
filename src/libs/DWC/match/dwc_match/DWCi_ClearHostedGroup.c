/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetState();
s32 DWCi_GetMatchCnt();
s32 qr2_send_statechanged();

void DWCi_ClearHostedGroup(void) {
    s32 t0 = DWC_GetState();
    if (t0 == 3) {
        s32 t1 = DWCi_GetMatchCnt();
        *(u8 *)((u8 *)t1 + 0x17) = 0;
        s32 t2 = DWCi_GetMatchCnt();
        *(u32 *)((u8 *)t2 + 0x790) = 0;
        s32 t3 = DWCi_GetMatchCnt(t2, 0x790);
        qr2_send_statechanged(*(u32 *)((u8 *)t3 + 0x10));
    }
}

#pragma thumb reset
