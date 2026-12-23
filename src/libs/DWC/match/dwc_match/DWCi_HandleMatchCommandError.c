/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_HandleSBError();
s32 DWCi_HandleGPError_dwc_match();

void DWCi_HandleMatchCommandError(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u8 *)((u8 *)t0 + 0x15) == 0) {
        DWCi_HandleSBError(p0);
        return;
    }
    DWCi_HandleGPError_dwc_match(p0);
}

#pragma thumb reset
