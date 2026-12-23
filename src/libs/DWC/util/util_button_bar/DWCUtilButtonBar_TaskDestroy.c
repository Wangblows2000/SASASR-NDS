// bss: 0x02120228-0x0212022c
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
} UnkStruct_02120228;
UnkStruct_02120228 *sWork_util_button_bar = 0;
void DWCUtilTask_DeleteLater(int a, void *task);
void DWCUtilObj_Destroy(void *obj);
void DWCUtilHeap_FreeAndClear(void **pp);

void DWCUtilButtonBar_TaskDestroy(void *task) {
    int i;
    DWCUtilTask_DeleteLater(0, task);
    if (sWork_util_button_bar->x10 != NULL) {
        DWCUtilTask_DeleteLater(0, sWork_util_button_bar->x10);
    }
    for (i = 0; i < 2; i++) {
        if (sWork_util_button_bar->obj[i] != NULL) {
            DWCUtilObj_Destroy(sWork_util_button_bar->obj[i]);
        }
    }
    DWCUtilObj_Destroy(sWork_util_button_bar->x8);
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_button_bar);
}

#pragma thumb reset
