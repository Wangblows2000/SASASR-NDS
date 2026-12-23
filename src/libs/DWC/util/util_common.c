#include <nitro/types.h>
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message.h"
#include "libs/DWC/util/util_step_bar.h"
#include "libs/DWC/util/util_text.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_cache.h"

#pragma thumb on

void DWCUtil_InitTopMessage(void) {
    *(u8 *)sIsTopMessageShown_util_common = 0;
}

BOOL DWCUtil_DrawTopMessage(void *a, void *b, void *c) {
    void *w;
    void *text;
    if ((*(u8 *)sIsTopMessageShown_util_common)) {
        return FALSE;
    }
    DWCUtil_LoadGraphic(data_0210d5dc, ((void (*)(void *, int, u32))GXS_LoadBG0Scr));
    *(vu32 *)0x04001010 = 0x01920000;
    w = DWCUtilText_CreateBgCanvas(1, 0);
    text = (void *)DWCUtil_GetMessageWithDigit((u8 *)gDWCUtilMessages, (s32)a, (s32)b, (s32)c);
    DWCUtilText_DrawTextRect(w, 0x14, 0, 0xd8, 0x40, 2, DWCUtil_GetMessageTextFlags(), (s32)text);
    DWCUtilText_RequestUpload((s32)w);
    (*(u8 *)sIsTopMessageShown_util_common) = 1;
    return TRUE;
}

s32 DWCUtil_ClearTopMessage(void) {
    if (*(u8 *)sIsTopMessageShown_util_common == 0) {
        return 0;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(1);
    *(u8 *)sIsTopMessageShown_util_common = 0;
    return 1;
}

s32 DWCUtil_LocalizePath(u8 *p0) {
    strncpy(sPath_util_common, p0, 0x3f);
    s32 t0 = *(u8 *)((u8 *)p0 + 0x5);
    if (t0 == 0x78) {
        return (s32)sPath_util_common;
    }
    s32 t1 = ((s32 (*)())DWCUtil_GetLanguage)(t0);
    if (*(u8 *)((u8 *)p0 + 0x5) == 0x79) {
        if (t1 != 0) {
            return (s32)sPath_util_common;
        }
    }
    *(u8 *)((u8 *)sPath_util_common + 0x5) = *(u8 *)((u8 *)kLanguageLetters_util_common + t1);
    return (s32)sPath_util_common;
}

void DWCUtil_LoadGraphic(void *name, void (*load)(void *buf, int offs, u32 size)) {
    u32 size;
    void *buf = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(name), &size, 4);
    DC_FlushRange(buf, size);
    load(buf, 0, size);
    ((void (*)(void *))DWCUtilFile_Unload)(buf);
}

void DWCUtil_ShowStepBar(void *p) {
    int kind;
    DWCUtil_GetTransition((u8 *)&kind, 0);
    if (kind == 1) {
        DWCUtilStepBar_Create((s32)p);
    } else if (kind == 2) {
        DWCUtilStepBar_SetStep((s32)p);
    }
}

void DWCUtil_ShowButtonBar(void *p) {
    u32 v;
    DWCUtil_GetTransition(0, (u8 *)&v);
    if (v == 1) {
        DWCUtilButtonBar_Create((int)p);
    }
}

void DWCUtil_DrawMessage(s32 p0) {
    s32 t0 = (s32)DWCUtilText_CreateBgCanvas(0, 0);
    s32 t1 = DWCUtil_GetMessage((u8 *)*(u32 *)((u8 *)&gDWCUtilMessages), p0);
    s32 t2 = DWCUtil_GetMessageTextFlags();
    DWCUtilText_DrawTextRect((UnkStruct_0208d204 *)t0, 0xd, 0x28, 0xe6, 0x70, 2, t2, t1);
    DWCUtilText_RequestUpload(t0);
}

void DWCUtil_DrawMessageWithName(const void *a, void *b) {
    void *w = DWCUtilText_CreateBgCanvas(0, 0);
    void *text = (void *)DWCUtil_GetMessage((u8 *)gDWCUtilMessages, (s32)b);
    DWCUtilText_DrawTextRect(w, 0xd, 0x3c, 0xe6, 0x5e, 2, DWCUtil_GetMessageTextFlags(), (s32)text);
    {
        int i = DWCUtil_GetLanguage();
        int j = DWCUtil_GetLanguage();
        DWCUtilText_DrawText(w, kNamePositions_util_common[i].x0, data_020fd4d6[j].x0, 2, 0x209, (s32)a);
    }
    DWCUtilText_RequestUpload((s32)w);
}

s32 DWCUtil_GetMessageTextFlags(void) {
    s32 t0 = DWCUtil_GetLanguage();
    return *(u32 *)((u8 *)kTextFlags_util_common + (t0 << 2));
}

#pragma thumb reset

