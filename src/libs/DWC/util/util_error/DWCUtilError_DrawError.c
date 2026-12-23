#include <nitro/types.h>

#pragma thumb on

extern s32 sErrorCode_util_error;
extern u8 kFontByLanguage_util_error[];
extern void *gDWCUtilMessages;
extern char data_0210df38[];
extern const u16 kCodePositions_util_error[];
extern const u16 data_020fda6e[];

void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
s32 DWCUtil_GetLanguage(void);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
void *DWCUtil_GetMessage(void *p, s32 i);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);
void DWCUtilString_ToUtf16(u16 *dst, const char *src, s32 n);
void DWCUtilText_DrawFixedPitch(void *w, s32 a, s32 b, s32 c, s32 d, u16 *s, s32 e);
void *DWCUtil_GetMessageTextFlags(void);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, void *f, void *text);
void DWCUtilText_RequestUpload(void *w);

void DWCUtilError_DrawError(void) {
    u16 wbuf[8];
    s32 mode;
    char buf[8];
    s32 icon = 0;
    s32 v;
    void *win;
    void *text;
    s32 y;
    s32 x;

    DWCUtil_GetSceneArgs(NULL, &mode);
    v = sErrorCode_util_error;
    if (v >= -20099) {
    } else if (v >= -20100) {
        icon = 0x2;
    } else if (v >= -20101) {
        icon = 0x13;
    } else if (v >= -20107) {
        icon = 0x2;
    } else if (v >= -20108) {
        icon = 0x12;
    } else if (v >= -20109) {
        icon = 0x2;
    } else if (v >= -20110) {
        icon = 0x3;
    } else if (v >= -20999) {
        icon = 0x2;
    } else if (v >= -22999) {
    } else if (v >= -23999) {
        icon = 0x13;
    } else if (v >= -49999) {
    } else if (v >= -50002) {
        icon = 0x7;
    } else if (v >= -50003) {
        icon = 0x5;
    } else if (v >= -50098) {
    } else if (v >= -50099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 7;
        }
    } else if (v >= -51098) {
    } else if (v >= -51099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 8;
        }
    } else if (v >= -51102) {
        icon = 0x9;
    } else if (v >= -51103) {
        icon = 0x5;
    } else if (v >= -51199) {
    } else if (v >= -51299) {
        icon = 0x14;
    } else if (v >= -51302) {
        icon = 0x15;
    } else if (v >= -51303) {
        icon = 0x4;
    } else if (v >= -51999) {
    } else if (v >= -52002) {
        icon = 0xa;
    } else if (v >= -52003) {
        icon = 0x16;
    } else if (v >= -52099) {
    } else if (v >= -52103) {
        icon = 0xb;
    } else if (v >= -52199) {
    } else if (v >= -52203) {
        icon = 0xb;
    } else if (v >= -52299) {
    } else if (v >= -52399) {
        icon = 0x2;
    } else if (v >= -52999) {
    } else if (v >= -53299) {
        icon = 0x2;
    }
    win = DWCUtilText_CreateBgCanvas(0, kFontByLanguage_util_error[DWCUtil_GetLanguage()]);
    text = DWCUtil_GetMessage(gDWCUtilMessages, icon);
    OS_SNPrintf(buf, 8, data_0210df38, -sErrorCode_util_error);
    DWCUtilString_ToUtf16(wbuf, buf, 8);
    y = data_020fda6e[DWCUtil_GetLanguage() * 2];
    x = kCodePositions_util_error[DWCUtil_GetLanguage() * 2];
    DWCUtilText_DrawFixedPitch(win, x, y, 2, 10, wbuf, 0);
    DWCUtilText_DrawTextRect(win, 0xd, 0x3c, 0xe6, 0x5e, 2, DWCUtil_GetMessageTextFlags(), text);
    DWCUtilText_RequestUpload(win);
}

#pragma thumb reset
