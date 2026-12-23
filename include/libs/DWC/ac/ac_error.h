#ifndef LIBS_DWC_AC_AC_ERROR_H
#define LIBS_DWC_AC_AC_ERROR_H

#include <nitro/types.h>
#include "base.h"

typedef struct WMGameInfo WMGameInfo;

struct WMGameInfo {
    /* 000 */ u16 magicNumber;  /* must be 1 */
    /* 002 */ u8 unk_02[2];
    /* 004 */ u32 ggid;  /* must be WDS_GGID */
    /* 008 */ u16 tgid;  /* used to skip beacons that were already read */
    /* 00a */ u8 userGameInfoLength;  /* must be 70 */
    /* 00b */ u8 unk_0b[5];
    /* 010 */ u8 userGameInfo[0x70];  /* encrypted WdsApEntry */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 DWCi_AC_ProcessError(void);
s32 DWCi_AC_GetErrorCode(void);
s32 DWCi_AC_GetFatalErrorCode(s32 k);
s32 DWCi_AC_GetWcmErrorCode(void);
s32 DWCi_AC_GetNoApErrorCode(u8 *p0);
s32 DWCi_AC_GetConnectErrorCode(WMGameInfo *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_ERROR_H */
