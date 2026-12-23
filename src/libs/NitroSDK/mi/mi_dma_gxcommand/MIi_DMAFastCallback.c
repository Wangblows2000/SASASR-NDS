/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sDmaParams_mi_dma_gxcommand[];

void MIi_DMAFastCallback(void) {
    *(u32 *)sDmaParams_mi_dma_gxcommand = 0;
    u32 t0 = *(u32 *)((u8 *)sDmaParams_mi_dma_gxcommand + 0x14);
    u32 t1 = *(u32 *)((u8 *)sDmaParams_mi_dma_gxcommand + 0x10);
    if (t1 != 0) {
        ((s32 (*)())t1)(t0, t1);
    }
}

#pragma thumb reset
