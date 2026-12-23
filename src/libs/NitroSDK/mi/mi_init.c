#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_init.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_wram.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void MI_Init(void) {
    MI_SetWramBank(3);
    MI_StopDma(0);
}

#pragma thumb reset
