#ifndef LIBS_DWC_BM_DWC_BACKUP_H
#define LIBS_DWC_BM_DWC_BACKUP_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCWiFiInfo DWCWiFiInfo;
typedef struct UnkStruct_02073dec UnkStruct_02073dec;

struct UnkStruct_02073dec {
    u64 f0[2];
    u16 f10;
    u16 f12;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sNvram_dwc_backup[];
extern u8 sWiFi_dwc_backup[];
extern u8 data_0211dd11[];
extern u8 data_0211dd12[];
extern u8 data_0211dd16[];
extern u8 data_0211dd18[];
extern vu8 sNvramStatus_dwc_backup;

void DWCi_BM_GetApInfo(s32 p0);
void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p);
void DWCi_BACKUPlReadPages(s32 p0, s32 p1, s32 p2);
void DWCi_BACKUPlWriteAndVerifyPage(s32 p0, s32 p1, s32 p2);
BOOL DWCi_BM_SetWiFiInfo(u32 a, u8 *buf);
s32 DWCi_BACKUPlInit(u8 *p0);
void DWCi_BACKUPlRead(s32 p0);
BOOL DWCi_BACKUPlWritePage(u8 *buf, u32 *flags, u32 x);
BOOL DWCi_BACKUPlWriteAll(u8 *buf);
void DWCi_BACKUPlSetWiFi(s32 p0);
u8 DWCi_BACKUPlConvMaskCidr(const u8 *p);
void DWCi_BACKUPlConvMaskAddr(s32 bits, u8 *out);
BOOL DWC_BACKUPlCheckSsid(const u8 *s);
BOOL DWC_BACKUPlCheckIp(const void *a, const void *b);
s32 DWC_BACKUPlCheckAddress(u8 *p0);
BOOL NVRAMm_ExecuteCommand(s32 state, u32 addr, u32 size, u32 buf);
BOOL readNvram(u32 addr, u32 size, void *buf);
void writeNvram(u32 addr, u32 size, void *buf);
s32 verify_dwc_backup(s32 p0, s32 p1, s32 p2);
BOOL writeDisable(void);
s32 Callback_NVRAM(s32 p0, s32 p1, s32 p2);
u8 *DWCi_BACKUPlConvWifiInfo(const DWCWiFiInfo *p);
s32 DWCi_BACKUPlGetWifi(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BM_DWC_BACKUP_H */
