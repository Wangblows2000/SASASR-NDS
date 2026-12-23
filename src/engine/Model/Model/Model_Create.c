#include <nitro/types.h>

void *_Znwm(u32 size);
void *Model_ctor(void *p, void **res, s32 n);

#pragma thumb on
void *Model_Create(void *res, ...)
{
    void *p = _Znwm(0x88);
    if (p != NULL)
        p = Model_ctor(p, &res, 1);
    return p;
}
#pragma thumb reset
