#include <nitro/types.h>

void _ZdlPv(void *p);

#pragma thumb on
void **CameraManager_dtor(void **p)
{
    s32 i;
    for (i = 0; i < 7; i++)
        _ZdlPv(p[i]);
    return p;
}
#pragma thumb reset
