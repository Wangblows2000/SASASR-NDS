/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PXI_InitFifo();

void PXI_Init(void) {
    PXI_InitFifo();
}

#pragma thumb reset
