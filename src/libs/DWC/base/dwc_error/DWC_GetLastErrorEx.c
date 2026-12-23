#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_0211dd40;

extern UnkStruct_0211dd40 sLastError_dwc_error;

u32 DWC_GetLastErrorEx(u32 *p0, u32 *out) {
    if (p0 != NULL) {
        *p0 = sLastError_dwc_error.f4;
    }
    if (out != NULL) {
        switch (sLastError_dwc_error.f0) {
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
    return sLastError_dwc_error.f0;
}

#pragma thumb reset
