#include <nitro/types.h>

typedef struct { u32 lockFlag; u16 ownerID; u16 extension; } UnkStruct_020d6688;

s32 func_020d6688(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
void WaitByLoop(s32 count);

#pragma thumb on

s32 func_020d65fc(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    while ((lastLockFlag = func_020d6688(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        WaitByLoop(0x400);
    }
    return lastLockFlag;
}

#pragma thumb reset
