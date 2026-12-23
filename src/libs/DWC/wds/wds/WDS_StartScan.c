#include <nitro/types.h>
typedef struct {
    u8 *buf;
    u16 bufSize;
    u16 channel;
    u16 maxTime;
    u8 bssid[6];
    u16 scanType;
    u8 pad12[0x32];
    void *cb;
} UnkScan_0206e054;
typedef struct {
    u8 pad0[0xf00];
    u8 buf[0x400];
    UnkScan_0206e054 scan;
    u8 pad1348[0x748];
    s32 state;
} UnkWork_0206e054;
extern UnkWork_0206e054 *sWork_wds;
void MI_CpuFill8(void *dst, s32 c, u32 n);
u16 WM_GetAllowedChannel(void);
u16 WM_GetDispersionScanPeriod(void);
void WDSi_ScanCallback(void *arg);
s32 WM_StartScanEx(void (*cb)(void *), UnkScan_0206e054 *p);
#pragma thumb on
s32 WDS_StartScan(void *cb) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    sWork_wds->scan.buf = sWork_wds->buf;
    sWork_wds->scan.bufSize = 0x400;
    sWork_wds->scan.channel = WM_GetAllowedChannel();
    sWork_wds->scan.maxTime = WM_GetDispersionScanPeriod();
    sWork_wds->scan.scanType = 1;
    MI_CpuFill8(sWork_wds->scan.bssid, 0xff, 6);
    sWork_wds->scan.cb = cb;
    sWork_wds->state = 1;
    r = WM_StartScanEx(WDSi_ScanCallback, &sWork_wds->scan);
    if (r == 2) {
        r = 0;
    }
    return r;
}
#pragma thumb reset
