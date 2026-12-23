#include <nitro/types.h>
#include "libs/NitroSDK/os/os_init.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/ctrdg/ctrdg_proc.h"
#include "libs/NitroSDK/mi/mi_init.h"
#include "libs/NitroSDK/os/os_arena.h"
#include "libs/NitroSDK/os/os_exception.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_reset.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/os/os_vramExclusive.h"
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/spi/pm.h"

// asm: IME save + VCOUNT wait; plain loads/stores, not yet matched in C

asm void OSi_WaitVCount0(void) {
    mov r12, #0x4000000
    ldr r1, [r12, #0x208]
    str r12, [r12, #0x208]
@1:
    ldrh r0, [r12, #6]
    cmp r0, #0
    bne @1
    str r1, [r12, #0x208]
    bx lr
}

#pragma thumb on

void OS_Init(void) {
    OSi_InitCommon();
}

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

