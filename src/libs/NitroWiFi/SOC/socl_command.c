#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/SOC/socl_create.h"

typedef struct UnkStruct_020b70b0 UnkStruct_020b70b0;
typedef struct UnkStruct_02121c10 UnkStruct_02121c10;

struct UnkStruct_02121c10 {
    void *buf;
    u8 pad[0x14];
    s32 total;
    u8 pad2[4];
    s32 freeCount;
};

struct UnkStruct_020b70b0 {
    s32 (*func)(struct UnkStruct_020b70b0 *self);
    u8 *owner;
    void *queue;
};

#pragma thumb on

s32 SOCLi_StartupCommandPacketQueue(s32 n) {
    u32 tabSize = (n * 4 + 3) & ~3;
    u32 elemSize = (n * 0x2c + 3) & ~3;
    u8 *buf;
    u8 *p;

    buf = SOCLiConfigPtr->alloc(elemSize + tabSize);
    if (buf == NULL) {
        return -1;
    }
    OS_InitMessageQueue(SOCLiCommandPacketQueue, (s32)buf, n);
    p = buf + tabSize;
    while (n > 0) {
        SOCLi_FreeCommandPacket((s32)p);
        n--;
        p += 0x2c;
    }
    SOCLiCommandPackets = buf;
    return 0;
}

#pragma thumb reset

/* allocator table (pointer at SOCLiConfigPtr): alloc at +0x18, free at +0x1c */

#pragma thumb on

s32 SOCLi_CleanupCommandPacketQueue(void) {
    if ((*(UnkStruct_02121c10 *)&SOCLiCommandPackets).freeCount < (*(UnkStruct_02121c10 *)&SOCLiCommandPackets).total) {
        return -1;
    }
    SOCLiConfigPtr->free((*(UnkStruct_02121c10 *)&SOCLiCommandPackets).buf);
    (*(UnkStruct_02121c10 *)&SOCLiCommandPackets).buf = NULL;
    return 0;
}

u32 SOCLi_AllocCommandPacket(s32 flags) {
    u32 msg;
    if (OS_ReceiveMessage((OSMessageQueue *)SOCLiCommandPacketQueue, (void **)&msg, flags)) {
        return msg;
    }
    return 0;
}

void SOCLi_CreateCommandPacket(s32 p0, s32 p1, s32 p2) {
    s32 t0 = SOCLi_AllocCommandPacket(p2);
    if (t0 != 0) {
        *(u32 *)t0 = p0;
        *(u32 *)((u8 *)t0 + 0x4) = p1;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u8 *)((u8 *)t0 + 0xc) = *(s8 *)((u8 *)p1 + 0xaf);
        *(u8 *)((u8 *)t0 + 0xd) = p2;
    }
}

void SOCLi_FreeCommandPacket(s32 p0) {
    if ((s32)p0 != 0) {
        OS_SendMessage((OSMessageQueue *)SOCLiCommandPacketQueue, (void *)p0, 0);
    }
}

s32 SOCLi_GetCtrlPipe(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xa0);
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = *(u32 *)((u8 *)p0 + 0xa4);
    }
    return v1;
}

s32 SOCLi_SendCommandPacket(void *list, s8 *p) {
    s32 r = OS_SendMessage(list, p, (p == NULL || (p[0xd] & 1)) ? 1 : 0);
    if (r == 0) {
        SOCLi_FreeCommandPacket((s32)p);
    }
    if (r != 0) {
        return 0;
    }
    return -42;
}

void SOCLi_SendCommandPacketToCtrlPipe(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())SOCLi_GetCtrlPipe)();
    SOCLi_SendCommandPacket((void *)t0, (s8 *)p1);
}

s32 SOCLi_ExecCommandPacket(void *list, UnkStruct_020b7044 *p) {
    OSMessageQueue queue;
    s32 result;
    void *msgs[1];

    if (p->flag == 1) {
        OS_InitMessageQueue((u8 *)&queue, (s32)msgs, 1);
        p->queue = &queue;
        SOCLi_SendCommandPacket(list, (s8 *)p);
        OS_ReceiveMessage(&queue, (void **)&result, 1);
    } else {
        p->queue = NULL;
        result = SOCLi_SendCommandPacket(list, (s8 *)p);
    }
    return result;
}

void SOCLi_ExecCommandPacketInRecvPipe(s32 p0) {
    ((s32 (*)())SOCLi_ExecCommandPacket)(*(u32 *)((u8 *)p0 + 0xa0));
}

void SOCLi_ExecCommandPacketInSendPipe(s32 p0) {
    ((s32 (*)())SOCLi_ExecCommandPacket)(*(u32 *)((u8 *)p0 + 0xa4));
}

void SOCLi_ExecCommandPacketInCtrlPipe(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())SOCLi_GetCtrlPipe)();
    SOCLi_ExecCommandPacket((void *)t0, (UnkStruct_020b7044 *)p1);
}

void SOCLi_CommandPacketHandler(void *queue) {
    UnkStruct_020b70b0 *msg;
    s32 r;
    u32 e;

    for (;;) {
        OS_ReadMessage(queue, (void **)&msg, 1);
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
            OS_SendMessage(msg->queue, (void *)r, 0);
        }
        SOCLi_FreeCommandPacket((s32)msg);
        OS_EnableScheduler();
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset

