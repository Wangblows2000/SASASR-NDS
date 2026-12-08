// bss: 0x02128e60-0x02128e64
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_02128e60 {
    struct UnkNode_02128e60 *next;
    void *arg;
    void (*cb)(void *arg, u32 a, u32 b);
} UnkNode_02128e60;

UnkNode_02128e60 *data_02128e60 = 0;
u32 func_020d83fc(void);
void func_020d8410(u32 old);

void func_020c974c(u32 a, u32 b) {
    u32 en = func_020d83fc();
    UnkNode_02128e60 *p;
    UnkNode_02128e60 *n;
    n = data_02128e60;
    p = (UnkNode_02128e60 *)&data_02128e60;
    while (n != 0) {
        if (n->cb != 0) {
            n->cb(n->arg, a, b);
        }
        if (p->next == n) {
            p = p->next;
        }
        n = p->next;
    }
    func_020d8410(en);
}

#pragma thumb reset
