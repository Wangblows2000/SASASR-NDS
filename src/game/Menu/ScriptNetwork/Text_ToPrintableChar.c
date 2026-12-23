#include <nitro/types.h>

extern u16 kUnprintableChars[];
extern u8 gUiFonts[];
extern BOOL UiFontList_FindGlyph(void *a, BOOL b, u32 c);

#pragma thumb on
s8 Text_ToPrintableChar(u32 c, BOOL flag)
{
    int i;
    if (c >= 0xe000 && c <= 0xe03f)
        return 0x3f;
    if (c >= 0x2000 && c <= 0x3100)
        return 0x3f;
    if (c >= 0xff00)
        return 0x3f;
    for (i = 0; i < 11; i++) {
        if (c == kUnprintableChars[i])
            return 0x3f;
    }
    if ((u8)c == 0)
        return 0;
    if (c >= 0x20 && c <= 0x7f && flag) {
        if (UiFontList_FindGlyph(gUiFonts, flag, c))
            return (s8)c;
    }
    return 0x3f;
}
#pragma thumb reset
