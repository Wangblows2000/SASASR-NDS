// data: 0x0210c0c4-0x0210c0e0
#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

typedef struct {
    char *name;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
} UnkStruct_0210c0c4;

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_02129724;

extern char data_0210c0c0[];
UnkStruct_0210c0c4 gAuthHttpParam_dwc_auth = { data_0210c0c0, 0, 0x1000, 0, 0, 0, 20000 };
extern char data_0210c0e0[];
extern u8 sWiFiInfo_dwc_auth[];
extern UnkStruct_02129724 OSi_ThreadInfo;
s32 strcmp(const char *a, const char *b);
BOOL DWC_Http_Create(u32 h, u32 p);
void DWCi_BM_GetWiFiInfo(void *p);
u32 DWCi_Auth_AddLoginItems(u32 h, void *a, void *b);
BOOL DWC_Http_FinishHeader(u32 h);
s32 OS_GetThreadPriority(u32 v);
void DWC_Http_StartThread(u32 h, s32 v);

static inline void setup(void) {
    u8 *c;
    if (strcmp(gAuthHttpParam_dwc_auth.name, data_0210c0e0)) {
        gAuthHttpParam_dwc_auth.f14 = 1;
    }
    c = W24_CTX;
    gAuthHttpParam_dwc_auth.fc = W24_U32(c, 0x120c);
    gAuthHttpParam_dwc_auth.f10 = W24_U32(c, 0x1210);
}

s32 DWCi_Auth_StartRequest(s32 mode) {
    u8 *c;
    setup();
    if (DWC_Http_Create(W24_U32(W24_CTX, 0x1314), (u32)&gAuthHttpParam_dwc_auth)) {
        return 4;
    }
    if (mode == 1) {
        DWCi_BM_GetWiFiInfo(sWiFiInfo_dwc_auth);
    }
    c = W24_CTX;
    W24_U32(W24_CTX, 0x1004) = DWCi_Auth_AddLoginItems(W24_U32(c, 0x1314), c + 0x1200, c + 0x11cc);
    if (W24_U32(W24_CTX, 0x1004) != 0) {
        return 4;
    }
    if (DWC_Http_FinishHeader(W24_U32(W24_CTX, 0x1314))) {
        return 4;
    }
    DWC_Http_StartThread(W24_U32(W24_CTX, 0x1314), OS_GetThreadPriority(OSi_ThreadInfo.f4) - 1);
    return 0;
}

#pragma thumb reset
