#include <nitro/types.h>

extern void *data_02121e28;
extern u32 data_02121bd8;
extern void *data_02121bd4;
s32 func_020d8460(void);
void func_020d6ec8(u32 ms);

#pragma thumb on

void *func_020b8658(void) {
    if (data_02121e28 == NULL) {
        if ((data_02121bd8 & 3) == 1 && func_020d8460() != 0x12) {
            func_020d6ec8(10);
        }
    } else if (data_02121bd4 == NULL) {
        data_02121bd4 = data_02121e28;
    }
    return data_02121e28;
}

#pragma thumb reset
