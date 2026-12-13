#include <nitro/types.h>

void func_0202887c(void *o, fx32 *p);

#pragma thumb on

void func_02028868(void *o)
{
    fx32 v = 0x266;
    func_0202887c(o, &v);
}

#pragma thumb reset
