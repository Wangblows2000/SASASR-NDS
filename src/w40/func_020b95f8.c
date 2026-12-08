#include <nitro/types.h>

typedef struct {
    u8 pad[0x54];
    void *volatile thread;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 data_02121dd8;
void func_020b94e8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020d6d1c(void *p);
void func_020d6da8(void *p);

#pragma thumb on

void func_020b95f8(s32 a, s32 b, s32 c, s32 d) {
    func_020b94e8(a, b, c, d, 0, 0);
    if (data_02121dd8.thread != NULL) {
        if (func_020d6d1c(data_02121dd8.thread) == 0) {
            func_020d6da8(data_02121dd8.thread);
        }
    }
}

#pragma thumb reset
