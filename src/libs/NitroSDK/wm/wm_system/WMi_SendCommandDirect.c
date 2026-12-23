/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WmGetCommandBuffer4Arm7();
s32 MI_CpuCopy8();
s32 DC_StoreRange();
s32 PXI_SendWordByFifo();
extern u8 sCommandQueue_wm_system[];
s32 OS_SendMessage();

s32 WMi_SendCommandDirect(s32 p0, s32 p1) {
    s32 t0 = WmGetCommandBuffer4Arm7();
    if (t0 == 0) {
        return 8;
    }
    MI_CpuCopy8(p0, t0, p1);
    DC_StoreRange(t0, p1);
    s32 t1 = PXI_SendWordByFifo(0xa, t0, 0);
    OS_SendMessage(sCommandQueue_wm_system, t0, 1);
    s32 v2 = 8;
    if (t1 >= 0) {
        v2 = 2;
    }
    return v2;
}

#pragma thumb reset
