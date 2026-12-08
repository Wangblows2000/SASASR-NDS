#include <nitro/types.h>

typedef struct {
    void *func;
    void *owner;
    void *queue;
} UnkStruct_Msg;

void func_020d6cf4(void *p);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d6f78(void);
void func_020d6f9c(void);
void func_020d6ddc(void);
s32 func_020d7188(void *queue, void *msg, s32 flags);
s32 func_020d712c(void *queue, s32 msg, s32 flags);
void func_020b6fd8(void *p);

#pragma thumb on

void func_020b8398(u8 *queue) {
    u32 e;
    UnkStruct_Msg *msg;

    if (queue == NULL) {
        return;
    }
    func_020d6cf4(queue + 0x20);
    e = func_020d83fc();
    func_020d6f78();
    while (func_020d7188(queue, &msg, 0)) {
        if (msg != NULL) {
            if (msg->queue != NULL) {
                func_020d712c(msg->queue, -11, 0);
            }
            func_020b6fd8(msg);
        }
    }
    func_020d6f9c();
    func_020d6ddc();
    func_020d8410(e);
}

#pragma thumb reset
