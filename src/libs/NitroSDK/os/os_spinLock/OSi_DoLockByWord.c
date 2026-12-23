#include <nitro/types.h>

typedef struct { u32 lockFlag; u16 ownerID; u16 extension; } UnkStruct_020d6688;

s32 OSi_DoTryLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
void WaitByLoop(s32 count);

#pragma thumb on

s32 OSi_DoLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFiq)) > 0) {
        WaitByLoop(0x400);
    }
    return lastLockFlag;
}

#pragma thumb reset
