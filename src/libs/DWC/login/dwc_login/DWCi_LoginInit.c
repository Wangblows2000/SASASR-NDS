#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void MI_CpuFill8(void *, u32, u32);
void DWCi_NasLogin_IsUserIdAuthentic(void);

void DWCi_LoginInit(UnkCtx_02120450 *p, u32 a1, u32 *a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    spLoginControl_dwc_login = p;
    MI_CpuFill8(p, 0, 0x260);
    spLoginControl_dwc_login->unk0 = a2;
    spLoginControl_dwc_login->state = 0;
    spLoginControl_dwc_login->unk8 = a3;
    spLoginControl_dwc_login->unkC = s0;
    spLoginControl_dwc_login->unk10 = s1;
    spLoginControl_dwc_login->cb = (void (*)(s32, s32, u32))s2;
    spLoginControl_dwc_login->unk18 = s3;
    spLoginControl_dwc_login->unk1C = a1;
    DWCi_NasLogin_IsUserIdAuthentic();
}

#pragma thumb reset
