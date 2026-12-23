#ifndef LIBS_DWC_AOSS_AOSS_WCM_H
#define LIBS_DWC_AOSS_AOSS_WCM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct AossWcm AossWcm;
typedef struct UnkStruct_02078370 UnkStruct_02078370;

struct UnkStruct_02078370 {
    s16 apiid;
    s16 err;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 WCM_Bssid_Any[];
extern u8 WCM_Essid_Any[];
extern AossWcm sAossWcm;
extern u8 sAossBssid[];
extern u8 sAossSsid[];

void AOSS_WcmNotify(UnkStruct_02078370 *arg);
BOOL AOSS_WcmReturnToIdle(void);
s32 AOSS_WcmCopyApList(u8 *buf, s32 max);
BOOL AOSS_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d);
s32 AOSS_WcmEndSearch(void);
s32 AOSS_WcmDisconnect(void);
s32 AOSS_WcmCleanup(void);
BOOL AOSS_WcmConnect(const void *cfg, const void *opt, u32 arg);
BOOL AOSS_WcmStartup(void *cb, u8 *buf, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AOSS_AOSS_WCM_H */
