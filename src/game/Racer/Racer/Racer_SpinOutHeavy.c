#include <nitro/types.h>

void Racer_SpinOut(void *o, fx32 *p);

#pragma thumb on

void Racer_SpinOutHeavy(void *o)
{
    fx32 v = 0x266;
    Racer_SpinOut(o, &v);
}

#pragma thumb reset
