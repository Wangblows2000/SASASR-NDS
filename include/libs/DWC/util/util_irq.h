#ifndef LIBS_DWC_UTIL_UTIL_IRQ_H
#define LIBS_DWC_UTIL_UTIL_IRQ_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sSaved_util_irq[];

void DWCUtilIrq_Init(void);
void DWCUtilIrq_Shutdown(void);
void DWCUtilIrq_VBlankHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_IRQ_H */
