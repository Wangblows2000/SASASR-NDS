#ifndef LIBS_DWC_BASE_DWC_ERROR_H
#define LIBS_DWC_BASE_DWC_ERROR_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCErrorState DWCErrorState;

#define DWC_ERROR_FATAL 9         /* stays set, DWC_ClearError and DWCi_SetError do nothing */

struct DWCErrorState {
    /* 000 */ s32 error;
    /* 004 */ s32 code;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sLastError_dwc_error[];

u32 DWC_GetLastErrorEx(u32 *p0, u32 *out);
void DWC_ClearError(void);
s32 DWCi_IsError(void);
void DWCi_SetError(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_ERROR_H */
