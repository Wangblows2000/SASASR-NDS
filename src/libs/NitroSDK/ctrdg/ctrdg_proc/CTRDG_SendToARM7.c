/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PXI_SendWordByFifo();

void CTRDG_SendToARM7(s32 p0) {
    PXI_SendWordByFifo(0x10, p0, 0);
}

#pragma thumb reset
