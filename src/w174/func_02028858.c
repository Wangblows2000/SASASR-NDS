#include <nitro/types.h>

void func_0202887c(void *o, fx32 *p);

#pragma thumb on

void func_02028858(void *o)
{
    fx32 v = 0xc00;
    func_0202887c(o, &v);
}

#pragma thumb reset
