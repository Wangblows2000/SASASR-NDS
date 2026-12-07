#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050d48;

extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
void func_020442ec(void *, s32, u16 *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_02050d48(void *unused, UnkReq_02050d48 *o)
{
    u16 v;
    if (func_02042fb8(data_027e018c) == 3 && func_02042ec8(data_027e018c) != 0) {
        func_020442ec(func_02042ec8(data_027e018c), o->fc[0], &v);
        func_0206c650(o->f14, v);
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
