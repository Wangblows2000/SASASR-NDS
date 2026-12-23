#include <nitro/types.h>

#pragma thumb on

void DWCUtil_GetTransition(int *out, int a);
void DWCUtilStepBar_Create(void *p);
void DWCUtilStepBar_SetStep(void *p);

void DWCUtil_ShowStepBar(void *p) {
    int kind;
    DWCUtil_GetTransition(&kind, 0);
    if (kind == 1) {
        DWCUtilStepBar_Create(p);
    } else if (kind == 2) {
        DWCUtilStepBar_SetStep(p);
    }
}

#pragma thumb reset
