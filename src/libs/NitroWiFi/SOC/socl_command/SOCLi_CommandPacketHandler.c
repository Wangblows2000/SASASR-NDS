#include <nitro/types.h>

typedef struct UnkStruct_020b70b0 {
    s32 (*func)(struct UnkStruct_020b70b0 *self);
    u8 *owner;
    void *queue;
} UnkStruct_020b70b0;

s32 OS_ReadMessage(void *queue, void *msg, s32 flags);
s32 OS_ReceiveMessage(void *queue, void *msg, s32 flags);
s32 OS_SendMessage(void *queue, s32 msg, s32 flags);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void OS_DisableScheduler(void);
void OS_EnableScheduler(void);
void SOCLi_FreeCommandPacket(void *p);

#pragma thumb on

void SOCLi_CommandPacketHandler(void *queue) {
    UnkStruct_020b70b0 *msg;
    s32 r;
    u32 e;

    for (;;) {
        OS_ReadMessage(queue, &msg, 1);
        if (msg == NULL) {
            return;
        }
        r = msg->func(msg);
        e = OS_DisableInterrupts();
        OS_DisableScheduler();
        OS_ReceiveMessage(queue, NULL, 0);
        if (msg->owner != NULL) {
            *(s32 *)(msg->owner + 0xa8) = r;
        }
        if (msg->queue != NULL) {
            OS_SendMessage(msg->queue, r, 0);
        }
        SOCLi_FreeCommandPacket(msg);
        OS_EnableScheduler();
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset
