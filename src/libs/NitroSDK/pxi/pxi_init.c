#include <nitro/types.h>
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void PXI_Init(void) {
    PXI_InitFifo();
}

#pragma thumb reset
