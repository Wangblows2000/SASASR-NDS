#ifndef LIBS_DWC_UTIL_UTIL_MOVE_CONFIRM_H
#define LIBS_DWC_UTIL_UTIL_MOVE_CONFIRM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_opt_menu.h"

typedef struct DWCUtilMoveConfirmWork DWCUtilMoveConfirmWork;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd74[];
extern DWCUtilMoveConfirmWork sWork_util_move_confirm;

void DWCUtilMoveConfirm_Init(void);
void DWCUtilMoveConfirm_LoadGraphics(void);
void DWCUtilMoveConfirm_StartFadeIn(void);
void DWCUtilMoveConfirm_WaitFadeIn(void);
void DWCUtilMoveConfirm_WaitMessageBoxOpen(void);
void DWCUtilMoveConfirm_Main(void);
void DWCUtilMoveConfirm_unk_0208146c(void);
void DWCUtilMoveConfirm_unk_02081470(void);
void DWCUtilMoveConfirm_StartFadeOut(void);
void DWCUtilMoveConfirm_WaitFadeOut(void);
void DWCUtilMoveConfirm_Exit(void);
void DWCUtilMoveConfirm_OnMultibootEvent(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_CONFIRM_H */
