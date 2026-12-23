/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTask_Run();
extern u8 OS_IRQTable[];

void DWCUtilIrq_VBlankHandler(void) {
    DWCUtilTask_Run(1);
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = (*(u32 *)((u8 *)OS_IRQTable + 0x3ff8) | 1);
}

#pragma thumb reset
