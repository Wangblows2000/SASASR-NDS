/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_IsRunOnEmulator();
s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

s32 IsCommandAvailable(void) {
    s32 t0 = OS_IsRunOnEmulator();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = OS_DisableInterrupts(t0);
    *(volatile u32 *)0x4fff200 = 0x10;
    s32 t2 = *(volatile u32 *)0x4fff200;
    OS_RestoreInterrupts(t1, 0x4fff200, 0x10);
    s32 v3 = 1;
    if (t2 == 0) {
        v3 = 0;
    }
    return v3;
}

#pragma thumb reset
