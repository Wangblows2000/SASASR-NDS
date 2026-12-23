#include <nitro/types.h>

#pragma thumb on

extern void **sSprites_util_cursor;
void DWCUtilCursor_Hide(void);
void *DWCUtilCell_CreateObj(int a, int b, int c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);

void DWCUtilCursor_ShowBox(int x0, int x1, int y0, int y1) {
    int i;
    int id = 6;
    DWCUtilCursor_Hide();
    for (i = 0; i < 4; i++) {
        sSprites_util_cursor[i] = DWCUtilCell_CreateObj(0, id, 1);
        DWCUtilObj_SetPriority(sSprites_util_cursor[i], -1, 1);
        id++;
    }
    DWCUtilObj_SetPosition(sSprites_util_cursor[0], -1, x0, y0);
    DWCUtilObj_SetPosition(sSprites_util_cursor[1], -1, x1, y0);
    DWCUtilObj_SetPosition(sSprites_util_cursor[2], -1, x0, y1);
    DWCUtilObj_SetPosition(sSprites_util_cursor[3], -1, x1, y1);
}

#pragma thumb reset
