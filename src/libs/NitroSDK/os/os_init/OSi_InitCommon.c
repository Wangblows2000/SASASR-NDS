/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PXI_Init();
s32 OS_InitArena();
s32 OS_InitLock();
s32 OS_InitArenaEx();
s32 OS_InitIrqTable();
s32 OS_SetIrqStackChecker();
s32 OS_InitException();
s32 MI_Init();
s32 OS_InitVAlarm();
s32 OSi_InitVramExclusive();
s32 OS_InitThread();
s32 OS_InitReset();
s32 CTRDG_Init();
s32 CARD_Init();
s32 PM_Init();
s32 OSi_WaitVCount0();

void OSi_InitCommon(void) {
    PXI_Init();
    OS_InitArena();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_WaitVCount0();
}

#pragma thumb reset
