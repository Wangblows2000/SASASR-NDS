#include <nitro/types.h>
#include "w49/thread.h"

extern W49Thread data_02129734;
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d694c(W49Thread *thread);
void func_020d69b0(void);

#pragma thumb on

BOOL func_020d6e5c(W49Thread *thread, u32 prio) {
    W49Thread *t = data_02129708.info.list;
    W49Thread *prev = 0;
    u32 enabled = func_020d83fc();
    while (t && t != thread) {
        prev = t;
        t = t->next;
    }
    if (!t || t == &data_02129734) {
        func_020d8410(enabled);
        return FALSE;
    }
    if (t->priority != prio) {
        if (!prev) {
            data_02129708.info.list = thread->next;
        } else {
            prev->next = thread->next;
        }
        thread->priority = prio;
        func_020d694c(thread);
        func_020d69b0();
    }
    func_020d8410(enabled);
    return TRUE;
}

#pragma thumb reset
