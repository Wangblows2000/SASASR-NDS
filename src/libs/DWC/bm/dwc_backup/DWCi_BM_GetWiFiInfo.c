#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0[2];
    u16 f10;
    u16 f12;
} UnkStruct_02073dec;

extern u8 sWiFi_dwc_backup[];
extern u8 data_0211dd11[];
extern u8 data_0211dd16[];
extern u8 data_0211dd18[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p) {
    MI_CpuCopy8(sWiFi_dwc_backup, &p->f0[0], 6);
    p->f0[0] &= 0x7ffffffffffULL;
    {
        u64 *q;
        MI_CpuCopy8(data_0211dd11, &p->f0[1], 6);
        q = &p->f0[1];
        *q = (*q >> 3) & 0x7ffffffffffULL;
    }
    MI_CpuCopy8(data_0211dd16, &p->f10, 2);
    p->f10 >>= 6;
    p->f10 &= 0x3ff;
    MI_CpuCopy8(data_0211dd18, &p->f12, 2);
}

#pragma thumb reset
