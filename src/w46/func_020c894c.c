#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *owner;
} UnkNode_020c894c;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
UnkNode_020c894c *func_020c02f0(void *list, UnkNode_020c894c *n);
void func_020c02b4(void *list, UnkNode_020c894c *n);
void func_020c89f0(UnkNode_020c894c *n);

void func_020c894c(void *list, void *owner) {
    u32 en = func_020d83fc();
    UnkNode_020c894c *n = func_020c02f0(list, 0);
    while (n != 0) {
        UnkNode_020c894c *next = func_020c02f0(list, n);
        if (n->owner == owner) {
            func_020c02b4(list, n);
            func_020c89f0(n);
        }
        n = next;
    }
    func_020d8410(en);
}

#pragma thumb reset
