/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMemHeader();
extern u8 sMemFunc_dwc_memfunc[];

void DWC_Free(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = DWCi_GetMemHeader(p1);
        ((s32 (*)())*(u32 *)sMemFunc_dwc_memfunc)(p0, t0, (*(u32 *)((u8 *)t0 + 0x4) + 0x20));
    }
}

#pragma thumb reset
