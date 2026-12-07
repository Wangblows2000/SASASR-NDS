#include <nitro/types.h>
#pragma thumb on
extern u32 data_020ec3f4[];
extern u32 data_020ec3f8[];
u32 func_02024a84(u32 a) {
    u32 i;
    for (i = 0; i < 20; i++) {
        if (a == data_020ec3f4[i * 2]) return data_020ec3f8[i * 2];
    }
    return 0;
}
#pragma thumb reset
