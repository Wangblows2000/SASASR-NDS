#ifndef LIBS_NITROSDK_CARD_CARD_COMMON_H
#define LIBS_NITROSDK_CARD_CARD_COMMON_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkArg_020c959c UnkArg_020c959c;

struct UnkArg_020c959c {
    u16 id;
    u16 pad;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sCardEnableFlag_card_common[];
extern u8 cardi_arg[];
extern u8 sRomStat_card_rom[];

void CARDi_PollLockCondition(u8 *p0);
s32 CARDi_TryLockCardCondition(u8 *p0);
void CARD_Init(void);
s32 CARD_IsEnabled(void);
void CARD_CheckEnabled(void);
void CARD_Enable(s32 p0);
s32 CARD_GetResultCode(void);
s32 CARD_GetRomHeader(void);
s32 CARD_GetOwnRomHeader(void);
void CARD_LockRom(UnkArg_020c959c arg);
void CARD_UnlockRom(s32 p0);
void CARD_LockBackup(s32 p0);
void CARD_UnlockBackup(s32 p0);
void CARDi_LockResource(s32 id, s32 mode);
void CARDi_UnlockResource(s32 id, s32 mode);
s32 CARDi_GetAccessLevel(void);
void CARDi_WaitAsync(void);
s32 CARDi_TryWaitAsync(void);
s32 CARDi_InitResourceLock(void);
void CARDi_InitCommand(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_COMMON_H */
