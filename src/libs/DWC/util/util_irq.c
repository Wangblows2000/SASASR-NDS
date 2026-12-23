#include <nitro/types.h>
#include "libs/DWC/util/util_irq.h"
#include "engine/Graphics/Display.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

void DWCUtilIrq_Init(void) {
    *(u32 *)((u8 *)sSaved_util_irq + 0x4) = *(volatile u32 *)0x4000210;
    OS_SetIrqMask(0x40018);
    OS_EnableIrqMask(1);
    s32 t0 = (s32)OS_GetIrqFunction(1);
    *(u32 *)sSaved_util_irq = t0;
    OS_SetIrqFunction(1, (IrqFn_w48)(u32)DWCUtilIrq_VBlankHandler);
    OS_ResetRequestIrqMask(1);
    s32 t1 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    ((s32 (*)())OS_EnableInterrupts)(t1);
}

void DWCUtilIrq_Shutdown(void) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(u32 *)((u8 *)sSaved_util_irq + 0x4);
    ((s32 (*)())OS_SetIrqMask)(t1, 0x4000208);
    u32 t2 = *(u32 *)sSaved_util_irq;
    OS_SetIrqFunction(1, (IrqFn_w48)t2);
}

void DWCUtilIrq_VBlankHandler(void) {
    DWCUtilTask_Run(1);
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = (*(u32 *)((u8 *)OS_IRQTable + 0x3ff8) | 1);
}

#pragma thumb reset

