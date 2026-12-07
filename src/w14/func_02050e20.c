#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050e20;

typedef struct {
    u8 pad0[0xc];
} UnkEnt_02050e20;

extern u8 *data_027e0064;
s32 func_02074e40(UnkEnt_02050e20 *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_02050e20(void *unused, UnkReq_02050e20 *o)
{
    UnkEnt_02050e20 *e = (UnkEnt_02050e20 *)(data_027e0064 + 0x2ac) + o->fc[0];
    if (e != 0) {
        func_0206c650(o->f14, func_02074e40(e));
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
