#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02120378 UnkStruct_02120378;
typedef struct UnkTab_020fdec4 UnkTab_020fdec4;

struct UnkStruct_02120378 {
    u32 f0;
    u32 f4;
    u32 f8[3];
    u32 f14;
    u16 f18;
    u8 f1a;
    s8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
};

struct UnkTab_020fdec4 {
    u8 v[6];
};

extern UnkStruct_02120378 *sWork_util_message_box;

#pragma thumb on

extern UnkTab_020fdec4 kDimsBrightWindow_util_message_box;
extern void *gDWCUtilMessages;
extern u8 kFrameCells_util_message_box[];
extern const u8 kButtonCounts_util_message_box[];
extern const u8 kButtonCells_util_message_box[][2];
extern const u16 kTextSizes_util_message_box[];
extern const u16 data_020fde54[];
extern u8 kBrightWindow_util_message_box[];

void *DWCUtil_GetMessageWithDigit(void *a, s32 b, s32 c, s32 d);
void *DWCUtilHeap_Alloc(u32 size, s32 align);
void G2x_SetBlendBrightness_(vu16 *reg, s32 plane, s32 evy);
u32 DWCUtilCell_CreateObj(s32 a, s32 b, s32 c);
void DWCUtilObj_SetPosition(u32 obj, s32 a, s32 x, s32 y);
void DWCUtilObj_SetPriority(u32 obj, s32 a, s32 b);
u32 DWCUtilText_CreateObjCanvas(s32 a, s32 b, s32 c, s32 d, u32 *out, s32 e);
u32 DWCUtilObj_Create(s32 a, u32 b, s32 c);
void *DWCUtil_GetMessageTextFlags(void);
void DWCUtilText_DrawTextRect(u32 w, s32 a, s32 b, s32 c, s32 d, s32 e, void *f, void *text);
void DWCUtilText_ArrangeObj(u32 w, s32 a, s32 b, u32 c, s32 d);
void DWCUtilGx_SetWindowPlanes(s32 a, s32 b, s32 c, s32 d);
void DWCUtilGx_SetWindowRect(s32 a, s32 b, void *c);
void DWCUtilMessageBox_SetY(s32 x);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilMessageBox_DimTask(void);
void DWCUtilMessageBox_SlideInTask(void);

void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e) {
    UnkTab_020fdec4 tbl = kDimsBrightWindow_util_message_box;
    u32 out;
    void *text;
    s32 i;

    text = DWCUtil_GetMessageWithDigit(gDWCUtilMessages, a, d, e);
    sWork_util_message_box = DWCUtilHeap_Alloc(0x20, 4);
    sWork_util_message_box->f1c = b;
    sWork_util_message_box->f1b = -2;
    sWork_util_message_box->f1e = c;
    G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x1f, 0);
    sWork_util_message_box->f0 = DWCUtilCell_CreateObj(0, kFrameCells_util_message_box[b], 0);
    DWCUtilObj_SetPosition(sWork_util_message_box->f0, -1, 0x100, 0);
    DWCUtilObj_SetPriority(sWork_util_message_box->f0, -1, 0);
    for (i = 0; i < kButtonCounts_util_message_box[b]; i++) {
        sWork_util_message_box->f8[i] = DWCUtilCell_CreateObj(0, kButtonCells_util_message_box[b][i], 0);
        DWCUtilObj_SetPosition(sWork_util_message_box->f8[i], -1, 0x100, 0);
        DWCUtilObj_SetPriority(sWork_util_message_box->f8[i], -1, 0);
    }
    sWork_util_message_box->f8[2] = DWCUtilText_CreateObjCanvas(0, 0x20, 0xc, 1, &out, 0);
    sWork_util_message_box->f4 = DWCUtilObj_Create(0, out, 0);
    DWCUtilText_DrawTextRect(sWork_util_message_box->f8[2], 0, 0, kTextSizes_util_message_box[b * 2], data_020fde54[b * 2], 2, DWCUtil_GetMessageTextFlags(), text);
    DWCUtilText_ArrangeObj(sWork_util_message_box->f8[2], 0x100, 0, sWork_util_message_box->f4, 0);
    DWCUtilGx_SetWindowPlanes(0, 0, 0x1f, 0);
    DWCUtilGx_SetWindowPlanes(0, 1, 0x1f, tbl.v[sWork_util_message_box->f1c]);
    DWCUtilGx_SetWindowPlanes(0, 3, 0x1f, 1);
    DWCUtilGx_SetWindowRect(0, 1, kBrightWindow_util_message_box);
    DWCUtilMessageBox_SetY(0xc0);
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffff1fff) | 0x6000;
    if (c) {
        sWork_util_message_box->f14 = DWCUtilTask_Add(1, DWCUtilMessageBox_DimTask, 0, 0x78);
    } else {
        sWork_util_message_box->f14 = DWCUtilTask_Add(1, DWCUtilMessageBox_SlideInTask, 0, 0x78);
    }
}

#pragma thumb reset
