/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 WMi_CheckInitialized();
s32 OS_RestoreInterrupts();
s32 WMi_CheckStateEx();
s32 WmClearFifoRecvFlag();
s32 PXI_SetFifoRecvCallback();
extern u8 sSystem_wm_system[];

s32 WM_Finish(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WMi_CheckInitialized();
    if (t1 != 0) {
        OS_RestoreInterrupts(t0);
        return 3;
    }
    s32 t2 = WMi_CheckStateEx(1, 0);
    s32 v3 = t2;
    if (t2 == 0) {
        WmClearFifoRecvFlag();
        PXI_SetFifoRecvCallback(0xa, 0);
        *(u32 *)((u8 *)sSystem_wm_system + 0x4) = 0;
        *(u16 *)sSystem_wm_system = 0;
        OS_RestoreInterrupts(t0);
        v3 = 0;
    }
    return v3;
}

#pragma thumb reset
