/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetGT2ConnectionByAid();
s32 gt2GetOutgoingBufferFreeSpace();

s32 DWCi_GetFreeSendBufSize(void) {
    DWCi_GetGT2ConnectionByAid();
    s32 t0 = gt2GetOutgoingBufferFreeSpace();
    s32 v1 = (t0 - 0x207);
    if ((t0 - 0x207) <= 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
