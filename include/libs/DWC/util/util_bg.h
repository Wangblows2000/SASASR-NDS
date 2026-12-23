#ifndef LIBS_DWC_UTIL_UTIL_BG_H
#define LIBS_DWC_UTIL_UTIL_BG_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u32 *sWork_util_bg;

void DWCUtilBg_CreateScreenBuffer(s32 p0);
void DWCUtilBg_DestroyScreenBuffer(void);
void DWCUtilBg_RequestScreenUpload(void);
void DWCUtilBg_CopyToScreenBuffer(const u16 *src, s32 x, s32 w, s32 h);
void DWCUtilBg_UploadScreen(void);
void DWCUtilBg_TransferPaletteRow(s32 p0, s32 p1, s32 p2);
void DWCUtilBg_UploadPaletteRow(s32 p0);
void DWCUtilBg_TransferPalette(s32 p0);
void DWCUtilBg_UploadPalette(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_BG_H */
