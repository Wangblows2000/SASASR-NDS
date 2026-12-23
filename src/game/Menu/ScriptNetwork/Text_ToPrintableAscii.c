#include <nitro/types.h>

extern u8 gUiFonts[];
extern s8 sPrintableText[];
extern BOOL UiFontList_FindFont(void *a);
extern void MIi_CpuClearFast(u32 v, void *dst, u32 size);
extern s8 Text_ToPrintableChar(u32 c, BOOL flag);

#pragma thumb on
s8 *Text_ToPrintableAscii(const u16 *s)
{
    BOOL flag = UiFontList_FindFont(gUiFonts);
    s8 *p = sPrintableText;
    MIi_CpuClearFast(0, p, 0x20);
    do {
        *p = Text_ToPrintableChar(*s++, flag);
    } while (*p++ != 0);
    *p = 0;
    return sPrintableText;
}
#pragma thumb reset
