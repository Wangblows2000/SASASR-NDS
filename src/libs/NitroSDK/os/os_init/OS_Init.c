/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_InitCommon();

void OS_Init(void) {
    OSi_InitCommon();
}

#pragma thumb reset
