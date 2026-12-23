// bss: 0x02120280-0x02120284
#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02120280_DWCUtilKeypad_Destroy UnkStruct_02120280_DWCUtilKeypad_Destroy;

struct UnkStruct_02120280_DWCUtilKeypad_Destroy {
    u32 f0[4];
    void *f10[10];
    void *f38[2];
    u32 f40[2];
    u32 f48[4];
};

#pragma thumb on

UnkStruct_02120280_DWCUtilKeypad_Destroy *sWork_util_keypad = 0;
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilObj_Destroy(u32 h);
void DWCUtilText_DestroyObjCanvas(u32 h);
void DWCUtilOam_Free(void *p);
void DWCUtilHeap_FreeAndClear(void **p);

void DWCUtilKeypad_Destroy(void *task) {
    s32 i;
    DWCUtilTask_DeleteLater(0, task);
    for (i = 0; i < 4; i++) {
        DWCUtilObj_Destroy(sWork_util_keypad->f48[i]);
        DWCUtilText_DestroyObjCanvas(sWork_util_keypad->f0[i]);
    }
    for (i = 0; i < 2; i++) {
        DWCUtilObj_Destroy(sWork_util_keypad->f40[i]);
    }
    for (i = 0; i < 2; i++) {
        DWCUtilOam_Free(sWork_util_keypad->f38[i]);
    }
    for (i = 0; i < 10; i++) {
        DWCUtilOam_Free(sWork_util_keypad->f10[i]);
    }
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_keypad);
}

#pragma thumb reset
