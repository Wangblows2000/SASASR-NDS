#include <nitro/types.h>

#pragma thumb on

extern u8 *sProf_dwc_prof;
BOOL OS_IsThreadTerminated(void *p);
u32 DWC_AC_GetApType(void);
BOOL DWCi_Prof_ParseResult(void);
void DWCi_SetError(s32 a, s32 b);
void DWC_Http_Destroy(u8 *o);
void DWC_Free(u32 a, void *p, u32 c);

s32 DWC_CheckProfanityProcess(void) {
    s32 ret;
    u32 v;
    if (sProf_dwc_prof == NULL || *(u32 *)(sProf_dwc_prof + 0x1be0) == 0) {
        return 0;
    }
    if (OS_IsThreadTerminated(sProf_dwc_prof + 0x1b74) == 1) {
        v = DWC_AC_GetApType();
        if (v == 0xff || v > 99) {
            v = 99;
        }
        switch (*(u32 *)(sProf_dwc_prof + 0x1020)) {
        case 8:
            if (DWCi_Prof_ParseResult() == 0) {
                ret = 3;
                break;
            }
            ret = 2;
            break;
        case 2:
            DWCi_SetError(8, -52100 - (s32)v);
            ret = 3;
            break;
        case 3:
        case 4:
        case 6:
            DWCi_SetError(0x12, -33010);
            ret = 3;
            break;
        default:
            DWCi_SetError(0x12, -33030);
            ret = 3;
            break;
        }
    } else {
        return 1;
    }
    DWC_Http_Destroy(sProf_dwc_prof);
    DWC_Free(0, sProf_dwc_prof, 0);
    sProf_dwc_prof = NULL;
    return ret;
}

#pragma thumb reset
