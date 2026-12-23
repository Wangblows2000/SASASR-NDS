#include <nitro/types.h>

#pragma thumb on

s32 ArrayLength(void *a);
void ArrayDeleteAt(void *a, s32 idx);

void ArrayClear(void *a) {
    s32 i;
    for (i = ArrayLength(a) - 1; i >= 0; i--) {
        ArrayDeleteAt(a, i);
    }
}

#pragma thumb reset
