/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWCi_AC_MakeSocConfig();
extern u8 SOCLiYieldWait[];
s32 SOC_Startup();
s32 DWCi_AC_SetError();

s32 DWCi_AC_StartSoc(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_GetMemory(4);
    DWCi_AC_MakeSocConfig(t0, p0, t1);
    *(u32 *)SOCLiYieldWait = 4;
    s32 t2 = SOC_Startup(t1);
    if (t2 != 0) {
        DWCi_AC_SetError(2);
        return 0x11;
    }
    return 0xc;
}

#pragma thumb reset
