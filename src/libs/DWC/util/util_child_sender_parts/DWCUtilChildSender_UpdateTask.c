// bss: 0x021202b0-0x021202b4
#include <nitro/types.h>
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/mov_parent.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

UnkObj_021202b0_DWCUtilChildSender_UpdateTask *sWork_util_child_sender = 0;

void DWCUtilChildSender_UpdateTask(void *task) {
    u8 st[2];
    DWCi_MOV_ParentUpdate();
    if (sWork_util_child_sender->f1e2a0 && !sWork_util_child_sender->f1e2a1) {
        if (sWork_util_child_sender->cb) {
            sWork_util_child_sender->cb(0);
        }
        return;
    }
    DWCi_MOV_ParentGetState(&st[1], &st[0]);
    switch (st[1]) {
    case 1: case 2: case 3: case 4:
        break;
    case 5:
        if (st[0]) {
            u8 *dst = sWork_util_child_sender->info;
            void *src = ((void * (*)(void))DWCi_MOV_ParentGetChildUser)();
            MIi_CpuCopy16(src, dst, 0x16);
            if (sWork_util_child_sender->cb) {
                sWork_util_child_sender->cb(0);
            } else {
                sWork_util_child_sender->f1e2a0 = 1;
            }
        }
        break;
    case 13:
        if (st[0]) {
            if (sWork_util_child_sender->cb) {
                sWork_util_child_sender->cb(1);
            } else {
                sWork_util_child_sender->f1e2a0 = 1;
            }
        }
        break;
    case 20:
    case 0x17:
        if (st[0]) {
            if (sWork_util_child_sender->cb) {
                sWork_util_child_sender->cb(3);
            } else {
                sWork_util_child_sender->f1e2a0 = 1;
            }
        }
        break;
    case 0x1a:
    case 0x1d:
        if (st[0]) {
            if (sWork_util_child_sender->cb) {
                sWork_util_child_sender->cb(4);
            } else {
                sWork_util_child_sender->f1e2a0 = 1;
            }
        }
        break;
    case 12:
        if (st[0]) {
            if (sWork_util_child_sender->cb) {
                sWork_util_child_sender->cb(2);
            } else {
                sWork_util_child_sender->f1e2a0 = 1;
            }
        }
        break;
    case 0x22:
        DWCUtilTask_DeleteLater(0, (s32)task);
        DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_child_sender);
        break;
    }
}

#pragma thumb reset
