/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDWCUtil[];

s32 DWCUtil_GetLanguage(void) {
    return *(u8 *)gDWCUtil;
}

#pragma thumb reset
