#include <nitro/types.h>
#include "libs/DWC/base/dwc_error.h"

#pragma thumb on

u32 DWC_GetLastErrorEx(u32 *p0, u32 *out) {
    if (p0 != NULL) {
        *p0 = (*(DWCErrorState *)sLastError_dwc_error).code;
    }
    if (out != NULL) {
        switch ((*(DWCErrorState *)sLastError_dwc_error).error) {
        case 2: case 3: case 4: case 5: case 8:
            *out = 6;
            break;
        case 6:
            *out = 3;
            break;
        case 21:
            *out = 2;
            break;
        case 7:
            *out = 4;
            break;
        case 10: case 11: case 12: case 20:
            *out = 1;
            break;
        case 1: case 9:
            *out = 7;
            break;
        case 13:
            *out = 5;
            break;
        case 14: case 16: case 18:
            *out = 6;
            break;
        case 15: case 17: case 19:
            *out = 2;
            break;
        default:
            *out = 0;
            break;
        }
    }
    return (*(DWCErrorState *)sLastError_dwc_error).error;
}

void DWC_ClearError(void) {
    if (*(u32 *)sLastError_dwc_error != 9) {
        *(u32 *)sLastError_dwc_error = 0;
        *(u32 *)((u8 *)sLastError_dwc_error + 0x4) = 0;
    }
}

s32 DWCi_IsError(void) {
    if (*(u32 *)sLastError_dwc_error != 0) {
        return 1;
    }
    return 0;
}

void DWCi_SetError(s32 p0, s32 p1) {
    if (*(u32 *)sLastError_dwc_error != 9) {
        *(u32 *)sLastError_dwc_error = p0;
        *(u32 *)((u8 *)sLastError_dwc_error + 0x4) = p1;
    }
}

#pragma thumb reset

