#include <nitro/types.h>
#include "w187/sndalarm.h"

#pragma thumb on
void func_020d9774(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        data_0212b640[i].a = 0;
        data_0212b640[i].b = 0;
        data_0212b640[i].cnt = 0;
    }
}
#pragma thumb reset
