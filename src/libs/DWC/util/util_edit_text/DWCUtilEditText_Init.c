#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[2];
} UnkTab_020fda14;

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_02082b54;

typedef struct {
    void *win;              /* 0x00 */
    UnkOam_02082b54 *oam;   /* 0x04 */
    u8 f8[0x21];            /* 0x08 */
    u8 f29;                 /* 0x29 */
    u8 pad2a[2];
} UnkObj_02120300;

extern UnkTab_020fda14 kTitles_util_edit_text;
extern UnkObj_02120300 *sWork_util_edit_text;
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void DWCUtil_GetSceneArgs(s32 *out, s32 *out2);
void DWCUtilConfig_GetSsid(void *p);
u8 DWCUtilString_GetLength(void *p, s32 n);
void DWCUtilEditText_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
UnkOam_02082b54 *DWCUtilCell_CreateOam(s32 a, s32 b);
void DWCUtilEditText_SetCursorPosition(void);
void DWCUtilEditText_DrawText(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditText_StartFadeIn(void);

void DWCUtilEditText_Init(void) {
    s32 idx;
    s32 mode;
    UnkTab_020fda14 tab = kTitles_util_edit_text;
    sWork_util_edit_text = DWCUtilHeap_Alloc(sizeof(UnkObj_02120300), 4);
    DWCUtil_GetSceneArgs(&idx, &mode);
    if (idx == 0) {
        DWCUtilConfig_GetSsid(sWork_util_edit_text->f8);
        sWork_util_edit_text->f29 = DWCUtilString_GetLength(sWork_util_edit_text->f8, 0x20);
    }
    DWCUtilEditText_LoadGraphics();
    DWCUtilHeadline_Show(idx + 9);
    if (mode == 1) {
        DWCUtil_DrawTopMessage(0x35, -1, 0);
    } else {
        DWCUtil_DrawTopMessage(tab.v[idx], -1, 0);
    }
    DWCUtil_ShowStepBar(2);
    sWork_util_edit_text->win = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_edit_text->oam = DWCUtilCell_CreateOam(0, 0x3e);
    sWork_util_edit_text->oam->attr2 = (sWork_util_edit_text->oam->attr2 & ~0xc00) | (3 << 10);
    DWCUtilEditText_SetCursorPosition();
    DWCUtilEditText_DrawText();
    DWCUtil_SetState(DWCUtilEditText_StartFadeIn);
}

#pragma thumb reset
