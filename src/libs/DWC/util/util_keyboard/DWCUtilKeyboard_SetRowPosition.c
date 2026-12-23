#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207d77c;

typedef struct {
    void *win[3][4];
    OamAttr_0207d77c *obj[0x2f];
    OamAttr_0207d77c *obj2[4];
    void *spr[2];
    void *f104[4];
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d77c;

typedef struct {
    u8 v[5];
} UnkCnt_0207d77c;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern const UnkCnt_0207d77c kRowKeyCounts_util_keyboard;
extern const UnkCnt_0207d77c kRowModKeyCounts_util_keyboard;
extern const UnkCnt_0207d77c kRowButtonCounts_util_keyboard;
extern UnkPos_0207d77c kKeyPositions_util_keyboard[];
extern UnkPos_0207d77c kModKeyPositions_util_keyboard[];
extern UnkPos_0207d77c kButtonPositions_util_keyboard[];

void DWCUtilText_ArrangeObj(void *w, int x, int y, void *a, int b);
s32 FX_ModS32(s32 a, s32 b);
void DWCUtilObj_SetEffect(void *obj, int a, int b, int c);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);

static inline void SetObjPos_0207d77c(OamAttr_0207d77c *o, int x, int y)
{
    o->attr01 = (o->attr01 & 0xfe00ff00) | (u8)y | ((x & 0x1ff) << 16);
}

#pragma thumb on
void DWCUtilKeyboard_SetRowPosition(int page, int row, int y)
{
    UnkCnt_0207d77c n0 = kRowKeyCounts_util_keyboard;
    UnkCnt_0207d77c n1 = kRowModKeyCounts_util_keyboard;
    UnkCnt_0207d77c n2 = kRowButtonCounts_util_keyboard;
    int idx;
    int i;
    int m;

    for (i = 0, idx = row * 12; i < ((u8 *)&n0)[row]; i++, idx++) {
        sWork_util_keyboard->obj[idx]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c(sWork_util_keyboard->obj[idx], kKeyPositions_util_keyboard[idx].x, y);
    }
    if (row < 4) {
        DWCUtilText_ArrangeObj(sWork_util_keyboard->win[page][row], kKeyPositions_util_keyboard[row * 12].x, y, sWork_util_keyboard->f104[row], 2);
    }
    m = FX_ModS32(row + 3, 4);
    for (i = 0; i < ((u8 *)&n1)[row]; i++) {
        sWork_util_keyboard->obj2[m]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c(sWork_util_keyboard->obj2[m], kModKeyPositions_util_keyboard[m].x, y);
    }
    for (i = 0; i < ((u8 *)&n2)[row]; i++) {
        DWCUtilObj_SetEffect(sWork_util_keyboard->spr[i], -1, 0, 0);
        DWCUtilObj_SetPosition(sWork_util_keyboard->spr[i], -1, kButtonPositions_util_keyboard[i].x, y);
    }
}
#pragma thumb reset
