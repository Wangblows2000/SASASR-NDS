/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSaved_util_irq[];
s32 OS_SetIrqMask();
s32 OS_SetIrqFunction();

void DWCUtilIrq_Shutdown(void) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(u32 *)((u8 *)sSaved_util_irq + 0x4);
    OS_SetIrqMask(t1, 0x4000208);
    u32 t2 = *(u32 *)sSaved_util_irq;
    OS_SetIrqFunction(1, t2);
}

#pragma thumb reset
