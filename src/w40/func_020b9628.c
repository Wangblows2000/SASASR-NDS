#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x30];
    void *volatile thread;
    u8 pad58[4];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
} UnkStruct_02121dd8;

typedef struct {
    u8 pad[4];
    void *current;
} UnkStruct_02129724;

extern UnkStruct_02121dd8 data_02121dd8;
extern UnkStruct_02129724 data_02129724;
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d6d2c(void *queue);

#pragma thumb on

u8 *func_020b9628(u32 *outLen) {
    u32 e;
    u16 len;
    u8 *buf;

    e = func_020d83fc();
    while (data_02121dd8.readPos == data_02121dd8.writePos) {
        void *volatile cur = data_02129724.current;
        data_02121dd8.thread = cur;
        func_020d6d2c(NULL);
        data_02121dd8.thread = NULL;
    }
    func_020d8410(e);
    buf = data_02121dd8.buf;
    do {
        if (data_02121dd8.size - data_02121dd8.readPos < 2) {
            data_02121dd8.readPos = 0;
        }
        len = *(u16 *)(buf + data_02121dd8.readPos);
        if (len == 0) {
            data_02121dd8.readPos = 0;
        }
    } while (len == 0);
    *outLen = len - 2;
    return data_02121dd8.buf + data_02121dd8.readPos + 2;
}

#pragma thumb reset
