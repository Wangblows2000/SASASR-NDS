#include <nitro/types.h>
#include "libs/NitroSDK/os/os_reset.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_pxi.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"

void OS_InitReset(void) {
    if (OSi_IsInitReset) {
        return;
    }
    OSi_IsInitReset = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(0xc, TRUE)) {
    }
    PXI_SetFifoRecvCallback(0xc, ((void (*)(u32, u32, BOOL))OSi_CommonCallback));
}

void OS_ResetSystem(s32 p0) {
    s32 t0 = *(u16 *)0x2fffc40;
    if (t0 == 2) {
        ((s32 (*)())OS_Terminate)(t0, 0x2fffc40);
    }
    s32 t1 = OS_GetLockID();
    ((s32 (*)())CARD_LockRom)(((u32)(t1 << 0x10) >> 0x10));
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    MI_StopAllDma();
    *(u32 *)0x2fffc20 = p0;
    ((s32 (*)())OSi_SendToPxi)(0x10, 0x2fffc20);
    OSi_DoResetSystem();
}

