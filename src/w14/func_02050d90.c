#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050d90;

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
s32 func_02044328(void *, s32, u8 *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_02050d90(void *unused, UnkReq_02050d90 *o)
{
    u8 v;
    if (func_02042fb8(data_027e018c) == 3 && func_02042ec8(data_027e018c) != 0) {
        func_02044328(func_02042ec8(data_027e018c), o->fc[0], &v);
        func_0206c650(o->f14, v);
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
