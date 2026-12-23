// bss: 0x02120378-0x0212037c
#include <nitro/types.h>
#define sWork_util_message_box data_02120378_ext
#include <w29/obj378.h>
#undef sWork_util_message_box

#pragma thumb on

UnkStruct_02120378 *sWork_util_message_box = 0;
extern u8 kButtonCounts_util_message_box[];
void DWCUtilObj_Destroy(u32 h);
void DWCUtilText_DestroyObjCanvas(u32 h);
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilHeap_FreeAndClear(void **p);

void DWCUtilMessageBox_DestroyTask(void *task) {
    s32 i;
    *(vu32 *)0x04000000 &= 0xffff1fff;
    DWCUtilObj_Destroy(sWork_util_message_box->f0);
    DWCUtilObj_Destroy(sWork_util_message_box->f4);
    for (i = 0; i < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; i++) {
        if (sWork_util_message_box->f8[i] != 0) {
            DWCUtilObj_Destroy(sWork_util_message_box->f8[i]);
        }
    }
    DWCUtilText_DestroyObjCanvas(sWork_util_message_box->f8[2]);
    DWCUtilTask_DeleteLater(1, task);
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_message_box);
}

#pragma thumb reset
