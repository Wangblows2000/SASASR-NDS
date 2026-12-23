/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OS_IrqHandler();
s32 OS_WakeupThread();

void WcmCpsifUnlockMutexInIRQ(u8 *p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 == (s32)(u32)OS_IrqHandler) {
        u32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        *(u32 *)((u8 *)p0 + 0xc) = (t1 - 0x1);
        if ((t1 - 0x1) == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            OS_WakeupThread(p0, 0, t0);
        }
    }
}

#pragma thumb reset
