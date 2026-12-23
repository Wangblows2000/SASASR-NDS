#ifndef LIBS_NITROSDK_CARD_CARD_PULLOUT_H
#define LIBS_NITROSDK_CARD_CARD_PULLOUT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fs/fs_romfat.h"

typedef struct CARDPulledOutState CARDPulledOutState;


#ifdef __cplusplus
extern "C" {
#endif

extern CARDPulledOutState sPulledOutState_card_pullOut;

void CARD_InitPulledOutCallback(void);
void CARDi_PulledOutCallback(u32 tag, u32 data);
s32 CARD_IsPulledOut(void);
void CARD_TerminateForPulledOut(void);
void CARDi_CheckPulledOutCore(u32 id);
void CARDi_SendtoPxi(u32 data, s32 wait);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_PULLOUT_H */
