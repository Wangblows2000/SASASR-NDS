/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghiLock();
extern u8 ghiReferenceCount[];
s32 ghiCleanupConnections();
extern u8 ghiProxyAddress[];
s32 gsifree();
s32 ghiUnlock();
s32 ghiFreeLock();

void ghttpCleanup(void) {
    ghiLock();
    s32 t0 = (*(u32 *)ghiReferenceCount - 0x1);
    *(u32 *)ghiReferenceCount = t0;
    if (t0 == 0) {
        ghiCleanupConnections(ghiReferenceCount, t0);
        s32 t1 = *(u32 *)ghiProxyAddress;
        s32 v2 = t1;
        if (t1 != 0) {
            gsifree(v2);
            *(u32 *)ghiProxyAddress = 0;
            v2 = 0;
        }
        ghiUnlock(v2);
        ghiFreeLock();
        return;
    }
    ghiUnlock();
}

#pragma thumb reset
