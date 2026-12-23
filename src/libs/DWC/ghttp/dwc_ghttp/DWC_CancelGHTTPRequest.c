/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ghttpCancelRequest();
s32 DWCi_FindGHTTPRequest();
s32 DWC_Free();
s32 DWCi_RemoveGHTTPRequest();

void DWC_CancelGHTTPRequest(s32 p0) {
    ghttpCancelRequest();
    s32 t0 = DWCi_FindGHTTPRequest(p0);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        if (t1 != 0) {
            DWC_Free(4, t1, 0);
        }
        DWCi_RemoveGHTTPRequest(t0);
    }
}

#pragma thumb reset
