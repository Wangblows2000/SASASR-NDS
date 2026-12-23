/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];
s32 DWCi_ChangeState();
s32 DWCi_InitGPProcessCount();

void DWCi_LoginCallback(s32 p0, s32 p1) {
    if ((s32)p0 == 0) {
        *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x64) = p1;
        DWCi_ChangeState(3);
        DWCi_InitGPProcessCount();
    } else {
        DWCi_ChangeState(0);
    }
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x70);
    if (t1 != 0) {
        ((s32 (*)())t1)(p0, p1, *(u32 *)((u8 *)t0 + 0x74), t1);
    }
}

#pragma thumb reset
