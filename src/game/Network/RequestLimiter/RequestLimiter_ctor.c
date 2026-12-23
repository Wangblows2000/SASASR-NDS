#include <nitro/types.h>

typedef struct {
    s32 tab[10];
    u8 f28;
} UnkStruct_0204376c;

#pragma thumb on
void RequestLimiter_ctor(UnkStruct_0204376c *p)
{
    u32 i;
    p->f28 = 0;
    for (i = 0; i < 10; i++)
        p->tab[i] = 0;
}
#pragma thumb reset
