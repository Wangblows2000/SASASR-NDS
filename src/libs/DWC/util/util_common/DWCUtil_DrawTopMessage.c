#include <nitro/types.h>

#pragma thumb on

extern u8 sIsTopMessageShown_util_common;
extern u8 data_0210d5dc[];
extern void *gDWCUtilMessages;
void GXS_LoadBG0Scr(void *buf, int offs, u32 size);
void DWCUtil_LoadGraphic(void *name, void (*load)(void *buf, int offs, u32 size));
void *DWCUtilText_CreateBgCanvas(int a, int b);
void *DWCUtil_GetMessageWithDigit(void *a, void *b, void *c, void *d);
void *DWCUtil_GetMessageTextFlags(void);
void DWCUtilText_DrawTextRect(void *w, int x, int y, int wd, int ht, int pal, void *font, void *text);
void DWCUtilText_RequestUpload(void *w);

BOOL DWCUtil_DrawTopMessage(void *a, void *b, void *c) {
    void *w;
    void *text;
    if (sIsTopMessageShown_util_common) {
        return FALSE;
    }
    DWCUtil_LoadGraphic(data_0210d5dc, GXS_LoadBG0Scr);
    *(vu32 *)0x04001010 = 0x01920000;
    w = DWCUtilText_CreateBgCanvas(1, 0);
    text = DWCUtil_GetMessageWithDigit(gDWCUtilMessages, a, b, c);
    DWCUtilText_DrawTextRect(w, 0x14, 0, 0xd8, 0x40, 2, DWCUtil_GetMessageTextFlags(), text);
    DWCUtilText_RequestUpload(w);
    sIsTopMessageShown_util_common = 1;
    return TRUE;
}

#pragma thumb reset
