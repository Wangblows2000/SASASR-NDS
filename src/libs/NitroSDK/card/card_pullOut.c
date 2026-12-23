#include <nitro/types.h>
#include "libs/NitroSDK/card/card_pullOut.h"
#include "libs/NitroSDK/card/card_event.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/spi/pm.h"

#pragma thumb on

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    *(u32 *)((u8 *)&sPulledOutState_card_pullOut) = 0;
    *(u32 *)((u8 *)((u8 *)&sPulledOutState_card_pullOut) + 0x4) = 0;
    PXI_SetFifoRecvCallback(0xe, (PxiCb)(u32)CARDi_PulledOutCallback);
    *(u32 *)((u8 *)((u8 *)&sPulledOutState_card_pullOut) + 0x8) = 0;
}

void CARDi_PulledOutCallback(u32 tag, u32 data) {
    u32 cmd = data & 0x3f;
    if (cmd == 0x11) {
        if (sPulledOutState_card_pullOut.isPulledOut == 0) {
            BOOL r = TRUE;
            sPulledOutState_card_pullOut.isPulledOut = r;
            CARDi_NotifyEvent(1, 0);
            if (sPulledOutState_card_pullOut.userCallback != 0) {
                r = sPulledOutState_card_pullOut.userCallback();
            }
            if (r) {
                CARD_TerminateForPulledOut();
            }
        }
    } else if (cmd == 2) {
        sPulledOutState_card_pullOut.slotResetCount++;
        sPulledOutState_card_pullOut.isPulledOut = 0;
        CARDi_NotifyEvent(2, 0);
    } else {
        OS_Terminate();
    }
}

s32 CARD_IsPulledOut(void) {
    return *(u32 *)((u8 *)((u8 *)&sPulledOutState_card_pullOut) + 0x4);
}

void CARD_TerminateForPulledOut(void) {
    s32 t0 = ((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf);
    s32 t1 = *(u16 *)0x2ffffa8;
    if (t0 != 0) {
        ((s32 (*)())PM_ForceToPowerOff)(t0, t1);
    }
    CARDi_SendtoPxi(1, 1);
    MI_StopAllDma();
    OS_Terminate();
}

void CARDi_CheckPulledOutCore(u32 id) {
    volatile u32 cur = *(u32 *)0x02fffc00;
    if (id != cur) {
        u32 en = OS_DisableInterrupts();
        ((void (*)(u32, u32, u32))CARDi_PulledOutCallback)(0xe, 0x11, 0);
        OS_RestoreInterrupts(en);
    }
}

void CARDi_SendtoPxi(u32 data, s32 wait) {
    while (PXI_SendWordByFifo(0xe, data, 0) != 0) {
        WaitByLoop(wait);
    }
}

#pragma thumb reset

