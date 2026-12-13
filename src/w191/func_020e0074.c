#include <nitro/types.h>

typedef struct {
    u32 busy;
    u32 irq;
} UnkLock_020e0074;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
u32 func_020d6780(void *p);
s32 func_020d66fc(u16 id);
void WaitByLoop(s32 n);

#pragma thumb on
void func_020e0074(u16 id, UnkLock_020e0074 *l) {
    for (;;) {
        l->irq = func_020d83fc();
        if ((l->busy = func_020d6780((void *)0x02ffffe8) & 0x40) != 0) {
            break;
        }
        if (func_020d66fc(id) == 0) {
            break;
        }
        func_020d8410(l->irq);
        WaitByLoop(1);
    }
}
#pragma thumb reset
