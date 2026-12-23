#ifndef LIBS_NITROSDK_OS_OS_SPINLOCK_H
#define LIBS_NITROSDK_OS_OS_SPINLOCK_H

#include <nitro/types.h>
#include "base.h"

typedef struct OSLockWord OSLockWord;
typedef struct UnkStruct_020d6688 UnkStruct_020d6688;

struct OSLockWord {
    /* 000 */ u32 lockFlag;  /* 0 free, else the lock id; exchanged with MI_SwapWord (swp) */
    /* 004 */ u16 ownerID;
    /* 006 */ u16 extension;  /* OS_InitLock waits until it is 0 */
};

struct UnkStruct_020d6688 { u32 lockFlag; u16 ownerID; u16 extension; };

#ifdef __cplusplus
extern "C" {
#endif

void WaitByLoop(s32 n);
void OS_InitLock(void);
s32 OSi_DoLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
void OS_LockByWord(s32 p0, s32 p1, s32 p2);
s32 OSi_DoUnlockByWord(s32 p0, u8 *p1, s32 p2, s32 p3);
void OS_UnlockByWord(s32 p0, s32 p1, s32 p2);
s32 OSi_DoTryLockByWord(u16 lockID, UnkStruct_020d6688 *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
void OS_TryLockByWord(s32 p0, s32 p1, s32 p2);
void OS_UnlockCartridge(s32 p0);
void OS_UnLockCartridge_veneer(s32 lockId);
void OS_TryLockCartridge(s32 p0);
void OSi_AllocateCartridgeBus(void);
void OSi_FreeCartridgeBus(void);
void OS_UnlockCard(s32 p0);
void OS_TryLockCard(s32 p0);
void OSi_AllocateCardBus(void);
void OSi_FreeCardBus(void);
s32 OS_ReadOwnerOfLockWord(u8 *p0);
s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 lockID);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_SPINLOCK_H */
