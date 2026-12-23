#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
} UnkStruct_MsgQueue;

typedef struct {
    u8 pad[8];
    UnkStruct_MsgQueue *queue;
    u8 pad2;
    s8 flag;
} UnkStruct_020b7044;

void OS_InitMessageQueue(void *queue, void *msgs, s32 n);
s32 OS_ReceiveMessage(void *queue, void *msg, s32 flags);
s32 SOCLi_SendCommandPacket(void *list, UnkStruct_020b7044 *p);

#pragma thumb on

s32 SOCLi_ExecCommandPacket(void *list, UnkStruct_020b7044 *p) {
    UnkStruct_MsgQueue queue;
    s32 result;
    void *msgs[1];

    if (p->flag == 1) {
        OS_InitMessageQueue(&queue, msgs, 1);
        p->queue = &queue;
        SOCLi_SendCommandPacket(list, p);
        OS_ReceiveMessage(&queue, &result, 1);
    } else {
        p->queue = NULL;
        result = SOCLi_SendCommandPacket(list, p);
    }
    return result;
}

#pragma thumb reset
