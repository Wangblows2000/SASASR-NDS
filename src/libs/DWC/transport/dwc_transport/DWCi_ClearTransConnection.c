/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];

void DWCi_ClearTransConnection(s32 p0) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        *(u32 *)((u8 *)(t0 + ((s32)p0 * 0x38)) + 0xc) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x10) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x14) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x18) = 0;
        *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1c) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x4) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x8) = 0;
        *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1d) = 0;
        *(u16 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x22) = 0;
    }
}

#pragma thumb reset
