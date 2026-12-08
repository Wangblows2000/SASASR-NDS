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

void func_020d7118(void *queue, void *msgs, s32 n);
s32 func_020d7188(void *queue, void *msg, s32 flags);
s32 func_020b7000(void *list, UnkStruct_020b7044 *p);

#pragma thumb on

s32 func_020b7044(void *list, UnkStruct_020b7044 *p) {
    UnkStruct_MsgQueue queue;
    s32 result;
    void *msgs[1];

    if (p->flag == 1) {
        func_020d7118(&queue, msgs, 1);
        p->queue = &queue;
        func_020b7000(list, p);
        func_020d7188(&queue, &result, 1);
    } else {
        p->queue = NULL;
        result = func_020b7000(list, p);
    }
    return result;
}

#pragma thumb reset
