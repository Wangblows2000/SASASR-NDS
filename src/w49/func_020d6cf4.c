#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d6d2c(W49ThreadQueue *queue);

#pragma thumb on

void func_020d6cf4(W49Thread *thread) {
    u32 enabled = func_020d83fc();
    while (thread->state != 2) {
        func_020d6d2c(&thread->joinQueue);
    }
    func_020d8410(enabled);
}

#pragma thumb reset
