#include <nitro/types.h>
#include "w49/thread.h"

typedef struct { u8 data[0x2c]; } UnkStruct_020d6ec8;

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d7ef0(UnkStruct_020d6ec8 *alarm);
void func_020d7fc0(UnkStruct_020d6ec8 *alarm, u64 tick, void (*handler)(void *), void *arg);
void func_020d6f38(void *arg);
void func_020d6d2c(W49ThreadQueue *queue);

#pragma thumb on

void func_020d6ec8(u32 msec) {
    UnkStruct_020d6ec8 alarm;
    W49Thread *cur;
    u32 enabled;
    func_020d7ef0(&alarm);
    cur = *data_02129708.currentPtr;
    enabled = func_020d83fc();
    cur->alarmForSleep = &alarm;
    func_020d7fc0(&alarm, ((u64)msec * 0x82eaULL) / 64, func_020d6f38, &cur);
    while (cur != 0) {
        func_020d6d2c(0);
    }
    func_020d8410(enabled);
}

#pragma thumb reset
