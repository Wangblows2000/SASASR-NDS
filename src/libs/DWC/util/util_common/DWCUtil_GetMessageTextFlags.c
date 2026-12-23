/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtil_GetLanguage();
extern u8 kTextFlags_util_common[];

s32 DWCUtil_GetMessageTextFlags(void) {
    s32 t0 = DWCUtil_GetLanguage();
    return *(u32 *)((u8 *)kTextFlags_util_common + (t0 << 2));
}

#pragma thumb reset
