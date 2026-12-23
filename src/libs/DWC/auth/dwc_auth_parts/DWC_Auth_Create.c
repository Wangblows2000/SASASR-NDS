#include <nitro/types.h>
#include "base.h"

typedef struct DWCAuthParam DWCAuthParam;
typedef struct UnkMgr_0207112c UnkMgr_0207112c;

typedef void *(*DWCAllocFn)(s32 name, u32 size);

typedef void (*DWCFreeFn)(s32 name, void *ptr, u32 size);

struct DWCAuthParam {
    /* 000 */ u16 ingamesn[26];  /* UTF-16 in-game name, word 25 is forced to 0 */
    /* 034 */ char gsbrcd [12];  /* byte 11 is forced to 0; game code (4) and player id (7 digits, base 32), the end of the GameSpy login name */
    /* 040 */ DWCAllocFn alloc;
    /* 044 */ DWCFreeFn free;
};

struct UnkMgr_0207112c {
    u32 state;  /* 0x00 */
    u8 *work;   /* 0x04 */
    u32 unk8;   /* 0x08 */
};

#pragma thumb on

extern UnkMgr_0207112c sAuth_dwc_auth;
void MI_CpuFill8(void *dst, u8 val, u32 n);
s32 DWCi_Auth_StartRequest(s32 a);
void DWCi_Auth_StartThread(void);

s32 DWC_Auth_Create(DWCAuthParam *cfg, u32 arg) {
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
    *(DWCAuthParam *)(sAuth_dwc_auth.work + 0x11cc) = *cfg;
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
