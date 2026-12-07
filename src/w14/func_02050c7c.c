#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    u8 name[10];
    u8 pad12[2];
} UnkEnt_02050c7c;

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStr_02050c7c;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
} UnkReq_02050c7c;

extern u8 *data_027e0064;

#pragma thumb on
void func_02050c7c(void *unused, UnkReq_02050c7c *o)
{
    UnkStr_02050c7c *s;
    u8 k;
    UnkEnt_02050c7c *e;
    e = (UnkEnt_02050c7c *)(data_027e0064 + 0x5cc) + o->fc[0];
    s = (UnkStr_02050c7c *)(*(s32 **)((u8 *)o + 0xc))[1];
    for (k = 0; k < 10; k++)
        s->f8[k] = e->name[k];
    s->f8[10] = 0;
}
#pragma thumb reset
