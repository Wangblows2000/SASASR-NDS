#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *owner;
} UnkNode_020c8990;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
UnkNode_020c8990 *func_020c02f0(void *list, UnkNode_020c8990 *n);
void func_020c02b4(void *list, UnkNode_020c8990 *n);

UnkNode_020c8990 *func_020c8990(void *list) {
    u32 en = func_020d83fc();
    UnkNode_020c8990 *n = func_020c02f0(list, 0);
    if (n != 0) {
        func_020c02b4(list, n);
        (*(s32 *)(n->owner + 0x124))--;
    }
    func_020d8410(en);
    return n;
}

#pragma thumb reset
