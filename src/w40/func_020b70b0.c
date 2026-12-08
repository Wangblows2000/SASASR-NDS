#include <nitro/types.h>

typedef struct UnkStruct_020b70b0 {
    s32 (*func)(struct UnkStruct_020b70b0 *self);
    u8 *owner;
    void *queue;
} UnkStruct_020b70b0;

s32 func_020d7250(void *queue, void *msg, s32 flags);
s32 func_020d7188(void *queue, void *msg, s32 flags);
s32 func_020d712c(void *queue, s32 msg, s32 flags);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d6f78(void);
void func_020d6f9c(void);
void func_020b6fd8(void *p);

#pragma thumb on

void func_020b70b0(void *queue) {
    UnkStruct_020b70b0 *msg;
    s32 r;
    u32 e;

    for (;;) {
        func_020d7250(queue, &msg, 1);
        if (msg == NULL) {
            return;
        }
        r = msg->func(msg);
        e = func_020d83fc();
        func_020d6f78();
        func_020d7188(queue, NULL, 0);
        if (msg->owner != NULL) {
            *(s32 *)(msg->owner + 0xa8) = r;
        }
        if (msg->queue != NULL) {
            func_020d712c(msg->queue, r, 0);
        }
        func_020b6fd8(msg);
        func_020d6f9c();
        func_020d8410(e);
    }
}

#pragma thumb reset
