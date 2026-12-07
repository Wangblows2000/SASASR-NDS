#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_02051664;

extern void *data_027e018c;
void *func_02042ed0(void *);
void *func_02040dfc(void *, s32);
void func_0206c650(void *, s32);

#pragma thumb on
void func_02051664(void *unused, UnkReq_02051664 *o)
{
    void *r = 0;
    if (func_02042ed0(data_027e018c) != 0)
        r = func_02040dfc(func_02042ed0(data_027e018c), 1);
    func_0206c650(o->f14, r != 0);
}
#pragma thumb reset
