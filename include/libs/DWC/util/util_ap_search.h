#ifndef LIBS_DWC_UTIL_UTIL_AP_SEARCH_H
#define LIBS_DWC_UTIL_UTIL_AP_SEARCH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_connection.h"

typedef struct ApSearchState ApSearchState;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e080[];
extern u8 data_0210e098[];
extern u8 data_0210e0b0[];
extern ApSearchState sState_util_ap_search;

void DWCUtilApSearch_Init(void);
void DWCUtilApSearch_LoadGraphics(void);
void DWCUtilApSearch_StartFadeIn(void);
void DWCUtilApSearch_WaitFadeIn(void);
void DWCUtilApSearch_WaitButtonsOpen(void);
void DWCUtilApSearch_Main(void);
void DWCUtilApSearch_CheckScan(void);
void DWCUtilApSearch_HandleInput(void);
void DWCUtilApSearch_unk_0208638c(void);
void DWCUtilApSearch_CheckResult(void);
void DWCUtilApSearch_BeginClose(void);
void DWCUtilApSearch_StartFadeOut(void);
void DWCUtilApSearch_WaitFadeOut(void);
void DWCUtilApSearch_WaitMessageResult(void);
void DWCUtilApSearch_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AP_SEARCH_H */
