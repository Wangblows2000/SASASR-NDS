#include <nitro/types.h>

void Racer_SpinOut(void *o, fx32 *p);

#pragma thumb on

void Racer_SpinOutLight(void *o)
{
    fx32 v = 0xc00;
    Racer_SpinOut(o, &v);
}

#pragma thumb reset
