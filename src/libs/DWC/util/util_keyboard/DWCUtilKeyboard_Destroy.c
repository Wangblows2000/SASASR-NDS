// bss: 0x0212027c-0x02120280
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0[3][4];
    void *f30[0x2f];
    void *fec[4];
    u32 ffc[2];
    u32 f104[4];
} UnkStruct_0212027c;

UnkStruct_0212027c *sWork_util_keyboard = 0;
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilObj_Destroy(u32 h);
void DWCUtilText_DestroyObjCanvas(u32 h);
void DWCUtilOam_Free(void *p);
void DWCUtilHeap_FreeAndClear(void **p);

void DWCUtilKeyboard_Destroy(void *task) {
    s32 i;
    s32 j;
    DWCUtilTask_DeleteLater(0, task);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            DWCUtilText_DestroyObjCanvas(sWork_util_keyboard->f0[j][i]);
            if (j == 0) {
                DWCUtilObj_Destroy(sWork_util_keyboard->f104[i]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilObj_Destroy(sWork_util_keyboard->ffc[i]);
    }
    for (i = 0; i < 4; i++) {
        DWCUtilOam_Free(sWork_util_keyboard->fec[i]);
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilOam_Free(sWork_util_keyboard->f30[i]);
    }
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_keyboard);
}

#pragma thumb reset
