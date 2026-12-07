#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e0064;
extern u8 *data_027e0074[];
void func_020239b0(u8 **p) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e0064 + 0xb0c); i++) {
        p[2] = data_027e0074[i];
        if (*(s32 *)(p[2] + 0x834) == 0) break;
    }
}
#pragma thumb reset
