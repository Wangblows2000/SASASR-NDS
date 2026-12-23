#include <nitro/types.h>

#pragma thumb on

extern void **sSprites_util_cursor;
extern u8 kPairCells_util_cursor[][2];
void DWCUtilCursor_Hide(void);
void *DWCUtilCell_CreateObj(int a, int b, int c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);

void DWCUtilCursor_ShowPair(int idx, int x0, int x1, int y) {
    int i;
    DWCUtilCursor_Hide();
    for (i = 0; i < 2; i++) {
        sSprites_util_cursor[i] = DWCUtilCell_CreateObj(0, kPairCells_util_cursor[idx][i], 1);
        DWCUtilObj_SetPriority(sSprites_util_cursor[i], -1, 1);
    }
    DWCUtilObj_SetPosition(sSprites_util_cursor[0], -1, x0, y);
    DWCUtilObj_SetPosition(sSprites_util_cursor[1], -1, x1, y);
}

#pragma thumb reset
