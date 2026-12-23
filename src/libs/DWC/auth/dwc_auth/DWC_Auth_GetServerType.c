/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAuthHttpParam_dwc_auth[];
extern u8 data_0210c0e0[];
s32 strcmp();
extern u8 data_0210c190[];
extern u8 data_0210c1b8[];

s32 DWC_Auth_GetServerType(void) {
    s32 t0 = *(u32 *)gAuthHttpParam_dwc_auth;
    s32 t1 = strcmp(*(u32 *)gAuthHttpParam_dwc_auth, data_0210c0e0);
    if (t1 == 0) {
        return 1;
    }
    s32 t2 = strcmp(t0, data_0210c190);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = strcmp(t0, data_0210c1b8);
    if (t3 == 0) {
        return 2;
    }
    return 1;
}

#pragma thumb reset
