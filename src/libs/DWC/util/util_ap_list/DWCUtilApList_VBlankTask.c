/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_ap_list[];
s32 FX_ModS32();

void DWCUtilApList_VBlankTask(void) {
    if (*(u8 *)(*(u32 *)((u8 *)sState_util_ap_list + 0x4) + 0x56) != 0) {
        s32 t0 = FX_ModS32(*(u16 *)((u8 *)sState_util_ap_list + 0x2), 0x1c);
        *(volatile u32 *)0x4000010 = (((t0 - 0x32) << 0x10) & 0x1ff0000);
        *(volatile u32 *)0x4000018 = (((t0 - 0x32) << 0x10) & 0x1ff0000);
        *(u8 *)(*(u32 *)((u8 *)sState_util_ap_list + 0x4) + 0x56) = 0;
    }
}

#pragma thumb reset
