/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];
s32 DWCi_GetConnectionAid();

void DWCi_RecvPing(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x70c);
    if (t0 != 0) {
        s32 t1 = DWCi_GetConnectionAid(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x70c))(p1, t1, *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x71c));
    }
}

#pragma thumb reset
