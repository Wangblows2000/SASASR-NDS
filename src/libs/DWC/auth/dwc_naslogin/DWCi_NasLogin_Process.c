#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 f4;
    u32 f8;
} UnkStruct_0211bfa4;

extern UnkStruct_0211bfa4 sNasLogin_dwc_naslogin;
extern u8 sAuthParam_dwc_naslogin[];
extern u8 sHttp_dwc_naslogin[];
s32 DWC_Auth_GetError(void);
void DWC_Auth_GetResult(s32 *out);
void DWC_Auth_Destroy(void);
void DWCi_NasLogin_Clear(void);
s32 DWC_Auth_Create(void *a, void *b);

void DWCi_NasLogin_Process(void) {
    s32 a[0x71];
    s32 b[0x71];
    s32 v;
    s32 r = DWC_Auth_GetError();
    if (r == 0x15) {
        DWC_Auth_GetResult(a);
        if (a[0] == 20002) {
            DWC_Auth_Destroy();
            DWCi_NasLogin_Clear();
            if (DWC_Auth_Create(sAuthParam_dwc_naslogin, sHttp_dwc_naslogin) == 0) {
                return;
            }
            v = -20100;
        } else {
            sNasLogin_dwc_naslogin.f0 = 1;
            sNasLogin_dwc_naslogin.f8 = 1;
            return;
        }
    } else if (r != 0) {
        DWC_Auth_GetResult(b);
        DWC_Auth_Destroy();
        v = b[0];
    } else {
        return;
    }
    sNasLogin_dwc_naslogin.f0 = 1;
    sNasLogin_dwc_naslogin.f8 = 0;
    sNasLogin_dwc_naslogin.f4 = v;
}

#pragma thumb reset
