#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x38];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 data_02121dd8;
u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on

void func_020b969c(void) {
    u32 e = func_020d83fc();

    data_02121dd8.readPos += *(u16 *)(data_02121dd8.buf + data_02121dd8.readPos);
    if (data_02121dd8.readPos >= data_02121dd8.size) {
        data_02121dd8.readPos = 0;
    }
    func_020d8410(e);
}

#pragma thumb reset
