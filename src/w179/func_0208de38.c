#include <nitro/types.h>

#pragma thumb on

extern u8 *data_021203c8;

void *func_0208de38(s32 a, s32 b) {
    return data_021203c8 + (a << 10) + (b << 3);
}

#pragma thumb reset
