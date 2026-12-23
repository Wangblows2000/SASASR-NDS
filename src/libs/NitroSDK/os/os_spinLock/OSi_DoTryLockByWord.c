#include <nitro/types.h>

typedef struct { u32 lockFlag; u16 ownerID; u16 extension; } UnkStruct_020d6688;

u32 OS_DisableInterrupts_IrqAndFiq(void);
u32 OS_DisableInterrupts(void);
s32 MI_SwapWord(u32 id, UnkStruct_020d6688 *lock);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 e);
u32 OS_RestoreInterrupts(u32 e);

#pragma thumb on

s32 OSi_DoTryLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq) {
    s32 lastLockFlag;
    u32 enabled = disableFiq ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();
    lastLockFlag = MI_SwapWord(lockID, lockp);
    if (lastLockFlag == 0) {
        if (ctrlFuncp) {
            ctrlFuncp();
        }
        lockp->ownerID = lockID;
    }
    if (disableFiq) {
        OS_RestoreInterrupts_IrqAndFiq(enabled);
    } else {
        OS_RestoreInterrupts(enabled);
    }
    return lastLockFlag;
}

#pragma thumb reset
