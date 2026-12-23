#ifndef LIBS_DWC_UTIL_UTIL_LED_H
#define LIBS_DWC_UTIL_UTIL_LED_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void DWCUtilLed_Update(void);
void DWCUtilLed_Restore(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_LED_H */
