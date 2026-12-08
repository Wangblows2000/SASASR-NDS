#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d6d2c(W49ThreadQueue *queue);
BOOL func_020d7340(W49Mutex *mutex);

#pragma thumb on

void func_020d72bc(W49Mutex *mutex) {
    u32 enabled = func_020d83fc();
    W49Thread *cur = data_02129724.current;
    for (;;) {
        if (func_020d7340(mutex)) {
            break;
        }
        cur->mutex = mutex;
        func_020d6d2c(&mutex->queue);
        cur->mutex = 0;
    }
    func_020d8410(enabled);
}

#pragma thumb reset
