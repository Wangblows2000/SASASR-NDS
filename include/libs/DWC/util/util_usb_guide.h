#ifndef LIBS_DWC_UTIL_UTIL_USB_GUIDE_H
#define LIBS_DWC_UTIL_UTIL_USB_GUIDE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e1f8[];
extern u8 data_0210e210[];
extern u8 data_0210e228[];
extern u8 sIsAccepted_util_usb_guide;

void DWCUtilUsbGuide_Init(void);
void DWCUtilUsbGuide_LoadGraphics(void);
void DWCUtilUsbGuide_StartFadeIn(void);
void DWCUtilUsbGuide_WaitFadeIn(void);
void DWCUtilUsbGuide_WaitButtonsOpen(void);
void DWCUtilUsbGuide_Main(void);
void DWCUtilUsbGuide_HandleInput(void);
void DWCUtilUsbGuide_unk_02087b50(void);
void DWCUtilUsbGuide_CheckResult(void);
void DWCUtilUsbGuide_BeginClose(void);
void DWCUtilUsbGuide_StartFadeOut(void);
void DWCUtilUsbGuide_WaitFadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_USB_GUIDE_H */
