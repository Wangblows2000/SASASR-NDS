#include <nitro/types.h>

void func_02038344(void *p);

#pragma thumb on
void **func_0200ff8c(void **p)
{
    s32 i;
    for (i = 0; i < 7; i++)
        func_02038344(p[i]);
    return p;
}
#pragma thumb reset
