#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_020744f0;

typedef struct {
    u8 pad0[0x11];
    u8 b11;
    u8 pad12[4];
    u8 b16;
    u8 b17;
} UnkStruct_0211dd00;

extern UnkStruct_0211dd00 sNvram_dwc_backup;
extern u8 sWiFi_dwc_backup[];
extern u8 data_0211dd12[];
extern u8 data_0211dd18[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);

u8 *DWCi_BACKUPlConvWifiInfo(const UnkStruct_020744f0 *p) {
    u64 t = (u64)p->f8;
    u8 *ret = sWiFi_dwc_backup;
    MI_CpuCopy8(p, ret, 5);
    sNvram_dwc_backup.b11 = ((p->f0 >> 40) & 7) | ((t & 0x1f) << 3);
    t >>= 5;
    MI_CpuCopy8(&t, data_0211dd12, 4);
    sNvram_dwc_backup.b16 = ((t >> 32) & 0x3f) | ((p->f10 & 3) << 6);
    sNvram_dwc_backup.b17 = p->f10 >> 2;
    MI_CpuCopy8(&p->f12, data_0211dd18, 2);
    return ret;
}

#pragma thumb reset
