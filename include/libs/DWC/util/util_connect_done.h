#ifndef LIBS_DWC_UTIL_UTIL_CONNECT_DONE_H
#define LIBS_DWC_UTIL_UTIL_CONNECT_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e1bc[];
extern u8 sTimer_util_connect_done[];

void DWCUtilConnectDone_Init(void);
void DWCUtilConnectDone_LoadGraphics(void);
void DWCUtilConnectDone_StartFadeIn(void);
void DWCUtilConnectDone_WaitFadeIn(void);
void DWCUtilConnectDone_Main(void);
void DWCUtilConnectDone_unk_020875f0(void);
void DWCUtilConnectDone_StartFadeOut(void);
void DWCUtilConnectDone_WaitFadeOut(void);
void DWCUtilConnectDone_CheckTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CONNECT_DONE_H */
