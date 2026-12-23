/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_DispOff();
s32 DWCUtilLed_Restore();
s32 PM_SetLCDPower();
s32 DWCUtilInput_Shutdown();
s32 DWCUtilIrq_Shutdown();
s32 DWCUtilSound_Shutdown();
s32 DWCUtilObj_Shutdown();
s32 DWCUtilOam_Shutdown();
s32 DWCUtilText_Shutdown();
s32 DWCUtilFade_Shutdown();
s32 DWCUtilFile_Shutdown();
s32 DWCUtilTask_Shutdown();
s32 DWCUtilHeap_Shutdown();
s32 DWCUtilVram_Shutdown();

void DWCUtil_Shutdown(void) {
    GX_DispOff();
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xfffeffff & t0);
    DWCUtilLed_Restore((0xfffeffff & t0), t0, 0x4001000);
    PM_SetLCDPower(1);
    DWCUtilInput_Shutdown();
    DWCUtilIrq_Shutdown();
    DWCUtilSound_Shutdown();
    DWCUtilObj_Shutdown();
    DWCUtilOam_Shutdown();
    DWCUtilText_Shutdown();
    DWCUtilFade_Shutdown();
    DWCUtilFile_Shutdown();
    DWCUtilTask_Shutdown();
    DWCUtilHeap_Shutdown();
    DWCUtilVram_Shutdown();
}

#pragma thumb reset
