/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSaved_util_irq[];
s32 OS_SetIrqMask();
s32 OS_EnableIrqMask();
s32 OS_GetIrqFunction();
void DWCUtilIrq_VBlankHandler();
s32 OS_SetIrqFunction();
s32 OS_ResetRequestIrqMask();
s32 OS_EnableInterrupts();

void DWCUtilIrq_Init(void) {
    *(u32 *)((u8 *)sSaved_util_irq + 0x4) = *(volatile u32 *)0x4000210;
    OS_SetIrqMask(0x40018);
    OS_EnableIrqMask(1);
    s32 t0 = OS_GetIrqFunction(1);
    *(u32 *)sSaved_util_irq = t0;
    OS_SetIrqFunction(1, (u32)DWCUtilIrq_VBlankHandler);
    OS_ResetRequestIrqMask(1);
    s32 t1 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    OS_EnableInterrupts(t1);
}

#pragma thumb reset
