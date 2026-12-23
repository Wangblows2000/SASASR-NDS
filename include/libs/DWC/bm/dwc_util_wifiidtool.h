#ifndef LIBS_DWC_BM_DWC_UTIL_WIFIIDTOOL_H
#define LIBS_DWC_BM_DWC_UTIL_WIFIIDTOOL_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCAuthId DWCAuthId;
typedef struct DWCWiFiInfo DWCWiFiInfo;

#define DWC_UTIL_TEXT_CENTERED 0x480    /* text flags of DWCUtilText_DrawTextRect: vertical middle 0x80, horizontal centre 0x400 (NNS_G2D) */
#define DWC_UTIL_CANCELLED_FRAMES 120

struct DWCAuthId {
    /* 000 */ u64 userId;
    /* 008 */ u64 tempUserId;
    /* 010 */ s32 isAuthentic;  /* userId != 0 */
};

struct DWCWiFiInfo {
    /* 000 */ u64 userId;  /* permanent, given by the server; 0 = none (43 bits) */
    /* 008 */ u64 tempUserId;  /* made on the console (43 bits) */
    /* 010 */ u16 password;  /* 0..999, 10 bits */
    /* 012 */ u16 randomHistory;  /* random part of the last id */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kBytePermutation_dwc_util_wifiidtool[];
extern u8 kNibbleTable_dwc_util_wifiidtool[];

u64 DWCi_AUTH_EncodeWiFiID(u32 a, u32 b, u32 c, u32 d);
BOOL DWCi_AUTH_GetNewWiFiInfo(DWCWiFiInfo *o);
BOOL DWCi_AUTH_MakeWiFiID(u8 *buf);
BOOL DWCi_AUTH_UpDateWiFiID(DWCWiFiInfo *dst, void *buf);
BOOL DWCi_AUTH_RemakeWiFiID(DWCWiFiInfo *o);
void DWC_Auth_GetId(DWCAuthId *out);
BOOL DWC_Auth_CheckWiFiIDNeedCreate(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BM_DWC_UTIL_WIFIIDTOOL_H */
