#include <nitro/types.h>
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/mov_parent.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkObj_021202b0_DWCUtilChildSender_Start UnkObj_021202b0_DWCUtilChildSender_Start;

struct UnkObj_021202b0_DWCUtilChildSender_Start {
    u8 buf[0x1e298];
    void *owner;   /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
};

#pragma thumb on

void DWCUtilChildSender_Start(void *owner) {
    UnkDesc_0210da6c desc;
    (*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender) = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(sizeof(UnkObj_021202b0_DWCUtilChildSender_Start), 0x20);
    (*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender)->owner = owner;
    (*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender)->f1e2a0 = 0;
    (*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender)->f1e2a1 = 0;
    desc = kGameInfo_util_child_sender;
    desc.f4 = (void *)DWCUtil_GetMessage((u8 *)gDWCUtilMessages, 0);
    desc.f8 = (void *)DWCUtil_GetMessage((u8 *)gDWCUtilMessages, 1);
    desc.f18 = DWCUtil_GetLanguageCode();
    DWCi_MOV_ParentInit((UnkWork_02120388_DWCi_MOV_ParentInit *)(*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender), (const UnkParam_0208b8c8 *)&desc);
    if (!DWCi_MOV_ParentStart()) {
        OS_Terminate();
    }
    (*(UnkObj_021202b0_DWCUtilChildSender_Start * *)&sWork_util_child_sender)->task = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilChildSender_UpdateTask), 0, 0x78);
}

void DWCUtilChildSender_RequestStop(void) {
    DWCUtilTask_Add(0, (u32)DWCUtilChildSender_StopTask, 0, 0x78);
}

void DWCUtilChildSender_StopTask(s32 p0) {
    s32 t0 = DWCi_MOV_ParentRequestEnd();
    if (t0 != 0) {
        *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_child_sender) + 0x1e2a1) = 1;
        ((s32 (*)())DWCUtilTask_DeleteLater)(0, p0, 1);
    }
}

s32 DWCUtilChildSender_IsStopped(void) {
    if (*(u32 *)((u8 *)&sWork_util_child_sender) == 0) {
        return 1;
    }
    return 0;
}

void DWCUtilChildSender_SetCallback(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_child_sender) + 0x1e298) = p0;
}

void DWCUtilChildSender_AcceptChild(void) {
    DWCi_MOV_ParentAcceptChild();
}

s32 DWCUtilChildSender_GetChildUser(void) {
    return (*(u32 *)((u8 *)&sWork_util_child_sender) + 0x1e280);
}

#pragma thumb reset

