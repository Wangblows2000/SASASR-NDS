#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xc];
    u64 fc;
    u64 f14;
} UnkStruct_0211bfa4;

typedef struct {
    u8 f0[0x40];
    u32 f40;
    u32 f44;
} UnkStruct_0211bfc0;

extern UnkStruct_0211bfa4 sNasLogin_dwc_naslogin;
extern UnkStruct_0211bfc0 sAuthParam_dwc_naslogin;
extern u8 data_0211bff4[];
extern u8 sHttp_dwc_naslogin[];
void DWCi_NasLogin_Clear(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u64 OS_GetTick(void);
s32 DWC_Auth_Create(void *a, void *b);

BOOL DWCi_NasLogin_StartAsync(const void *a, const void *b, u64 c, u32 e, u32 f) {
    DWCi_NasLogin_Clear();
    MI_CpuCopy8(a, &sAuthParam_dwc_naslogin, 0x34);
    MI_CpuCopy8(b, data_0211bff4, 0xc);
    sAuthParam_dwc_naslogin.f40 = e;
    sAuthParam_dwc_naslogin.f44 = f;
    sNasLogin_dwc_naslogin.f14 = OS_GetTick();
    sNasLogin_dwc_naslogin.fc = c;
    if (DWC_Auth_Create(&sAuthParam_dwc_naslogin, sHttp_dwc_naslogin) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
