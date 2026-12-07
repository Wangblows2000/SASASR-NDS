#include <nitro/types.h>
#include <w1/g2s.h>

#pragma thumb on

extern u32 data_02103188;

void func_02006c18(void) {
    switch (data_02103188) {
    case 0:
    case 1:
        break;
    case 2:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() | 4);
        break;
    case 3:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() | 8);
        break;
    }
}

#pragma thumb reset
