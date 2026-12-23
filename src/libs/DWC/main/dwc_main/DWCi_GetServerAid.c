/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetServerAID();
s32 DWCi_NodeInfoList_GetByIndex();

s32 DWCi_GetServerAid(void) {
    s32 t0 = DWC_GetServerAID();
    s32 v1 = t0;
    if (t0 == 0xff) {
        s32 t2 = DWCi_NodeInfoList_GetByIndex(0);
        s32 v3 = v1;
        if (t2 != 0) {
            v3 = *(u8 *)((u8 *)t2 + 0x16);
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
