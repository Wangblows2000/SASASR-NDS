#ifndef LIBS_DWC_AC_AC_LIST_H
#define LIBS_DWC_AC_AC_LIST_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kSsidWayport2[];
extern u8 kSsidFreespot[];
extern u8 kSsidNintendoWfc[];
extern u8 data_0210c028[];

BOOL DWCi_AC_BuildSearchList(s32 mode);
s32 DWCi_AC_GetFreespotApType(u8 *x);
u8 DWCi_AC_CountSearchEntries(void);
u8 DWCi_AC_BuildBroadcastSsidList(u8 *o);
u8 DWCi_AC_BuildHiddenSsidList(u8 *o);
u8 DWCi_AC_AddUserSsids(u8 *o);
u8 DWCi_AC_CountDirectedAps(u8 *o);
u8 DWCi_AC_FindDirectedAp(u8 *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_LIST_H */
