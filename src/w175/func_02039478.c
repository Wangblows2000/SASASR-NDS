#include <nitro/types.h>

void *func_02038328(u32 size);
void *func_020394b4(void *p, void **res, s32 n);

#pragma thumb on
void *func_02039478(void *res, ...)
{
    void *p = func_02038328(0x88);
    if (p != NULL)
        p = func_020394b4(p, &res, 1);
    return p;
}
#pragma thumb reset
