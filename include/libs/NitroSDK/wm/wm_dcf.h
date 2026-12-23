#ifndef LIBS_NITROSDK_WM_WM_DCF_H
#define LIBS_NITROSDK_WM_WM_DCF_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 WM_StartDCF(void *cb, void *buf, u32 size);
s32 WM_SetDCFData(void *cb, const u8 *mac, void *buf, u32 size);
s32 WM_EndDCF(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_DCF_H */
