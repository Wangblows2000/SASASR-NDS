#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 buf[0x1e298];
    void *owner;   /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
} UnkObj_021202b0;

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    u32 fc[3];
    u8 f18;
    u8 pad[3];
} UnkDesc_0210da6c;

extern UnkObj_021202b0 *sWork_util_child_sender;
extern UnkDesc_0210da6c kGameInfo_util_child_sender;
extern void *gDWCUtilMessages;
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void *DWCUtil_GetMessage(void *p, s32 i);
u8 DWCUtil_GetLanguageCode(void);
void DWCi_MOV_ParentInit(void *p, UnkDesc_0210da6c *d);
BOOL DWCi_MOV_ParentStart(void);
void OS_Terminate(void);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 c, s32 d);
void DWCUtilChildSender_UpdateTask(void);

void DWCUtilChildSender_Start(void *owner) {
    UnkDesc_0210da6c desc;
    sWork_util_child_sender = DWCUtilHeap_Alloc(sizeof(UnkObj_021202b0), 0x20);
    sWork_util_child_sender->owner = owner;
    sWork_util_child_sender->f1e2a0 = 0;
    sWork_util_child_sender->f1e2a1 = 0;
    desc = kGameInfo_util_child_sender;
    desc.f4 = DWCUtil_GetMessage(gDWCUtilMessages, 0);
    desc.f8 = DWCUtil_GetMessage(gDWCUtilMessages, 1);
    desc.f18 = DWCUtil_GetLanguageCode();
    DWCi_MOV_ParentInit(sWork_util_child_sender, &desc);
    if (!DWCi_MOV_ParentStart()) {
        OS_Terminate();
    }
    sWork_util_child_sender->task = DWCUtilTask_Add(0, DWCUtilChildSender_UpdateTask, 0, 0x78);
}

#pragma thumb reset
