#include <nitro/types.h>

#pragma thumb on

void DWCUtil_GetTransition(u32 *a, u32 *b);
void DWCUtilButtonBar_Create(void *p);

void DWCUtil_ShowButtonBar(void *p) {
    u32 v;
    DWCUtil_GetTransition(0, &v);
    if (v == 1) {
        DWCUtilButtonBar_Create(p);
    }
}

#pragma thumb reset
