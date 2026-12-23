#include <nitro/types.h>

typedef struct {
    void *func;
    void *owner;
    void *queue;
} UnkStruct_Msg;

void OS_JoinThread(void *p);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void OS_DisableScheduler(void);
void OS_EnableScheduler(void);
void OS_RescheduleThread(void);
s32 OS_ReceiveMessage(void *queue, void *msg, s32 flags);
s32 OS_SendMessage(void *queue, s32 msg, s32 flags);
void SOCLi_FreeCommandPacket(void *p);

#pragma thumb on

void SOCLi_FreeCommandPipe(u8 *queue) {
    u32 e;
    UnkStruct_Msg *msg;

    if (queue == NULL) {
        return;
    }
    OS_JoinThread(queue + 0x20);
    e = OS_DisableInterrupts();
    OS_DisableScheduler();
    while (OS_ReceiveMessage(queue, &msg, 0)) {
        if (msg != NULL) {
            if (msg->queue != NULL) {
                OS_SendMessage(msg->queue, -11, 0);
            }
            SOCLi_FreeCommandPacket(msg);
        }
    }
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
