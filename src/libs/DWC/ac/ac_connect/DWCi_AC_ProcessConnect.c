#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetState(void);
u8 *DWCi_AC_GetMemory(s32 mask);
s32 DWCi_AC_PrepareConnect(void);
s32 DWCi_AC_TryConnect(void);

s32 DWCi_AC_ProcessConnect(void) {
    s32 r = DWCi_AC_GetState();
    DWCi_AC_GetMemory(0x10);
    switch (r) {
    case 7:
        r = DWCi_AC_PrepareConnect();
        break;
    case 8:
        r = DWCi_AC_TryConnect();
        break;
    }
    return r;
}

#pragma thumb reset
