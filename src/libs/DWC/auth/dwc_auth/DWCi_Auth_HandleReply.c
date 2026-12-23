#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

typedef void *(*W60Alloc_02071654)(s32 heap, u32 size);
typedef void (*W60Free_02071654)(s32 heap, void *p, u32 size);

extern u8 sWiFiInfo_dwc_auth[];
s32 DWC_Http_ParseResult(u32 a, s32 b);
BOOL DWCi_Auth_ReadResultItems(void);
s32 DWCi_AUTH_UpDateWiFiID(u8 *a, u32 buf);
void DWCi_AUTH_RemakeWiFiID(u8 *a);
void DWCi_AUTH_MakeWiFiID(u32 buf);

s32 DWCi_Auth_HandleReply(void) {
    W60Alloc_02071654 alloc = *(W60Alloc_02071654 *)(W24_CTX + 0x120c);
    W60Free_02071654 free = *(W60Free_02071654 *)(W24_CTX + 0x1210);
    s32 st;
    void *p;

    if (DWC_Http_ParseResult(W24_U32(W24_CTX, 0x1314), 0) != 1) {
        W24_S32(W24_CTX, 0x1008) = 0x4e84;
        return 0xe;
    }
    if (DWCi_Auth_ReadResultItems()) {
        return 0xe;
    }
    st = W24_S32(W24_CTX, 0x1008);
    if (st < 0x4e84) {
        if (st == 0x4e22) {
            p = alloc(0, 0x71f);
            if (p == NULL) {
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 2;
            }
            if (DWCi_AUTH_UpDateWiFiID(sWiFiInfo_dwc_auth, ((u32)p + 0x1f) & ~0x1f) != 1) {
                free(0, p, 0);
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 0xf;
            }
            free(0, p, 0);
        }
        return 0x15;
    }
    switch (st) {
    case 0x4e88:
        DWCi_AUTH_RemakeWiFiID(sWiFiInfo_dwc_auth);
        W24_S32(W24_CTX, 0x1008) = 0x4e88;
        return 0x10;
    case 0x4e8c:
        p = alloc(0, 0x700);
        if (p == NULL) {
            W24_S32(W24_CTX, 0x1008) = 0x4e8c;
            return 0x11;
        }
        DWCi_AUTH_MakeWiFiID(((u32)p + 0x1f) & ~0x1f);
        free(0, p, 0);
        W24_S32(W24_CTX, 0x1008) = 0x4e8c;
        return 0x11;
    }
    return 0x12;
}

#pragma thumb reset
