#include <nitro/types.h>

typedef struct { u32 lockFlag; u16 ownerID; u16 extension; } UnkStruct_020d6688;

u32 func_020d8428(void);
u32 func_020d83fc(void);
s32 func_020d596c(u32 id, UnkStruct_020d6688 *lock);
u32 func_020d843c(u32 e);
u32 func_020d8410(u32 e);

#pragma thumb on

s32 func_020d6688(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    u32 enabled = disableFiq ? func_020d8428() : func_020d83fc();
    lastLockFlag = func_020d596c(lockID, lockp);
    if (lastLockFlag == 0) {
        if (ctrlFuncp) {
            ctrlFuncp();
        }
        lockp->ownerID = lockID;
    }
    if (disableFiq) {
        func_020d843c(enabled);
    } else {
        func_020d8410(enabled);
    }
    return lastLockFlag;
}

#pragma thumb reset
