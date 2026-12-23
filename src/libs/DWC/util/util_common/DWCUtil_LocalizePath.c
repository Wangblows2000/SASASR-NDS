/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPath_util_common[];
s32 strncpy();
s32 DWCUtil_GetLanguage();
extern u8 kLanguageLetters_util_common[];

s32 DWCUtil_LocalizePath(u8 *p0) {
    strncpy(sPath_util_common, p0, 0x3f);
    s32 t0 = *(u8 *)((u8 *)p0 + 0x5);
    if (t0 == 0x78) {
        return (s32)sPath_util_common;
    }
    s32 t1 = DWCUtil_GetLanguage(t0);
    if (*(u8 *)((u8 *)p0 + 0x5) == 0x79) {
        if (t1 != 0) {
            return (s32)sPath_util_common;
        }
    }
    *(u8 *)((u8 *)sPath_util_common + 0x5) = *(u8 *)((u8 *)kLanguageLetters_util_common + t1);
    return (s32)sPath_util_common;
}

#pragma thumb reset
