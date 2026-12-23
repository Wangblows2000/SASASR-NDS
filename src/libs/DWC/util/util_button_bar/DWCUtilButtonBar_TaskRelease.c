#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
extern UnkStruct_02120228 *sWork_util_button_bar;
extern u8 kDWCUtilButtonCounts[];
extern u8 kDWCUtilButtonCells[][2];
void *DWCUtilObj_GetOam(void *obj, int a);
void DWCUtilCell_CopyToOam(int a, int b, void *c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilButtonBar_SetY(int y);
void DWCUtilTask_DeleteLater(int a, void *task);

void DWCUtilButtonBar_TaskRelease(void *task) {
    sWork_util_button_bar->x14++;
    if (sWork_util_button_bar->x14 >= 0x10) {
        int n = kDWCUtilButtonCounts[sWork_util_button_bar->x17];
        int i;
        for (i = 0; i < n; i++) {
            int c = kDWCUtilButtonCells[sWork_util_button_bar->x17][i];
            DWCUtilCell_CopyToOam(0, c, DWCUtilObj_GetOam(sWork_util_button_bar->obj[i], 0));
            DWCUtilObj_SetPriority(sWork_util_button_bar->obj[i], -1, 1);
        }
        DWCUtilButtonBar_SetY(0xa8);
        sWork_util_button_bar->x14 = 0;
        sWork_util_button_bar->x16 = -1;
        if (sWork_util_button_bar->x10 != NULL) {
            sWork_util_button_bar->x10 = NULL;
            DWCUtilTask_DeleteLater(0, task);
        }
    }
}

#pragma thumb reset
