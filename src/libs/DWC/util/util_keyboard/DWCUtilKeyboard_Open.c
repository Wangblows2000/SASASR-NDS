#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207cc84;

typedef struct {
    void *win[3][4];
    OamAttr_0207cc84 *obj[0x2f];
    OamAttr_0207cc84 *obj2[4];
    void *spr[2];
    void *f104[4];
    void *f114;
    void *task;
    u8 f11c;
    u8 f11d;
    u8 f11e;
    u8 f11f;
    u8 f120;
    u8 f121;
    u8 f122;
    u8 f123;
    u8 f124;
    u8 f125[3];
} UnkStruct_0212027c;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern const u8 kModKeyCells_util_keyboard[];
extern const u8 kButtonCells_util_keyboard[];
extern const u16 *kPageLabels_util_keyboard[];

void *DWCUtilHeap_Alloc(u32 size, u32 align);
OamAttr_0207cc84 *DWCUtilCell_CreateOam(int a, int b);
void *DWCUtilCell_CreateObj(int a, int b, int c);
void DWCUtilObj_SetEffect(void *obj, int a, int b, int c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void *DWCUtilText_CreateObjCanvas(int a, int b, int c, int d, u32 *out, int e);
void DWCUtilText_DrawTextRect(void *w, int x, int y, int wd, int ht, int pal, int font, u16 *text);
void *DWCUtilObj_Create(int a, u32 b, int c);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilKeyboard_SlideInRow0(void *task);
void DWCUtilKeyboard_SetRowPosition(int a, int b, int y);

#pragma thumb on
void DWCUtilKeyboard_Open(void)
{
    u16 rect[4] = {0};
    u32 tmp;
    u16 text[2];
    int i;
    int j;
    int idx;
    void *w;
    int k;

    rect[2] = 0x11;
    rect[3] = 0x12;
    sWork_util_keyboard = DWCUtilHeap_Alloc(sizeof(UnkStruct_0212027c), 4);
    sWork_util_keyboard->f11c = 0xff;
    sWork_util_keyboard->f121 = 0;
    sWork_util_keyboard->f123 = 1;
    sWork_util_keyboard->f124 = 1;
    for (i = 0; i < 0x2f; i++) {
        sWork_util_keyboard->obj[i] = DWCUtilCell_CreateOam(0, 0x34);
        sWork_util_keyboard->obj[i]->attr01 = (sWork_util_keyboard->obj[i]->attr01 & 0xc1fffcff) | 0x200;
        sWork_util_keyboard->obj[i]->attr2 = (sWork_util_keyboard->obj[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 4; i++) {
        sWork_util_keyboard->obj2[i] = DWCUtilCell_CreateOam(0, kModKeyCells_util_keyboard[i]);
        sWork_util_keyboard->obj2[i]->attr01 = (sWork_util_keyboard->obj2[i]->attr01 & 0xc1fffcff) | 0x200;
        sWork_util_keyboard->obj2[i]->attr2 = (sWork_util_keyboard->obj2[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        sWork_util_keyboard->spr[i] = DWCUtilCell_CreateObj(0, kButtonCells_util_keyboard[i], 1);
        DWCUtilObj_SetEffect(sWork_util_keyboard->spr[i], -1, 0x200, 0);
        DWCUtilObj_SetPriority(sWork_util_keyboard->spr[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            w = DWCUtilText_CreateObjCanvas(0, 0x1c, 2, 0, &tmp, 0);
            k = 0;
            sWork_util_keyboard->win[i][j] = w;
            idx = j * 12;
            rect[0] = 0;
            for (; k < 12; k++, idx++) {
                text[0] = kPageLabels_util_keyboard[i][idx];
                DWCUtilText_DrawTextRect(sWork_util_keyboard->win[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, text);
                rect[0] += 0x12;
            }
            if (i == 0) {
                sWork_util_keyboard->f104[j] = DWCUtilObj_Create(0, tmp, 1);
            }
        }
    }
    sWork_util_keyboard->f114 = DWCUtilCell_CreateObj(0, 0x40, 1);
    DWCUtilObj_SetEffect(sWork_util_keyboard->f114, -1, 0x200, 0);
    DWCUtilObj_SetPriority(sWork_util_keyboard->f114, -1, 2);
    sWork_util_keyboard->task = DWCUtilTask_Add(0, DWCUtilKeyboard_SlideInRow0, 0, 0x78);
    DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard->f11d, 0, 0xc0);
}
#pragma thumb reset
