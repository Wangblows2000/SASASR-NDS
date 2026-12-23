/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMemFunc_dwc_memfunc[];

void DWC_SetMemFunc(s32 p0, s32 p1) {
    *(u32 *)((u8 *)sMemFunc_dwc_memfunc + 0x4) = p0;
    *(u32 *)sMemFunc_dwc_memfunc = p1;
}

#pragma thumb reset
