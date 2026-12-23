/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_SetWramBank();
s32 MI_StopDma();

void MI_Init(void) {
    MI_SetWramBank(3);
    MI_StopDma(0);
}

#pragma thumb reset
