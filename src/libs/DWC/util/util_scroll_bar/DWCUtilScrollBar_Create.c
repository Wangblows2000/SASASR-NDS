#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

extern u8 kKnobCells_util_scroll_bar[];
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void DWCUtilRect_SetPoint(void *a, s32 b, void *dst);
u32 DWCUtilCell_CreateObj(s32 a, s32 b, s32 c);
void DWCUtilObj_SetPosition(u32 h, s32 a, void *b, s32 c);
void DWCUtilObj_SetPriority(u32 h, s32 a, s32 b);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilScrollBar_Update(void);

void DWCUtilScrollBar_Create(u8 a, u8 b, void *c, s32 d, s32 e) {
    sScrollBar_util_scroll_bar = DWCUtilHeap_Alloc(0x20, 4);
    sScrollBar_util_scroll_bar->f1b = a;
    sScrollBar_util_scroll_bar->f19 = b;
    sScrollBar_util_scroll_bar->f1a = e;
    DWCUtilRect_SetPoint(c, d, &sScrollBar_util_scroll_bar->f10);
    sScrollBar_util_scroll_bar->f0 = DWCUtilCell_CreateObj(0, kKnobCells_util_scroll_bar[a], 1);
    DWCUtilObj_SetPosition(sScrollBar_util_scroll_bar->f0, -1, c, d + e);
    DWCUtilObj_SetPriority(sScrollBar_util_scroll_bar->f0, -1, 1);
    sScrollBar_util_scroll_bar->fc = DWCUtilTask_Add(0, DWCUtilScrollBar_Update, 0, 0x80);
}

#pragma thumb reset
