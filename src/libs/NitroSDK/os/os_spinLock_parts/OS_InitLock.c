// bss: 0x02129704-0x02129708
#include <nitro/types.h>
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void OS_InitLock(void) {
    static BOOL initialized;
    if (!initialized) {
        OSLockWord *lockp = (OSLockWord *)0x02fffff0;
        u32 *area;
        initialized = TRUE;
        lockp->lockFlag = 0;
        OS_LockByWord(0x7e, (s32)lockp, 0);
        while (lockp->extension != 0) {
            WaitByLoop(0x400);
        }
        area = (u32 *)0x02ffffb0;
        area[0] = 0xffffffff;
        area[1] = 0xffff0000;
        MIi_CpuClear32(0, &area[4], 0x28);
        *(volatile u16 *)0x04000204 = (u16)(*(volatile u16 *)0x04000204 | 0x800);
        *(volatile u16 *)0x04000204 |= 0x80;
        lockp = (OSLockWord *)&area[0x10];
        OS_UnlockByWord(0x7e, (s32)lockp, 0);
        OS_LockByWord(0x7f, (s32)lockp, 0);
    }
}

#pragma thumb reset
