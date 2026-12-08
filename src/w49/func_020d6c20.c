#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d83fc(void);
void func_020d6c48(void);

#pragma thumb on

void func_020d6c20(void *arg) {
    W49Thread *cur = *data_02129708.currentPtr;
    void (*dtor)(void *) = cur->destructor;
    if (dtor) {
        cur->destructor = 0;
        dtor(arg);
        func_020d83fc();
    }
    func_020d6c48();
}

#pragma thumb reset
