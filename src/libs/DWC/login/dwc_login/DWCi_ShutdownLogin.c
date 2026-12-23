/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NasLogin_IsDone();
s32 DWCi_NasLogin_Abort();
extern u8 spLoginControl_dwc_login[];

void DWCi_ShutdownLogin(void) {
    s32 t0 = DWCi_NasLogin_IsDone();
    if (t0 == 0) {
        DWCi_NasLogin_Abort();
    }
    *(u32 *)spLoginControl_dwc_login = 0;
}

#pragma thumb reset
