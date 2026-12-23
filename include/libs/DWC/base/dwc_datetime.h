#ifndef LIBS_DWC_BASE_DWC_DATETIME_H
#define LIBS_DWC_BASE_DWC_DATETIME_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/aoss/aoss.h"

typedef struct DWCiServerTime DWCiServerTime;


#ifdef __cplusplus
extern "C" {
#endif

extern const char *kMonthNames_dwc_datetime[];
extern char data_0210d44c[];
extern DWCiServerTime sServerTime_dwc_datetime;

BOOL DWCi_SetServerDateTime(const char *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_DATETIME_H */
