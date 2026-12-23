/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiLock();
extern u8 ghiReferenceCount[];
s32 ghiCreateLock();
extern u8 ghiThrottleBufferSize[];
extern u8 ghiThrottleTimeDelay[];
s32 ghiUnlock();

void ghttpStartup(void) {
    ghiLock();
    s32 t0 = (*(u32 *)ghiReferenceCount + 0x1);
    *(u32 *)ghiReferenceCount = t0;
    if (t0 == 1) {
        ghiCreateLock(ghiReferenceCount, t0);
        *(u32 *)ghiThrottleBufferSize = 0x7d;
        *(u32 *)ghiThrottleTimeDelay = 0xfa;
        return;
    }
    ghiUnlock(ghiReferenceCount, t0);
}

#pragma thumb reset
