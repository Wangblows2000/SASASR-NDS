#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    char name[12];
} UnkEnt_02050cb8;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050cb8;

extern u8 *data_027e0064;
extern char data_021087f4[];
void *func_0206c9c0(const char *);
void func_0206c6e0(void *, void *);

#pragma thumb on
void func_02050cb8(void *unused, UnkReq_02050cb8 *o)
{
    UnkEnt_02050cb8 *e = (UnkEnt_02050cb8 *)(data_027e0064 + 0x5cc) + o->fc[0];
    if (e != 0)
        func_0206c6e0(o->f14, func_0206c9c0(e->name));
    else
        func_0206c6e0(o->f14, func_0206c9c0(data_021087f4));
}
#pragma thumb reset
