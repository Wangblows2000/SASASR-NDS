#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
} UnkObj_02083280;

typedef struct {
    void *x0;
    UnkObj_02083280 *x4;
    u8 x8[0xc];
    u8 x14;
} UnkStruct_02120304;

typedef struct {
    void (*fn[5])(u8 *buf);
} UnkFns_0210de84;

typedef struct {
    u8 b[5];
} UnkBytes5_020fda4c;

extern UnkFns_0210de84 kGetters_util_edit_addr;
extern UnkBytes5_020fda4c kTitles_util_edit_addr;
extern UnkStruct_02120304 *sWork_util_edit_addr;
extern u8 data_0210deac[];

void *DWCUtilHeap_Alloc(u32 size, int align);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
s32 memcmp(const void *a, const void *b, u32 n);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void DWCUtilEditAddr_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
UnkObj_02083280 *DWCUtilCell_CreateOam(s32 a, s32 b);
void DWCUtilEditAddr_SetCursorPosition(void);
void DWCUtilEditAddr_DrawDigits(void);
void DWCUtil_SetState(void (*fn)(void));
void DWCUtilEditAddr_StartFadeIn(void);

void DWCUtilEditAddr_Init(void) {
    UnkFns_0210de84 fns = kGetters_util_edit_addr;
    UnkBytes5_020fda4c tbl = kTitles_util_edit_addr;
    s32 idx;
    UnkStruct_02120304 *p;

    sWork_util_edit_addr = DWCUtilHeap_Alloc(0x18, 4);
    DWCUtil_GetSceneArgs(&idx, NULL);
    fns.fn[idx](sWork_util_edit_addr->x8);
    p = sWork_util_edit_addr;
    if (memcmp(p->x8, data_0210deac, 3) != 0) {
        p->x14 = 3;
    } else {
        MI_CpuFill8(p->x8, 0, 0xc);
        sWork_util_edit_addr->x14 = 0;
    }
    DWCUtilEditAddr_LoadGraphics();
    DWCUtilHeadline_Show(idx + 0xb);
    DWCUtil_DrawTopMessage(tbl.b[idx], -1, 0);
    DWCUtil_ShowStepBar(2);
    sWork_util_edit_addr->x0 = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_edit_addr->x4 = DWCUtilCell_CreateOam(0, 0x3f);
    sWork_util_edit_addr->x4->x4 = (sWork_util_edit_addr->x4->x4 & ~0xc00) | 0xc00;
    DWCUtilEditAddr_SetCursorPosition();
    DWCUtilEditAddr_DrawDigits();
    DWCUtil_SetState(DWCUtilEditAddr_StartFadeIn);
}

#pragma thumb reset
