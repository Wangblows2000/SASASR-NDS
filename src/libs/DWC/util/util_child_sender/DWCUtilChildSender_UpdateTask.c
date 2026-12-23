// bss: 0x021202b0-0x021202b4
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 buf[0x1e280];
    u8 info[0x18];  /* 0x1e280 */
    void (*cb)(s32 ev); /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
} UnkObj_021202b0;

UnkObj_021202b0 *sWork_util_child_sender = 0;
void DWCi_MOV_ParentUpdate(void);
void DWCi_MOV_ParentGetState(u8 *state, u8 *flag);
void *DWCi_MOV_ParentGetChildUser(void);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilHeap_FreeAndClear(void *p);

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
            void *src = DWCi_MOV_ParentGetChildUser();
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
        DWCUtilTask_DeleteLater(0, task);
        DWCUtilHeap_FreeAndClear(&sWork_util_child_sender);
        break;
    }
}

#pragma thumb reset
