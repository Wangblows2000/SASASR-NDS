#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d69b0(void);

#pragma thumb on

void func_020d6df0(void) {
    W49Thread *lastSame;
    s32 count;
    W49Thread *cur;
    W49Thread *prevOfCur;
    W49Thread *t;
    W49Thread *prev;
    u32 enabled;
    cur = data_02129708.info.current;
    prevOfCur = 0;
    lastSame = 0;
    count = 0;
    enabled = func_020d83fc();
    t = data_02129708.info.list;
    prev = 0;
    while (t) {
        if (t == cur) {
            prevOfCur = prev;
        }
        if (cur->priority == t->priority) {
            lastSame = t;
            count++;
        }
        prev = t;
        t = t->next;
    }
    if (count <= 1 || lastSame == cur) {
        func_020d8410(enabled);
        return;
    }
    if (!prevOfCur) {
        data_02129708.info.list = cur->next;
    } else {
        prevOfCur->next = cur->next;
    }
    cur->next = lastSame->next;
    lastSame->next = cur;
    func_020d69b0();
    func_020d8410(enabled);
}

#pragma thumb reset
