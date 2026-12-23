/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetByProfileId();

s32 DWCi_GetAidFromProfileId(void) {
    s32 t0 = DWCi_NodeInfoList_GetByProfileId();
    if (t0 == 0) {
        return 0xff;
    }
    return *(u8 *)((u8 *)t0 + 0x16);
}

#pragma thumb reset
