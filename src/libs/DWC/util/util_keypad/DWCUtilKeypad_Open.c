#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207def4;

typedef struct {
    u16 v[3];
} UnkRect3_0207def4;

typedef struct {
    void *win[4];
    OamAttr_0207def4 *obj[10];
    OamAttr_0207def4 *obj2[2];
    void *spr[2];
    void *f48[4];
    void *f58;
    void *task;
    u8 f60;
    u8 f61;
    u8 f62;
    u8 f63;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 f67;
    u8 f68;
    u8 f69[3];
} UnkStruct_02120280;

extern UnkStruct_02120280 *sWork_util_keypad;
extern const UnkRect3_0207def4 data_020fd8cc;
extern const u8 kExtraKeyCells_util_keypad[];
extern const u8 kButtonCells_util_keypad[];
extern const u16 kKeyLabels_util_keypad[];

void *DWCUtilHeap_Alloc(u32 size, u32 align);
OamAttr_0207def4 *DWCUtilCell_CreateOam(int a, int b);
void *DWCUtilCell_CreateObj(int a, int b, int c);
void DWCUtilObj_SetEffect(void *obj, int a, int b, int c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void *DWCUtilText_CreateObjCanvas(int a, int b, int c, int d, u32 *out, int e);
void DWCUtilText_DrawTextRect(void *w, int x, int y, int wd, int ht, int pal, int font, u16 *text);
void *DWCUtilObj_Create(int a, u32 b, int c);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilKeypad_SlideInRow0(void *task);
void DWCUtilKeypad_SetRowPosition(int a, int y);

#pragma thumb on
void DWCUtilKeypad_Open(void)
{
    u16 rect[4];
    u32 tmp;
    u16 text[2];
    int i;
    int idx;
    int k;
    void *w;

    *(UnkRect3_0207def4 *)rect = data_020fd8cc;
    *(volatile u16 *)&rect[2] = 0x1c;
    rect[3] = 0x14;
    sWork_util_keypad = DWCUtilHeap_Alloc(sizeof(UnkStruct_02120280), 4);
    sWork_util_keypad->f60 = 0x1f;
    sWork_util_keypad->f63 = 0;
    sWork_util_keypad->f66 = 1;
    sWork_util_keypad->f67 = 1;
    sWork_util_keypad->f68 = 1;
    for (i = 0; i < 10; i++) {
        sWork_util_keypad->obj[i] = DWCUtilCell_CreateOam(0, 0x36);
        sWork_util_keypad->obj[i]->attr01 = (sWork_util_keypad->obj[i]->attr01 & 0xc1fffcff) | 0x200;
        sWork_util_keypad->obj[i]->attr2 = (sWork_util_keypad->obj[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        sWork_util_keypad->obj2[i] = DWCUtilCell_CreateOam(0, kExtraKeyCells_util_keypad[i]);
        sWork_util_keypad->obj2[i]->attr01 = (sWork_util_keypad->obj2[i]->attr01 & 0xc1fffcff) | 0x200;
        sWork_util_keypad->obj2[i]->attr2 = (sWork_util_keypad->obj2[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        sWork_util_keypad->spr[i] = DWCUtilCell_CreateObj(0, kButtonCells_util_keypad[i], 1);
        DWCUtilObj_SetEffect(sWork_util_keypad->spr[i], -1, 0x200, 0);
        DWCUtilObj_SetPriority(sWork_util_keypad->spr[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 4; i++) {
        w = DWCUtilText_CreateObjCanvas(0, 0xc, 4, 0, &tmp, 0);
        k = 0;
        sWork_util_keypad->win[i] = w;
        rect[0] = 0;
        idx = i * 3;
        for (; k < 3; k++, idx++) {
            text[0] = kKeyLabels_util_keypad[idx];
            DWCUtilText_DrawTextRect(sWork_util_keypad->win[i], rect[0], rect[1], rect[2], rect[3], 2, 0x480, text);
            rect[0] += 0x20;
        }
        sWork_util_keypad->f48[i] = DWCUtilObj_Create(0, tmp, 0);
    }
    sWork_util_keypad->f58 = DWCUtilCell_CreateObj(0, 0x44, 1);
    DWCUtilObj_SetEffect(sWork_util_keypad->f58, -1, 0x200, 0);
    DWCUtilObj_SetPriority(sWork_util_keypad->f58, -1, 2);
    sWork_util_keypad->task = DWCUtilTask_Add(0, DWCUtilKeypad_SlideInRow0, 0, 0x78);
    DWCUtilKeypad_SetRowPosition(0, 0xc0);
}
#pragma thumb reset
