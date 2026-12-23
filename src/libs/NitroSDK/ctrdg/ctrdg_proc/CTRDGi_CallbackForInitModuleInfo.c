/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 CTRDGi_Work[];
s32 OS_Terminate();

void CTRDGi_CallbackForInitModuleInfo(s32 p0, s32 p1) {
    if ((0x3f & (s32)p1) == 1) {
        *(u16 *)CTRDGi_Work = 1;
        return;
    }
    OS_Terminate((0x3f & (s32)p1), p1);
}

#pragma thumb reset
