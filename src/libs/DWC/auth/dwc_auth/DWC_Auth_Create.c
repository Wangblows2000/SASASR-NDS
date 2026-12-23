#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 words[0x10];                    /* 0x00 */
    void *(*alloc)(s32 heap, u32 size); /* 0x40 */
    u32 unk44;
} UnkCfg_0207112c;

typedef struct {
    u32 state;  /* 0x00 */
    u8 *work;   /* 0x04 */
    u32 unk8;   /* 0x08 */
} UnkMgr_0207112c;

extern UnkMgr_0207112c sAuth_dwc_auth;
void MI_CpuFill8(void *dst, u8 val, u32 n);
s32 DWCi_Auth_StartRequest(s32 a);
void DWCi_Auth_StartThread(void);

s32 DWC_Auth_Create(UnkCfg_0207112c *cfg, u32 arg) {
    void *(*alloc)(s32 heap, u32 size) = cfg->alloc;
    s32 r;
    if (sAuth_dwc_auth.work != NULL) {
        return 2;
    }
    sAuth_dwc_auth.work = alloc(0, 0x13f4);
    if (sAuth_dwc_auth.work == NULL) {
        return 2;
    }
    MI_CpuFill8(sAuth_dwc_auth.work, 0, 0x13f4);
    *(u32 *)(sAuth_dwc_auth.work + 0x1314) = arg;
    sAuth_dwc_auth.unk8 = 0;
    MI_CpuFill8(sAuth_dwc_auth.work + 0x1008, 0, 0x1c4);
    *(u32 *)(sAuth_dwc_auth.work + 0x1008) = 0x4e84;
    *(UnkCfg_0207112c *)(sAuth_dwc_auth.work + 0x11cc) = *cfg;
    *(u16 *)(sAuth_dwc_auth.work + 0x11fe) = 0;
    *(u8 *)(sAuth_dwc_auth.work + 0x120b) = 0;
    *(s32 *)(sAuth_dwc_auth.work + 0x1004) = DWCi_Auth_StartRequest(1);
    r = *(s32 *)(sAuth_dwc_auth.work + 0x1004);
    if (r == 0) {
        sAuth_dwc_auth.state = 0;
        DWCi_Auth_StartThread();
        return 0;
    }
    return r;
}

#pragma thumb reset
